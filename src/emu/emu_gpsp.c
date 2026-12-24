/* The GBA core on gpSP (CW_GPSP: the PSP's build, and a computer's with
 * CYBERWORLD_CORE=gpsp to test it): emu.h as emu.c gives it on mGBA, over
 * libretro gpSP with the game's additions (docker/gpsp-cyberworld.patch,
 * docs/engine/emulation/psp-and-ds.md).
 *
 * The ROM is the player's bytes themselves (R.data), paged 32 KB at a time
 * (cw.h): a page the engine writes is copied first, and the free space past
 * the game is one shared page of 0xFF until a page of it is written, so the
 * ROM is held once where mGBA kept a 16 MB copy beside it. The hooks are a
 * table the translator reads (hook_gpsp.c): the ROM never holds a BKPT. Its
 * sound goes through the same ring and pace as emu.c's, its states are
 * gpSP's own with the cart's save RAM after them. One core, run on the
 * game's thread. */
#include "emu_gpsp.h"

#include "emu.h"

#ifdef CW_GPSP
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>
#include <cw.h>
#include <libretro.h>
#include <mgba/core/blip_buf.h>
#include <mgba/core/log.h>

#include "bn6.h"
#include "claims.h"
#include "compat.h"
#include "emu_keep.h"
#include "emu_sound.h"
#include "free_space_watch.h"
#include "hook_gpsp.h"
#include "platform.h"
#include "rom.h"
#include "rom_spare.h"
#include "rom_undo.h"
#include "save_queue.h"
#include "save_mask.h"
#include "sound_quiet.h"
#include "xchips_pack.h"
#include "xinstall_log.h"

/* ---- gpSP's own memory, read and written in place (its gba_memory.h) ---- */
extern uint32_t reg[64], reg_mode[7][7];   /* the CPU's own, and each mode's stack and return address while another runs */
extern uint8_t ewram[1024 * 256 * 2];   /* the work RAM, then its code's marks */
extern uint8_t iwram[1024 * 32 * 2];    /* the internal RAM's code marks, then the RAM */
extern uint8_t vram[1024 * 96];
extern uint16_t io_registers[512];
extern uint8_t *memory_map_read[8 * 1024];
uint32_t read_memory8(uint32_t address);
uint32_t read_memory16(uint32_t address);
uint32_t read_memory32(uint32_t address);
uint8_t write_memory8(uint32_t address, uint8_t value);
uint8_t write_memory16(uint32_t address, uint16_t value);
uint8_t write_memory32(uint32_t address, uint32_t value);
void flush_translation_cache_ram(void);

#define PAGE 0x8000u

static bool ready;
static const uint16_t *drawn;           /* the core's own picture, in its pixels (cw.h's cw_bgr555) */
static uint32_t video[EMU_W * EMU_H];   /* the same as ABGR, as mGBA draws it (emu_picture.c), made where it is asked for */
static bool video_made, inks_made;
static uint32_t pictures;
static int out_rate = 48000;
static unsigned cur_keys;
static void (*before_frame)(void);

/* ---- the ROM: the player's bytes, a page copied where written ---- */
static uint8_t ff_page[PAGE];            /* the free space not yet written */
static uint8_t *owned[CW_PAGES];         /* the pages copied to be written */
static int nowned;
static bool rom_written, ram_code_written;

/* the page of ROM address a, copied first where it is the player's or the
 * free space's shared one (NULL where memory ran out) */
static uint8_t *rom_write_at(uint32_t a) {
	uint32_t i = (a & (EMU_ROM_SIZE - 1)) / PAGE;
	if (!owned[i]) {
		_Static_assert(PAGE == ROM_SPARE_PAGE, "gpSP's page and the views' are one size");
		uint8_t *p = rom_spare_page();
		if (!p) p = malloc(PAGE);
		if (!p) return NULL;
		memcpy(p, cw_rom_pages[i], PAGE);
		owned[i] = p;
		++nowned;
		cw_rom_page_set(i, p);
	}
	rom_written = true;
	return owned[i] + (a & (PAGE - 1));
}

/* ---- raw reads and writes, as mGBA's rawRead and rawWrite go: no bus
 * rules (a byte into VRAM is that byte), the I/O through its registers ---- */
static bool is_rom(uint32_t a) { return a >= 0x08000000u && a < 0x0E000000u; }

static uint8_t *ram_at(uint32_t a) {
	switch (a >> 24) {
	case 0x02: return ewram + (a & 0x3FFFFu);
	case 0x03: return iwram + 0x8000u + (a & 0x7FFFu);
	case 0x06: {
		uint32_t o = a & 0x1FFFFu;
		return vram + (o >= 0x18000u ? o - 0x8000u : o);
	}
	default: return NULL;
	}
}

/* (a write over translated code in the work RAM: its translations dropped
 * before the next frame, as gpSP's own stores do at once) */
static void ram_code_check(uint32_t a) {
	const uint8_t *mark = (a >> 24) == 0x02 ? ewram + 0x40000u + (a & 0x3FFFEu) : (a >> 24) == 0x03 ? iwram + (a & 0x7FFEu) : NULL;
	if (mark && (mark[0] | mark[1])) ram_code_written = true;
}

/* The bytes at `a` where they lie in a row in memory, *n of them cut to
 * those that do: a page of the ROM, or a RAM to its end. NULL elsewhere. */
static const uint8_t *row_at(uint32_t a, uint32_t *n) {
	uint32_t left;
	const uint8_t *p;
	if (is_rom(a)) {
		p = memory_map_read[a >> 15] + (a & (PAGE - 1));
		left = PAGE - (a & (PAGE - 1));
	} else if ((p = ram_at(a))) {
		left = (a >> 24) == 0x02 ? 0x40000u - (a & 0x3FFFFu) : (a >> 24) == 0x03 ? 0x8000u - (a & 0x7FFFu) : (uint32_t)(vram + sizeof vram - p);
	} else return NULL;
	if (*n > left) *n = left;
	return p;
}

static uint8_t raw_read8(uint32_t a) {
	/* BG0..3 scroll is write-only on the bus. Like mGBA's raw reads,
	 * let the renderer see the offsets the core actually used. */
	if (a >= 0x04000010u && a < 0x04000020u) return ((const uint8_t *)io_registers)[a - 0x04000000u];
	if (is_rom(a)) return memory_map_read[a >> 15][a & (PAGE - 1)];
	uint8_t *p = ram_at(a);
	if (p) return *p;
	if ((a >> 24) == 0x0E) {
		const uint8_t *s = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
		size_t n = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
		return s && n ? s[(a & 0xFFFFu) % n] : 0xFF;
	}
	return (uint8_t)read_memory8(a);
}

static void raw_write8(uint32_t a, uint8_t v) {
	if (is_rom(a)) {
		/* The director can refresh a byte every frame. Rewriting the
		 * same value needs neither a private page nor a JIT flush. */
		if (raw_read8(a) == v) return;
		uint8_t *p = rom_write_at(a);
		if (p) *p = v;
		return;
	}
	uint8_t *p = ram_at(a);
	if (p) {
		*p = v;
		ram_code_check(a);
		return;
	}
	uint32_t z = a >> 24;
	if (z == 0x05 || z == 0x07) {
		/* (the palette and OAM by halfwords, through gpSP's stores: its
		 * converted palette and its OAM's sort follow them) */
		uint16_t h = (uint16_t)read_memory16(a & ~1u);
		h = (a & 1) ? (uint16_t)((h & 0xFF) | v << 8) : (uint16_t)((h & 0xFF00) | v);
		write_memory16(a & ~1u, h);
		return;
	}
	if (z == 0x0E) {
		uint8_t *s = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
		size_t n = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
		if (s && n) s[(a & 0xFFFFu) % n] = v;
		return;
	}
	write_memory8(a, v);
}

/* ... `len` bytes the same way, a row at a time: byte by byte, the installs
 * took two of a PSP's seconds at every start */
static void raw_write(uint32_t a, const uint8_t *p, uint32_t len) {
	while (len) {
		uint32_t n = len;
		const uint8_t *row = row_at(a, &n);
		if (!row) {
			n = 1;
			raw_write8(a, *p);
		} else if (!is_rom(a)) {
			memcpy(ram_at(a), p, n);
			for (uint32_t i = 0; i < n; i += 2) ram_code_check(a + i);
			ram_code_check(a + n - 1);
		} else if (memcmp(row, p, n)) {
			uint8_t *to = rom_write_at(a);
			if (to) memcpy(to, p, n);
		}
		a += n;
		p += n;
		len -= n;
	}
}

/* ---- sound: gpSP's samples through a resampler into the ring, as emu.c's
 * mGBA sound goes (emu_sound.h) ---- */
static blip_t *blip[2];
static int16_t last[2];
static unsigned clocked;   /* the frame's samples so far */
static double in_rate = 32768;
static unsigned frame_how;

static void sample(int16_t l, int16_t r) {
	if (!blip[0]) return;
	if (l != last[0]) { blip_add_delta(blip[0], clocked, l - last[0]); last[0] = l; }
	if (r != last[1]) { blip_add_delta(blip[1], clocked, r - last[1]); last[1] = r; }
	++clocked;
}
static void cb_sample(int16_t l, int16_t r) { sample(l, r); }
static size_t cb_samples(const int16_t *d, size_t n) {
	for (size_t i = 0; i < n; ++i) sample(d[i * 2], d[i * 2 + 1]);
	return n;
}

static void pull_audio(void) {
	if (!blip[0] || !emu_sound_ready()) return;
	blip_end_frame(blip[0], clocked);
	blip_end_frame(blip[1], clocked);
	clocked = 0;
	int16_t tmp[1024 * 2];
	int got;
	while ((got = blip_samples_avail(blip[0])) > 0) {
		if (got > 1024) got = 1024;
		blip_read_samples(blip[0], tmp, got, 1);
		blip_read_samples(blip[1], tmp + 1, got, 1);
		/* (a frame fast forward does not sound: its sound dropped) */
		bool unheard = frame_how & EMU_FRAME_UNHEARD;
		emu_sound_beside_mix(unheard ? NULL : tmp, got);
		if (unheard) continue;
		emu_sound_heard(tmp, got);
	}
	double adj = emu_sound_settle();
	blip_set_rates(blip[0], in_rate, out_rate * adj);
	blip_set_rates(blip[1], in_rate, out_rate * adj);
}

void emu_audio_rate(int rate) {
	out_rate = rate;
	for (int k = 0; k < 2; ++k)
		if (blip[k]) blip_set_rates(blip[k], in_rate, rate);
}

/* (the guest cores', which a build on gpSP never makes: emu.c pulls theirs) */
void emu_audio_from(void *core) { (void)core; }
void emu_audio_drop_from(void *core) { (void)core; }

int emu_audio_out_rate(void) { return out_rate; }

/* ---- libretro's calls ---- */
/* (the picture stays the core's, which draws over it in its next frame) */
static void cb_video(const void *data, unsigned w, unsigned h, size_t pitch) {
	if (!data || w != EMU_W || h != EMU_H || pitch != EMU_W * sizeof *drawn) return;
	drawn = data;
	video_made = inks_made = false;
}

/* a colour's five bits a channel, each to eight */
static inline uint32_t spread(uint32_t r, uint32_t g, uint32_t b) {
	uint32_t c = r | g << 8 | b << 16;
	return 0xFF000000u | c << 3 | (c >> 2 & 0x070707u);
}

/* The core's picture as ABGR. Its pixels are the GBA's own (cw_bgr555) or
 * RGB565. */
static void video_make(void) {
	video_made = true;
	if (!drawn) return;
	const uint16_t *from = drawn;
	if (cw_bgr555) for (int i = 0; i < EMU_W * EMU_H; ++i) video[i] = spread(from[i] & 31u, from[i] >> 5 & 31u, from[i] >> 10 & 31u);
	else for (int i = 0; i < EMU_W * EMU_H; ++i) video[i] = spread(from[i] >> 11, from[i] >> 6 & 31u, from[i] & 31u);
}

static void cb_poll(void) {}

static int16_t cb_input(unsigned port, unsigned device, unsigned index, unsigned id) {
	(void)device; (void)index;
	if (port) return 0;
	static const unsigned key_of[16] = {
		[RETRO_DEVICE_ID_JOYPAD_A] = KEY_A, [RETRO_DEVICE_ID_JOYPAD_B] = KEY_B,
		[RETRO_DEVICE_ID_JOYPAD_SELECT] = KEY_SELECT, [RETRO_DEVICE_ID_JOYPAD_START] = KEY_START,
		[RETRO_DEVICE_ID_JOYPAD_RIGHT] = KEY_RIGHT, [RETRO_DEVICE_ID_JOYPAD_LEFT] = KEY_LEFT,
		[RETRO_DEVICE_ID_JOYPAD_UP] = KEY_UP, [RETRO_DEVICE_ID_JOYPAD_DOWN] = KEY_DOWN,
		[RETRO_DEVICE_ID_JOYPAD_R] = KEY_R, [RETRO_DEVICE_ID_JOYPAD_L] = KEY_L,
	};
	if (id == RETRO_DEVICE_ID_JOYPAD_MASK) {
		int16_t m = 0;
		for (unsigned i = 0; i < 16; ++i)
			if (key_of[i] && (cur_keys & key_of[i])) m = (int16_t)(m | 1 << i);
		return m;
	}
	return id < 16 && key_of[id] && (cur_keys & key_of[id]) ? 1 : 0;
}

/* gpSP asks how near the sound is to running dry, and draws no picture for a
 * frame before which it is told so: said before each, of what none will see */
static retro_audio_buffer_status_callback_t leaves_out;

static const char *system_dir = ".";
static bool cb_environment(unsigned cmd, void *data) {
	switch (cmd) {
	case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
	case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY: *(const char **)data = system_dir; return true;
	case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT: return *(const enum retro_pixel_format *)data == RETRO_PIXEL_FORMAT_RGB565;
	case RETRO_ENVIRONMENT_GET_VARIABLE: {
		/* (gpSP's own BIOS, the game booted as the player's cart starts it, the
		 * dynarec on, a frame's picture left out where it is told to (`leaves_out`),
		 * the sound at the GBA's own 32768 samples a second, as mGBA has it) */
		struct retro_variable *v = data;
		v->value = !strcmp(v->key, "gpsp_bios") ? "builtin" : !strcmp(v->key, "gpsp_boot_mode") ? "game" :
			!strcmp(v->key, "gpsp_drc") ? "enabled" : !strcmp(v->key, "gpsp_frameskip") ? "auto" :
			!strcmp(v->key, "gpsp_sound_rate") ? "32768" : NULL;
		return v->value != NULL;
	}
	case RETRO_ENVIRONMENT_SET_AUDIO_BUFFER_STATUS_CALLBACK: {
		const struct retro_audio_buffer_status_callback *cb = data;
		leaves_out = cb ? cb->callback : NULL;
		return true;
	}
	case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: *(bool *)data = false; return true;
	case RETRO_ENVIRONMENT_GET_INPUT_BITMASKS: return true;
	case RETRO_ENVIRONMENT_GET_CAN_DUPE: *(bool *)data = true; return true;
	default: return false;
	}
}

/* ---- the core ---- */
#ifdef __PSP__
/* gpSP is the only core here. mGBA supplies just the audio library. */
void emu_log_quiet(void) { }
#else
static void quiet(struct mLogger *l, int c, enum mLogLevel lv, const char *f, va_list a) {
	(void)l; (void)c; (void)lv; (void)f; (void)a;
}
static struct mLogger logger = { .log = quiet };
void emu_log_quiet(void) { mLogSetDefaultLogger(&logger); }
#endif

bool emu_init(const uint8_t *rom, size_t len) {
	if (ready) return true;
	if (len > EMU_ROM_SIZE || len % PAGE) return false;
	/* the player's pages as they are, read alone (gpSP never writes its ROM's
	 * pages), and the free space past them; the first megabyte one run of
	 * them as gpSP loads the game, which reads its header and looks for its
	 * save's kind there */
	memset(ff_page, 0xFF, sizeof ff_page);
	for (uint32_t i = 0; i < CW_PAGES; ++i) {
		union { const uint8_t *c; uint8_t *v; } p = { rom + (size_t)i * PAGE };
		cw_rom_pages[i] = (size_t)(i + 1) * PAGE <= len ? p.v : ff_page;
	}
	cw_mode = true;
	cw_hooked = hook_gpsp_hooked;
	retro_set_environment(cb_environment);
	retro_set_video_refresh(cb_video);
	retro_set_audio_sample(cb_sample);
	retro_set_audio_sample_batch(cb_samples);
	retro_set_input_poll(cb_poll);
	retro_set_input_state(cb_input);
	retro_init();
	struct retro_game_info game = { .path = "bn6.gba", .data = NULL, .size = 0, .meta = NULL };
	if (!retro_load_game(&game)) {
		fprintf(stderr, "emu: gpSP did not load the game\n");
		return false;
	}
	/* (the first page copied, as gpSP writes a cart's clock registers into
	 * it where the cart has one: the player's bytes stay theirs) */
	if (!rom_write_at(0x08000000u)) return false;
	rom_written = false;
	struct retro_system_av_info av;
	retro_get_system_av_info(&av);
	in_rate = av.timing.sample_rate > 0 ? av.timing.sample_rate : 32768;
	blip[0] = blip_new(4096);
	blip[1] = blip_new(4096);
	emu_audio_rate(out_rate);
	emu_audio_open();
	xchips_pack_ready(NULL);
	ready = true;
	printf("emu: the GBA core is gpSP (its dynarec), the ROM held once\n");
	return true;
}

bool emu_ready(void) { return ready; }

/* (no party core on gpSP, nothing to copy the ROM for: its parties fight linked) */
bool emu_rom_clean(uint8_t *out, size_t size) { (void)out; (void)size; return false; }
void emu_reset(void) {
	if (ready) retro_reset();
	save_mask_loaded();
}
/* (a new cart's save RAM, erased: emu.h; the engine's pack in it marked anew, as at the core's start) */
void emu_save_blank(void) {
	uint8_t *s = ready ? retro_get_memory_data(RETRO_MEMORY_SAVE_RAM) : NULL;
	size_t n = ready ? retro_get_memory_size(RETRO_MEMORY_SAVE_RAM) : 0;
	if (!s || !n) return;
	memset(s, 0xFF, n);
	xchips_pack_ready(NULL);
}
bool emu_threaded(void) { return false; }
void emu_sync(void) {}
void emu_quit(void) {}
void emu_before_frame(void (*step)(void)) { before_frame = step; }
/* (the gpSP core has no video layers to switch: the map's name label stays under the PET's menu there) */
void emu_video_before_frame(void (*step)(void)) { (void)step; }
void emu_video_layer(unsigned id, bool on) { (void)id; (void)on; }
bool emu_video_layer_shown(unsigned id) { (void)id; return true; }
/* (the 3DS's 3D screen's alone: none on the PSP) */
void emu_after_frame(void (*step)(void)) { (void)step; }
const uint8_t *emu_memory(uint32_t a, uint32_t len) {
	/* A Glitch layer reads the displayed tiles in place, as on mGBA. */
	uint32_t off = a - 0x06000000u;
	if (ready && off < sizeof vram && len <= sizeof vram - off) return vram + off;
	/* (the ROM's too, where all of it is in one page) */
	if (ready && is_rom(a) && len <= PAGE - (a & (PAGE - 1))) return memory_map_read[a >> 15] + (a & (PAGE - 1));
	return NULL;
}
bool emu_drawing;
int emu_draw_waits;
unsigned emu_draw_waits_all;
const char *emu_draw_part, *emu_draw_waited;
uint64_t emu_core_ticks, emu_core_unshown_ticks, emu_core_longest, emu_video_longest;

/* (the run's core's frames timed since the start, for a first NetBattle's window: emu.h) */
static uint64_t timed_ticks, timed_frames;

double emu_core_frame_ms(unsigned *frames) {
	if (frames) *frames = timed_frames > 0xFFFFFFFFu ? 0xFFFFFFFFu : (unsigned)timed_frames;
	return timed_frames ? (double)timed_ticks * 1000.0 / (double)SDL_GetPerformanceFrequency() / (double)timed_frames : 0;
}
int emu_core_unshown;

bool emu_hook(uint32_t addr, EmuHook fn, void *user) {
	bool ok = ready && hook_add(addr, fn, user);
	if (ok) claims_hook(addr);
	if (ok) xlog_hook(addr, fn, user);
	return ok;
}

bool emu_hook_event(uint32_t addr, int kind) {
	bool ok = ready && hook_add_event(addr, kind);
	if (ok) claims_hook(addr);
	if (ok) xlog_event(addr);
	return ok;
}

void emu_unhook(uint32_t addr) {
	if (ready) hook_remove(addr);
}
int emu_hook_events(HookEvent *out, int max) { return ready ? hook_drain(out, max) : 0; }

void emu_frame(uint32_t keys) { emu_frame_as(keys, 0); }

void emu_frame_as(uint32_t keys, unsigned how) {
	if (!ready) return;
	frame_how = how;
	sound_quiet_frame();
	if (before_frame) before_frame();
	/* (what the engine changed since the last frame, the ROM's code or the
	 * hooks or code in the work RAM: its translations made afresh) */
	if (rom_written || hook_gpsp_changed()) cw_flush();
	else if (ram_code_written) flush_translation_cache_ram();
	rom_written = ram_code_written = false;
	cur_keys = keys;
	bool behind = P.skip_present && !P.blend, unshown = behind || (how & (EMU_FRAME_UNSHOWN | EMU_FRAME_COVERED));
	if (leaves_out) leaves_out(true, 0, unshown);
	uint64_t t0 = SDL_GetPerformanceCounter();
	retro_run();
	uint64_t dt = SDL_GetPerformanceCounter() - t0;
	emu_core_ticks += dt;
	if (unshown) { emu_core_unshown_ticks += dt; ++emu_core_unshown; }
	if (dt > emu_core_longest) emu_core_longest = dt;
	timed_ticks += dt;
	++timed_frames;
	pull_audio();
	if (!unshown || ((how & EMU_FRAME_COVERED) && !behind)) ++pictures;
}

const uint32_t *emu_video(void) {
	if (!video_made) video_make();
	return video;
}
/* (a computer's gpSP draws in RGB565, and none has before its first frame:
 * made of those pixels then) */
const PictureInk *emu_video_inks(void) {
	static PictureInk *made;
	if (cw_bgr555 && drawn) return drawn;
	const uint32_t *v = emu_video();
	if (!made && !(made = malloc(EMU_W * EMU_H * sizeof *made))) return (const PictureInk *)video;
	for (int i = 0; !inks_made && i < EMU_W * EMU_H; ++i) made[i] = picture_ink(v[i]);
	inks_made = true;
	return made;
}
uint32_t emu_pictures(void) { return pictures; }

uint8_t emu_read8(uint32_t a) { return ready ? raw_read8(a) : 0; }
uint16_t emu_read16(uint32_t a) {
	uint32_t n = 2;
	const uint8_t *p = ready ? row_at(a, &n) : NULL;
	return p && n == 2 ? (uint16_t)(p[0] | p[1] << 8) : (uint16_t)(emu_read8(a) | emu_read8(a + 1) << 8);
}
uint32_t emu_read32(uint32_t a) {
	uint32_t n = 4;
	const uint8_t *p = ready ? row_at(a, &n) : NULL;
	return p && n == 4 ? p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24 :
		(uint32_t)emu_read16(a) | (uint32_t)emu_read16(a + 2) << 16;
}
void emu_read_bytes(uint32_t a, uint8_t *out, uint32_t len) {
	while (len) {
		uint32_t n = len;
		const uint8_t *row = ready ? row_at(a, &n) : NULL;
		if (row) memcpy(out, row, n);
		else {
			n = 1;
			*out = emu_read8(a);
		}
		a += n;
		out += n;
		len -= n;
	}
}

void emu_write8(uint32_t a, uint8_t v) {
	claims_note(a, 1);
	free_space_write(a, 1);
	rom_undo_note(a, 1);
	xlog_write(a, &v, 1);
	if (ready) raw_write8(a, v);
}

void emu_write32(uint32_t a, uint32_t v) {
	claims_note(a, 4);
	free_space_write(a, 4);
	rom_undo_note(a, 4);
	const uint8_t b[4] = { (uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24) };
	xlog_write(a, b, sizeof b);
	/* (the I/O as one word, as the game writes it: a byte at a time would
	 * act on each half) */
	if (ready && (a >> 24) == 0x04) { write_memory32(a, v); return; }
	if (ready) raw_write(a, b, sizeof b);
}

uint8_t emu_rom_byte(uint32_t a) { return ready && is_rom(a) ? raw_read8(a) : 0; }

/* (the I/O through gpSP's stores, as the game's own: raw_write8 takes it there) */
void emu_io_write8(uint32_t a, uint8_t v) {
	if (ready && (a >> 24) == 0x04) write_memory8(a, v);
}

void emu_io_write32(uint32_t a, uint32_t v) {
	if (ready && (a >> 24) == 0x04) write_memory32(a, v);
}

void emu_write(uint32_t a, const void *data, size_t len) {
	emu_write_audio(a, data, data, len);
}

void emu_write_data(uint32_t a, const void *data, size_t len) {
	bool code = rom_written;
	emu_write(a, data, len);
	rom_written = code;
}

void emu_write_audio(uint32_t a, const void *data, const void *shared, size_t len) {
	const uint8_t *p = data;
	claims_note(a, (uint32_t)len);
	free_space_write(a, (uint32_t)len);
	rom_undo_note(a, (uint32_t)len);
	if (shared) xlog_write(a, shared, len);
	if (ready) raw_write(a, p, (uint32_t)len);
}

/* (the pages the engine copied to write, a line of frame_log's: the ROM's
 * memory beyond the player's own bytes) */
size_t emu_gpsp_rom_owned(void) { return (size_t)nowned * PAGE; }

uint8_t *emu_gpsp_save_ram(size_t *size) {
	*size = ready ? retro_get_memory_size(RETRO_MEMORY_SAVE_RAM) : 0;
	return ready ? retro_get_memory_data(RETRO_MEMORY_SAVE_RAM) : NULL;
}

/* ---- RAM kept patched (emu_keep, emu_keep.h) ---- */
static void keep_put(bool own) { emu_keep_put(own, raw_read8, raw_write8); }

bool emu_keep(uint32_t addr, const void *was, const void *now, size_t len) {
	if (!ready || !emu_keep_add(addr, was, now, len)) return false;
	claims_note(addr, (uint32_t)len);
	keep_put(false);
	return true;
}

/* ---- states: gpSP's own, the cart's save RAM after them ---- */
#define STATE_MAGIC   0x53475743u   /* "CWGS": a state of the game on gpSP */
#define STATE_MAGIC_J 0x4A475743u   /* "CWGJ": the Japanese build's, whose RAM points into its own ROM (mGBA's states tell the two by the header's game code) */
typedef struct { uint32_t magic, state, save; } StateHead;
static uint32_t state_magic(void) { return rom_bn6_japanese() ? STATE_MAGIC_J : STATE_MAGIC; }

/* the whole state in memory (*size bytes): its head, gpSP's state, the save RAM */
static uint8_t *state_bytes(size_t *size) {
	size_t n = retro_serialize_size(), s = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
	uint8_t *b = malloc(sizeof(StateHead) + n + s);
	if (!b) return NULL;
	StateHead head = { state_magic(), (uint32_t)n, (uint32_t)s };
	memcpy(b, &head, sizeof head);
	/* (with the game's own bytes where the engine keeps RAM patched: a
	 * state holds the game's RAM, whatever build loads it) */
	keep_put(true);
	bool ok = retro_serialize(b + sizeof head, n);
	keep_put(false);
	const uint8_t *save = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
	if (!ok || (s && !save)) { free(b); return NULL; }
	if (s) memcpy(b + sizeof head + n, save, s);
	*size = sizeof head + n + s;
	return b;
}

/* A state is loaded: the patches the engine keeps in the RAM written again,
 * what follows the game's sound told */
static void loaded(void) {
	keep_put(false);
	sound_quiet_loaded();
	emu_sound_beside_loaded();
	save_mask_loaded();
}

/* A state from before 24 December 2026: the core ended a frame 68 lines after
 * the picture (gpsp-cyberworld.patch, main.c), in the middle of what BN6 did
 * for its next one, so the state holds that work half done. A CONTINUE took
 * it up again with the map's name still unwritten in the ROM's copy, read a
 * text of nothing but 0xFF and ended the game, each time anew. Its rest is
 * let go, a call of the BIOS with it: the game waits at its main loop's top,
 * as every state does now. (Not out of an interrupt being answered: that one
 * runs to its end.) */
static void let_half_a_frame_go(void) {
	enum { SP = 13, PC = 15, CPSR = 16, MODE = 17, SYSTEM = 0x10, SUPERVISOR = 0x13, OF_IRQ = 1, OF_SWI = 3, VCOUNT = 3 };
	uint32_t top[3];   /* (the interrupts' stack's, the BIOS's calls', the loop's own) */
	for (unsigned i = 0; i < 3; ++i) top[i] = emu_read32(BN6_STACK_TOPS + 4 * i);
	if (io_registers[VCOUNT] == EMU_H || (reg[MODE] != SYSTEM && reg[MODE] != SUPERVISOR) || reg_mode[OF_IRQ][SP - 8] != top[0]) return;
	reg_mode[OF_SWI][SP - 8] = top[1];
	reg[10] = BN6_TOOLKIT;
	reg[SP] = top[2];
	reg[PC] = BN6_MAIN_LOOP;
	reg[MODE] = SYSTEM;
	reg[CPSR] = (reg[CPSR] & 0xF0000000u) | 0x3F;   /* (Thumb, the system's mode, interrupts on) */
}

static bool state_from(const uint8_t *b, size_t size) {
	StateHead head;
	if (size < sizeof head) return false;
	memcpy(&head, b, sizeof head);
	size_t s = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
	/* (a state of mGBA's, another system's, is not one of gpSP's, nor one of the other BN6 cartridge) */
	if (head.magic != state_magic() || head.state != retro_serialize_size() || head.save != s ||
		size < sizeof head + head.state + head.save) return false;
	if (!retro_unserialize(b + sizeof head, head.state)) return false;
	let_half_a_frame_go();
	uint8_t *save = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
	if (s && save) memcpy(save, b + sizeof head + head.state, s);
	loaded();
	xchips_pack_ready(NULL);
	return true;
}

bool emu_save_state(const char *path) {
	size_t n = 0;
	uint8_t *b = ready ? state_bytes(&n) : NULL;
	if (!b) return false;
	char tmp[640];
	snprintf(tmp, sizeof tmp, "%s.tmp", path);
	FILE *f = fopen(tmp, "wb");
	bool ok = f && fwrite(b, 1, n, f) == n;
	if (f && fclose(f)) ok = false;
	free(b);
	if (ok) ok = cw_rename(tmp, path);
	else remove(tmp);
	platform_persist();
	return ok;
}

bool emu_save_state_queued(const char *path) {
	size_t n = 0;
	uint8_t *b = ready ? state_bytes(&n) : NULL;
	if (!b) return false;
	if (save_queue_file(path, b, n)) { platform_persist(); return true; }
	free(b);
	if (save_queue_holding()) { save_queue_spoil(); return false; }
	save_queue_wait();
	return emu_save_state(path);
}

bool emu_load_state(const char *path) {
	save_queue_wait();
	if (!ready) return false;
	FILE *f = fopen(path, "rb");
	if (!f) return false;
	fseek(f, 0, SEEK_END);
	long n = ftell(f);
	fseek(f, 0, SEEK_SET);
	uint8_t *b = n > 0 ? malloc((size_t)n) : NULL;
	bool ok = b && fread(b, 1, (size_t)n, f) == (size_t)n;
	fclose(f);
	ok = ok && state_from(b, (size_t)n);
	free(b);
	return ok;
}

size_t emu_state_size(void) { return ready ? retro_serialize_size() : 0; }
bool emu_state_save(void *state) { return ready && retro_serialize(state, retro_serialize_size()); }
bool emu_state_load(const void *state) {
	if (!ready || !retro_unserialize(state, retro_serialize_size())) return false;
	loaded();
	return true;
}

void *emu_snapshot(size_t *size) { return ready ? state_bytes(size) : NULL; }
bool emu_snapshot_load(void *bytes, size_t size) { return ready && bytes && state_from(bytes, size); }

#endif

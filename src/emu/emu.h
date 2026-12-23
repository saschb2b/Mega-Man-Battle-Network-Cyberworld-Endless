/* The embedded GBA core that runs the game's own code (docs/engine/emulation/). */
#ifndef CW_EMU_H
#define CW_EMU_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "free_space.h"   /* EMU_FREE and the plan of what goes past it */
#include "hook.h"
#include "picture_ink.h"

#define EMU_W 240
#define EMU_H 160
#define EMU_ROM_SIZE 0x1000000u  /* the in-memory ROM: the game, then free space (free_space.h) */

/* GBA key bits */
enum {
	KEY_A = 1 << 0, KEY_B = 1 << 1, KEY_SELECT = 1 << 2, KEY_START = 1 << 3,
	KEY_RIGHT = 1 << 4, KEY_LEFT = 1 << 5, KEY_UP = 1 << 6, KEY_DOWN = 1 << 7,
	KEY_R = 1 << 8, KEY_L = 1 << 9,
};

/* Starts the core on a private copy of the ROM (writes to ROM space patch
 * only that copy) and resets it to power-on. */
bool emu_init(const uint8_t *rom, size_t len);
/* mGBA's log for every core, quiet (emu_init sets it; the differential's
 * second core, guest.c, too), set once on the main thread:
 * its debug lines cost the page a console line each */
void emu_log_quiet(void);
bool emu_ready(void);
void emu_reset(void);
/* The cart's save RAM blank, as a new cart's: BN6's title then offers NEW
 * GAME alone. The boot's power-on takes it first: a BN6 save there (BN6's
 * own save runs at a Chip Trader's trade, and the core keeps its save RAM
 * across a reset and from one scene to the next) put the title's cursor
 * on CONTINUE, and every new run began as that played game. */
void emu_save_blank(void);

/* Runs one frame with these keys held. Where the core has a thread of
 * its own (emu_threaded), starts it: the next access to the core waits for
 * it, and emu_video shows the frame before until then. */
void emu_frame(uint32_t keys);
/* ... a frame of fast forward's batch (fast_forward.h): its picture not
 * drawn, as none shows it, and its sound not heard, but for the first of
 * its batch, joined to the last heard by a short crossfade, so the music
 * keeps its pitch as it plays faster. Covered: the engine's own picture
 * stands over the whole of it, the core draws none, and where the loop shows
 * the frame it counts as one all the same (emu_pictures) */
enum { EMU_FRAME_UNSHOWN = 1, EMU_FRAME_UNHEARD = 2, EMU_FRAME_COVERED = 4 };
void emu_frame_as(uint32_t keys, unsigned how);
/* A step run before each frame of BN6's core, its game's memory read and
 * written as the frame's own (an install's: BN4's Navis' sound pool,
 * xnavi_bn4_sounds.h); NULL none. One at a time. */
void emu_before_frame(void (*step)(void));
/* A step run after the core's frame is waited for and before the next is
 * begun, with the core idle: the only time a renderer's switch may be set
 * (emu_video_layer). One at a time. */
void emu_video_before_frame(void (*step)(void));
/* Draws video layer `id` (0 to 3 the backgrounds) or not from the next
 * frame on: a renderer's switch, never the game's state. Only in an
 * emu_video_before_frame step. */
void emu_video_layer(unsigned id, bool on);
/* whether video layer `id` is drawn: no emu_video_layer has switched it off */
bool emu_video_layer_shown(unsigned id);
/* A step after each frame the core ends, before the next begins (the
 * game's memory as the frame left it, the frame the drawing shows: on a
 * system whose core runs the next frame beside the drawing, the drawing's
 * own reads would wait for that one) */
void emu_after_frame(void (*step)(void));
bool emu_threaded(void);
/* Waits for a frame the core runs on its own thread: what its hooks left
 * is the main thread's to read after it. */
void emu_sync(void);
/* Set while a frame is drawn: a read of the game then, with the core on a
 * thread of its own, waits for the next frame (counted in emu_draw_waits,
 * which the frame log shows). */
extern bool emu_drawing;
extern int emu_draw_waits;
/* ... and since the start, for the state in words (`drawwaits`): a scenario
 * with the core on its own thread holds it at 0 (issue #897) */
extern unsigned emu_draw_waits_all;
/* ... the part of the drawing under way (frame_log_part's name, NULL none),
 * and the last a read waited in */
extern const char *emu_draw_part, *emu_draw_waited;
/* Ends the core's thread, before the program ends. */
void emu_quit(void);
/* The last frame, 240x160 pixels, R in the low byte (SDL ABGR8888). */
const uint32_t *emu_video(void);
/* ... in the picture's own pixels (picture_ink.h): the same ones on mGBA,
 * and on a PSP the 16 bit ones its core drew */
const PictureInk *emu_video_inks(void);
/* The pictures the core has made so far (a frame unshown makes none):
 * one more where emu_video has a new one (lcd_frame.h blends each once) */
uint32_t emu_pictures(void);
/* The last frame on the canvas at (x, y), as the player sees it: the
 * town's hour, a liberation's panels and the GBA's screen on it
 * (emu_picture.c) */
void emu_picture_draw(int x, int y);
/* ... while it is drawn, its pixels as emu_video's, to draw into; made when
 * first asked for, so what has nothing to draw does not ask */
uint32_t *emu_picture_pixels(void);
/* ... for a drawing that paints every one of them over: the buffer as it is,
 * the picture not put into it first */
uint32_t *emu_picture_blank(void);
/* ... the same picture in its own pixels (picture_ink.h: a PSP's are 16
 * bits), for what lays whole colours on it. Each call may move the other
 * one's: a pointer lasts until the other is asked for */
PictureInk *emu_picture_inks(void);
/* Its own pixels again over what the engine drew on it since, at the same
 * (x, y): those `mask` names (240x160, non-zero) inside `box`, 64x64 at
 * most. MegaMan in front of somebody of ours (patrol_floor.c) */
struct SDL_Rect;
void emu_picture_front(int x, int y, const struct SDL_Rect *box, const uint8_t *mask);
/* The layers drawn separately by the PET or the 3DS, before the frame. */
void emu_picture_prepare(void);
/* The town's hour on `n` colours of the world (0x..BBGGRR), as the picture takes it (voxel mode's, voxel_scene.c) */
void emu_picture_tint_world(uint32_t *px, int n);
/* Another core's sound (a struct mCore: the differential's, guest.c) into the
 * same ring BN6's plays from, and the rate it is played at. */
void emu_audio_from(void *core);
/* ... or its sound let go, for frames run ahead unseen */
void emu_audio_drop_from(void *core);
/* The ring's place on the sound's timeline: the samples written into it so
 * far (issue #167, the Arena's rollback), and the ring cut back to such a
 * mark: what is not yet played after it replaced by what is written next,
 * and where some was played already, as much of what is written next
 * skipped, so that the sound stays on its timeline */
uint64_t emu_audio_mark(void);
void emu_audio_rewind(uint64_t mark);
int emu_audio_out_rate(void);
/* The run's core's mean frame cost in ms since the start, and how many
 * frames that is (0: none yet): the Arena's window before a system's first
 * NetBattle (arena_window.h) */
double emu_core_frame_ms(unsigned *frames);
/* The ring the sound plays from, made where BN6's core has not made it (the
 * Arena's cores, src/online/arena_pair.c, play through it with none) */
void emu_audio_open(void);

/* Bus access (ROM, EWRAM, IWRAM, IO, palette, VRAM, OAM). */
/* `len` bytes from `addr` on (the video memory, voxel_scene.c) */
/* The game's own memory at `a`, `len` bytes of it read in place (the RAM,
 * the palette, VRAM, OAM; NULL elsewhere or past them, or with no core):
 * good until the next frame begins, for a read too large to copy each frame */
const uint8_t *emu_memory(uint32_t a, uint32_t len);
void emu_read_bytes(uint32_t addr, uint8_t *out, uint32_t len);
uint8_t emu_read8(uint32_t addr);
uint16_t emu_read16(uint32_t addr);
uint32_t emu_read32(uint32_t addr);
/* (each write an installer's while it installs: claims.h) */
void emu_write8(uint32_t addr, uint8_t v);
void emu_write32(uint32_t addr, uint32_t v);
void emu_write(uint32_t addr, const void *data, size_t len);
/* ... what the game reads there and never runs, an NPC's script moved every
 * frame: on gpSP the translated code stands, which any other write into the
 * ROM copy drops, and making it anew takes a PSP two frames' time */
void emu_write_data(uint32_t addr, const void *data, size_t len);
/* A local soundtrack may differ between editions. Record the shared row
 * for both link cores, or NULL for data only the local row points to. */
void emu_write_audio(uint32_t addr, const void *data, const void *shared, size_t len);
/* An I/O register written as the game's own store writes it (the sound's:
 * the game's music given back, music_carry.h), which emu_write leaves
 * alone */
void emu_io_write8(uint32_t addr, uint8_t v);
void emu_io_write32(uint32_t addr, uint32_t v);
/* A byte of the core's ROM copy (patched, grown past the player's ROM:
 * free_space.h), read at once, with no wait for a frame in flight: the
 * sound's thread's, while the core holds still (the game's music carried,
 * mp2k_game_rom); 0 without a core or outside the cartridge */
uint8_t emu_rom_byte(uint32_t addr);
/* The core's ROM copy as its installs left it, `size` bytes (EMU_ROM_SIZE;
 * 0xFF past it), each hook's original instruction where its BKPT stands
 * (hook_originals): the shared dive's party core's ROM (party_core.c) */
bool emu_rom_clean(uint8_t *out, size_t size);

/* A hook on the game's code (hook.h; docs/engine/emulation/hooks.md), set
 * between frames: on the Thumb instruction at addr, an answer hook or an
 * event hook queuing `kind` (its instruction claimed: claims.h); and taken
 * off. */
bool emu_hook(uint32_t addr, EmuHook fn, void *user);
bool emu_hook_event(uint32_t addr, int kind);
void emu_unhook(uint32_t addr);
/* The events the hooks queued in the frames run since the last call,
 * oldest first: how many. */
int emu_hook_events(HookEvent *out, int max);

/* Save states in the data directory (made on the device, never shipped). */
bool emu_save_state(const char *path);
/* As emu_save_state, its file written by the save queue (save_queue.h) */
bool emu_save_state_queued(const char *path);
bool emu_load_state(const char *path);
/* ... and the core's raw state in memory (emu_state_size bytes, 0 without a
 * core), no file and no flash save: a rollback's (--dev rollbench) */
size_t emu_state_size(void);
bool emu_state_save(void *state);
bool emu_state_load(const void *state);
/* The core's whole state in memory with the cart's flash save in it, as a
 * checkpoint's file holds it (malloc'd, `size` its bytes; NULL where the
 * core gave none), and put back: a test battle's snapshot (lab_battle.h) */
void *emu_snapshot(size_t *size);
bool emu_snapshot_load(void *bytes, size_t size);

/* RAM the engine keeps patched, where the game copies code into it from a
 * ROM image the engine patched the same way (IWRAM's routines, copied as
 * the game powers on): `len` bytes (64 at most) at `addr`, the game's own
 * `was` and the engine's `now`. Made the engine's now and after each state
 * is loaded, whatever they read: a state another build saved may hold that
 * build's patch, which calls where its code lay (issue #482). A state's
 * file is saved with the game's own there, so it holds the game's RAM and
 * loads in any build, with the patch or without. False where there is no
 * core or no room. */
bool emu_keep(uint32_t addr, const void *was, const void *now, size_t len);

/* Stereo 16-bit samples at the given rate, pulled by the audio device.
 * Returns the frames written; silence fills the rest. */
int emu_audio_read(int16_t *out, int frames);
/* (emu_sound.c) For the frame log, since the last call: the device's reads the ring could
 * not fill (each padded with silence, a crack heard), the frames of silence,
 * and the least the ring held as a read began (-1: none read) */
void emu_sound_dry(int *reads, int *silence, int *least);
void emu_audio_rate(int rate);

#endif

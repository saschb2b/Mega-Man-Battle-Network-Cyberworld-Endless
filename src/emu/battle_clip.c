/* A run's battle kept through RESULT, or through GAME OVER to the run's
 * summary. Rendering runs only on request, a few frames at a time. */
#include "game.h"

#include "battle_tape.h"
#if CW_BATTLE_CLIPS
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "android_call.h"
#include "arena_pair.h"
#include "bn6.h"
#include "bn6_battler.h"
#include "clip_card.h"
#include "clip_video.h"
#include "compat.h"
#include "controls_prompt.h"
#include "director.h"
#include "ds_follow.h"
#include "effects_ds.h"
#include "emu.h"
#include "gfx.h"
#include "music_ds.h"
#include "pet_look.h"
#include "platform.h"
#include "rom.h"
#include "sound_heard.h"

static struct {
	enum { EMPTY, PLAYING, READY, SAVING, SAVED, RETRY, UNAVAILABLE } state;
	bool loss, summary, shareable, plain_audio;
	ArenaCoreSnap *snap;
	unsigned frames, at, blanks, result_frames, cards;
	ClipMatch match;
	struct mCore *player;
	DsFollow music;
	uint32_t *pixels;
	ClipVideo *video;
	FILE *file;
	char path[640];
} C;

static bool close_file(bool keep) {
	if (C.video && !clip_video_end(C.video, keep)) keep = false;
	C.video = NULL;
	if (C.file) {
		if (fclose(C.file)) keep = false;
		if (!keep) remove(C.path);
		C.file = NULL;
	}
	arena_core_free(C.player);
	C.player = NULL;
	free(C.pixels);
	C.pixels = NULL;
	return keep;
}

static void forget(void) {
	free(C.match.shot);
	C.match.shot = NULL;
	tape_drop();
	arena_core_snap_free(C.snap);
	C.snap = NULL;
}

void battle_clip_close(void) {
	if (C.state == EMPTY) return;
	emu_sync();
	close_file(false);
	forget();
	memset(&C, 0, sizeof C);
}

static void begin(void) {
	struct mCore *core = tape_source();
	C.state = PLAYING;
	C.snap = arena_core_snap_new(core);
	if (!C.snap || !arena_core_snap_save(core, C.snap)) { forget(); return; }
	C.match.duel = director_duel_display();
	tape_begin(core, C.match.duel.target != 0);
}

static void finish(bool lost) {
	C.frames = C.snap ? tape_finish() : 0;
	C.state = C.frames ? READY : UNAVAILABLE;
	C.loss = lost;
	if (lost && C.match.duel.active) C.match.finish.result = DUEL_DELETED;
	if (!C.frames) forget();
}

void battle_clip_watch(bool active, bool deleted) {
	if (deleted && C.state != EMPTY) {
		if (C.state == PLAYING || tape_live) finish(true);
		C.summary = true;
		return;
	}
	if (!active) {
		if (!C.summary) battle_clip_close();
		return;
	}
	if (emu_read8(BN6_GAMESTATE) != BN6_SUB_BATTLE) return;
	if (C.state == EMPTY) begin();
	int phase = emu_read8(BN6_BATTLE_PHASE);
	if (C.state == PLAYING && C.snap) {
		clip_match_read(&C.match, phase);
		if (C.match.duel.target) {
			DuelDisplay race = director_duel_display();
			tape_clock(race.elapsed, race.hit);
		}
	}
	if (phase != BN6_PHASE_RESULTS) return;
	int result = emu_read8(BN6_BATTLE_RESULT);
	if (C.state == PLAYING && result == BN6_RESULT_LOST) finish(true);
	/* Let the rank and victory music play into the clip. Save can stop
	 * it earlier, and waiting on RESULT never adds more than two seconds. */
	if (C.state == PLAYING && result == BN6_RESULT_WON) {
		if (C.match.duel.active) C.match.finish = director_duel_finish(true, false);
		C.state = READY;
	}
	if (C.state == READY && !C.frames && (++C.result_frames >= 120 || !C.snap)) finish(false);
}

static bool open_file(void) {
	char dir[544], when[32];
	snprintf(dir, sizeof dir, "%s/replays", g_data_dir);
	if (cw_mkdir(dir) && errno != EEXIST) return false;
	time_t now = time(NULL);
	const struct tm *tm = localtime(&now);
	if (!tm || !strftime(when, sizeof when, "%Y%m%d-%H%M%S", tm)) return false;
	for (unsigned i = 0; i < 1000; ++i) {
		snprintf(C.path, sizeof C.path, "%s/%s-%s-%03u.mov", dir, C.loss ? "loss" : "win", when, i);
		C.file = fopen(C.path, "wbx");
		if (C.file) return (C.video = clip_video_open(C.file, C.player, !C.plain_audio)) != NULL;
		if (errno != EEXIST) break;
	}
	return false;
}

static void hook_met(uint32_t pc, uint32_t r0) { effects_ds_met(DS_EFFECTS_OF_CLIP, pc, r0); }

static bool start_export(void) {
	emu_sync();
	C.at = C.blanks = C.cards = 0;
	C.pixels = calloc(EMU_W * EMU_H, sizeof *C.pixels);
	if (!C.pixels) return false;
	C.player = arena_core_new(R.data, ROM_SIZE, C.pixels, false);
	ds_follow_reset(&C.music, DS_OF_CLIP);
	effects_ds_reset(DS_EFFECTS_OF_CLIP);
	tape_watch(hook_met);
	return C.player && tape_rewind(C.player) && arena_core_snap_load(C.player, C.snap) && open_file();
}

/* The white lead-in can last over a second. Ignore alpha and small
 * differences in the whites until the field starts to show through. */
static bool blank(void) {
	uint32_t first = C.pixels[0] & 0x00ffffff;
	bool uniform = true, white = true;
	for (int i = 0; i < EMU_W * EMU_H; ++i) {
		uint32_t p = C.pixels[i] & 0x00ffffff;
		if (p != first) uniform = false;
		if ((p & 0x00e0e0e0) != 0x00e0e0e0) white = false;
		if (!uniform && !white) return false;
	}
	return true;
}

/* The PET draws RGBA8888. Swap just the clock's rectangle into that
 * order and back so its translucent panel blends with this battle. */
static void swap_clock(void) {
	for (int y = DUEL_Y; y < DUEL_Y + DUEL_H; ++y) {
		uint32_t *p = C.pixels + y*EMU_W + DUEL_X;
		for (int x = 0; x < DUEL_W; ++x) p[x] = SDL_Swap32(p[x]);
	}
}

static void race_clock(DuelDisplay race) {
	if (!race.elapsed) return;
	swap_clock();
	gfx_draw_into(C.pixels + DUEL_Y*EMU_W + DUEL_X, DUEL_W, DUEL_H, EMU_W * sizeof *C.pixels);
	director_draw_race(0, 0, race);
	gfx_draw_into(NULL, 0, 0, 0);
	swap_clock();
}

static void player_read(uint32_t addr, uint8_t *out, uint32_t size) { arena_core_read(C.player, addr, out, size); }

/* Double Team DS's effects and song over the frame's sound: the core begins
 * none of the first and plays its copy of the other unheard, as the game
 * did (audio.h, effects_ds_install, music_ds_frame) */
static void ds_sound(int16_t *samples, int n) {
	effects_ds_mix(DS_EFFECTS_OF_CLIP, samples, n);
	DsCopy copy;
	ds_copy_read(&copy, player_read);
	ds_follow(&C.music, DS_OF_CLIP, &copy, music_ds_of(copy.header));
	int m = sound_heard_music(), e = sound_heard_effects();
	ds_song_mix(DS_OF_CLIP, samples, n, sound_heard_share(m, m > e ? m : e));
}

/* One picture per two GBA frames. Test the original before stamping it,
 * or even a solid white lead-in would have something on it. */
static bool export_frame(void) {
	if (C.cards < CLIP_INTRO || C.at == C.frames) {
		if (!clip_card_write(C.video, C.pixels, &C.match, C.cards++)) return false;
		if (C.cards == CLIP_INTRO) memset(C.pixels, 0, EMU_W * EMU_H * sizeof *C.pixels);
		return true;
	}
	DuelDisplay race = C.match.duel;
	if (!tape_step(&race.elapsed, &race.hit) || !clip_video_audio(C.video, ds_sound)) return false;
	++C.at;
	if (C.at % 2 && C.at < C.frames) return true;
	bool first = C.at <= C.blanks + 2;
	bool skip = first && blank();
	if (skip) C.blanks = C.at;
	else {
		race_clock(race);
		clip_watermark(C.pixels);
	}
	return C.blanks < C.frames && clip_video_picture(C.video, skip ? NULL : C.pixels, first, C.at == C.frames);
}

/* Bound the card animation too so Cancel works even on a short clip. */
static bool export_step(void) {
	uint64_t end = SDL_GetPerformanceCounter() + SDL_GetPerformanceFrequency() / 100;
	do {
		if (!export_frame()) return false;
	} while (C.cards < CLIP_CARDS && SDL_GetPerformanceCounter() < end);
	return true;
}

static bool offered(bool summary) {
	return C.state >= READY && C.summary == summary;
}

bool battle_clip_update(bool summary) {
	if (!offered(summary)) return false;
	if (C.state == SAVING) {
		if (btn_pressed(BTN_B)) { close_file(false); C.state = READY; }
		else if (!export_step()) { close_file(false); C.state = RETRY; }
		else if (C.cards == CLIP_CARDS) {
			if (close_file(true)) {
				C.state = SAVED;
#ifdef __ANDROID__
				C.shareable = android_call_bool_string("canShareReplay", C.path);
#endif
				printf("battle clip: %u frames saved to %s\n", C.frames, C.path);
				forget();
			} else C.state = RETRY;
		}
		/* If the phone's encoder failed mid-export, Retry save can
		 * still deliver the movie with uncompressed sound. */
		if (C.state == RETRY) C.plain_audio = true;
		return true;
	}
	if (!btn_pressed(BTN_SELECT) || btn_held(BTN_START)) return false;
#ifdef __ANDROID__
	/* The file is closed. Returning from the chooser keeps this RESULT
	 * and the same movie available, even after cancelling. */
	if (C.state == SAVED && C.shareable) {
		C.shareable = android_call_bool_string("shareReplay", C.path);
		return true;
	}
#endif
	if (C.state != READY && C.state != RETRY) return false;
	if (tape_live) {
		emu_sync();
		finish(C.loss);
		if (!C.frames) return true;
	}
	if (start_export()) C.state = SAVING;
	else { close_file(false); C.state = RETRY; }
	return true;
}

int battle_clip_draw(int x, int y, bool summary) {
	if (!offered(summary)) return 0;
	const char *action = C.state == RETRY ? "Retry save" : "Save video";
	const char *note = C.state == SAVED ? "Saved in Navi Log" : C.state == UNAVAILABLE ? "No replay" : NULL;
#ifdef __ANDROID__
	if (C.state == SAVED && C.shareable) {
		note = NULL;
		action = "Share video";
	}
#endif
	char progress[32];
	if (C.state == SAVING) {
		unsigned done = C.at + 2 * C.cards;
		snprintf(progress, sizeof progress, "Saving %u%%", (unsigned)(100ull * done / (C.frames + 2 * CLIP_CARDS)));
		note = progress;
	}
	int w = note ? look_caps_width(note) + 8 : control_tag_width(BTN_SELECT, action);
	int cancel = C.state == SAVING ? control_tag_width(BTN_B, "Cancel") + 4 : 0;
	int saved = C.state == SAVED && !note ? look_caps_width("Saved") + 12 : 0;
	int total = w + cancel + saved;
	int left = summary ? x : x + (EMU_W - total) / 2;
	if (saved) look_tag(left, y, saved - 4, 7, "Saved", LOOK_BAND);
	if (note) look_tag(left, y, w, 7, note, LOOK_BAND);
	else control_tag(left + saved + w, y, BTN_SELECT, action);
	if (cancel) control_tag(left + w + cancel, y, BTN_B, "Cancel");
	return total;
}

void battle_clip_describe(FILE *f) {
	static const char *const names[] = { "none", "playing", "ready", "saving", "saved", "retry", "unavailable" };
	fprintf(f, "clip %s\nclipframes %u\n", names[C.state], C.frames - C.blanks);
}

#else
void battle_clip_close(void) {}
void battle_clip_watch(bool active, bool deleted) {}
bool battle_clip_update(bool summary) { return false; }
int battle_clip_draw(int x, int y, bool summary) { return 0; }
void battle_clip_describe(FILE *f) {}
#endif

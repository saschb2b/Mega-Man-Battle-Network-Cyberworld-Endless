/* run_music.h. */
#include "run_music.h"

#include "bass_field.h"
#include "bn6.h"
#include "cinema.h"
#include "den.h"
#include "director.h"
#include "director_hold.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "jukebox.h"
#include "jukebox_draw.h"
#include "pet_look.h"
#include "pet_player.h"
#include "pixfont.h"
#include "platform.h"
#include "song_table.h"
#include "sound_heard.h"
#include "sound_quiet.h"

#define RISE 24          /* frames a song held in its middle takes to its full level again */
#define PILL_FRAMES 170  /* the pill's time over the map, */
#define PILL_SEEN 60     /* ... and enough of it to have been read */
#define PILL_TOP 3       /* its row, beside MegaMan's HP, and the one under it where something else has the corner */
#define PILL_UNDER 19
#define PILL_BARS 3
#define PILL_BAR_MOST 7

static struct {
	uint32_t under;    /* the layer's song it plays in place of, by its header in the game: kept until the game's player leaves it, which may be past its layer; 0 none */
	bool plays;        /* ... and it sounds */
	int rise;          /* frames of RISE since it went on */
	int opened;        /* the song on as the Jukebox opened */
	uint32_t layer;    /* the layer whose arrival the pill has told, by its seed */
	/* the pill */
	int song, t;       /* what it names (-1 nothing), the frames it has shown */
	int y;             /* its row, as it came up */
	bool next;         /* ... told at home, of the run to come */
	uint8_t bar[PILL_BARS];   /* its level meter's columns, in pixels */
	uint64_t frame;    /* the platform's frame it was last counted at */
} M = { .song = -1, .opened = -1 };

/* the header of the layer's song in the game where the PET's may take its place, 0 where it may not */
static uint32_t layer_song_here(void) {
	if (!director_on_layer() || !D.song || bass_layer()) return 0;
	return emu_read32(song_entry_bus(D.song));
}

/* the game's fade on its song, in 256ths of its level: MP2K's, 16 off
 * (or on, its bit 1 set) every few frames, its two low bits flags */
static int fade_level(void) {
	if (!emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OI)) return SOUND_SHARE_ALL;
	int v = emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OV) & ~3;
	return v < SOUND_SHARE_ALL ? v : SOUND_SHARE_ALL;
}

static void tell(int song, bool next) {
	M.song = song;
	M.next = next;
	M.t = 0;
}

/* a frame of the song: its pill where its mode has gone on to another */
static void go_on(void) {
	if (pet_player_frame()) tell(pet_player()->song, false);
}

/* What the game's player does, the PET's after it */
static void follow(void) {
	uint32_t now = emu_read32(BN6_MUSIC_PLAYER);
	bool on = pet_player()->song >= 0 && sound_heard_music() > 0;
	uint32_t layers = on ? layer_song_here() : 0;
	/* (home reached: a song of the same number there is home's) */
	bool home = !director_on_layer() && seen.on_map && !seen.fade && !D.warping;
	if (layers && now == layers) M.under = layers;
	else if (!on || home || now != M.under) M.under = 0;
	sound_quiet_song_away(layers, M.under);
	M.plays = M.under && !(emu_read32(BN6_MUSIC_STATUS) & BN6_MUSIC_STOPPED);
}

/* ---- the pill: a note, the song's name and its level, once it comes on ---- */

static int pill_width(void) {
	int name = pixfont_width(jukebox_songs[M.song].title, 1);
	return M.next ? 16 + look_caps_width(jukebox_next_label) + name : 24 + PILL_BARS * 3 + name;
}

static int pill_x(void) { return (CORE_W - pill_width()) / 2; }

/* the picture's top row has room for it, left of a corner note and of a dark layer's gauge */
static bool top_clear(void) {
	int note = CORE_W - cinema_note_width(), corner = director_board_corner();
	return pill_x() + pill_width() <= (note < corner ? note : corner);
}

/* The song sounding, or told of at home, and the map clear for it: nothing of the game's or ours over it or in its place */
static bool pill_clear(void) {
	return (M.plays || M.next) && director_cover() == COVER_NONE && !D.arrival_hold && !seen.counts_a && !den.show_find &&
		!den.arrival.visible && (M.y != PILL_TOP || top_clear());
}

/* its level meter: each column the loudest of its tracks, falling a pixel every other frame */
static void pill_bars(void) {
	const PetPlayer *pl = pet_player();
	for (int b = 0; b < PILL_BARS; ++b) {
		int loud = 0;
		for (int i = b; i < pl->tracks; i += PILL_BARS)
			if (pl->levels[i] > loud) loud = pl->levels[i];
		int to = 1;
		while (to < PILL_BAR_MOST && loud * PILL_BAR_MOST * PILL_BAR_MOST > to * to * 255) ++to;
		if (to >= M.bar[b]) M.bar[b] = (uint8_t)to;
		else if (M.t & 1) --M.bar[b];
	}
}

/* Up once MegaMan can walk (a layer's arrival and its words done), counted
 * while the map is clear for it, once a frame shown; one a battle or a
 * screen cuts short starts over after it */
static void pill_frame(void) {
	if (M.song < 0 || M.frame == P.frame) return;
	M.frame = P.frame;
	if (!M.t) {
		if (bn6_held()) return;
		M.y = top_clear() ? PILL_TOP : PILL_UNDER;
	}
	if (!pill_clear()) {
		if (M.t > PILL_SEEN) M.song = -1;
		M.t = 0;
		return;
	}
	pill_bars();
	if (++M.t >= PILL_FRAMES) M.song = -1;
}

void run_music_draw(void) {
	if (M.song < 0 || !M.t || !pill_clear()) return;
	int left = PILL_FRAMES - M.t, a = M.t < 8 ? M.t * 255 / 8 : left < 16 ? left * 255 / 16 : 255;
	int w = pill_width(), x = P.core_x + pill_x(), y = P.core_y + M.y - (M.t < 8 ? (8 - M.t) / 2 : 0);
	platform_detail_begin();
	cinema_note_frame(x, y, w, a);
	SDL_Color gold = LOOK_GOLD, white = LOOK_TEXT, dim = LOOK_SHADE, none = { 0 };
	gold.a = white.a = dim.a = (Uint8)a;
	if (M.next) look_caps(x + 5, y + 4, jukebox_next_label, gold, none);
	else jukebox_note(x + 5, y + 2, gold);
	pixfont_draw(x + (M.next ? 11 + look_caps_width(jukebox_next_label) : 14), y + 3, jukebox_songs[M.song].title, white, none, PIXFONT_LEFT, 1);
	for (int b = 0; !M.next && b < PILL_BARS; ++b) {
		int bx = x + w - 4 - 3 * (PILL_BARS - b), foot = y + 3 + PIXFONT_CAP;
		fill_rect(bx, foot - PILL_BAR_MOST, 2, PILL_BAR_MOST, dim);
		fill_rect(bx, foot - M.bar[b], 2, M.bar[b], gold);
	}
}

/* ---- the frame ---- */

void run_music_frame(void) {
	/* (the frame whose keys opened the Jukebox: its song is heard there) */
	if (jukebox_shown()) return;
	den_music_load();
	bool was = M.plays;
	follow();
	if (M.plays && !was) M.rise = pet_player()->frames ? 0 : RISE;
	pet_player_heard(M.plays);
	if (M.plays) {
		if (M.rise < RISE) ++M.rise;
		pet_player_follow(fade_level() * M.rise / RISE, emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_TEMPO_U));
		if (M.layer != run.layer_seed) {
			M.layer = run.layer_seed;
			tell(pet_player()->song, false);
		}
		go_on();
	}
	pill_frame();
}

void run_music_held(void) {
	if (M.plays && sound_heard_music() > 0) go_on();
}

void run_music_opened(void) { M.opened = pet_player()->song; }

void run_music_closed(void) {
	follow();
	M.rise = RISE;
	pet_player_heard(M.plays);
	int song = pet_player()->song;
	if (song == M.opened) return;
	if (M.plays) M.layer = run.layer_seed;
	/* (turned off, the music off, or a layer that keeps its own: nothing to name) */
	if (song >= 0 && (M.plays || (D.town && sound_heard_music() > 0))) tell(song, D.town);
	else M.song = -1;
}

void run_music_rest(void) {
	if (!M.plays && !M.under) return;
	M.plays = false;
	M.under = 0;
	pet_player_heard(false);
	sound_quiet_song_away(0, 0);
}

bool run_music_plays(void) { return M.plays; }

void run_music_describe(FILE *f) {
	static const char *const games[JUKE_GAMES] = { "bn6", "bn5", "bn4" };
	int song = pet_player()->song;
	if (song < 0) fprintf(f, "runmusic none\n");
	else fprintf(f, "runmusic %s:%02X %s pill %d\n", games[jukebox_songs[song].game], jukebox_songs[song].song, M.plays ? "plays" : "held", M.song < 0 ? 0 : M.t);
}

void run_music_leave(void) {
	run_music_rest();
	sound_quiet_song_away(0, 0);
	pet_player_shut();
	M = (__typeof__(M)){ .song = -1, .opened = -1 };
}

/* jukebox.h. */
#include "jukebox.h"

#include <SDL.h>
#include <stdio.h>
#include <string.h>

#include "album.h"
#include "audio.h"
#include "buttons.h"
#include "compat.h"
#include "game.h"
#include "jukebox_draw.h"
#include "jukebox_text.h"
#include "pet_look.h"
#include "pet_player.h"
#include "platform.h"
#include "rom.h"
#include "sound_heard.h"

#define SECTIONS_MOST (JUKE_GAMES * JUKE_KINDS)

static struct {
	bool shown, letting_go;
	const uint32_t *songs;
	const JukeSong *chosen;
	struct { uint8_t game, kind; } sec[SECTIONS_MOST];
	int nsec, section;
	int at, top;
	JukeView v;
} J;

_Static_assert(JUKE_GAMES == 1 + XROM_COUNT && JUKE_BN5 == 1 + XROM_BN5_DS_US && JUKE_BN4 == 1 + XROM_BN4_RED_SUN_US,
	"Albums use the cartridge mask in rom.h");

unsigned jukebox_games(void) { return roms_loaded(); }

static bool found(int i) { return !J.songs || J.songs[album_slot(&jukebox_songs[i])] != 0; }

/* the sections of the games there, each with a song, by game then kind */
static void sections_find(unsigned games) {
	J.nsec = 0;
	for (int g = 0; g < JUKE_GAMES; ++g) {
		if (!(games & (1u << g))) continue;
		for (int k = 0; k < JUKE_KINDS && J.nsec < SECTIONS_MOST; ++k)
			for (int i = 0; i < jukebox_song_count; ++i)
				if (found(i) && jukebox_songs[i].game == g && jukebox_songs[i].kind == k) {
					J.sec[J.nsec].game = (uint8_t)g;
					J.sec[J.nsec++].kind = (uint8_t)k;
					break;
				}
	}
}

/* section s's songs, in their order, into rows: how many */
static int section_rows(int s, int *rows) {
	if (s < 0 || s >= J.nsec) return 0;
	int n = 0;
	for (int i = 0; i < jukebox_song_count && n < JUKE_SECTION_MOST; ++i)
		if (found(i) && jukebox_songs[i].game == J.sec[s].game && jukebox_songs[i].kind == J.sec[s].kind) rows[n++] = i;
	return n;
}

static int section_of(int song) {
	for (int s = 0; s < J.nsec; ++s)
		if (jukebox_songs[song].game == J.sec[s].game && jukebox_songs[song].kind == J.sec[s].kind) return s;
	return -1;
}

/* the song the PET plays, -1 none: none of the garden's cabinet's, whose
 * songs play in the meadow */
static int playing(void) { return J.v.garden ? -1 : pet_player()->song; }

/* the cursor on `song`'s row, where the album has it */
static void find_row(int song) {
	if (song < 0 || !found(song) || section_of(song) < 0) return;
	int rows[JUKE_SECTION_MOST];
	J.section = section_of(song);
	int n = section_rows(J.section, rows);
	for (int r = 0; r < n; ++r)
		if (rows[r] == song) J.at = r;
}

/* ---- the screen ---- */

static void cursor_to(int at, int n) {
	J.at = at < 0 ? 0 : at >= n ? n - 1 : at;
	if (J.at < J.top) J.top = J.at;
	if (J.at >= J.top + JUKE_ROWS) J.top = J.at - JUKE_ROWS + 1;
}

static void turn(int by) {
	if (J.nsec < 2) return;
	J.section = (J.section + by + J.nsec) % J.nsec;
	int rows[JUKE_SECTION_MOST], n = section_rows(J.section, rows);
	J.at = J.top = 0;
	for (int r = 0; r < n; ++r)
		if (rows[r] == playing()) J.at = r;
	cursor_to(J.at, n);
	audio_sfx(SFX_SELECT);
}

static void mode_next(void) {
	pet_player_mode_next();
	audio_sfx(SFX_SELECT);
}

/* (what plays stays on: whoever opened it has it heard on, or held) */
static void close_it(void) {
	int rows[JUKE_SECTION_MOST], n = section_rows(J.section, rows);
	if (n) pet_player_keep(rows[J.at < n ? J.at : 0]);
	audio_pet_asked(false);
	J.shown = false;
	J.letting_go = true;
	platform_picture_taps(false);
	audio_sfx(SFX_DESC_CLOSE);
}

/* The cabinet returns a recording to the meadow. The PET itself plays
 * songs on its own screen, and stops the one it plays. */
static void select_song(int index) {
	if (!J.v.garden) {
		bool stop = index == playing();
		pet_player_play(stop ? -1 : index);
		if (stop) audio_sfx(SFX_CANCEL);
		return;
	}
	J.chosen = &jukebox_songs[index];
	close_it();
}

const JukeSong *jukebox_take(void) {
	const JukeSong *song = J.chosen;
	J.chosen = NULL;
	return song;
}

static bool inside(SDL_Rect r, int x, int y) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; }

/* a tap on the picture: a row plays, the arrows turn, the panel below the player changes mode */
static void taps(const int *rows, int n) {
	int x, y;
	if (!platform_tap(&x, &y)) return;
	x -= P.core_x;
	y -= P.core_y;
	for (int i = 0; i < JUKE_ROWS && J.top + i < n; ++i)
		if (inside(jukebox_row_rect(i), x, y)) { cursor_to(J.top + i, n); select_song(rows[J.at]); return; }
	for (int r = 0; r < 2; ++r)
		if (inside(jukebox_turn_rect(r), x, y)) { turn(r ? 1 : -1); return; }
	if (n && !J.v.garden && inside(jukebox_mode_rect(), x, y)) mode_next();
}

static void keys(const int *rows, int n) {
	if (btn_repeat(BTN_UP) && J.at > 0) { cursor_to(J.at - 1, n); audio_sfx(SFX_CURSOR); }
	else if (btn_repeat(BTN_DOWN) && J.at < n - 1) { cursor_to(J.at + 1, n); audio_sfx(SFX_CURSOR); }
	if (btn_pressed(BTN_L | BTN_LEFT)) { turn(-1); return; }
	if (btn_pressed(BTN_R | BTN_RIGHT)) { turn(1); return; }
	if (n && !J.v.garden && btn_pressed(BTN_START | BTN_SELECT)) mode_next();
	if (btn_pressed(BTN_A) && n) select_song(rows[J.at]);
	else if (btn_pressed(BTN_B)) close_it();
}

/* the view the draw reads */
static void view(const int *rows, int n) {
	JukeView *v = &J.v;
	++v->t;
	v->game = n ? J.sec[J.section].game : 0;
	v->section = n ? jukebox_kind_names[J.sec[J.section].kind] : NULL;
	v->section_at = J.section;
	v->sections = J.nsec;
	memcpy(v->rows, rows, (size_t)n * sizeof *rows);
	v->n = n;
	v->at = J.at;
	v->top = J.top;
	const PetPlayer *pl = pet_player();
	v->playing = playing();
	v->mode = pl->mode;
	v->seconds = v->playing >= 0 ? pl->frames / 60 : 0;
	v->loops = v->playing >= 0 ? pl->loops : 0;
	v->tracks = v->playing >= 0 ? pl->tracks : 0;
	memcpy(v->levels, pl->levels, sizeof v->levels);
}

void jukebox_open(const uint32_t *songs, bool garden) {
	J.songs = songs;
	unsigned games = jukebox_games();
	sections_find(games);
	J.shown = true;
	J.section = J.at = J.top = 0;
	memset(&J.v, 0, sizeof J.v);
	J.chosen = NULL;
	J.v.garden = garden;
	J.v.found = album_count(songs, games);
	J.v.total = album_count(NULL, games);
	for (int g = 0; g < JUKE_GAMES; ++g) {
		J.v.owned[g] = album_count(songs, games & (1u << g));
		J.v.available[g] = album_count(NULL, games & (1u << g));
	}
	find_row(playing() >= 0 ? playing() : pet_player_row());
	int rows[JUKE_SECTION_MOST], n = section_rows(J.section, rows);
	J.top = 0;
	if (n) cursor_to(J.at, n);
	J.v.playing = playing();
	/* (what it was left on goes on, over a run's held music) */
	audio_pet_asked(!garden);
	if (!garden) {
		pet_player_follow(SOUND_SHARE_ALL, SOUND_SHARE_ALL);
		pet_player_heard(true);
	}
	platform_picture_taps(true);
	audio_sfx(SFX_DESC_OPEN);
	printf("jukebox: open, %d sections\n", J.nsec);
}

bool jukebox_shown(void) { return J.shown; }

void jukebox_describe(FILE *f) {
	static const char *const games[] = { "bn6", "bn5", "bn4" }, *const modes[JUKE_MODES] = { "repeat", "order", "shuffle" };
	if (!J.shown) return;
	int rows[JUKE_SECTION_MOST], n = section_rows(J.section, rows);
	fprintf(f, "jukebox section %d of %d row %d of %d playing ", J.nsec ? J.section + 1 : 0, J.nsec, n ? J.at + 1 : 0, n);
	if (playing() < 0) fprintf(f, "none");
	else fprintf(f, "%s:%02X", games[jukebox_songs[playing()].game % 3], jukebox_songs[playing()].song);
	fprintf(f, " mode %s\njuketime %d\n", modes[pet_player()->mode % JUKE_MODES], playing() < 0 ? 0 : pet_player()->frames / 60);
}

void jukebox_shut(void) {
	if (!J.shown) return;
	audio_pet_asked(false);
	J.shown = J.letting_go = false;
	platform_picture_taps(false);
}

bool jukebox_update(void) {
	if (!J.shown) {
		if (J.letting_go && btn_held(BTN_A | BTN_B)) return true;
		J.letting_go = false;
		return false;
	}
	int rows[JUKE_SECTION_MOST], n = section_rows(J.section, rows);
	/* (its first frame's keys are the ones that opened it) */
	if (J.v.t > 0) {
		keys(rows, n);
		if (J.shown) {
			n = section_rows(J.section, rows);
			taps(rows, n);
		}
	}
	if (!J.shown) return true;
	n = section_rows(J.section, rows);
	if (!J.v.garden) pet_player_frame();
	view(rows, n);
	return true;
}

void jukebox_draw(void) {
	if (!J.shown) return;
	jukebox_draw_view(P.core_x, P.core_y, &J.v);
	look_fade_in(P.core_x, P.core_y, CORE_W, CORE_H, J.v.t);
}

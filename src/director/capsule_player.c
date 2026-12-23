/* capsule.h: the player the capsule opens to, over the held game: the run's
 * song (run_music.h, src/jukebox/pet_player.h), the one before and after
 * it, its play mode, and the way to the whole Jukebox. A song chosen on a
 * layer is on at once, and one at home is heard while this is open. */
#include "capsule_state.h"

#include "audio.h"
#include "capsule_text.h"
#include "den.h"
#include "director_state.h"
#include "gfx.h"
#include "jukebox.h"
#include "pet_look.h"
#include "pet_player.h"
#include "platform.h"
#include "run_music.h"

#define NONE (SDL_Color){ 0, 0, 0, 0 }
#define KEY_W 25         /* its buttons, */
#define KEY_H 17
#define KEY_GAP 2
#define KEYS_X 7         /* ... from its corner */
#define KEYS_Y 34
#define TITLE_X 20
#define SLIDE 8          /* frames another song's title takes to come in */
#define LIT 6            /* ... and a button pressed stays lit */

enum { MODE, BACK, PLAY, NEXT, LIST, BUTTONS };

static struct {
	int at;              /* the button in focus, -1 none yet: opened by a tap */
	int song;            /* the one its title tells, */
	int slide, way;      /* ... frames since it came on, and from which side */
	int lit, lit_t;      /* the button pressed last, frames left of it lit */
	bool changed, list;
} pl;

static bool any(void) { return pet_player_beside(0) >= 0; }

/* ---- what its buttons do ---- */

static void play(int song, int way) {
	run_music_play(song);
	pl.changed = true;
	pl.way = way;
}

static void press(int button) {
	pl.lit = button;
	pl.lit_t = LIT;
	if (button == LIST) { pl.list = true; return; }
	if (!any()) { audio_sfx(SFX_ERROR); return; }
	switch (button) {
	case MODE:
		pet_player_mode_next();
		pl.changed = true;
		audio_sfx(SFX_SELECT);
		break;
	case BACK: play(pet_player_beside(-1), -1); break;
	case NEXT: play(pet_player_beside(1), 1); break;
	default:
		if (run_music_heard()) {
			play(-1, 0);
			audio_sfx(SFX_CANCEL);
		} else play(pet_player()->song >= 0 ? pet_player()->song : pet_player_beside(0), 0);
	}
}

static SDL_Rect button_at(int i) { return (SDL_Rect){ KEYS_X + i * (KEY_W + KEY_GAP), KEYS_Y, KEY_W, KEY_H }; }

/* A tap on a button presses it; beside the capsule, it closes */
static bool taps(void) {
	int x, y;
	if (!platform_zone_tap(&x, &y)) return true;
	SDL_Point p = { x - P.core_x - cap.grown.x, y - P.core_y - cap.grown.y };
	for (int i = 0; i < BUTTONS; ++i) {
		SDL_Rect r = button_at(i);
		/* (a finger lands a little beside it: the gaps and the rims are its too) */
		r = (SDL_Rect){ r.x - 1, r.y - 4, r.w + 2, r.h + 10 };
		if (!SDL_PointInRect(&p, &r)) continue;
		pl.at = -1;
		press(i);
		return true;
	}
	return SDL_PointInRect(&p, &(SDL_Rect){ 0, 0, cap.grown.w, cap.grown.h });
}

void capsule_player_open(bool key) {
	den_music_load();
	pl = (__typeof__(pl)){ .at = key ? any() ? run_music_heard() ? NEXT : PLAY : LIST : -1, .song = pet_player()->song, .slide = SLIDE, .lit = -1 };
	audio_sfx(SFX_DESC_OPEN);
}

bool capsule_player_keys(void) {
	if (pl.slide < SLIDE) ++pl.slide;
	if (pl.lit_t && !--pl.lit_t) pl.lit = -1;
	int by = btn_repeat(BTN_RIGHT) - btn_repeat(BTN_LEFT);
	bool stays = !btn_pressed(BTN_B | BTN_CAPSULE) && taps();
	if (!stays) return false;
	if (by) {
		pl.at = pl.at < 0 ? PLAY : (pl.at + by + BUTTONS) % BUTTONS;
		audio_sfx(SFX_CURSOR);
	} else if (btn_pressed(BTN_L)) press(BACK);
	else if (btn_pressed(BTN_R)) press(NEXT);
	else if (btn_pressed(BTN_START | BTN_SELECT)) press(MODE);
	else if (btn_pressed(BTN_A)) {
		if (pl.at < 0) pl.at = PLAY;
		press(pl.at);
	}
	/* (its mode may have gone on to another too) */
	if (pl.song != pet_player()->song) {
		pl.song = pet_player()->song;
		pl.slide = 0;
	}
	return !pl.list;
}

bool capsule_player_close(void) {
	run_music_settle();
	int song = pet_player()->song;
	if (pl.changed) pet_player_keep(song >= 0 ? song : pet_player_row());
	if (pl.list) den_music_open(false);
	else audio_sfx(SFX_DESC_CLOSE);
	return pl.list;
}

/* ---- its picture ---- */

#define ICON_W 11
#define ICON_H 9

static void icon(int x, int y, const char *const rows[ICON_H], SDL_Color c) {
	SDL_Rect px[ICON_W * ICON_H];
	int n = 0;
	for (int r = 0; r < ICON_H; ++r)
		for (int i = 0; i < ICON_W; ++i) {
			if (rows[r][i] != '#') continue;
			int from = i;
			while (i + 1 < ICON_W && rows[r][i + 1] == '#') ++i;
			px[n++] = (SDL_Rect){ x + from, y + r, i - from + 1, 1 };
		}
	fill_rects(px, n, c);
}

static const char *const *icon_of(int button) {
	static const char *const modes[JUKE_MODES][ICON_H] = {
		{ "       #   ", "  #######  ", " #     #  #", " #        #", " #        #", " #        #", " #  #     #", "   ####### ", "    #      " },
		{ "           ", "#######    ", "           ", "       #   ", "#######.## ", "       #   ", "           ", "#######    ", "           " },
		{ "        #  ", "###    ####", "   #  # #  ", "    ##     ", "    ##     ", "   #  # #  ", "###    ####", "        #  ", "           " },
	};
	static const char *const back[ICON_H] = { "           ", "#    #    #", "#   ##   ##", "#  ###  ###", "# #### ####", "#  ###  ###", "#   ##   ##", "#    #    #", "           " };
	static const char *const next[ICON_H] = { "           ", "#    #    #", "##   ##   #", "###  ###  #", "#### #### #", "###  ###  #", "##   ##   #", "#    #    #", "           " };
	static const char *const start[ICON_H] = { "   #       ", "   ###     ", "   #####   ", "   ####### ", "   ########", "   ####### ", "   #####   ", "   ###     ", "   #       " };
	static const char *const stop[ICON_H] = { "           ", "  #######  ", "  #######  ", "  #######  ", "  #######  ", "  #######  ", "  #######  ", "  #######  ", "           " };
	static const char *const list[ICON_H] = { "           ", "## ########", "## ########", "           ", "## ########", "## ########", "           ", "## ########", "## ########" };
	switch (button) {
	case MODE: return modes[pet_player()->mode];
	case BACK: return back;
	case NEXT: return next;
	case LIST: return list;
	default: return run_music_heard() ? stop : start;
	}
}

static const char *does(int button) {
	switch (button) {
	case MODE: return capsule_mode_does[pet_player()->mode];
	case BACK: return capsule_back_does;
	case NEXT: return capsule_next_does;
	case LIST: return capsule_list_does;
	default: return run_music_heard() ? capsule_stop_does : capsule_play_does;
	}
}

/* The one in focus lit as the PET lights a menu's; pressed, brighter still */
static void buttons(int x, int y) {
	bool songs = any();
	for (int i = 0; i < BUTTONS; ++i) {
		SDL_Rect r = button_at(i);
		r.x += x;
		r.y += y;
		bool focus = i == pl.at, lit = i == pl.lit, can = songs || i == LIST;
		SDL_Color face = lit ? LOOK_TEXT : focus ? LOOK_GOLD : LOOK_NAVY, rim = focus || lit ? LOOK_TEXT : LOOK_SHADE;
		SDL_Color ink = focus || lit ? LOOK_NAVY_LO : can ? LOOK_TEXT : LOOK_SHADE;
		fill_rect(r.x + 1, r.y, r.w - 2, r.h, rim);
		fill_rect(r.x, r.y + 1, r.w, r.h - 2, rim);
		fill_rect(r.x + 1, r.y + 1, r.w - 2, r.h - 2, face);
		icon(r.x + (r.w - ICON_W) / 2, r.y + (r.h - ICON_H) / 2, icon_of(i), ink);
	}
}

/* Another song's title comes in from the side it was turned to */
static void title(int x, int y, const char *name) {
	int left = SLIDE - pl.slide;
	SDL_Color c = LOOK_TEXT;
	c.a = (Uint8)(255 - left * 255 / SLIDE);
	/* (inside the capsule's box, which clips) */
	look_text(x + TITLE_X + (pl.way * left * left) / 4, y + 5, name, c, NONE, TEXT_LEFT);
}

void capsule_player_draw(int x, int y) {
	bool songs = any();
	int song = pet_player()->song;
	title(x, y, song >= 0 ? jukebox_songs[song].title : songs ? capsule_song_off : capsule_song_none);
	int u = x + 9, v = y + 20;
	if (song >= 0) {
		look_tag(u, v, 24, 9, jukebox_game_tags[jukebox_songs[song].game], LOOK_GREEN_LO);
		u += 29;
	}
	/* (at home it is the next run's: told where the run is not on) */
	if (!songs) look_caps(u, v + 2, capsule_song_where, LOOK_GOLD, NONE);
	else if (D.town) look_caps(u, v + 2, jukebox_next_label, LOOK_GOLD, NONE);
	if (pl.at >= 0 && songs) {
		const char *word = does(pl.at);
		look_caps(x + cap.grown.w - 9 - look_caps_width(word), v + 2, word, LOOK_EDGE_HI, NONE);
	}
	buttons(x, y);
}

void capsule_player_describe(FILE *f) {
	static const char *const names[] = { "none", "mode", "back", "play", "next", "list" };
	static const char *const modes[JUKE_MODES] = { "repeat", "order", "shuffle" };
	fprintf(f, "player at %s mode %s heard %d\n", names[pl.at + 1], modes[pet_player()->mode], run_music_heard());
}

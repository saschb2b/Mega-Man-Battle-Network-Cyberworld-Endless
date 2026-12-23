/* What is drawn over the base camp's picture (camp.h): the terminal's old
 * files and the two they are about, the hour in the corner, a line on the
 * dark, START's prompt and the fades. In the PET's look
 * (docs/design/index.md): the camp's machines are Dr. Hikari's, and so is
 * the PET. */
#include "camp_stage.h"

#include <stddef.h>
#include <stdio.h>

#include "camp.h"
#include "camp_words.h"
#include "controls_prompt.h"
#include "director.h"
#include "game.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "text.h"

/* The terminal over the room, clear of the chat box under it */
enum { TERM_X = 7, TERM_Y = 5, TERM_W = 226, TERM_H = 88, TERM_TOP = 9 };

static SDL_Rect terminal(const char *title) {
	int x = P.core_x + TERM_X, y = P.core_y + TERM_Y;
	SDL_Rect f = look_window(x, y, TERM_W, TERM_H, TERM_TOP, false);
	look_title(x + 9, y + 4, title, LOOK_PAGE);
	return f;
}

/* A portrait in its frame, `t` frames after it comes in: the light runs
 * down it once */
enum { FACE_W = 44, FACE_H = 52 };
static void portrait(int x, int y, int face, int t) {
	SDL_Rect s = look_slot(x, y, FACE_W, FACE_H);
	if (t < 0) return;
	Sprite *mug = sprite_get(SPR_MUGSHOT, face);
	if (mug) sprite_draw_frame(mug, 0, 0, s.x + 20, s.y + 24, false, 0, 0);
	/* (from the top, a row at a time) */
	int row = t * 3;
	if (row >= s.h) return;
	fill_rect(s.x, s.y + row, s.w, s.h - row, LOOK_SLOT);
	fill_rect(s.x, s.y + row, s.w, 1, LOOK_EDGE_HI);
}

/* The two areas on his own computer, a row at a time, each in its colour of
 * the great display's: what the second has is what the first has, but that
 * its paths will not hold still */
#define FIRST  rgba(148, 222, 255, 255)
#define SECOND rgba(255, 148, 132, 255)
static void same(void) {
	enum { ROW = 16, SPINS = 7 };
	static const struct { int word, both; } rows[CAMP_ROWS] = { { READ_MADE, 0 }, { READ_PROGS, 3 }, { READ_WARPS, 2 }, { READ_PATHS, 23 } };
	SDL_Rect f = terminal(camp_word(READ_AREA));
	int one = f.x + 122, two = f.x + f.w - 8, between = (one + two - 8) / 2;
	for (int k = 0; k < camp.rows && k < CAMP_ROWS; ++k) {
		int y = f.y + 5 + k * ROW;
		bool last = k == camp.rows - 1, paths = rows[k].word == READ_PATHS;
		char left[12], right[12];
		if (last && camp.row_t < 8) fill_rect(f.x + 2, y - 1, f.w - 4, ROW - 3, LOOK_SHADE);
		snprintf(left, sizeof left, "%d", rows[k].both);
		snprintf(right, sizeof right, "%d", paths ? 11 + (camp.row_t / SPINS * 37 + 5) % 78 : rows[k].both);
		look_text(f.x + 8, y, camp_word(rows[k].word), LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
		look_text(one, y, k ? left : camp_word(READ_YEARS), FIRST, LOOK_NAVY_LO, TEXT_RIGHT);
		if (!last || camp.row_t >= 12) look_text(two, y, k ? right : camp_word(READ_FIRST_HOUR), SECOND, LOOK_NAVY_LO, TEXT_RIGHT);
		if (k && !paths && (!last || camp.row_t >= 20)) look_text(between, y, "=", LOOK_GOLD, LOOK_NAVY_LO, TEXT_CENTER);
	}
}

/* The files, a row each as it is opened, and who closed them; then his
 * picture beside them */
static void files(bool shown, int t) {
	SDL_Rect f = terminal(camp_word(READ_FILES));
	for (int k = 0; k < CAMP_FILES; ++k) {
		if (!shown && t < CAMP_FILE_FROM + k * CAMP_FILE_FRAMES) break;
		int y = f.y + 3 + k * 13;
		bool fresh = !shown && t < CAMP_FILE_FROM + k * CAMP_FILE_FRAMES + 8;
		if (fresh) fill_rect(f.x + 2, y, 160, 12, LOOK_SHADE);
		look_text(f.x + 6, y, camp_file(k), LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
		look_text(f.x + 160, y, camp_word(READ_SIGNED), LOOK_GOLD, LOOK_NAVY_LO, TEXT_RIGHT);
	}
	portrait(f.x + f.w - FACE_W - 3, f.y + (f.h - FACE_H) / 2, FACE_LAN, shown ? t : -1);
}

/* The two of them, and what joins them: a gold line from one to the other,
 * a light going along it and back */
static void pair(int t) {
	SDL_Rect f = terminal(camp_word(READ_PAIR));
	int y = f.y + (f.h - FACE_H) / 2, lx = f.x + 34, rx = f.x + f.w - 34 - FACE_W, from = lx + FACE_W, len = rx - from, mid = y + FACE_H / 2;
	portrait(lx, y, FACE_LAN, 999);
	portrait(rx, y, FACE_MEGAMAN, t);
	int drawn = len * camp_ease(t - 20, 40) / 256;
	fill_rect(from, mid - 1, drawn, 3, LOOK_GOLD);
	if (t < 64) return;
	int k = (t - 64) % 120, at = from + len * camp_ease(k < 60 ? k : 120 - k, 60) / 256;
	fill_rect(at - 3, mid - 2, 6, 5, LOOK_PAGE);
}

/* 0 to 255 and back, `in` frames at each end of `len` */
static Uint8 in_and_out(int t, int len, int in) {
	int k = t < len - t ? t : len - t;
	return (Uint8)(k <= 0 ? 0 : k >= in ? 255 : k * 255 / in);
}

/* The hour the scene is at, in the corner */
static void hour(void) {
	if (camp.hour_t > 0) text_draw(P.core_x + 8, P.core_y + 6, camp_word(camp.hour), rgba(255, 255, 255, in_and_out(camp.hour_t, CAMP_HOUR_FRAMES, 24)), TEXT_LEFT);
}

/* A line alone on the dark */
static void card(void) {
	if (camp.card_len) text_draw(P.core_x + CORE_W / 2, P.core_y + (CORE_H - TEXT_H) / 2, camp_word(camp.card),
		rgba(255, 255, 255, in_and_out(camp.card_t, camp.card_len, 24)), TEXT_CENTER);
}

/* START's prompt: as a scene lights up, and as a player looks for the way
 * on. The terminal's pages leave it no room. */
enum { PROMPT_Y = 5 };
static bool prompted(void) { return camp.hint > 0 && !camp.skip && camp.page == PAGE_NONE && (camp.black < 256 || camp.card_len); }

int director_camp_hint(void) { return camp_playing() && prompted() ? PROMPT_Y + CONTROL_KEY_H : 0; }

static void skip_prompt(void) {
	if (!prompted()) return;
	const char *word = camp_word(READ_SKIP);
	int w = control_hint_width(BTN_START, word), x = P.core_x + CORE_W - 8 - w, y = P.core_y + PROMPT_Y;
	fill_rect(x + 2, y + 1, w + 3, CONTROL_KEY_H - 2, LOOK_NAVY);
	control_hint(x, y, BTN_START, word);
}

static void page(void) {
	switch (camp.page) {
	case PAGE_SAME: same(); break;
	case PAGE_FILES: files(false, camp.page_t); break;
	case PAGE_WHO: files(true, camp.page_t); break;
	case PAGE_PAIR: pair(camp.page_t); break;
	default: break;
	}
}

/* (the dark goes on where no scene is: its way in and its way out, in
 * white from one that ended in it) */
static void veil(int dark) {
	Uint8 all = camp.white ? 255 : 0;
	if (dark) fill_rect(P.core_x, P.core_y, CORE_W, CORE_H, rgba(all, all, all, (Uint8)(dark > 255 ? 255 : dark)));
}

void director_draw_camp(void) {
	bool here = camp_playing() && camp.here;
	if (here && camp.result) {
		title_summary_draw(P.core_x, P.core_y);
		veil(camp.black);
		if (camp.runs_on) title_summary_best_draw(P.core_x, P.core_y);
		return;
	}
	if (here) {
		page();
		camp_draw_copy();
		hour();
	}
	veil(here && !camp.begun ? 256 : camp.black);
	if (!here) return;
	card();
	skip_prompt();
}

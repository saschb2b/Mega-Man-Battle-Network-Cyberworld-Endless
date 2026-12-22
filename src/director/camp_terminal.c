/* What is drawn over the base camp's picture (camp.h): the terminal's old
 * files and the two they are about, the lab's monitor, the hour in the
 * corner, a line on the dark, START's prompt and the fades. In the PET's
 * look (docs/design/index.md): the camp's machines are Dr. Hikari's, and
 * so is the PET. */
#include "camp_stage.h"

#include <stddef.h>

#include "camp.h"
#include "camp_words.h"
#include "controls_prompt.h"
#include "director.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "text.h"

/* The terminal over the room, clear of the chat box under it, and the
 * lab's monitor, whose glass is the war room's display */
enum { TERM_X = 7, TERM_Y = 5, TERM_W = 226, TERM_H = 88, TERM_TOP = 9 };

static SDL_Rect window(int w, int h, const char *title) {
	int x = P.core_x + TERM_X, y = P.core_y + TERM_Y;
	SDL_Rect f = look_window(x, y, w, h, TERM_TOP, false);
	look_title(x + 9, y + 4, title, LOOK_PAGE);
	return f;
}
static SDL_Rect terminal(const char *title) { return window(TERM_W, TERM_H, title); }

static void monitor(void) {
	SDL_Rect f = window(CAMP_SCREEN_W + 2 * LOOK_FRAME, CAMP_SCREEN_H + 2 * LOOK_FRAME + TERM_TOP, camp_word(READ_MONITOR));
	camp_paint(f.x, f.y);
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
 * on. The terminal's wide pages leave it no room. */
static void skip_prompt(void) {
	bool wide = camp.page != PAGE_NONE && camp.page != PAGE_MONITOR;
	if (camp.hint <= 0 || camp.skip || wide || (camp.black >= 256 && !camp.card_len)) return;
	const char *word = camp_word(READ_SKIP);
	int w = control_hint_width(BTN_START, word), x = P.core_x + CORE_W - 8 - w, y = P.core_y + 5;
	fill_rect(x + 2, y + 1, w + 3, CONTROL_KEY_H - 2, LOOK_NAVY);
	control_hint(x, y, BTN_START, word);
}

static void page(void) {
	switch (camp.page) {
	case PAGE_FILES: files(false, camp.page_t); break;
	case PAGE_WHO: files(true, camp.page_t); break;
	case PAGE_PAIR: pair(camp.page_t); break;
	case PAGE_MONITOR: monitor(); break;
	default: break;
	}
}

/* (the dark goes on where no scene is: its way in and its way out) */
void director_draw_camp(void) {
	bool here = camp_playing() && camp.here;
	int dark = here && !camp.begun ? 256 : camp.black;
	if (here) {
		page();
		camp_draw_copy();
		hour();
	}
	if (dark) fill_rect(P.core_x, P.core_y, CORE_W, CORE_H, rgba(0, 0, 0, (Uint8)(dark > 255 ? 255 : dark)));
	if (!here) return;
	card();
	camp_draw_title();
	skip_prompt();
}

/* What is drawn over the base camp's picture (camp.h): the terminal's old
 * files and the two they are about, what he told a helper that night, the
 * hour in the corner, a line on the dark, START's prompt and the fades. In
 * the PET's look (docs/design/index.md): the camp's machines are
 * Dr. Hikari's, and so is the PET. */
#include "camp_stage.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "camp.h"
#include "camp_screens.h"
#include "camp_words.h"
#include "controls_prompt.h"
#include "director.h"
#include "display.h"
#include "dream_land.h"
#include "game.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "small_light.h"
#include "text.h"

/* The terminal over the room, clear of the chat box under it */
enum { TERM_X = 7, TERM_Y = 5, TERM_W = 226, TERM_H = 88, TERM_TOP = 9 };

static SDL_Rect terminal(const char *title, int h) {
	int x = P.core_x + TERM_X, y = P.core_y + TERM_Y;
	SDL_Rect f = look_window(x, y, TERM_W, h, TERM_TOP, false);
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
	SDL_Rect f = terminal(camp_word(READ_AREA), TERM_H);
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
	SDL_Rect f = terminal(camp_word(READ_FILES), TERM_H);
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
	SDL_Rect f = terminal(camp_word(READ_PAIR), TERM_H);
	int y = f.y + (f.h - FACE_H) / 2, lx = f.x + 34, rx = f.x + f.w - 34 - FACE_W, from = lx + FACE_W, len = rx - from, mid = y + FACE_H / 2;
	portrait(lx, y, FACE_LAN, 999);
	portrait(rx, y, FACE_MEGAMAN, t);
	int drawn = len * camp_ease(t - 20, 40) / 256;
	fill_rect(from, mid - 1, drawn, 3, LOOK_GOLD);
	if (t < 64) return;
	int k = (t - 64) % 120, at = from + len * camp_ease(k < 60 ? k : 120 - k, 60) / 256;
	fill_rect(at - 3, mid - 2, 6, 5, LOOK_PAGE);
}

/* ---- what he was at that night ---- */

/* A new helper, and he tells it what it's to do: in whole sentences, as one
 * would a person. It nods at each; the third has no end, till he writes it
 * much later, and then one more, which is all it waited for to sleep. A
 * letter every KEY frames, a moment more between two words */
enum { KEY = 4, WORD = 4, FIRST_KEY = 14, HOP = 14 };
static const int says[] = { READ_WATCH, READ_BRING, READ_THIRD, READ_REST, READ_NIGHT };
enum { ALL = sizeof says / sizeof *says, SENTENCES = ALL - 2 };   /* (of that night) */
_Static_assert(TYPED_GOES == SENTENCES + 1, "It goes once they are typed");

static int key_takes(char c) { return KEY + (c == ' ' || c == '|' ? WORD : 0); }
static int typed(const char *s, int t) {
	int n = 0;
	for (t -= FIRST_KEY; s[n] && t >= 0; ++n) t -= key_takes(s[n]);
	return n;
}

/* Which of those he is at, less than none where he isn't */
static int types(void) {
	int k = camp.rows == TYPED_REST ? SENTENCES : camp.rows == TYPED_NIGHT ? ALL - 1 : camp.rows <= SENTENCES ? camp.rows - 1 : -1;
	return camp.page == PAGE_TYPED ? k : -1;
}
static const char *sentence(void) { return camp_word(says[types()]); }

bool camp_typed_key(void) {
	if (types() < 0) return false;
	int n = typed(sentence(), camp.row_t);
	return n && n != typed(sentence(), camp.row_t - 1) && !strchr(" |", sentence()[n - 1]);
}

/* Frames since his sentence is there, less than none while he types */
static int since(void) {
	int t = camp.row_t - FIRST_KEY;
	for (const char *s = sentence(); *s; ++s) t -= key_takes(*s);
	return t;
}

/* Its way, hop by hop, in the picture: out of its frame, along the box he
 * writes in, down beside his last word, where it looks for more; and on
 * out of the page */
enum { NODS_AFTER = 10, STAYS = 60, WAKES = 24, LOOKS_AT = 7, LOOKS = 76, FRAME_X = 15, FRAME_Y = 21, FRAME = 18, BOX_Y = 42 };
static const SDL_Point way[] = {
	{ FRAME_X + FRAME / 2, FRAME_Y + FRAME / 2 }, { 45, BOX_Y - 3 }, { 65, BOX_Y - 3 }, { 85, BOX_Y - 3 }, { 105, BOX_Y - 3 }, { 125, BOX_Y - 3 }, { 145, BOX_Y - 3 },
	{ 164, 77 }, { 184, 77 }, { 204, 77 }, { 224, 77 }, { 244, 77 }, { 264, 77 },
};
enum { STEPS = sizeof way / sizeof *way - 1 };

/* `k` frames into its hop from `a` to `b`: a little off the ground, and
 * down as one falls or up as one jumps */
static SDL_Point hop(SDL_Point a, SDL_Point b, int k) {
	int falls = b.y > a.y ? k * k : 2 * HOP * k - k * k;
	return (SDL_Point){ a.x + (b.x - a.x) * k / HOP, a.y + (b.y - a.y) * falls / (HOP * HOP) - k * (HOP - k) / 6 };
}

/* `t` frames after it has been told all it waits for; true as a hop begins */
static bool goes(int t, SDL_Point *at) {
	*at = way[0];
	if ((t -= STAYS + WAKES) < 0) return false;
	int looks = t - LOOKS_AT * HOP;
	if (looks >= 0 && looks < LOOKS) {
		/* (at his last word, twice) */
		bool leans = (looks > 12 && looks < 30) || (looks > 42 && looks < 64);
		*at = (SDL_Point){ way[LOOKS_AT].x - (leans ? 4 : 0), way[LOOKS_AT].y };
		return false;
	}
	if (looks >= LOOKS) t -= LOOKS;
	int n = t / HOP, k = t % HOP;
	*at = n < STEPS ? hop(way[n], way[n + 1], k) : way[STEPS];
	return n < STEPS && !k;
}

/* ... and as it comes, once he has written the end of it: from where it
 * went, to that and a look at it, and home over the box */
static const SDL_Point back[] = {
	{ 264, 77 }, { 245, 77 }, { 226, 77 }, { 205, BOX_Y - 3 }, { 185, BOX_Y - 3 }, { 165, BOX_Y - 3 }, { 145, BOX_Y - 3 }, { 125, BOX_Y - 3 }, { 105, BOX_Y - 3 },
	{ 85, BOX_Y - 3 }, { 65, BOX_Y - 3 }, { 45, BOX_Y - 3 }, { FRAME_X + FRAME / 2, FRAME_Y + FRAME / 2 },
};
enum { READS_AT = 2, READS = 70, HOPS = sizeof back / sizeof *back - 1 };
static bool comes(int t, SDL_Point *at) {
	int reads = t - READS_AT * HOP;
	if (reads >= 0 && reads < READS) {
		*at = (SDL_Point){ back[READS_AT].x - (reads > 14 && reads < 54 ? 3 : 0), back[READS_AT].y };
		return false;
	}
	if (reads >= READS) t -= READS;
	int n = t / HOP, k = t % HOP;
	*at = n < HOPS ? hop(back[n], back[n + 1], k) : back[HOPS];
	return n < HOPS && !k;
}

bool camp_typed_gone(void) {
	return (camp.rows == TYPED_GOES && camp.row_t >= STAYS + WAKES + LOOKS + STEPS * HOP) || (camp.rows == TYPED_BACK && camp.row_t >= READS + HOPS * HOP);
}

static bool nods(void) {
	int k = types();
	return k >= 0 && (k < SENTENCES - 1 || k == ALL - 1) && since() >= NODS_AFTER && since() < NODS_AFTER + HOP;
}
/* ... and after the last of them it is asleep */
static bool sleeps(void) { return types() == ALL - 1 && since() > NODS_AFTER + HOP + 30; }

bool camp_typed_step(void) {
	SDL_Point at;
	if (camp.page != PAGE_TYPED) return false;
	return (nods() && since() == NODS_AFTER) || (camp.rows == TYPED_GOES && goes(camp.row_t, &at)) || (camp.rows == TYPED_BACK && comes(camp.row_t, &at));
}

/* Itself, in its frame until it leaves it: dark from then on, till it's
 * back. It breathes, quicker as it thinks, slower and dimmer asleep. */
static void helper(bool thinks) {
	SDL_Point at = way[0];
	SDL_Rect in = look_slot(P.core_x + FRAME_X, P.core_y + FRAME_Y, FRAME, FRAME);
	fill_rect(in.x, in.y, in.w, in.h, LOOK_NAVY_LO);   /* (dark, so that it's the light that shows) */
	if (camp.rows == TYPED_LEFT || camp.rows == TYPED_REST) return;
	int beat = thinks ? 48 : 128, k = camp.page_t % beat, lit = (sleeps() ? 100 : 150) + 106 * camp_ease(k < beat / 2 ? k : beat - k, beat / 2) / 256;
	if (camp.rows == TYPED_GOES) goes(camp.row_t, &at);
	else if (camp.rows == TYPED_BACK) comes(camp.row_t, &at);
	else if (nods()) { int up = since() - NODS_AFTER; at.y -= up * (HOP - up) / 9; }
	bool out = at.x != way[0].x;
	if (out || (camp.rows == TYPED_GOES && camp.row_t >= STAYS)) lit = 256;
	gfx_clip(out ? &(SDL_Rect){ P.core_x, P.core_y, CORE_W, CORE_H } : &in);
	small_light(P.core_x + at.x, P.core_y + at.y, lit);
	gfx_clip(NULL);
}

/* What he has written of it so far, from (x, y) on; where the next letter goes */
static SDL_Point written(int x, int y) {
	char line[40];
	size_t n = 0;
	int there = camp.rows == TYPED_NIGHT ? ALL : camp.rows >= TYPED_REST ? SENTENCES + 1 : camp.rows < SENTENCES ? camp.rows : SENTENCES;
	for (int k = 0; k < there; ++k) {
		const char *s = camp_word(says[k]);
		int len = k == types() ? typed(s, camp.row_t) : (int)strlen(s);
		if (s[len] == '|') ++len;   /* (a full line's mark stands on the next, not on the box's edge) */
		for (int i = 0; i < len && n + 1 < sizeof line; ++i) {
			if (s[i] != '|') { line[n++] = s[i]; continue; }
			line[n] = 0;
			look_text(x, y, line, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
			y += LOOK_LINE;
			n = 0;
		}
	}
	line[n] = 0;
	look_text(x, y, line, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	return (SDL_Point){ x + look_text_width(line) + (n ? 1 : 0), y };
}

/* What it says it is at */
static int is_at(void) {
	switch (camp.rows) {
	case SENTENCES: return READ_THINKS;   /* (it takes it for the end before it is) */
	case SENTENCES - 1: return since() > NODS_AFTER + HOP ? READ_THINKS : READ_LISTENS;
	case TYPED_GOES: return camp.row_t < STAYS ? READ_THINKS : READ_STARTS;
	case TYPED_LEFT: return READ_STARTS;
	case TYPED_REST: return since() > NODS_AFTER ? READ_THINKS : READ_LISTENS;
	case TYPED_BACK: return camp_typed_gone() ? READ_DONE : READ_THINKS;
	case TYPED_NIGHT: return sleeps() ? READ_ASLEEP : READ_LISTENS;
	default: return READ_LISTENS;
	}
}

/* The page: who it is (its name's field has nothing in it until the last
 * of all), what it is at, and what he tells it */
static void new_one(void) {
	enum { NAME_X = 38, FIELD_X = 72, FIELD_W = 64, FIELD_H = 17, BLINK = 16 };
	bool last = camp.rows == TYPED_NIGHT;
	SDL_Rect f = terminal(camp_word(READ_NEW), last ? TERM_H + LOOK_LINE : TERM_H);
	int x = P.core_x, y = P.core_y + FRAME_Y + 3, right = f.x + f.w - 4;
	look_text(x + NAME_X, y, camp_word(READ_NAME_OF), LOOK_GOLD, LOOK_NAVY_LO, TEXT_LEFT);
	look_slot(x + FIELD_X, y - 3, FIELD_W, FIELD_H);
	if (last) look_text(x + FIELD_X + FIELD_W / 2, y, camp_word(READ_UNKNOWN), LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
	int at = is_at();
	const char *word = camp_word(at);
	if (at == READ_THINKS) {
		char dots[24];
		snprintf(dots, sizeof dots, "%s%.*s", word, camp.page_t / BLINK % 4, "...");
		look_text(right - look_text_width(word) - look_text_width("..."), y, dots, LOOK_GOLD, LOOK_NAVY_LO, TEXT_LEFT);
	} else look_text(right, y, word, at == READ_LISTENS ? LOOK_EDGE_HI : LOOK_GOLD, LOOK_NAVY_LO, TEXT_RIGHT);

	SDL_Rect box = { f.x + 3, P.core_y + BOX_Y, f.w - 6, f.y + f.h - 3 - (P.core_y + BOX_Y) };
	fill_rect(box.x, box.y, box.w, box.h, LOOK_EDGE_HI);
	fill_rect(box.x + 1, box.y + 1, box.w - 2, box.h - 2, LOOK_NAVY_LO);
	SDL_Point next = written(box.x + 5, box.y + 2);
	if (!camp.rows) look_text(next.x + 8, next.y, camp_word(READ_TELL), LOOK_DIM, LOOK_NAVY, TEXT_LEFT);
	/* (lit as long as he types, as any is; and gone once there is nothing left to say) */
	bool busy = types() >= 0 && since() < KEY;
	if (at != READ_DONE && at != READ_ASLEEP && (busy || camp.page_t / BLINK % 2 == 0)) fill_rect(next.x + 1, next.y + 1, 5, 10, LOOK_GOLD);
	helper(at == READ_THINKS);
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
 * on. The terminal's pages leave it no room, and in Dream Land there is
 * nothing to skip. */
enum { PROMPT_Y = 5 };
static bool prompted(void) {
	return camp.hint > 0 && !camp.skip && !display_film_bare() && camp.page == PAGE_NONE && camp.shot != SHOT_DREAMS && (camp.black < 256 || camp.card_len);
}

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
	case PAGE_TYPED: new_one(); break;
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
		if (camp.shot == SHOT_DREAMS) dream_land_draw();
		if (camp.page == PAGE_NONE) hour();
	}
	veil(here && !camp.begun ? 256 : camp.black);
	if (!here) return;
	card();
	skip_prompt();
}

/* What the camp's screens show (camp_stage.h's enum CampWall), painted
 * flat, CAMP_SCREEN_W by _H, from any place: into memory for the war
 * room's wall (camp_wall.c), on the canvas for the lab's monitor
 * (camp_terminal.c). A machine's picture, not the PET's: its own colours. */
#include "camp_stage.h"

#include <stdio.h>
#include <stdlib.h>

#include "camp.h"
#include "camp_words.h"
#include "gfx.h"
#include "pet_look.h"
#include "run.h"

#define FIELD   rgba(10, 32, 72, 255)
#define GRID    rgba(20, 52, 104, 255)
#define NET     rgba(136, 216, 255, 255)
#define NET_IN  rgba(40, 112, 184, 255)
#define COPY    rgba(255, 136, 120, 255)
#define COPY_IN rgba(176, 40, 64, 255)
#define SEAL    rgba(160, 248, 176, 255)
#define NONE    rgba(0, 0, 0, 0)

enum { W = CAMP_SCREEN_W, H = CAMP_SCREEN_H };
static int ox, oy;   /* where the picture's corner is */

static void box(int x, int y, int w, int h, SDL_Color c) { if (w > 0 && h > 0) fill_rect(ox + x, oy + y, w, h, c); }

static SDL_Color between(SDL_Color a, SDL_Color b, int k) {
	return rgba(a.r + (b.r - a.r) * k / 256, a.g + (b.g - a.g) * k / 256, a.b + (b.b - a.b) * k / 256, 255);
}

int camp_breath(int t) { t &= 127; return camp_ease(t < 64 ? t : 128 - t, 64); }

/* ---- the Net's areas ---- */

/* An area of the Net from above, its parts in the order it is drawn in */
enum { AREA_W = 32, AREA_H = 22, AREA_PARTS = 9, AREA_Y = 5, FIRST_X = 9, SECOND_X = 58, PART_FRAMES = 11, GONE_FROM = 40 };
static const SDL_Rect area[AREA_PARTS] = {
	{ 0, 8, 9, 7 }, { 9, 10, 5, 3 }, { 14, 6, 8, 10 }, { 16, 1, 3, 5 }, { 19, 0, 13, 5 },
	{ 22, 10, 4, 3 }, { 26, 8, 6, 9 }, { 17, 16, 3, 3 }, { 7, 18, 16, 4 },
};

static void draw_area(int x, int parts, SDL_Color line, SDL_Color fill) {
	SDL_Rect r[AREA_PARTS];
	x += ox;
	int y = oy + AREA_Y;
	for (int k = 0; k < parts; ++k) r[k] = (SDL_Rect){ x + area[k].x - 1, y + area[k].y - 1, area[k].w + 2, area[k].h + 2 };
	fill_rects(r, parts, line);
	for (int k = 0; k < parts; ++k) r[k] = (SDL_Rect){ x + area[k].x, y + area[k].y, area[k].w, area[k].h };
	fill_rects(r, parts, fill);
}

/* The seal closing round the area at `x`, `t` frames in: four corners
 * coming together, then the frame whole and its word */
enum { SEAL_FRAMES = 32 };
static void draw_seal(int x, int t, SDL_Color c) {
	if (t < 0) return;
	int out = 3 + 9 * (256 - camp_ease(t, SEAL_FRAMES)) / 256;
	int l = ox + x - out, r = ox + x + AREA_W + out, u = oy + AREA_Y - out, d = oy + AREA_Y + AREA_H + out;
	int w = t < SEAL_FRAMES ? 6 : (r - l) / 2, h = t < SEAL_FRAMES ? 5 : (d - u) / 2;
	const SDL_Rect corner[] = {
		{ l, u, w, 1 }, { l, u, 1, h }, { r - w, u, w, 1 }, { r - 1, u, 1, h },
		{ l, d - 1, w, 1 }, { l, d - h, 1, h }, { r - w, d - 1, w, 1 }, { r - 1, d - h, 1, h },
	};
	fill_rects(corner, 8, c);
	if (t >= SEAL_FRAMES + 6) look_caps(ox + x + (AREA_W - look_caps_width("SEALED")) / 2, oy + AREA_Y + AREA_H + 6, "SEALED", c, NONE);
}

enum { SEAL_FROM = 70, SEAL_DONE = 999 };   /* the first seal closes as the room's light has come up */
static void areas(void) {
	int t = camp.wall_t;
	draw_area(FIRST_X, AREA_PARTS, NET, NET_IN);
	draw_seal(FIRST_X, camp.wall == WALL_AREA ? t - SEAL_FROM : SEAL_DONE, SEAL);
	if (camp.wall == WALL_AREA) return;
	int whole = AREA_PARTS * PART_FRAMES, parts, sealed;
	if (camp.wall == WALL_TWICE) { parts = t / PART_FRAMES + 1; sealed = t - whole; }
	else { parts = t < GONE_FROM ? AREA_PARTS : AREA_PARTS - (t - GONE_FROM) / PART_FRAMES; sealed = t < GONE_FROM / 2 ? SEAL_DONE : -1; }
	if (parts > AREA_PARTS) parts = AREA_PARTS;
	if (parts > 0) draw_area(SECOND_X, parts, COPY, between(COPY_IN, rgba(224, 72, 80, 255), camp_breath(t)));
	draw_seal(SECOND_X, sealed, COPY);
}

/* ---- what it copies ---- */

/* A block for each letter of a name it does not say, and the ending every
 * Navi's has; filled from the left as the count runs. As the count is
 * full each block turns into its letter. */
enum { BLOCK_W = 9, BLOCK_H = 12, BLOCK_Y = 7 };
static void count(void) {
	const char *name = camp_word(READ_NAME), *end = camp_word(READ_ENDING);
	int wide = CAMP_BLOCKS * (BLOCK_W + 1) + 1 + look_title_width(end), x = (W - wide) / 2, full = CAMP_BLOCKS * BLOCK_W * camp.count / 100;
	for (int k = 0; k < CAMP_BLOCKS; ++k, full -= BLOCK_W) {
		int bx = x + k * (BLOCK_W + 1), w = full > BLOCK_W ? BLOCK_W : full;
		box(bx, BLOCK_Y, BLOCK_W, BLOCK_H, NET_IN);
		box(bx + 1, BLOCK_Y + 1, BLOCK_W - 2, BLOCK_H - 2, FIELD);
		box(bx, BLOCK_Y, w, BLOCK_H, camp.wall == WALL_NAME ? COPY_IN : between(COPY_IN, COPY, camp_breath(camp.wall_t + 8 * k) / 2 + 64));
		int t = camp.wall_t - k * CAMP_LETTER_FRAMES;
		if (camp.wall != WALL_NAME || t < 0) continue;
		char letter[2] = { name[k], 0 };
		look_title(ox + bx + (BLOCK_W - look_title_width(letter) + 1) / 2, oy + BLOCK_Y + 3, letter, t < 6 ? WHITE : COPY);
	}
	look_title(ox + x + CAMP_BLOCKS * (BLOCK_W + 1) + 1, oy + BLOCK_Y + 3, end, COPY);
	char number[8];
	snprintf(number, sizeof number, "%d%%", camp.count);
	text_draw(ox + W / 2, oy + BLOCK_Y + BLOCK_H + 6, number, camp.halted ? SEAL : NET, TEXT_CENTER);
	if (camp.halted) box(x, BLOCK_Y + BLOCK_H + 2, wide, 1, SEAL);
}

/* ---- the Net from its side ---- */

enum { LINES_W = 44, LINE_GAP = 4, DEEP_FROM = 50, NO_BOTTOM = 90 };
static int inset(int n) { return n % 3 == 0 ? 0 : n % 3 == 1 ? 6 : 3; }

/* A line a layer, down to the bottom, and then on. The number runs away
 * from whoever reads it. */
static void depth(void) {
	int t = camp.wall_t - DEEP_FROM, run_on = t < 0 ? 0 : t * t * LINE_GAP / 60, past = run_on / LINE_GAP;
	for (int y = 1 - run_on % LINE_GAP, n = 1 + past; y < H; y += LINE_GAP, ++n) {
		if (n > SHORT_LAYERS + past + 1) break;
		if (y >= 0) box(4 + inset(n), y, LINES_W - 2 * inset(n), n == SHORT_LAYERS ? 2 : 1, n > SHORT_LAYERS ? COPY : NET);
	}
	char number[8];
	if (past < NO_BOTTOM) snprintf(number, sizeof number, "%d", SHORT_LAYERS + past);
	else snprintf(number, sizeof number, "%s", camp_word(READ_NO_END));
	text_draw_scaled(ox + 76, oy + 10, number, past ? COPY : NET, TEXT_CENTER, 2);
}

/* The second one, down there: a light among the lines, on its way to one
 * place and the next (and in a friend's scene the Navi who is lost) */
enum { LEG = 70, LEG_MOVES = 46 };
static void moves(void) {
	int t = camp.wall_t, scroll = t / 3;
	for (int y = 1 - scroll % LINE_GAP, n = 20 + scroll / LINE_GAP; y < H; y += LINE_GAP, ++n)
		if (y >= 0) box(6 + inset(n), y, W - 12 - 2 * inset(n), 1, NET_IN);
	static const int8_t stop[][2] = { { 30, 20 }, { 58, 12 }, { 44, 28 }, { 74, 24 }, { 22, 10 }, { 62, 32 } };
	enum { STOPS = sizeof stop / sizeof *stop };
	int k = t / LEG % STOPS, n = (k + 1) % STOPS, e = camp_ease(t % LEG, LEG_MOVES);
	int x = stop[k][0] + (stop[n][0] - stop[k][0]) * e / 256, y = stop[k][1] + (stop[n][1] - stop[k][1]) * e / 256;
	bool lost = camp.scene >= CAMP_FOR_FRIEND;
	box(x - 3, y - 3, 7, 7, lost ? NET_IN : COPY_IN);
	box(x - 1, y - 1, 3, 3, lost ? SEAL : COPY);
}

/* ---- MegaMan's signal ---- */

/* A beat every PULSE pixels, running to the left: what reached the
 * glass's right edge `at` frames in */
enum { PULSE = 33, SIGNAL_CUT = 40, SIGNAL_BACK = 10, LONG = 1 << 20 };
static int beat(int at) {
	static const int8_t shape[] = { 0, -1, -2, -1, 0, 2, -9, -5, 6, 3, 0, -1, -2, -2, -1 };
	int k = at % PULSE;
	return k >= 0 && k < (int)sizeof shape ? shape[k] : 0;
}

static void trace(int y, int t, int from, int to, SDL_Color c) {
	int last = y;
	for (int x = 0; x < W; ++x) {
		int at = t - (W - x), v = y + (at >= from && at < to ? beat(at - from) : 0);
		box(x, v < last ? v : last, 1, abs(v - last) + 1, c);
		last = v;
	}
}

static void whose(int y, SDL_Color c) { look_caps(ox + 4, oy + y, camp_word(READ_SIGNAL), c, NONE); }

static void signals(void) {
	int t = camp.wall_t + W;   /* (the glass is full as it comes on) */
	if (camp.wall == WALL_SIGNAL) {
		bool gone = camp.wall_t > SIGNAL_CUT;
		whose(4, gone ? COPY : NET);
		trace(25, t, 0, W + SIGNAL_CUT, gone ? COPY : SEAL);
		const char *lost = camp_word(READ_LOST);
		if (camp.wall_t > SIGNAL_CUT + 30) look_caps(ox + W - 4 - look_caps_width(lost), oy + 32, lost, COPY, NONE);
	} else if (camp.wall == WALL_BACK) {
		whose(4, NET);
		trace(25, t, W + SIGNAL_BACK, LONG, SEAL);
	} else {
		whose(3, NET);
		trace(14, t, 0, LONG, SEAL);
		whose(23, COPY);
		trace(34, t + PULSE / 2, 0, LONG, COPY);
	}
}

void camp_paint(int x, int y) {
	ox = x;
	oy = y;
	box(0, 0, W, H, FIELD);
	for (int u = 9; u < W; u += 10) box(u, 0, 1, H, GRID);
	for (int v = 6; v < H; v += 10) box(0, v, W, 1, GRID);
	switch (camp.wall) {
	case WALL_AREA: case WALL_TWICE: case WALL_GONE: areas(); break;
	case WALL_COUNT: case WALL_NAME: count(); break;
	case WALL_DEPTH: depth(); break;
	case WALL_MOVES: moves(); break;
	default: signals(); break;
	}
	/* (a line of light down the glass, slowly) */
	int glint = camp.wall_t / 5 % (H + 30);
	if (glint < H) box(0, glint, W, 1, rgba(180, 220, 255, 40));
}

/* The ROUTE panel's picture (fork_panel.h), over the field darkened as
 * under the PET's menu: BN6's band with the panel's name and the count of
 * ways, STATUS's slot at the left with the act's layers to the guardian's
 * (the way under the cursor in the cursor's orange, a detour leaving the
 * line and coming back to it), the ways in the window at the right, a row
 * each, and the NAVIGATOR box at the foot with MegaMan's read of the row
 * under the cursor, a box of his words at a time. Drawing changes
 * nothing. */
#include "fork_panel.h"

#include <stdlib.h>
#include <string.h>

#include "director.h"
#include "fork_panel_state.h"
#include "fork_panel_text.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "text.h"

#define SLOT_X 5
#define SLOT_Y 19
#define SLOT_W 70
#define BODY_H 80
#define WIN_X 79
#define WIN_W (CORE_W - WIN_X - 5)
#define NAV_Y (CORE_H - LOOK_NAV_H)
#define DARKEN rgba(0, 0, 0, 132)       /* the field under it, about BN6's PET's darkening (pet_menu_frame.c, DARKER) */
#define WAY_ON LOOK_GOLD                /* the way under the cursor, on the slot */
#define WAY_OFF rgba(107, 222, 255, 255)
#define FACT rgba(173, 255, 189, 255)   /* a row's small capitals, FOLDER EDIT's light green */
#define PILL rgba(16, 140, 239, 255)
#define MARK rgba(99, 49, 132, 255)     /* a dark layer's node */

/* ---- the slot ---- */

static void seg(int x0, int y0, int x1, int y1, SDL_Color c, bool dashed) {
	int dx = abs(x1 - x0), dy = abs(y1 - y0), n = dx > dy ? dx : dy;
	for (int i = 0; i <= n; ++i) {
		if (dashed && i / 3 % 2) continue;
		fill_rect(x0 + (n ? (x1 - x0) * i / n : 0), y0 + (n ? (y1 - y0) * i / n : 0), 2, 2, c);
	}
}

/* a layer's node, 7 x 7 round (x, y); the guardian's a diamond; a dark
 * layer's in its own colour with a light core, told by shape as by colour */
static void node(int x, int y, SDL_Color c, bool guardian, bool marked) {
	if (guardian) {
		for (int r = 0; r <= 5; ++r) fill_rect(x - r, y - 5 + r, 2 * r + 1, 1, WHITE);
		for (int r = 0; r < 5; ++r) fill_rect(x - r, y + 5 - r, 2 * r + 1, 1, WHITE);
		for (int r = 0; r <= 3; ++r) fill_rect(x - r, y - 3 + r, 2 * r + 1, 1, c);
		for (int r = 0; r < 3; ++r) fill_rect(x - r, y + 3 - r, 2 * r + 1, 1, c);
		return;
	}
	fill_rect(x - 4, y - 4, 9, 9, marked ? WHITE : LOOK_NAVY_LO);
	fill_rect(x - 3, y - 3, 7, 7, marked ? MARK : c);
	if (marked) fill_rect(x - 1, y - 1, 3, 3, WHITE);
}

typedef struct { int x, now_x, bottom, top; } Column;

static int step_y(const Column *c, int steps, int j) { return c->bottom - (j + 1) * (c->bottom - c->top) / (steps > 0 ? steps : 1); }

/* a way that keeps to its line: from MegaMan's node up its layers */
static void line_way(const ForkWay *w, const Column *c, SDL_Color col, SDL_Color first) {
	int py = c->bottom, px = c->now_x;
	for (int j = 0; j < w->steps; ++j) {
		int y = step_y(c, w->steps, j);
		seg(px, py, c->x, y, j ? col : first, false);
		px = c->x; py = y;
	}
	for (int j = 0; j < w->steps; ++j) node(c->x, step_y(c, w->steps, j), col, j == w->steps - 1, j == w->mark);
}

static void slot(int x, int y) {
	SDL_Rect s = look_slot(x, y, SLOT_W, BODY_H);
	int lines = 0, k = 0;
	for (int i = 0; i < FK.o.n; ++i) lines += !FK.o.w[i].loop && FK.o.w[i].kind != WAY_SEALED;
	if (!lines) return;
	bool loop = false;
	for (int i = 0; i < FK.o.n; ++i) loop |= FK.o.w[i].loop;
	Column col[FORK_MOST];
	int now_x = loop ? s.x + s.w / 3 : s.x + s.w / 2, bottom = s.y + s.h - 9, top = s.y + 9;
	for (int i = 0; i < FK.o.n; ++i) {
		if (FK.o.w[i].loop || FK.o.w[i].kind == WAY_SEALED) continue;
		col[i] = (Column){ loop ? now_x : s.x + s.w * (k + 1) / (lines + 1), now_x, bottom, top };
		++k;
	}
	/* (the ways not under the cursor first, pale; its own over them) */
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < FK.o.n; ++i) {
			const ForkWay *w = &FK.o.w[i];
			bool on = i == FK.cursor;
			if (on != (pass == 1) || w->kind == WAY_SEALED) continue;
			if (!w->loop) {
				/* (a detour under the cursor goes on along the line from where it comes back) */
				bool after = loop && !on && FK.o.w[FK.cursor].loop;
				line_way(w, &col[i], on || after ? WAY_ON : WAY_OFF, on ? WAY_ON : WAY_OFF);
				continue;
			}
			/* a detour: off the first way's line, back on it at its next layer */
			const Column *c = &col[0];
			int back = step_y(c, FK.o.w[0].steps, 0), lx = s.x + s.w * 3 / 4, ly = (c->bottom + back) / 2;
			SDL_Color cc = on ? WAY_ON : WAY_OFF;
			bool torn = w->kind == WAY_GLITCH && FK.t / 20 % 3 == 0;
			seg(c->now_x, c->bottom, lx, ly + (torn ? 2 : 0), cc, true);
			seg(lx, ly - (torn ? 2 : 0), c->x, back, cc, true);
			node(lx + (torn ? 2 : 0), ly, cc, false, false);
			if (on) node(c->x, back, WAY_ON, FK.o.w[0].steps == 1, false);
		}
	/* where MegaMan stands */
	fill_rect(now_x - 4, bottom - 4, 9, 9, LOOK_NAVY_LO);
	fill_rect(now_x - 3, bottom - 3, 7, 7, WHITE);
}

/* ---- the ways ---- */

/* the Glitch layer's row: its letters break up now and then, as its warp did */
static void glitched(char *s) {
	if (FK.t / 9 % 7) return;
	for (int i = 0; s[i]; ++i)
		if ((i * 7 + FK.t / 9) % 3 == 0 && s[i] != ' ') s[i] = "#%?/"[(i + FK.t / 9) % 4];
}

static void row(SDL_Rect f, int r, int h) {
	const ForkWay *w = &FK.o.w[r];
	int y = f.y + r * h, x = f.x + LOOK_CURSOR_W + 5;
	bool sealed = w->kind == WAY_SEALED;
	if (r) fill_rect(f.x + 2, y, f.w - 4, 1, LOOK_SHADE);
	if (r == FK.cursor) {
		if (fork_panel_ready() || sealed) look_cursor(f.x + 2, y + 4);
		else look_cursor_scaled(f.x + 2, y + 4, 1, 110);
	}
	char name[sizeof w->name];
	snprintf(name, sizeof name, "%s", w->name);
	if (w->kind == WAY_GLITCH) glitched(name);
	look_text(x, y + 3, name, sealed ? LOOK_DIM : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	int room = (h - 16) / 7;
	const char *pill = fork_text_pill(w->kind);
	if (pill) {
		/* (at the row's right foot, under the name, which may run the row's width) */
		int pw = look_caps_width(pill) + 8;
		look_tag(f.x + f.w - pw - 2, y + (room >= 2 ? 22 : 15), pw, 9, pill, sealed ? LOOK_NAVY_LO : PILL);
	}
	for (int i = 0, ly = y + 17; i < FORK_LINES && i < room; ++i, ly += 7)
		if (w->line[i][0]) look_caps(x, ly, w->line[i], sealed ? LOOK_DIM : FACT, LOOK_NAVY_LO);
}

/* ---- MegaMan's read ---- */

/* box `k` of a talk's boxes ("@M ...|@M ..."), its speaker's mark left off; how many there are */
static int read_box(const char *boxes, int k, char *out, size_t n) {
	int count = 0;
	out[0] = 0;
	for (const char *b = boxes; *b; ) {
		const char *end = strchr(b, '|');
		size_t len = end ? (size_t)(end - b) : strlen(b);
		if (count == k) {
			const char *t = b;
			size_t l = len;
			if (l >= 3 && t[0] == '@' && t[2] == ' ') { t += 3; l -= 3; }
			snprintf(out, n, "%.*s", (int)l, t);
		}
		++count;
		if (!end) break;
		b = end + 1;
	}
	return count;
}

static void navigator(int x, int y) {
	SDL_Rect pg = look_navigator(x, y, CORE_W - 6, fork_text_navigator(), FACE_MEGAMAN);
	const char *read = FK.o.w[FK.cursor].read;
	char box[160];
	int n = read_box(read, 0, box, sizeof box);
	if (n > 1) read_box(read, (FK.t - FK.moved) / FORK_BOX % n, box, sizeof box);
	look_wrapped(box, pg.x + 4, pg.y + 4, pg.w - 8, 3, LOOK_INK, LOOK_INK_SHADE);
}

void director_draw_fork(void) {
	if (!FK.up) return;
	int x0 = P.core_x, y0 = P.core_y;
	fill_rect(x0, y0, CORE_W, CORE_H, DARKEN);
	look_band(x0, y0, CORE_W, fork_text_title());
	char count[16];
	fork_text_count(count, sizeof count, FK.o.n);
	look_band_note(x0, y0, CORE_W, count, LOOK_PAGE);
	slot(x0 + SLOT_X, y0 + SLOT_Y);
	SDL_Rect f = look_window(x0 + WIN_X, y0 + SLOT_Y, WIN_W, BODY_H, 0, false);
	int h = f.h / (FK.o.n > 2 ? FK.o.n : 2);
	for (int r = 0; r < FK.o.n; ++r) row(f, r, h);
	navigator(x0 + 3, y0 + NAV_Y);
}

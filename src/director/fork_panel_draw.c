/* The ROUTE panel's picture (fork_panel.h), a PET screen as BN6's: the
 * band with the page's name and, where it has a second page, the keys
 * that turn to it; the ways in a window across the screen, a row each,
 * laid out alike in a list's letters: its kind's shape and its name, at
 * the row's right end its price in the cursor's gold or its guardian (NEW
 * for one not met, as E-Mail marks a mail), and under the name what it
 * holds or pays; at the foot STATUS's slot with the act's layers to the
 * guardian's diamond, each way's kind its shape, the way under the cursor
 * in the cursor's orange and thicker (an alternative beside the layer it
 * stands in for, a way back a loop home), and beside it the NAVIGATOR box
 * with MegaMan's read of that row, a box of his words at a time, his HP
 * on its tag. Its first layout set a row's facts in small capitals, three
 * lines and a pill; the owner and a review by players of other run-based
 * games found them hard to read and overlapping (docs/game/ways-on.md,
 * The review). Drawing changes nothing. */
#include "fork_panel.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "director.h"
#include "fork_panel_state.h"
#include "fork_panel_text.h"
#include "fork_read.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "second_art.h"
#include "text.h"

#define WIN_X 6
#define WIN_Y 20
#define WIN_W (CORE_W - 2 * WIN_X)
#define NAV_Y (CORE_H - LOOK_RAIL - LOOK_NAV_H)
#define WIN_H (NAV_Y - WIN_Y - 2)
#define SLOT_X WIN_X
#define SLOT_W 60
#define NAV_X (SLOT_X + SLOT_W + 2)
/* (the NAVIGATOR box's page, look_navigator's 45 short of the box, its words 4 in from either side: fork_read.h's width) */
_Static_assert(CORE_W - NAV_X - LOOK_RAIL - 1 - 45 - 8 == FORK_READ_W, "FORK_READ_W is the NAVIGATOR page's text width");
#define FACT rgba(173, 255, 189, 255)   /* a row's second line, FOLDER EDIT's light green */
#define MARK rgba(189, 107, 231, 255)   /* a dark layer's core */
#define SEALED_INK rgba(148, 189, 206, 255)   /* the sealed way's row: dimmer than a list's letters, and read */

/* ---- a kind's shape: a layer's node on the slot, and before a row's name ---- */

/* 7 x 7 round (x, y) in `c`, each kind told by its shape as by any colour:
 * a layer a square, the Undernet's a wedge down, the Glitch layer's torn
 * in two, a dark layer's a frame round a core, a special route's a plus,
 * a way back's an arrowhead, the sealed way's a barred frame, the older
 * Net's legend's a crown (docs/game/bosses/legends.md): each a
 * silhouette of its own (the first set, squares told by what was inside
 * them, were one shape at a phone's size) */
static void shape(int x, int y, int kind, SDL_Color c, int tear) {
	SDL_Color in = LOOK_NAVY;
	switch (kind) {
	case WAY_UNDERNET:
		/* (a way down: a wedge) */
		for (int r = 0; r < 7; ++r) fill_rect(x - 3 + (r + 1) / 2, y - 3 + r, 7 - 2 * ((r + 1) / 2), 1, c);
		break;
	case WAY_CROSSTALK:
		for (int k = 0; k < 3; ++k) fill_rect(x - 3 + 3 * k, y + 1 - 2 * k, 2, 3 + 2 * k, c);
		break;
	case WAY_GLITCH:
		/* (a square torn in two, its halves slipped apart; they swap as it tears) */
		fill_rect(x - 3 + 3 * tear, y - 3, 4, 3, c);
		fill_rect(x - 3 * tear, y + 1, 4, 3, c);
		break;
	case WAY_DARK:
		/* (a dark panel: a frame round a core) */
		fill_rect(x - 3, y - 3, 7, 7, c);
		fill_rect(x - 2, y - 2, 5, 5, in);
		fill_rect(x - 1, y - 1, 3, 3, MARK);
		fill_rect(x, y, 1, 1, c);
		break;
	case WAY_SPECIAL:
		fill_rect(x - 1, y - 3, 3, 7, c);
		fill_rect(x - 3, y - 1, 7, 3, c);
		break;
	case WAY_BACK:
		/* (a way back: an arrowhead to the left) */
		for (int r = 0; r < 4; ++r) { fill_rect(x - 3 + r, y - r, 2, 1, c); fill_rect(x - 3 + r, y + r, 2, 1, c); }
		fill_rect(x - 2, y - 1, 6, 3, c);
		break;
	case WAY_MISSED:
		/* (not found: a frame's corners, nothing between them) */
		for (int k = 0; k < 4; ++k) {
			int cx = x + (k & 1 ? 2 : -3), cy = y + (k & 2 ? 2 : -3);
			fill_rect(cx, cy, 2, 2, c);
		}
		break;
	case WAY_LEGEND:
		/* (a legend's: a crown, three points over its band) */
		for (int k = -3; k <= 3; k += 3) fill_rect(x + k, y - 3, 1, 2, c);
		fill_rect(x - 3, y - 1, 7, 5, c);
		fill_rect(x - 1, y + 1, 3, 1, in);
		break;
	case WAY_SEALED:
		/* (shut: an empty frame, barred) */
		fill_rect(x - 3, y - 3, 7, 7, c);
		fill_rect(x - 2, y - 2, 5, 5, in);
		fill_rect(x - 2, y - 1, 5, 2, c);
		break;
	default:
		fill_rect(x - 3, y - 3, 7, 7, c);
		break;
	}
}

/* ---- the slot: the route, drawn as BN draws a bracket ----
 *
 * BN4's tournament bracket is the series' own picture of ways that meet:
 * plates joined by lines that run straight and turn square. So the route
 * is one: where MegaMan stands at the foot, a plate a layer in STATUS's
 * pill colours with its kind's shape on it, and at the head the guardian,
 * in a slot of his own: his Navi chip's icon from the ROM where MegaMan
 * has met him, "?" where he has not. The way under the cursor is the
 * cursor's gold, its traces a pixel wider, and EQUIP's orange corners
 * stand round the guardian it leads to. (Its first drawing, squares on
 * slanted lines, the owner called amateur and not BN's.) */

#define TRACE_OFF rgba(66, 198, 231, 255)     /* a way's trace: STATUS's pill */
#define TRACE_OFF_LO rgba(16, 140, 239, 255)
#define TRACE_ON rgba(255, 206, 24, 255)      /* ... the cursor's way: the cursor's lit orange */
#define TRACE_ON_LO rgba(214, 107, 0, 255)
#define PLATE_HI rgba(107, 222, 255, 255)
#define PLATE_INK rgba(10, 58, 80, 255)

#define ROUTE_INK rgba(107, 255, 140, 255)    /* a route found in the dark: a liberated panel's green */
#define ROUTE_INK_LO rgba(24, 148, 82, 255)
#define SHUT_INK rgba(74, 115, 148, 255)      /* a way no A takes: a trace gone dim */

/* a trace from (x0, y0) to (x1, y1), straight along one axis, in `c` over
 * a pixel of `lo`, `t` wide; `gap` 0 whole, else a dash of two every `gap` */
typedef struct { SDL_Color c, lo; int t; } Ink;
static void trace_in(int x0, int y0, int x1, int y1, const Ink *k, int gap) {
	int t = k->t, xa = x0 < x1 ? x0 : x1, xb = x0 < x1 ? x1 : x0, ya = y0 < y1 ? y0 : y1, yb = y0 < y1 ? y1 : y0;
	bool flat = ya == yb;
	int len = flat ? xb - xa + 1 : yb - ya + 1;
	for (int i = 0; i < len; i += gap ? gap : len) {
		int n = gap ? (len - i < 2 ? len - i : 2) : len;
		if (flat) { fill_rect(xa + i, ya - t / 2, n, t, k->c); fill_rect(xa + i, ya - t / 2 + t, n, 1, k->lo); }
		else { fill_rect(xa - t / 2, ya + i, t, n, k->c); fill_rect(xa - t / 2 + t, ya + i, 1, n, k->lo); }
	}
}

/* a way's ink: the cursor's gold and a pixel wider under the cursor, else its kind's */
static Ink way_ink(int kind, bool on) {
	if (on) return (Ink){ TRACE_ON, TRACE_ON_LO, 3 };
	/* (a way taken: the others go dim) */
	if (FK.go) return (Ink){ SHUT_INK, LOOK_NAVY_LO, 2 };
	if (kind == WAY_SPECIAL) return (Ink){ ROUTE_INK, ROUTE_INK_LO, 2 };
	if (WAY_SHUT(kind)) return (Ink){ SHUT_INK, LOOK_NAVY_LO, 2 };
	return (Ink){ TRACE_OFF, TRACE_OFF_LO, 2 };
}

/* A way's line through its corners, `n` of them. The cursor's is kept:
 * once it is taken a light runs it (pulse, below). */
#define WAY_CORNERS 8
static SDL_Point lit[WAY_CORNERS];
static int nlit;
static void way_line(const SDL_Point *pt, int n, const Ink *k, int gap, bool on) {
	for (int i = 0; i + 1 < n; ++i) trace_in(pt[i].x, pt[i].y, pt[i + 1].x, pt[i + 1].y, k, gap);
	if (!on) return;
	nlit = n;
	memcpy(lit, pt, (size_t)n * sizeof *pt);
}

/* a layer's plate, 13 x 11 round (x, y): a pill's light top and dark foot, its kind's shape in ink */
static void signal_plate(int x, int y, int kind, int tear, Ink k, SDL_Color hi) {
	SDL_Color c = k.c, lo = k.lo;
	fill_rect(x - 7, y - 6, 15, 13, PLATE_INK);
	fill_rect(x - 6, y - 5, 13, 11, c);
	fill_rect(x - 6, y - 5, 13, 1, hi);
	fill_rect(x - 6, y + 5, 13, 1, lo);
	shape(x, y, kind, PLATE_INK, tear);
}

static void plate(int x, int y, int kind, bool on, int tear) {
	Ink k = on ? (Ink){ TRACE_ON, TRACE_ON_LO, 3 } : (Ink){ TRACE_OFF, TRACE_OFF_LO, 2 };
	signal_plate(x, y, kind, tear, k, on ? rgba(255, 239, 140, 255) : PLATE_HI);
}

/* where MegaMan stands: a white plate, his place marked as the PET marks its own */
static void here(int x, int y) {
	fill_rect(x - 5, y - 5, 11, 11, PLATE_INK);
	fill_rect(x - 4, y - 4, 9, 9, WHITE);
	fill_rect(x - 2, y - 2, 5, 5, LOOK_BAND);
	fill_rect(x - 1, y - 1, 3, 3, LOOK_GREEN_HI);
}

/* A signal MegaMan cannot name, a wave across the guardian's place as a
 * scope draws one, moving: a Navi's quick and even, the Cybeast's slow,
 * heavy and red, one down a dark way Nebula's purple and breaking up. The
 * picture of what his read says in words ("A strong Navi's signal...",
 * "Something's growling down there...", home_words.c), where a "?" in a
 * box said only that nothing was known. */
#define BEAST_INK rgba(255, 90, 66, 255)
static void wave_row(int x, int y, int kind, int phase, int amp) {
	static const int8_t quick[16] = { 0, 2, 5, 3, -1, -5, -3, 0, 1, 4, 2, -2, -4, -1, 0, 0 };
	static const int8_t heavy[16] = { 0, 0, 1, 3, 6, 7, 6, 3, 0, -3, -6, -7, -6, -3, -1, 0 };
	const int8_t *w = kind == SIGNAL_BEAST ? heavy : quick;
	SDL_Color c = kind == SIGNAL_BEAST ? BEAST_INK : kind == SIGNAL_DARK ? MARK : PLATE_HI;
	int prev = w[phase & 15] * amp / 7;
	for (int i = 0; i < 14; ++i) {
		int v = w[(phase + i + 1) & 15] * amp / 7, lo = v < prev ? v : prev, hi = v < prev ? prev : v;
		/* (a dark way's breaks up: a column in five gone, moving the other way) */
		if (kind != SIGNAL_DARK || (i + FK.t / 7) % 5) fill_rect(x - 7 + i, y + lo, 1, hi - lo + 1, c);
		prev = v;
	}
}

void fork_panel_wave(int x, int y, int phase, int amp) {
	fill_rect(x - 7, y, 14, 1, LOOK_NAVY_LO);
	wave_row(x, y, SIGNAL_NAVI, phase, amp);
}

static void signal_wave(int x, int y, int kind) {
	fill_rect(x - 7, y, 14, 1, LOOK_NAVY_LO);
	/* (the Cybeast's swells and sinks, a breath) */
	int breath = FK.t / 10 % 8;
	wave_row(x, y, kind, FK.t / (kind == SIGNAL_BEAST ? 7 : 3), kind == SIGNAL_BEAST ? 4 + (breath < 4 ? breath : 7 - breath) : 6);
}

/* the guardian's place, 18 x 18 round (x, y): STATUS's slot with his Navi
 * chip's icon where MegaMan knows him, his signal where he does not;
 * EQUIP's corners round the one the cursor's way leads to */
static void guardian_slot(int x, int y, const ForkWay *w, bool on) {
	fill_rect(x - 9, y - 9, 18, 18, WHITE);
	fill_rect(x - 8, y - 8, 16, 16, LOOK_SLOT);
	if (w->known && w->boss_chip) second_chip_icon(w->boss_chip, x - 8, y - 8);
	else if (!w->known || w->signal == SIGNAL_BEAST) signal_wave(x, y, w->signal);
	else { for (int r = 0; r <= 4; ++r) { fill_rect(x - r, y - 4 + r, 2 * r + 1, 1, WHITE); fill_rect(x - r, y + 4 - r, 2 * r + 1, 1, WHITE); } }
	if (on) look_corners(x - 11, y - 11, 22, 22);
}

/* the slot's note, a line or two: a way back's price in the price's gold */
static void slot_note(SDL_Rect s, const char *note) {
	int notes = 0;
	for (const char *l = note; *l; ++notes) {
		const char *e = strchr(l, '|');
		char line[24];
		snprintf(line, sizeof line, "%.*s", e ? (int)(e - l) : (int)strlen(l), l);
		look_caps(s.x + (s.w - look_caps_width(line)) / 2, s.y + 3 + notes * 7, line, LOOK_GOLD, LOOK_NAVY_LO);
		if (!e) break;
		l = e + 1;
	}
}

/* a way's place across the slot, `i` of `n` round its middle, `step` apart */
static int across(int cx, int i, int n, int step) {
	if (n == 1) return cx;
	return n == 2 ? cx + (i ? step : -step) : cx + (i - 1) * 18;
}

/* the ways back: a plate each, out from where he stands */
static void slot_back(SDL_Rect s, int n, int on, int cx, int foot) {
	int py = s.y + 30, bus = s.y + 39;
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < n; ++i) {
			if ((i == on) != (pass == 1)) continue;
			int px = across(cx, i, n, 14);
			Ink k = way_ink(WAY_LINE, i == on);
			SDL_Point pt[4] = { { cx, foot - 5 }, { cx, bus }, { px, bus }, { px, py + 6 } };
			way_line(pt, 4, &k, 0, i == on);
			plate(px, py, WAY_BACK, i == on, 0);
		}
}

/* The Glitch layer's way slips sideways and breaks into dashes now and
 * then, with its row's letters (glitched, below): how far, 0 while it
 * holds. It tears and still joins the guardian's: it does lead there. */
static int slip(int kind) {
	if (kind != WAY_GLITCH || FK.t / 9 % 7) return 0;
	return (FK.t / 3 % 3 - 1) * 2;
}

/* an act's fork: its second layer and the layer in its place, side by side, both on to the one guardian */
static void slot_fork(SDL_Rect s, const int *at, int on, int cx, int foot) {
	int gy = s.y + 11, top = s.y + 24, py = s.y + 32, bus = s.y + 41;
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < 2; ++i) {
			if ((i == on) != (pass == 1)) continue;
			int kind = FK.o.w[at[i]].kind, j = slip(kind), px = across(cx, i, 2, 15) + j;
			Ink k = way_ink(WAY_LINE, i == on);
			SDL_Point pt[6] = { { cx, foot - 5 }, { cx, bus }, { px, bus }, { px, top }, { cx, top }, { cx, gy + 9 } };
			way_line(pt, 6, &k, j ? 4 : 0, i == on);
		}
	for (int i = 0; i < 2; ++i) {
		const ForkWay *w = &FK.o.w[at[i]];
		plate(across(cx, i, 2, 15) + slip(w->kind), py, w->kind, i == on, w->kind == WAY_GLITCH && FK.t / 20 % 3 == 0);
	}
	guardian_slot(cx, gy, &FK.o.w[at[0]], on >= 0);
}

/* A way no A takes leaves the map: no guardian's place stands at its end.
 * It turns off the stem under the others' and runs to the slot's edge:
 * the sealed dark way in dashes, barred there; a route left unfound in
 * dots that thin out and end in nothing. */
static void off_map(int cx, int y, int edge, int kind, bool on) {
	Ink k = way_ink(kind, on);
	if (kind == WAY_SEALED) {
		trace_in(cx + 3, y, edge - 9, y, &k, 4);
		shape(edge - 4, y, WAY_SEALED, k.c, 0);
		return;
	}
	for (int x = cx + 4, step = 3; x < edge - 3; x += step, ++step) fill_rect(x, y - 1, 2, 2, k.c);
}

/* an act's ways: a guardian each, side by side over where he stands; a
 * route found in the dark comes in from off the map, its own green */
static void slot_ways(SDL_Rect s, const int *at, int n, int on, int cx, int foot) {
	int gy = s.y + 13, bus = s.y + 33, edge = s.x + s.w - 1, open = n;
	while (open > 0 && WAY_SHUT(FK.o.w[at[open - 1]].kind)) --open;
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < n; ++i) {
			if ((i == on) != (pass == 1)) continue;
			int kind = FK.o.w[at[i]].kind, gx = across(cx, i, open, 14);
			Ink k = way_ink(kind, i == on);
			SDL_Point pt[4] = { { cx, foot - 5 }, { cx, bus }, { gx, bus }, { gx, gy + 9 } };
			if (i >= open) {
				/* (the stem under a shut way's cursor, and where it leaves the map) */
				if (i == on) way_line(pt, 2, &k, 0, false);
				off_map(cx, bus + 6, edge, kind, i == on);
				continue;
			}
			way_line(pt, 4, &k, 0, i == on);
			/* (found in the dark: it comes in where a shut way leaves, from off the map) */
			if (kind == WAY_SPECIAL) trace_in(cx + 3, bus + 6, edge - 2, bus + 6, &k, 4);
		}
	for (int i = 0; i < open; ++i) guardian_slot(across(cx, i, open, 14), gy, &FK.o.w[at[i]], i == on);
}

/* ---- the way taken (docs/game/ways-on.md, The way taken) ----
 *
 * On A the choice is shown before the screen closes: a light runs the
 * way's line from where MegaMan stands to where it leads, white with a
 * short tail, and a square opens round its end as it arrives. Each kind
 * its own manner: a dark layer's in Nebula's purple, the Glitch layer's
 * stuttering back a step, a way back's out to its plate and home again. */

/* the point `d` pixels along the lit line, its end past it */
static SDL_Point along(int d) {
	for (int i = 0; i + 1 < nlit; ++i) {
		int dx = lit[i + 1].x - lit[i].x, dy = lit[i + 1].y - lit[i].y, len = abs(dx) + abs(dy);
		if (d <= len && len) return (SDL_Point){ lit[i].x + dx * d / len, lit[i].y + dy * d / len };
		d -= len;
	}
	return lit[nlit ? nlit - 1 : 0];
}

/* arrived: a square opens round (x, y), twice */
static void arrived(int x, int y, int age, SDL_Color c) {
	int r = 5 + 2 * (age % 6);
	fill_rect(x - r, y - r, 2 * r + 1, 1, c);
	fill_rect(x - r, y + r, 2 * r + 1, 1, c);
	fill_rect(x - r, y - r, 1, 2 * r + 1, c);
	fill_rect(x + r, y - r, 1, 2 * r + 1, c);
}

static void pulse(int kind) {
	int total = 0, frames = fork_panel_go_frames() - 12, g = FK.go - 6;
	if (!FK.go || nlit < 2 || g < 0) return;
	for (int i = 0; i + 1 < nlit; ++i) total += abs(lit[i + 1].x - lit[i].x) + abs(lit[i + 1].y - lit[i].y);
	/* (a way back's: there and home, the line twice) */
	int reach = kind == WAY_BACK ? 2 * total : total, d = g * reach / frames;
	/* (the Glitch layer's: it falls back a step now and then, under three times a second) */
	if (kind == WAY_GLITCH && g / 8 % 2) d -= 7;
	SDL_Color head = kind == WAY_DARK ? rgba(222, 173, 255, 255) : WHITE;
	if (d >= reach) {
		SDL_Point end = along(kind == WAY_BACK ? 0 : total);
		arrived(end.x, kind == WAY_BACK ? end.y + 5 : end.y - 9, g - frames, head);
		return;
	}
	for (int tail = 3; tail >= 0; --tail) {
		int at = d - tail * 3, r = tail ? 1 : 2;
		if (at < 0) continue;
		SDL_Point q = along(at > total ? 2 * total - at : at);
		fill_rect(q.x - r, q.y - r, 2 * r + 1, 2 * r + 1, tail ? rgba(255, 239, 140, 255) : head);
	}
}

static void slot(int x, int y) {
	SDL_Rect s = look_slot(x, y, SLOT_W, LOOK_NAV_H);
	int at[FORK_MOST], n = fork_panel_rows(FK.page, at), cx = s.x + s.w / 2, on = -1, foot = s.y + s.h - 8;
	for (int i = 0; i < n; ++i) if (at[i] == FK.cursor) on = i;
	slot_note(s, FK.o.note[FK.page]);
	nlit = 0;
	if (!n) return;
	if (FK.o.w[at[0]].kind == WAY_BACK) slot_back(s, n, on, cx, foot);
	else if (n == 2 && FK.o.w[at[1]].alt) slot_fork(s, at, on, cx, foot);
	else slot_ways(s, at, n, on, cx, foot);
	here(cx, foot);
	if (on >= 0) pulse(FK.o.w[at[on]].kind);
}

/* ---- the ways ---- */

/* the Glitch layer's row: its letters break up now and then, as its warp did */
static void glitched(char *s) {
	if (FK.t / 9 % 7) return;
	for (int i = 0; s[i]; ++i)
		if ((i * 7 + FK.t / 9) % 3 == 0 && s[i] != ' ') s[i] = "#%?/"[(i + FK.t / 9) % 4];
}

/* `s` cut to `w` pixels of a list's letters, two dots where it was */
void fork_panel_fit(char *s, int w) {
	size_t n = strlen(s);
	if (look_text_width(s) <= w) return;
	while (n > 2 && look_text_width(s) > w) { s[--n] = 0; s[n - 1] = '.'; if (n > 1) s[n - 2] = '.'; }
}

/* a row's words in their ink: plain, a price in the cursor's gold, news in a list's white */
static void words(int x, int y, const char *t, int ink, SDL_Color plain, int align) {
	/* (gold is a price's alone: news stands in white, where E-Mail's own NEW is orange) */
	SDL_Color c = ink == INK_COST ? LOOK_GOLD : ink == INK_NEW ? LOOK_TEXT : plain;
	look_text(x, y, t, c, LOOK_SHADE, align);
}

/* A row, each laid out alike, in a list's letters: the cursor's arrow, its
 * kind's shape, its name, and at the row's right end its price or its
 * guardian; where two rows share the window, under the name what it holds
 * or pays. */
#define NAME_IN (LOOK_CURSOR_W + 14)
static void small_diamond(int x, int y, SDL_Color c, bool filled) {
	for (int r = 0; r <= 3; ++r) fill_rect(x - r, y - 3 + r, 2 * r + 1, 1, c);
	for (int r = 0; r < 3; ++r) fill_rect(x - r, y + 3 - r, 2 * r + 1, 1, c);
	if (!filled) { fill_rect(x - 1, y - 1, 3, 3, LOOK_NAVY); fill_rect(x, y - 2, 1, 5, LOOK_NAVY); fill_rect(x - 2, y, 5, 1, LOOK_NAVY); }
}

#define ROW_TALL 26   /* a row with room for its second line */
static void row(SDL_Rect f, int r, int way, int h, bool two) {
	const ForkWay *w = &FK.o.w[way];
	/* (a row of one line stands in its cell's middle) */
	int y = f.y + r * h + (two ? 2 : (h - LOOK_TEXT_H) / 2), x = f.x + NAME_IN, right = f.x + f.w - 4;
	bool sealed = WAY_SHUT(w->kind), tall = two;
	SDL_Color ink = sealed ? SEALED_INK : LOOK_TEXT;
	if (r) fill_rect(f.x + 2, f.y + r * h, f.w - 4, 1, LOOK_SHADE);
	if (way == FK.cursor) {
		/* (still and faded while an A would take nothing yet; on the sealed way, which no A takes, the arrow as ever) */
		if (FK.t + 1 >= FORK_SEEN && FK.rest >= FORK_REST) look_cursor(f.x + 2, y + 1);
		else look_cursor_scaled(f.x + 2, y + 1, 1, 110);
	}
	shape(f.x + LOOK_CURSOR_W + 7, y + 6, w->kind, ink, w->kind == WAY_GLITCH && FK.t / 20 % 3 == 0);
	bool side = w->side[0] != 0;
	int side_w = side ? look_text_width(w->side) + (w->side_guardian ? 12 : 5) : 0;
	char name[sizeof w->name];
	snprintf(name, sizeof name, "%s", w->name);
	fork_panel_fit(name, right - side_w - x);
	if (w->kind == WAY_GLITCH) glitched(name);
	look_text(x, y, name, ink, LOOK_SHADE, TEXT_LEFT);
	if (side) words(right, y, w->side, w->side_ink, sealed ? SEALED_INK : FACT, TEXT_RIGHT);
	/* (a guardian's: the slot's diamond before it, hollow for one not met) */
	if (side && w->side_guardian)
		small_diamond(right - side_w + 2, y + 6, w->side_ink == INK_NEW ? LOOK_TEXT : w->side_ink == INK_COST ? LOOK_GOLD : FACT, w->known);
	if (tall && w->fact[0]) words(x, y + LOOK_LINE, w->fact, w->fact_ink, sealed ? SEALED_INK : FACT, TEXT_LEFT);
	/* (a way taken: its row blinks as a list's choice does, the others go dim) */
	if (!FK.go) return;
	if (way != FK.cursor) fill_rect(f.x + 2, f.y + r * h + 1, f.w - 4, h - 1, rgba(8, 49, 82, 170));
	else if (FK.go < 14 && FK.go / 3 % 2 == 0) fill_rect(f.x + 2, f.y + r * h + 1, f.w - 4, h - 1, rgba(255, 255, 255, 70));
}

/* ---- MegaMan's read ---- */

static void navigator(int x, int y, int w) {
	SDL_Rect pg = look_navigator(x, y, w, fork_text_navigator(), FACE_MEGAMAN);
	/* (his read whole, a page of three lines at a time: a box longer than
	 * the page turns to a second as BN6's chat box does, fork_read.c) */
	ForkReadPage page;
	fork_read_page(FK.o.w[FK.cursor].read, (FK.t - FK.moved) / FORK_BOX, pg.w - 8, look_text_width, &page);
	for (int i = 0; i < page.n; ++i) look_text(pg.x + 4, pg.y + 4 + i * LOOK_LINE, page.line[i], LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
	/* (his HP, the box's tag as KeyItem's: the panel stands over the field's HP box, and a risk is weighed against it) */
	int hp = 0, max = 0;
	director_megaman_hp(&hp, &max);
	char tag[24];
	fork_text_hp(tag, sizeof tag, hp, max);
	int tw = look_caps_width(tag) + 8;
	look_tag(x + w - tw - 3, y + 1, tw, 7, tag, LOOK_BAND);
}

/* The same bracket as slot_fork. Both relays stay lit, each ending at
 * the chip it carries. On A the two pulses leave together. */
void fork_panel_radio(int x, int y, const int chips[2], int age, int go) {
	SDL_Rect s = look_slot(x + SLOT_X, y + NAV_Y, SLOT_W, LOOK_NAV_H);
	int cx = s.x + s.w / 2, foot = s.y + s.h - 8, bus = s.y + 41, gy = s.y + 12;
	for (int i = 0; i < 2; ++i) {
		int px = across(cx, i, 2, 14);
		Ink k = i ? (Ink){ rgba(255, 140, 206, 255), rgba(189, 74, 148, 255), 3 } : (Ink){ TRACE_OFF, TRACE_OFF_LO, 3 };
		SDL_Point pt[4] = { { cx, foot - 5 }, { cx, bus }, { px, bus }, { px, gy + 9 } };
		way_line(pt, 4, &k, 0, true);
		int t = go ? (24 - go) * 2 : (age / 2 + i * 18) % 46;
		if (t <= 36) {
			SDL_Point p = along(t);
			fill_rect(p.x - 1, p.y - 1, 3, 3, WHITE);
		}
		signal_plate(px, s.y + 31, WAY_CROSSTALK, 0, k, i ? rgba(255, 214, 231, 255) : PLATE_HI);
		fill_rect(px - 9, gy - 9, 18, 18, WHITE);
		second_chip_icon(chips[i], px - 8, gy - 8);
		if (go && go <= 7) look_corners(px - 11, gy - 11, 22, 22);
	}
	here(cx, foot);
}

static void screen(int x0, int y0) {
	int at[FORK_MOST], other[FORK_MOST], n = fork_panel_rows(FK.page, at);
	look_screen(x0, y0, CORE_W, CORE_H, fork_text_title(FK.page));
	/* (the band's right end: where the panel has a second page, the keys
	 * that turn to it and its name, as E-Mail names START:SORT; else nothing) */
	if (fork_panel_rows(!FK.page, other) > 0) {
		/* (clear of the band's stripes, which ran through its letters) */
		int hw = look_hint_width(fork_text_turn(), fork_text_page(!FK.page));
		fill_rect(x0 + CORE_W - 10 - hw - 4, y0 + 9, hw + 8, 9, LOOK_GREEN);
		look_band_hint(x0, y0, CORE_W, fork_text_turn(), fork_text_page(!FK.page));
	}
	SDL_Rect f = look_window(x0 + WIN_X, y0 + WIN_Y, WIN_W, WIN_H, 0, false);
	int h = f.h / (n > 2 ? n : 2);
	/* (the page's rows alike: a second line where the cells have room and any row has one) */
	bool two = false;
	for (int r = 0; r < n; ++r) two |= h >= ROW_TALL && FK.o.w[at[r]].fact[0];
	for (int r = 0; r < n; ++r) row(f, r, at[r], h, two);
	slot(x0 + SLOT_X, y0 + NAV_Y);
	navigator(x0 + NAV_X, y0 + NAV_Y, CORE_W - NAV_X - LOOK_RAIL - 1);
}

/* The screen; and closed, its halves parting from the middle over the
 * game, where MegaMan stands on the pad and BN6's warp has begun: the
 * choice opens onto the way it took (a screen gone in one frame was the
 * "plop" the owner named). */
void director_draw_fork(void) {
	int x0 = P.core_x, y0 = P.core_y;
	if (FK.up) {
		screen(x0, y0);
		look_fade_in(x0, y0, CORE_W, CORE_H, FK.t);
		return;
	}
	if (FK.closing <= 0) return;
	int t = FORK_CLOSE - FK.closing + 1, off = CORE_H / 2 * t * t / (FORK_CLOSE * FORK_CLOSE);
	for (int half = 0; half < 2; ++half) {
		SDL_Rect clip = { x0, y0 + (half ? CORE_H / 2 + off : 0), CORE_W, CORE_H / 2 - off };
		gfx_clip(&clip);
		screen(x0, y0 + (half ? off : -off));
	}
	gfx_clip(NULL);
}

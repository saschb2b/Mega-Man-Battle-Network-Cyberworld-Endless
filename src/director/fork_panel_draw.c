/* The ROUTE panel's picture (fork_panel.h), a PET screen as BN6's: the
 * band with the screen's name, two tabs where earlier areas are open,
 * the ways in a window across the screen, a row each,
 * laid out alike in a list's letters: its kind's shape and its name, at
 * the row's right end its price in the cursor's gold or its guardian (NEW
 * for one not met, as E-Mail marks a mail), and under the name what it
 * holds or pays; at the foot STATUS's slot with the route from HERE to
 * the guardian, each way's kind its shape, the way under the cursor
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

#include "controls_prompt.h"
#include "director.h"
#include "fork_panel_state.h"
#include "fork_panel_text.h"
#include "fork_read.h"
#include "gfx.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"
#include "second_art.h"
#include "text.h"

#define WIN_X 6
#define WIN_Y 15
#define WIN_W (CORE_W - 2 * WIN_X)
#define NAV_H (LOOK_NAV_H + 2)
#define NAV_Y (CORE_H - LOOK_RAIL - NAV_H)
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
		/* (a way back: an arrow to the left) */
		for (int r = 0; r < 4; ++r) fill_rect(x - 3 + r, y - r, 1, 2 * r + 1, c);
		fill_rect(x, y - 1, 4, 3, c);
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
 * in a slot of his own: his Navi chip's icon where MegaMan has
 * met him, his signal where he has not. The way under the cursor is the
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

/* Draw the selected path last, gold and one pixel wider. */
static Ink way_ink(int kind, bool on) {
	if (on) return (Ink){ TRACE_ON, TRACE_ON_LO, 3 };
	if (FK.go || WAY_SHUT(kind)) return (Ink){ SHUT_INK, LOOK_NAVY_LO, 2 };
	if (kind == WAY_SPECIAL) return (Ink){ ROUTE_INK, ROUTE_INK_LO, 2 };
	return (Ink){ TRACE_OFF, TRACE_OFF_LO, 2 };
}

/* A path belongs to this drawing only. Its points also drive the
 * light on confirmation, so it always follows the displayed bends. */
typedef struct { SDL_Point pt[6]; int n; } Path;

/* the point `d` pixels along the lit line, its end past it */
static SDL_Point along(const Path *p, int d) {
	const SDL_Point *lit = p->pt;
	for (int i = 0; i + 1 < p->n; ++i) {
		int dx = lit[i + 1].x - lit[i].x, dy = lit[i + 1].y - lit[i].y, len = abs(dx) + abs(dy);
		if (d <= len && len) return (SDL_Point){ lit[i].x + dx * d / len, lit[i].y + dy * d / len };
		d -= len;
	}
	return lit[p->n - 1];
}

static int path_length(const Path *p) {
	int total = 0;
	for (int i = 1; i < p->n; ++i)
		total += abs(p->pt[i].x - p->pt[i - 1].x) + abs(p->pt[i].y - p->pt[i - 1].y);
	return total;
}

/* Let a small glint run along the selected trace at rest. The
 * larger light and the arrival flash belong to confirmation alone. */
static void glint(const Path *p) {
	int tick = (FK.t - FK.moved) % 100;
	if (FK.go || tick >= 64) return;
	int total = path_length(p);
	for (int i = 0; i < 4; ++i) {
		int d = tick * total / 64 - i;
		if (d < 0) break;
		SDL_Point pos = along(p, d);
		fill_rect(pos.x, pos.y, 1, 1, i < 2 ? WHITE : rgba(255, 239, 140, 255));
	}
}

static void way_line(const Path *path, Ink k, int gap, bool preview) {
	for (int i = 1; i < path->n; ++i) {
		SDL_Point a = path->pt[i - 1], b = path->pt[i];
		trace_in(a.x, a.y, b.x, b.y, &k, gap);
	}
	if (preview) glint(path);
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

static void plate(int x, int y, int kind, bool on) {
	Ink k = way_ink(kind, on);
	int tear = kind == WAY_GLITCH && FK.t / 20 % 3 == 0;
	SDL_Color hi = on ? rgba(255, 239, 140, 255) : kind == WAY_SPECIAL || FK.go ? k.c : PLATE_HI;
	signal_plate(x, y, kind, tear, k, hi);
}

/* The starting point has its own shape and label. It can't be mistaken
 * for one more layer or one of the guardian slots. */
static void here(int x, int y) {
	const char *label = fork_text_here();
	int w = look_caps_width(label);
	look_box(x - w / 2 - 3, y - 5, w + 6, 11, LOOK_GREEN_LO);
	look_caps(x - w / 2, y - 2, label, LOOK_TEXT, LOOK_PANEL_SHADE);
}

/* A signal MegaMan cannot name, a wave across the guardian's place as a
 * scope draws one, moving: a Navi's quick and even, the Cybeast's slow,
 * heavy and red, one down a dark way Nebula's purple and breaking up. The
 * wave describes the signal without giving away a name. */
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

static void signal_wave(int x, int y, int kind, int phase) {
	fill_rect(x - 7, y, 14, 1, LOOK_NAVY);
	/* (the Cybeast's swells and sinks, a breath) */
	int breath = FK.t / 10 % 8;
	wave_row(x, y, kind, phase + FK.t / (kind == SIGNAL_BEAST ? 7 : 3), kind == SIGNAL_BEAST ? 4 + (breath < 4 ? breath : 7 - breath) : 6);
}

/* Keep the 16-pixel chip whole even with three endpoints. Only the
 * selected one carries the bright frame. Draw its corners last. */
static void guardian_slot(int x, int y, const ForkWay *w, bool on) {
	fill_rect(x - 9, y - 9, 18, 18, on ? LOOK_PAGE : LOOK_SHADE);
	fill_rect(x - 8, y - 8, 16, 16, LOOK_NAVY_LO);
	if (w->known && w->boss_chip) second_chip_icon(w->boss_chip, x - 8, y - 8);
	else if (!w->known || w->signal == SIGNAL_BEAST) signal_wave(x, y, w->signal, (x - P.core_x) / 5);
	else for (int r = -4; r <= 4; ++r) fill_rect(x - 4 + abs(r), y + r, 9 - 2 * abs(r), 1, WHITE);
	if (FK.go && !on) fill_rect(x - 9, y - 9, 18, 18, rgba(8, 49, 82, 170));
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

/* A revisit is a round trip. Leave by the outside of its plate and
 * turn back down the middle, ending at HERE even with one trip left. */
static Path slot_back(SDL_Rect s, int n, int on, int cx, int foot) {
	int py = s.y + 31, top = n == 1 ? py : s.y + 19;
	Path lit = { 0 };
	for (int j = 1; j <= n; ++j) {
		int i = (on + j) % n, px = across(cx, i, n, 18);
		int out = n == 1 ? cx + 19 : px, back = n == 1 ? cx - 19 : cx;
		Path p = { { { cx, foot }, { out, foot }, { out, top }, { back, top }, { back, foot }, { cx, foot } }, 6 };
		way_line(&p, way_ink(WAY_BACK, i == on), 0, i == on);
		plate(px, py, WAY_BACK, i == on);
		if (i == on) lit = p;
	}
	return lit;
}

/* The Glitch layer's way slips sideways and breaks into dashes now and
 * then, with its row's letters (glitched, below): how far, 0 while it
 * holds. It tears and still joins the guardian's: it does lead there. */
static int slip(int kind) {
	if (kind != WAY_GLITCH || FK.t / 9 % 7) return 0;
	return (FK.t / 3 % 3 - 1) * 2;
}

/* One choice of middle layer. Both branches arrive at the very
 * same signal. The bracket arms leave room for the Glitch plate to slip. */
static Path slot_fork(SDL_Rect s, const int *at, int on, int cx, int foot) {
	int gy = s.y + 11, top = s.y + 23, py = s.y + 32, bus = s.y + 41;
	Path lit = { 0 };
	for (int j = 1; j <= 2; ++j) {
		int i = (on + j) % 2, kind = FK.o.w[at[i]].kind, shift = slip(kind);
		int px = across(cx, i, 2, 17) + shift;
		Path p = { { { cx, foot - 5 }, { cx, bus }, { px, bus }, { px, top }, { cx, top }, { cx, gy + 9 } }, 6 };
		way_line(&p, way_ink(kind, i == on), shift ? 4 : 0, i == on);
		plate(px, py, kind, i == on);
		if (i == on) lit = p;
	}
	guardian_slot(cx, gy, &FK.o.w[at[on]], true);
	look_corners(cx - 11, gy - 11, 22, 22);
	return lit;
}

/* A place a row can point to without being able to take it. The
 * sealed way stops at its bar. A missed one fades out in dots. */
static void off_map(int x, int y, int kind, Ink k) {
	if (kind == WAY_SEALED) {
		trace_in(x, y - 4, x, y - 16, &k, 4);
		shape(x, y - 20, kind, k.c, 0);
	} else {
		for (int d = 4, step = 3; d < 24; d += step, ++step)
			fill_rect(x - 1, y - d, 2, 2, k.c);
	}
}

/* At home each column is a different destination, in list order.
 * First comes the row's plate, then one small stop for the middle
 * layer. The Nest goes straight to its guardian. */
static Path slot_ways(SDL_Rect s, const int *at, int n, int on, int cx, int foot) {
	/* The legend replaces the guardian alone. The two ways share
	 * their first two layers, so the split belongs at the very top. */
	bool legend = n == 2 && FK.o.w[at[1]].kind == WAY_LEGEND;
	int gy = s.y + 11, bus = s.y + (legend ? 24 : 41);
	Path lit = { 0 };
	for (int j = 1; j <= n; ++j) {
		int i = (on + j) % n, x = across(cx, i, n, 15);
		const ForkWay *w = &FK.o.w[at[i]];
		Ink k = way_ink(w->kind, i == on);
		Path p = { { { cx, foot - 5 }, { cx, bus }, { x, bus }, { x, gy + 9 } }, 4 };
		if (WAY_SHUT(w->kind)) {
			p.n = 3;
			way_line(&p, k, 0, false);
			off_map(x, bus, w->kind, k);
			continue;
		}
		way_line(&p, k, 0, i == on);
		if (w->steps > 1 && (!legend || i == on)) {
			int px = legend ? cx : x, py = s.y + (legend ? 35 : 33);
			plate(px, py, w->kind, i == on);
			fill_rect(px - 3, py - 12, 7, 5, PLATE_INK);
			fill_rect(px - 2, py - 11, 5, 3, k.c);
		}
		if (w->kind == WAY_SPECIAL) trace_in(x + 2, bus, s.x + s.w - 1, bus, &k, 4);
		guardian_slot(x, gy, w, i == on);
		if (i == on) {
			int r = n == 3 ? 10 : 11;
			look_corners(x - r, gy - r, 2 * r, 2 * r);
			lit = p;
		}
	}
	return lit;
}

/* ---- the way taken (docs/game/ways-on.md, The way taken) ----
 *
 * On A the choice is shown before the screen closes: a light runs the
 * way's line from where MegaMan stands to where it leads, white with a
 * short tail, and a square opens round its end as it arrives. Each kind
 * its own manner: a dark layer's in Nebula's purple, the Glitch layer's
 * stuttering back a step, a way back's out to its plate and home again. */

/* arrived: a square opens round (x, y), twice */
static void arrived(int x, int y, int age, SDL_Color c, SDL_Rect s) {
	int r = 5 + 2 * (age % 6);
	SDL_Rect edges[] = { { x - r, y - r, 2 * r + 1, 1 }, { x - r, y + r, 2 * r + 1, 1 },
		{ x - r, y - r, 1, 2 * r + 1 }, { x + r, y - r, 1, 2 * r + 1 } };
	for (int i = 0; i < 4; ++i) {
		SDL_Rect f;
		if (SDL_IntersectRect(&s, &edges[i], &f)) fill_rect(f.x, f.y, f.w, f.h, c);
	}
}

static void pulse(int kind, const Path *p, SDL_Rect s) {
	int frames = fork_panel_go_frames() - 12, g = FK.go - 6;
	if (p->n < 2 || g < 0) return;
	int total = path_length(p);
	int d = g * total / frames;
	/* (the Glitch layer's: it falls back a step now and then, under three times a second) */
	if (kind == WAY_GLITCH && g / 8 % 2) d -= 7;
	SDL_Color head = kind == WAY_DARK ? rgba(222, 173, 255, 255) : WHITE;
	if (d >= total) {
		SDL_Point end = along(p, total);
		arrived(end.x, kind == WAY_BACK ? end.y : end.y - 9, g - frames, head, s);
		return;
	}
	for (int tail = 3; tail >= 0; --tail) {
		int at = d - tail * 3, r = tail ? 1 : 2;
		if (at < 0) continue;
		SDL_Point q = along(p, at);
		fill_rect(q.x - r, q.y - r, 2 * r + 1, 2 * r + 1, tail ? rgba(255, 239, 140, 255) : head);
	}
}

static void slot(int x, int y) {
	SDL_Rect s = look_slot(x, y, SLOT_W, NAV_H);
	int at[FORK_MOST], n = fork_panel_rows(FK.page, at), cx = s.x + s.w / 2, on = -1, foot = s.y + s.h - 7;
	for (int i = 0; i < n; ++i) if (at[i] == FK.cursor) on = i;
	if (on < 0) return;
	slot_note(s, FK.o.note[FK.page]);
	Path lit;
	if (FK.page == FORK_PAGE_BACK) lit = slot_back(s, n, on, cx, foot);
	else if (n == 2 && FK.o.w[at[1]].alt) lit = slot_fork(s, at, on, cx, foot);
	else lit = slot_ways(s, at, n, on, cx, foot);
	here(cx, foot);
	pulse(FK.o.w[FK.cursor].kind, &lit, s);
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
static SDL_Color word_ink(int ink, SDL_Color plain) {
	return ink == INK_COST ? LOOK_GOLD : ink == INK_NEW ? LOOK_TEXT : plain;
}

static void small_diamond(int x, int y, SDL_Color c, bool filled, SDL_Color bg) {
	for (int r = 0; r <= 3; ++r) fill_rect(x - r, y - 3 + r, 2 * r + 1, 1, c);
	for (int r = 0; r < 3; ++r) fill_rect(x - r, y + 3 - r, 2 * r + 1, 1, c);
	if (!filled) {
		fill_rect(x - 1, y - 1, 3, 3, bg);
		fill_rect(x, y - 2, 1, 5, bg);
		fill_rect(x - 2, y, 5, 1, bg);
	}
}

/* Give the arrow its full travel beside the plate. A locked route
 * keeps its muted mark even when the cursor stops to read it. */
static void row_mark(int x, int cy, const ForkWay *w, bool focus) {
	if (focus) {
		if (FK.t + 1 >= FORK_SEEN && FK.rest >= FORK_REST) look_cursor(x, cy - 5);
		else look_cursor_scaled(x, cy - 5, 1, 110);
	}
	int cx = x + LOOK_CURSOR_W + 10;
	if (WAY_SHUT(w->kind)) shape(cx, cy, w->kind, SEALED_INK, 0);
	else plate(cx, cy, w->kind, focus);
}

/* Line up the guardian or cost with the place it belongs to. One
 * line of text sits in the middle when the route has no second line. */
static void row(SDL_Rect cell, const ForkWay *w, bool focus) {
	bool sealed = WAY_SHUT(w->kind);
	bool fact = cell.h >= 2 * LOOK_LINE && w->fact[0];
	/* The longest fact needs 188 of the 189 pixels beside the plate. */
	int x = cell.x + 25, right = cell.x + cell.w - 4;
	int gap = cell.h < 30 ? LOOK_LINE : LOOK_NAV_LINE;
	int y = cell.y + (cell.h - LOOK_TEXT_H - (fact ? gap : 0)) / 2;
	SDL_Color ink = sealed ? SEALED_INK : LOOK_TEXT;
	if (focus) fill_rect(cell.x, cell.y, cell.w, cell.h, LOOK_NAVY_LO);
	row_mark(cell.x - LOOK_FRAME, cell.y + cell.h / 2, w, focus);
	int side_w = w->side[0] ? look_text_width(w->side) + (w->side_guardian ? 14 : 6) : 0;
	char name[sizeof w->name];
	int room = right - side_w - x;
	const char *place = w->short_name && look_text_width(w->name) > room ? w->short_name : w->name;
	snprintf(name, sizeof name, "%s", place);
	fork_panel_fit(name, room);
	if (w->kind == WAY_GLITCH) glitched(name);
	look_text(x, y, name, ink, LOOK_SHADE, TEXT_LEFT);
	if (side_w) {
		SDL_Color side = word_ink(w->side_ink, sealed ? SEALED_INK : FACT);
		look_text(right, y, w->side, side, LOOK_SHADE, TEXT_RIGHT);
		if (w->side_guardian) small_diamond(right - side_w + 4, y + 6, side, w->known, focus ? LOOK_NAVY_LO : LOOK_NAVY);
	}
	if (fact) look_text(x, y + gap, w->fact, word_ink(w->fact_ink, FACT), LOOK_SHADE, TEXT_LEFT);
	/* A way taken blinks as a list's choice does, the others go dim. */
	if (!FK.go) return;
	if (!focus) fill_rect(cell.x, cell.y, cell.w, cell.h, rgba(8, 49, 82, 170));
	else if (FK.go < 14 && FK.go / 3 % 2 == 0) fill_rect(cell.x, cell.y, cell.w, cell.h, rgba(255, 255, 255, 70));
}

/* ---- MegaMan's read ---- */

/* The notches follow the wrapped pages, including when a single box
 * spans two pages. No notches for a read that never turns. */
static void navigator_strip(int x, int y, int w, int turn, int pages) {
	look_caps(x + 5, y + 4, fork_text_navigator(), LOOK_NAVY_LO, (SDL_Color){ 0 });
	int hp = 0, max = 0;
	director_megaman_hp(&hp, &max);
	char tag[24];
	fork_text_hp(tag, sizeof tag, hp, max);
	int tw = pixfont_width(tag, 1) + 10;
	if (tw < 78) tw = 78;
	int left = x + w - tw - 3;
	look_box(left, y + 1, tw, 11, LOOK_NAVY_LO);
	pixfont_draw(left + tw / 2, y + 3, tag, LOOK_PAGE, (SDL_Color){ 0 }, PIXFONT_CENTER, 1);
	if (pages < 2) return;
	int start = x + 5 + look_caps_width(fork_text_navigator());
	int step = (left - start - 4) / pages;
	if (step > 7) step = 7;
	if (step < 3) return;
	int px = (start + left - pages * step) / 2 + 1;
	for (int i = 0; i < pages; ++i)
		fill_rect(px + step * i, y + 5, step - 2, 3, i == turn % pages ? LOOK_NAVY_LO : LOOK_PAGE);
}

static void navigator(int x, int y, int w) {
	look_info(x, y, w, NAV_H, NULL);
	SDL_Rect pg = look_navigator_page(x, y + 12, w, FACE_MEGAMAN);
	ForkReadPage page;
	int turn = (FK.t - FK.moved) / FORK_BOX;
	int pages = fork_read_page(FK.o.w[FK.cursor].read, turn, pg.w - 8, look_text_width, &page);
	navigator_strip(x, y, w, turn, pages);
	int top = pg.y + (pg.h - LOOK_TEXT_H - (page.n - 1) * LOOK_NAV_LINE) / 2;
	for (int i = 0; i < page.n; ++i)
		look_text(pg.x + 4, top + i * LOOK_NAV_LINE, page.line[i], LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
}

/* The same bracket as slot_fork. Both relays stay lit, each ending at
 * the chip it carries. On A the two pulses leave together. */
void fork_panel_radio(int x, int y, const int chips[2], int age, int go) {
	SDL_Rect s = look_slot(x + SLOT_X, y + CORE_H - LOOK_RAIL - LOOK_NAV_H, SLOT_W, LOOK_NAV_H);
	int cx = s.x + s.w / 2, foot = s.y + s.h - 7, bus = s.y + 40, gy = s.y + 12;
	for (int i = 0; i < 2; ++i) {
		int px = across(cx, i, 2, 16);
		Ink k = i ? (Ink){ rgba(255, 140, 206, 255), rgba(189, 74, 148, 255), 3 } : (Ink){ TRACE_OFF, TRACE_OFF_LO, 3 };
		Path path = { { { cx, foot - 5 }, { cx, bus }, { px, bus }, { px, gy + 9 } }, 4 };
		way_line(&path, k, 0, false);
		int t = go ? (24 - go) * 2 : (age / 2 + i * 18) % 46;
		if (t <= 36) {
			SDL_Point p = along(&path, t);
			fill_rect(p.x - 1, p.y - 1, 3, 3, WHITE);
		}
		signal_plate(px, s.y + 31, WAY_CROSSTALK, 0, k, i ? rgba(255, 214, 231, 255) : PLATE_HI);
		fill_rect(px - 9, gy - 9, 18, 18, WHITE);
		second_chip_icon(chips[i], px - 8, gy - 8);
		if (go && go <= 7) look_corners(px - 11, gy - 11, 22, 22);
	}
	here(cx, foot);
}

/* A tab belongs to the list it opens. The current one joins the list
 * below it. Only the other one carries a key, since either shoulder
 * switches pages. Reserve extra room for a long binding. */
#define TAB_H 10
static void tabs(SDL_Rect f) {
	int other = !FK.page;
	uint32_t key = other == FORK_PAGE_BACK ? BTN_R : BTN_L;
	int kw = control_key_width(key), y = f.y - TAB_H - 3;
	const char *label = fork_text_page(other);
	int width = pixfont_width(label, 1) + 5 + kw;
	int span = width + 12 > f.w / 2 ? width + 12 : f.w / 2;
	int x = f.x + (other ? f.w - span : 0), active = f.x + (other ? 0 : span);
	int start = x + (span - width) / 2;
	control_key(start, y, key, false);
	pixfont_draw(start + kw + 5, y + 3, label, LOOK_NAVY_LO, (SDL_Color){ 0 }, PIXFONT_LEFT, 1);
	int w = f.w - span;
	fill_rect(active + 1, y, w - 2, f.y - y, LOOK_NAVY);
	fill_rect(active, y + 1, w, f.y - y - 1, LOOK_NAVY);
	const char *current = fork_text_page(FK.page);
	look_title(active + (w - look_title_width(current)) / 2, y + 3, current, LOOK_TEXT);
}

static void screen(int x0, int y0) {
	int at[FORK_MOST], other[FORK_MOST], n = fork_panel_rows(FK.page, at);
	look_screen(x0, y0, CORE_W, CORE_H, fork_text_title());
	bool paged = fork_panel_rows(!FK.page, other) > 0;
	SDL_Rect f = look_window(x0 + WIN_X, y0 + WIN_Y, WIN_W, WIN_H, paged ? TAB_H : 0, false);
	if (paged) tabs(f);
	/* Say shared stops once. In later cycles one trip may lack a heal. */
	if (FK.page == FORK_PAGE_BACK && n == 2 && !strcmp(FK.o.w[at[0]].fact, FK.o.w[at[1]].fact)) {
		f.h -= 16;
		SDL_Rect note = look_panel(f.x, f.y + f.h, f.w, 16);
		look_text(note.x + note.w / 2, note.y, FK.o.w[at[0]].fact, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_CENTER);
	}
	for (int r = 0; r < n; ++r) {
		int top = f.y + r * f.h / n, bottom = f.y + (r + 1) * f.h / n;
		SDL_Rect cell = { f.x, top, f.w, bottom - top };
		row(cell, &FK.o.w[at[r]], at[r] == FK.cursor);
		if (r) look_rule(f.x + 3, top, f.w - 6, LOOK_SHADE);
	}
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

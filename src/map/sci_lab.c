/* sci_lab.h. The room is one picture of inks, an ink a colour of one of
 * the donors' palettes, drawn from the back to the front and cut into
 * BN6's 256-colour tiles (docs/rom/world.md). A donor is read, cut from
 * and let go before the next: a handheld holds one map of theirs at a
 * time. Lines and places are the room's own coordinates: its picture's,
 * OX further left. */
#include "sci_lab.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "bytes.h"
#include "claims.h"
#include "coords.h"
#include "emu.h"
#include "lz.h"
#include "netmap.h"
#include "rom.h"

enum { W = SCI_LAB_W, H = SCI_LAB_H, OX = 112, TW = W / 8, TH = H / 8, CELLS = TW * TH };
/* 256 inks each: the lab BN5's Dr. Hikari works in, the room of its
 * mainframe, its lobby, the control room of BN4's NAXA; and ours */
enum { DESK = 0, MAIN = 256, LOBBY = 512, NAXA = 768, OURS = 1024, INKS = OURS + 64 };
enum { BANDS = 12, CITY = OURS + 3 * BANDS, CITY_LIT, SCREEN, SCREEN_LINE, LAMP, LAMP_BULB = LAMP + 4, LAMP_INKS = 9, CRAYON = LAMP + LAMP_INKS };
_Static_assert((int)CRAYON < (int)INKS, "Too many inks of ours");

typedef struct {
	AreaSrc src;
	uint16_t ink[INKS];     /* RGB555 */
	uint16_t picture[H][W];
} Lab;

/* ---- the drawing ---- */

static void dot(Lab *r, int u, int v, int ink) {
	if ((unsigned)(u + OX) < W && (unsigned)v < H) r->picture[v][u + OX] = (uint16_t)ink;
}
/* ... only where nothing is yet: the floor goes under what stands on it */
static void under(Lab *r, int u, int v, int ink) {
	if ((unsigned)(u + OX) < W && (unsigned)v < H && !r->picture[v][u + OX]) r->picture[v][u + OX] = (uint16_t)ink;
}

/* The donor's own colour at a pixel of its map, 0 where it has none */
static int donor(const Lab *r, int u, int v) {
	int w = r->src.tw * 8;
	return u >= 0 && u < w && v >= 0 && v < r->src.th * 8 ? r->src.idx[v * w + u] : 0;
}

static bool in(const uint8_t *set, int c) {
	for (; set && *set; ++set) if (*set == c) return true;
	return false;
}

/* A piece of a donor, w by h pixels from (u, v), set down at (to_u, to_v)
 * without the colours in `drop`. Along a wall that falls to the right its
 * rows are read and laid a row lower every two across. */
typedef struct { int u, v, w, h, to_u, to_v; bool falls; const uint8_t *drop, *only; } Piece;

static void piece(Lab *r, int inks, const Piece *p) {
	for (int i = 0; i < p->w; ++i) {
		int from = p->falls ? (p->u + i) / 2 - p->u / 2 : 0, to = p->falls ? (p->to_u + i) / 2 - p->to_u / 2 : 0;
		for (int j = 0; j < p->h; ++j) {
			int c = donor(r, p->u + i, p->v + from + j);
			if (c && !in(p->drop, c) && (!p->only || in(p->only, c))) dot(r, p->to_u + i, p->to_v + to + j, inks + c);
		}
	}
}

/* ---- the lines of the room ---- */

/* The walls from left to right: his corner's own two (they meet at NOOK),
 * the long one to the bay, the bay, and the right one */
enum { LEFT = -OX, NOOK = 26, NOOK_END = 90, BAY = 240, BAY_END = 304, RIGHT = 464, WALL_H = 160 };

/* The row a wall's foot is in at column u: the floor's first */
static int foot(int u) {
	if (u < NOOK) return 250 + (NOOK - 1 - u) / 2;
	if (u < NOOK_END) return 250 + (u - NOOK) / 2;
	if (u < BAY) return 327 - u / 2;
	return u < BAY_END ? 207 : 207 + (u - BAY_END) / 2;
}
/* The floor's last row there: two edges to the front, the nearer one's */
static int edge_left(int u) { return foot(LEFT) + (u - LEFT) / 2; }
static int edge_right(int u) { return foot(RIGHT - 1) + (RIGHT - 1 - u) / 2; }
static int edge(int u) { return edge_left(u) < edge_right(u) ? edge_left(u) : edge_right(u); }

static bool lab_floor(int cx, int cy) {
	int x = 8 * cx + 4, y = 8 * cy + 4, u = W / 2 - OX + x + y, v = H / 2 + (y - x) / 2;
	return u >= LEFT && u < RIGHT && v >= foot(u) && v < edge(u);
}

/* Light walls face the lights, dark ones do not. The long one is the
 * lobby's own, its orange line with it, and past the corner without the
 * half of a box that would come out of it. */
static void walls(Lab *r) {
	enum { RIM = LOBBY + 41, RIM_ROWS = 20, LINE_ROWS = 25, PANEL = 48, BOX_END = 96, BOX_ROW = 80 };
	for (int u = LEFT; u < RIGHT; ++u) {
		bool light = (u >= NOOK && u < NOOK_END) || u >= BAY_END, lobby = u >= NOOK_END && u < BAY, bay = u >= BAY && u < BAY_END;
		int s = 64 + (u - PANEL + 2 * PANEL) % PANEL;
		for (int k = 0; k < WALL_H; ++k) {
			int c = k < RIM_ROWS ? RIM : k < LINE_ROWS ? LOBBY + (light ? 39 : 43) : LOBBY + (light ? 40 : bay ? 42 : 44);
			if (lobby && (u >= BOX_END || k < BOX_ROW)) c = LOBBY + donor(r, s, 167 - s / 2 + k);
			dot(r, u, foot(u) - WALL_H + k, c);
		}
	}
}

static int floor_ink(const Lab *r, int u, int v) { return DESK + donor(r, 144 + ((u - 16) & 63), 208 + (v & 31)); }

/* 32 rows of what the floor is laid on, under its two edges */
static void floor_of(Lab *r) {
	enum { SKIRT = 32 };
	for (int u = LEFT; u < RIGHT; ++u) {
		under(r, u, foot(u), LOBBY + 132);
		for (int v = foot(u); v < edge(u); ++v) under(r, u, v, floor_ink(r, u, v));
		for (int k = 0; k < SKIRT; ++k) under(r, u, edge(u) + k, LOBBY + (edge_left(u) <= edge_right(u) ? 40 : 44));
	}
}

/* The floor's four colours in the shade, the lab's own */
static void shade(Lab *r, int u, int v) {
	static const uint8_t dark[5] = { 0, 154, 155, 156, 157 };
	if ((unsigned)(u + OX) >= W || (unsigned)v >= H) return;
	uint16_t *p = &r->picture[v][u + OX];
	if (*p > DESK && *p <= DESK + 4) *p = (uint16_t)(DESK + dark[*p - DESK]);
}
static void shade_oval(Lab *r, int u, int v, int a, int b) {
	for (int j = -b; j <= b; ++j)
		for (int i = -a; i <= a; ++i)
			if (i * i * b * b + j * j * a * a <= a * a * b * b) shade(r, u + i, v + j);
}

/* ---- the bay ---- */

/* The sky by day from the top of the glass down to the horizon, and what
 * the two panes at an angle take of it */
enum { PANE_L = 212, PANE_R = 332, PANE_TOP = 88, SILL = 178, SILL_UP = 30 };
static const uint8_t sky[3][3][3] = {
	{ { 112, 176, 240 }, { 176, 216, 244 }, { 248, 232, 200 } },
	{ { 64, 144, 232 }, { 120, 184, 244 }, { 192, 228, 248 } },
	{ { 80, 56, 144 }, { 208, 96, 120 }, { 255, 200, 112 } },
};
static const uint16_t pane_tint[3][3] = { { 200, 224, 232 }, { 256, 256, 256 }, { 224, 200, 248 } };
static const uint8_t city[4][3] = { { 120, 144, 184 }, { 104, 136, 176 }, { 64, 40, 88 }, { 8, 10, 34 } };

/* His lamp's: its line, the shade's three, the bulb's two, the arm, the foot's two */
static const uint8_t lamp[LAMP_INKS][3] = {
	{ 28, 24, 34 }, { 244, 236, 208 }, { 212, 196, 160 }, { 156, 136, 116 }, { 255, 214, 120 }, { 255, 246, 204 }, { 150, 152, 168 }, { 92, 92, 112 }, { 140, 140, 160 },
};

static uint16_t rgb555(int r, int g, int b) { return (uint16_t)(r >> 3 | g >> 3 << 5 | b >> 3 << 10); }

static void our_inks(Lab *r, int hour) {
	for (int pane = 0; pane < 3 && hour < 3; ++pane) for (int k = 0; k < BANDS; ++k) {
		int half = (BANDS - 1) * 128, at = k * 256, low = at > half, c[3];
		for (int i = 0; i < 3; ++i) {
			int a = sky[hour][low][i], b = sky[hour][low + 1][i];
			c[i] = (a + (b - a) * (at - low * half) / half) * pane_tint[pane][i] / 256;
		}
		r->ink[OURS + pane * BANDS + k] = rgb555(c[0], c[1], c[2]);
	}
	r->ink[CITY] = rgb555(city[hour][0], city[hour][1], city[hour][2]);
	r->ink[CITY_LIT] = rgb555(255, 224, 128);
	r->ink[SCREEN] = rgb555(24, 72, 120);
	r->ink[SCREEN_LINE] = rgb555(120, 232, 240);
	for (int k = 0; k < LAMP_INKS; ++k) r->ink[LAMP + k] = rgb555(lamp[k][0], lamp[k][1], lamp[k][2]);
	r->ink[CRAYON] = rgb555(224, 120, 32);
}

static int sill(int u) { return u >= BAY && u < BAY_END ? SILL : foot(u) - SILL_UP; }
static int slant(int u) { return PANE_TOP + (u < BAY ? BAY - 1 - u : u > BAY_END ? u - BAY_END : 0) / 2; }

/* Three panes: by night NAXA's own stars, in a dark that is ours to be told
 * from the rest of the room (the first of the day's inks have its colour),
 * by day our sky */
static void panes(Lab *r, int hour) {
	static const uint8_t stars[] = { 192, 193, 194, 195, 196, 197, 198, 0 };
	const struct { int from, to, star_u, night; } pane[3] = {
		{ PANE_L, BAY, 150, donor(r, 166, 100) }, { BAY, BAY_END, 176, 22 }, { BAY_END, PANE_R, 238, donor(r, 250, 100) },
	};
	for (int k = 0; k < 3 && hour == 3; ++k) r->ink[OURS + k * BANDS] = r->ink[NAXA + pane[k].night];
	for (int k = 0; k < 3; ++k) for (int u = pane[k].from; u < pane[k].to; ++u) {
		int top = slant(u), foot_of = sill(u);
		for (int v = top; v < foot_of; ++v) {
			int c = donor(r, pane[k].star_u + u - pane[k].from, v - 24), band = (v - PANE_TOP) / 8;
			dot(r, u, v, hour == 3 && in(stars, c) ? NAXA + c : OURS + k * BANDS + (hour == 3 ? 0 : band < BANDS ? band : BANDS - 1));
		}
		dot(r, u, top - 1, NAXA + 111);
		dot(r, u, top - 2, LOBBY + 42);
		for (int j = 0; j < 3; ++j) dot(r, u, foot_of + j, LOBBY + (j < 2 ? 41 : 38));
	}
	for (int side = 0; side < 2; ++side) {
		int u = side ? PANE_R - 1 : PANE_L, out = side ? 1 : -1;
		for (int v = slant(u) - 2; v < foot(u) - SILL_UP + 2; ++v) {
			dot(r, u + out, v, NAXA + 111);
			dot(r, u + 2 * out, v, LOBBY + 42);
			dot(r, u + 3 * out, v, LOBBY + 41);
		}
	}
}

/* The city below: a house a row, its left side, width and height. After
 * dark someone is still up behind a window here and there. */
static void houses(Lab *r, int hour) {
	static const int16_t house[][3] = {
		{ 212, 10, 14 }, { 222, 8, 22 }, { 230, 10, 10 }, { 240, 8, 17 }, { 248, 6, 27 }, { 254, 14, 12 }, { 268, 12, 16 },
		{ 280, 10, 9 }, { 290, 7, 23 }, { 297, 7, 14 }, { 304, 9, 20 }, { 313, 7, 30 }, { 320, 12, 12 },
	};
	int one_in = hour == 3 ? 4 : hour == 2 ? 7 : 0;
	for (size_t k = 0; k < sizeof house / sizeof *house; ++k)
		for (int i = 0; i < house[k][1]; ++i)
			for (int u = house[k][0] + i, v = SILL - house[k][2], j = 0; v + j < sill(u); ++j) {
				bool window = i & 1 && i < house[k][1] - 1 && j > 1 && j % 3 == 2;
				unsigned at = (unsigned)(i * 73 + j * 151 + (int)k * 211);
				dot(r, u, v + j, window && one_in && (at ^ at >> 3) % (unsigned)one_in == 0 ? CITY_LIT : CITY);
			}
}

/* The cornice over it, and the stand the globe floats on */
static void bay_front(Lab *r) {
	static const uint8_t globe[] = { 1, 56, 57, 58, 59, 60, 76, 77, 78, 79, 0 };
	static const uint8_t behind[] = { 22, 1, 2, 3, 143, 192, 193, 194, 195, 196, 197, 198, 56, 57, 58, 59, 60, 76, 77, 78, 79, 0 };
	enum { FROM = 177, TO = 240, DU = 64 };   /* NAXA's columns, and how far they move */
	for (int u = FROM; u < TO; ++u) {
		int in_u = u - FROM < TO - 1 - u ? u - FROM : TO - 1 - u, deep = in_u < 15 ? in_u : 15;
		for (int v = 48; v < 65 + (deep + 1) / 2; ++v) dot(r, u + DU, v + 24, NAXA + donor(r, u, v));
		int top = in_u < 7 ? 154 : 146, bottom = in_u < 7 ? 178 + in_u / 2 : 184;
		for (int v = top; v < bottom; ++v) {
			int c = donor(r, u, v);
			if (c && !in(behind, c)) dot(r, u + DU, v + 32, NAXA + c);
		}
	}
	piece(r, NAXA, &(Piece){ .u = 194, .v = 128, .w = 28, .h = 27, .to_u = 194 + DU, .to_v = 160, .only = globe });
}

/* ---- what stands along the long wall ---- */

enum { GLASS_U = SCI_LAB_GLASS_X - OX, GLASS_UP = 30, GLASS_W = SCI_LAB_GLASS_W, GLASS_H = SCI_LAB_GLASS_H };

/* The display's frame in NAXA's own metal, a colour of it for each row and
 * column from the outside in */
static int frame_ink(int i, int k) {
	enum { LINE = 111, STEEL = 108, BEZEL = 109, CREAM = 106, GLASS = 159 };
	if (k == -8 || k == GLASS_H + 5) return LINE;
	if (k == -7 || (k == -5 && !(i & 1))) return STEEL;
	if (k == -6) return CREAM;
	if (i < 0) return i == -7 ? LINE : i < -4 ? CREAM : BEZEL;
	if (i >= GLASS_W) return i == GLASS_W ? CREAM : i == GLASS_W + 4 ? LINE : BEZEL;
	return k == GLASS_H ? STEEL : k < 0 || k > GLASS_H ? BEZEL : GLASS;
}
static void display(Lab *r) {
	for (int i = -7; i < GLASS_W + 5; ++i)
		for (int k = -8; k < GLASS_H + 6; ++k) dot(r, GLASS_U + i, foot(GLASS_U + i) - GLASS_UP - GLASS_H + k, NAXA + frame_ink(i, k));
}

/* The mainframe's console, its wall and floor left behind */
static void console(Lab *r) {
	static const uint8_t behind[] = { 20, 2, 3, 4, 43, 0 };
	enum { FROM = 96, TO = 191, DU = 12, DV = -33 };
	for (int u = FROM; u < TO; ++u) {
		int top = u <= 176 ? 280 - (u - FROM) / 2 : 240 + (u - 176) * 8 / 7;
		int last = u < 112 ? 303 + (u - FROM) / 2 : 311 - (u - 112) / 2;
		for (int v = top; v <= last; ++v) {
			int c = donor(r, u, v);
			if (c && !in(behind, c) && !(u >= 176 && c == 8)) dot(r, u + DU, v + DV, MAIN + c);
		}
	}
}

/* ---- his own corner, and the sofas ---- */

/* His PC, on: a parallelogram of light with a few lines of text */
static void pc_screen(Lab *r) {
	static const uint8_t text[10] = { [2] = 9, [4] = 6, [6] = 10 };
	enum { U = -21, V = 243 };
	for (int i = 0; i < 13; ++i)
		for (int k = 0; k < 10; ++k) dot(r, U + i, V - (i + 1) / 2 + k, i && i <= text[k] ? SCREEN_LINE : SCREEN);
}

/* His desk goes round the corner. In BN5's room a machine stands before the
 * end of that side: here it has its drawers twice, an end of its own and
 * what he has been drinking all night. */
enum { DESK_DU = NOOK - 304, DESK_DV = 107 };
static void desk_end(Lab *r) {
	enum { TOP = DESK + 8, RIM = DESK + 9, SOFT = DESK + 10, FACE_RIM = DESK + 11, BACK = DESK + 12, FACE = DESK + 13, LINE = DESK + 14 };
	enum { FROM = 38, CORNER = 48, END = 62, DEEP = 16 };
	static const uint8_t table[] = { 64, 65, 66, 67, 68, 154, 155, 157, 84, 85, 0 };
	for (int u = FROM; u < END; ++u) {
		int back = 235 + (u - NOOK) / 2, front = 259 - (u - CORNER) / 2;
		dot(r, u, back, BACK);
		for (int v = back + 1; v < (u < CORNER ? back + 14 : front); ++v) dot(r, u, v, v == back + 1 && u & 1 ? SOFT : TOP);
		for (int k = 0; u >= CORNER && k <= DEEP; ++k)
			dot(r, u, front + k, k == 0 ? RIM : k < 3 ? FACE_RIM : k == 3 || k == DEEP || u == CORNER || u == END - 1 ? LINE : FACE);
	}
	piece(r, DESK, &(Piece){ .u = 306, .v = 142, .w = CORNER - FROM, .h = 18, .to_u = FROM, .to_v = 147 + DESK_DV, .falls = true });
	for (int u = CORNER; u < END; ++u) for (int k = 1; k < 5; ++k) shade(r, u, 259 + DEEP - (u - CORNER) / 2 + k);
	piece(r, DESK, &(Piece){ .u = 210, .v = 317, .w = 11, .h = 11, .to_u = 44, .to_v = 242, .drop = table });
}

/* His lamp on it, its head bent over his keys. A scene has it on or not. */
static void desk_lamp(Lab *r) {
	static const char inks[] = "oWcdyYabB";
	static const char *const rows[] = {
		"....ooo", "...oWWco", "..oWWccdo", ".oWWccddoo", "oWWccddo.ao", "oWccddo..oao", "oyyydo....oao", ".oYyo.....oao", "..........oao",
		".........oao", ".........oao", "........oao", "........oao", ".......ooaoo", "......obBBbbo", "......obbbbbo", ".......ooooo",
	};
	enum { U = 25, V = 225, ROWS = sizeof rows / sizeof *rows };
	for (int k = 0; k < ROWS; ++k) for (int i = 0; rows[k][i]; ++i) {
		const char *ink = strchr(inks, rows[k][i]);
		if (ink) dot(r, U + i, V + k, LAMP + (int)(ink - inks));
	}
}

/* On the wall over it, by the chart: the crew as somebody drew them who
 * had not drawn before (unknown.md), on a sheet that falls as the wall does */
static void drawing(Lab *r) {
	static const char *const rows[] = {
		"oooooooooooooooooooo", "oWWWWWWWWWWWWWWWWWWo", "oWWWWWWWWWWyyWWWWWWo", "oWyyWWyyWWyWWyWWyyWo", "oWyyWWyyWWyWWyWWyyWo", "oWWyWWWyWWWyyWWWyWWo",
		"oWyyyWyyyWyyyyWyyyWo", "oWWyWWWyWWWyyWWWyWWo", "oWyWyWyWyWWyyWWyWyWo", "oWWWWWWWWWyWWyWWWWWo", "oWWWWWWWWWyWWyWWWWWo", "oWWWWWWWWWWWWWWWWWWo", "oooooooooooooooooooo",
	};
	enum { U = 31, V = 219, PAPER = LAMP + 1, EDGE = LAMP + 3, ROWS = sizeof rows / sizeof *rows };
	for (int k = 0; k < ROWS; ++k) for (int i = 0; rows[k][i]; ++i)
		dot(r, U + i, V + k + i / 2, rows[k][i] == 'y' ? CRAYON : rows[k][i] == 'W' ? PAPER : EDGE);
}

static void his_corner(Lab *r) {
	static const uint8_t room[] = { 1, 2, 3, 4, 39, 40, 41, 42, 43, 44, 45, 46, 101, 0 };
	static const uint8_t wall[] = { 39, 40, 41, 44, 0 };
	static const uint8_t machine[] = { 1, 2, 3, 4, 39, 40, 41, 42, 43, 44, 45, 46, 101, 16, 17, 18, 0 };
	enum { DU = DESK_DU, DV = DESK_DV };
	static const Piece parts[] = {
		{ .u = 240, .v = 95, .w = 57, .h = 50, .to_u = 240 + DU, .to_v = 95 + DV, .drop = room },       /* what he pinned up */
		{ .u = 306, .v = 110, .w = 14, .h = 24, .to_u = 306 + DU, .to_v = 110 + DV, .drop = wall },
		{ .u = 224, .v = 118, .w = 78, .h = 92, .to_u = 224 + DU, .to_v = 118 + DV, .drop = room },     /* the desk, the chair, the coat on the screen */
		{ .u = 298, .v = 126, .w = 18, .h = 37, .to_u = 298 + DU, .to_v = 126 + DV, .drop = machine },
	};
	for (size_t k = 0; k < sizeof parts / sizeof *parts; ++k) piece(r, DESK, &parts[k]);
	desk_end(r);
	desk_lamp(r);
	pc_screen(r);
}

static void sofas(Lab *r) {
	static const uint8_t ground[] = { 1, 2, 3, 4, 6, 40, 44, 132, 154, 155, 156, 157, 158, 0 };
	shade_oval(r, 228, 304, 40, 17);
	shade_oval(r, 252, 318, 32, 14);
	shade_oval(r, 280, 328, 40, 15);
	piece(r, DESK, &(Piece){ .u = 167, .v = 282, .w = 124, .h = 84, .to_u = 191, .to_v = 264, .drop = ground });
	/* (what looks over the nearer one's back in the donor is a few pixels of its other arm) */
	for (int u = 291; u < 298; ++u) for (int v = 301 - (u - 291) / 2; v < 303 - (u - 291) / 2; ++v) dot(r, u, v, floor_ink(r, u, v));
}

/* ---- the room ---- */

static bool from(Lab *r, int slot, int group, int number, int inks) {
	area_src_free(&r->src);
	r->src = (AreaSrc){ 0 };
	if (!area_src_picture(slot, group, number, &r->src)) return false;
	for (int i = 0; i < 256; ++i) {
		uint32_t c = r->src.colors[i];
		r->ink[inks + i] = rgb555(c >> 16 & 0xFF, c >> 8 & 0xFF, c & 0xFF);
	}
	return true;
}

static bool compose(Lab *r, int hour, bool drawn) {
	static const uint8_t chart_wall[] = { 9, 0 };
	our_inks(r, hour);
	if (!from(r, SLOT_BN5, 0x01, 4, LOBBY)) return false;
	walls(r);
	piece(r, LOBBY, &(Piece){ .u = 281, .v = 74, .w = 113, .h = 105, .to_u = 337, .to_v = 117, .falls = true });   /* SciLab's sign */
	if (!from(r, SLOT_BN4, 0x05, 0, NAXA)) return false;
	panes(r, hour);
	houses(r, hour);
	bay_front(r);
	display(r);
	piece(r, NAXA, &(Piece){ .u = 438, .v = 247, .w = 33, .h = 24, .to_u = 50, .to_v = 190, .falls = true, .drop = chart_wall });
	if (!from(r, SLOT_BN5, 0x01, 3, MAIN)) return false;
	console(r);
	if (!from(r, SLOT_BN5, 0x01, 0, DESK)) return false;
	floor_of(r);
	shade_oval(r, 272, 206, 40, 14);
	for (int k = 1; k < 17; ++k) for (int u = 108 + k; u < 214 + k; ++u) shade(r, u, foot(u) + k);
	his_corner(r);
	if (drawn) drawing(r);
	sofas(r);
	return true;
}

/* ---- its colours ---- */

static uint8_t light_of[1 << 15];   /* enum SciLabLight by colour */

int sci_lab_light(uint16_t colour) { return light_of[colour & 0x7FFF]; }

static int ink_light(int ink) {
	static const struct { int16_t inks; uint8_t light, c[12]; } lit[] = {
		{ NAXA, SCI_LAB_GLOBE, { 56, 57, 58, 59, 60, 76, 77, 78, 79 } },
		{ NAXA, SCI_LAB_STAR, { 192, 193, 194, 195, 196, 197, 198 } },
		{ NAXA, SCI_LAB_LIT, { 173, 101, 102, 103 } },                          /* the stand's lamp, the chart */
		{ LOBBY, SCI_LAB_LIT, { 82, 161, 162, 170, 171, 172, 173, 174, 175 } }, /* the wall's line, the sign */
		{ MAIN, SCI_LAB_LAMP, { 21, 33, 76, 83, 86, 107, 124, 145 } },
	};
	if (ink >= LAMP) return ink == LAMP_BULB || ink == LAMP_BULB + 1 ? SCI_LAB_BULB : SCI_LAB_UNLIT;
	if (ink >= OURS) return ink < CITY ? SCI_LAB_SKY : ink == CITY ? SCI_LAB_UNLIT : ink == CITY_LIT ? SCI_LAB_TOWN : ink == SCREEN_LINE ? SCI_LAB_TEXT : SCI_LAB_LIT;
	for (size_t k = 0; k < sizeof lit / sizeof *lit; ++k)
		if (ink >= lit[k].inks && ink < lit[k].inks + 256 && in(lit[k].c, ink - lit[k].inks)) return lit[k].light;
	return SCI_LAB_UNLIT;
}

/* The map's palette: colours 1 to 207 are its own, the rest the
 * interface's (docs/rom/world.md), kept from the map it stands in for */
enum { PALETTE = 256, INTERFACE = 208 };
typedef struct { uint16_t colour[PALETTE]; uint8_t light[PALETTE]; int n; uint8_t of[INKS]; } Colours;

/* The ink's place in the palette, 0 where that is full. A colour two
 * kinds of light would share is set off by its lowest bits. */
static int place(Colours *p, uint16_t colour, int light) {
	for (int nudge = 0; nudge < 8; ++nudge) {
		uint16_t c = colour ^ (uint16_t)((nudge & 1) << 10 | (nudge >> 1 & 1) | (nudge >> 2 & 1) << 5);
		int i = 1;
		while (i < p->n && p->colour[i] != c) ++i;
		if (i < p->n && p->light[i] != light) continue;
		if (i == p->n) {
			if (p->n == INTERFACE) return 0;
			p->colour[p->n] = c;
			p->light[p->n++] = (uint8_t)light;
		}
		return i;
	}
	return 0;
}

static bool colours(const Lab *r, Colours *p) {
	p->n = 1;
	for (int v = 0; v < H; ++v) for (int u = 0; u < W; ++u) {
		int ink = r->picture[v][u];
		if (ink && !p->of[ink] && !(p->of[ink] = (uint8_t)place(p, r->ink[ink], ink_light(ink)))) return false;
	}
	memset(light_of, 0, sizeof light_of);
	for (int i = 1; i < p->n; ++i) light_of[p->colour[i]] = p->light[i];
	return true;
}

/* ---- its tiles ---- */

enum { TILES = 828, FIRST = 512, SLOTS = 2048 };   /* the most BN6's own rooms have, and the first of their two blocks */
typedef struct {
	uint8_t tile[TILES][64];
	uint16_t map[2][CELLS], slot[SLOTS];
	int n;
} Tiles;

/* The tile's number, added where it is new and `add` */
static int find(Tiles *t, const uint8_t px[64], bool add) {
	uint32_t h = 2166136261u;
	for (int i = 0; i < 64; ++i) h = (h ^ px[i]) * 16777619u;
	for (h ^= h >> 15;; ++h) {
		uint16_t *s = &t->slot[h % SLOTS];
		if (*s && memcmp(t->tile[*s], px, 64)) continue;
		if (*s || !add || t->n == TILES) return *s;
		memcpy(t->tile[t->n], px, 64);
		return *s = (uint16_t)t->n++;
	}
}

static bool cut(const Lab *r, const Colours *p, Tiles *t) {
	enum { FLIP_X = 0x400, FLIP_Y = 0x800 };
	t->n = 1;   /* (the first is empty) */
	for (int cell = 0; cell < CELLS; ++cell) {
		uint8_t px[64], turned[64];
		int any = 0, id = 0, flip = 0;
		for (int i = 0; i < 64; ++i) any |= px[i] = p->of[r->picture[cell / TW * 8 + i / 8][cell % TW * 8 + i % 8]];
		if (!any) continue;
		for (int f = 0; f < 4 && !id; ++f) {
			for (int i = 0; i < 64; ++i) turned[i] = px[i ^ (f & 1 ? 7 : 0) ^ (f & 2 ? 56 : 0)];
			id = find(t, turned, false);
			flip = (f & 1 ? FLIP_X : 0) | (f & 2 ? FLIP_Y : 0);
		}
		if (!id) { id = find(t, px, true); flip = 0; }
		if (!id) return false;
		t->map[0][cell] = (uint16_t)(id | flip);
	}
	return true;
}

/* ---- in BN6 ---- */

#define TILE_ROOM (24 + LZ_LITERAL_MAX(FIRST * 64) + LZ_LITERAL_MAX((TILES - FIRST) * 64))
#define MAP_ROOM  (4 + PALETTE * 2 + 12 + LZ_LITERAL_MAX(CELLS * 4))

static bool install(uint32_t desc, const Tiles *t, const Colours *p) {
	uint8_t *data = calloc(1, TILE_ROOM > MAP_ROOM ? TILE_ROOM : MAP_ROOM);
	if (!data) return false;
	size_t at = 24;
	for (int k = 0; k < 2; ++k) {
		int first = k * FIRST, n = !k && t->n > FIRST ? FIRST : t->n - first;
		if (n <= 0) break;
		put32(data + 12 * k, (uint32_t)n * 16);
		put32(data + 12 * k + 4, (uint32_t)at);
		put32(data + 12 * k + 8, (uint32_t)first * 64);
		at += lz_pack(t->tile[first], (size_t)n * 64, data + at);
	}
	bool ok = at <= FREE_CAMP_TILES_END - FREE_CAMP_TILES;
	if (ok) emu_write(FREE_CAMP_TILES, data, at);
	/* (the interface's colours of the map as BN6 has it) */
	const uint8_t *old = R.data + rom_off(get32(R.data + desc + 4)) + 4;
	enum { TM = 4 + PALETTE * 2 };
	memset(data, 0, MAP_ROOM);
	put32(data, PALETTE * 2);
	for (int i = 0; i < PALETTE; ++i) put16(data + 4 + 2 * i, i >= INTERFACE ? get16(old + 2 * i) : p->colour[i]);
	data[TM] = TW;
	data[TM + 1] = TH;
	data[TM + 2] = 1;
	put32(data + TM + 4, 12);
	put32(data + TM + 8, 12 + CELLS * 2);
	at = TM + 12 + lz_pack((const uint8_t *)t->map, sizeof t->map, data + TM + 12);
	ok = ok && at <= FREE_CAMP_MAP_END - FREE_CAMP_MAP;
	if (ok) emu_write(FREE_CAMP_MAP, data, at);
	free(data);
	if (!ok) return false;
	emu_write32(0x08000000u + desc, FREE_CAMP_TILES);
	emu_write32(0x08000000u + desc + 4, FREE_CAMP_MAP);
	emu_write32(0x08000000u + desc + 8, FREE_CAMP_MAP + TM);
	return true;
}

static bool built(int group, int number, int hour, bool drawn) {
	uint32_t desc, coord;
	Lab *r = calloc(1, sizeof *r);
	Colours *p = calloc(1, sizeof *p);
	Tiles *t = calloc(1, sizeof *t);
	bool ok = r && p && t && area_src_slots(group, number, &desc, &coord) && compose(r, hour & 3, drawn) && colours(r, p) && cut(r, p, t);
	if (r) area_src_free(&r->src);
	free(r);
	if (ok) {
		claims_begin("Dr. Hikari's lab (sci_lab.c)");
		ok = coords_write_camp(coord, lab_floor) && install(desc, t, p);
		claims_end();
	}
	free(p);
	free(t);
	return ok;
}

bool sci_lab_install(int group, int number, int hour, bool drawn) {
	if (built(group, number, hour, drawn)) return true;
	/* (a PSP with the three ROMs may have less left than this takes) */
	netmap_forget();
	if (built(group, number, hour, drawn)) return true;
	fprintf(stderr, "sci_lab: the room could not be built\n");
	return false;
}

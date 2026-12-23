/* hall_draw.h. Everything stands by the picture's own directions: a place
 * (u, v) is so far right of and below the picture's middle, where world
 * (0, 0) is, u = x + y and v = (y - x) / 2. The left half is drawn and the
 * right one is its mirror, in the darker shades BN6 gives what faces that
 * way where it has them. */
#include "hall_draw.h"

#include <stdlib.h>
#include <string.h>

#include "area_src.h"

enum { W = HALL_W, H = HALL_H };
enum { WALL = 64 };                    /* the walls stand on world y = -WALL and x = WALL */
enum { FRONT = 18 };                   /* the stage's side, pixels high */
enum { AISLE = 20 };                   /* half the runner's width down the aisle */

#define RGB(hex) (((hex) >> 19 & 31) | ((hex) >> 11 & 31) << 5 | ((hex) >> 3 & 31) << 10)

/* ---- a pixel ---- */

/* The part of a map's picture all its pieces are in, from (x, y) on: a colour's number a pixel */
typedef struct { int x, y, w, h; uint8_t *idx; uint32_t colors[256]; } Cut;

static bool cut_out(Cut *c, int group, int number) {
	AreaSrc a = { 0 };
	c->idx = malloc((size_t)c->w * c->h);
	bool ok = c->idx && area_src_load(group, number, &a) && c->x + c->w <= 8 * a.tw && c->y + c->h <= 8 * a.th;
	for (int y = 0; ok && y < c->h; ++y) memcpy(c->idx + y * c->w, a.idx + (c->y + y) * 8 * a.tw + c->x, (size_t)c->w);
	memcpy(c->colors, a.colors, sizeof c->colors);
	area_src_free(&a);
	return ok;
}

/* The map's pixel as BGR555, -1 where it draws none */
static int pick(const Cut *a, int x, int y) {
	x -= a->x;
	y -= a->y;
	if (x < 0 || y < 0 || x >= a->w || y >= a->h) return -1;
	uint8_t c = a->idx[y * a->w + x];
	return c ? (int)RGB(a->colors[c]) : -1;
}

static uint8_t ink(HallPicture *h, HallLight light, int c) {
	static int last;   /* (a pixel is mostly the colour of one just drawn) */
	if (last > 0 && last < h->inks && h->ink[last] == c && h->light[last] == light) return (uint8_t)last;
	for (last = 1; last < h->inks; ++last)
		if (h->ink[last] == c && h->light[last] == light) return (uint8_t)last;
	if (h->inks >= HALL_INKS) { h->full = true; return 0; }
	h->ink[h->inks] = (uint16_t)c;
	h->light[h->inks] = (uint8_t)light;
	return (uint8_t)h->inks++;
}

static void dot(HallPicture *h, int u, int v, HallLight light, int c, bool front) {
	int x = u + W / 2, y = v + H / 2;
	if (c < 0 || x < 0 || y < 0 || x >= W || y >= H) return;
	h->back[y][x] = ink(h, light, c);
	if (front) h->front[y][x] = h->back[y][x];
}

static int fold(int u) { return u < 0 ? u : -1 - u; }
static int turned(int u, bool mirror) { return mirror ? -1 - u : u; }
static int foot(int u) { return -WALL - (fold(u) >> 1); }    /* where the wall meets the floor */

/* ---- a piece of a map ---- */

/* The rectangle it stands in there, the pixel of it that goes to (u, v), and the colours that are its own: what else
 * is in the rectangle is the floor or the wall behind it */
typedef struct { int16_t x, y, w, h, at_x, at_y; const int *own; int n; } Piece;
#define PIECE(x, y, w, h, at_x, at_y, own) { x, y, w, h, at_x, at_y, own, (int)(sizeof own / sizeof *own) }

static bool one_of(const int *of, int n, int c) {
	while (n > 0 && of[n - 1] != c) --n;
	return n > 0;
}

static void put(HallPicture *h, const Cut *a, const Piece *p, int u, int v, bool mirror, HallLight light) {
	for (int y = p->y; y < p->y + p->h; ++y)
		for (int x = p->x; x < p->x + p->w; ++x) {
			int c = pick(a, x, y);
			if (one_of(p->own, p->n, c)) dot(h, u + turned(x - p->at_x, mirror), v + y - p->at_y, light, c, false);
		}
}

/* ---- the walls and the floor ---- */

/* The walls' flags hang this far off the room's corner, a lamp on the floor under each: how much of its light the wall
 * has there, 0 to 2, its rims dithered */
static const int16_t flag_at[] = { -92, -156, -220 };
enum { FLAGS = sizeof flag_at / sizeof *flag_at, LAMP_UP = 112 };

static int lamp_light(int u, int v) {
	int up = foot(u) - v, most = 0;
	if (up < 0 || up >= LAMP_UP - 8) return 0;
	for (int i = 0; i < FLAGS; ++i) {
		int wide = 128 + 3 * up, off = 16 * abs(fold(u) - flag_at[i]);   /* (16ths of a pixel) */
		if (off >= wide) continue;
		int k = (wide - off) * 100 / wide * (LAMP_UP - up) / LAMP_UP + ((u ^ v) & 1) * 8;
		most = k > 45 ? 2 : k > 12 && most < 1 ? 1 : most;
	}
	return most;
}

/* `c` so many 16ths of the way to a warm white */
static int warm(int c, int k) {
	static const int to[] = { 26, 22, 16 };
	int out = 0;
	for (int i = 0; i < 3; ++i) {
		int of = c >> 5 * i & 31;
		out |= (of + (to[i] - of) * k / 16) << 5 * i;
	}
	return out;
}

/* The courthouse's carpet, its weave of three blues */
static int carpet(const Cut *court, int u, int v) { return pick(court, 96 + (u & 31), 360 + (v & 15)); }

/* The pavilion's dark plates up the walls, the carpet on the floor */
static void room(HallPicture *h, const Cut *pavilion, const Cut *court) {
	static const int seam[] = { RGB(0x7373EF), RGB(0xB5A5FF), RGB(0xB5A5FF), RGB(0xA594EF) };
	for (int v = -H / 2; v < H / 2; ++v)
		for (int u = -W / 2; u < W / 2; ++u) {
			int d = v - foot(u), a = (fold(u) + W) & 63, lamp = lamp_light(u, v);
			if (d >= 0) dot(h, u, v, IN_HOUSE, d < 4 ? seam[d] : carpet(court, u, v), false);
			else dot(h, u, v, lamp ? IN_LAMPS : IN_HOUSE, warm(pick(pavilion, 64 + a, 175 - a / 2 + (d & 63)), 4 * lamp), false);
		}
}

/* The runner down the aisle: the same weave in the benches' red, the flags' gold along both sides */
static void runner(HallPicture *h, const Cut *court) {
	static const int rim[] = { RGB(0x7B0029), RGB(0xD6AD18), RGB(0xFFE718), RGB(0xD6AD18), RGB(0x7B0029) };
	for (int v = 0; v < H / 2; ++v)
		for (int u = -AISLE; u < AISLE; ++u) {
			int in = AISLE + fold(u), c = carpet(court, u, v);
			if (in >= 5) c = c == RGB(0x6B6BE7) ? RGB(0x9C0021) : c == RGB(0x7373EF) ? RGB(0xAD0029) : RGB(0xB50831);
			dot(h, u, v, IN_HOUSE, in < 5 ? rim[in] : c, false);
		}
}

/* ---- the flags ---- */

/* The courthouse's, and in place of its leaf the number of the year's PET */
static void flag(HallPicture *h, const Cut *court, int at, bool mirror) {
	enum { X = 83, Y = 256, CLOTH = RGB(0xD61039), GOLD = RGB(0xFFE718), SHADE = RGB(0x7B0029) };
	static const int own[] = { CLOTH, SHADE, GOLD, RGB(0xAD0029), RGB(0xD6AD18), RGB(0xFFF784), RGB(0x9C5200) };
	static const int leaf[] = { RGB(0x9CE79C), RGB(0x63CE84), RGB(0x4AAD63), RGB(0x399442) };
	static const uint8_t two[] = { 14, 27, 27, 3, 3, 6, 12, 12, 24, 31 }, seven[] = { 31, 3, 3, 3, 3, 6, 6, 6, 12, 12 };
	int top = foot(at) - 84;
	for (int y = 0; y < 57; ++y)
		for (int x = 0; x < 27; ++x) {
			int c = pick(court, X + x, Y + y);
			if (one_of(leaf, 4, c)) c = CLOTH;
			if (one_of(own, 7, c)) dot(h, turned(at - 13 + x, mirror), top + y, IN_LAMPS, c, false);
		}
	for (int i = 2 * 2 * 10 * 5 - 1; i >= 0; --i) {   /* (its shade first, a pixel down and right of it) */
		int shade = i / 100, digit = i / 50 % 2, row = i / 5 % 10, bit = i % 5, x = 7 * digit + bit - 6;
		if (!((digit ? seven : two)[row] >> (4 - bit) & 1)) continue;
		int u = (mirror ? -at : at) + x - 1, v = top + 33 + row + ((mirror ? x : -x) >> 1);
		dot(h, u + shade, v + shade, IN_LAMPS, shade ? SHADE : GOLD, false);
	}
}

/* ---- the stage ---- */

/* The pool of light on its middle */
static bool in_spot(int u, int v) { return u * u + 4 * v * v < 32 * 32; }

/* The pavilion's platform: its left half and that half's mirror for the top, for the side the light misses its dark
 * twin on the map */
static void stage(HallPicture *h, const Cut *pavilion) {
	enum { MID_X = 160, MID_Y = 304 };   /* the platform's middle on its map */
	for (int v = -HALL_STAGE - HALL_RISE - 2; v < HALL_STAGE + 8; ++v)
		for (int u = -2 * HALL_STAGE; u < 2 * HALL_STAGE; ++u) {
			int f = fold(u), half = (2 * HALL_STAGE + f) / 2, sx = MID_X + f, sy = MID_Y + v + HALL_RISE;
			int side = sy - (352 - u / 2);
			if (sy < MID_Y - half - 1) continue;
			if (sy <= MID_Y + half + 1) dot(h, u, v, in_spot(u, v) ? IN_SPOT : IN_STAGE, pick(pavilion, sx, sy), false);
			else if (u < 0 && sy < MID_Y + half + FRONT) dot(h, u, v, IN_STAGE, pick(pavilion, sx, sy), false);
			else if (u >= 0 && side >= 0 && side < FRONT)
				dot(h, u, v, IN_STAGE, pick(pavilion, MID_X + (u & 31), 352 - (u & 31) / 2 + side), false);
		}
}

/* The screen's frame; what it shows is hall_screen's */
static void frame(HallPicture *h) {
	static const int rim[] = { RGB(0x292929), RGB(0xB5B5CE), RGB(0xB5B5CE), RGB(0xD6DEEF), RGB(0x424A52) };
	int u0 = HALL_SCREEN_X - W / 2, v0 = HALL_SCREEN_Y - H / 2;
	for (int v = v0 - 5; v < v0 + HALL_SCREEN_H + 5; ++v)
		for (int u = u0 - 5; u < u0 + HALL_SCREEN_W + 5; ++u) {
			int across = u < u0 ? u0 - u : u - (u0 + HALL_SCREEN_W - 1), down = v < v0 ? v0 - v : v - (v0 + HALL_SCREEN_H - 1);
			int out = across > down ? across : down;
			if (out > 0) dot(h, u, v, IN_HOUSE, rim[out - 1], false);
		}
}

/* ---- the entrance hall's green ---- */

static const int leaves[] = { RGB(0x005208), RGB(0x4A9408), RGB(0x106331), RGB(0x63CE08), RGB(0x217308), RGB(0x398408) };
static const int blossom[] = {
	RGB(0x106308), RGB(0x398408), RGB(0x63CE08), RGB(0xA5EF5A), RGB(0xFFFFF7), RGB(0xFFAD18), RGB(0xFFF718), RGB(0x4A9408),
};
#define SHADOW RGB(0x5A5ACE)       /* the carpet beside what stands on it (the benches' own) */

/* A tall plant, its pot's foot at (u, v) */
static void plant(HallPicture *h, const Cut *hall, int u, int v, bool mirror) {
	static const int pot[] = {
		RGB(0x5A6363), RGB(0xD6DEDE), RGB(0x4A4A4A), RGB(0xF7FFFF), RGB(0x7B7B7B), RGB(0xA5ADAD), RGB(0x005208), RGB(0x4A9408), RGB(0x106331),
	};
	static const Piece parts[] = { PIECE(306, 143, 24, 47, 320, 215, leaves), PIECE(312, 190, 16, 26, 320, 215, pot) };
	for (int i = 0; i < 2; ++i) put(h, hall, &parts[i], u, v, mirror, IN_HOUSE);
}

/* A box of flowers, its near corner's foot at (u, v): as low as the stage, so what stands on it is seen */
static void flowers(HallPicture *h, const Cut *hall, int u, int v, bool mirror) {
	enum { X = 360, CORNER = 384, END = 391, FOOT = 383, HIGH = 14, DOWN = 9 };
	static const Piece bloom = PIECE(X, 344, END - X, 41, CORNER, FOOT - DOWN, blossom);
	for (int k = 0; k < 2 * (END - X); ++k) {
		int x = X + k % (END - X), at = u + turned(x - CORNER, mirror), low = x < CORNER ? 372 + (x - X) / 2 : FOOT - 1 - (x - CORNER) / 2;
		if (k < END - X) {   /* (its shadow, then all of it over it) */
			for (int y = 1; y < 3; ++y) dot(h, at + 2, v + low - FOOT + y, IN_HOUSE, SHADOW, false);
			continue;
		}
		for (int y = low - HIGH; y <= low; ++y) {
			int c = pick(hall, x, y);
			dot(h, at, v + y - FOOT, IN_HOUSE, one_of(blossom, 8, c) ? (x < CORNER ? RGB(0xCEDECE) : RGB(0x63735A)) : c, false);
		}
	}
	put(h, hall, &bloom, u, v, mirror, IN_HOUSE);
}

/* ---- the lamp posts ---- */

/* The light a post throws on the floor at its foot, a pool of its own over whatever lies there */
static void pool(HallPicture *h, int u, int v) {
	enum { FAR = 20 };
	for (int dv = -FAR / 2; dv <= FAR / 2; ++dv)
		for (int du = -FAR; du < FAR; ++du) {
			int off = du * du + 4 * dv * dv, x = u + du + W / 2, y = v + dv + H / 2;
			if (off >= FAR * FAR || x < 0 || y < 0 || x >= W || y >= H) continue;
			int at = h->back[y][x];
			if (h->light[at] == IN_HOUSE || h->light[at] == IN_RIM)
				h->back[y][x] = ink(h, off < FAR * FAR * 36 / 100 ? IN_POOL : IN_RIM, h->ink[at]);
		}
}

/* The entrance hall's post, one of its three lamps left, its foot at (u, v): it hides who goes by behind it */
static void post(HallPicture *h, const Cut *hall, int u, int v, bool mirror) {
	enum { X = 280, WIDE = 16, MID = 288, TOP = 284, LAMP_FOOT = 310, BAND = 325, FOOT = 336, HIGH = LAMP_FOOT - TOP + FOOT - BAND };
	static const int own[] = {
		RGB(0xCEDECE), RGB(0x63735A), RGB(0x7B8C73), RGB(0x4A5239), RGB(0x94A594), RGB(0x5A6363), RGB(0xD6DECE), RGB(0xDEEFDE),
		RGB(0xE76B39), RGB(0xFFAD18), RGB(0xFFF718),   /* (the lamp's) */
	};
	for (int k = 0; k < HIGH; ++k)
		for (int x = X; x < X + WIDE; ++x) {
			int y = TOP + k < LAMP_FOOT ? TOP + k : TOP + k - LAMP_FOOT + BAND, c = pick(hall, x, y);
			if (one_of(own, 11, c)) dot(h, u + turned(x - MID, mirror), v + k - HIGH + 1, one_of(own + 8, 3, c) ? IN_LAMPS : IN_HOUSE, c, true);
		}
}

/* ---- the benches ---- */

const HallRow hall_rows[HALL_ROWS] = { { -92, -48, 3 }, { -140, -60, 5 }, { -188, -48, 6 } };

/* A bench on the courthouse's map: its left end, the 32 pixels its middle repeats from, its last ones before its right
 * end, that end and past it; and the top of its back at a column */
enum { BENCH_LEFT = 112, BENCH_MIDDLE = 144, BENCH_LAST = 240, BENCH_END = 272, BENCH_PAST = 292 };
static int bench_top(int x) { return 347 + ((x - 150) >> 1); }

/* its wood on the side the light misses: a shade darker, as the map's own right sides are */
static int in_shade(int c) {
	static const int pairs[][2] = {
		{ RGB(0xAD6B42), RGB(0x845A39) }, { RGB(0xF7DE8C), RGB(0xD6A563) }, { RGB(0xD6A563), RGB(0xAD6B42) }, { RGB(0x845A39), RGB(0x5A3918) },
	};
	for (size_t i = 0; i < sizeof pairs / sizeof pairs[0]; ++i)
		if (c == pairs[i][0]) return pairs[i][1];
	return c;
}

/* Whether a colour is the bench's: not the carpet under it, nor what stands past its right end */
static bool bench_ink(int c, int x) {
	static const int cloth[] = { RGB(0x6B6BE7), RGB(0x7373EF), RGB(0x7B7BEF) };
	static const int wood[] = { SHADOW, RGB(0x5A3918), RGB(0x6B4A29), RGB(0x845A39), RGB(0xAD6B42), RGB(0xD6A563), RGB(0xF7DE8C), RGB(0xAD0029) };
	return x < BENCH_END ? c >= 0 && !one_of(cloth, 3, c) : one_of(wood, 8, c);
}

/* Column `x` of it `k` pixels along a row whose left end stands at (u, v), or that row's mirror: the back is in front
 * of who sits there */
static void bench_column(HallPicture *h, const Cut *court, const HallRow *row, int x, int k, bool mirror) {
	int top = bench_top(x), u = row->x + row->y + k, v = (row->y - row->x) / 2 - 353 + (k - (x - BENCH_LEFT)) / 2;
	for (int y = x < BENCH_LEFT + 14 ? top + 5 : top; y < (x < BENCH_END ? top + 27 : 432); ++y) {
		int c = pick(court, x, y);
		if (!bench_ink(c, x)) continue;
		dot(h, turned(u, mirror), v + y, IN_HOUSE, mirror ? in_shade(c) : c, y >= top + 5 && y <= top + 18);
	}
}

static void bench(HallPicture *h, const Cut *court, const HallRow *row, bool mirror) {
	for (int s = 0; s < row->seats; ++s) {
		int from = s == 0 ? BENCH_LEFT : s == row->seats - 1 ? BENCH_LAST : BENCH_MIDDLE;
		for (int k = 0; k < HALL_SEAT; ++k) bench_column(h, court, row, from + k, HALL_SEAT * s + k, mirror);
	}
	for (int k = 0; k < BENCH_PAST - BENCH_END; ++k) bench_column(h, court, row, BENCH_END + k, HALL_SEAT * row->seats + k, mirror);
}

/* ---- all of it ---- */

static void furnish(HallPicture *h, const Cut *pavilion, const Cut *court, const Cut *hall) {
	static const struct { int16_t u, v; } box_at[] = { { -28, 46 }, { -66, 27 } }, plant_at[] = { { -124, 0 }, { -188, 0 } };
	int post_u[HALL_ROWS], post_v[HALL_ROWS];
	for (int i = 0; i < HALL_ROWS; ++i) {
		const HallRow *r = &hall_rows[i];
		post_u[i] = r->x + r->y + HALL_SEAT * r->seats + 14;
		post_v[i] = (r->y + HALL_SEAT * r->seats - r->x) / 2 + 8;
	}
	for (int i = 0; i < 2 * HALL_ROWS; ++i) pool(h, turned(post_u[i / 2] + 4, i & 1), post_v[i / 2] + 1);
	for (int i = 0; i < 2 * 2; ++i) plant(h, hall, turned(plant_at[i / 2].u, i & 1), foot(plant_at[i / 2].u) + 7, i & 1);
	for (int i = 0; i < 2 * FLAGS; ++i) flag(h, court, flag_at[i / 2], i & 1);
	frame(h);
	stage(h, pavilion);
	for (int i = 0; i < 2 * 2; ++i) flowers(h, hall, turned(box_at[i / 2].u, i & 1), box_at[i / 2].v, i & 1);
	for (int i = 0; i < 2 * HALL_ROWS; ++i) bench(h, court, &hall_rows[i / 2], i & 1);
	for (int i = 0; i < 2 * HALL_ROWS; ++i) post(h, hall, turned(post_u[i / 2], i & 1), post_v[i / 2], i & 1);
}

bool hall_draw(HallPicture *h) {
	Cut pavilion = { .x = 64, .y = 144, .w = 128, .h = 226 }, court = { .x = 83, .y = 256, .w = 209, .h = 178 }, hall = { .x = 280, .y = 143, .w = 111, .h = 242 };
	h->inks = 1;
	bool ok = cut_out(&pavilion, 6, 1) && cut_out(&court, 4, 2) && cut_out(&hall, 4, 1);
	if (ok) {
		room(h, &pavilion, &court);
		runner(h, &court);
		furnish(h, &pavilion, &court, &hall);
	}
	free(pavilion.idx);
	free(court.idx);
	free(hall.idx);
	return ok && !h->full;
}

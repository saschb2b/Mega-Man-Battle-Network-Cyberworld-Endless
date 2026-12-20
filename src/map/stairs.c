/* The game's ramps are floor-height cells of type 0x13 (climbing towards
 * world +X) or 0x14 (towards world -Y) in coordinate data section 1: a
 * foot z, value 1 and the height above the foot, rising 4 per 8-unit cell
 * (docs/rom/net-maps.md, Height). A stair is one connected set of them; the
 * originals' are straight runs one panel wide (a ladder: Green's, CopyBot
 * Comp's, Sky's catwalks', the Graveyard's) or two (Sky's and the
 * Undernet's), two to four panels long (docs/world/level-design/heights.md). */
#include "stairs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "rom.h"

#define PANEL 32

static int floordiv(int a, int b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }
static int mod8(int v) { return ((v % 8) + 8) % 8; }

static bool is_ramp(const CoordCell *c) { return c->type == 0x13 || c->type == 0x14; }

/* the connected ramp cells of one type and foot around `seed` */
static int component(const AreaSrc *a, int seed, int *out, char *seen) {
	const CoordCell *s1 = a->sec[1];
	int n = 0;
	out[n++] = seed;
	seen[seed] = 1;
	for (int h = 0; h < n; ++h) {
		const CoordCell *p = &s1[out[h]];
		for (int i = 0; i < a->nsec[1]; ++i) {
			const CoordCell *q = &s1[i];
			if (seen[i] || !is_ramp(q) || q->type != p->type || q->z != p->z) continue;
			if (abs(q->x - p->x) + abs(q->y - p->y) != 8) continue;
			seen[i] = 1;
			out[n++] = i;
		}
	}
	return n;
}

/* Where a cell lies: its middle, a ramp's half a cell nearer its top. The
 * originals set their ramps half a cell off the panels towards their foot
 * (Green Area 1's ladder from Y 0 to 64 between panel edges at -4, 28 and
 * 60; a ramp climbing towards +X the same along X): its foot reaches 4
 * units into the walkway's panel, its top row stops 4 short of the room's,
 * and the step past it (docs/rom/net-maps.md, Height) straddles the edge. */
static void middle(const CoordCell *c, int *cx, int *cy) {
	*cx = c->x + (c->type == 0x13 ? 8 : 4);
	*cy = c->y + (c->type == 0x14 ? 0 : 4);
}

/* A stair's box: its corner with the lowest panel indices, its size in
 * world units and its foot's z. */
typedef struct { int x0, y0, w, h, z0; } Box;

static bool inside(const CoordCell *c, const Box *b) {
	int cx, cy;
	middle(c, &cx, &cy);
	return cx >= b->x0 && cx < b->x0 + b->w && cy >= b->y0 && cy < b->y0 + b->h;
}

static CoordCell *cut(const CoordCell *src, int n, const Box *b, int *count) {
	CoordCell *out = calloc((size_t)n + 1, sizeof *out);
	*count = 0;
	for (int i = 0; out && i < n; ++i)
		if (inside(&src[i], b)) {
			CoordCell c = src[i];
			c.x = (int16_t)(c.x - b->x0);
			c.y = (int16_t)(c.y - b->y0);
			c.z = (int8_t)(c.z - b->z0);
			out[(*count)++] = c;
		}
	return out;
}

/* The last panel of Park's four-panel flights is split. Above it
 * the rear plane holds a crossing that must stay on the source map. */
static bool park_foot(const AreaSrc *a, int width, int len) {
	return a->rom == 1 + XROM_BN4_RED_SUN_US && a->group == BN4_GROUP_PARK && a->number == 2 &&
		width == PANEL && len == 4 * PANEL;
}

/* A split stair (BN5's End Area, for instance) needs both entries.
 * Check the middle of every step before taking the front alone. BN4's
 * countries split the landing itself, even with a solid centre line. */
static bool front_run(const AreaSrc *a, int x0, int top, int width, int len, bool up_x) {
	if (a->layers < 2 || !a->tile[1] || !a->front) return false;
	if (a->rom == 1 + XROM_BN4_RED_SUN_US && a->group == 0x93) return false;
	int stop = park_foot(a, width, len) ? len - PANEL : len;
	for (int i = 4; i < stop; i += 8) {
		int x = x0 + width / 2 + (up_x ? len - i : i);
		int y = top + i - width / 4;
		if (x < 0 || y < 0 || x >= a->tw * 8 || y >= a->th * 8 || !a->front[y * a->tw * 8 + x]) return false;
	}
	return true;
}

/* ToyRobo's gold rail and pink face cross the corners of the next
 * row of tiles. Missing them cuts a notch every eight pixels. */
static int ramp_rim(const AreaSrc *a) {
	return a->rom == 1 + XROM_BN4_RED_SUN_US && a->group == BN4_GROUP_TOY && a->number < 3 ? 8 : 0;
}

/* Two extra tiles finish Park's bottom tread. The one across the
 * far edge would bring along the landing. */
static bool on_tread(int x, int y, int width, int rim, int foot, bool park) {
	if (park && x > y) foot += 8;
	return x - y >= -12 - rim && x - y <= width * 3 / 2 + rim && x + 2 * y >= 0 && x + 2 * y <= foot;
}

/* A stair drawn on the second layer can travel on its own, without the
 * source landing, crossing walkway or void behind it. Reflect a +X climb
 * so both run down-right from the left corner of the upper landing. In
 * these pixels the sides follow x-y constant, the treads x+2y constant.
 * Across one panel (32,-16), down one (32,32). Include the tiles whose
 * corners catch the near face and the last step. BN5's landing itself
 * is on the front there, BN4 Town's starts one tile closer than BN6's. */
static bool cut_front(const AreaSrc *a, const Box *b, bool up_x, StairTemplate *t, int cap) {
	int span = b->w + b->h, width = PANEL * t->wide, len = PANEL * t->len;
	int x0 = b->x0 + b->y0 + a->tw * 4;
	int y0 = (b->y0 - b->x0) / 2 - b->z0 + a->th * 4;
	int top = y0 - t->rise + (up_x ? (width - len) / 2 : 0);
	if (!front_run(a, x0, top, width, len, up_x)) return false;
	int foot = 3 * len + (a->rom == 1 + XROM_BN5_DS_US ? 0 : a->rom ? 4 : 12);
	int rim = ramp_rim(a);
	bool park = park_foot(a, width, len);
	bool weather = !a->rom && a->group == 0x83;
	for (int ty = floordiv(top - width / 2 + 8, 8); ty <= floordiv(top + len + 12, 8); ++ty)
		for (int tx = floordiv(x0, 8); tx <= floordiv(x0 + span - 1, 8); ++tx) {
			int x = tx * 8 + 4 - x0, y = ty * 8 + 4 - top;
			if (up_x) x = span - x;
			if (!on_tread(x, y, width, rim, foot, park)) continue;
			/* Weather's crest shares its tiles with a cloud. The next
			 * identical tread, 16 pixels down, goes under the new rim. */
			bool crest = weather && x + 2 * y <= 48;
			int sx = tx + (crest ? (up_x ? -2 : 2) : 0), sy = ty + (crest ? 2 : 0);
			if (sx < 0 || sy < 0 || sx >= a->tw || sy >= a->th) continue;
			int at = sy * a->tw + sx;
			uint16_t e = a->tile[1][at];
			if (!(e & 0x3FF) && park && y >= len - PANEL) e = a->tile[0][at];
			if (!(e & 0x3FF)) continue;
			if (t->ntiles == cap) { t->ntiles = 0; return false; }
			t->tiles[t->ntiles++] = (StairTile){ .px = (int16_t)(tx * 8 - x0), .py = (int16_t)(ty * 8 - y0),
				.e0 = crest ? e : 0, .e1 = crest ? 0 : e };
		}
	t->front = t->ntiles != 0;
	return t->front;
}

/* The tiles that draw the ramp: every tile a ramp cell's box covers, from
 * its foot to its top. (Taken from 8 under the foot to 8 over the top, they
 * brought the original's surroundings along: its bridge pad's gem at an
 * Undernet stair's foot, its court's crosses on the raised room, a sliver
 * of floor in the void beside a Sky stair.) */
static void cut_tiles(const AreaSrc *a, const int *cells, int n, const Box *b, StairTemplate *t) {
	int cap = n * 64;
	t->tiles = calloc((size_t)cap, sizeof *t->tiles);
	if (t->tiles && cut_front(a, b, a->sec[1][cells[0]].type == 0x13, t, cap)) return;
	char *mark = calloc((size_t)a->tw * a->th, 1);
	if (!t->tiles || !mark) { free(mark); return; }
	int px0 = b->x0 + b->y0 + a->tw * 4, py0 = (b->y0 - b->x0) / 2 - b->z0 + a->th * 4;
	for (int k = 0; k < n; ++k) {
		const CoordCell *c = &a->sec[1][cells[k]];
		for (int dz = 0; dz <= c->height; dz += 2)
			for (int corner = 0; corner < 4; ++corner) {
				int X = c->x + (corner & 1) * 8, Y = c->y + (corner >> 1) * 8;
				int px = X + Y + a->tw * 4, py = (Y - X) / 2 - (c->z + dz) + a->th * 4;
				int tx = floordiv(px, 8), ty = floordiv(py, 8);
				if (tx < 0 || ty < 0 || tx >= a->tw || ty >= a->th || mark[ty * a->tw + tx]) continue;
				mark[ty * a->tw + tx] = 1;
				size_t i = (size_t)ty * a->tw + tx;
				if (t->ntiles >= cap) continue;
				StairTile *st = &t->tiles[t->ntiles++];
				st->px = (int16_t)(tx * 8 - px0);
				st->py = (int16_t)(ty * 8 - py0);
				st->e0 = a->tile[0][i];
				st->e1 = a->layers > 1 ? a->tile[1][i] : 0;
				for (int p = 0; p < 64; ++p) st->opaque += a->idx[(size_t)(ty * 8 + p / 8) * a->tw * 8 + tx * 8 + p % 8] != 0;
			}
	}
	free(mark);
}

/* The rise of the stairs learned (0: none). */
static int stairs_rise(const StairKit t) {
	for (int d = 0; d < STAIR_DIRS; ++d)
		for (int w = 0; w < STAIR_WIDTHS; ++w)
			if (t[d][w].ok) return t[d][w].rise;
	return 0;
}

/* A ramp's shape: its box of panels (A0, B0 its corner, na x nb), its rise
 * and how far it runs along its climb; why it cannot be a layer's stair,
 * NULL where it can. */
typedef struct { int A0, B0, na, nb, rise, along, across, top_cells, steps; } RampShape;

static void shape_of(const AreaSrc *a, const int *cells, int n, RampShape *s) {
	int A1 = -(1 << 20), B1 = -(1 << 20), lo = 1 << 20, hi = -(1 << 20);
	s->A0 = s->B0 = 1 << 20;
	s->rise = 0;
	bool up_x = a->sec[1][cells[0]].type == 0x13;
	for (int k = 0; k < n; ++k) {
		const CoordCell *c = &a->sec[1][cells[k]];
		int mx, my;
		middle(c, &mx, &my);
		int A = floordiv(mx - a->ex, PANEL), B = floordiv(my - a->ey, PANEL);
		if (A < s->A0) s->A0 = A;
		if (A > A1) A1 = A;
		if (B < s->B0) s->B0 = B;
		if (B > B1) B1 = B;
		if (c->height > s->rise) s->rise = c->height;
		int along = up_x ? c->x : c->y;
		if (along < lo) lo = along;
		if (along > hi) hi = along;
	}
	s->na = A1 - s->A0 + 1;
	s->nb = B1 - s->B0 + 1;
	s->along = up_x ? s->na : s->nb;
	s->across = up_x ? s->nb : s->na;
	s->steps = (hi - lo) / 8 + 1;   /* its cells along the climb */
	/* (and its top row at the box's far end: 0x13 at +X, 0x14 at -Y) */
	s->top_cells = 0;
	for (int k = 0; k < n; ++k) {
		const CoordCell *c = &a->sec[1][cells[k]];
		if (c->height == s->rise && (up_x ? c->x == hi : c->y == lo)) ++s->top_cells;
	}
}

/* Oran Area 1. Its lower flight has five cells of tread between rails
 * six cells apart. Centre those 48 units in the two-panel way. This
 * shifts the origin eight across (four down on screen), taking BOTH
 * rails, and puts the tiles on Area 2's grid. Never move a tile alone.
 * The next flight starts on the upper landing, at a different height. */
static bool oran_flight(const AreaSrc *a) {
	return a->rom == 1 + XROM_BN5_DS_US && a->group == 0x90 && a->number == 2;
}

/* Five clear lanes on the ground, sixteen increasing steps, then
 * a full panel of level floor at the top. Check each lane separately
 * so a doubled cell cannot stand in for a missing one. */
static bool flight_floor(const AreaSrc *a, const Box *b) {
	unsigned lanes[20] = { 0 };
	for (int i = 0; i < a->nsec[1]; ++i) {
		const CoordCell *c = &a->sec[1][i];
		int x = c->x + 4 - b->x0, y = c->y + 4 - b->y0;
		if (x < -PANEL || x >= b->w + PANEL || y < 16 || y > 48) continue;
		if (x < 0 || c->z || x % 8 || y % 8) return false;
		if (x < b->w) {
			if (c->type != 0x13 || c->value != 1 || c->height != x / 2 + 4) return false;
		} else if (c->type != 0x11 || c->height != 64) return false;
		lanes[x / 8] |= 1u << ((y - 16) / 8);
	}
	for (int i = 0; i < 20; ++i) if (lanes[i] != 31) return false;
	return true;
}

static bool complete_flight(const AreaSrc *a, const Box *b) {
	if (b->z0 || b->w != 128 || b->h != 64 || a->layers != 2 || !a->tile[0] || !a->tile[1]) return false;
	unsigned left = 0, right = 0;
	for (int i = 0; i < a->nsec[0]; ++i) {
		const CoordCell *c = &a->sec[0][i];
		int x = c->x + 4 - b->x0, y = c->y + 4 - b->y0;
		if (x < -PANEL || x >= b->w + PANEL || y <= 0 || y >= b->h) continue;
		if (y != 8 && y != 56) return false;
		if (x < 0 || x >= b->w) continue;
		if (c->z || x % 8 || c->height < x / 2 + 4) return false;
		if (y == 8 && c->type == 4) left |= 1u << (x / 8);
		if (y == 56 && c->type == 3) right |= 1u << (x / 8);
	}
	return left == 0xFFFF && right == 0xFFFF && flight_floor(a, b);
}

/* The tread changes plane halfway up. Its two sides follow x+y,
 * its ends x-2y, measured from the centred corner. Include the small
 * lip at the foot and stop where the upper hub's face starts. */
static bool cut_flight(const AreaSrc *a, const Box *b, StairTemplate *t) {
	int x0 = b->x0 + b->y0 + a->tw * 4;
	int y0 = (b->y0 - b->x0) / 2 + a->th * 4;
	t->tiles = calloc(24 * 24, sizeof *t->tiles);
	if (!t->tiles) return false;
	for (int ty = y0 / 8 - 19; ty <= y0 / 8 + 4; ++ty)
		for (int tx = x0 / 8; tx < x0 / 8 + 24; ++tx) {
			int x = tx * 8 + 4 - x0, y = ty * 8 + 4 - y0;
			int across = x + y, along = x - 2 * y;
			if (across < 12 || across > 92 || along > 380) continue;
			/* The approach crosses under a different walkway on
			 * the front plane. Take just its back tiles. */
			if (along < (across >= 84 ? -12 : across >= 36 ? -28 : 0)) continue;
			if (across == 12 && along == 12) continue;   /* open corner outside the foot */
			if (tx < 0 || tx >= a->tw || ty < 0 || ty >= a->th) return false;
			int at = ty * a->tw + tx;
			uint16_t e = along < 0 ? 0 : a->tile[1][at];
			if (!(e & 0x3FF)) e = a->tile[0][at];
			if (!(e & 0x3FF)) return false;
			t->tiles[t->ntiles++] = (StairTile){ .px = tx * 8 - x0, .py = ty * 8 - y0, .e1 = e };
		}
	t->front = true;
	return t->ntiles > 0;
}

static const char *unfit(const AreaSrc *a, const RampShape *s, int n, int ex, int ey, Box *box, int have_rise) {
	if (s->across < 1 || s->across > 2) return "not one or two panels wide";
	if (s->along < 2 || s->along > 4) return "not two to four panels long";
	if (s->rise % PANEL || s->rise > 2 * PANEL) return "its rise not one panel's height or two";
	if (s->rise != 4 * s->steps || s->steps != s->along * 4) return "not one even slope over its panels";
	if (s->top_cells < 2) return "no top row";
	if (have_rise && s->rise != have_rise) return "another rise than the area's other stairs";
	/* nothing else's ramp in its box */
	if (oran_flight(a)) {
		box->y0 -= 8;
		if (!complete_flight(a, box)) return "no complete ground flight with both landings";
	}
	int x0 = box->x0, y0 = box->y0, inbox = 0;
	for (int i = 0; i < a->nsec[1]; ++i)
		if (is_ramp(&a->sec[1][i]) && inside(&a->sec[1][i], box)) ++inbox;
	if (inbox != n) return "another ramp in its box";
	/* its tiles where a generated map's grid has them (an even number of
	 * tiles a side, its panel edges the area's own map's) */
	if (mod8(x0 + y0 + a->tw * 4) != mod8(ex + ey) || mod8((y0 - x0) / 2 - box->z0 + a->th * 4) != mod8((ey - ex) / 2)) return "its tiles off the layer's grid";
	return NULL;
}

void stairs_learn(const AreaSrc *a, int ex, int ey, StairKit out, bool report) {
	if (!a->sec[1] || !a->nsec[1]) return;
	int *cells = malloc(sizeof(int) * (size_t)(a->nsec[1] + 1));
	char *seen = calloc((size_t)a->nsec[1] + 1, 1);
	if (!cells || !seen) { free(cells); free(seen); return; }
	for (int i = 0; i < a->nsec[1]; ++i) {
		const CoordCell *s = &a->sec[1][i];
		if (!is_ramp(s) || seen[i]) continue;
		int dir = s->type == 0x14 ? STAIR_UP_NX : STAIR_UP_NY;
		int n = component(a, i, cells, seen);
		RampShape sh;
		shape_of(a, cells, n, &sh);
		Box box = { a->ex + PANEL * sh.A0, a->ey + PANEL * sh.B0, PANEL * sh.na, PANEL * sh.nb, s->z };
		const char *why = unfit(a, &sh, n, ex, ey, &box, stairs_rise((const StairTemplate (*)[STAIR_WIDTHS])out));
		int width = sh.across == 1 ? STAIR_NARROW : STAIR_WIDE;
		if (!why && out[dir][width].ok) why = "one of its way and width learned already";
		StairTemplate *t = &out[dir][width];
		if (!why && oran_flight(a) && !cut_flight(a, &box, t)) {
			free(t->tiles);
			t->tiles = NULL;
			t->ntiles = 0;
			why = "incomplete flight tiles";
		}
		if (report)
			fprintf(stderr, "stair map %02X:%d type %02X foot z %d rise %d panels %d along %d across, %d cells: %s\n", a->group, a->number,
				s->type, s->z, sh.rise, sh.along, sh.across, n, why ? why : "learned");
		if (why) continue;
		t->rise = sh.rise;
		t->len = sh.along;
		t->wide = sh.across;
		t->group = a->group;
		t->number = a->number;
		t->ramp = cut(a->sec[1], a->nsec[1], &box, &t->nramp);
		t->walls = cut(a->sec[0], a->nsec[0], &box, &t->nwalls);
		t->prio = cut(a->sec[2], a->nsec[2], &box, &t->nprio);
		if (!oran_flight(a)) cut_tiles(a, cells, n, &box, t);
		t->ok = t->ramp && t->walls && t->prio && t->tiles;
	}
	free(seen);
	free(cells);
}

void stairs_free(StairKit t) {
	for (int d = 0; d < STAIR_DIRS; ++d)
		for (int w = 0; w < STAIR_WIDTHS; ++w) {
			free(t[d][w].ramp);
			free(t[d][w].walls);
			free(t[d][w].prio);
			free(t[d][w].tiles);
		}
	memset(t, 0, sizeof(StairKit));
}

/* BN5's Oran Area hubs are 3 x 3 squares: below each side's middle panel
 * its map hangs a dock or a join, and only the panel under a corner shows
 * the side's face alone. A generated room in their look with longer
 * sides laid its middles from those, and the dock's faces hung under the
 * rim as teeth, the dark stripe broken at every panel (issue #1173). A
 * straight face repeats along its side (the lower left one falls 8 pixels
 * for 16 across: two tiles by one), so under such a side every void
 * panel takes the face from the middle half of the one under the side's
 * last panel before the bottom corner, half a panel's step at a time.
 * Where anything but void or the room lies within two panels of a void
 * panel (a mouth, a walkway passing by, whose art its tiles may hold), it
 * neither lends nor takes. The floor, the corners and every 3 x 3 hub
 * are drawn as before. */
#include "rim_runs.h"

#include <stddef.h>
#include <stdlib.h>

#include "netmap.h"
#include "panels.h"

#define RUN_MAX 16     /* panels along a side, at most */
#define CLEAN_FROM 8   /* the lending panel's middle half along the side, in pixels: */
#define CLEAN_TO 24    /* clear of the dock its map hangs beside it and of the corner's ear */

/* (oa, ob) outwards from the edge, (ra, rb) along it to the bottom corner */
typedef struct { int oa, ob, ra, rb; } Side;

typedef struct {
	uint16_t *map;
	const TileGrid *g;
	TileFloor floor;
	const void *ctx;
	const uint8_t *keep;
} Rims;

static bool room(const Rims *w, int A, int B) {
	int f = w->floor(A, B, w->ctx);
	return (f & 3) != TILE_VOID && (f & TILE_PAD);
}

static bool empty(const Rims *w, int A, int B) { return (w->floor(A, B, w->ctx) & 3) == TILE_VOID; }

/* Nothing but void or the room's floor within two panels of (A, B). */
static bool clear_near(const Rims *w, int A, int B) {
	for (int db = -2; db <= 2; ++db)
		for (int da = -2; da <= 2; ++da)
			if (!empty(w, A + da, B + db) && !room(w, A + da, B + db)) return false;
	return true;
}

/* Void panel (A, B) under the edge, the room's edge whole either side of
 * it and two panels deep, void either side of it along the edge. */
static bool under_run(const Rims *w, const Side *s, int A, int B) {
	int ea = A - s->oa, eb = B - s->ob;
	return empty(w, A, B) && room(w, ea, eb) && room(w, ea - s->ra, eb - s->rb) && room(w, ea + s->ra, eb + s->rb) &&
		room(w, ea - s->oa, eb - s->ob) && empty(w, A - s->ra, B - s->rb) && empty(w, A + s->ra, B + s->rb) && clear_near(w, A, B);
}

/* Void panel (A, B) under the edge's last panel before the bottom corner. */
static bool under_corner(const Rims *w, const Side *s, int A, int B) {
	int ea = A - s->oa, eb = B - s->ob;
	return empty(w, A, B) && room(w, ea, eb) && room(w, ea - s->ra, eb - s->rb) && empty(w, ea + s->ra, eb + s->rb) &&
		room(w, ea - s->oa, eb - s->ob) && empty(w, A + s->ra, B + s->rb) && clear_near(w, A, B);
}

/* How many panels on along the side the panel lending to (A, B) lies (0:
 * (A, B) lends itself, its own ends taken from its middle); -1 where
 * (A, B) is in no run of two or more ending at a corner's. */
static int lender(const Rims *w, const Side *s, int A, int B) {
	if (under_corner(w, s, A, B))
		return under_run(w, s, A - s->ra, B - s->rb) && under_run(w, s, A - 2 * s->ra, B - 2 * s->rb) ? 0 : -1;
	if (!under_run(w, s, A, B)) return -1;
	int on = 1;
	while (on < RUN_MAX && under_run(w, s, A + on * s->ra, B + on * s->rb)) ++on;
	if (on == RUN_MAX || !under_corner(w, s, A + on * s->ra, B + on * s->rb)) return -1;
	if (on == 1 && !under_run(w, s, A - s->ra, B - s->rb)) return -1;
	return on;
}

/* Where in its panel a tile of `phase` (tile_class's) lies along the
 * side, 0-28 towards the bottom corner */
static int along(const Side *s, int phase) { return s->rb ? phase % 8 * 4 : 28 - phase / 8 * 4; }

/* Tile (tx, ty), under side s, from its lender; whether it changed. */
static bool take(const Rims *w, const Side *s, int tx, int ty, int A, int B, int phase) {
	int on = lender(w, s, A, B), at_along = along(s, phase);
	if (on < 0 || (!on && at_along >= CLEAN_FROM)) return false;
	/* (half a panel's step along the side, in tiles: 16 pixels across the
	 * screen, 8 up or down; as many as bring it to the lender's middle) */
	int steps = (32 * on + CLEAN_FROM - at_along + 15) / 16;
	int sx = tx + steps * 2 * (s->ra + s->rb), sy = ty + steps * (s->rb - s->ra), sa, sb, sphase;
	const TileGrid *g = w->g;
	if (sx < 0 || sy < 0 || sx >= g->tw || sy >= g->th) return false;
	tile_class(g, sx, sy, &sphase, &sa, &sb);
	int sal = along(s, sphase);
	size_t cells = (size_t)g->tw * g->th, to = (size_t)ty * g->tw + tx, from = (size_t)sy * g->tw + sx;
	if (sa != A + on * s->ra || sb != B + on * s->rb || sal < CLEAN_FROM || sal >= CLEAN_TO) return false;
	if (w->keep && (w->keep[to] || w->keep[from])) return false;
	bool changed = w->map[to] != w->map[from] || w->map[cells + to] != w->map[cells + from];
	w->map[to] = w->map[from];
	w->map[cells + to] = w->map[cells + from];
	return changed;
}

int rim_runs_continue(uint16_t *map, const TileGrid *g, TileFloor floor, const void *ctx, const uint8_t *keep) {
	/* the lower left side (out along -A, on along +B) and the lower right
	 * one (out along +B, on along -A) */
	static const Side sides[2] = { { -1, 0, 0, 1 }, { 0, 1, -1, 0 } };
	Rims w = { map, g, floor, ctx, keep };
	int changed = 0;
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			int A, B, phase;
			tile_class(g, tx, ty, &phase, &A, &B);
			changed += take(&w, &sides[0], tx, ty, A, B, phase) || take(&w, &sides[1], tx, ty, A, B, phase);
		}
	return changed;
}

/* Oran Area 2 has no bare hub sides and no stops on straight circuits.
 * Work in world pixels from the last panel's centre (for a bare side,
 * the missing dock's centre). Reflect the two right-facing ends for
 * the other two directions. See docs/world/level-design/oran-tiles.md. */
typedef struct { int a, b; } Point;
typedef enum { BARE, DOCK, CIRCUIT } Finish;
typedef struct { Point dir; Finish kind; bool lower, flip; } End;

/* A tile in the original panel or its overhang. A missing tile leaves
 * the pick intact. An explicitly empty tile removes a stray fragment. */
static const PanelTile blank;
static const PanelTile *sample(const TilePanels *p, Point centre, int x, int y) {
	x += 16;
	y += 16;
	int i = panels_at(p, centre.a + tl_floordiv(x, 32), centre.b + tl_floordiv(y, 32));
	int slot = p->slot[(x & 31) / 4 * 8 + (y & 31) / 4];
	if (i < 0 || slot < 0) return NULL;
	unsigned t = p->panel[i].tile[slot];
	return t == PANEL_NO_TILE ? NULL : p->tile + t;
}

/* Source panel coordinates on the base grid, not the generated layout.
 * The two halves of the cap are the outsides of two circuit bends.
 * The second right turn supplies the lower lip missing beside the first. */
static const Point upper_dock = { 12, -4 }, lower_dock = { -9, -2 };
static const PanelTile *circuit(const TilePanels *p, bool lower, int out, int along) {
	static const Point top = { 3, -4 }, bottom = { -6, 12 }, right = { 3, 0 }, lip = { 7, 4 };
	int x = lower ? along : out, y = lower ? out : along;
	if (along > 0) {
		if (x + y > 36) return &blank;
		return sample(p, y > 22 ? lip : right, x, y);
	}
	if (!lower && out > 22) return &blank;
	return sample(p, lower ? bottom : top, x, y);
}

/* The hub ends 16 pixels before the dock centre. Repeat the two
 * sloping tiles either side of the join every half panel. Leave room
 * for the shadow of a path passing one panel above the upper side. */
static const PanelTile *bare_side(const TilePanels *p, bool lower, int out, int along, bool facing) {
	if (lower) {
		if (abs(along) > 22 || out < -16 || out > 10) return NULL;
		if (out > -8) return &blank;
		return sample(p, lower_dock, out == -14 ? 18 : -26, out);
	}
	if (abs(along) > 18 || out > 10 || (facing && out >= -2)) return NULL;
	if (out >= -16) return &blank;
	return sample(p, upper_dock, out, ((along + 24) & 15) - 24);
}

static bool end_at(const Rims *w, int A, int B, End *e) {
	int a = e->dir.a, b = e->dir.b, x = A - a, y = B - b;
	if (empty(w, x, y) || room(w, A, B) || !empty(w, A + b, B + a) || !empty(w, A - b, B - a)) return false;
	bool bare = empty(w, A, B);
	if (!bare && !empty(w, A + a, B + b)) return false;
	if (room(w, x, y)) {
		if (!room(w, x + b, y + a) || !room(w, x - b, y - a) ||
			room(w, x + 2 * b, y + 2 * a) || room(w, x - 2 * b, y - 2 * a)) return false;
		e->kind = bare ? BARE : DOCK;
	} else {
		if (bare) return false;
		e->kind = CIRCUIT;
	}
	e->lower = b > a;
	e->flip = a + b < 0;
	return true;
}

static const PanelTile *end_tile(const TilePanels *p, End e, int out, int along, bool facing) {
	if (e.kind == BARE) return bare_side(p, e.lower, out, along, facing);
	if (out < -16) return NULL;
	if (e.kind == CIRCUIT) return circuit(p, e.lower, out, along);
	if (abs(along) > 30 || out > 30) return NULL;
	return e.lower ? sample(p, lower_dock, along, out) : sample(p, upper_dock, out, along);
}

/* A tile centred over void can still cover the next lane or a fork
 * behind the tip. Keep the existing join wherever another panel shows. */
static bool shared_tile(const Rims *w, int tx, int ty, int A, int B, Point dir) {
	int phase, a, b;
	tile_class(w->g, tx, ty, &phase, &a, &b);
	unsigned on = tl_tile_panels(w->g, tx, ty, 0, 0, 0);
	for (int k = 0; k < 9; ++k) {
		if (!(on & (1u << k))) continue;
		int x = a + k % 3 - 1, y = b + k / 3 - 1;
		if ((x == A && y == B) || (x == A - dir.a && y == B - dir.b)) continue;
		if (!empty(w, x, y)) return true;
	}
	return false;
}

static void fit_end(const Rims *w, const TilePanels *p, int A, int B, End e) {
	const TileGrid *g = w->g;
	int cx = g->tw * 4 + g->ex + g->ey + 32 * (A + B + 1);
	int cy = g->th * 4 + (g->ey - g->ex) / 2 + 16 * (B - A);
	bool facing = !empty(w, A + e.dir.a, B + e.dir.b);
	for (int ty = cy / 8 - 3; ty <= cy / 8 + 3; ++ty)
		for (int tx = cx / 8 - 6; tx < cx / 8 + 6; ++tx) {
			if (tx < 0 || ty < 0 || tx >= g->tw || ty >= g->th) continue;
			int u = (tx * 8 + 4 - cx) * (e.flip ? -1 : 1), v = ty * 8 + 4 - cy;
			int out = u / 2 + (e.lower ? v : -v), along = u - out;
			if (out < -24 || out > 34 || abs(along) > 34) continue;
			size_t i = (size_t)ty * g->tw + tx;
			if (w->keep && w->keep[i]) continue;
			int phase, a, b;
			tile_class(g, tx, ty, &phase, &a, &b);
			if ((a != A || b != B) && !empty(w, a, b) && !(e.kind == BARE && out < -16)) continue;
			const PanelTile *t = end_tile(p, e, out, along, facing);
			if (!t || (e.kind == CIRCUIT && shared_tile(w, tx, ty, A, B, e.dir))) continue;
			int mirror = e.flip ? 0x400 : 0;
			w->map[i] = t->e0 ? t->e0 ^ mirror : 0;
			w->map[i + (size_t)g->tw * g->th] = t->e1 ? t->e1 ^ mirror : 0;
		}
}

void rim_ends(uint16_t *map, const TileGrid *g, TileFloor floor, const uint8_t *keep, const TilePanels *p) {
	Rims w = { map, g, floor, NULL, keep };
	static const Point sides[] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	if (!p->n) return;
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			int phase, A, B;
			tile_class(g, tx, ty, &phase, &A, &B);
			if (phase != 4 * 8 + 4) continue;   /* once per panel, the tile just right of centre */
			for (int k = 0; k < 4; ++k) {
				End e = { .dir = sides[k] };
				if (end_at(&w, A, B, &e)) fit_end(&w, p, A, B, e);
			}
		}
}

/* Nebula's three-panel star on the guardian's wider floor (#1155).
 * The centre stays whole. Beyond it carry the rays straight on, by
 * one tile on the axes and two across for one down on the diagonals. */
typedef struct { const TilePanels *p; Point centre; } Star;

static bool star_find(const TilePanels *p, Star *star) {
	for (int i = 0; i < p->n; ++i) {
		const TilePanel *t = &p->panel[i];
		if (t->shape == PANEL_SHAPE(0x10, 0x1EF, 0) && !t->rare) {
			*star = (Star){ p, { t->A, t->B } };
			return true;
		}
	}
	return false;
}

/* Screen offsets from the star. The emblem fits in the middle 80 x 40
 * pixels. The horizontal ray shades the row below it. The plain tile
 * between rays is at (44,-8), or (30,14) along the panel axes. */
static const PanelTile *star_tile(Star star, Star plain, int u, int v) {
	int x = abs(u), y = abs(v), slope = x - 2 * y;
	if (x + 2 * y <= 44 && x <= 36 && y <= 16) return sample(star.p, star.centre, u / 2 - v, u / 2 + v);
	if (x <= 4) y = v < 0 ? 8 : 16;
	else if (!y || (v == 8 && x >= 36)) x = 28;
	else if (slope >= -12 && slope <= (v < 0 ? 12 : 4)) {
		while (y > 16 || x > 36) { x -= 16; y -= 8; }
	} else return sample(plain.p, plain.centre, 30, 14);
	if (u < 0) x = -x;
	if (v < 0) y = -y;
	return sample(plain.p, plain.centre, x / 2 - y, x / 2 + y);
}

void rim_star(uint16_t *map, const TileGrid *g, const TilePanels *p, const TilePanels *lines, uint8_t *marks, RimArena arena) {
	Star star, plain;
	if (!star_find(p, &star) || !star_find(lines, &plain)) return;
	int cx = g->tw * 4 + g->ex + g->ey + 32 * (arena.a + arena.b + 1);
	int cy = g->th * 4 + (g->ey - g->ex) / 2 + 16 * (arena.b - arena.a);
	/* Keep the outside half panel and a tile's clearance for the rim.
	 * The seven-wide octagon also loses its four projecting tips. */
	for (int ty = cy / 8 - 7; ty <= cy / 8 + 7; ++ty)
		for (int tx = cx / 8 - 15; tx < cx / 8 + 15; ++tx) {
			if (tx < 0 || ty < 0 || tx >= g->tw || ty >= g->th) continue;
			int u = tx * 8 + 4 - cx, v = ty * 8 + 4 - cy;
			if (abs(u) + 2 * abs(v) > arena.radius * 64 - 12) continue;
			const PanelTile *t = star_tile(star, plain, u, v);
			if (!t || t->mask != UINT64_MAX) continue;
			size_t at = (size_t)ty * g->tw + tx;
			map[at] = t->e0;
			map[at + (size_t)g->tw * g->th] = t->e1;
			if (marks) marks[at] |= NETMAP_PASTED_PAD;
		}
}

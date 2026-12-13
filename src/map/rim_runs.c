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

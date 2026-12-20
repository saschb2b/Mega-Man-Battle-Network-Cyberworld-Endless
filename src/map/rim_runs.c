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
 * neither lends nor takes. Where the source has uninterrupted strips
 * of its own, fit those to both the upper and lower sides instead. */
#include "rim_runs.h"

#include <stddef.h>
#include <stdlib.h>

#include "netmap.h"
#include "panels.h"
#include "rom.h"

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

/* Each entry along a horizontal row moves four units across a sloping
 * edge. Oran Area 1 has a long clean run on the front plane above its
 * circuits. SciLab Area 2 has short matching stretches either side of
 * the top left join. Both have a plain middle. Keep the two strips
 * facing left so each can also dress the opposite side by reflection. */
void rim_learn(HubRim *rim, const AreaSrc *a) {
	if (a->rom != 1 + XROM_BN5_DS_US || a->group != 0x90) return;
	bool lab = a->number == 5;
	if (!lab && a->number != 2) return;
	if (a->tw < 107 || a->th <= 25 || a->layers < 2) return;
	const uint16_t *plane = a->tile[lab ? 0 : 1];
	if (!plane) return;
	const uint16_t *upper = plane + (lab ? 11 : 19) * a->tw + (lab ? 68 : 92);
	const uint16_t *lower = plane + (lab ? 16 : 25) * a->tw + (lab ? 73 : 100);
	HubRim r = { 0 };
	for (int i = 0; i < 9; ++i) {
		int row = lab ? (i < 2 ? -1 : i >= 7 ? 1 : 0) : 0;
		r.top[i] = upper[i + row * (a->tw - 2)];
		if (!(r.top[i] & 0x3FF)) return;
	}
	for (int i = 0; i < 7; ++i) {
		uint16_t e = lower[lab ? -i : i];
		/* One tile down the side clears the nearby walkway. */
		if (lab && i == 5) e = lower[a->tw - 3];
		if (!(e & 0x3FF)) return;
		r.face[i] = lab ? e : e ^ 0x400;
	}
	*rim = r;
}

typedef struct { int a, b, r, cut; } Hub;

/* Read the outline back from the final floor. The guardian has all
 * four corners. Octagonal rooms lack one panel at each corner on a
 * five-wide floor, a triangle of three on a seven-wide one. */
static bool hub_at(const Rims *w, Hub *h) {
	int n = h->r + 1;
	if (room(w, h->a - n, h->b) || room(w, h->a + n, h->b) || room(w, h->a, h->b - n) || room(w, h->a, h->b + n)) return false;
	h->cut = room(w, h->a - h->r, h->b - h->r) ? 0 : h->r - 1;
	for (int b = -h->r; b <= h->r; ++b)
		for (int a = -h->r; a <= h->r; ++a) {
			bool inside = abs(a) + abs(b) <= 2 * h->r - h->cut;
			if (room(w, h->a + a, h->b + b) != inside) return false;
			if (!inside && !empty(w, h->a + a, h->b + b)) return false;
		}
	return true;
}

/* Signed distances from the two nearest sides. An octagon is the
 * union of overlapping rectangles. At a missing corner follow the
 * nearer of their two inset edges. The top of the rim sits four
 * pixels above the side face. */
static bool hub_edge(Hub h, int x, int y, Point *dir, int *out) {
	int edge = 32 * h.r + 16, a = abs(x) - edge, b = abs(y) - edge;
	int da = x > 0 ? 1 : -1, db = y > 0 ? 1 : -1;
	int delta = a + 4 * da - (b - 4 * db);
	bool side_a = delta > 0;
	int inset = h.cut * 32;
	if (abs(delta) < inset) {
		if (inset == 64 && abs(delta) < 32) inset = 32;
		else side_a = !side_a;
	} else inset = 0;
	*out = (side_a ? a : b) + inset;
	/* Keep the square's corner cap, clearing only the detached
	 * sliver of face underneath the last regular tile. */
	int other = side_a ? b : a;
	if (!h.cut && other > -32 && (*out < 10 || other > -26)) return false;
	*dir = side_a ? (Point){ da, 0 } : (Point){ 0, db };
	return *out >= -30 && *out <= (dir->b > dir->a ? 26 : 2);
}

/* Leave the width of the mouth and its lip intact. A raised face
 * can also hang over the upper edge across one empty panel. */
static bool hub_join(const Rims *w, Hub h, Point d, int along, int tx, int ty, int out) {
	int ca = h.a + d.a * (h.r + 1), cb = h.b + d.b * (h.r + 1);
	for (int i = -h.r; i <= h.r; ++i)
		if (abs(along - 32 * i) <= 26 && !empty(w, ca + (d.a ? 0 : i), cb + (d.a ? i : 0))) return true;
	int phase, a, b;
	tile_class(w->g, tx, ty, &phase, &a, &b);
	if ((abs(a - h.a) > h.r || abs(b - h.b) > h.r) && !empty(w, a, b)) return true;
	if (d.b > d.a || out < -6) return false;
	return (a + 2 > h.a + h.r && !empty(w, a + 2, b)) || (b - 2 < h.b - h.r && !empty(w, a, b - 2));
}

static void fit_hub_tile(const Rims *w, const HubRim *rim, Hub h, int tx, int ty, int x, int y) {
	Point d;
	int out;
	if (!hub_edge(h, x, y, &d, &out)) return;
	size_t at = (size_t)ty * w->g->tw + tx;
	if (w->keep && w->keep[at]) return;
	if (hub_join(w, h, d, d.a ? y : x, tx, ty, out)) return;
	uint16_t e = rim->top[8];   /* plain floor */
	if (d.b < d.a) e = out > 0 ? 0 : rim->top[(-out - 2) / 4];
	else if (out > -16) e = out > 10 ? 0 : rim->face[(out + 14) / 4];
	if (e && d.a + d.b > 0) e ^= 0x400;
	w->map[at] = e;
	w->map[at + (size_t)w->g->tw * w->g->th] = 0;
}

static void fit_hub(const Rims *w, const HubRim *p, Hub h) {
	if (!hub_at(w, &h)) return;
	const TileGrid *g = w->g;
	int cx = g->tw * 4 + g->ex + g->ey + 32 * (h.a + h.b + 1);
	int cy = g->th * 4 + (g->ey - g->ex) / 2 + 16 * (h.b - h.a);
	int span = h.r * 4 + 5;
	for (int ty = cy / 8 - span; ty <= cy / 8 + span; ++ty)
		for (int tx = cx / 8 - 2 * span; tx < cx / 8 + 2 * span; ++tx) {
			if (tx < 0 || ty < 0 || tx >= g->tw || ty >= g->th) continue;
			int u = tx * 8 + 4 - cx, v = ty * 8 + 4 - cy;
			fit_hub_tile(w, p, h, tx, ty, u / 2 - v, u / 2 + v);
		}
}

void rim_ends(uint16_t *map, const TileGrid *g, TileFloor floor, const uint8_t *keep, const TilePanels *p, const HubRim *rim) {
	Rims w = { map, g, floor, NULL, keep };
	static const Point sides[] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	if (p && !p->n) p = NULL;
	if (p && rim && !rim->top[0]) rim_runs_continue(map, g, floor, NULL, keep);
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			int phase, A, B;
			tile_class(g, tx, ty, &phase, &A, &B);
			if (phase != 4 * 8 + 4) continue;   /* once per panel, the tile just right of centre */
			if (rim && rim->top[0] && room(&w, A, B) && room(&w, A + 2, B) && room(&w, A - 2, B)) {
				fit_hub(&w, rim, (Hub){ A, B, 2 });
				fit_hub(&w, rim, (Hub){ A, B, 3 });
			}
			if (!p) continue;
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

/* CopyBot Comp's raised pools. The picker can take a pink walkway for
 * the outer half of the rim, leaving a step at every panel. The first
 * plane has the whole five-panel pool, its crystal tips and its wall. */
struct Plateau { uint16_t tile[33][40]; };

Plateau *plateau_learn(const AreaSrc *a) {
	if (a->rom || a->group != 0x85 || a->number != 4 || !a->tile[0]) return NULL;
	/* Centre of panel (2, -11) on the first plateau, at height 32. */
	int x = area_px(a->tw, a->ex + 80, a->ey - 336) / 8;
	int y = (area_py(a->th, a->ex + 80, a->ey - 336) - 32) / 8;
	if (x < 20 || y < 14 || x + 20 > a->tw || y + 19 > a->th) return NULL;
	Plateau *p = malloc(sizeof *p);
	if (p)
		for (int j = 0; j < 33; ++j)
			for (int i = 0; i < 40; ++i)
				p->tile[j][i] = a->tile[0][(y + j - 14) * a->tw + x - 20 + i];
	return p;
}

static bool pool(int f) { return (f & (TILE_APART | TILE_PAD)) == TILE_APART; }

/* Keep each outer panel and its inner neighbour, repeating the middle
 * on long runs. In a three-wide pool the centre borders both rims. */
static int pool_axis(TileFloor floor, int a, int b, int da, int db) {
	if (!pool(floor(a - da, b - db, NULL))) return -64;
	if (!pool(floor(a + da, b + db, NULL))) return 64;
	bool low = !pool(floor(a - 2 * da, b - 2 * db, NULL));
	bool high = !pool(floor(a + 2 * da, b + 2 * db, NULL));
	return 32 * (high - low);
}

typedef struct { int u, v; bool over; } PoolTile;

static PoolTile pool_top(TileFloor floor, int a, int b, int phase) {
	/* Tile centres in this map are two pixels into each 4-unit phase. */
	int dx = 4 * (phase / 8) - 14, dy = 4 * (phase % 8) - 14;
	int ax = pool_axis(floor, a, b, 1, 0), by = pool_axis(floor, a, b, 0, 1);
	/* A re-entrant corner joins two straight rims across the diagonal
	 * of the panel between them. */
	if (abs(ax) < 64 && abs(by) < 64) {
		for (int da = -1; da <= 1; da += 2)
			for (int db = -1; db <= 1; db += 2) {
				if (pool(floor(a + da, b + db, NULL))) continue;
				if (da * dx < db * dy) ax = 64 * da;
				else by = 64 * db;
			}
	}
	ax += dx;
	by += dy;
	int u = ax + by, v = (by - ax) / 2;
	/* The middle diamonds repeat every 32 pixels across, 16 down.
	 * Align their rings on screen so a repeat never cuts one in two. */
	if (ax < 40 && by > -40 && ax > -44 && by < 44) {
		u = ((u + 16) & 31) - 16;
		v = (((dy - dx) / 2 + 16 * (b - a) + 16) & 31) - 16;
		/* Leave the diamonds under the back rim plain. Their centres
		 * sit four pixels below the line between their two rows. */
		int offset = (v & 8) - 4;
		if (abs(u) == 4 && (v < 0 || ax - u / 2 + offset > 32 || by - u / 2 - offset < -32)) {
			u += 32;
			v = (v & 8) - 16;
		}
	}
	/* The back edge shares a tile with the adjoining path. Leave the
	 * pick underneath, also under the notch at each side crystal. */
	bool over = (abs(u) == 140 && v == -8) || (ax >= 74 && floor(a + 1, b, NULL))
	         || (by <= -74 && floor(a, b - 1, NULL)) || ((ax >= 74 || by <= -74) && floor(a + 1, b - 1, NULL));
	return (PoolTile){ u, v, over };
}

/* The dock cuts into the right face. Reflect the opposite face so the
 * landing only appears where the layer sets an actual stair. */
static uint16_t pool_tile(const Plateau *p, int u, int v) {
	if (abs(u) >= 160 || v < -112 || v > 144) return 0;
	bool dock = u > 0 && u / 2 + v >= 62;
	if (dock) u = -u;
	/* The second pool clips two pendants off the bottom of the
	 * first. Take the same pair one panel closer to the corner. */
	if ((u == -76 || u == -68) && v == 104) {
		u += 32;
		v += 16;
	}
	uint16_t e = p->tile[14 + v / 8][(u + 160) / 8];
	if (!(e & 0x3FF)) return 0;
	return dock ? e ^ 0x400 : e;
}

/* Follow each column down the projected floor. The wall continues
 * below the last pool tile until it meets another floor. Above the
 * rim only the crystals extend into the gap, clear of the path above. */
void plateau_draw(const Plateau *p, const TileGrid *g, TileFloor floor, uint16_t *map, const uint8_t *keep) {
	if (!p) return;
	for (int tx = 0; tx < g->tw; ++tx) {
		PoolTile t = { 0 };
		int wall = 0, gap = 0;
		for (int ty = 0; ty < g->th; ++ty) {
			int phase, a, b;
			tile_class(g, tx, ty, &phase, &a, &b);
			int f = floor(a, b, NULL);
			int at = ty * g->tw + tx, front = at + g->tw * g->th;
			if (pool(f)) {
				t = pool_top(floor, a, b, phase);
				for (int i = 1; i < gap && i <= 5; ++i) {
					uint16_t e = pool_tile(p, t.u, t.v - 8 * i);
					int above = at - i * g->tw;
					if (e && !(keep && keep[above])) map[above] = e;
				}
				gap = 0;
				wall = 8;
			} else if (f) {
				wall = gap = 0;
				continue;
			} else {
				++gap;
				if (!wall) continue;
				--wall;
				t.v += 8;
				t.over = false;
			}
			if (keep && keep[at]) continue;
			if (!t.over) map[front] = 0;
			map[t.over ? front : at] = pool_tile(p, t.u, t.v);
		}
	}
}

/* A whole tile map: every tile's pair in reading order, each knowing the
 * tiles picked before it; then again where a tile meets its neighbours badly
 * (tiles_trouble), now knowing all four, with the neighbours it meets badly,
 * until none changes. Where pieces of the floor stand apart (the Aquarium's
 * pads, Green's and CopyBot's platforms), each piece and the rest of the
 * floor are picked so, each as if the others were not there, and laid over
 * each other on the two tile layers. */
#include "tilemap.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "panels.h"
#include "circuit.h"
#include "tiles_parts.h"   /* tiles_gap */

#define PASSES 3

/* The tiles picked so far: how each looks and what it draws. */
typedef struct {
	const TileBook *books;
	int nbooks;
	const TileSeams *seams;
	const TileGrid *g;
	TileFloor floor;
	const void *ctx;
	TilePick *pick;   /* (look SEAM_ANY: not picked yet) */
	bool *on;         /* on the floor: has a pair */
	uint8_t *off;     /* how far its pair was seen from its neighbourhood, why, and its colours (tiles_pick_off, _why, _other) */
	uint8_t *dirty;   /* to look at again: a neighbour has changed */
	uint8_t *whole;   /* set with its panel, as an original map lays it (panels.h) */
} Picked;

static void picked_close(Picked *p) {
	free(p->pick);
	free(p->on);
	free(p->off);
	free(p->dirty);
	free(p->whole);
	p->pick = NULL;
	p->on = NULL;
	p->off = p->dirty = p->whole = NULL;
}

/* Their memory, none picked yet; false, and none held, where it ran out. */
static bool picked_open(Picked *p, size_t cells) {
	p->pick = calloc(cells, sizeof *p->pick);
	p->on = calloc(cells, 1);
	p->off = calloc(cells, 1);
	p->dirty = malloc(cells);
	p->whole = calloc(cells, 1);
	if (!p->pick || !p->on || !p->off || !p->dirty || !p->whole) {
		picked_close(p);
		return false;
	}
	for (size_t i = 0; i < cells; ++i) p->pick[i].look = SEAM_ANY;
	memset(p->dirty, 1, cells);
	return true;
}

/* Tile (tx, ty)'s neighbours: left, above, right, below (bit k of `ask`:
 * the others SEAM_ANY). */
#define ALL_SIDES 0xF
static void neighbours(const Picked *p, int tx, int ty, unsigned ask, TileNeighbours *n) {
	static const int d[4][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } };
	n->known = 0;
	for (int k = 0; k < 4; ++k) {
		if (!(ask >> k & 1)) { n->look[k] = SEAM_ANY; n->mask[k] = 0; n->side[k] = 0; continue; }
		int x = tx + d[k][0], y = ty + d[k][1];
		bool off = x < 0 || y < 0 || x >= p->g->tw || y >= p->g->th;
		const TilePick *t = off ? NULL : &p->pick[y * p->g->tw + x];
		n->look[k] = t ? t->look : SEAM_VOID;
		n->mask[k] = t ? t->mask : 0;
		if ((t && t->side) || !n->mask[k]) n->known |= 1u << k;
		n->side[k] = t && t->side ? t->side[k ^ 2] : 0;
	}
}

static bool pick_one(Picked *p, int tx, int ty) {
	size_t i = (size_t)ty * p->g->tw + tx;
	TileNeighbours n;
	neighbours(p, tx, ty, ALL_SIDES, &n);
	p->pick[i] = (TilePick){ 0, 0, SEAM_VOID, 0, NULL };
	bool on = tiles_pick(p->books, p->nbooks, p->g, tx, ty, p->floor, p->ctx, p->seams, &n, &p->pick[i]);
	if (!on) p->pick[i] = (TilePick){ 0, 0, SEAM_VOID, 0, NULL };
	p->off[i] = (uint8_t)(tiles_pick_off | tiles_pick_why << 2 | tiles_pick_other << 5);
	return on;
}

/* Those of the sides `ask` (bit k: left, above, right, below) where tile
 * (tx, ty) meets its neighbour badly; with `seams`, only where no original
 * map sets the two side by side (the seams the tile test counts: the breaks
 * in the picture it counts in the picture itself, breaks.h). */
static unsigned trouble(const Picked *p, int tx, int ty, unsigned ask, bool seams) {
	const TilePick *t = &p->pick[(size_t)ty * p->g->tw + tx];
	TileNeighbours n;
	neighbours(p, tx, ty, ask, &n);
	if (seams) n.known = 0;
	unsigned sides = 0;
	for (int k = 0; k < 4; ++k)
		if (ask >> k & 1 && tiles_trouble_at(p->seams, t->look, t->mask, t->side, &n, k)) sides |= 1u << k;
	return sides;
}

/* How many sides the tiles `at` (n of them) meet a neighbour badly on. */
static int troubles(const Picked *p, const size_t *at, int n) {
	int sum = 0;
	for (int k = 0; k < n; ++k) sum += __builtin_popcount(trouble(p, (int)(at[k] % (size_t)p->g->tw), (int)(at[k] / (size_t)p->g->tw), ALL_SIDES, false));
	return sum;
}

/* The whole panel tile (tx, ty) lies in, tried tile by tile: kept so where
 * its tiles then meet their neighbours on fewer sides badly, else put back
 * as it was; `up` is scratch (all 0). True where it was taken up. */
#define PANEL_MOST 32
static bool take_up(Picked *p, int tx, int ty, uint8_t *up) {
	int tw = p->g->tw, n = 0;
	size_t at[PANEL_MOST];
	TilePick was[PANEL_MOST];
	panels_mark(p->g, tx, ty, up);
	for (int y = ty - 4; y <= ty + 4; ++y)
		for (int x = tx - 8; x <= tx + 8; ++x) {
			if (x < 0 || y < 0 || x >= tw || y >= p->g->th || !up[(size_t)y * tw + x]) continue;
			up[(size_t)y * tw + x] = 0;
			if (n < PANEL_MOST && p->whole[(size_t)y * tw + x]) at[n++] = (size_t)y * tw + x;
		}
	int before = troubles(p, at, n);
	for (int k = 0; k < n; ++k) {
		was[k] = p->pick[at[k]];
		p->pick[at[k]].look = SEAM_ANY;
	}
	TileStats stats = tiles_stats;
	for (int k = 0; k < n; ++k) p->on[at[k]] = pick_one(p, (int)(at[k] % (size_t)tw), (int)(at[k] / (size_t)tw));
	if (troubles(p, at, n) < before) {
		for (int k = 0; k < n; ++k) p->whole[at[k]] = 0;
		return true;
	}
	tiles_stats = stats;
	for (int k = 0; k < n; ++k) {
		p->pick[at[k]] = was[k];
		p->on[at[k]] = false;
		p->off[at[k]] = 0;
	}
	return false;
}

/* How many of tile (tx, ty)'s pixels must be floor. */
static int floor_px(const Picked *p, int tx, int ty) {
	uint64_t must, never, deep;
	tl_expect(&(TileSpot){ p->g, tx, ty, p->floor, p->ctx, TILE_A }, &must, &never, &deep);
	return tl_popcount64(must);
}

/* Whether tile (tx, ty) lies on a panel of the floor, by more than a
 * corner's tip (a road's bend rounds its tip off). */
#define TIP_PX 16
static bool on_floor(const Picked *p, int tx, int ty) {
	int phase, A, B;
	tile_class(p->g, tx, ty, &phase, &A, &B);
	unsigned on = tl_tile_panels(p->g, tx, ty, 0, 0, 0);
	for (int k = 0; k < 9; ++k)
		if (on >> k & 1 && TILE_MATERIAL(p->floor(A + k % 3 - 1, B + k / 3 - 1, p->ctx))) return floor_px(p, tx, ty) >= TIP_PX;
	return false;
}

/* Whether a tile at one of the grid's sides `cut` (bit k: left, above,
 * right, below) is laid. */
static bool rim_laid(const Picked *p, unsigned cut) {
	int tw = p->g->tw, th = p->g->th;
	for (int tx = 0; tx < tw; ++tx)
		if ((cut & 2 && p->whole[tx]) || (cut & 8 && p->whole[(size_t)(th - 1) * tw + tx])) return true;
	for (int ty = 0; ty < th; ++ty)
		if ((cut & 1 && p->whole[(size_t)ty * tw]) || (cut & 4 && p->whole[(size_t)ty * tw + tw - 1])) return true;
	return false;
}

/* The original's panels whole where the floor has them, then the rest
 * tile by tile; then each panel whose tiles meet those picked beside them
 * badly is tried tile by tile too (take_up). False, and nothing picked,
 * where they are laid up to a side where the map is `cut` (rim_laid). */
static bool lay_whole(Picked *p, unsigned cut) {
	int tw = p->g->tw, th = p->g->th;
	size_t cells = (size_t)tw * th;
	panels_lay(p->books, p->nbooks, p->seams, p->g, p->floor, p->ctx, p->pick);
	for (size_t i = 0; i < cells; ++i) p->whole[i] = p->pick[i].look != SEAM_ANY;
	if (rim_laid(p, cut)) return false;
	for (int ty = 0; ty < th; ++ty)
		for (int tx = 0; tx < tw; ++tx) {
			size_t i = (size_t)ty * tw + tx;
			/* (thin books, a road's: off its floor nothing is picked alone,
			 * where its rim came out as blocks of plain floor) */
			if (!p->whole[i] && p->g->thin && !on_floor(p, tx, ty)) continue;
			if (!p->whole[i]) p->on[i] = pick_one(p, tx, ty);
		}
	uint8_t *up = p->g->thin ? NULL : calloc(cells, 1);
	for (int ty = 0; up && ty < th; ++ty)
		for (int tx = 0; tx < tw; ++tx)
			if (p->whole[ty * tw + tx] && trouble(p, tx, ty, ALL_SIDES, false)) take_up(p, tx, ty, up);
	free(up);
	int whole = 0;
	for (size_t i = 0; i < cells; ++i) {
		whole += p->whole[i];
		p->dirty[i] = !p->whole[i];
	}
	tiles_stats.picks += whole;
	tiles_stats.whole += whole;
	return true;
}

/* (TileGrid.gaps_apart, TILES_GAPS_APART) The gaps one panel wide between two floors whose tiles, as picked,
 * paint half their background as floor or more (tiles_gap: Mr.
 * Weather Comp's slots, walled off inside its fields, laid where a gap is
 * open at both ends; issue 836) are picked again, each tile as its two
 * floors apart. Asked of the whole panel: a gap's tiles taken one by one
 * kept the slot's floor at its edges, in steps. */
#define GAP_PANELS 64
#define GAP_SKY_LEAST 32
typedef struct { int A, B, sky, drawn; } GapPanel;
static void gaps_apart(Picked *p) {
	const TileGrid *g = p->g;
	if (!g->gaps_apart) return;
	GapPanel panel[GAP_PANELS];
	int n = 0;
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			TileGap gap;
			if (!tiles_gap(g, tx, ty, p->floor, p->ctx, &gap)) continue;
			int k = 0;
			while (k < n && (panel[k].A != gap.A || panel[k].B != gap.B)) ++k;
			if (k == n) {
				if (n == GAP_PANELS) continue;
				panel[n++] = (GapPanel){ gap.A, gap.B, 0, 0 };
			}
			panel[k].sky += __builtin_popcountll(gap.sky);
			panel[k].drawn += __builtin_popcountll(gap.sky & p->pick[(size_t)ty * g->tw + tx].mask);
		}
	tiles_pick_gaps = true;
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			TileGap gap;
			if (!tiles_gap(g, tx, ty, p->floor, p->ctx, &gap)) continue;
			int k = 0;
			while (k < n && (panel[k].A != gap.A || panel[k].B != gap.B)) ++k;
			if (k < n && panel[k].sky >= GAP_SKY_LEAST && 2 * panel[k].drawn > panel[k].sky) pick_one(p, tx, ty);
		}
	tiles_pick_gaps = false;
}

/* A side joins where an original drew these two strips of pixels, even
 * across an empty tile. */
static unsigned joined(const TileSeams *seams, const TileNeighbours *n, const uint32_t *side, uint32_t blank) {
	unsigned good = 0;
	for (int k = 0; k < 4; ++k) {
		if (!(n->known & (1u << k))) continue;
		uint32_t a = k < 2 ? n->side[k] : side[k], b = k < 2 ? side[k] : n->side[k];
		if ((a == blank && b == blank) || seams_strip_seen(seams, a, b, k & 1)) good |= 1u << k;
	}
	return good;
}

/* Only change an edge to a strip seen on a source map. Changing
 * the outline also requires a perfect fit to the floor. */
static bool improves(const uint32_t *was, const uint32_t *now, unsigned good, unsigned next) {
	if ((good & ~next) || next == good) return false;
	for (int k = 0; k < 4; ++k)
		if (was[k] != now[k] && !(next >> k & 1)) return false;
	return true;
}

/* A learned pair at the same place in a panel. Every panel visible
 * in the tile must agree, even a face above it.
 * Each extra matching side beats any of the nine farther differences.
 * Check the entry-level seams and cuts separately (NULL side). */
static const TileCand *better_join(const Picked *p, int x, int y, const TileNeighbours *n, unsigned good, uint32_t blank, uint8_t *off) {
	int phase, A, B;
	tile_class(p->g, x, y, &phase, &A, &B);
	unsigned oa, ob;
	tl_occupancy(p->floor, p->ctx, A, B, &oa, &ob);
	bool pad = p->floor(A, B, p->ctx) & TILE_PAD;
	unsigned near = tl_visible(p->g, x, y, oa | ob);
	const TilePick *old = &p->pick[y * p->g->tw + x];
	const TileCand *best = NULL;
	int score = 0;
	uint64_t must = 0, never = 0, deep;
	bool checked = false;
	int before = tiles_trouble(p->seams, old->look, old->mask, NULL, n);
	for (int k = 0; k < p->nbooks; ++k) {
		const TileBook *b = p->books + k;
		for (int i = tl_first_of(b, KEY(phase, 0, 0)); i < b->n && KEY_PHASE(b->cand[i].key) == phase; ++i) {
			const TileCand *c = b->cand + i;
			if (!c->mask || c->other || c->pad != pad) continue;
			if (p->g->single && (c->e0 & 0x3FF) && (c->e1 & 0x3FF)) continue;
			unsigned diff = (oa ^ KEY_A(c->key)) | (ob ^ KEY_B(c->key));
			if (diff & near) continue;
			unsigned next = joined(p->seams, n, c->side, blank);
			if (!improves(old->side, c->side, good, next)) continue;
			if (c->mask != old->mask) {
				if (!checked) tl_expect(&(TileSpot){ p->g, x, y, p->floor, p->ctx, ob & 0x10 ? TILE_B : TILE_A }, &must, &never, &deep);
				checked = true;
				if ((must & ~c->mask) || (never & c->mask)) continue;
			}
			if (tiles_trouble(p->seams, c->e0, c->mask, NULL, n) > before) continue;
			int s = 16 * __builtin_popcount(next) - __builtin_popcount(diff);
			if (s > score) { score = s; best = c; *off = diff ? TILE_OFF_FAR : TILE_EXACT; }
		}
	}
	return best;
}

/* Two pairs can share their back entry, yet the front of one cuts
 * off a line. Once the neighbours are known, check the actual strips
 * even where the entries matched. Leave whole panels intact. */
static void refine(Picked *p) {
	if (!p->seams || !p->seams->cap) return;
	int tw = p->g->tw, th = p->g->th;
	uint32_t blank[4];
	tiles_sides(NULL, 0, blank);
	for (int y = 0; y < th; ++y)
		for (int x = 0; x < tw; ++x) {
			int i = y * tw + x;
			TilePick *old = &p->pick[i];
			if (p->whole[i] || !old->mask || !old->side) continue;
			TileNeighbours n;
			neighbours(p, x, y, ALL_SIDES, &n);
			for (int k = 0; k < 4; ++k) if (!n.mask[k]) n.side[k] = blank[0];
			unsigned good = joined(p->seams, &n, old->side, blank[0]);
			if (good == n.known) continue;
			const TileCand *c = better_join(p, x, y, &n, good, blank[0], &p->off[i]);
			if (!c) continue;
			*old = (TilePick){ c->e0, c->e1, c->e0, c->mask, c->side };
		}
}

/* One pass over the dirty tiles: each re-picks the neighbours it meets badly.
 * Returns how many neighbours changed their look. */
static int relax_pass(Picked *p, int tw, int th) {
	static const int d[5][2] = { { 0, 0 }, { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } };
	int changed = 0;
	for (int ty = 0; ty < th; ++ty)
		for (int tx = 0; tx < tw; ++tx) {
			size_t i = (size_t)ty * tw + tx;
			if (!p->dirty[i] || !p->on[i]) continue;
			p->dirty[i] = 0;
			unsigned sides = trouble(p, tx, ty, ALL_SIDES, false);
			/* the tile, then the neighbours it meets badly */
			for (int k = 0; sides && k < 5; ++k) {
				if (k && !(sides >> (k - 1) & 1)) continue;
				int x = tx + d[k][0], y = ty + d[k][1];
				size_t j = (size_t)y * tw + x;
				if (x < 0 || y < 0 || x >= tw || y >= th || !p->on[j]) continue;
				uint32_t was = p->pick[j].look;
				pick_one(p, x, y);
				if (p->pick[j].look == was) continue;
				++changed;
				for (int m = 1; m < 5; ++m) {
					int u = x + d[m][0], v = y + d[m][1];
					if (u >= 0 && v >= 0 && u < tw && v < th) p->dirty[(size_t)v * tw + u] = 1;
				}
			}
		}
	return changed;
}

/* ---- a floor's own stretch of the map ---- */

/* A floor, each panel of the map asked once. */
typedef struct { TileFloor floor; const void *ctx; int A0, B0, w, h; uint8_t *of; } Asked;

_Static_assert(TILE_ROAD < 256, "a panel's floor in a byte");
static bool asked_open(Asked *f, const TileGrid *g, TileFloor floor, const void *ctx) {
	*f = (Asked){ .floor = floor, .ctx = ctx };
	tl_panels_box(g, 1, &f->A0, &f->B0, &f->w, &f->h);
	f->of = malloc((size_t)f->w * f->h);
	for (int i = 0; f->of && i < f->w * f->h; ++i) f->of[i] = (uint8_t)floor(f->A0 + i % f->w, f->B0 + i / f->w, ctx);
	return f->of;
}

static int asked_floor(int A, int B, const void *ctx) {
	const Asked *f = ctx;
	unsigned x = (unsigned)(A - f->A0), y = (unsigned)(B - f->B0);
	return x < (unsigned)f->w && y < (unsigned)f->h ? f->of[y * (unsigned)f->w + x] : f->floor(A, B, f->ctx);
}

/* The panels a floor has: the first and the last of A, of B, of A + B
 * (across the screen) and of B - A (down it). False: none. */
typedef struct { int a0, a1, b0, b1, s0, s1, d0, d1; } Reach;

static bool reach_of(const Asked *f, Reach *r) {
	*r = (Reach){ INT_MAX, INT_MIN, INT_MAX, INT_MIN, INT_MAX, INT_MIN, INT_MAX, INT_MIN };
	for (int i = 0; i < f->w * f->h; ++i) {
		if (!TILE_MATERIAL(f->of[i])) continue;
		int a = f->A0 + i % f->w, b = f->B0 + i / f->w;
		if (a < r->a0) r->a0 = a;
		if (a > r->a1) r->a1 = a;
		if (b < r->b0) r->b0 = b;
		if (b > r->b1) r->b1 = b;
		if (a + b < r->s0) r->s0 = a + b;
		if (a + b > r->s1) r->s1 = a + b;
		if (b - a < r->d0) r->d0 = b - a;
		if (b - a > r->d1) r->d1 = b - a;
	}
	return r->a0 <= r->a1;
}

/* The tiles of the map [x0, x1) x [y0, y1) that a floor can show on: those
 * whose own panel is floor or beside one, and `around` tiles more, where a
 * border's art goes on (panels_lay.c) and a tile of nothing ends it. A
 * floor in pieces is picked a dozen times over, a dozen panels of it at a
 * time: each on its own stretch, not on the map's fifteen thousand tiles. */
typedef struct { int x0, y0, x1, y1; } Stretch;
#define AROUND 4

static int within(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static Stretch stretch_of(const TileGrid *g, const Reach *r, int around) {
	/* (from the panel up and left of the first to the far corner of the one
	 * past the last, as tile_class has a tile's middle) */
	int u = g->ex + g->ey + g->tw * 4 - 4, v = (g->ey - g->ex) / 2 + g->th * 4 - 4;
	return (Stretch){ within(tl_floor_shift(u + 32 * (r->s0 - 2), 3) - around, 0, g->tw), within(tl_floor_shift(v + 16 * (r->d0 - 3), 3) - around, 0, g->th),
		within(tl_floor_shift(u + 32 * (r->s1 + 4), 3) + 1 + around, 0, g->tw), within(tl_floor_shift(v + 16 * (r->d1 + 3), 3) + 2 + around, 0, g->th) };
}

/* Grid g's stretch `at` as a grid of its own: its tiles lie among the
 * panels as they do on the map. The panels to lay are its tiles' and the
 * floor's, with those beside them, as far as the map has them laid: past its
 * edge they show nothing, and decide with the rest what suits beside them. */
static TileGrid stretch_grid(const TileGrid *g, const Stretch *at, const Reach *r) {
	TileGrid own = *g;
	own.tw = at->x1 - at->x0;
	own.th = at->y1 - at->y0;
	own.x0 += at->x0;
	own.y0 += at->y0;
	int across = 4 * at->x0 + 2 * (own.tw - g->tw), down = 8 * at->y0 + 4 * (own.th - g->th);   /* (its middle from the map's, in world units) */
	own.ex -= across - down;
	own.ey -= across + down;
	int A0, B0, w, h, oA, oB, ow, oh;
	tl_panels_box(g, 0, &A0, &B0, &w, &h);
	tl_panels_box(&own, 0, &oA, &oB, &ow, &oh);
	int a0 = within(r->a0 - 1, A0, oA), b0 = within(r->b0 - 1, B0, oB);
	own.laid.A0 = a0;
	own.laid.B0 = b0;
	own.laid.w = within(r->a1 + 2, oA + ow, A0 + w) - a0;
	own.laid.h = within(r->b1 + 2, oB + oh, B0 + h) - b0;
	return own;
}

/* The tiles of `map` (both layers, `left` beside them) where p's grid lies
 * on grid g, as picked. */
static void picks_out(const Picked *p, const TileGrid *g, const Stretch *at, uint16_t *map, uint8_t *left) {
	size_t cells = (size_t)g->tw * g->th;
	for (int ty = 0, i = 0; ty < p->g->th; ++ty)
		for (int tx = 0; tx < p->g->tw; ++tx, ++i) {
			size_t to = (size_t)(at->y0 + ty) * g->tw + at->x0 + tx;
			map[to] = p->pick[i].e0;
			map[cells + to] = p->pick[i].e1;
			left[to] = (uint8_t)(trouble(p, tx, ty, 1u << 2 | 1u << 3, true) >> 2 | p->off[i] << 2);   /* (off: bits 2-3, why: 4-6, other: 7) */
		}
}

/* The tiles of grid g's stretch `at` picked into `map` and `left`, both of
 * g's size, `own` the stretch as a grid; false, and nothing picked, where
 * something is laid up to a rim of it that is not the map's. */
static bool pick_stretch(Picked *p, const TileGrid *g, const Stretch *at, const TileGrid *own, uint16_t *map, uint8_t *left) {
	p->g = own;
	if (!picked_open(p, (size_t)own->tw * own->th)) return true;   /* (no memory: a map of nothing) */
	tiles_keep_books(p->books, p->nbooks, own);
	if (!lay_whole(p, (at->x0 > 0) | (at->y0 > 0) << 1 | (at->x1 < g->tw) << 2 | (at->y1 < g->th) << 3)) {
		picked_close(p);
		return false;
	}
	TileStats first = tiles_stats;   /* (the passes below would count twice) */
	for (int pass = 0; pass < PASSES; ++pass)
		if (!relax_pass(p, own->tw, own->th)) break;
	gaps_apart(p);
	refine(p);
	if (own->circuit) circuit_fit(own, p->floor, p->ctx, p->pick);
	tiles_stats = first;
	picks_out(p, g, at, map, left);
	picked_close(p);
	return true;
}

/* A whole floor picked into `map` and `left`; the stretch of them it lies
 * on (off it they hold nothing). */
static Stretch pick_all(const TileBook *books, int nbooks, const TileSeams *seams, const TileGrid *g,
	TileFloor floor, const void *ctx, uint16_t *map, uint8_t *left) {
	size_t cells = (size_t)g->tw * g->th;
	memset(map, 0, cells * 2 * sizeof *map);
	memset(left, 0, cells);
	Asked f;
	Picked p = { .books = books, .nbooks = nbooks, .seams = seams, .floor = floor, .ctx = ctx };
	Reach r;
	Stretch at = { 0, 0, g->tw, g->th };
	if (!asked_open(&f, g, floor, ctx)) {   /* (no memory for it: asked again and again, the whole map) */
		pick_stretch(&p, g, &at, g, map, left);
		return at;
	}
	p.floor = asked_floor;
	p.ctx = &f;
	bool some = reach_of(&f, &r);
	if (g->circuit) pick_stretch(&p, g, &at, g, map, left);
	/* (further out where the art goes on that far, at last to the map's edges) */
	for (int around = AROUND; !g->circuit; around *= 3) {
		at = some ? stretch_of(g, &r, around) : (Stretch){ 0, 0, 0, 0 };
		if (at.x0 >= at.x1 || at.y0 >= at.y1) break;   /* (no floor on it) */
		TileGrid own = stretch_grid(g, &at, &r);
		if (pick_stretch(&p, g, &at, &own, map, left)) break;
	}
	free(f.of);
	return at;
}

/* Where pieces stand apart, the floor in pieces: each piece (its TILE_APART
 * panels joined side by side) and the rest of the floor. `label` covers the
 * panels the map shows: 0 off the floor, 1 the rest, 2 and up the pieces. */
typedef struct {
	TileFloor floor;
	const void *ctx;
	int A0, B0, w, h;
	uint8_t *label;
	int lo, hi;   /* the pieces a view shows */
	int roads;    /* the first piece that is a road (TILE_ROAD), after the rooms: no room, a walkway of another look */
	bool joins;   /* ... its floor beside a room it does not show marked so (TILE_JOINS) */
	enum { NO_SQUARES, SHORT_GAPS, WHOLE_PADS } square;   /* ... which approaches can run under a framed pad */
	bool under;   /* ... a road: it runs on two panels under the floor it meets, of any piece (pieces_floor) */
} Pieces;

#define REST 1
#define FIRST_PIECE 2
#define PAD_OPEN 253    /* (while the pieces are labelled: a pad's panel, a road's, a room's, not yet in one) */
#define ROAD_OPEN 254
#define ROOM_OPEN 255

static int piece(const Pieces *p, int A, int B) {
	if (A < p->A0 || B < p->B0 || A >= p->A0 + p->w || B >= p->B0 + p->h) return 0;
	return p->label[(size_t)(B - p->B0) * p->w + A - p->A0];
}

static bool room(const Pieces *p, int l) { return l >= FIRST_PIECE && l < p->roads; }

static const int side[4][2] = { { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } };

/* Whether the road's panel (A, B) runs on under the floor at its side k:
 * under a room always; under a walkway only at the road's end, and
 * straight on where it can. A walkway that leaves a road's side ends at
 * the road's rim: run on under it, the road was a junction, which its
 * maps have none of, laid in pieces. */
static bool runs_under(const Pieces *p, int A, int B, int k) {
	int n = piece(p, A + side[k][0], B + side[k][1]), own = 0, on = k;
	if (!n || (n >= p->lo && n <= p->hi)) return false;
	if (room(p, n)) return true;
	for (int j = 0; j < 4; ++j) {
		int m = piece(p, A + side[j][0], B + side[j][1]);
		if (m < p->lo || m > p->hi) continue;
		++own;
		on = j ^ 2;   /* (straight on from the road behind) */
	}
	int ahead = piece(p, A + side[on][0], B + side[on][1]);
	return own <= 1 && (on == k || !ahead || (ahead >= p->lo && ahead <= p->hi));
}

/* A road runs on straight under the floor it meets, two panels: its maps
 * end a road in an arrow's head or at a walkway, never at a room, and its
 * rims, wider than a walkway's, are laid with its panels alone; so it is
 * laid as if it went on, the room or walkway drawn over it, and its end
 * lies well under them. The road's floor at panel (A, B) of another piece,
 * 0 none. */
static int under_floor(const Pieces *p, int A, int B) {
	for (int k = 0; k < 4; ++k) {
		int A1 = A + side[k][0], B1 = B + side[k][1], n1 = piece(p, A1, B1);
		if (n1 >= p->lo && n1 <= p->hi && runs_under(p, A1, B1, k ^ 2)) return TILE_MATERIAL(p->floor(A1, B1, p->ctx));
		int A2 = A1 + side[k][0], B2 = B1 + side[k][1], n2 = piece(p, A2, B2);
		if (n1 && (n1 < p->lo || n1 > p->hi) && n2 >= p->lo && n2 <= p->hi && runs_under(p, A2, B2, k ^ 2)) return TILE_MATERIAL(p->floor(A2, B2, p->ctx));
	}
	return 0;
}

static const int above[2][2] = { { 1, 0 }, { 0, -1 } };   /* (upper right, upper left) */

/* A straight, one-panel-wide approach to a square platform continues
 * under its upper rim. Keep the end of a spur, a bend or a fork as it
 * is. Between pads picked tile by tile, avoid two caps on the same
 * short crossing (one or two panels). At a pad laid whole the walkway
 * needs two straight panels of its own to keep its markings in step.
 * Only the walkway view sees this extra panel. */
static int pad_approach(const Pieces *p, int A, int B) {
	if (!p->square || !(p->floor(A, B, p->ctx) & TILE_PAD)) return TILE_VOID;
	for (int k = 0; k < 2; ++k) {
		int da = above[k][0], db = above[k][1];
		int x = A + da, y = B + db;
		if (piece(p, x, y) != REST) continue;
		int u = x + da, v = y + db;
		int behind = piece(p, u, v);
		if (behind == REST) {
			if (piece(p, u + db, v + da) || piece(p, u - db, v - da)) continue;
			if (p->square == SHORT_GAPS && !room(p, piece(p, u + da, v + db))) continue;
		} else if (p->square != SHORT_GAPS || !room(p, behind)) continue;
		if (piece(p, x + db, y + da) || piece(p, x - db, y - da)) continue;
		int m = p->floor(x, y, p->ctx);
		if (!(m & TILE_PAD)) return TILE_MATERIAL(m);
	}
	return TILE_VOID;
}

/* The floor of pieces lo..hi alone, the rest taken for void; with
 * p->joins, a panel of theirs beside a room the view does not show (no
 * pad: a pad is where a walkway ends, and its maps draw that) is marked
 * TILE_JOINS. */
static int pieces_floor(int A, int B, const void *ctx) {
	const Pieces *p = ctx;
	int l = piece(p, A, B);
	if (!l || l < p->lo || l > p->hi) {
		int under = p->under && l ? under_floor(p, A, B) : 0;
		if (!under && room(p, l)) under = pad_approach(p, A, B);
		if (under) return under;
		/* (a room's panel just below a walkway's end on screen: the walkway
		 * runs on under the room's upper edge, whose wall then covers its
		 * end; ended at its own panel, picked tile by tile, it stopped in
		 * steps beside that wall) */
		for (int k = 0; p->joins && room(p, l) && k < 2; ++k) {
			int n = piece(p, A + above[k][0], B + above[k][1]);
			if (n && n >= p->lo && n <= p->hi && !(p->floor(A, B, p->ctx) & TILE_PAD))
				return TILE_MATERIAL(p->floor(A + above[k][0], B + above[k][1], p->ctx)) | TILE_JOINS;
		}
		return TILE_VOID;
	}
	int m = p->floor(A, B, p->ctx);
	for (int k = 0; p->joins && k < 4; ++k) {
		int n = piece(p, A + side[k][0], B + side[k][1]);
		if (n && (n < p->lo || n > p->hi) && !(p->floor(A + side[k][0], B + side[k][1], p->ctx) & TILE_PAD)) return m | TILE_JOINS;
	}
	return m;
}

/* Whether tile (tx, ty), whose centre lies in another piece's panel, also
 * lies on a panel of the view's own floor: it straddles that piece's edge. */
static bool straddles(const TileGrid *g, const Pieces *view, int tx, int ty) {
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	unsigned on = tl_tile_panels(g, tx, ty, 0, 0, 0);
	for (int k = 0; k < 9; ++k) {
		int l = piece(view, A + k % 3 - 1, B + k / 3 - 1);
		if (on >> k & 1 && l >= view->lo && l <= view->hi) return true;
	}
	return false;
}

/* Panel i and those of its kind (`open`) joined to it side by side, labelled l. */
static void label_from(Pieces *p, size_t i, uint8_t open, uint8_t l, int *queue) {
	int head = 0, tail = 0;
	queue[tail++] = (int)i;
	p->label[i] = l;
	while (head < tail) {
		int c = queue[head++], x = c % p->w, y = c / p->w;
		static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
		for (int k = 0; k < 4; ++k) {
			int nx = x + d[k][0], ny = y + d[k][1];
			if (nx < 0 || ny < 0 || nx >= p->w || ny >= p->h || p->label[ny * p->w + nx] != open) continue;
			p->label[ny * p->w + nx] = l;
			queue[tail++] = ny * p->w + nx;
		}
	}
}

/* Labels the floor's pieces; how many apart from the rest it found: the
 * rooms, then the roads (from p->roads), each joined to its own kind. */
static int label_pieces(const TileGrid *g, Pieces *p) {
	tl_panels_box(g, 1, &p->A0, &p->B0, &p->w, &p->h);   /* (a tile looks a panel further) */
	size_t n = (size_t)p->w * p->h;
	p->label = calloc(n, 1);
	int *queue = malloc(n * sizeof *queue), pieces = 0;
	if (!p->label || !queue) {   /* (no memory: no pieces, all of it the rest's) */
		free(queue);
		free(p->label);
		p->label = NULL;
		p->w = p->h = 0;
		return 0;
	}
	for (size_t i = 0; i < n; ++i) {
		int m = p->floor(p->A0 + (int)(i % p->w), p->B0 + (int)(i / p->w), p->ctx);
		if (!TILE_MATERIAL(m)) continue;
		p->label[i] = g->apart && m & TILE_APART ? (g->split_pads && m & TILE_PAD ? PAD_OPEN : ROOM_OPEN) : g->nroads && m & TILE_ROAD ? ROAD_OPEN : REST;
	}
	static const uint8_t opens[3] = { PAD_OPEN, ROOM_OPEN, ROAD_OPEN };
	for (int pass = 0; pass < 3; ++pass) {
		uint8_t open = opens[pass];
		if (pass == 2) p->roads = FIRST_PIECE + pieces;
		/* (past 251 pieces, the last takes them all) */
		for (size_t i = 0; i < n; ++i)
			if (p->label[i] == open) label_from(p, i, open, (uint8_t)(FIRST_PIECE + (pieces < 251 ? pieces++ : pieces - 1)), queue);
	}
	free(queue);
	return pieces;
}

static bool drawn(uint16_t e) { return e & 0x3FF; }

/* The entry of a tile's pair the game shows in front: the second layer's
 * (BG2 at priority 2, over the first's BG1 at priority 3). */
static uint16_t front_of(uint16_t e0, uint16_t e1) { return drawn(e1) ? e1 : e0; }

/* What laying one view's tiles over the map's so far goes by. */
typedef struct {
	const TileGrid *g;
	const Pieces *all, *view, *laid;   /* every piece, the view's, those laid before it */
	uint16_t *map, *one;               /* the map so far, the view's tiles */
	uint8_t *left, *one_left, *stacked;
} Stack;

/* Draw a road or a walkway from its own maps where it has them. Their
 * side faces can be shallower than the framed squares'. Use one plane
 * per piece so two pieces can share a tile. */
static Stretch pick_piece(const Stack *s, const TileBook *books, int nbooks, const TileSeams *seams) {
	TileGrid grid = *s->g;
	grid.single = true;
	bool road = s->view->under;
	if (road || (s->view->lo == REST && grid.nwalks)) {
		books = road ? grid.roads : grid.walks;
		nbooks = road ? grid.nroads : grid.nwalks;
		grid.thin = road;
		grid.dv = books[0].dv;
		grid.face = books[0].face;
		grid.hang = books[0].hang;
	}
	return pick_all(books, nbooks, seams, &grid, pieces_floor, s->view, s->one, s->one_left);
}

/* Whether a road's tile at (tx, ty) is its own to draw: in a panel of its
 * floor; in another piece's, where it reaches back onto its own
 * (straddles); off the floor, where it lies on or beside its own or under
 * it (its rim, its side faces). What it draws of the panels it runs on
 * under (pieces_floor) stays out: their rims showed along a room's side. */
static bool road_draws(const TileGrid *g, const Pieces *view, int tx, int ty) {
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	int l = piece(view, A, B);
	if (l >= view->lo && l <= view->hi) return true;
	if (l) return straddles(g, view, tx, ty);
	unsigned on = tl_tile_panels(g, tx, ty, TILE_OUT + 1, g->face + g->hang, TILE_OUT + 1);
	for (int k = 0; k < 9; ++k) {
		int n = piece(view, A + k % 3 - 1, B + k / 3 - 1);
		if (on >> k & 1 && n >= view->lo && n <= view->hi) return true;
	}
	return false;
}

/* A road's tile laid: behind whatever is laid there (the rooms, laid
 * before it, stand in front of a road that runs on under them). */
static void stack_road(const Stack *s, int tx, int ty) {
	size_t cells = (size_t)s->g->tw * s->g->th, i = (size_t)ty * s->g->tw + tx;
	uint16_t *e0 = &s->map[i], *e1 = &s->map[cells + i], mine = front_of(s->one[i], s->one[cells + i]);
	if (!drawn(mine) || (drawn(*e0) && drawn(*e1)) || !road_draws(s->g, s->view, tx, ty)) return;
	unsigned was = s->left[i] >> 2, now = s->one_left[i] >> 2;
	s->left[i] = (uint8_t)((s->left[i] | s->one_left[i]) & 3) | (uint8_t)(((now & 3) > (was & 3) ? now : was) << 2);
	if (drawn(*e0) || drawn(*e1)) {
		*e1 = front_of(*e0, *e1);
		s->stacked[i] = 1;
	}
	*e0 = mine;
}

/* Whether the rest's tile at (tx, ty) lies under a room, where the area's
 * rooms stand over its walkways (LAY_ROOMS_OVER) and a walkway ends plainly
 * at one (TileGrid.plain_ends): on or just beside a room's panel, or where
 * its side faces reach. */
static bool under_rim(const Stack *s, int tx, int ty) {
	if (s->view->lo != REST || !s->g->plain_ends || !(s->g->rules & LAY_ROOMS_OVER)) return false;
	int phase, A, B;
	tile_class(s->g, tx, ty, &phase, &A, &B);
	unsigned near = tl_tile_panels(s->g, tx, ty, TILE_OUT, s->g->face + s->g->hang + TILE_OUT, 0);
	for (int k = 0; k < 9; ++k)
		if (near >> k & 1 && room(s->all, piece(s->all, A + k % 3 - 1, B + k / 3 - 1))) return true;
	return false;
}

/* The view's tile at (tx, ty) laid over what the map holds there: where two
 * draw a tile, the one whose top covers the other's side faces on the
 * second layer, which the game shows in front. */
static void stack_tile(const Stack *s, int tx, int ty) {
	size_t cells = (size_t)s->g->tw * s->g->th, i = (size_t)ty * s->g->tw + tx;
	uint16_t *e0 = &s->map[i], *e1 = &s->map[cells + i], n0 = s->one[i], n1 = s->one[cells + i];
	int phase, A, B;
	tile_class(s->g, tx, ty, &phase, &A, &B);
	/* (a walkway run on under a room: in the room's panels its tiles go
	 * behind the room's, and only those that reach back over the room's
	 * edge onto the walkway's own panel. Clip the faces too: putting a
	 * room tile on the front plane above them hid part of a warp.) */
	if ((s->view->joins || s->view->square) && room(s->all, piece(s->all, A, B))) {
		if (!(drawn(n0) || drawn(n1)) || (drawn(*e0) && drawn(*e1)) || !straddles(s->g, s->view, tx, ty)) return;
		uint16_t theirs = front_of(*e0, *e1);
		*e0 = front_of(n0, n1);
		*e1 = theirs;
		s->stacked[i] = 1;
		return;
	}
	unsigned was = s->left[i] >> 2, now = s->one_left[i] >> 2;
	s->left[i] = (uint8_t)((s->left[i] | s->one_left[i]) & 3) | (uint8_t)(((now & 3) > (was & 3) ? now : was) << 2);
	if (!drawn(n0) && !drawn(n1)) return;
	if (!drawn(*e0) && !drawn(*e1)) { *e0 = n0; *e1 = n1; return; }
	/* (a tile holds two pieces: of three, the one found behind goes) */
	uint16_t mine = front_of(n0, n1), theirs = front_of(*e0, *e1);
	/* (which lies in front is the floors' own to say, but where the
	 * area's rooms stand over its walkways) */
	Pieces own = *s->view;
	own.joins = false;
	own.square = NO_SQUARES;
	if (!under_rim(s, tx, ty) && tiles_in_front(s->g, tx, ty, pieces_floor, &own, pieces_floor, s->laid)) { *e0 = theirs; *e1 = mine; }
	else if (!drawn(*e0) || !drawn(*e1)) { *e0 = mine; *e1 = theirs; }
	s->stacked[i] = 1;
}

/* Two tiles over each other: no original to compare them with. */
static void stacked_seams(const TileGrid *g, const uint8_t *stacked, uint8_t *left) {
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx) {
			size_t i = (size_t)ty * g->tw + tx;
			if (stacked[i] || (tx + 1 < g->tw && stacked[i + 1])) left[i] &= (uint8_t)~1u;
			if (stacked[i] || (ty + 1 < g->th && stacked[i + g->tw])) left[i] &= (uint8_t)~2u;
		}
}

void tilemap_pick(const TileBook *books, int nbooks, const TileSeams *seams, const TileGrid *g,
	TileFloor floor, const void *ctx, uint16_t *map, uint8_t *left) {
	if (!g->apart && !g->nroads) {
		tiles_keep_begin(true);
		pick_all(books, nbooks, seams, g, floor, ctx, map, left);
		tiles_keep_end();
		return;
	}
	/* Each piece as if no other floor were there, then the rest of the
	 * floor as if there were no pieces, laid over each other (stack_tile).
	 * A piece keeps its whole rim, and a walkway ends at it. The walkways
	 * marked as roads (TILE_ROAD) are pieces too, after the rooms, each
	 * picked from the books of the roads' look (g->roads), ending at a room
	 * as a walkway does and at a walkway plainly. */
	Pieces all = { .floor = floor, .ctx = ctx };
	int pieces = label_pieces(g, &all);
	size_t cells = (size_t)g->tw * g->th;
	uint16_t *one = calloc(cells * 2, sizeof *one);
	uint8_t *one_left = calloc(cells, 1), *stacked = calloc(cells, 1);
	memset(map, 0, cells * 2 * sizeof *map);
	memset(left, 0, cells);
	if (!one || !one_left || !stacked) {   /* (no memory: a map of nothing) */
		free(one);
		free(one_left);
		free(stacked);
		free(all.label);
		return;
	}
	Pieces laid = all, view = all;   /* the pieces laid so far, the next one */
	laid.lo = FIRST_PIECE; laid.hi = FIRST_PIECE - 1;
	Stack stack = { g, &all, &view, &laid, map, one, left, one_left, stacked };
	tiles_keep_begin(true);
	for (int k = 0; k <= pieces; ++k) {
		int l = k < pieces ? FIRST_PIECE + k : REST;
		view.lo = view.hi = l;
		/* (where the area's panels are laid whole, g->wall: elsewhere a
		 * walkway's end at a room is picked as it always was) */
		bool road = l >= all.roads;
		view.joins = l == REST && g->plain_ends && g->wall;
		view.under = road;
		if (l == REST && g->plain_ends && g->square_pads && (g->rules & LAY_ROOMS_OVER))
			view.square = g->rules & LAY_PADS_WHOLE ? WHOLE_PADS : SHORT_GAPS;
		Stretch at = pick_piece(&stack, books, nbooks, seams);
		for (int ty = at.y0; ty < at.y1; ++ty)
			for (int tx = at.x0; tx < at.x1; ++tx) road ? stack_road(&stack, tx, ty) : stack_tile(&stack, tx, ty);
		if (l != REST) laid.hi = l;
		else laid.lo = REST;
	}
	tiles_keep_end();
	stacked_seams(g, stacked, left);
	free(one);
	free(one_left);
	free(stacked);
	free(all.label);
}

/* A tile picked for each cell of a generated map (tiles.c): the
 * candidates weighed by their picture against what the cell should show,
 * and why one is off, for the tile test (build.py tiles). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tiles_learn.h"
#include "tiles_parts.h"

/* (dev) CYBERWORLD_TILE_AT "x,y;x,y": the tiles whose picks are printed */
bool tl_tile_debug(const TileGrid *g, int tx, int ty) {
	static const char *at;
	static bool read;
	if (!read) { read = true; at = getenv("CYBERWORLD_TILE_AT"); }
	if (!at) return false;
	char want[32];
	snprintf(want, sizeof want, "%d,%d", g->x0 + tx, g->y0 + ty);
	for (const char *p = at; (p = strstr(p, want)); p += strlen(want))
		if ((p == at || p[-1] == ';') && (p[strlen(want)] == ';' || !p[strlen(want)])) return true;
	return false;
}

bool tiles_measure;
int tiles_pick_off, tiles_pick_why, tiles_pick_other;

/* pixels along one horizontal tile edge drawn on one side only, past a
 * diagonal's */
static int cut(uint64_t upper, uint64_t lower) {
	int n = tl_popcount64(((upper >> 56) ^ lower) & 0xFF) - CUT_EDGE;
	return n > 0 ? n : 0;
}

void tiles_sides(const uint16_t *px, uint64_t mask, uint32_t side[4]) {
	for (int k = 0; k < 4; ++k) {
		uint16_t row[8];
		for (int i = 0; i < 8; ++i) {
			int at = k == 0 ? i * 8 : k == 1 ? i : k == 2 ? i * 8 + 7 : 56 + i;
			row[i] = px && mask >> at & 1 ? px[at] & 0x7FFF : STRIP_NONE;
		}
		side[k] = seams_side(row);
	}
}

/* Whether the picture breaks between the tile and its neighbour on side k:
 * the strip across their edge is one no original map shows. Not known
 * (false) where a neighbour's pixels are not, and none against a tile that
 * draws nothing: the floor's outline is the pixel test's and the cut's, and
 * a rim's own tile, its wall cut off above it, lost to a block of plain
 * walkway floor there. */
static bool breaks(const TileSeams *s, uint64_t mask, const uint32_t *side, const TileNeighbours *n, int k) {
	if (!side || !mask || !n->mask[k] || !(n->known >> k & 1)) return false;
	return !(k < 2 ? seams_strip_seen(s, n->side[k], side[k], k & 1) : seams_strip_seen(s, side[k], n->side[k], k & 1));
}

int tiles_trouble_at(const TileSeams *s, uint32_t look, uint64_t mask, const uint32_t *side, const TileNeighbours *n, int k) {
	if (n->look[k] == SEAM_ANY) return 0;
	int t = k == 1 ? cut(n->mask[1], mask) : k == 3 ? cut(mask, n->mask[3]) : 0;
	if (seams_seen(s, k < 2 ? n->look[k] : look, k < 2 ? look : n->look[k], k & 1)) return t;
	/* (inside the floor, where both tiles are drawn whole, the classes keep
	 * the look: pairs the originals happen not to show there are no seam) */
	if (!(mask == ~0ull && n->mask[k] == ~0ull)) t += SEAM_COST;
	return breaks(s, mask, side, n, k) ? t + BREAK_COST : t;
}

int tiles_trouble(const TileSeams *s, uint32_t look, uint64_t mask, const uint32_t *side, const TileNeighbours *n) {
	int t = 0;
	for (int k = 0; k < 4; ++k) t += tiles_trouble_at(s, look, mask, side, n, k);
	return t;
}

/* One material of a floor, the other taken for void. */
typedef struct { TileFloor floor; const void *ctx; int keep; } Only;

static int only(int A, int B, const void *ctx) {
	const Only *o = ctx;
	int m = o->floor(A, B, o->ctx);
	return TILE_MATERIAL(m) == o->keep ? m : TILE_VOID;
}

/* a pick with this distance (-1: none fitted) in the stats (the pairs in
 * other colours are counted over the map as drawn: tiles_pick_other) */
static void count(int dist, const TileCand *c) {
	tiles_stats.picks++;
	if (dist < 0) tiles_stats.fallbacks++;
	else if (dist) tiles_stats.near++;
	if (c && c->other) tiles_pick_other = 1;
}

/* Where the original never joins its two floors (areas whose floors are
 * not drawn apart in pieces, net_area.apart): each drawn as if the other
 * were not there, on the two layers, the one whose top covers the other's
 * side face in front. */
static bool apart(const TileBook *books, int nbooks, unsigned oa, unsigned ob) {
	if (!oa || !ob) return false;
	for (int k = 0; k < nbooks; ++k) if (books[k].joins) return false;
	return true;
}

bool tiles_shape_seen(const TileBook *books, int nbooks, uint32_t shape) {
	for (int k = 0; k < nbooks; ++k) {
		const TileBook *b = &books[k];
		int lo = 0, hi = b->nshapes;
		while (lo < hi) {
			int mid = (lo + hi) / 2;
			if (b->shapes[mid] < shape) lo = mid + 1; else hi = mid;
		}
		if (lo < b->nshapes && b->shapes[lo] == shape) return true;
	}
	return false;
}

/* The middle's pair at panel (A, B) and `phase`: by its period (patch), or
 * where it has none, one of its looks as often as the original draws it
 * (vary); NULL neither. */
static const TileCand *middle_pick(const TileBook *b, int A, int B, int phase) {
	if (b->patch) {
		int ci = b->patch[(tl_mod_of(B, b->pb) * b->pa + tl_mod_of(A, b->pa)) * 64 + phase];
		return ci >= 0 ? &b->cand[ci] : NULL;
	}
	if (!b->vary || b->vary_first[phase + 1] <= b->vary_first[phase]) return NULL;
	uint32_t total = 0, h = (uint32_t)A * 0x9E3779B1u ^ (uint32_t)B * 0x85EBCA77u ^ (uint32_t)phase * 0xC2B2AE3Du;
	h ^= h >> 15;
	h *= 0x2C1B3C6Du;
	h ^= h >> 12;
	for (int i = b->vary_first[phase]; i < b->vary_first[phase + 1]; ++i) total += b->vary_weight[i];
	uint32_t r = total ? h % total : 0;
	int i = b->vary_first[phase];
	while (i + 1 < b->vary_first[phase + 1] && r >= b->vary_weight[i]) r -= b->vary_weight[i++];
	return &b->vary[i];
}

/* A pair as the tile picked. */
static TilePick pick_of(const TileCand *c) { return (TilePick){ c->e0, c->e1, tl_look_of(c), c->mask, c->side }; }

/* One side of a gap: the floor on one side of the line through panel
 * (A, B) along `axis` (0: across A, 1: across B), and on the line itself,
 * the other side taken for void. */
typedef struct { TileFloor floor; const void *ctx; int A, B, axis, side; } Half;

static int half(int A, int B, const void *ctx) {
	const Half *h = ctx;
	int d = h->axis ? B - h->B : A - h->A;
	return d * h->side < 0 ? TILE_VOID : h->floor(A, B, h->ctx);
}

/* The axis a gap runs across at tile (tx, ty)'s panel (0: A, 1: B), -1
 * none: its panel void, floor on two opposite sides, not on all four (a
 * pit keeps its pick). */
static int gap_axis(const TileAt *at, TileFloor floor, const void *ctx, int *A, int *B) {
	int phase;
	unsigned oa, ob;
	tile_class(at->g, at->tx, at->ty, &phase, A, B);
	tl_occupancy(floor, ctx, *A, *B, &oa, &ob);
	unsigned occupied = oa | ob;
	bool across_a = (occupied & 0x38) == 0x28, across_b = (occupied & 0x92) == 0x82;
	return across_a == across_b ? -1 : across_b;
}

/* Whether the gap through panel (A, B) across `axis` opens to the void at
 * both its ends: along it, the panels flanked on both sides go on, and the
 * first that is not is void. A notch, closed by floor at an end, is the
 * floor's own dent, which the area's pairs draw as they are. */
#define GAP_LONGEST 16
static bool gap_open(TileFloor floor, const void *ctx, int A, int B, int axis) {
	int da = axis ? 0 : 1, db = axis ? 1 : 0;   /* (across) */
	for (int dir = -1; dir <= 1; dir += 2)
		for (int k = 1;; ++k) {
			if (k > GAP_LONGEST) return false;
			int PA = A + dir * db * k, PB = B + dir * da * k;   /* (along) */
			if (TILE_MATERIAL(floor(PA, PB, ctx))) return false;
			if (!TILE_MATERIAL(floor(PA - da, PB - db, ctx)) || !TILE_MATERIAL(floor(PA + da, PB + db, ctx))) break;
		}
	return true;
}

bool tiles_pick_gaps;

#define GAP_PAST_FACES 8   /* (an edge's outline and the face's foot drawn past its reach) */
bool tiles_gap(const TileGrid *g, int tx, int ty, TileFloor floor, const void *ctx, TileGap *out) {
	const TileAt at = { NULL, 0, g, tx, ty, NULL };
	int axis = gap_axis(&at, floor, ctx, &out->A, &out->B);
	if (axis < 0 || !gap_open(floor, ctx, out->A, out->B, axis)) return false;
	uint64_t sky = ~tl_above_floor(g, tx, ty, floor, ctx, tl_reach_of(g->face, g->hang) + GAP_PAST_FACES);
	for (int i = 0; i < 64; ++i) {
		int PA, PB;
		tl_pixel_panel(g, tx * 8 + i % 8, ty * 8 + i / 8, &PA, &PB);
		if (PA != out->A || PB != out->B) sky &= ~(1ull << i);
	}
	out->sky = sky;
	return true;
}

/* A gap one panel wide between two floors (gap_axis; issue 836). The originals show
 * such a void only inside a field, Mr. Weather Comp's dark slots drawn as
 * sunken floor, so its pairs drew a gap between two pads or rooms as a
 * floor cut on the tiles' grid, sky through it (tilemap.c, gaps_apart). Each side is drawn as if
 * the other were not there, as apart() draws two materials: its own edge,
 * the gap void; where both draw on a tile, the one in front. */
static bool gap_pick(const TileAt *at, TileFloor floor, const void *ctx, TilePick *out) {
	const TileGrid *g = at->g;
	int tx = at->tx, ty = at->ty, phase, A, B;
	int axis = gap_axis(at, floor, ctx, &A, &B), dist, off, off2;
	if (axis < 0) return false;
	tile_class(g, tx, ty, &phase, &A, &B);
	Half lo = { floor, ctx, A, B, axis, -1 }, hi = { floor, ctx, A, B, axis, 1 };
	unsigned la, lb, ha, hb;
	tl_occupancy(half, &lo, A, B, &la, &lb);
	tl_occupancy(half, &hi, A, B, &ha, &hb);
	const TileCand *pl = tl_best(at, NULL, &(TileShown){ half, &lo, la, lb, false, false }, &dist, &off);
	count(dist, pl);
	const TileCand *ph = tl_best(at, NULL, &(TileShown){ half, &hi, ha, hb, false, false }, &dist, &off2);
	count(dist, ph);
	if (!pl || !ph) return false;
	if (!pl->mask || !ph->mask) {
		tiles_pick_off = pl->mask ? off : off2;
		*out = pick_of(pl->mask ? pl : ph);
		return true;
	}
	/* both: the floor in front, whose face covers the other's rim behind it */
	tiles_pick_off = off > off2 ? off : off2;
	*out = pick_of(tiles_in_front(g, tx, ty, half, &lo, half, &hi) ? pl : ph);
	return true;
}

bool tiles_pick(const TileBook *books, int nbooks, const TileGrid *g, int tx, int ty,
	TileFloor floor, const void *ctx, const TileSeams *seams, const TileNeighbours *n, TilePick *out) {
	int phase, A, B, dist, off, off2;
	tiles_pick_off = TILE_EXACT;
	tiles_pick_why = TILE_WHY_NONE;
	tiles_pick_other = 0;
	tile_class(g, tx, ty, &phase, &A, &B);
	unsigned oa, ob;
	tl_occupancy(floor, ctx, A, B, &oa, &ob);
	if (!(oa | ob)) return false;
	bool pad = floor(A, B, ctx) & TILE_PAD;
	/* the platform floor's middle, as the own map lays it */
	const TileCand *mc = oa == 0x1FF && !ob && !pad && nbooks ? middle_pick(&books[0], A, B, phase) : NULL;
	if (mc) {
		count(0, mc);
		*out = pick_of(mc);
		return true;
	}
	const TileAt at = { books, nbooks, g, tx, ty, n };
	TileGap gap;
	if (tiles_pick_gaps && tiles_gap(g, tx, ty, floor, ctx, &gap) && gap_pick(&at, floor, ctx, out)) return true;
	if (apart(books, nbooks, oa, ob)) {
		Only oa_only = { floor, ctx, TILE_A }, ob_only = { floor, ctx, TILE_B };
		const TileCand *pa = tl_best(&at, NULL, &(TileShown){ only, &oa_only, oa, 0, pad, true }, &dist, &off);
		count(dist, pa);
		const TileCand *pb = tl_best(&at, NULL, &(TileShown){ only, &ob_only, 0, ob, pad, true }, &dist, &off2);
		count(dist, pb);
		if (pb && !pb->mask) pb = NULL;
		if (pa && !pa->mask) pa = NULL;
		if (pa || pb) {
			tiles_pick_off = off > off2 ? off : off2;
			/* the one in front on the second layer, which the game shows so */
			const TileCand *first = pa, *second = pb;
			if (!pa || (pb && !tiles_in_front(g, tx, ty, only, &ob_only, only, &oa_only))) { first = pb; second = pa; }
			/* (two tiles over each other: no original to compare) */
			*out = (TilePick){ first->e0, second ? second->e0 : 0, SEAM_ANY, (pa ? pa->mask : 0) | (pb ? pb->mask : 0), NULL };
			return true;
		}
	}
	const TileCand *c = tl_best(&at, seams, &(TileShown){ floor, ctx, oa, ob, pad, false }, &dist, &off);
	count(dist, c);
	if (!c) return false;
	tiles_pick_off = off;
	*out = pick_of(c);
	return true;
}


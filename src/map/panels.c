/* The original maps' panels whole (panels.h), learned as a map's tiles are
 * told; laying them on a generated floor is panels_lay.c's. */
#include "panels.h"

#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define H (SPAN / 2)
#define NO_TILE PANEL_NO_TILE
#define TILE_HASH 8192   /* (a power of two, past any map's pairs) */

/* ---- learning ---- */

typedef struct { int16_t A, B; uint8_t phase, only; int tx, ty; uint64_t must, never, own; } Loose;

/* a panel's state: whole as far as known, lending in part, or not at all */
enum { WHOLE, PART, BAD };

struct PanelsLearn {
	uint8_t state[SPAN * SPAN];
	uint16_t edge[SPAN * SPAN];   /* per panel, the slots (as told) whose tile is a border's overhang */
	uint16_t (*row[SPAN])[PANEL_TILES];   /* allocate only rows with tiles */
	PanelTile *tiles;
	uint16_t *px;   /* (their colours, 64 each) */
	int ntiles, cap;
	uint16_t hash[TILE_HASH];
	int8_t slot[64];
	int nslots;
	Loose *loose;
	int nloose, loose_cap;
	bool failed;   /* out of memory, or more phases than a panel has tiles */
};

PanelsLearn *panels_begin(void) {
	PanelsLearn *l = malloc(sizeof *l);
	if (!l) return NULL;
	memset(l->state, WHOLE, sizeof l->state);
	memset(l->edge, 0, sizeof l->edge);
	memset(l->row, 0, sizeof l->row);
	memset(l->hash, 0xFF, sizeof l->hash);
	memset(l->slot, -1, sizeof l->slot);
	l->tiles = NULL;
	l->px = NULL;
	l->loose = NULL;
	l->ntiles = l->cap = l->nslots = l->nloose = l->loose_cap = 0;
	l->failed = false;
	return l;
}

static bool inside(int A, int B) { return A >= -H && B >= -H && A < H && B < H; }

void panels_bad(PanelsLearn *l, int A, int B) {
	if (l && inside(A, B)) l->state[(B + H) * SPAN + A + H] = BAD;
}

void panels_lacks(PanelsLearn *l, int A, int B) {
	if (l && inside(A, B) && l->state[(B + H) * SPAN + A + H] == WHOLE) l->state[(B + H) * SPAN + A + H] = PART;
}

/* The pair's index among the panels' tiles, added where it is new. */
static uint16_t tile_of(PanelsLearn *l, uint16_t e0, uint16_t e1, uint64_t mask, const uint16_t *px) {
	uint32_t h = ((uint32_t)e0 * 0x9E3779B1u ^ (uint32_t)e1 * 0x85EBCA77u) >> 19;
	for (;; h = (h + 1) & (TILE_HASH - 1)) {
		uint16_t i = l->hash[h & (TILE_HASH - 1)];
		if (i == NO_TILE) break;
		if (l->tiles[i].e0 == e0 && l->tiles[i].e1 == e1) return i;
	}
	if (l->ntiles >= TILE_HASH / 2) { l->failed = true; return NO_TILE; }
	if (l->ntiles == l->cap) {
		int cap = l->cap ? l->cap * 2 : 256;
		PanelTile *t = realloc(l->tiles, (size_t)cap * sizeof *t);
		if (t) l->tiles = t;
		uint16_t *c = realloc(l->px, (size_t)cap * 64 * sizeof *c);
		if (c) l->px = c;
		if (!t || !c) { l->failed = true; return NO_TILE; }
		l->cap = cap;
	}
	PanelTile *t = &l->tiles[l->ntiles];
	t->e0 = e0;
	t->e1 = e1;
	t->mask = mask;
	tiles_sides(px, mask, t->side);
	if (px) memcpy(&l->px[(size_t)l->ntiles * 64], px, 64 * sizeof *px);
	else memset(&l->px[(size_t)l->ntiles * 64], 0, 64 * sizeof *px);
	l->hash[h & (TILE_HASH - 1)] = (uint16_t)l->ntiles;
	return (uint16_t)l->ntiles++;
}

void panels_tile(PanelsLearn *l, PanelSpot at, uint16_t e0, uint16_t e1, uint64_t mask, const uint16_t *px) {
	int A = at.A, B = at.B, phase = at.phase;
	if (!l || l->failed || !inside(A, B)) return;
	if (l->slot[phase] < 0) {
		if (l->nslots == PANEL_TILES) { l->failed = true; return; }
		l->slot[phase] = (int8_t)l->nslots++;
	}
	if (!mask) e0 = e1 = 0;
	if (!l->row[B + H]) {
		size_t bytes = SPAN * sizeof *l->row[B + H];
		l->row[B + H] = malloc(bytes);
		if (!l->row[B + H]) { l->failed = true; return; }
		memset(l->row[B + H], 0xFF, bytes);
	}
	l->row[B + H][A + H][l->slot[phase]] = tile_of(l, e0, e1, mask, px);
	if (at.edge && mask) l->edge[(B + H) * SPAN + A + H] |= (uint16_t)(1u << l->slot[phase]);
}

void panels_loose(PanelsLearn *l, PanelSpot at, int tx, int ty, uint64_t must, uint64_t never) {
	int A = at.A, B = at.B, phase = at.phase;
	if (!l || l->failed || !inside(A, B)) return;
	if (l->nloose == l->loose_cap) {
		int cap = l->loose_cap ? l->loose_cap * 2 : 256;
		Loose *t = realloc(l->loose, (size_t)cap * sizeof *t);
		if (!t) { l->failed = true; return; }
		l->loose = t;
		l->loose_cap = cap;
	}
	l->loose[l->nloose++] = (Loose){ (int16_t)A, (int16_t)B, (uint8_t)phase, 0, tx, ty, must, never, 0 };
}

void panels_own(PanelsLearn *l, uint64_t own, bool only) {
	if (!l || l->failed || !l->nloose) return;
	l->loose[l->nloose - 1].own = own;
	l->loose[l->nloose - 1].only = only;
}

/* Whether the pixels of `mask` are all in colours `seen`. */
static bool colours_seen(const uint8_t *seen, uint64_t mask, const uint16_t px[64]) {
	for (int i = 0; i < 64; ++i)
		if (mask >> i & 1 && !seen[px[i] & 0x7FFF]) return false;
	return true;
}

/* Whether a tile fits where it lies: drawing what it must, and beyond what
 * it may only the floor's own art (*edge: it does) or a stray pixel, in the
 * floor's own colours; with t->only, nothing but the floor's own art. */
static bool tile_fits(const Loose *t, const uint8_t *seen, uint64_t mask, const uint16_t px[64], bool *edge) {
	uint64_t over = mask & (t->only ? ~0ull : t->never);
	*edge = tl_popcount64(over) > SLACK;
	return tl_popcount64(t->must & ~mask) <= SLACK && tl_popcount64(over & ~t->own) <= SLACK && (t->only || colours_seen(seen, mask, px));
}

/* The tiles the pixel test turned down, those that draw nothing on the
 * first layer and those off a pad's floor (TILES_PADS_ALONE), kept where
 * they fit: on the first layer alone, or on both where the map's second is
 * no background. */
static void keep_loose(PanelsLearn *l, const Src *src, const TileBook *out) {
	uint8_t *seen = calloc(TILE_COLOURS, 1);
	if (!seen) { l->failed = true; return; }
	tiles_colours(out, seen);
	const AreaSrc *a = src->a;
	for (int i = 0; i < l->nloose; ++i) {
		const Loose *t = &l->loose[i];
		size_t at = (size_t)t->ty * a->tw + t->tx;
		uint16_t px[64];
		uint64_t mask = tl_drawn(a, true, t->tx, t->ty, px);
		bool edge, ok = tile_fits(t, seen, mask, px, &edge);
		uint16_t e1 = 0;
		/* (and nothing on the first where the second draws: an edge's rim set
		 * there is the panel's, not a tile of nothing) */
		if ((!ok || !mask) && a->layers > 1 && !src->bg_in_map) {
			uint16_t both[64];
			uint64_t drawn = tl_drawn(a, false, t->tx, t->ty, both);
			if (!ok || drawn) {
				mask = drawn;
				memcpy(px, both, sizeof both);
				ok = tile_fits(t, seen, mask, px, &edge);
				e1 = a->tile[1][at];
			}
		}
		if (ok) panels_tile(l, (PanelSpot){ t->A, t->B, t->phase, edge }, a->tile[0][at], e1, mask, px);
		else panels_lacks(l, t->A, t->B);
	}
	free(seen);
}

static int cmp_shape(const void *x, const void *y) {
	const TilePanel *a = x, *b = y;
	if (a->shape != b->shape) return a->shape < b->shape ? -1 : 1;
	if (a->B != b->B) return a->B - b->B;
	return a->A - b->A;
}

static const TilePanel *sort_base;

static int cmp_place(const void *x, const void *y) {
	const TilePanel *a = &sort_base[*(const uint16_t *)x], *b = &sort_base[*(const uint16_t *)y];
	if (a->B != b->B) return a->B - b->B;
	return a->A - b->A;
}

/* Panel (A, B)'s neighbourhood in the source; in *no, the panels round it
 * that are floor of another kind. */
static uint32_t src_shape(const Src *src, const uint8_t *pads, int A, int B, uint16_t *no) {
	unsigned oa = 0, ob = 0, op = 0;
	*no = 0;
	for (int k = 0; k < 9; ++k) {
		bool skipped = tl_skipped(src, A + k % 3 - 1, B + k / 3 - 1);
		int st = skipped ? TILE_VOID : tl_src_panel(src, A + k % 3 - 1, B + k / 3 - 1);
		if (skipped || st == OTHER) *no |= (uint16_t)(1u << k);
		if (st == TILE_A) oa |= 1u << k;
		if (st == TILE_B) ob |= 1u << k;
		if ((st == TILE_A || st == TILE_B) && tl_pad_look(src, pads, A + k % 3 - 1, B + k / 3 - 1)) op |= 1u << k;
	}
	return PANEL_SHAPE(oa, ob, op);
}

/* Per shape, the panels whose look (their sixteen tiles) is a third as
 * common as its usual one, or less, marked rare. */
#define RARE 3
static void mark_rare(TilePanels *p) {
	for (int i = 0, j; i < p->n; i = j) {
		int most = 0;
		for (j = i; j < p->n && p->panel[j].shape == p->panel[i].shape; ++j) {
			int same = 0;
			for (int k = i; k < p->n && p->panel[k].shape == p->panel[i].shape; ++k)
				same += !memcmp(p->panel[k].tile, p->panel[j].tile, sizeof p->panel[j].tile);
			p->panel[j].rare = (same > 0x3FFF ? 0x3FFF : same) & 0x3FFF;
			if (same > most) most = same;
		}
		for (int k = i; k < j; ++k) p->panel[k].rare = p->panel[k].rare * RARE <= most && most > 1;
	}
}

/* The source's panel i of the span as the book's next (whole ones first:
 * p->n counts them, p->npart those after). */
static void keep_panel(const PanelsLearn *l, const Src *src, const uint8_t *pads, int i, TilePanel *t) {
	t->A = (int16_t)(i % SPAN - H);
	t->B = (int16_t)(i / SPAN - H);
	t->shape = src_shape(src, pads, t->A, t->B, &t->no);
	t->rare = t->has = 0;
	/* (its slots by their phases in order: the same in every book of a lattice) */
	t->edge = 0;
	for (int phase = 0, k = 0; phase < 64; ++phase)
		if (l->slot[phase] >= 0) {
			t->edge |= (uint16_t)((l->edge[i] >> l->slot[phase] & 1) << k);
			t->tile[k++] = l->row[i / SPAN][i % SPAN][l->slot[phase]];
		}
	for (int k = 0; k < PANEL_TILES; ++k) t->has |= (uint16_t)((t->tile[k] != NO_TILE) << k);
}

static void grid(TilePanels *p);
static void mark_kinds(TilePanels *p);

static int tile_count(const PanelsLearn *l, int i) {
	if (!l->row[i / SPAN]) return 0;
	int have = 0;
	for (int k = 0; k < PANEL_TILES; ++k) have += l->row[i / SPAN][i % SPAN][k] != NO_TILE;
	return have;
}

void panels_end(PanelsLearn *l, const Src *src, const uint8_t *pads, TileBook *out) {
	TilePanels *p = &out->panels;
	memset(p, 0, sizeof *p);
	memset(p->slot, -1, sizeof p->slot);
	if (!l) return;
	if (!l->failed) keep_loose(l, src, out);
	int n = 0, npart = 0;
	for (int i = 0; i < SPAN * SPAN && !l->failed && l->nslots == PANEL_TILES; ++i) {
		int have = tile_count(l, i);
		uint16_t no = 0;
		if (!have) l->state[i] = BAD;
		if (l->state[i] == WHOLE) src_shape(src, pads, i % SPAN - H, i / SPAN - H, &no);
		if (l->state[i] == WHOLE && (have < PANEL_TILES || no)) l->state[i] = PART;
		n += l->state[i] == WHOLE;
		npart += l->state[i] == PART;
	}
	int all = n + npart;
	if (n && all < (int)NO_TILE && (p->panel = malloc((size_t)all * sizeof *p->panel)) && (p->at = malloc((size_t)all * sizeof *p->at))) {
		for (int i = 0; i < SPAN * SPAN; ++i)
			if (l->state[i] == WHOLE) keep_panel(l, src, pads, i, &p->panel[p->n++]);
		qsort(p->panel, (size_t)p->n, sizeof *p->panel, cmp_shape);
		mark_rare(p);
		for (int i = 0; i < SPAN * SPAN; ++i)
			if (l->state[i] == PART) keep_panel(l, src, pads, i, &p->panel[p->n + p->npart++]);
		for (int i = 0; i < all; ++i) p->at[i] = (uint16_t)i;
		sort_base = p->panel;
		qsort(p->at, (size_t)all, sizeof *p->at, cmp_place);
		grid(p);
		PanelTile *kept = realloc(l->tiles, ((size_t)l->ntiles + 1) * sizeof *kept);
		p->tile = kept ? kept : l->tiles;
		p->ntile = l->ntiles;
		p->px = l->px;
		l->tiles = NULL;
		l->px = NULL;
		mark_kinds(p);
		for (int phase = 0, k = 0; phase < 64; ++phase)
			if (l->slot[phase] >= 0) p->slot[phase] = (int8_t)k++;
	} else {
		free(p->panel);
		free(p->at);
		free(p->grid);
		p->panel = NULL;
		p->at = p->grid = NULL;
	}
	free(l->tiles);
	free(l->px);
	free(l->loose);
	for (int i = 0; i < SPAN; ++i) free(l->row[i]);
	free(l);
}

void panels_settle(TilePanels *p) {
	free(p->px);
	p->px = NULL;
}

/* Each panel by its place, A and B within the panels' bounds: a panel's
 * search reads it there rather than halving the book (the first in p->at's
 * order where two share a place, as the search finds). The search was a
 * fifth of making a layer in BN5's Undernet (docs/devtools/profiling.md);
 * the largest book's grid takes 3 KB. Without memory for it, none: the
 * search halves the book. */
static void grid(TilePanels *p) {
	int all = p->n + p->npart, a0 = INT_MAX, a1 = INT_MIN, b0 = INT_MAX, b1 = INT_MIN;
	free(p->grid);
	p->grid = NULL;
	if (!all || !p->at) return;
	for (int i = 0; i < all; ++i) {
		if (p->panel[i].A < a0) a0 = p->panel[i].A;
		if (p->panel[i].A > a1) a1 = p->panel[i].A;
		if (p->panel[i].B < b0) b0 = p->panel[i].B;
		if (p->panel[i].B > b1) b1 = p->panel[i].B;
	}
	int w = a1 - a0 + 1, h = b1 - b0 + 1;
	if (!(p->grid = malloc((size_t)w * h * sizeof *p->grid))) return;
	memset(p->grid, 0xFF, (size_t)w * h * sizeof *p->grid);
	for (int k = 0; k < all; ++k) {
		const TilePanel *t = &p->panel[p->at[k]];
		uint16_t *g = &p->grid[(t->B - b0) * w + t->A - a0];
		if (*g == NO_TILE) *g = p->at[k];
	}
	p->grid_a0 = a0;
	p->grid_b0 = b0;
	p->grid_w = w;
	p->grid_h = h;
}

/* What laying asks of every panel of a book for each shape of a floor's. */
static void mark_kinds(TilePanels *p) {
	for (int i = 0; i < p->n + p->npart; ++i) {
		TilePanel *t = &p->panel[i];
		t->two = t->ends = 0;
		for (int k = 0; k < PANEL_TILES; ++k)
			if (t->tile[k] != NO_TILE && (p->tile[t->tile[k]].e0 & 0x3FF) && (p->tile[t->tile[k]].e1 & 0x3FF)) t->two = 1;
		for (int k = 0; k < 9; ++k) {
			int n = k == 4 ? i : panels_at(p, t->A + k % 3 - 1, t->B + k / 3 - 1);
			if (n >= 0 && panel_end(p->panel[n].shape)) t->ends = 1;
		}
	}
}

/* The panels marked in `drop` left out. */
static void leave_out(TilePanels *p, const uint8_t *drop) {
	int n = 0, all = p->n + p->npart, whole = 0;
	for (int i = 0; i < all; ++i) {
		if (drop[i]) continue;
		whole += i < p->n;
		p->panel[n++] = p->panel[i];
	}
	p->n = whole;
	p->npart = n - whole;
	for (int i = 0; i < n; ++i) p->at[i] = (uint16_t)i;
	sort_base = p->panel;
	qsort(p->at, (size_t)n, sizeof *p->at, cmp_place);
	grid(p);
	mark_kinds(p);
}

void panels_other_colours(TilePanels *p, const uint8_t seen[TILE_COLOURS]) {
	int all = p->n + p->npart;
	uint8_t *other = p->px && all ? calloc((size_t)p->ntile, 1) : NULL, *drop = other ? calloc((size_t)all, 1) : NULL;
	if (drop) {
		for (int i = 0; i < p->ntile; ++i) other[i] = !colours_seen(seen, p->tile[i].mask, &p->px[(size_t)i * 64]);
		for (int i = 0; i < all; ++i)
			for (int k = 0; k < PANEL_TILES; ++k) drop[i] |= p->panel[i].tile[k] != NO_TILE && other[p->panel[i].tile[k]];
		leave_out(p, drop);
	} else p->n = p->npart = 0;   /* (not known: none lent) */
	free(other);
	free(drop);
	panels_settle(p);
}

void panels_drop_pads(TilePanels *p) {
	int all = p->n + p->npart;
	uint8_t *drop = all ? calloc((size_t)all, 1) : NULL;
	if (!drop) { p->n = p->npart = 0; return; }
	for (int i = 0; i < all; ++i) drop[i] = (p->panel[i].shape & 0x1FF) != 0;
	leave_out(p, drop);
	free(drop);
}

int panels_find(const TilePanels *p, int A, int B) {
	int lo = 0, hi = p->n + p->npart;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		const TilePanel *t = &p->panel[p->at[mid]];
		if (t->B < B || (t->B == B && t->A < A)) lo = mid + 1; else hi = mid;
	}
	return lo < p->n + p->npart && p->panel[p->at[lo]].A == A && p->panel[p->at[lo]].B == B ? p->at[lo] : -1;
}

/* A wider Town square needs the pale panel between two centres, without
 * the frame along its outer edge. Take the inward side of a source
 * panel in the same slot. Prefer the centre the tile sits on, then
 * the two uphill sides (0x22, away from the face), then a centre on
 * the same side as the new floor's. */
static int inward(const TilePanels *p, int phase, unsigned centres, unsigned on) {
	int slot = p->slot[phase], best = -1, score = -1;
	unsigned near = tl_nearest(phase, false) & 0xAA;
	for (int i = 0; i < p->n + p->npart; ++i) {
		const TilePanel *t = &p->panel[i];
		unsigned a = t->shape >> 18;
		if (!(a & near) || !(t->shape & 0x10) || !(t->shape >> 9 & 0x10) || t->rare) continue;
		if (t->tile[slot] == NO_TILE || (t->no & on)) continue;
		const PanelTile *q = &p->tile[t->tile[slot]];
		if (q->mask != UINT64_MAX || ((q->e0 & 0x3FF) && (q->e1 & 0x3FF))) continue;
		int rank = 4 * !!(a & on) + 2 * !!(a & 0x22) + !!(a & centres);
		if (rank > score) { best = i; score = rank; }
	}
	return best;
}

/* Town's arrows belong to exposed corners. Match the panel and its
 * four sides, ignoring the diagonal past a step and the colours behind
 * a straight rim. A missing diagonal alone still leaves a centre. */
#define PAD_SIDES 0xBA
static int frame(const TilePanels *p, unsigned pads) {
	for (int i = 0; i < p->n; ++i) {
		const TilePanel *t = &p->panel[i];
		if (!t->rare && (t->shape & PAD_SIDES) == (pads & PAD_SIDES)) return i;
	}
	return -1;
}

bool panels_inset(const TilePanels *p, unsigned pads, unsigned centres, const uint16_t *on, uint16_t *index) {
	if ((pads & PAD_SIDES) != PAD_SIDES || (centres & 0x10) || !(centres & 0xAA)) {
		int i = frame(p, pads);
		if (i < 0) return false;
		for (int j = 0; j < PANEL_TILES; ++j) index[j] = (uint16_t)i;
		return true;
	}
	unsigned filled = 0;
	for (int phase = 0; phase < 64; ++phase) {
		int slot = p->slot[phase];
		if (slot < 0) continue;
		if (slot >= PANEL_TILES) return false;
		int i = inward(p, phase, centres, on[slot]);
		if (i < 0) return false;
		index[slot] = (uint16_t)i;
		filled |= 1u << slot;
	}
	return filled == 0xFFFF;
}

void panels_mark(const TileGrid *g, int tx, int ty, uint8_t *mark) {
	int phase, A, B, a, b;
	tile_class(g, tx, ty, &phase, &A, &B);
	/* (a panel's tiles lie within four tiles of each other) */
	for (int y = ty - 4; y <= ty + 4; ++y)
		for (int x = tx - 8; x <= tx + 8; ++x) {
			if (x < 0 || y < 0 || x >= g->tw || y >= g->th) continue;
			tile_class(g, x, y, &phase, &a, &b);
			if (a == A && b == B) mark[(size_t)y * g->tw + x] = 1;
		}
}

/* An area's tiles learned from its original maps (tiles.c): the shapes its
 * floor's tiles take, its patches and their period, its variety. */
#include "tiles_learn.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "circuit.h"
#include "panels.h"
#include "tiles_art.h"
#include "tiles_parts.h"

static void learn_variety(TileBook *out);

/* A foreground pixel already has the right palette index in the
 * combined picture. Reuse the mask so no extra map-sized image lives
 * beside the source on handhelds. Restore it before mirroring. */
void tl_plane_begin(const AreaSrc *a, AreaSrc *view) {
	*view = *a;
	view->layers = 1;
	view->tile[1] = NULL;
	view->idx = a->idx0;
	if (!a->level) return;
	size_t n = (size_t)a->tw * a->th * 64;
	for (size_t i = 0; i < n; ++i) if (a->front[i]) a->front[i] = a->idx[i];
	view->idx = view->idx0 = a->front;
	view->tile[0] = a->tile[1];
}

void tl_plane_end(const AreaSrc *a) {
	if (!a->level) return;
	size_t n = (size_t)a->tw * a->th * 64;
	for (size_t i = 0; i < n; ++i) a->front[i] = !!a->front[i];
}

/* pixels over a floor's upper edge a wall on it may stand (a panel's tile
 * the pixel test turned down for them is its own: panels.h) */
#define WALL_BAND 8

static void src_close(Src *s) {
	free(s->state);
	free(s->drawn);
	free(s->skipped);
}

/* A view of the area's original map, its panels measured as they are
 * asked after: `s` with its area and styles set; false where there is no
 * memory for it */
static bool src_open(Src *s) {
	s->state = malloc(SPAN * SPAN);
	s->drawn = malloc(SPAN * SPAN);
	s->skipped = malloc(SPAN * SPAN);
	if (!s->state || !s->drawn || !s->skipped) {
		src_close(s);
		return false;
	}
	memset(s->state, -1, SPAN * SPAN);
	memset(s->drawn, -1, SPAN * SPAN);
	memset(s->skipped, -1, SPAN * SPAN);
	return true;
}

/* The second ring distinguishes parallel branches from an isolated
 * path. A panel of a different colour still belongs to the floor. */
static uint32_t outline(const Src *src, int A, int B) {
	uint32_t shape = TILE_OUTLINE;
	for (int k = 0; k < 25; ++k)
		if (tl_src_panel(src, A + k % 5 - 2, B + k / 5 - 2)) shape |= 1u << k;
	return shape;
}

/* The panels' neighbourhoods, as legal.c asks after them (every ring of
 * walls inside the floor a hole: what the tiles are learned from leaves the
 * floors a layer keeps as they were), sorted, each once, and kept at the
 * size they hold (an area kept eight books of a whole map's tiles each,
 * 30 MB for the Undernet's, and a New 3DS ran out of memory entering it). */
static void learn_shapes(const Src *src, uint8_t *pads, TileBook *out) {
	Src walled = { src->a, src->styles, src->walk_styles, src->skip_styles, src->joint_hues, src->bg_in_map, NULL, NULL, false, NULL };
	bool own = src->inner_walls && src_open(&walled);
	uint8_t *walled_pads = own ? tl_find_pads(&walled) : pads;
	if (!own) walled = *src;
	out->nshapes = 0;
	bool branches = (src->styles & TILES_BRANCHES) == TILES_BRANCHES;
	out->shapes = walled_pads ? malloc((branches ? 2 : 1) * SPAN * SPAN * sizeof *out->shapes) : NULL;   /* (none: memory ran out) */
	const int8_t *st = tl_src_panels(&walled);
	for (int j = 1; out->shapes && walled_pads && j < SPAN - 1; ++j) {
		/* (the 3 x 3 panels round (i, j), bit k as TILE_SHAPE's: a column on, theirs move a bit down) */
		unsigned oa = 0, ob = 0, other = 0;
		for (int i = -1; i < SPAN - 1; ++i) {
			oa = oa >> 1 & 0xDB;
			ob = ob >> 1 & 0xDB;
			other = other >> 1 & 0xDB;
			for (int k = 0; k < 3; ++k) {
				int is = st[(j + k - 1) * SPAN + i + 1];
				oa |= (is == TILE_A ? 4u : 0u) << 3 * k;
				ob |= (is == TILE_B ? 4u : 0u) << 3 * k;
				other |= (is == OTHER ? 4u : 0u) << 3 * k;
			}
			if (i < 1) continue;
			if (branches && ((oa | ob) & 0x10)) out->shapes[out->nshapes++] = outline(&walled, i - SPAN / 2, j - SPAN / 2);
			if (other || !(oa | ob)) continue;
			out->shapes[out->nshapes++] = TILE_SHAPE(oa, ob, walled_pads[j * SPAN + i]);
		}
	}
	if (own) {
		src_close(&walled);
		free(walled_pads);
	}
	if (!out->shapes) return;
	qsort(out->shapes, (size_t)out->nshapes, sizeof *out->shapes, tl_cmp_u32);
	int ns = 0;
	for (int i = 0; i < out->nshapes; ++i)
		if (!ns || out->shapes[ns - 1] != out->shapes[i]) out->shapes[ns++] = out->shapes[i];
	out->nshapes = ns;
	uint32_t *shapes = realloc(out->shapes, ((size_t)ns + 1) * sizeof *out->shapes);
	if (shapes) out->shapes = shapes;
}

/* Each class's first pair: its pairs lie together, the most common first
 * (in place: pairs dropped leave no more classes). */
void tl_index_classes(TileBook *b) {
	b->ncls = 0;
	for (int i = 0; i < b->n; ++i)
		if (!i || b->cand[i].key != b->cand[i - 1].key) b->cls[b->ncls++] = (TileClass){ b->cand[i].key, i };
}

/* Most source tiles repeat. Sort their positions and the two masks
 * needed to read the pair again, then keep pixels only for distinct
 * pairs. The order here is the same as tl_cmp_cand. */
typedef struct {
	uint32_t key;
	uint16_t e0, e1, tx, ty;
	uint8_t pad;
	uint64_t must, never;
} Sample;

static int sample_order(const void *a, const void *b) {
	const Sample *x = a, *y = b;
	if (x->key != y->key) return x->key < y->key ? -1 : 1;
	if (x->e0 != y->e0) return x->e0 < y->e0 ? -1 : 1;
	if (x->e1 != y->e1) return x->e1 < y->e1 ? -1 : 1;
	return x->pad - y->pad;
}

/* A repeated image in different classes needs only one copy. Check
 * the complete picture so collisions never change what the pick sees. */
#define PIXEL_BUCKETS 512
static uint16_t *keep_pixels(TileBook *out, TilePixels **table, const uint16_t *px) {
	unsigned h = 0;
	for (int k = 0; k < 64; ++k) h = h * 31 + px[k];
	TilePixels **bucket = &table[h % PIXEL_BUCKETS];
	for (TilePixels *p = *bucket; p; p = p->same_hash)
		if (!memcmp(p->px, px, sizeof p->px)) return p->px;
	TilePixels *p = malloc(sizeof *p);
	if (!p) return NULL;
	memcpy(p->px, px, sizeof p->px);
	p->next = out->pixels;
	p->same_hash = *bucket;
	out->pixels = *bucket = p;
	return p->px;
}

/* One entry per pair, counted, the most common first. */
static void keep_cands(const AreaSrc *a, const TileStyle *style, Sample *c, size_t n, TileBook *out) {
	TilePixels *table[PIXEL_BUCKETS] = { 0 };
	qsort(c, n, sizeof *c, sample_order);
	int nu = 0;
	for (size_t i = 0; i < n; ++i) nu += !i || sample_order(&c[i - 1], &c[i]);
	out->cand = malloc(((size_t)nu + 1) * sizeof *out->cand);
	if (!out->cand) { free(c); return; }
	for (size_t i = 0; i < n;) {
		const Sample *s = &c[i];
		size_t j = i + 1;
		while (j < n && !sample_order(s, &c[j])) ++j;
		uint16_t px[64];
		TileCand *t = &out->cand[out->n++];
		t->px = px;
		tl_read_tile(a, style, s->tx, s->ty, s->must, s->never, t);
		t->px = keep_pixels(out, table, px);
		if (!t->px) { out->n = 0; free(c); return; }
		t->key = s->key;
		t->pad = s->pad;
		t->other = 0;
		t->count = (uint32_t)(j - i);
		tiles_sides(t->px, t->mask, t->side);
		i = j;
	}
	free(c);
	qsort(out->cand, (size_t)nu, sizeof *out->cand, tl_cmp_count);
	int ncls = 0;
	for (int i = 0; i < nu; ++i) ncls += !i || out->cand[i].key != out->cand[i - 1].key;
	out->cls = malloc(((size_t)ncls + 1) * sizeof *out->cls);
	if (!out->cls) out->n = 0;   /* (a book of nothing) */
	tl_index_classes(out);
}

/* ---- the floor's middle, by its period ---- */

#define PATCH_MAX 6        /* panels a period spans at most, per axis */
#define PATCH_SHARE 95     /* % of the middle's tiles a period must explain */
#define PATCH_MIN 24       /* tiles of the middle a book needs for one */

typedef struct { int A, B, phase, cand; } PatchSample;

int tl_mod_of(int v, int m) { int r = v % m; return r < 0 ? r + m : r; }

/* The share (in % of `n`) of the samples the period (pa, pb) explains: per
 * panel of the period and phase, its most common pair's; that pair in
 * `best` (pa * pb * 64 entries, -1 none). */
static int patch_fit(const PatchSample *s, int n, int pa, int pb, int16_t *best) {
	int cells = pa * pb * 64;
	static int16_t cand[PATCH_MAX * PATCH_MAX * 64][4];
	static uint16_t cnt[PATCH_MAX * PATCH_MAX * 64][4];
	for (int i = 0; i < cells; ++i) for (int k = 0; k < 4; ++k) { cand[i][k] = -1; cnt[i][k] = 0; }
	for (int i = 0; i < n; ++i) {
		int at = (tl_mod_of(s[i].B, pb) * pa + tl_mod_of(s[i].A, pa)) * 64 + s[i].phase, k = 0;
		while (k < 4 && cand[at][k] >= 0 && cand[at][k] != s[i].cand) ++k;
		if (k == 4) continue;
		cand[at][k] = (int16_t)s[i].cand;
		++cnt[at][k];
	}
	int took = 0;
	for (int i = 0; i < cells; ++i) {
		int m = 0;
		for (int k = 1; k < 4; ++k) if (cnt[i][k] > cnt[i][m]) m = k;
		best[i] = cnt[i][m] ? cand[i][m] : -1;
		took += cnt[i][m];
	}
	return n ? took * 100 / n : 0;
}

#define STRETCH_MAX 8   /* panels of the largest stretch kept, per axis */
#define STRETCH_MIN 3

/* The largest rectangle of the middle's panels (up to STRETCH_MAX a side,
 * every tile of them seen) as the patch, its tiles as the original lays
 * them. */
/* The largest rectangle (STRETCH_MIN to STRETCH_MAX panels a side) of the
 * w x h panels whose tiles are all seen (tiles[k] == full): its corner and
 * size in r (a, b, w, h), its area returned (0 none). */
static int largest_whole(const uint8_t *tiles, int w, int h, int full, int r[4]) {
	int best = 0;
	for (int b = 0; b < h; ++b)
		for (int a = 0; a < w; ++a)
			for (int rh = STRETCH_MIN; rh <= STRETCH_MAX && b + rh <= h; ++rh)
				for (int rw = STRETCH_MIN; rw <= STRETCH_MAX && a + rw <= w; ++rw) {
					if (rw * rh <= best) continue;
					bool whole = true;
					for (int k = 0; k < rw * rh && whole; ++k) whole = tiles[(b + k / rw) * w + a + k % rw] == full;
					if (whole) { best = rw * rh; r[0] = a; r[1] = b; r[2] = rw; r[3] = rh; }
				}
	return best;
}

static void patch_stretch(const PatchSample *s, int n, TileBook *out) {
	int A0 = INT_MAX, B0 = INT_MAX, A1 = INT_MIN, B1 = INT_MIN;
	for (int i = 0; i < n; ++i) {
		A0 = s[i].A < A0 ? s[i].A : A0;
		A1 = s[i].A > A1 ? s[i].A : A1;
		B0 = s[i].B < B0 ? s[i].B : B0;
		B1 = s[i].B > B1 ? s[i].B : B1;
	}
	if (n < PATCH_MIN || A1 - A0 + 1 < STRETCH_MIN || B1 - B0 + 1 < STRETCH_MIN || A1 - A0 >= SPAN || B1 - B0 >= SPAN) return;
	int w = A1 - A0 + 1, h = B1 - B0 + 1, full = 0, r[4] = { 0 };
	/* per panel: its tiles' pairs by phase (-1 none) and how many it has */
	int16_t *at = malloc((size_t)w * h * 64 * sizeof *at);
	uint8_t *tiles = calloc((size_t)w * h, 1);
	if (at && tiles) {
		for (int i = 0; i < w * h * 64; ++i) at[i] = -1;
		for (int i = 0; i < n; ++i) {
			int k = (s[i].B - B0) * w + s[i].A - A0;
			tiles[k] += at[k * 64 + s[i].phase] < 0;
			at[k * 64 + s[i].phase] = (int16_t)s[i].cand;
		}
		/* (a panel of the middle has as many tiles as the most of them) */
		for (int k = 0; k < w * h; ++k) full = tiles[k] > full ? tiles[k] : full;
		if (largest_whole(tiles, w, h, full, r)) out->patch = malloc((size_t)r[2] * r[3] * 64 * sizeof *out->patch);
	}
	/* (the patch's panel (i, j) lies where A mod its width is i: the stretch's own) */
	for (int k = 0; out->patch && k < r[2] * r[3]; ++k) {
		int A = A0 + r[0] + k % r[2], B = B0 + r[1] + k / r[2];
		memcpy(&out->patch[(tl_mod_of(B, r[3]) * r[2] + tl_mod_of(A, r[2])) * 64], &at[((B - B0) * w + A - A0) * 64], 64 * sizeof *out->patch);
	}
	if (out->patch) { out->pa = r[2]; out->pb = r[3]; }
	free(at);
	free(tiles);
}

/* The platform floor's middle (panels with platform floor all round, not
 * pads, nor beside a skipped panel): its tiles' pairs and the smallest
 * period that lays them as the original does. */
/* Whether panel (A, B) of the source lies in its platform floor's middle:
 * platform floor all round, not a pad, nor beside a skipped panel. */
static bool src_middle(const Src *src, const uint8_t *pads, int A, int B) {
	if (A < -SPAN / 2 || B < -SPAN / 2 || A >= SPAN / 2 || B >= SPAN / 2 || pads[(B + SPAN / 2) * SPAN + A + SPAN / 2]) return false;
	for (int k = 0; k < 9; ++k)
		if (tl_src_panel(src, A + k % 3 - 1, B + k / 3 - 1) != TILE_A || tl_skipped(src, A + k % 3 - 1, B + k / 3 - 1)) return false;
	return true;
}

/* The pair learned for source tile i in the middle's class at `phase`, -1 none. */
static int middle_pair(const AreaSrc *a, const TileBook *out, size_t i, int phase) {
	uint32_t key = KEY(phase, 0x1FF, 0);
	for (int j = tl_first_class(out, key); j < out->ncls && out->cls[j].key == key; ++j) {
		int end = j + 1 < out->ncls ? out->cls[j + 1].first : out->n;
		for (int c = out->cls[j].first; c < end; ++c) {
			const TileCand *t = &out->cand[c];
			if (t->e0 == a->tile[0][i] && !t->pad && (!t->e1 || (a->layers > 1 && t->e1 == a->tile[1][i]))) return c;
		}
	}
	return -1;
}

/* The smallest period that explains PATCH_SHARE of the samples, as the
 * patch; false none. */
static bool patch_period(const PatchSample *s, int n, TileBook *out) {
	static int16_t best[PATCH_MAX * PATCH_MAX * 64];
	for (int area = 1; n >= PATCH_MIN && area <= PATCH_MAX * PATCH_MAX; ++area)
		for (int pa = 1; pa <= PATCH_MAX; ++pa) {
			int pb = area / pa;
			if (area % pa || pb > PATCH_MAX || patch_fit(s, n, pa, pb, best) < PATCH_SHARE) continue;
			out->patch = malloc((size_t)pa * pb * 64 * sizeof *out->patch);
			if (!out->patch) return false;
			memcpy(out->patch, best, (size_t)pa * pb * 64 * sizeof *best);
			out->pa = pa;
			out->pb = pb;
			return true;
		}
	return false;
}

static void learn_patch(const AreaSrc *a, const Src *src, const TileGrid *g, const uint8_t *pads, TileBook *out) {
	PatchSample *s = malloc(((size_t)a->tw * a->th + 1) * sizeof *s);
	if (!s) return;
	int n = 0;
	for (int ty = 0; ty < a->th; ++ty)
		for (int tx = 0; tx < a->tw; ++tx) {
			int phase, A, B;
			tile_class(g, tx, ty, &phase, &A, &B);
			int c = src_middle(src, pads, A, B) ? middle_pair(a, out, (size_t)ty * a->tw + tx, phase) : -1;
			if (c >= 0) s[n++] = (PatchSample){ A, B, phase, c };
		}
	/* none: its largest stretch, laid whole (Mr. Weather Comp's solar panels,
	 * whose lights cross the tiles' edges at random: each tile taking a
	 * look of its own cut them, the plain one alone left bands); and with
	 * none of those, its looks scattered */
	if (!patch_period(s, n, out)) patch_stretch(s, n, out);
	if (!out->patch) learn_variety(out);
	free(s);
}

/* Whether two pairs draw the same along the tile's edges. */
static bool same_edges(const TileCand *a, const TileCand *b) {
	if (a->e1 != b->e1) return false;
	for (int i = 0; i < 64; ++i) {
		int x = i % 8, y = i / 8;
		if (x && y && x < 7 && y < 7) continue;
		bool da = a->mask >> i & 1, db = b->mask >> i & 1;
		if (da != db || (da && a->px[i] != b->px[i])) return false;
	}
	return true;
}

/* The platform floor's middle where it has no period (patch): per phase,
 * its pairs keeping to the plain one's edges, and how often each is seen. */
static void learn_variety(TileBook *out) {
	int cap = out->n + 1, nv = 0;
	out->vary = malloc((size_t)cap * sizeof *out->vary);
	out->vary_weight = malloc((size_t)cap * sizeof *out->vary_weight);
	if (!out->vary || !out->vary_weight) { free(out->vary); free(out->vary_weight); out->vary = NULL; out->vary_weight = NULL; return; }
	for (int phase = 0; phase < 64; ++phase) {
		out->vary_first[phase] = nv;
		uint32_t key = KEY(phase, 0x1FF, 0);
		int j = tl_first_class(out, key);
		if (j >= out->ncls || out->cls[j].key != key) continue;
		int end = j + 1 < out->ncls ? out->cls[j + 1].first : out->n;
		const TileCand *plain = NULL;
		uint32_t all = 0, held = 0;   /* (the looks besides the plain one: seen, and held) */
		for (int c = out->cls[j].first; c < end; ++c) {
			const TileCand *t = &out->cand[c];
			if (t->pad) continue;
			if (!plain) { plain = t; out->vary[nv] = *t; out->vary_weight[nv++] = t->count; continue; }
			all += t->count;
			if (!same_edges(t, plain)) continue;
			held += t->count;
			out->vary[nv] = *t;
			out->vary_weight[nv++] = t->count;
		}
		/* the kept looks as often as all of them are seen: those reaching
		 * a tile's edge (a light across two tiles) would be cut here */
		for (int i = out->vary_first[phase] + 1; held && i < nv; ++i)
			out->vary_weight[i] = (uint32_t)((uint64_t)out->vary_weight[i] * all / held);
	}
	out->vary_first[64] = nv;
	TileCand *tiles = realloc(out->vary, ((size_t)nv + 1) * sizeof *tiles);
	uint32_t *weights = realloc(out->vary_weight, ((size_t)nv + 1) * sizeof *weights);
	if (tiles) out->vary = tiles;
	if (weights) out->vary_weight = weights;
}

/* What learning a map's tiles holds as it goes over them. */
typedef struct { int16_t A, B; bool known; uint32_t floors; } Around;
typedef struct {
	const AreaSrc *a;
	const Src *src;
	const TileGrid *g;
	const uint8_t *pads;
	const TileStyle *style;
	PanelsLearn *whole;   /* its panels learned too (TILES_WHOLE), or NULL */
	Around *around;       /* floors_around's: 32 x 32 by the panel's last bits */
} Learning;

/* The platform and walkway floors round panel (A, B), as TILE_SHAPE's
 * bits; AROUND_MIXED where floor of another kind, or floor whose tiles are
 * not learned, lies among them. */
#define AROUND_MIXED 1u
static uint32_t around_now(const Src *src, int A, int B) {
	unsigned oa = 0, ob = 0;
	bool mixed = false;
	for (int k = 0; k < 9; ++k) {
		int st = tl_src_panel(src, A + k % 3 - 1, B + k / 3 - 1);
		if (st == OTHER || tl_skipped(src, A + k % 3 - 1, B + k / 3 - 1)) mixed = true;
		if (st == TILE_A) oa |= 1u << k;
		if (st == TILE_B) ob |= 1u << k;
	}
	return TILE_SHAPE(oa, ob, false) | (mixed ? AROUND_MIXED : 0);
}

/* ... kept by the panel: a panel has sixteen tiles, and a row of them goes
 * through its panels one after another */
static uint32_t floors_around(Learning *L, int A, int B) {
	Around *m = &L->around[((unsigned)A & 31) << 5 | ((unsigned)B & 31)];
	if (!m->known || m->A != A || m->B != B) *m = (Around){ (int16_t)A, (int16_t)B, true, around_now(L->src, A, B) };
	return m->floors;
}

/* A tile that is no pair of the floor's, left to its panel, which may keep
 * it yet: a wall over a floor's upper edge is the panel's to draw, and so
 * is the floor's own art wherever it lies; on a map that lends its pads
 * alone, nothing but that art (the rest is its roads' and hubs'). */
static void to_panel(const Learning *L, PanelSpot at, int tx, int ty, uint64_t must, uint64_t never) {
	panels_loose(L->whole, at, tx, ty, must, never & ~tl_above_floor(L->g, tx, ty, tl_src_floor, L->src, WALL_BAND));
	panels_own(L->whole, tl_art_of(L->src, L->g, tx, ty), L->src->styles & TILES_PADS_ALONE);
}

/* A raised glass edge can cross another floor. Where the rear alone
 * failed, prefer the glass on its own if it covers the required pixels. */
static uint64_t glass_mask(const AreaSrc *a, int tx, int ty) {
	uint64_t mask = 0;
	for (int i = 0; i < 64; ++i)
		if (a->front[(size_t)(ty * 8 + i / 8) * a->tw * 8 + tx * 8 + i % 8]) mask |= 1ull << i;
	return mask;
}

/* Start with the rear alone. An ornament, bridge or second floor in
 * front of it belongs to that object. Sky can also supply a glass edge
 * by itself. Otherwise try both together (the Judge Tree draws its
 * panels' middles on the second), except on maps that store scenery there. */
bool tl_read_tile(const AreaSrc *a, const TileStyle *style, int tx, int ty, uint64_t must, uint64_t never, TileCand *t) {
	size_t i = (size_t)ty * a->tw + tx;
	t->e0 = a->tile[0][i];
	t->e1 = 0;
	t->mask = tl_drawn(a, true, tx, ty, t->px);
	if (tl_misses(t->mask, must, never) <= SLACK) return true;
	if (a->layers < 2 || style->background) return false;
	t->mask = tl_drawn(a, false, tx, ty, t->px);
	if (style->glass_edges && a->level && a->front) {
		uint64_t front = glass_mask(a, tx, ty);
		if (front && tl_misses(front, must, never) <= SLACK) {
			t->e0 = a->tile[1][i];
			t->mask = front;
			for (int bit = 0; bit < 64; ++bit) if (!(front >> bit & 1)) t->px[bit] = 0;
			return true;
		}
	}
	t->e1 = a->tile[1][i];
	return tl_misses(t->mask, must, never) <= SLACK;
}

/* Tile (tx, ty) of the map: its sample in *sample where it is one of the floor's
 * (true); and for the map's panels, the tile or what its panel lacks. */
static bool learn_tile(Learning *L, int tx, int ty, Sample *sample) {
	uint16_t px[64];
	TileCand tile = { .px = px }, *t = &tile;
	const AreaSrc *a = L->a;
	int phase, A, B;
	tile_class(L->g, tx, ty, &phase, &A, &B);
	uint32_t floors = floors_around(L, A, B);
	unsigned oa = floors >> 10 & 0x1FF, ob = floors >> 1 & 0x1FF;
	bool mixed = floors & AROUND_MIXED, off_floor = !((oa | ob) & 0x10);
	if (!(oa | ob) || (mixed && !L->whole)) return false;
	/* (an arrow lane's panel: its art an arrow's, no pair of the floor's and
	 * no panel to lend; a walkway drawn from it showed an arrow where
	 * nothing carries MegaMan. The panels beside it keep it as the floor it
	 * is: BN5's Undernet joins its rooms to its walkways by such panels, and
	 * read as floor of another kind they took the rooms' open rims along) */
	if (area_src_arrow_at(a, a->ex + 16 + 32 * A, a->ey + 16 + 32 * B)) {
		if (L->whole) panels_bad(L->whole, A, B);
		return false;
	}
	PanelSpot at = { A, B, phase, false };
	/* (a map that lends its pads alone: a tile of theirs draws their own art
	 * and no more, or is none of theirs) */
	bool only = L->src->styles & TILES_PADS_ALONE && L->src->art;
	uint64_t must, never, deep;
	tl_expect(&(TileSpot){ L->g, tx, ty, tl_src_floor, L->src, TILE_A }, &must, &never, &deep);
	/* (off the floor, filler the map hides under what it sets over it: no
	 * tile of the floor's, nor of its panel's) */
	bool filler = off_floor && tl_filler(L->src, L->g, tx, ty, !oa && ob);
	/* (floor of another kind in or beside its panel: no pair of the floor's,
	 * but its panel may lend the tile yet, in part) */
	if (mixed) {
		if (tl_src_panel(L->src, A, B) == OTHER || tl_skipped(L->src, A, B)) panels_bad(L->whole, A, B);
		else if (filler) panels_lacks(L->whole, A, B);
		else to_panel(L, at, tx, ty, must, never);
		return false;
	}
	if (filler) { panels_lacks(L->whole, A, B); return false; }
	/* Keep the original inset at the wire in the class used by
	 * voids.c. A pick on its own still has to pass the layer's pixel test. */
	if (circuit_socket(a, tx, ty)) must = never = 0;
	if (!tl_read_tile(a, L->style, tx, ty, must, never, t) ||
		(only && tl_popcount64(t->mask & ~tl_art_of(L->src, L->g, tx, ty)) > SLACK)) {
		to_panel(L, at, tx, ty, must, never);
		return false;
	}
	*sample = (Sample){ KEY(phase, oa, ob), t->e0, t->e1, (uint16_t)tx, (uint16_t)ty, tl_pad_look(L->src, L->pads, A, B), must, never };
	/* (nothing on the first layer: the second may draw the panel's there) */
	if (L->whole && !t->mask) to_panel(L, at, tx, ty, must, never);
	else panels_tile(L->whole, at, t->e0, t->e1, t->mask, t->px);
	return true;
}

/* A boardwalk seen in isolation has different colours where it
 * crosses the ground. Keep the original shapes for the legalizer. */
static void layout_shapes(const AreaSrc *layout, const Src *src, TileBook *out) {
	Src raw = *src;
	raw.a = layout;
	if (!src_open(&raw)) return;
	uint8_t *pads = tl_find_pads(&raw);
	raw.pads = pads;
	if (pads) {
		memset(raw.skipped, -1, SPAN * SPAN);
		learn_shapes(&raw, pads, out);
	}
	free(pads);
	src_close(&raw);
}

void tiles_learn(const AreaSrc *a, const AreaSrc *layout, const TileStyle *style, TileBook *out) {
	memset(out, 0, sizeof *out);
	uint32_t styles = style->styles;
	Src src = { a, styles, style->walk, style->skip, style->joints, style->background, NULL, NULL, styles & TILES_INNER_WALLS, NULL };
	if (a != layout) layout_shapes(layout, &src, out);
	if (!src_open(&src)) return;   /* (a book of nothing) */
	uint8_t *pads = tl_find_pads(&src);
	if (!pads) { src_close(&src); return; }   /* (a book of nothing) */
	src.pads = pads;
	memset(src.skipped, -1, SPAN * SPAN);   /* (asked without the pads before: asked again) */
	TileGrid g = { a->tw, a->th, a->ex, a->ey, 0, 0, 0, false };
	tl_calibrate(a, &src, &g);
	out->undernet = g.undernet;
	out->dv = g.dv;
	out->face = g.face;
	out->hang = g.hang;
	size_t n = 0;
	Around *around = calloc(32 * 32, sizeof *around);
	Learning L = { a, &src, &g, pads, style, NULL, around };
	tiles_keep_begin(false);
	/* (the floor's own art, for its panels' borders; from its pads' colours
	 * alone where it lends only them) */
	uint8_t *seeds = styles & TILES_PADS_ALONE ? tl_pad_colours(&src, &g) : NULL;
	uint64_t *art = (styles & TILES_WHOLE) || seeds ? tl_own_art(&src, &g, seeds) : NULL;
	free(seeds);
	src.art = art;
	Sample *c = around ? malloc(((size_t)a->tw * a->th + 1) * sizeof *c) : NULL;
	if (!c) { tiles_keep_end(); src_close(&src); free(pads); free(art); free(around); return; }
	if (styles & TILES_WHOLE) L.whole = panels_begin();
	for (int ty = 0; ty < a->th; ++ty)
		for (int tx = 0; tx < a->tw; ++tx) n += learn_tile(&L, tx, ty, &c[n]);
	tiles_keep_end();
	free(around);
	free(art);
	src.art = NULL;
	if (a == layout) learn_shapes(&src, pads, out);
	keep_cands(a, style, c, n, out);
	tl_find_plain(out);
	learn_patch(a, &src, &g, pads, out);
	for (int i = 0; i < out->n; ++i) out->joins += KEY_A(out->cand[i].key) && KEY_B(out->cand[i].key);
	panels_end(L.whole, &src, pads, out);
	src_close(&src);
	free(pads);
}

_Static_assert(TILES_SRC_SPAN == SPAN, "the panels a map's reading spans");

uint8_t *tiles_src_panels(const AreaSrc *a, uint32_t styles, uint16_t walk_styles, uint16_t skip_styles, uint16_t joint_hues, bool bg_in_map) {
	Src src = { a, styles, walk_styles, skip_styles, joint_hues, bg_in_map, NULL, NULL, styles & TILES_INNER_WALLS, NULL };
	uint8_t *out = calloc((size_t)SPAN * SPAN, 1);
	if (!out || !src_open(&src)) { free(out); return NULL; }
	uint8_t *pads = tl_find_pads(&src);
	for (int i = 0; i < SPAN * SPAN; ++i) {
		int st = tl_src_panel(&src, i % SPAN - SPAN / 2, i / SPAN - SPAN / 2);
		out[i] = (uint8_t)(st | (st && pads && pads[i] ? TILE_PAD : 0));
	}
	free(pads);
	src_close(&src);
	return out;
}

void tiles_src_text(const AreaSrc *a, uint32_t styles, uint16_t walk_styles, uint16_t skip_styles, uint16_t joint_hues, bool bg_in_map, FILE *f) {
	Src src = { a, styles, walk_styles, skip_styles, joint_hues, bg_in_map, NULL, NULL, styles & TILES_INNER_WALLS, NULL };
	if (!src_open(&src)) return;
	uint8_t *pads = tl_find_pads(&src);
	if (!pads) { src_close(&src); return; }
	int H = SPAN / 2, a0 = H, a1 = -H, b0 = H, b1 = -H;
	for (int B = -H; B < H; ++B)
		for (int A = -H; A < H; ++A)
			if (tl_src_panel(&src, A, B)) {
				if (A < a0) a0 = A;
				if (A > a1) a1 = A;
				if (B < b0) b0 = B;
				if (B > b1) b1 = B;
			}
	/* rows down the grid's y (world -X), columns along its x (world +Y), as
	 * a generated layer's */
	for (int A = a1; A >= a0; --A) {
		for (int B = b0; B <= b1; ++B) {
			int st = tl_src_panel(&src, A, B);
			/* Match netmap_last_cells: in an area without a separate pad
			 * look the platform keeps its floor material (#1151). */
			bool pad = !(styles & TILES_NO_PAD_LOOK) && pads[(B + H) * SPAN + A + H];
			/* (floor of another style by its hue bucket: 0-9, X, Y, G grey) */
			int X = a->ex + 16 + 32 * A, Y = a->ey + 16 + 32 * B, hue = st == OTHER ? tl_style_at(a, area_px(a->tw, X, Y), area_py(a->th, X, Y)) : 0;
			fputc(st == TILE_A ? (pad ? 'P' : 'a') : st == TILE_B ? (pad ? 'Q' : 'b') : st == OTHER ? "0123456789XYG"[hue] : '.', f);
		}
		fputc('\n', f);
	}
	/* (to lay the panels' grid over its picture) */
	fprintf(f, "(rows from A %d down, columns from B %d; the grid's origin %d, %d)\n", a1, b0, a->ex, a->ey);
	src_close(&src);
	free(pads);
}

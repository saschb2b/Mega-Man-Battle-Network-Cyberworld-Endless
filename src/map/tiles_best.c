/* The best pair for a tile of a generated map (tiles_pick.c): each pair of
 * its phase weighed by how near the panels it was seen among are to the
 * tile's, what it shows of them, the pixel test (tiles_look.c), its middle
 * and how it meets the tiles beside it.
 *
 * All but the last is one and the same for every tile among the same
 * panels, a quarter of a map's picks at most, so the nearest pairs that fit
 * there are kept (Ranked) and a pick only asks those few how they meet its
 * neighbours. Weighing them all, some thousand a tile, was half of the time
 * a layer's tiles take on a PSP (docs/devtools/profiling.md). */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tiles_parts.h"

/* ---- how near two neighbourhoods are ---- */

/* How different two neighbourhoods are around a tile at `phase`: floor
 * against no floor counts most at the centre and the sides nearest the
 * tile, then the nearest corner; the other material half as much, except
 * at the centre, which should keep its own. */
/* The panel straight above on screen (A + 1, B - 1): where side faces are
 * taller than half a panel, its face hangs over this one's top. */
#define ABOVE_BIT (1u << 2)
#define TALL_FACE 16

/* Whether the middle panel lies in a 2 x 2 block of the panels of `m`. */
static bool in_block(unsigned m) {
	return (m & 0x1B) == 0x1B || (m & 0x36) == 0x36 || (m & 0xD8) == 0xD8 || (m & 0x1B0) == 0x1B0;
}

/* The panels' weights at `phase`: 4 the centre and the two nearest sides
 * (and with `tall` faces the one above), 2 the nearest corner, 1 the rest;
 * a set of them weighed by two lookups, of its bits 0-4 and 5-8, each
 * phase's made once (a tile's pick weighs a thousand pairs' neighbourhoods,
 * and weighing them panel by panel was half of making a layer) */
static const uint8_t *weights(int phase, bool tall) {
	static uint8_t w[2][64][48];
	static uint64_t made[2];
	uint8_t *t = w[tall][phase];
	if (made[tall] >> phase & 1) return t;
	made[tall] |= 1ull << phase;
	unsigned near = tl_nearest(phase, false), corner = tl_nearest(phase, true) & ~near;
	if (tall) near |= ABOVE_BIT;
	for (unsigned i = 0; i < 48; ++i) {
		unsigned bits = i < 32 ? i : (i - 32) << 5;
		int sum = 0;
		for (int k = 0; k < 9; ++k)
			if (bits >> k & 1) sum += near >> k & 1 ? 4 : corner >> k & 1 ? 2 : 1;
		t[i] = (uint8_t)sum;
	}
	return t;
}

/* How far panels (a, b) are from those of class `key`: floor against none
 * counts twice its panel's weight, the other material its weight, but 6 at
 * the centre. No nearer than told where it is past `most` (of the hundreds
 * of classes a tile's pick meets, most). */
static inline int distance(const uint8_t *w, unsigned a, unsigned b, uint32_t key, int most) {
	unsigned floor = a | b, x = (floor ^ (key >> 9 | key)) & 0x1FF;
	int d = 2 * (w[x & 31] + w[32 + (x >> 5)]);
	if (d > most) return d;
	unsigned m = floor & ~x & (a ^ key >> 9) & 0x1FF;
	return d + w[m & 0x0F] + w[32 + (m >> 5)] + (m & 0x10 ? 6 : 0);
}

/* ---- a pair's middle against the plain floor's ---- */

/* The hue bucket (0-11, 12 grey) of a BGR555 colour. */
static int hue_calc(uint16_t c) {
	int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
	int mx = r > g ? (r > b ? r : b) : (g > b ? g : b), mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
	if (!mx || (mx - mn) * 4 <= mx) return 12;
	float d = (float)(mx - mn), h = mx == r ? (g - b) / d : mx == g ? 2 + (b - r) / d : 4 + (r - g) / d;
	h /= 6;
	if (h < 0) h += 1;
	int k = (int)(h * 12);
	return k > 11 ? 11 : k;
}

/* (every colour's hue worked out once: its division, per pixel of every
 * pair unplain compares, was a tenth of making a layer) */
static int hue_of(uint16_t c) {
	static uint8_t hue[1 << 15];
	static bool made;
	if (!made) {
		for (int i = 0; i < 1 << 15; ++i) hue[i] = (uint8_t)hue_calc((uint16_t)i);
		made = true;
	}
	return hue[c & 0x7FFF];
}

/* How many of the pixels in `deep` pair `c` draws otherwise than plain look
 * `p`: its pattern, in its colours or another shade of their hues (the
 * Green HP draws its walkways a shade darker than its platforms, in tiles
 * of their own), each colour of its one of the pair's own and no two the
 * same. Counted no further than one past `most`. */
static int unlike(const TileCand *p, const TileCand *c, uint64_t deep, int most) {
	uint16_t from[16], to[16];
	int n = 0, pairs = 0;
	uint32_t last = UINT32_MAX;   /* (no colour's) */
	bool alike = false;
	for (int half = 0; half < 64; half += 32) {
		int i = half;
		for (uint32_t left = (uint32_t)(deep >> half); left; left >>= 1, ++i) {
			if (!(left & 1)) continue;
			uint16_t a = p->px[i], t = c->px[i];
			uint32_t both = (uint32_t)a << 16 | t;
			/* (two colours found alike once stay so, and two that were not) */
			if (both != last) {
				int j = 0;
				while (j < pairs && from[j] != a && to[j] != t) ++j;
				if (j < pairs) alike = from[j] == a && to[j] == t;
				else {
					alike = pairs < 16 && (a == t || hue_of(a) == hue_of(t));
					if (alike) { from[pairs] = a; to[pairs++] = t; }
				}
				last = both;
			}
			if (!alike && ++n > most) return n;
		}
	}
	return n;
}

/* Pixels well inside material m's floor where `c` looks like none of its
 * plain looks */
static int unplain(const TileBook *b, int m, int phase, const TileCand *c, uint64_t deep) {
	int n = b->nplain[m][phase], best = deep && n ? 64 : 0;
	for (int k = 0; k < n && best; ++k) best = unlike(&b->cand[b->plain[m][phase][k]], c, deep, best - 1);
	return best;
}

/* ... whether no more than `most` do */
static bool plain_enough(const TileBook *b, int m, int phase, const TileCand *c, uint64_t deep, int most) {
	int n = deep ? b->nplain[m][phase] : 0;
	for (int k = 0; k < n; ++k)
		if (unlike(&b->cand[b->plain[m][phase][k]], c, deep, most) <= most) return true;
	return !n;
}

/* ---- what a tile shows of its panels ---- */

/* The panel under map pixel (px, py) at z 0, as bit k of the 3x3 around
 * (A, B); -1 beyond them. */
static int panel_k(const TileGrid *g, int px, int py, int A, int B) {
	int dA, dB;
	tl_pixel_panel(g, px, py, &dA, &dB);
	dA -= A;
	dB -= B;
	return dA < -1 || dA > 1 || dB < -1 || dB > 1 ? -1 : dA + 1 + 3 * (dB + 1);
}

/* Per pixel of a tile, the panels straight up from it (bit k of the 3x3
 * around the tile's own, 0xFF beyond them) and whether it would show each
 * one's top, its side face or what hangs under that. */
#define COL_MAX 4
typedef struct { uint8_t n, open, k[COL_MAX], part[COL_MAX]; } PixCol;

/* A tile's pixels by their columns: pixels whose columns go up through the
 * same panels show alike (comparing pairs' pictures pixel by pixel was a
 * quarter of a map's pick). */
typedef struct { int n; PixCol col[64]; uint8_t count[64]; } Columns;

/* (the same for every tile of a phase on a lattice: kept per phase) */
static const Columns *columns(const TileGrid *g, int tx, int ty) {
	static Columns cache[64];
	static uint64_t have;
	static struct { int lie, dv, face, hang; } of;
	int lie = tl_lie(g);
	if (lie != of.lie || g->dv != of.dv || g->face != of.face || g->hang != of.hang) {
		of.lie = lie;
		of.dv = g->dv;
		of.face = g->face;
		of.hang = g->hang;
		have = 0;
	}
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	Columns *cs = &cache[phase];
	if (have >> phase & 1) return cs;
	have |= 1ull << phase;
	cs->n = 0;
	for (int i = 0; i < 64; ++i) {
		PixCol c = { 0 };
		int last = -2;
		for (int d = 0; d <= g->face + g->hang; ++d) {
			int k = panel_k(g, tx * 8 + i % 8, ty * 8 + i / 8 - d, A, B);
			if (k == last) continue;
			if (c.n == COL_MAX) { c.open = 1; break; }
			last = k;
			c.k[c.n] = k < 0 ? 0xFF : (uint8_t)k;
			c.part[c.n++] = d == 0 ? 0 : d <= g->face ? 1 : 2;
			if (k < 0) break;
		}
		int j = 0;
		while (j < cs->n && memcmp(&cs->col[j], &c, sizeof c)) ++j;
		if (j == cs->n) { cs->col[j] = c; cs->count[j] = 0; ++cs->n; }
		++cs->count[j];
	}
	return cs;
}

/* The panels a tile actually sees. A column stops at the first floor:
 * its top or face hides everything behind it. Keep the centre as well
 * so the tile still belongs to the right material. */
unsigned tl_visible(const TileGrid *g, int tx, int ty, unsigned occupied) {
	const Columns *cs = columns(g, tx, ty);
	unsigned seen = 0x10;
	for (int i = 0; i < cs->n; ++i) {
		const PixCol *col = &cs->col[i];
		for (int j = 0; j < col->n && col->k[j] != 0xFF; ++j) {
			unsigned bit = 1u << col->k[j];
			seen |= bit;
			if (occupied & bit) break;
		}
	}
	return seen;
}

/* What a pixel shows of floors (a, b): 0 nothing, else which panel, whether
 * its top or its side face, and its material; 0xFF what does not tell
 * (beyond the 3x3, or under a face, where legs hang alike). */
static uint8_t col_code(const PixCol *c, unsigned a, unsigned b) {
	for (int j = 0; j < c->n; ++j) {
		if (c->k[j] == 0xFF) return 0xFF;
		if (!((a | b) >> c->k[j] & 1)) continue;
		return c->part[j] == 2 ? 0xFF : (uint8_t)(1 + (c->k[j] << 2 | (c->part[j] == 1) << 1 | (b >> c->k[j] & 1)));
	}
	return c->open ? 0xFF : 0;
}

/* The pixels where floors (a, b) show otherwise than `mine` (what the
 * tile's own show, per column). */
static int picture_diff(const Columns *cs, const uint8_t mine[64], unsigned a, unsigned b) {
	int n = 0;
	for (int j = 0; j < cs->n; ++j) {
		if (mine[j] == 0xFF) continue;
		uint8_t t = col_code(&cs->col[j], a, b);
		if (t != 0xFF && t != mine[j]) n += cs->count[j];
	}
	return n;
}

/* How far pair c was seen from (oa, ob), off by n pixels of the tile's
 * picture (TILE_EXACT ... TILE_OFF_NEAR). */
#define OFF_EDGE_PX 3
static int off_by(unsigned oa, unsigned ob, const TileCand *c, int n) {
	if (KEY_A(c->key) == oa && KEY_B(c->key) == ob) return TILE_EXACT;
	return !n ? TILE_OFF_FAR : n <= OFF_EDGE_PX ? TILE_OFF_EDGE : TILE_OFF_NEAR;
}


/* ---- a tile to pick for ---- */

/* what a pixel of a tile showing other floors than its own costs, beside
 * the neighbourhood's distance */
#define PICTURE_COST 1
/* what a pair in colours the area's own map never shows on its floors
 * costs outside the walkway floor's fields, where its other maps' surfaces
 * came along (TILES_MORE_COLOURS: Seaside's yellow panels) */
#define OTHER_COST 16
/* A walled slot's floor can look like a very deep edge in one of
 * Mr. Weather Comp's maps. Keep the host's rim depth all the way
 * around an open gap, as for raised views over ground. */
static bool map_depth(const TileGrid *g, const TileBook *b) {
	return g->gaps_apart || b->face > FACE_TALL;
}

typedef struct {
	const TileBook *books;
	int nbooks;
	const TileGrid *g;
	int tx, ty, phase, cm;   /* cm: the centre panel's material */
	unsigned oa, ob;
	bool pad, single;
	bool field;              /* the walkway floor in a 2 x 2 block with its panel: a field of it (not a pad, which is its own island) */
	TileLook look;
	/* what only weighing its pairs needs (want_all) */
	uint64_t deep;
	int allowed;             /* pixels of its middle that may look unplain */
	const Columns *cols;
	uint8_t mine[64];        /* what each of its columns shows of its own floors */
} Want;

/* Book k's faces and legs as the tile is tested by them: its own map's (a
 * walkway's may be thinner than a platform's), but the floor where this map
 * draws it, since a tile from a map measured to draw it higher would step
 * out of the edge beside it; and a raised view's, which reach down to the
 * ground, as this map's (its floor lies on the ground here) */
static void faces_of(const Want *w, int k, int *face, int *hang) {
	bool map = map_depth(w->g, &w->books[k]);
	*face = map ? w->g->face : w->books[k].face;
	*hang = map ? w->g->hang : w->books[k].hang;
}

static void want(Want *w, TileFloor floor, const void *ctx) {
	int reach = 0, A, B;
	for (int k = 0; k < w->nbooks; ++k) {
		int face, hang, r;
		faces_of(w, k, &face, &hang);
		r = tl_reach_of(face, hang);
		if (r > reach) reach = r;
	}
	w->cm = w->ob & 0x10 ? TILE_B : TILE_A;
	tl_look_at(&w->look, &(TileSpot){ w->g, w->tx, w->ty, floor, ctx, w->cm }, reach);
	unsigned pads = 0;
	tile_class(w->g, w->tx, w->ty, &w->phase, &A, &B);
	for (int k = 0; k < 9; ++k)
		if (floor(A + k % 3 - 1, B + k / 3 - 1, ctx) & TILE_PAD) pads |= 1u << k;
	w->field = in_block(w->ob & ~pads);
	w->cols = NULL;
}

static void want_all(Want *w) {
	if (w->cols) return;
	int face, hang;
	uint64_t must, never;
	w->deep = 0;
	if (w->nbooks) {
		faces_of(w, 0, &face, &hang);
		tl_look_for(&w->look, face, hang, w->g->face, &must, &never);
		w->deep = w->look.deep;
	}
	w->allowed = tl_popcount64(w->deep) / 8;
	w->cols = columns(w->g, w->tx, w->ty);
	for (int j = 0; j < w->cols->n; ++j) w->mine[j] = col_code(&w->cols->col[j], w->oa, w->ob);
}

/* Whether pair c may be set there at all (a mirror image's empty entry is
 * tile 0 flipped) */
static bool allowed_pair(const Want *w, const TileCand *c) {
	return !(w->single && c->e1) && !(w->g->single && (c->e0 & 0x3FF) && (c->e1 & 0x3FF));
}

/* ... and what it costs beside its class's distance: a pad in the pads'
 * look and other floor not; the area's own colours */
static int look_cost(const Want *w, const TileCand *c) {
	return (c->pad != w->pad ? PAD_LOOK : 0) + (c->other && !w->field ? OTHER_COST : 0);
}

/* The answers through a map's pick, its passes' as well: a pair and the
 * tile's deep pixels decide them, and a map's tiles share them */
#define MEMO_SIZE (LEAN_SMALL_TABLES ? 1 << 12 : 1 << 16)
#define MEMO_PROBES 8
typedef struct { const TileCand *pair; uint64_t deep; int what, value; } PlainMemo;
static PlainMemo *plain_memo;

/* An answer's place, its pair NULL where it is still to be found; NULL
 * where it is not kept */
static PlainMemo *plain_kept(const TileCand *c, uint64_t deep, int what) {
	if (!plain_memo) return NULL;
	uint32_t h = (uint32_t)(uintptr_t)c * 0x9E3779B1u ^ (uint32_t)deep * 0x85EBCA77u ^ (uint32_t)(deep >> 32) * 0xC2B2AE3Du ^ (uint32_t)what;
	h ^= h >> 15;
	for (uint32_t i = 0; i < MEMO_PROBES; ++i) {
		PlainMemo *e = &plain_memo[(h + i) & (MEMO_SIZE - 1)];
		if (!e->pair || (e->pair == c && e->deep == deep && e->what == what)) return e;
	}
	return NULL;
}

/* How many of its middle's pixels look unplain (a pad's middle is not the
 * usual floor: it has its own look; nor is a rimmed floor's edge). With
 * `fits`, only whether more than are allowed do. */
static int unplain_there(const Want *w, const TileBook *b, const TileCand *c, bool fits) {
	if (w->pad || !w->deep || (w->g->rimmed && (w->oa | w->ob) != 0x1FF)) return 0;
	int m = w->cm - 1;
	PlainMemo *e = plain_kept(c, w->deep, m << 1 | fits);
	if (e && e->pair) return e->value;
	int value = !fits ? unplain(b, m, w->phase, c, w->deep) : plain_enough(b, m, w->phase, c, w->deep, w->allowed) ? 0 : w->allowed + 1;
	if (e) *e = (PlainMemo){ c, w->deep, m << 1 | fits, value };
	return value;
}

/* ---- the pairs that fit, nearest first ---- */

/* A pair as it fits a tile: its book, its distance (its neighbours aside)
 * and the pixels where it shows other floors than the tile's */
typedef struct { const TileCand *pair; int book, d, pic; } Fit;

/* Every class of a map's books, phase after phase, those with floor on the
 * same panels together (a book with tall faces apart, its weights being
 * others): how far that floor is from a tile's is asked once for all of
 * them, and most are passed so. Made at a map's first pick. */
typedef struct { uint32_t first : 22, floor : 9, tall : 1; } Floors;
static struct {
	Floors *group;   /* (one past the last: where its classes end) */
	uint32_t *cls;   /* a class_ref each */
	int at[65];      /* a phase's first group */
} known;

static inline uint32_t class_ref(int book, int cls, uint32_t key) { return (uint32_t)book << 25 | KEY_A(key) << 16 | (uint32_t)cls; }
static inline int ref_book(uint32_t ref) { return (int)(ref >> 25); }
static inline unsigned ref_a(uint32_t ref) { return ref >> 16 & 0x1FF; }
static inline int ref_class(uint32_t ref) { return (int)(ref & 0xFFFF); }

static void known_free(void) {
	free(known.group);
	free(known.cls);
	known.group = NULL;
	known.cls = NULL;
}

/* (a phase's classes counted by their floor, then set in its order: with
 * `count` only how many groups that makes) */
static int known_phase(const TileBook *books, int nbooks, int phase, bool count, int groups, uint32_t *put) {
	uint32_t n[1 << 10] = { 0 };
	int made = 0;
	for (int set = 0; set < (count ? 1 : 2); ++set) {
		for (int k = 0; k < nbooks; ++k) {
			const TileBook *b = &books[k];
			unsigned tall = (b->face > TALL_FACE) << 9;
			for (int j = tl_first_class(b, KEY(phase, 0, 0)); j < b->ncls && KEY_PHASE(b->cls[j].key) == phase; ++j) {
				uint32_t *of = &n[tall | KEY_A(b->cls[j].key) | KEY_B(b->cls[j].key)];
				if (set) known.cls[(*of)++] = class_ref(k, j, b->cls[j].key);
				else if (!(*of)++) ++made;
			}
		}
		if (count || set) continue;
		for (unsigned f = 0; f < 1 << 10; ++f) {
			if (!n[f]) continue;
			known.group[groups++] = (Floors){ .first = *put, .floor = f & 0x1FF, .tall = f >> 9 };
			*put += n[f];
			n[f] = *put - n[f];
		}
	}
	return made;
}

static bool known_make(const TileBook *books, int nbooks) {
	int groups = 0;
	uint32_t n = 0;
	for (int k = 0; k < nbooks; ++k) n += (uint32_t)books[k].ncls;
	for (int p = 0; p < 64; ++p) {
		known.at[p] = groups;
		groups += known_phase(books, nbooks, p, true, 0, NULL);
	}
	known.at[64] = groups;
	known.group = malloc(((size_t)groups + 1) * sizeof *known.group);
	known.cls = malloc(((size_t)n + 1) * sizeof *known.cls);
	if (!known.group || !known.cls) { known_free(); return false; }
	n = 0;
	for (int p = 0; p < 64; ++p) known_phase(books, nbooks, p, false, known.at[p], &n);
	known.group[groups].first = n & 0x3FFFFF;
	return true;
}

/* The pairs that fit a tile, as they are asked for: from distance `from` on
 * and no further than `most`, which `take`, handed each, gives anew */
typedef struct {
	const Want *w;
	struct { uint64_t must, never; } test[TILE_BOOKS_MOST];   /* by book */
	int from, most;
	bool all;   /* none was passed over for `most` */
	int (*take)(void *ctx, const Fit *f);
	void *ctx;
} Asking;

/* A class at distance `far`: its pairs that fit */
static void ask_class(Asking *q, uint32_t ref, int far) {
	const Want *w = q->w;
	int k = ref_book(ref), j = ref_class(ref), pic = -1;
	const TileBook *b = &w->books[k];
	uint32_t key = b->cls[j].key;
	for (int i = b->cls[j].first, end = j + 1 < b->ncls ? b->cls[j + 1].first : b->n; i < end; ++i) {
		const TileCand *c = &b->cand[i];
		if (tl_misses(c->mask, q->test[k].must, q->test[k].never) > SLACK || !allowed_pair(w, c)) continue;
		if (pic < 0) pic = PICTURE_COST * picture_diff(w->cols, w->mine, KEY_A(key), KEY_B(key));
		int d = far + look_cost(w, c) + pic;
		if (d < q->from) continue;
		if (d > q->most) { q->all = false; continue; }
		if (unplain_there(w, b, c, true) <= w->allowed) q->most = q->take(q->ctx, &(Fit){ c, k, d, pic / PICTURE_COST });
	}
}

/* Classes to ask at a distance still ahead, chained by it; one there is no
 * room for is asked at once */
#define FAR 63
#define LATER 512
_Static_assert(2 * (4 * 4 + 2 + 4 * 1) <= FAR, "the furthest two neighbourhoods are apart (weights)");
typedef struct { int n; uint16_t first[FAR + 1], next[LATER + 1]; uint32_t ref[LATER + 1]; } Later;

/* A group's classes, its floor `far` from the tile's: the other material on
 * a panel both have floor on comes on top (distance) */
static void ask_floor(Asking *q, const Floors *f, const uint8_t *weight, int far, Later *later) {
	unsigned both = (q->w->oa | q->w->ob) & f->floor;
	for (uint32_t i = f->first; i < f[1].first; ++i) {
		uint32_t ref = known.cls[i];
		unsigned m = both & (q->w->oa ^ ref_a(ref));
		int d = far + (m ? weight[m & 0x0F] + weight[32 + (m >> 5)] + (m & 0x10 ? 6 : 0) : 0);
		if (d > q->most) q->all = false;
		else if (d == far || later->n == LATER) ask_class(q, ref, d);
		else {
			later->ref[++later->n] = ref;
			later->next[later->n] = later->first[d];
			later->first[d] = (uint16_t)later->n;
		}
	}
}

/* Every pair that fits the tile (its pixels and its middle), from distance
 * `from` on, handed to `take`, which returns the distance past which it
 * wants none, in no order but that the nearest neighbourhoods come first.
 * False where one was passed over for that. */
static bool fitting(Want *w, int from, int most, int (*take)(void *ctx, const Fit *f), void *ctx) {
	static Later later;
	static uint16_t next[(1 << 10) + 1];   /* the groups at one distance, from first[] on (0 a chain's end) */
	uint16_t first[FAR + 1] = { 0 };
	Asking q = { .w = w, .from = from, .most = most, .all = true, .take = take, .ctx = ctx };
	want_all(w);
	for (int k = 0, kface = 0, khang = 0; k < w->nbooks; ++k) {
		int face, hang;
		faces_of(w, k, &face, &hang);
		/* (outlines beside its faces as deep as this map's) */
		if (k && face == kface && hang == khang) q.test[k] = q.test[k - 1];
		else tl_look_for(&w->look, face, hang, w->g->face, &q.test[k].must, &q.test[k].never);
		kface = face; khang = hang;
	}
	const uint8_t *weight[2] = { weights(w->phase, false), weights(w->phase, true) };
	const Floors *group = &known.group[known.at[w->phase]];
	unsigned floor = w->oa | w->ob;
	for (int i = 0, n = known.at[w->phase + 1] - known.at[w->phase]; i < n; ++i) {
		const uint8_t *t = weight[group[i].tall];
		unsigned x = floor ^ group[i].floor;
		int d = 2 * (t[x & 31] + t[32 + (x >> 5)]);
		if (d > most) { q.all = false; continue; }
		next[i + 1] = first[d];
		first[d] = (uint16_t)(i + 1);
	}
	later.n = 0;
	memset(later.first, 0, sizeof later.first);
	for (int d = 0; d <= FAR; ++d) {
		if (d > q.most) { q.all &= !first[d] && !later.first[d]; continue; }
		for (int i = first[d]; i; i = next[i]) ask_floor(&q, &group[i - 1], weight[group[i - 1].tall], d, &later);
		for (int i = later.first[d]; i; i = later.next[i])
			if (d <= q.most) ask_class(&q, later.ref[i], d);
			else q.all = false;
	}
	return q.all;
}

/* A tile's nearest pairs as they are kept, by all that tells it from
 * another: its phase and the panels it looks at (TileLook), those round it
 * and how it is to be drawn. */
#define NEAREST 16
#define RANKS (LEAN_SMALL_TABLES ? 1 << 10 : 1 << 12)
#define FARTHEST 255
typedef struct {
	uint64_t panels;
	uint32_t round;
	uint16_t n;
	bool all;                 /* no other fits */
	uint32_t near[NEAREST];   /* nearest first: distance, pixels shown otherwise, book, pair */
} Ranked;
static Ranked *ranks;

/* (a Fit in a word, the nearer the smaller) */
#define RANK_PIC 7
_Static_assert(OFF_EDGE_PX < RANK_PIC, "the pixels shown otherwise in three bits");
_Static_assert(TILE_BOOKS_MOST <= 32, "an area's books in five bits, a class's too");
static uint32_t rank_of(const TileBook *books, const Fit *f) {
	return (uint32_t)f->d << 24 | (uint32_t)(f->pic < RANK_PIC ? f->pic : RANK_PIC) << 21 | (uint32_t)f->book << 16 | (uint32_t)(f->pair - books[f->book].cand);
}
static Fit ranked_fit(const TileBook *books, uint32_t r) {
	int book = r >> 16 & 31;
	return (Fit){ &books[book].cand[r & 0xFFFF], book, (int)(r >> 24), (int)(r >> 21 & 7) };
}

typedef struct { const TileBook *books; Ranked *r; } Ranking;

static int rank_take(void *ctx, const Fit *f) {
	const Ranking *to = ctx;
	Ranked *r = to->r;
	uint32_t v = rank_of(to->books, f);
	int i = r->n;
	if (i < NEAREST) r->n++;
	else { --i; r->all = false; }   /* (the furthest falls out) */
	for (; i && r->near[i - 1] > v; --i) r->near[i] = r->near[i - 1];
	r->near[i] = v;
	return r->n < NEAREST ? FARTHEST : (int)(r->near[NEAREST - 1] >> 24) - 1;
}

/* The tile's ranking, made where it is not kept yet; NULL where none is. */
static const Ranked *ranked(Want *w) {
	if (!ranks || !w->look.view || !(known.group || known_make(w->books, w->nbooks))) return NULL;
	uint64_t panels = w->look.id | w->look.panels;
	uint32_t round = 1u << 31 | (uint32_t)w->single << 20 | (uint32_t)w->field << 19 | (uint32_t)w->pad << 18 | w->ob << 9 | w->oa;
	uint32_t h = (uint32_t)(panels >> 32) * 0x9E3779B1u ^ (uint32_t)panels * 0x85EBCA77u ^ round * 0xC2B2AE3Du;
	h = (h ^ h >> 15) & (RANKS - 1);
	Ranked *r = &ranks[h], *beside = &ranks[h ^ 1];
	if (r->round == round && r->panels == panels) return r;
	if (beside->round == round && beside->panels == panels) return beside;
	if (r->round && !beside->round) r = beside;
	*r = (Ranked){ .panels = panels, .round = round, .all = true };
	if (!fitting(w, 0, FARTHEST, rank_take, &(Ranking){ w->books, r })) r->all = false;
	return r;
}

/* ---- how they meet the tiles beside the tile ---- */

typedef struct { const TileSeams *seams; const TileNeighbours *n; Fit best; } Meets;

/* (ties go to the first book with the class, the area's own map before its
 * others, so a floor keeps one look; there to the commoner pair, the first
 * of those) */
static bool before(const Fit *a, const Fit *b) {
	if (!b->pair || a->d != b->d) return !b->pair || a->d < b->d;
	if (a->book != b->book) return a->book < b->book;
	return a->pair->count != b->pair->count ? a->pair->count > b->pair->count : a->pair < b->pair;
}

static int meet(void *ctx, const Fit *f) {
	Meets *m = ctx;
	Fit here = *f;
	/* a neighbour it never meets in the originals: a seam */
	if (m->seams) here.d += tiles_trouble(m->seams, tl_look_of(f->pair), f->pair->mask, f->pair->side, m->n);
	if (before(&here, &m->best)) m->best = here;
	return m->best.d;
}

/* The pair that fits the tile best: out of its ranking, and only where the
 * last of that would still do out of the pairs past it too. False where none
 * does, or where the best shows other floors than the tile's (weigh_all). */
static bool pick_ranked(Want *w, const TileSeams *seams, const TileNeighbours *n, Fit *best) {
	const Ranked *r = ranked(w);
	if (!r) return false;
	Meets m = { seams, n, { 0 } };
	int most = INT_MAX, past = r->n == NEAREST ? (int)(r->near[NEAREST - 1] >> 24) : FARTHEST + 1;
	for (int i = 0; i < r->n && (int)(r->near[i] >> 24) <= most; ++i) {
		Fit f = ranked_fit(w->books, r->near[i]);
		most = meet(&m, &f);
	}
	if (!r->all && most >= past) fitting(w, past, most, meet, &m);
	*best = m.best;
	return best->pair && best->pic <= OFF_EDGE_PX;
}

/* ---- every pair weighed ---- */

/* (measuring) Why a tile's pick is drawn off: how far the pairs showing
 * what it shows got (TILE_WHY_...). */
static int why_off(Want *w) {
	int why = TILE_WHY_UNSEEN;
	uint64_t must = 0, never = 0;
	for (int k = 0; k < w->nbooks; ++k) {
		const TileBook *b = &w->books[k];
		int face, hang;
		faces_of(w, k, &face, &hang);
		tl_look_for(&w->look, face, hang, w->g->face, &must, &never);
		for (int i = tl_first_of(b, KEY(w->phase, 0, 0)); i < b->n && KEY_PHASE(b->cand[i].key) == w->phase; ++i) {
			const TileCand *t = &b->cand[i];
			if (!allowed_pair(w, t) || picture_diff(w->cols, w->mine, KEY_A(t->key), KEY_B(t->key)) > OFF_EDGE_PX) continue;
			int got = TILE_WHY_PIXELS;
			if (tl_misses(t->mask, must, never) <= SLACK) got = unplain_there(w, b, t, true) <= w->allowed ? TILE_WHY_RANKED : TILE_WHY_PLAIN;
			if (got > why) why = got;
		}
	}
	return why;
}

/* Whether a candidate before/after picture_diff can still beat fit, shows or any */
static inline bool beat_any(int m, int d, int fit_d, int any_score) {
	return (m <= SLACK && d <= fit_d) || m + 4 * d < any_score;
}

static inline bool can_win(int m, int d, int pic, int fit_d, int shows_d, int any_score) {
	return (m <= SLACK && (d <= fit_d || (pic <= OFF_EDGE_PX && d < shows_d))) || m + 4 * d < any_score;
}

/* What weighing them has come to: the best that fits, the nearest showing
 * what the tile shows, however its middle looks (a join's own tile, a bridge
 * plugging into the Graveyard's slabs, lightens the slab around it), and
 * the least bad of all */
typedef struct {
	const TileSeams *seams;
	const TileNeighbours *n;
	uint64_t must, never;   /* the book's pixel test */
	const TileCand *fit, *shows, *any;
	int fit_d, fit_k, fit_p, shows_d, shows_p, any_score, any_p;
} Weighing;

/* Class j of book k, `far` off. Its pairs share that distance, which each
 * only adds to, and what they show otherwise. */
static void weigh_class(Want *w, Weighing *g, int k, int j, int far) {
	const TileBook *b = &w->books[k];
	const uint32_t key = b->cls[j].key;
	int pic = -1, end = j + 1 < b->ncls ? b->cls[j + 1].first : b->n;
	for (int i = b->cls[j].first; i < end; ++i) {
		const TileCand *c = &b->cand[i];
		if (!allowed_pair(w, c)) continue;
		int d = far + look_cost(w, c), m = tl_misses(c->mask, g->must, g->never);
		/* (what follows only adds: a pair that cannot win is left) */
		if (!beat_any(m, d, g->fit_d, g->any_score)) continue;
		if (pic < 0) pic = picture_diff(w->cols, w->mine, KEY_A(key), KEY_B(key));
		d += PICTURE_COST * pic;
		if (!can_win(m, d, pic, g->fit_d, g->shows_d, g->any_score)) continue;
		int u = unplain_there(w, b, c, false);
		if (g->seams) d += tiles_trouble(g->seams, tl_look_of(c), c->mask, c->side, g->n);
		if (tiles_measure && tl_tile_debug(w->g, w->tx, w->ty))
			fprintf(stderr, "tile %d,%d phase %d ours a %03x b %03x: book %d e0 %04x e1 %04x count %u pad %d other %d key a %03x b %03x: d %d (picture %d) misses %d unplain %d of %d\n",
				w->g->x0 + w->tx, w->g->y0 + w->ty, w->phase, w->oa, w->ob, k, c->e0, c->e1, c->count, c->pad, c->other, KEY_A(key), KEY_B(key), d, pic, m, u, w->allowed);
		/* (as before() has them; the other floor's edge coming along
		 * where only one is costs its pixels) */
		if (m <= SLACK && u <= w->allowed && (d < g->fit_d || (d == g->fit_d && k == g->fit_k && c->count > g->fit->count))) { g->fit = c; g->fit_d = d; g->fit_k = k; g->fit_p = pic; }
		if (m <= SLACK && pic <= OFF_EDGE_PX && d < g->shows_d) { g->shows = c; g->shows_d = d; g->shows_p = pic; }
		if (m + u + 4 * d < g->any_score) { g->any = c; g->any_score = m + u + 4 * d; g->any_p = pic; }
	}
}

/* The best pair where no ranking tells: the nearest neighbourhood seen
 * whose tile fits there and meets its neighbours as the originals do, most
 * common first, preferring those with the same floors on the panels nearest
 * the tile; failing that, the least bad. */
static const TileCand *weigh_all(Want *w, const TileSeams *seams, const TileNeighbours *n, int *dist, int *off) {
	Weighing g = { .seams = seams, .n = n, .fit_d = INT_MAX, .fit_k = -1, .shows_d = INT_MAX, .any_score = INT_MAX };
	want_all(w);
	for (int k = 0, kface = -1, khang = -1; k < w->nbooks; ++k) {
		const TileBook *b = &w->books[k];
		int face, hang;
		faces_of(w, k, &face, &hang);
		if (face != kface || hang != khang) tl_look_for(&w->look, face, hang, w->g->face, &g.must, &g.never);
		kface = face; khang = hang;
		const uint8_t *weight = weights(w->phase, b->face > TALL_FACE);
		for (int j = tl_first_class(b, KEY(w->phase, 0, 0)), past = tl_first_class(b, KEY(w->phase + 1, 0, 0)); j < past; ++j) {
			/* (a class too far to win is passed whole) */
			int far = distance(weight, w->oa, w->ob, b->cls[j].key, INT_MAX);
			if (far <= g.fit_d || 4 * far < g.any_score) weigh_class(w, &g, k, j, far);
		}
	}
	/* a tile showing other floors than its own is worse than one whose
	 * middle is not the plain floor's */
	if (g.fit && g.fit_p > OFF_EDGE_PX && g.shows) { g.fit = g.shows; g.fit_d = g.shows_d; g.fit_p = g.shows_p; }
	*dist = g.fit ? g.fit_d : -1;
	const TileCand *c = g.fit ? g.fit : g.any;
	*off = !tiles_measure ? TILE_EXACT : c ? off_by(w->oa, w->ob, c, g.fit ? g.fit_p : g.any_p) : TILE_OFF_NEAR;
	if (*off == TILE_OFF_NEAR) tiles_pick_why = why_off(w);
	return c;
}

const TileCand *tl_best(const TileAt *at, const TileSeams *seams, const TileShown *shown, int *dist, int *off) {
	Want w = { .books = at->books, .nbooks = at->nbooks, .g = at->g, .tx = at->tx, .ty = at->ty,
		.oa = shown->oa, .ob = shown->ob, .pad = shown->pad, .single = shown->single };
	want(&w, shown->floor, shown->ctx);
	Fit best;
	if ((tiles_measure && tl_tile_debug(w.g, w.tx, w.ty)) || !pick_ranked(&w, seams, at->n, &best)) return weigh_all(&w, seams, at->n, dist, off);
	*dist = best.d;
	*off = tiles_measure ? off_by(w.oa, w.ob, best.pair, best.pic) : TILE_EXACT;
	return best.pair;
}

void tl_best_begin(void) {
	plain_memo = calloc(MEMO_SIZE, sizeof *plain_memo);
	ranks = calloc(RANKS, sizeof *ranks);   /* (none: each tile's pairs weighed afresh) */
}

void tl_best_books(const TileBook *books, int nbooks, const TileGrid *g) {
	/* (all of the grid a tile's pairs are ranked by) */
	static struct { const TileBook *books; int nbooks, lie, dv, face, hang; bool gaps_apart, single, rimmed, undernet; } of;
	int lie = tl_lie(g);
	if (known.group && books == of.books && nbooks == of.nbooks && lie == of.lie && g->dv == of.dv && g->face == of.face && g->hang == of.hang &&
		g->gaps_apart == of.gaps_apart && g->single == of.single && g->rimmed == of.rimmed && g->undernet == of.undernet) return;
	of.books = books; of.nbooks = nbooks; of.lie = lie; of.dv = g->dv; of.face = g->face; of.hang = g->hang;
	of.gaps_apart = g->gaps_apart; of.single = g->single; of.rimmed = g->rimmed; of.undernet = g->undernet;
	known_free();
	if (ranks) memset(ranks, 0, RANKS * sizeof *ranks);
}

void tl_best_end(void) {
	free(plain_memo);
	free(ranks);
	known_free();
	plain_memo = NULL;
	ranks = NULL;
}

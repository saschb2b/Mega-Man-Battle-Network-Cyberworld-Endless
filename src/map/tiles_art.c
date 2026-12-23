/* A map's floor's own art and the floor each pixel of it belongs to
 * (tiles_art.h): what a border draws past its tile's line, kept with the
 * piece of floor it hangs on. */
#include "tiles_art.h"

#include <stdlib.h>
#include <string.h>

#include "netmap.h"

/* A panel as a pixel's byte: its place in a lattice of PIECES by PIECES
 * panels, from 1 (0: no art). Two panels PIECES apart share a number, and
 * no tile draws both. The codes past them are a pixel's while the art is
 * followed: one that joins the outline's next line, one open to it (off
 * the floor's tiles, or where they may draw), and floor of another kind. */
#define PIECES 15
enum { ART_NONE, ART_LINE = 252, ART_OPEN, ART_MAY, OTHERS };
_Static_assert(PIECES * PIECES < ART_LINE, "space for unclaimed pixels");

static int wrap(int v) { return (v % PIECES + PIECES) % PIECES; }
static uint8_t panel_code(int A, int B) { return (uint8_t)(1 + wrap(A) + PIECES * wrap(B)); }

/* Whether panel (A, B) is floor whose tiles are learned. */
static bool own_floor(const Src *src, int A, int B) {
	int st = tl_src_panel(src, A, B);
	return (st == TILE_A || st == TILE_B) && !tl_skipped(src, A, B);
}

/* The nine panels round (A, B), one after another by columns of A. From a
 * tile to the next they are mostly the same. */
typedef struct {
	int A, B;
	bool near, any;     /* floor whose tiles are learned among them; floor at all */
	uint8_t code[9];    /* 0 no floor, OTHERS another kind's, else panel_code */
	uint8_t place[9];   /* panel_code of each */
} Round;

static void round_at(const Src *src, int A, int B, Round *r) {
	if (r->A == A && r->B == B) return;
	*r = (Round){ .A = A, .B = B };
	for (int k = 0; k < 9; ++k) {
		int pa = A + k % 3 - 1, pb = B + k / 3 - 1;
		r->place[k] = panel_code(pa, pb);
		bool own = own_floor(src, pa, pb);
		r->code[k] = own ? r->place[k] : tl_src_panel(src, pa, pb) ? OTHERS : ART_NONE;
		r->near |= own;
		r->any |= r->code[k] != ART_NONE;
	}
}
#define ROUND_NONE { .A = INT32_MIN }

/* The panels round tile (tx, ty)'s, and where its first pixel lies among
 * them (tl_pixel_place; round_of a pixel's). A tile's pixels lie on no
 * others. False where the map draws nothing in the tile, or there is no
 * floor in or round its panel. */
static bool tile_round(const Src *src, const TileGrid *g, int tx, int ty, Round *r, int *a0, int *b0) {
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	round_at(src, A, B, r);
	if (!r->any) return false;
	const AreaSrc *a = src->a;
	size_t W = (size_t)a->tw * 8, at = (size_t)ty * 8 * W + (size_t)tx * 8;
	uint32_t drawn = 0;
	for (int y = 0; y < 8; ++y, at += W) {
		AreaEight back = area_src_eight(a->idx0 + at), all = area_src_eight(a->idx + at);
		drawn |= back.four[0] | back.four[1] | all.four[0] | all.four[1];
	}
	tl_pixel_place(g, tx * 8, ty * 8, a0, b0);
	*a0 -= 128 * (A - 1);
	*b0 -= 128 * (B - 1);
	return drawn;
}

/* ... the one its pixel at (a, b) lies on */
static inline uint8_t round_of(const Round *r, int a, int b) { return r->code[tl_floor_shift(b, 7) * 3 + tl_floor_shift(a, 7)]; }

/* A tile's mask of 64 pixels, its row y's eight */
static inline unsigned mask_row(uint64_t mask, int y) { return (uint32_t)(mask >> (y & 4) * 8) >> (y & 3) * 8 & 0xFF; }

/* The ink of the map's floor at a pixel, 0 where it draws none
 * (area_src_floor_px's) */
static inline uint8_t ink_at(const AreaSrc *a, size_t at) { return a->idx0[at] ? a->idx0[at] : a->idx[at]; }

/* (in at least one in SIDE_SHARE of the tiles the most common such colour
 * is in; counted by tiles, not pixels: a side's outline is a pixel or two
 * in every tile, a hub or a road set against a pad many pixels in a few) */
#define SIDE_SHARE 4
uint8_t *tl_pad_colours(const Src *src, const TileGrid *g) {
	const AreaSrc *a = src->a;
	size_t W = (size_t)a->tw * 8;
	uint16_t *n = calloc(TILE_COLOURS, 2 * sizeof *n), *last = n ? n + TILE_COLOURS : NULL;
	uint8_t *own = n ? calloc(TILE_COLOURS, 1) : NULL;
	if (!own) { free(n); return NULL; }
	Round r = ROUND_NONE;
	for (int ty = 0, tile = 1; ty < a->th; ++ty)
		for (int tx = 0, a0, b0; tx < a->tw; ++tx, ++tile) {
			if (!tile_round(src, g, tx, ty, &r, &a0, &b0) || !r.near) continue;
			uint64_t must, never, deep, deep_b;
			tl_expect(&(TileSpot){ g, tx, ty, tl_src_floor, src, TILE_B }, &must, &never, &deep_b);
			tl_expect(&(TileSpot){ g, tx, ty, tl_src_floor, src, TILE_A }, &must, &never, &deep);
			deep |= deep_b;
			for (int i = 0; i < 64; ++i) {
				int x = i % 8, y = i / 8;
				uint8_t ink = ink_at(a, (size_t)(ty * 8 + y) * W + (size_t)(tx * 8 + x));
				if (!ink) continue;
				uint16_t c = a->gba[ink];
				uint8_t code = round_of(&r, a0 + 2 * x - 4 * y, b0 + 2 * x + 4 * y);
				if (code && code != OTHERS && deep >> i & 1) own[c] = 1;
				/* (each colour once a tile: `last`, the tile it was last seen in) */
				if (code || !(must >> i & 1) || last[c] == (uint16_t)tile) continue;
				last[c] = (uint16_t)tile;
				++n[c];
			}
		}
	int most = 0;
	for (int i = 0; i < TILE_COLOURS; ++i) most = n[i] > most ? n[i] : most;
	for (int i = 0; i < TILE_COLOURS; ++i) own[i] = own[i] || (n[i] && n[i] * SIDE_SHARE >= most);
	free(n);
	return own;
}

/* A map's floor's own art, pixel by pixel, and the floor each pixel of it
 * belongs to. A border's art runs past the line a tile may draw up to (a
 * slab a tile wider than its floor, a wall over an upper edge, an outline
 * round a corner): judged alone, the tile that holds only the overhang is
 * turned down, and the border comes out cut at that tile's edge, a tooth at
 * every other tile. So the art is followed: from the pixels the floor's
 * tiles must draw (its tops and the faces under its edges) to every pixel
 * of the same colour beside one of its own, as far as tiles with the floor
 * in or round their panel reach, but not onto floor of another kind; then
 * what is drawn straight under it, and its outline. With `seeds`, a map's
 * pads' colours, the art is theirs alone: begun in those colours, and
 * followed into any of them.
 *
 * Each pixel the tiles must draw is its floor panel's, and each pixel that
 * joins takes the panel of the one it joined: so a map's art is told apart
 * by the piece of floor it hangs on, a platform's rim from the walkway's
 * that runs past it. A tile may draw the art of the floors in and round
 * its own panel wherever it lies (panels.h, panels_own), and no other's. */
typedef struct {
	const AreaSrc *a;
	const uint8_t *seeds;
	uint8_t *of;       /* each pixel's panel_code, or how it stands with the art */
	uint32_t *queue;   /* pixels (`packed`), room for all that were open, */
	uint8_t *run;      /* ... and a byte a column (art_under) */
	int W, H, open;
} Art;

/* A pixel in the queue: x, on which of its sides the pixel lies that it
 * joins the art from (left, right, up, down), and y */
static inline uint32_t packed(int x, int side, int y) { return (uint32_t)x | (uint32_t)side << 14 | (uint32_t)y << 16; }
static inline size_t place_of(const Art *t, uint32_t p) { return (size_t)(p >> 16) * (size_t)t->W + (p & 0x3FFF); }
static inline size_t beside(const Art *t, size_t i, int side) { return side < 2 ? i - 1 + 2 * (size_t)side : side == 2 ? i - (size_t)t->W : i + (size_t)t->W; }
static inline bool has_side(const Art *t, int x, int y, int side) {
	return side == 0 ? x > 0 : side == 1 ? x + 1 < t->W : side == 2 ? y > 0 : y + 1 < t->H;
}

static inline bool is_open(uint8_t code) { return code == ART_OPEN || code == ART_MAY; }
/* (the floor's art, or another kind's) */
static inline bool is_art(uint8_t code) { return code == OTHERS || (code && code < ART_LINE); }

/* Whether some of the four pixels from `of` on (at a word's place) are open,
 * or may be: the codes from ART_LINE on alone have their top six bits set */
static inline bool four_open(const uint8_t *of) {
	uint32_t four;
	memcpy(&four, __builtin_assume_aligned(of, 4), sizeof four);
	four = ~four & 0xFCFCFCFCu;
	return (four - 0x01010101u) & ~four & 0x80808080u;
}

/* The floor panel straight above a face's pixel (up >= 1, caller already
 * checked up == 0): as far up as the tallest slab stands (BN4's Town Area's
 * squares, 17 pixels where the map's walkways are 10). OTHERS if none. */
static uint8_t owner_above(const Src *src, const TileGrid *g, int x, int y) {
	for (int up = 1, pa, pb; up <= 2 * FACE_TALL && y - up >= 0; ++up) {
		tl_pixel_panel(g, x, y - up, &pa, &pb);
		if (own_floor(src, pa, pb)) return panel_code(pa, pb);
	}
	return OTHERS;
}

/* Where the art begins and how far it may go: the pixels the floor's tiles
 * must draw its own (with `seeds`, those in these colours), the others of
 * the tiles round the floor open to it; and floor of another kind begins
 * art of its own, which is none of the floor's (wherever it lies: it is
 * followed as the floor's own is, and what is nearer to it is its, not
 * ours). */
typedef struct { const Src *src; const TileGrid *g; Art *t; Round r; } Begin;

/* ... a tile's row of pixels, from (x0, y) on, whose first lies at (a, b) on
 * the lattice: `in` those the tile must draw, `off` those it must not */
static void begin_row(Begin *w, int x0, int y, int a, int b, unsigned in, unsigned off) {
	Art *t = w->t;
	size_t at = (size_t)y * (size_t)t->W + (size_t)x0;
	if (area_src_none(area_src_eight(t->a->idx + at)) && area_src_none(area_src_eight(t->a->idx0 + at))) return;
	for (int x = 0; x < 8; ++x) {
		uint8_t ink = ink_at(t->a, at + (size_t)x);
		if (!ink) continue;
		uint8_t code = round_of(&w->r, a + 2 * x, b + 2 * x);
		if (code != OTHERS) {
			if (!w->r.near) continue;
			if (!(in >> x & 1) || (t->seeds && !t->seeds[t->a->gba[ink]])) {
				code = off >> x & 1 ? ART_OPEN : ART_MAY;
				++t->open;
			} else if (!code) code = owner_above(w->src, w->g, x0 + x, y);
		}
		t->of[at + (size_t)x] = code;
	}
}

static void art_begin(const Src *src, const TileGrid *g, Art *t) {
	Begin w = { .src = src, .g = g, .t = t, .r = ROUND_NONE };
	for (int ty = 0; ty < t->a->th; ++ty)
		for (int tx = 0, a, b; tx < t->a->tw; ++tx) {
			if (!tile_round(src, g, tx, ty, &w.r, &a, &b)) continue;
			uint64_t must = 0, never = 0, deep;
			if (w.r.near) tl_expect(&(TileSpot){ g, tx, ty, tl_src_floor, src, TILE_A }, &must, &never, &deep);
			for (int y = 0; y < 8; ++y) begin_row(&w, tx * 8, ty * 8 + y, a - 4 * y, b + 4 * y, mask_row(must, y), mask_row(never, y));
		}
}

/* Whether open pixel i may join the art from its pixel `from`: in its own
 * colour, and with `seeds`, in any of those colours (an outline is another
 * colour than what it lines). Floor of another kind takes whatever is drawn
 * beside its art: nothing says which of its pixels its tiles must draw, so
 * its rim is not begun in its own colours as the floor's is, and would go
 * to the floor whose rim of the same colour it runs into (BN5's Oran Area:
 * a walkway's grey rim off a room's corner, laid as spikes on every room). */
static inline bool art_joins(const Art *t, size_t i, size_t from) {
	if (t->of[from] == OTHERS) return true;
	uint16_t c = t->a->gba[ink_at(t->a, i)];
	return (t->seeds && t->seeds[c]) || c == t->a->gba[ink_at(t->a, from)];
}

/* The first of open pixel (x, y)'s sides on which the art lies, with
 * `joins` art it may join; -1 none */
static int art_side(const Art *t, int x, int y, bool joins) {
	size_t i = (size_t)y * (size_t)t->W + (size_t)x;
	for (int side = 0; side < 4; ++side) {
		if (!has_side(t, x, y, side)) continue;
		size_t from = beside(t, i, side);
		if (is_art(t->of[from]) && (!joins || art_joins(t, i, from))) return side;
	}
	return -1;
}

/* The queue's pixels from `head` to `tail` join the art, each as the one on
 * its side did: all at once, those found among them told by none. */
static void art_join(const Art *t, int head, int tail) {
	for (; head < tail; ++head) {
		size_t i = place_of(t, t->queue[head]);
		t->of[i] = t->of[beside(t, i, (int)(t->queue[head] >> 14 & 3))];
	}
}

/* The art followed from the pixels it begins in: each open pixel beside one
 * of the art's that it may join (art_joins) joins it, nearest first, so a
 * pixel between two floors goes to the nearer one's art and not to the one
 * a sweep over the map comes from. (Swept there and back instead, a
 * walkway's rim running past a room came out the room's: BN5's Oran Area.) */
static void art_follow(const Art *t) {
	int tail = 0;
	for (int y = 0; y < t->H; ++y) {
		const uint8_t *of = t->of + (size_t)y * (size_t)t->W;
		for (int x = 0; x < t->W; ++x) {
			if (!(x & 3) && !four_open(of + x)) { x += 3; continue; }
			if (!is_open(of[x])) continue;
			int side = art_side(t, x, y, true);
			if (side >= 0) t->queue[tail++] = packed(x, side, y);
		}
	}
	art_join(t, 0, tail);
	for (int head = 0; head < tail; ++head) {
		uint32_t p = t->queue[head];
		int x = (int)(p & 0x3FFF), y = (int)(p >> 16);
		size_t from = place_of(t, p);
		for (int side = 0; side < 4; ++side) {
			if (!has_side(t, x, y, side)) continue;
			size_t i = beside(t, from, side);
			if (!is_open(t->of[i]) || !art_joins(t, i, from)) continue;
			t->of[i] = t->of[from];
			t->queue[tail++] = packed(x + (side == 1) - (side == 0), 0, y + (side == 3) - (side == 2));
		}
	}
}

/* What is drawn straight under the art joins it, whatever its colours: a
 * slab's shading under its rim, in bands a pixel thick that no colour of
 * their own joins across a step. As far down as a tile may draw there (a
 * face and what hangs under it), and past that line as many pixels as a
 * tile may draw beyond its floor's edge, no further (BN5's Undernet hangs
 * lava under its floors). A row at a time, `run` how far past the line each
 * column is: RUN_OUT once it has ended. */
#define RUN_OUT (TILE_OUT + 1)
static void art_under(const Art *t) {
	for (int x = 0; x < t->W; ++x) t->run[x] = is_art(t->of[x]) ? 0 : RUN_OUT;
	for (int y = 1; y < t->H; ++y) {
		uint8_t *of = t->of + (size_t)y * (size_t)t->W;
		for (int x = 0; x < t->W; ++x) {
			if (!(x & 7) && area_src_none(area_src_eight(of + x))) { memset(t->run + x, RUN_OUT, 8); x += 7; continue; }
			if (is_art(of[x])) { t->run[x] = 0; continue; }
			if (t->run[x] == RUN_OUT) continue;
			if (of[x] != ART_MAY) t->run[x] = of[x] == ART_OPEN && t->run[x] < TILE_OUT ? t->run[x] + 1 : RUN_OUT;
			if (t->run[x] < RUN_OUT) of[x] = of[x - t->W];
		}
	}
}

static bool has_bare_near(const Art *t, int x, int y, int n) {
	for (int py = y - n; py <= y + n; ++py)
		for (int px = x - n; px <= x + n; ++px)
			if (px < 0 || py < 0 || px >= t->W || py >= t->H || !ink_at(t->a, (size_t)py * (size_t)t->W + (size_t)px)) return true;
	return false;
}

/* Open pixel (x, y), if it lies beside the art, put in the queue where
 * nothing is drawn `n` pixels round it, and else open no longer (nor would
 * it be nearer to nothing for the lines after). */
static int outline_take(const Art *t, int x, int y, int n, int tail) {
	int side = art_side(t, x, y, false);
	if (side < 0) return tail;
	bool takes = has_bare_near(t, x, y, n);
	t->of[(size_t)y * (size_t)t->W + (size_t)x] = takes ? ART_LINE : ART_NONE;
	if (takes) t->queue[tail++] = packed(x, side, y);
	return tail;
}

/* The art's outline joins it: what is drawn between its art and nothing,
 * whatever its colour, a line a pixel thick at a time and as many lines as
 * a tile may draw pixels beyond its floor's edge (a rim's highlight, its
 * shade and its outline; never where the floor's tiles must draw, so no
 * colour of theirs). BN4's Park Area's platform ends in such a rim 13 pixels
 * past its right corner, where a tile may draw 3. Each line past the first
 * lies beside the one before it. */
static void art_outline(const Art *t) {
	int tail = 0;
	for (int y = 0; y < t->H; ++y) {
		const uint8_t *of = t->of + (size_t)y * (size_t)t->W;
		for (int x = 0; x < t->W; ++x) {
			if (!(x & 3) && !four_open(of + x)) { x += 3; continue; }
			if (is_open(of[x])) tail = outline_take(t, x, y, TILE_OUT, tail);
		}
	}
	art_join(t, 0, tail);
	for (int n = TILE_OUT - 1, head = 0; n > 0; --n) {
		int line = tail;
		for (; head < line; ++head) {
			int x = (int)(t->queue[head] & 0x3FFF), y = (int)(t->queue[head] >> 16);
			for (int side = 0; side < 4; ++side) {
				int nx = x + (side == 1) - (side == 0), ny = y + (side == 3) - (side == 2);
				if (has_side(t, x, y, side) && is_open(t->of[(size_t)ny * (size_t)t->W + (size_t)nx])) tail = outline_take(t, nx, ny, n, tail);
			}
		}
		art_join(t, line, tail);
	}
}

/* Whether a map's floors all lie at one height. Where they do not, a view
 * of one height takes the others' floors for nothing at all, and what is
 * drawn under its art may be theirs (BN5's Oran Area: a walkway's rim off a
 * raised room's corner). */
static bool one_level(const AreaSrc *a) {
	int count[256] = { 0 };
	for (int i = 0; a->hz && i < a->hw * a->hh; ++i) count[a->hz[i]]++;
	for (int z = 8; z < HEIGHT_UNEVEN; z += 8)
		if (count[z] >= NETMAP_LEVEL_MIN_CELLS) return false;
	return !a->level;
}

/* Once ownership is settled, keep just the mask used by the learner: a
 * tile's pixels that are the art of the panels in and round it. */
static uint64_t owned_pixels(const Art *t, const Round *r, const bool mine[256], int tx, int ty) {
	const uint8_t *of = t->of + (size_t)ty * 8 * (size_t)t->W + (size_t)tx * 8;
	uint32_t own[2] = { 0, 0 };
	if (!r->near) return 0;
	for (int y = 0; y < 8; ++y, of += t->W) {
		if (area_src_none(area_src_eight(of))) continue;
		unsigned row = 0;
		for (int x = 0; x < 8; ++x) row |= (unsigned)mine[of[x]] << x;
		own[y / 4] |= (uint32_t)row << y % 4 * 8;
	}
	return (uint64_t)own[1] << 32 | own[0];
}

static uint64_t *owned(const Art *t, const Src *src, const TileGrid *g) {
	uint64_t *mask = malloc((size_t)g->tw * (size_t)g->th * sizeof *mask);
	bool mine[256] = { false };
	Round r = ROUND_NONE;
	for (int ty = 0, i = 0; mask && ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx, ++i) {
			int phase, A, B;
			tile_class(g, tx, ty, &phase, &A, &B);
			if (A != r.A || B != r.B) {
				for (int k = 0; k < 9; ++k) mine[r.place[k]] = false;
				round_at(src, A, B, &r);
				for (int k = 0; k < 9; ++k) mine[r.place[k]] = true;
			}
			mask[i] = owned_pixels(t, &r, mine, tx, ty);
		}
	return mask;
}

/* An ordinary map's foreground is a binary mask. Pack it while the
 * owner of each pixel is being found, then restore it for learning the
 * tiles. Stacked floors and views using this plane as their image still
 * read it during this pass. */
static uint8_t *art_storage(Art *t, size_t n) {
	const AreaSrc *a = t->a;
	if (!a->front || a->stacked || a->idx == a->front || a->idx0 == a->front) {
		t->of = calloc(n, 1);
		return NULL;
	}
	uint8_t *bits = calloc(n / 8, 1);
	if (!bits) return NULL;
	for (size_t i = 0; i < n; i += 8) {
		if (area_src_none(area_src_eight(a->front + i))) continue;
		for (int k = 0; k < 8; ++k) bits[i / 8] |= (uint8_t)((a->front[i + (size_t)k] ? 1u : 0u) << k);
	}
	t->of = memset(a->front, 0, n);
	return bits;
}

static void art_release(Art *t, uint8_t *bits, size_t n) {
	if (!bits) { free(t->of); return; }
	for (size_t i = 0; i < n; i += 8) {
		static const AreaEight none, all = { { 0x01010101u, 0x01010101u } };
		unsigned eight = bits[i / 8];
		if (!eight || eight == 0xFF) memcpy(__builtin_assume_aligned(t->of + i, 4), eight ? &all : &none, sizeof all);
		else for (int k = 0; k < 8; ++k) t->of[i + (size_t)k] = eight >> k & 1;
	}
	free(bits);
}

uint64_t *tl_own_art(const Src *src, const TileGrid *g, const uint8_t *seeds) {
	Art t = { .a = src->a, .seeds = seeds, .W = src->a->tw * 8, .H = src->a->th * 8 };
	size_t n = (size_t)t.W * (size_t)t.H;
	uint8_t *bits = art_storage(&t, n);
	if (!t.of) return NULL;
	art_begin(src, g, &t);
	uint64_t *mask = NULL;
	t.queue = malloc((size_t)t.open * sizeof *t.queue + (size_t)t.W);
	if (t.queue) {
		t.run = (uint8_t *)(t.queue + t.open);
		art_follow(&t);
		if (!seeds && one_level(src->a)) art_under(&t);
		art_outline(&t);
		free(t.queue);
		mask = owned(&t, src, g);
	}
	art_release(&t, bits, n);
	return mask;
}

uint64_t tl_art_of(const Src *src, const TileGrid *g, int tx, int ty) {
	return src->art ? src->art[(size_t)ty * g->tw + tx] : 0;
}

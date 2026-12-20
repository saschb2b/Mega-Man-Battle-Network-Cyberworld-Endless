/* A map's floor's own art and the floor each pixel of it belongs to
 * (tiles_art.h): what a border draws past its tile's line, kept with the
 * piece of floor it hangs on. */
#include "tiles_art.h"

#include <stdlib.h>
#include <string.h>

#include "netmap.h"

/* A colour of the map's picture as a tile's pixels hold them. */
static unsigned colour_of(uint32_t c) { return (c >> 19 & 31) | (c >> 11 & 31) << 5 | (c >> 3 & 31) << 10; }

/* Whether panel (A, B) is floor whose tiles are learned. */
static bool own_floor(const Src *src, int A, int B) {
	int st = tl_src_panel(src, A, B);
	return (st == TILE_A || st == TILE_B) && !tl_skipped(src, A, B);
}

/* Whether tile (tx, ty) has floor whose tiles are learned in or round its
 * panel. */
static bool near_own_floor(const Src *src, const TileGrid *g, int tx, int ty) {
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	for (int k = 0; k < 9; ++k)
		if (own_floor(src, A + k % 3 - 1, B + k / 3 - 1)) return true;
	return false;
}

/* (in at least one in SIDE_SHARE of the tiles the most common such colour
 * is in; counted by tiles, not pixels: a side's outline is a pixel or two
 * in every tile, a hub or a road set against a pad many pixels in a few) */
#define SIDE_SHARE 4
uint8_t *tl_pad_colours(const Src *src, const TileGrid *g) {
	const AreaSrc *a = src->a;
	int W = a->tw * 8;
	uint16_t *n = calloc(TILE_COLOURS, 2 * sizeof *n), *last = n ? n + TILE_COLOURS : NULL;
	uint8_t *own = n ? calloc(TILE_COLOURS, 1) : NULL;
	if (!own) { free(n); return NULL; }
	for (int ty = 0, tile = 1; ty < a->th; ++ty)
		for (int tx = 0; tx < a->tw; ++tx, ++tile) {
			if (!near_own_floor(src, g, tx, ty)) continue;
			uint64_t must, never, deep, deep_b;
			tl_expect(g, tx, ty, tl_src_floor, src, TILE_B, &must, &never, &deep_b);
			tl_expect(g, tx, ty, tl_src_floor, src, TILE_A, &must, &never, &deep);
			for (int i = 0, pa, pb; i < 64; ++i) {
				uint32_t c = area_src_floor_px(a, (size_t)(ty * 8 + i / 8) * W + tx * 8 + i % 8);
				if (!(c >> 24)) continue;
				tl_pixel_panel(g, tx * 8 + i % 8, ty * 8 + i / 8, &pa, &pb);
				if ((deep | deep_b) >> i & 1 && own_floor(src, pa, pb)) own[colour_of(c)] = 1;
				/* (each colour once a tile: `last`, the tile it was last seen in) */
				if (!(must >> i & 1) || tl_src_panel(src, pa, pb) || last[colour_of(c)] == (uint16_t)tile) continue;
				last[colour_of(c)] = (uint16_t)tile;
				++n[colour_of(c)];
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
/* The panel codes leave room for every unclaimed state. A bit per
 * pixel distinguishes this pass's new owners until the pass ends. */
enum { ART_NONE, ART_OWN, ART_LINE, ART_OPEN = 253, ART_MAY };
typedef struct { const AreaSrc *a; uint8_t *pending, *of; int W, H; } Art;

/* A panel as a pixel's byte: its place in a lattice of PIECES by PIECES
 * panels, from 1 (0: no art). Two panels PIECES apart share a number, and
 * no tile draws both. */
#define PIECES 15
#define OTHERS 0xFF   /* (in `of` while the art is followed: floor of another kind's) */
_Static_assert(PIECES * PIECES < ART_OPEN, "space for unclaimed pixels");

static inline int art_state(const Art *t, size_t i) {
	uint8_t code = t->of[i];
	if (!code || code == ART_OPEN || code == ART_MAY) return code;
	return (t->pending[i / 8] >> (i % 8) & 1) ? ART_LINE : ART_OWN;
}

static void art_finish(const Art *t) {
	memset(t->pending, 0, (size_t)t->W * t->H / 8);
}

static int wrap(int v) { return (v % PIECES + PIECES) % PIECES; }
static uint8_t panel_code(int A, int B) { return (uint8_t)(1 + wrap(A) + PIECES * wrap(B)); }

/* Where the panel of `code` lies round panel (A, B): k as a shape's bits
 * (panel (A + k % 3 - 1, B + k / 3 - 1)), 9 further off. */
static int code_round(uint8_t code, int A, int B) {
	int da = wrap((code - 1) % PIECES - A + 1), db = wrap((code - 1) / PIECES - B + 1);
	return da > 2 || db > 2 ? 9 : db * 3 + da;
}

static int art_at(const Art *t, int x, int y) {
	return x < 0 || y < 0 || x >= t->W || y >= t->H ? ART_NONE : art_state(t, (size_t)y * t->W + x);
}

/* The map's floor pixel at flat index `at` or (x, y), 0 where it draws none. */
static inline uint32_t art_px_at(const Art *t, size_t at) {
	uint32_t c = area_src_floor_px(t->a, at);
	return c >> 24 ? c : 0;
}

static uint32_t art_px(const Art *t, int x, int y) {
	if (x < 0 || y < 0 || x >= t->W || y >= t->H) return 0;
	return art_px_at(t, (size_t)y * (size_t)t->W + (size_t)x);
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
 * art of its own, which is none of the floor's. */
static void art_begin(const Src *src, const TileGrid *g, const uint8_t *seeds, Art *t) {
	for (int ty = 0; ty < t->a->th; ++ty)
		for (int tx = 0; tx < t->a->tw; ++tx) {
			bool near = near_own_floor(src, g, tx, ty);
			uint64_t must = 0, never = 0, deep;
			if (near) tl_expect(g, tx, ty, tl_src_floor, src, TILE_A, &must, &never, &deep);
			for (int i = 0, pa, pb; i < 64; ++i) {
				int x = tx * 8 + (i & 7), y = ty * 8 + (i >> 3);
				size_t at = (size_t)y * (size_t)t->W + (size_t)x;
				uint32_t c = art_px_at(t, at);
				if (!c) continue;
				tl_pixel_panel(g, x, y, &pa, &pb);
				int st = tl_src_panel(src, pa, pb);
				bool own = (st == TILE_A || st == TILE_B) && !tl_skipped(src, pa, pb);
				/* (floor of another kind, wherever it lies: its art is followed as
				 * the floor's own is, and what is nearer to it is its, not ours) */
				if (st && !own) {
					t->of[at] = OTHERS;
					continue;
				}
				if (!near) continue;
				uint8_t state = must >> i & 1 && (!seeds || seeds[colour_of(c)]) ? ART_OWN : never >> i & 1 ? ART_OPEN : ART_MAY;
				t->of[at] = state != ART_OWN ? state : own ? panel_code(pa, pb) : owner_above(src, g, x, y);
			}
		}
}

/* Pixel i joins the art as its pixel `from` did. */
static inline void art_join(const Art *t, size_t i, size_t from) {
	t->pending[i / 8] |= (uint8_t)(1u << (i % 8));
	t->of[i] = t->of[from];
}

/* Whether open pixel i may join the art from its pixel `from`: in its own
 * colour, and with `seeds`, in any of those colours (an outline is another
 * colour than what it lines). Floor of another kind takes whatever is drawn
 * beside its art: nothing says which of its pixels its tiles must draw, so
 * its rim is not begun in its own colours as the floor's is, and would go
 * to the floor whose rim of the same colour it runs into (BN5's Oran Area:
 * a walkway's grey rim off a room's corner, laid as spikes on every room). */
static inline bool art_joins(const Art *t, const uint8_t *seeds, size_t i, size_t from) {
	if (t->of[i] != ART_OPEN && t->of[i] != ART_MAY) return false;
	if (t->of[from] == OTHERS) return true;
	uint32_t c = art_px_at(t, i);
	return (seeds && seeds[colour_of(c)]) || c == art_px_at(t, from);
}

static inline uint32_t pack_xy(int x, int y) { return (uint32_t)x | ((uint32_t)y << 16); }

/* First ART_OWN 4-neighbour of (x, y) that open pixel `i` may join (in
 * left, right, up, down order); (size_t)-1 if none. */
static size_t seed_from(const Art *t, const uint8_t *seeds, int x, int y, size_t i) {
	size_t W = (size_t)t->W;
	if (x > 0 && art_state(t, i - 1) == ART_OWN && art_joins(t, seeds, i, i - 1)) return i - 1;
	if (x + 1 < t->W && art_state(t, i + 1) == ART_OWN && art_joins(t, seeds, i, i + 1)) return i + 1;
	if (y > 0 && art_state(t, i - W) == ART_OWN && art_joins(t, seeds, i, i - W)) return i - W;
	if (y + 1 < t->H && art_state(t, i + W) == ART_OWN && art_joins(t, seeds, i, i + W)) return i + W;
	return (size_t)-1;
}

static void follow_push(const Art *t, const uint8_t *seeds, int x, int y, size_t from, uint32_t *queue, int *tail) {
	size_t i = (size_t)y * (size_t)t->W + (size_t)x;
	if (!art_joins(t, seeds, i, from)) return;
	art_join(t, i, from);
	queue[(*tail)++] = pack_xy(x, y);
}

/* The art followed from the pixels it begins in: each open pixel beside one
 * of the art's that it may join (art_joins) joins it, nearest first, so a
 * pixel between two floors goes to the nearer one's art and not to the one
 * a sweep over the map comes from. (Swept there and back instead, a
 * walkway's rim running past a room came out the room's: BN5's Oran Area.)
 * False without memory. */
static bool art_follow(const Art *t, const uint8_t *seeds) {
	int n = 0, head = 0, tail = 0, W = t->W, H = t->H;
	for (int i = 0; i < W * H; ++i) n += t->of[i] == ART_OPEN || t->of[i] == ART_MAY;
	uint32_t *queue = malloc(((size_t)n + 1) * sizeof *queue);
	if (!queue) return false;
	for (int y = 0; y < H; ++y) {
		size_t row = (size_t)y * (size_t)W;
		for (int x = 0; x < W; ++x) {
			size_t i = row + (size_t)x;
			if (t->of[i] != ART_OPEN && t->of[i] != ART_MAY) continue;
			size_t from = seed_from(t, seeds, x, y, i);
			if (from == (size_t)-1) continue;
			art_join(t, i, from);
			queue[tail++] = pack_xy(x, y);
		}
	}
	while (head < tail) {
		uint32_t p = queue[head++];
		int x = (int)(p & 0xFFFFu), y = (int)(p >> 16);
		size_t from = (size_t)y * (size_t)W + (size_t)x;
		t->pending[from / 8] &= (uint8_t)~(1u << (from % 8));
		if (x > 0) follow_push(t, seeds, x - 1, y, from, queue, &tail);
		if (x + 1 < W) follow_push(t, seeds, x + 1, y, from, queue, &tail);
		if (y > 0) follow_push(t, seeds, x, y - 1, from, queue, &tail);
		if (y + 1 < H) follow_push(t, seeds, x, y + 1, from, queue, &tail);
	}
	free(queue);
	return true;
}

/* What is drawn straight under the art joins it, whatever its colours: a
 * slab's shading under its rim, in bands a pixel thick that no colour of
 * their own joins across a step. As far down as a tile may draw there (a
 * face and what hangs under it), and past that line as many pixels as a
 * tile may draw beyond its floor's edge, no further (BN5's Undernet hangs
 * lava under its floors). */
static void art_under(const Art *t) {
	for (int x = 0; x < t->W; ++x)
		for (int y = 1, run = 0; y < t->H; ++y) {
			size_t i = (size_t)y * t->W + x;
			if (art_state(t, i) == ART_OWN) { run = 0; continue; }
			bool under = run || art_state(t, i - t->W) == ART_OWN || art_state(t, i - t->W) == ART_LINE;
			if (t->of[i] == ART_MAY && under && run <= TILE_OUT) { art_join(t, i, i - t->W); continue; }
			run = t->of[i] == ART_OPEN && under && run < TILE_OUT ? run + 1 : TILE_OUT + 1;
			if (run <= TILE_OUT) art_join(t, i, i - t->W);
		}
	art_finish(t);
}

static bool has_bare_near(const Art *t, int x, int y, int n) {
	for (int dy = -n; dy <= n; ++dy)
		for (int dx = -n; dx <= n; ++dx)
			if (!art_px(t, x + dx, y + dy)) return true;
	return false;
}

/* The art's outline joins it: what is drawn between its art and nothing,
 * whatever its colour, a line a pixel thick at a time and as many lines as
 * a tile may draw pixels beyond its floor's edge (a rim's highlight, its
 * shade and its outline; never where the floor's tiles must draw, so no
 * colour of theirs). BN4's Park Area's platform ends in such a rim 13 pixels
 * past its right corner, where a tile may draw 3. */
static void art_outline(const Art *t) {
	static const int side[4][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
	for (int line = 0; line < TILE_OUT; ++line) {
		int n = TILE_OUT - line;
		for (int y = 0; y < t->H; ++y) {
			size_t row = (size_t)y * (size_t)t->W;
			for (int x = 0; x < t->W; ++x) {
				size_t i = row + (size_t)x;
				if (t->of[i] != ART_OPEN && t->of[i] != ART_MAY) continue;
				int from = -1;
				for (int k = 0; k < 4 && from < 0; ++k)
					if (art_at(t, x + side[k][0], y + side[k][1]) == ART_OWN) from = (int)i + side[k][0] + side[k][1] * t->W;
				if (from >= 0 && has_bare_near(t, x, y, n)) art_join(t, i, (size_t)from);
			}
		}
		art_finish(t);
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

/* Once ownership is settled, keep just the mask used by the learner.
 * The pending bits already occupy exactly one word per 8x8 tile. */
static uint64_t owned_pixels(const Art *t, const TileGrid *g, int tx, int ty) {
	int phase, A, B;
	tile_class(g, tx, ty, &phase, &A, &B);
	uint64_t own = 0;
	for (int i = 0; i < 64; ++i) {
		uint8_t code = t->of[(size_t)(ty * 8 + i / 8) * t->W + tx * 8 + i % 8];
		if (!code || code >= ART_OPEN) continue;
		int k = code_round(code, A, B);
		if (k >= 0 && k < 9) own |= 1ull << i;
	}
	return own;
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
	for (size_t i = 0; i < n; ++i)
		if (a->front[i]) bits[i / 8] |= (uint8_t)(1u << (i % 8));
	t->of = memset(a->front, 0, n);
	return bits;
}

static void art_release(Art *t, uint8_t *bits, size_t n) {
	if (!bits) { free(t->of); return; }
	for (size_t i = 0; i < n; ++i) t->of[i] = bits[i / 8] >> (i % 8) & 1;
	free(bits);
}

uint64_t *tl_own_art(const Src *src, const TileGrid *g, const uint8_t *seeds) {
	Art t = { src->a, NULL, NULL, src->a->tw * 8, src->a->th * 8 };
	size_t n = (size_t)t.W * t.H;
	t.pending = calloc(n / 8, 1);
	if (!t.pending) return NULL;
	uint8_t *bits = art_storage(&t, n);
	if (!t.of) { free(t.pending); return NULL; }
	art_begin(src, g, seeds, &t);
	if (!art_follow(&t, seeds)) { free(t.pending); art_release(&t, bits, n); return NULL; }
	if (!seeds && one_level(src->a)) art_under(&t);
	art_outline(&t);
	uint64_t *mask = (void *)t.pending;
	for (int ty = 0; ty < g->th; ++ty)
		for (int tx = 0; tx < g->tw; ++tx)
			mask[(size_t)ty * g->tw + tx] = owned_pixels(&t, g, tx, ty);
	art_release(&t, bits, n);
	return mask;
}

uint64_t tl_art_of(const Src *src, const TileGrid *g, int tx, int ty) {
	return src->art ? src->art[(size_t)ty * g->tw + tx] : 0;
}

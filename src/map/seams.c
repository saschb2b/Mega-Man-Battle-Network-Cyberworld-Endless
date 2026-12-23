/* Which tiles the original maps set side by side: a hash set of (direction,
 * first, second) over every pair of neighbouring tiles in the maps an area
 * learns from, mirror images and raised views included. */
#include "seams.h"

#include <stdlib.h>
#include <string.h>

static uint64_t mix(uint64_t x) {
	x ^= x >> 30; x *= 0xBF58476D1CE4E5B9ull;
	x ^= x >> 27; x *= 0x94D049BB133111EBull;
	x ^= x >> 31;
	return x ? x : 1;
}

static uint64_t hash(uint32_t first, uint32_t second, bool vertical) {
	return mix(((uint64_t)first << 32 | second) ^ (vertical ? 0x9E3779B97F4A7C15ull : 0));
}

static void put(TileSeams *s, uint64_t h) {
	unsigned i = (unsigned)h & (s->cap - 1);
	while (s->slot[i]) {
		if (s->slot[i] == h) return;
		i = (i + 1) & (s->cap - 1);
	}
	s->slot[i] = h;
	s->n++;
}

/* (false where memory ran out: the table kept as it was) */
static bool grow(TileSeams *s) {
	TileSeams t = { calloc(s->cap ? s->cap * 2 : 1u << 14, sizeof *t.slot), s->cap ? s->cap * 2 : 1u << 14, 0 };
	if (!t.slot) return false;
	for (unsigned i = 0; i < s->cap; ++i) if (s->slot[i]) put(&t, s->slot[i]);
	free(s->slot);
	*s = t;
	return true;
}

/* Eight of a map's pixels, along a tile's side or a row of it, as their
 * colour indices (0 where nothing is drawn) */
typedef struct { uint32_t four[2]; } Eight;

static inline Eight eight_across(const uint8_t *p) {
	Eight e;
	memcpy(e.four, p, sizeof e.four);
	return e;
}

static inline Eight eight_down(const uint8_t *p, int W) {
	uint8_t px[8];
	for (int i = 0; i < 8; ++i) px[i] = p[i * W];
	return eight_across(px);
}

static inline bool eight_empty(Eight e) { return !(e.four[0] | e.four[1]); }
static inline bool eight_same(Eight a, Eight b) { return a.four[0] == b.four[0] && a.four[1] == b.four[1]; }

/* Tile i of map a as its neighbours see it. */
static uint32_t look(const AreaSrc *a, bool bg_in_map, int tx, int ty) {
	int W = a->tw * 8;
	const uint8_t *p = (bg_in_map ? a->idx0 : a->idx) + (size_t)(ty * 8) * W + tx * 8;
	for (int y = 0; y < 8; ++y, p += W)
		if (!eight_empty(eight_across(p))) return a->tile[0][(size_t)ty * a->tw + tx];
	return SEAM_VOID;
}

uint32_t seams_side(const uint16_t px[8]) {
	uint64_t a = (uint64_t)px[0] << 48 | (uint64_t)px[1] << 32 | (uint64_t)px[2] << 16 | px[3];
	uint64_t b = (uint64_t)px[4] << 48 | (uint64_t)px[5] << 32 | (uint64_t)px[6] << 16 | px[7];
	return (uint32_t)(mix(a ^ mix(b ^ 0xA0761D6478BD642Full)) >> 32);
}

/* A strip's hash, from its two sides'. */
static uint64_t strip_hash(uint32_t first, uint32_t second, bool vertical) {
	return mix(((uint64_t)first << 32 | second) ^ (vertical ? 0xD6E8FEB86659FD93ull : 0x2D358DCCAA6C78A5ull));
}

static uint16_t strip_px(uint32_t c) {
	return c >> 24 ? (uint16_t)((c >> 19 & 31) | (c >> 11 & 31) << 5 | (c >> 3 & 31) << 10) : STRIP_NONE;
}

/* A map as its seams are added: the sides and the pairs met last, by a few
 * bits of theirs. A map repeats some hundred sides at its fifty thousand
 * edges, and a pair in the set needs no second look at it (the two hashes
 * of each were a fifth of learning an area on a PSP). */
#define MET 256
typedef struct { uint32_t first, second; bool in; } Pair;
typedef struct {
	TileSeams *s;
	const AreaSrc *a;
	uint32_t blank;                                  /* the side where nothing is drawn */
	struct { Eight px; uint32_t side; } side[MET];   /* (no pixel drawn: none yet) */
	Pair tiles[2][MET], strips[2][MET];              /* (by `vertical`) */
} Adding;

static inline unsigned met_at(uint32_t a, uint32_t b) {
	uint32_t h = a * 0x9E3779B1u ^ b * 0x85EBCA77u;
	return (h ^ h >> 16) & (MET - 1);
}

/* Whether pair (first, second) is not known to be in the set; it is from here on. */
static bool fresh(Pair *met, uint32_t first, uint32_t second) {
	Pair *p = &met[met_at(first, second)];
	if (p->in && p->first == first && p->second == second) return false;
	*p = (Pair){ first, second, true };
	return true;
}

static uint32_t side_now(const AreaSrc *a, Eight px) {
	uint8_t of[8];
	uint16_t colour[8];
	memcpy(of, px.four, sizeof of);
	for (int i = 0; i < 8; ++i) colour[i] = strip_px(area_src_colour(a, of, (size_t)i));
	return seams_side(colour);
}

static uint32_t side_of(Adding *m, Eight px) {
	if (eight_empty(px)) return m->blank;
	unsigned at = met_at(px.four[0], px.four[1]);
	if (!eight_same(m->side[at].px, px)) {
		m->side[at].px = px;
		m->side[at].side = side_now(m->a, px);
	}
	return m->side[at].side;
}

/* The strips across the edge between tile (tx, ty) and the one to its
 * right, or with `vertical` the one below, into the set, as the map is
 * shown and as its first layer alone draws it (a generated map sets most
 * tiles so); none where nothing is drawn on either side. */
static void strips_put(Adding *m, int tx, int ty, bool vertical) {
	int W = m->a->tw * 8;
	size_t at = vertical ? (size_t)(ty * 8 + 7) * W + tx * 8 : (size_t)(ty * 8) * W + tx * 8 + 7;
	Eight was[2] = { { { 0, 0 } }, { { 0, 0 } } };
	for (int k = 0; k < 2; ++k) {
		const uint8_t *p = (k ? m->a->idx0 : m->a->idx) + at;
		Eight first = vertical ? eight_across(p) : eight_down(p, W), second = vertical ? eight_across(p + W) : eight_down(p + 1, W);
		/* (nothing drawn, which the first layer alone then draws neither; or the second layer draws nothing here) */
		if (eight_same(first, was[0]) && eight_same(second, was[1])) return;
		was[0] = first;
		was[1] = second;
		uint32_t a = side_of(m, first), b = side_of(m, second);
		if (fresh(m->strips[vertical], a, b)) put(m->s, strip_hash(a, b, vertical));
	}
}

/* (a map's pairs left out where memory ran out: tools/heap3ds.py's 3DS
 * crashed here, learning a layer's area in a long run) */
void seams_add(TileSeams *s, const AreaSrc *a, bool bg_in_map) {
	uint32_t *k = calloc((size_t)a->tw * a->th, sizeof *k);
	Adding *m = calloc(1, sizeof *m);
	if (!k || !m) { free(k); free(m); return; }
	m->s = s;
	m->a = a;
	m->blank = side_now(a, (Eight){ { 0, 0 } });
	for (int ty = 0; ty < a->th; ++ty)
		for (int tx = 0; tx < a->tw; ++tx) k[ty * a->tw + tx] = look(a, bg_in_map, tx, ty);
	for (int ty = 0; ty < a->th; ++ty)
		for (int tx = 0; tx < a->tw; ++tx) {
			if (2 * (s->n + 6) >= s->cap && !grow(s)) { free(k); free(m); return; }
			uint32_t here = k[ty * a->tw + tx];
			for (int v = 0; v < 2; ++v) {
				if (v ? ty + 1 >= a->th : tx + 1 >= a->tw) continue;
				uint32_t there = v ? k[(ty + 1) * a->tw + tx] : k[ty * a->tw + tx + 1];
				if (fresh(m->tiles[v], here, there)) put(s, hash(here, there, v));
				strips_put(m, tx, ty, v);
			}
		}
	free(k);
	free(m);
}

void seams_free(TileSeams *s) {
	free(s->slot);
	memset(s, 0, sizeof *s);
}

static bool has(const TileSeams *s, uint64_t h) {
	for (unsigned i = (unsigned)h & (s->cap - 1); s->slot[i]; i = (i + 1) & (s->cap - 1))
		if (s->slot[i] == h) return true;
	return false;
}

bool seams_seen(const TileSeams *s, uint32_t first, uint32_t second, bool vertical) {
	if (first == SEAM_ANY || second == SEAM_ANY || !s->cap) return true;
	return has(s, hash(first, second, vertical));
}

bool seams_strip_seen(const TileSeams *s, uint32_t first, uint32_t second, bool vertical) {
	return !s->cap || has(s, strip_hash(first, second, vertical));
}

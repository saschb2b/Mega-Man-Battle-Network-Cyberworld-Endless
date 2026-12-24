/* Which tiles the original maps set side by side: a hash set of (direction,
 * first, second) over every pair of neighbouring tiles in the maps an area
 * learns from, mirror images and raised views included. */
#include "seams.h"

#include <stdlib.h>
#include <string.h>

/* (a number for the sets as they are: seams_seen's answers kept) */
static uint32_t asked_of = 1;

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
	TileSeams t = { calloc(s->cap ? s->cap * 2 : 1u << 14, sizeof *t.slot), s->cap ? s->cap * 2 : 1u << 14, 0, { s->bare[0], s->bare[1] } };
	if (!t.slot) return false;
	for (unsigned i = 0; i < s->cap; ++i) if (s->slot[i]) put(&t, s->slot[i]);
	free(s->slot);
	*s = t;
	return true;
}

/* Eight of a map's pixels down a tile's side, as area_src_eight has a row's */
static inline AreaEight eight_down(const uint8_t *p, int W) {
	_Alignas(4) uint8_t px[8];
	for (int i = 0; i < 8; ++i, p += W) px[i] = *p;
	return area_src_eight(px);
}

static inline bool eight_same(AreaEight a, AreaEight b) { return a.four[0] == b.four[0] && a.four[1] == b.four[1]; }

/* Tile i of map a as its neighbours see it. */
static uint32_t look(const AreaSrc *a, bool bg_in_map, int tx, int ty) {
	int W = a->tw * 8;
	const uint8_t *p = (bg_in_map ? a->idx0 : a->idx) + (size_t)(ty * 8) * W + tx * 8;
	for (int y = 0; y < 8; ++y, p += W)
		if (!area_src_none(area_src_eight(p))) return a->tile[0][(size_t)ty * a->tw + tx];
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

/* A map as its seams are added: the sides and the pairs met last, by a few
 * bits of theirs. A map repeats some hundred sides at its fifty thousand
 * edges, and a pair in the set needs no second look at it (the two hashes
 * of each were a fifth of learning an area on a PSP). */
#define MET 256
typedef struct { uint32_t first, second; bool in; } Pair;
typedef struct {
	TileSeams *s;
	const AreaSrc *a;
	uint32_t blank;                                      /* the side where nothing is drawn */
	struct { AreaEight px; uint32_t side; } side[MET];   /* (no pixel drawn: none yet) */
	Pair tiles[2][MET], strips[2][MET];                  /* (by `vertical`) */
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

static uint32_t side_now(const AreaSrc *a, AreaEight px) {
	uint8_t of[8];
	uint16_t colour[8];
	memcpy(of, px.four, sizeof of);
	for (int i = 0; i < 8; ++i) colour[i] = of[i] ? a->gba[of[i]] : STRIP_NONE;
	return seams_side(colour);
}

static uint32_t side_of(Adding *m, AreaEight px) {
	if (area_src_none(px)) return m->blank;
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
	AreaEight was[2] = { { { 0, 0 } }, { { 0, 0 } } };
	for (int k = 0; k < 2; ++k) {
		const uint8_t *p = (k ? m->a->idx0 : m->a->idx) + at;
		AreaEight first = vertical ? area_src_eight(p) : eight_down(p, W), second = vertical ? area_src_eight(p + W) : eight_down(p + 1, W);
		/* (nothing drawn on it, or the first layer is all that is shown) */
		if ((area_src_none(first) && area_src_none(second)) || (eight_same(first, was[0]) && eight_same(second, was[1]))) continue;
		was[0] = first;
		was[1] = second;
		uint32_t a = side_of(m, first), b = side_of(m, second);
		if (fresh(m->strips[vertical], a, b)) put(m->s, strip_hash(a, b, vertical));
	}
}

/* (a map's pairs left out where memory ran out: tools/heap3ds.py's 3DS
 * crashed here, learning a layer's area in a long run) */
void seams_add(TileSeams *s, const AreaSrc *a, bool bg_in_map) {
	++asked_of;
	uint32_t *k = calloc((size_t)a->tw * a->th, sizeof *k);
	Adding *m = calloc(1, sizeof *m);
	if (!k || !m) { free(k); free(m); return; }
	m->s = s;
	m->a = a;
	m->blank = side_now(a, (AreaEight){ { 0, 0 } });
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
				if (here == SEAM_VOID && there == SEAM_VOID) s->bare[v] = true;
				strips_put(m, tx, ty, v);
			}
		}
	free(k);
	free(m);
}

void seams_free(TileSeams *s) {
	++asked_of;
	free(s->slot);
	memset(s, 0, sizeof *s);
}

static bool has(const TileSeams *s, uint64_t h) {
	for (unsigned i = (unsigned)h & (s->cap - 1); s->slot[i]; i = (i + 1) & (s->cap - 1))
		if (s->slot[i] == h) return true;
	return false;
}

/* The answers given last, by a few bits of their pair: a layer's tiles ask
 * after the same few hundred again and again, and each time the hash and the
 * set, which lies all over the memory, were a tenth of picking them on a
 * PSP. An answer holds for the set as it was (`of`, a number of its own
 * each time any set changes). */
typedef struct { uint32_t first, second, of; const uint64_t *slot; bool in; } Asked;
static Asked asked[4][MET];   /* (by `vertical`, tiles and strips) */

static bool kept(const TileSeams *s, uint32_t first, uint32_t second, bool vertical, bool strip) {
	Asked *k = &asked[strip * 2 + vertical][met_at(first, second)];
	if (k->of != asked_of || k->slot != s->slot || k->first != first || k->second != second)
		*k = (Asked){ first, second, asked_of, s->slot, has(s, strip ? strip_hash(first, second, vertical) : hash(first, second, vertical)) };
	return k->in;
}

bool seams_seen(const TileSeams *s, uint32_t first, uint32_t second, bool vertical) {
	if (first == SEAM_ANY || second == SEAM_ANY || !s->cap) return true;
	if (first == SEAM_VOID && second == SEAM_VOID) return s->bare[vertical];
	return kept(s, first, second, vertical, false);
}

bool seams_strip_seen(const TileSeams *s, uint32_t first, uint32_t second, bool vertical) {
	return !s->cap || kept(s, first, second, vertical, true);
}

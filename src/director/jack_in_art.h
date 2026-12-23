/* What the way into the Net is drawn with (docs/world/home/jack-in.md): the
 * ride, MegaMan a comet of light ahead between two boards of circuits; then
 * his body, built of squares of data out of that light, coloured in, and
 * bursting at the eye until his arm hides everything. Drawn into the core's
 * 240 x 160 picture, red in the low byte. */
#ifndef CW_JACK_IN_ART_H
#define CW_JACK_IN_ART_H

#include <stdbool.h>
#include <stdint.h>

#include "emu.h"
#include "lean.h"
#include "looks.h"

typedef struct JackArt JackArt;

/* The frames each part takes; the light that ends the ride is still there
 * as the body begins */
enum { JACK_RIDE = 47, JACK_BODY = 45 };

/* In the look he wears; NULL where BN5's cels cannot be had. The rest is
 * made by the steps that follow, a few milliseconds each, true once it is
 * whole. */
JackArt *jack_art_begin(const Look *worn);
bool jack_art_step(JackArt *a);
void jack_art_free(JackArt *a);
void jack_art_ride(const JackArt *a, uint32_t *px, float t);
void jack_art_body(const JackArt *a, uint32_t *px, float t);

/* A round light about (x, y), white in its middle, `c` at its edge */
void glow(uint32_t *px, float x, float y, float r, uint32_t c, float strength);

/* ---- a pixel's arithmetic ---- */

/* (fminf, fmaxf and ceilf, which a PSP's library takes a hundred
 * instructions for, asking first what kind of number it was given) */
static inline float smaller(float a, float b) { return a < b ? a : b; }
static inline float larger(float a, float b) { return a > b ? a : b; }
static inline int ceiling(float x) { int n = (int)x; return n + ((float)n < x); }

/* 0 to 1 as `x` goes from `from` to `to`, slow at both ends */
static inline float smooth(float x, float from, float to) {
	float k = (x - from) / (to - from);
	k = k < 0 ? 0 : k > 1 ? 1 : k;
	return k * k * (3 - 2 * k);
}

static inline uint32_t colour(int r, int g, int b) { return (uint32_t)r | (uint32_t)g << 8 | (uint32_t)b << 16; }

/* One of the GBA's own, its top five bits again as its lower three */
static inline uint32_t from_555(uint16_t c) {
	int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
	return colour(r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2);
}

/* `a` on its way to `b`, 0 to 256 */
static inline uint32_t mix(uint32_t a, uint32_t b, int k) {
	uint32_t n = (uint32_t)k, m = 256 - n;
	return (((a & 0xFF00FF) * m + (b & 0xFF00FF) * n) >> 8 & 0xFF00FF) | (((a & 0xFF00) * m + (b & 0xFF00) * n) >> 8 & 0xFF00);
}

/* A colour laid on many pixels, on each as mix() takes it to `c` */
typedef struct { uint32_t rb, g, left; } Wash;
static inline Wash wash_of(uint32_t c, int k) { return (Wash){ (c & 0xFF00FF) * (uint32_t)k, (c & 0xFF00) * (uint32_t)k, 256 - (uint32_t)k }; }
static inline uint32_t washed(uint32_t a, Wash w) {
	return (((a & 0xFF00FF) * w.left + w.rb) >> 8 & 0xFF00FF) | (((a & 0xFF00) * w.left + w.g) >> 8 & 0xFF00);
}

static inline unsigned hash(unsigned x) {
	x ^= x >> 15; x *= 0x2C1B3C6Du;
	x ^= x >> 12; x *= 0x297A2D39u;
	return x ^ x >> 15;
}
/* 0 to 1, `k` the which of `n`'s own numbers */
static inline float chance(unsigned n, unsigned k) { return (float)(hash(n * 8 + k) & 0xFFFF) / 65536; }

/* What fills the picture behind him goes by too fast to be looked at: a
 * small handheld draws a pixel for GRAIN of them each way */
enum { GRAIN = LEAN_COARSE_LIGHT ? 2 : 1 };
static inline void grain(uint32_t *px, int i, int j, uint32_t c) {
	for (int y = j; y < j + GRAIN; ++y) for (int x = i; x < i + GRAIN; ++x) px[y * EMU_W + x] = c;
}

static inline void dot(uint32_t *px, int x, int y, uint32_t c, int k) {
	if (x >= 0 && x < EMU_W && y >= 0 && y < EMU_H) px[y * EMU_W + x] = mix(px[y * EMU_W + x], c, k);
}

#endif

/* What a Glitch layer's floor is cut with: the parts its two drawings
 * share, the whole one (glitch_field.c, which has them) and a small
 * handheld's (glitch_sparse.c). Colours are emu_video's, red in the low
 * byte; a pixel's place is told from the copy's feet. */
#ifndef CW_GLITCH_CUTS_H
#define CW_GLITCH_CUTS_H

#include <stdbool.h>

#include "glitch_field.h"

#define INK    0x300D17u
#define BLUE   0x951E58u
#define PINK   0x981AFFu
#define CYAN   0xFFE030u
#define ICE    0xFFFFCEu

/* Blend in sixteenths, leaving the layer byte for the display. */
static inline uint32_t mix(uint32_t a, uint32_t b, unsigned w) {
	unsigned rb = ((a & 0xFF00FFu) * (16 - w) + (b & 0xFF00FFu) * w) >> 4;
	unsigned g = ((a & 0xFF00u) * (16 - w) + (b & 0xFF00u) * w) >> 4;
	return (a & 0xFF000000u) | (rb & 0xFF00FFu) | (g & 0xFF00u);
}

typedef struct {
	int left, right;          /* ends of the torn strip, relative to the copy */
	int look;
	int tooth;                /* a loose sliver beside the cut */
	unsigned light;
} Cut;

/* The row of cuts `dy` below the copy lies in, and where on a picture that
 * begins at x0 its columns do: column c ends at (c + 1) * 128 - start */
int cut_row(int dy);
static inline int cut_start(const GlitchField *f, int row, int x0) { return x0 - f->sx + 64 - (row & 1) * 64; }
Cut cut_at(const GlitchField *f, int col, int row, int dy);
/* A cut's edge over colour c */
uint32_t cut_seam(uint32_t c, const Cut *cut, int x, int y);

/* The eight pixels a look shows from (u, v) on, a tile's row, as entries of
 * its palette (0 none); false where it has nothing there */
bool look_row(const NetmapLook *l, int u, int v, uint8_t out[8]);

/* The copy's diamond and the wave from it, a circuit's end's shaft, and the
 * charge between arm `k` and the copy: each of its lights, given to `spark` */
uint32_t glitch_pulse(const GlitchField *f, uint32_t c, int x, int y);
uint32_t glitch_shaft(uint32_t c, uint32_t hue, int x, int y, unsigned tick);
typedef void GlitchSpark(const void *on, int x, int y, uint32_t hue, unsigned light);
void glitch_charge(const GlitchField *f, int k, GlitchSpark *spark, const void *on);

#endif

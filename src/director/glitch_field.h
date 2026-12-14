/* The Glitch layer's floor and the pulse from its copy. A description
 * of one frame, read by both the core picture and depth lighting. */
#ifndef CW_GLITCH_FIELD_H
#define CW_GLITCH_FIELD_H

#include <stdint.h>

#include "gba_world.h"
#include "netmap.h"

#define HEART_REACH 448    /* world units along the net's two axes */

typedef struct {
	const NetmapLook *looks;
	const uint32_t *colours; /* 256 colours per look in the core's format */
	int n;
	uint32_t seed;
	unsigned tick;
	int x, y;           /* top left of the frame on the map, relative to its centre */
	int sx, sy;         /* feet of the copy, on the frame */
	bool sparse;        /* gpSP draws just the cuts and the wave crest */
	bool arms;
	struct { int x, y; } tip[2]; /* the circuit's ends relative to the copy */
	int strength;       /* 0..100, Mystery Data and distance to the copy */
	int surge;          /* a burst through the seams */
	int slip;           /* borrowed rows displaced by a tile */
	bool turn;          /* change the borrowed colours in bands */
	int shown;          /* the look underneath, -1 the layer's own */
} GlitchField;

/* Build and share the looks for both the tears and whole-map flips.
 * Dev's glitchlook= areas in first come before the seed's picks. */
void glitch_looks_make(GlitchField *field, int own, const int *first, int nfirst);

/* A core frame (mask from gba_field_mask) or a band of the world before
 * lighting (separate map and sky, colours through the world's table). */
void glitch_field_draw(const GlitchField *field, const GbaWindow *win, const uint8_t *mask, const uint32_t *lut);

#endif

/* The Glitch layer's floor and the pulse from its copy. A description
 * of one frame, read by both the core picture and depth lighting. */
#ifndef CW_GLITCH_FIELD_H
#define CW_GLITCH_FIELD_H

#include <stdint.h>

#include "gba_world.h"
#include "netmap.h"
#include "picture_ink.h"

#define HEART_REACH 448    /* world units along the net's two axes */

typedef struct {
	const NetmapLook *looks;
	const PictureInk *colours; /* 256 per look, as the picture has them */
	int n;
	uint32_t seed;
	unsigned tick;
	int x, y;           /* top left of the frame on the map, relative to its centre */
	int sx, sy;         /* feet of the copy, on the frame */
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

/* A small handheld's (LEAN_SPARSE_GLITCH, glitch_sparse.c): the open cuts,
 * the front of the wave and the circuit, on a window of the core's frame in
 * its own pixels, its mask beside them */
typedef struct {
	int x0, y0, w, h, stride;
	PictureInk *px;
	const uint8_t *mask;
} GlitchPicture;
void glitch_sparse_draw(const GlitchField *field, const GlitchPicture *on);

#endif

/* The screen painted by the CPU, where SDL has no GPU to draw with (the
 * PS5's and the PS4's SDL, a headless run): platform_window.c hands it the
 * window's pixels, the canvas and what lies under it. The picture is the
 * one SDL's software renderer draws; that renderer is quick only at a plain
 * copy, and goes a pixel at a time through whatever multiplies, blends or
 * smooths. On the PS5 lcd3x alone took over three frames' time, and the
 * game slowed down with it. Here each step is a loop over a row's bytes,
 * which the compiler makes 16 or 32 at a time, and each of the window's
 * pixels is written once. */
#ifndef CW_PLATFORM_PAINT_H
#define CW_PLATFORM_PAINT_H

#include <stdint.h>

/* The window: `pitch` pixels from a row to the next, the alpha channel
 * (or the byte none uses) `alpha` bits up in each */
typedef struct {
	uint32_t *px;
	int pitch, w, h;
	int alpha;
} PaintWindow;

/* A picture on it, w by h pixels in the window's order: `across` by `down`
 * of the window's pixels from (x, y), past its edges too. How it is scaled:
 * `smooth` 0, each pixel the nearest of the picture's (a whole scale); else
 * smoothed down from the picture that many times its size, across and down
 * (1: from its own size, plain bilinear) */
typedef struct {
	const uint32_t *px;
	int w, h;
	int x, y, across, down;
	int smooth_x, smooth_y;
} PaintLayer;

/* lcd3x's factors in 255ths (lcd_grid.h) for the canvas: a pixel in the
 * window's order for each of its columns `across`, a byte for each row */
typedef struct {
	const uint32_t *columns;
	const uint8_t *rows;
} PaintGrid;

/* The whole window: the canvas, black round it. `under` (NULL: none) shows
 * through where the canvas's alpha lets it, over black. `grid` (NULL:
 * without) multiplies the picture made so. */
void platform_paint(const PaintWindow *win, const PaintLayer *under, const PaintLayer *canvas, const PaintGrid *grid);

#endif

#include "test_paint.h"

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "platform_paint.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

enum { CANVAS_W = 16, CANVAS_H = 10, UNDER_W = 24, UNDER_H = 16, SPARE = 3 };
static const uint32_t untouched = 0x5A5A5A5Au;

/* Where a layer w wide, `smooth` as PaintLayer has it, is looked at for the
 * `i`-th of the window's n pixels across it: the pixel, the one after, and
 * how much of that */
static void place(int i, int n, int w, int smooth, int *at, int *next, float *part) {
	float wide = (float)(w * (smooth ? smooth : 1)), p = ((float)i + 0.5f) * wide / (float)n;
	if (!smooth) { *at = *next = (int)p; *part = 0; return; }
	p = fminf(fmaxf(p - 0.5f, 0), wide - 1);
	*part = p - floorf(p);
	*at = (int)p / smooth;
	*next = (int)fminf(floorf(p) + 1, wide - 1) / smooth;
}

/* A layer's byte `shift` bits up at the window's (x, y), below 0 beside it */
static float shown(const PaintLayer *l, int x, int y, int shift) {
	int ax, bx, ay, by;
	float px, py;
	x -= l->x;
	y -= l->y;
	if (x < 0 || y < 0 || x >= l->across || y >= l->down) return -1;
	place(x, l->across, l->w, l->smooth_x, &ax, &bx, &px);
	place(y, l->down, l->h, l->smooth_y, &ay, &by, &py);
#define AT(x, y) ((float)(l->px[(y) * l->w + (x)] >> shift & 0xFFu))
	return (AT(ax, ay) * (1 - px) + AT(bx, ay) * px) * (1 - py) + (AT(ax, by) * (1 - px) + AT(bx, by) * px) * py;
#undef AT
}

static float wanted(const PaintLayer *under, const PaintLayer *canvas, const PaintGrid *grid, int alpha, int x, int y, int shift) {
	float v = shown(canvas, x, y, shift);
	if (v < 0) return 0;
	if (under) v = v * shown(canvas, x, y, alpha) / 255 + fmaxf(shown(under, x, y, shift), 0) * (1 - shown(canvas, x, y, alpha) / 255);
	if (grid) v *= (float)(grid->columns[x - canvas->x] >> shift & 0xFFu) / 255 * (float)grid->rows[y - canvas->y] / 255;
	return v;
}

/* The window painted, and each of its pixels against the one worked out in
 * full: every colour within `off` 255ths (each step rounds down, and a
 * smoothed one takes its place in 128ths), opaque, none past its edges */
static void paint(const char *name, int w, int h, const PaintLayer *under, const PaintLayer *canvas, const PaintGrid *grid, float off) {
	for (int alpha = 0; alpha <= 24; alpha += 24) {
		int pitch = w + SPARE, wrong = 0, past = 0;
		float most = 0;
		uint32_t *px = malloc((size_t)pitch * (size_t)h * sizeof *px);
		if (!px) { CHECK(false, "paint: no memory"); return; }
		for (int i = 0; i < pitch * h; ++i) px[i] = untouched;
		platform_paint(&(PaintWindow){ px, pitch, w, h, alpha }, under, canvas, grid);
		for (int y = 0; y < h; ++y) {
			for (int x = w; x < pitch; ++x) past += px[y * pitch + x] != untouched;
			for (int x = 0; x < w; ++x) {
				uint32_t got = px[y * pitch + x];
				if ((got >> alpha & 0xFFu) != 0xFFu) ++wrong;
				for (int shift = 24 - alpha ? 8 : 0; shift < (24 - alpha ? 32 : 24); shift += 8) {
					float d = fabsf((float)(got >> shift & 0xFFu) - wanted(under, canvas, grid, alpha, x, y, shift));
					most = fmaxf(most, d);
					if (d > off) ++wrong;
				}
			}
		}
		CHECK(!wrong && !past, "paint: %s, the alpha %d bits up: %d wrong, by at most %.1f of 255, and %d past the edge", name, alpha, wrong, (double)most, past);
		free(px);
	}
}

int test_paint(void) {
	static uint32_t c[CANVAS_W * CANVAS_H], u[UNDER_W * UNDER_H], columns[128];
	static uint8_t rows[128];
	uint32_t s = 1;
#define NEXT (s ^= s << 13, s ^= s >> 17, s ^= s << 5)
	for (int i = 0; i < CANVAS_W * CANVAS_H; ++i) c[i] = NEXT;
	for (int i = 0; i < UNDER_W * UNDER_H; ++i) u[i] = NEXT;
	for (int i = 0; i < 128; ++i) { columns[i] = NEXT; rows[i] = (uint8_t)NEXT; }
#undef NEXT
	/* (the canvas clear at one end, opaque at the other, as over depth lighting's world) */
	for (int i = 0; i < CANVAS_W; ++i) { c[i] = 0; c[CANVAS_W * CANVAS_H - 1 - i] = 0xFFFFFFFFu; }
	const PaintGrid grid = { columns, rows };
	const PaintLayer whole = { c, CANVAS_W, CANVAS_H, 3, 2, 64, 30, 0, 0 };
	paint("a whole scale, black round it", 71, 35, NULL, &whole, NULL, 0);
	paint("lcd3x", 71, 35, NULL, &whole, &grid, 2);
	paint("a picture under part of it", 71, 35, &(PaintLayer){ u, UNDER_W, UNDER_H, 11, 6, 48, 16, 0, 0 }, &whole, NULL, 2);
	paint("a picture under it past its edges", 71, 35, &(PaintLayer){ u, UNDER_W, UNDER_H, -4, -5, 96, 64, 0, 0 }, &whole, &grid, 4);
	const PaintLayer fill = { c, CANVAS_W, CANVAS_H, 0, 4, 75, 47, 5, 5 };
	paint("Fill, smoothed", 75, 55, NULL, &fill, NULL, 4);
	paint("Fill with lcd3x", 75, 55, NULL, &fill, &grid, 5);
	paint("Fill over a picture smoothed too", 75, 55, &(PaintLayer){ u, UNDER_W, UNDER_H, 9, 8, 57, 37, 1, 1 }, &fill, NULL, 5);
	paint("Stretch, whole one way", 80, 47, NULL, &(PaintLayer){ c, CANVAS_W, CANVAS_H, 0, 0, 80, 47, 6, 5 }, NULL, 4);
	paint("a canvas past every edge", 40, 20, NULL, &(PaintLayer){ c, CANVAS_W, CANVAS_H, -7, -3, 64, 40, 0, 0 }, &grid, 2);
	return failures;
}

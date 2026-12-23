/* screen_maps.h: BN6 draws a column or a row of the tile map into both rings
 * as the camera comes to another tile, and keeps the tile it drew them round
 * (BN6_MAP_DRAWN_X, _Y; docs/rom/net-maps.md, What of a map BN6 last drew). The
 * rings hold the tiles round that one. The scroll registers follow a frame
 * later, so a window taken from them, as the engine's was, put a column gone
 * from the left over the one just come in on the right: a strip of the wrong
 * tiles, there until the camera had passed it. */
#include "screen_maps.h"

#include <stdint.h>

#include "bn6_map.h"
#include "emu.h"

#define RING 32                 /* a ring's tiles across and down */
#define COLS 31                 /* ... those BN6 keeps drawn, from 15 left of the camera's tile, */
#define ROWS 21                 /* ... and from 10 over it */

typedef struct { int tw, th, x, y, rx, ry; } Window;   /* the tile map's size, the first tile drawn, and its place in the ring */

static Window drawn(void) {
	int x = (int16_t)emu_read16(BN6_MAP_DRAWN_X), y = (int16_t)emu_read16(BN6_MAP_DRAWN_Y);
	int tw = emu_read8(BN6_MAP_TILEMAP_W), th = emu_read8(BN6_MAP_TILEMAP_H);
	return (Window){ tw, th, x - 15 + tw / 2, y - 10 + th / 2, x, y };
}

/* The tile map's tile c across and r down the window (0 past its edges, as BN6 draws there) */
static uint16_t tile(const Window *w, int layer, int c, int r) {
	int x = w->x + c, y = w->y + r;
	if (x < 0 || y < 0 || x >= w->tw || y >= w->th) return 0;
	return emu_read16(BN6_MAP_TILEMAP + BN6_MAP_TILEMAP_HEAD + 2u * (uint32_t)((layer * w->th + y) * w->tw + x));
}

/* ... and the ring's row it lies in */
static uint32_t ring_row(const Window *w, int layer, int r) {
	return (layer ? BN6_BG2_SCREEN : BN6_BG1_SCREEN) + 2u * RING * (uint32_t)((w->ry + r) & (RING - 1));
}

void screen_maps_refresh(int first, int last) {
	Window w = drawn();
	uint16_t row[RING];
	for (int k = first; k <= last; ++k)
		for (int r = 0; r < ROWS; ++r) {
			for (int c = 0; c < RING; ++c) row[(w.rx + c) & (RING - 1)] = tile(&w, k, c, r);
			emu_write(ring_row(&w, k, r), row, sizeof row);
		}
}

int screen_maps_stale(void) {
	Window w = drawn();
	int n = 0;
	for (int k = 0; k < 2; ++k)
		for (int r = 0; r < ROWS; ++r)
			for (int c = 0; c < COLS; ++c) n += emu_read16(ring_row(&w, k, r) + 2u * (uint32_t)((w.rx + c) & (RING - 1))) != tile(&w, k, c, r);
	return n;
}

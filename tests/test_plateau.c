/* Two CopyBot rooms facing each other across one empty row. The back
 * room's wall runs behind the front one's crystals. Synthetic tiles only. */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "rim_runs.h"

void test_plateau(void);

static int rooms(int a, int b, const void *ctx) {
	if (abs(a - 2) <= 1 && abs(b + 2) <= 1) return TILE_A | TILE_APART;
	if (abs(a + 2) <= 1 && abs(b - 2) <= 1) return TILE_A | TILE_APART;
	return TILE_VOID;
}

static int landing(int a, int b, const void *ctx) {
	if (!a && !b) return TILE_B;
	if (a < 0 && b > 0) return TILE_A | TILE_APART | TILE_PAD;
	return rooms(a, b, ctx);
}

void test_plateau(void) {
	enum { W = 128, H = 112, N = W * H };
	static uint16_t src[N], map[N * 2];
	static uint8_t keep[N];
	AreaSrc s = { .group = 0x85, .number = 4, .tw = W, .th = H, .ex = 28, .ey = 20, .tile = { src } };
	TileGrid g = { W, H, s.ex, s.ey };
	/* Immediately left of the centre line. The first map's plateau
	 * centre is (304, 204), the gap between the rooms (592, 444). */
	int from = 25 * W + 37, at = 55 * W + 73;
	for (int i = 0; i < N; ++i) src[i] = 11;
	src[from + 12 * W] = 42;
	src[from - 12 * W] = src[from + 1 - 12 * W] = 0xA000;   /* transparent, even with a palette */
	src[from - 11 * W] = 17;
	Plateau *p = plateau_learn(&s);
	assert(p);
	plateau_draw(p, &g, rooms, map, NULL);
	assert(map[at] == 42 && map[at + W] == 17);
	assert(map[at + 1] == (42 ^ 0x400));   /* clear of the stair dock */

	memset(map, 0, sizeof map);
	keep[at + W] = 1;
	map[at + W] = 7;
	map[N + at + W] = 8;
	plateau_draw(p, &g, rooms, map, keep);
	assert(map[at + W] == 7 && map[N + at + W] == 8);

	memset(map, 0, sizeof map);
	plateau_draw(p, &g, landing, map, NULL);
	assert(map[at - 3 * W] && !map[at] && !map[at + 8 * W]);
	free(p);
	s.rom = 1;
	assert(!plateau_learn(&s));
}

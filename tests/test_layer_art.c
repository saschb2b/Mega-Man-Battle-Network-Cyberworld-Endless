/* Synthetic source maps, without ROM data. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "stairs.h"
#include "tilemap.h"
#include "tiles_parts.h"

static void ramp(bool up_x, bool split) {
	static uint8_t front[256 * 256], pixels[256 * 256];
	static uint16_t back[32 * 32], top[32 * 32];
	CoordCell cells[24];
	AreaSrc a = { .tw = 32, .th = 32, .layers = 2, .tile = { back, top },
		.idx = pixels, .front = front, .sec = { NULL, cells }, .nsec = { 0, 24 } };
	for (int i = 0; i < 8; ++i)
		for (int j = 0; j < 3; ++j) {
			int x = up_x ? 52 - i * 8 : j * 8, y = up_x ? j * 8 : i * 8;
			cells[i * 3 + j] = (CoordCell){ x, y, 0, 1, 32 - i * 4, up_x ? 0x13 : 0x14 };
		}
	for (int i = 0; i < 256 * 256; ++i) pixels[i] = front[i] = 1;
	for (int i = 0; i < 32 * 32; ++i) { back[i] = 1; top[i] = 2; }
	int y0 = up_x ? 80 : 96;
	/* One corner of the tread, and a piece of scenery directly below it. */
	int x0 = up_x ? 27 : 16;
	top[y0 / 8 * 32 + x0] = 3;
	top[(y0 / 8 + 4) * 32 + x0] = 4;
	if (split) front[(y0 + 4) * 256 + (up_x ? 196 : 156)] = 0;
	StairKit kit = { 0 };
	stairs_learn(&a, 0, 0, kit, false);
	const StairTemplate *t = &kit[up_x ? STAIR_UP_NY : STAIR_UP_NX][STAIR_NARROW];
	assert(t->ok && t->front == !split);
	bool corner = false;
	for (int i = 0; i < t->ntiles; ++i) {
		const StairTile *tile = &t->tiles[i];
		assert(tile->e0 == (split ? 1 : 0));
		if (!split) assert(tile->e1 != 4);
		if (tile->e1 == 3) corner = true;
	}
	assert(corner);
	stairs_free(kit);
}

static int platform(int a, int b, const void *ctx) { return TILE_A; }

/* Two tiles share a back entry. Only one of their fronts meets the
 * neighbour as in the source. Never trade away coverage for the join. */
static void join(bool hole, bool cut) {
	uint8_t pixels[128], left[2];
	uint16_t entries[] = { 1, 2 }, map[4];
	for (int i = 0; i < 128; ++i) pixels[i] = i % 16 < 8 ? 1 : 2;
	AreaSrc src = { .tw = 2, .th = 1, .idx = pixels, .idx0 = pixels,
		.tile = { entries }, .colors = { 0, 0xFF080000, 0xFF100000 } };
	TileSeams seams = { 0 };
	seams_add(&seams, &src, false);
	TileGrid grid = { .tw = 2, .th = 1 };
	TileCand pair[3] = { 0 };
	TileClass cls[2];
	TileBook book = { .cand = pair, .n = 3, .cls = cls, .ncls = 2 };
	for (int i = 0; i < 3; ++i) {
		int phase, a, b;
		tile_class(&grid, i == 2, 0, &phase, &a, &b);
		TileCand *c = &pair[i];
		c->key = KEY(phase, 0x1FF, 0);
		c->e0 = i == 2 ? 2 : 1;
		c->e1 = i + 3;
		c->count = 3 - i;
		c->mask = i == 1 && hole ? ~(0xFull << 26) : ~0ull;
		for (int j = 0; j < 64; ++j) c->px[j] = c->e0;
		if (!i) {
			for (int j = 1; j < 7; ++j) c->px[j * 8 + 7] = 3;
			/* The replacement must leave the opposite side alone
			 * when the source has no example of that edge. */
			if (cut) c->px[8] = 3;
		}
		tiles_sides(c->px, c->mask, c->side);
	}
	qsort(pair, 3, sizeof *pair, tl_cmp_count);
	int n = 0;
	for (int i = 0; i < 3; ++i)
		if (!i || pair[i - 1].key != pair[i].key) cls[n++] = (TileClass){ pair[i].key, i };
	assert(n == 2);
	tl_find_plain(&book);
	tilemap_pick(&book, 1, &seams, &grid, platform, NULL, map, left);
	assert(map[0] == 1 && map[1] == 2 && map[2] == (hole || cut ? 3 : 4) && map[3] == 5);
	seams_free(&seams);
}

int main(void) {
	ramp(false, false);
	ramp(true, false);
	ramp(false, true);
	join(false, false);
	join(true, false);
	join(false, true);
	puts("layer art: projected and split ramps, matching edges with coverage kept");
	return 0;
}

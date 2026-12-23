/* Where Green's vegetables stand (net_games.h; docs/game/field-games.md,
 * Green's kitchen): round the Recovery Mr. Prog, whose patch they stand in
 * for, so what leads to a heal leads to them. Each needs a panel beside it
 * for MegaMan to cut from, and both a step off him, or an A meant for one
 * asks the other. */
#include "net_kitchen.h"

#include <stdlib.h>

#include "game.h"
#include "net.h"
#include "net_games.h"
#include "net_gen.h"

#define NEAR  2   /* panels from him, and from each other, at the least */
#define REACH 4   /* ... and from him at the most */
#define PATCH 2   /* the vegetables a patch is worth */

static int apart(int ax, int ay, int bx, int by) {
	int dx = abs(ax - bx), dy = abs(ay - by);
	return dx > dy ? dx : dy;
}

/* Whether panel (x, y) is floor at `level` with nobody and nothing on it */
static bool clear(int x, int y, int level) {
	if (!ng_floor_cell(x, y) || layer.level[y][x] != level || ng_reserved[y][x]) return false;
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if ((int)layer.obj[i].x == x && (int)layer.obj[i].y == y) return false;
	return true;
}

/* ... and one can stand there: a step off everybody and off the way */
static bool stands(int x, int y, int level) {
	if (!clear(x, y, level) || ng_way_band[y][x] == 2 || !ng_cell_free(x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if (apart(x, y, (int)layer.obj[i].x, (int)layer.obj[i].y) < NEAR) return false;
	for (int i = 0; i < layer.game.n; ++i)
		if (apart(x, y, layer.game.spot[i].x, layer.game.spot[i].y) < NEAR) return false;
	return true;
}

/* The next one's panel and side, nearest to the Mr. Prog at (hx, hy) */
static bool next_spot(int hx, int hy, GameSpot *out) {
	int best = 1000, level = layer.level[hy][hx];
	for (int y = hy - REACH; y <= hy + REACH; ++y)
		for (int x = hx - REACH; x <= hx + REACH; ++x) {
			if (x < 1 || y < 1 || x >= MAP_W - 1 || y >= MAP_H - 1 || !stands(x, y, level)) continue;
			for (int d = 0; d < 4; ++d) {
				int sx = x + dir_dx[d], sy = y + dir_dy[d];
				if (!clear(sx, sy, level)) continue;
				/* (cut from the side he stands on, so that MegaMan turns
				 * back to him, but not at his feet) */
				int by = apart(sx, sy, hx, hy), score = 8 * apart(x, y, hx, hy) + 2 * by + (by < NEAR ? 20 : 0) + rng_range(0, 5);
				if (score >= best) continue;
				best = score;
				*out = (GameSpot){ (uint8_t)x, (uint8_t)y, (uint8_t)d, { 0 } };
			}
		}
	return best < 1000;
}

void ng_place_kitchen(void) {
	const NetObj *cook = NULL;
	for (int i = 0; i < layer.nobj && !cook; ++i)
		if (layer.obj[i].type == OBJ_HEAL) cook = &layer.obj[i];
	if (!cook || layer.boss_layer) return;
	GameSpot p;
	while (layer.game.n < PATCH && next_spot((int)cook->x, (int)cook->y, &p)) layer.game.spot[layer.game.n++] = p;
	if (layer.game.n < PATCH) layer.game.n = 0;   /* (one is half a patch: his own stands) */
}

/* Where Green's vegetables stand (net_games.h; docs/game/field-games.md,
 * Green's kitchen): round the Recovery Mr. Prog, whose patch they stand in
 * for, so what leads to a heal leads to them. Each needs a panel beside it
 * for MegaMan to cut from, and both a step off everybody, or an A meant
 * for one asks another. */
#include "net_kitchen.h"

#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "net.h"
#include "net_games.h"
#include "net_gen.h"

#define NEAR  2   /* panels from everybody and from each other at the least */
#define REACH 8   /* steps of a walk from him at the most, */
#define FAR   24  /* ... where his platform has no room for them */
#define PATCH 2   /* the vegetables a patch is worth */

/* Each panel's steps from the Mr. Prog, -1 where a lock or a gap lies
 * between */
static int8_t walk[MAP_H][MAP_W];

static void measure_walk(const NetObj *cook) {
	static int16_t queue[MAP_W * MAP_H];
	int x = (int)cook->x, y = (int)cook->y, head = 0, tail = 0;
	memset(walk, -1, sizeof walk);
	for (int i = 0; i < layer.nblocks; ++i) walk[layer.block[i].y][layer.block[i].x] = -2;
	walk[y][x] = 0;
	queue[tail++] = (int16_t)(y * MAP_W + x);
	while (head < tail) {
		x = queue[head] % MAP_W;
		y = queue[head++] / MAP_W;
		for (int d = 0; d < 4 && walk[y][x] < FAR; ++d) {
			int nx = x + dir_dx[d], ny = y + dir_dy[d];
			if (!ng_floor_cell(nx, ny) || walk[ny][nx] != -1 || !layer_step_ok(x, y, nx, ny)) continue;
			walk[ny][nx] = (int8_t)(walk[y][x] + 1);
			queue[tail++] = (int16_t)(ny * MAP_W + nx);
		}
	}
}

static int apart(int ax, int ay, int bx, int by) {
	int dx = abs(ax - bx), dy = abs(ay - by);
	return dx > dy ? dx : dy;
}

/* Whether panel (x, y) is floor with nobody and nothing on it */
static bool clear(int x, int y) {
	if (!ng_floor_cell(x, y) || walk[y][x] <= 0 || ng_reserved[y][x]) return false;
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if ((int)layer.obj[i].x == x && (int)layer.obj[i].y == y) return false;
	return true;
}

/* ... and one can stand there: a step off everybody and off the way */
static bool stands(int x, int y) {
	if (!clear(x, y) || ng_way_band[y][x] == 2 || !ng_cell_free(x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if (apart(x, y, (int)layer.obj[i].x, (int)layer.obj[i].y) < NEAR) return false;
	for (int i = 0; i < layer.game.n; ++i)
		if (apart(x, y, layer.game.spot[i].x, layer.game.spot[i].y) < NEAR) return false;
	return true;
}

/* The next one's panel and side, the shortest walk from the cook of those
 * within `reach` steps */
static bool next_spot(const NetObj *cook, int reach, GameSpot *out) {
	int best = 1000;
	for (int y = 1; y < MAP_H - 1; ++y)
		for (int x = 1; x < MAP_W - 1; ++x) {
			if (walk[y][x] > reach || !stands(x, y)) continue;
			for (int d = 0; d < 4; ++d) {
				int sx = x + dir_dx[d], sy = y + dir_dy[d];
				if (!clear(sx, sy) || layer.level[sy][sx] != layer.level[y][x]) continue;
				/* (cut from the side he stands on, so that MegaMan turns
				 * back to him, but not at his feet) */
				int by = apart(sx, sy, (int)cook->x, (int)cook->y), score = 8 * walk[y][x] + 2 * by + (by < NEAR ? 20 : 0) + rng_range(0, 5);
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
	measure_walk(cook);
	GameSpot p;
	while (layer.game.n < PATCH && (next_spot(cook, REACH, &p) || next_spot(cook, FAR, &p))) layer.game.spot[layer.game.n++] = p;
	if (layer.game.n < PATCH) layer.game.n = 0;   /* (one is half a patch: his own stands) */
}

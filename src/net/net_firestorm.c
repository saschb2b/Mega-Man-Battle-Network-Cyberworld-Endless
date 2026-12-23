/* Where Robot Control's steel cubes stand (net_games.h;
 * docs/game/field-games.md, Behind the cube). A storm begins as MegaMan
 * comes near one, so a cube stands by the way and never in it, and its
 * lee, the panel behind it as the fire flies, is floor a few steps from
 * where he walks: there is always a cube to get behind and time for it. */
#include "net_firestorm.h"

#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "net.h"
#include "net_games.h"
#include "net_gen.h"

#define NEAR  4   /* the steps from its lee MegaMan sets a storm off at */
#define SIDE  3   /* ... and those from there to the way, at the most */
#define QUIET 7   /* the panels of walk from the arrival without one */
#define APART (2 * NEAR + 1)   /* the panels between two lees: nowhere is near both */

#define SPAN (2 * NEAR + 1)
static int8_t steps[SPAN][SPAN];   /* the walk from the middle panel, -1 past NEAR */

static void measure_steps(int x, int y) {
	int8_t qx[SPAN * SPAN], qy[SPAN * SPAN];
	int head = 0, tail = 0;
	memset(steps, -1, sizeof steps);
	steps[NEAR][NEAR] = 0;
	qx[tail] = qy[tail] = NEAR;
	++tail;
	while (head < tail) {
		int i = qx[head], j = qy[head++];
		for (int d = 0; d < 4 && steps[j][i] < NEAR; ++d) {
			int ni = i + dir_dx[d], nj = j + dir_dy[d], gx = x + ni - NEAR, gy = y + nj - NEAR;
			if (steps[nj][ni] >= 0 || !ng_floor_cell(gx, gy) || !layer_step_ok(x + i - NEAR, y + j - NEAR, gx, gy)) continue;
			steps[nj][ni] = (int8_t)(steps[j][i] + 1);
			qx[tail] = (int8_t)ni;
			qy[tail++] = (int8_t)nj;
		}
	}
}

/* The steps from the panel measured to the way, NEAR + 1 where it is not
 * near */
static int to_way(int x, int y) {
	int best = NEAR + 1;
	for (int j = 0; j < SPAN; ++j)
		for (int i = 0; i < SPAN; ++i)
			if (steps[j][i] >= 0 && steps[j][i] < best && ng_way_band[y + j - NEAR][x + i - NEAR] == 2) best = steps[j][i];
	return best;
}

/* Whether panel (x, y) is the ground floor with nobody and nothing on it */
static bool clear(int x, int y) {
	if (!ng_floor_cell(x, y) || layer.level[y][x] || ng_reserved[y][x] || ng_hushed[y][x]) return false;
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if ((int)layer.obj[i].x == x && (int)layer.obj[i].y == y) return false;
	return true;
}

/* ... and a cube can stand on it: off the way, away from everybody and
 * with nothing beside it, which it might hide; `tight`, on a floor of
 * platforms too small for that, a Mystery Data or the exit's pad it isn't
 * before */
static bool stands(int x, int y, bool tight) {
	if (!clear(x, y) || ng_way_band[y][x] == 2 || (!tight && !ng_cell_free(x, y)) || ng_near_talker(x, y) || ng_cuts_way(x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i) {
		int dx = x - (int)layer.obj[i].x, dy = y - (int)layer.obj[i].y;
		bool seen = tight && (layer.obj[i].type == OBJ_MYSTERY || layer.obj[i].type == OBJ_EXIT) && (dx < 0 || dy < 0);
		if (abs(dx) < 2 && abs(dy) < 2 && !seen) return false;
	}
	for (int i = 0; i < layer.nprops; ++i)
		if (abs(layer.props[i].x - x) < 2 && abs(layer.props[i].y - y) < 2) return false;
	return true;
}

/* Whether a storm's lee on (x, y) leaves the others' alone */
static bool apart(int x, int y) {
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		if (abs(p->x + dir_dx[p->dir] - x) + abs(p->y + dir_dy[p->dir] - y) < APART) return false;
	}
	return true;
}

/* The steps from the way to the lee of a cube on (x, y) as its fire flies
 * towards `dir`, SIDE + 1 where nobody could get there */
static int lee(int x, int y, int dir) {
	int lx = x + dir_dx[dir], ly = y + dir_dy[dir];
	if (!clear(lx, ly) || !apart(lx, ly)) return SIDE + 1;
	layer.cell[y][x] = C_SOLID;
	measure_steps(lx, ly);
	int off = to_way(lx, ly);
	layer.cell[y][x] = C_PATH;
	return off;
}

/* The best place between `from` and `to` panels of walk from the arrival:
 * its lee off the way but near it, and as many ways for its fire to come
 * as can be */
static bool best_place(int16_t walk[MAP_H][MAP_W], int from, int to, bool tight, GameSpot *out) {
	int best = -1;
	for (int y = 2; y < MAP_H - 2; ++y)
		for (int x = 2; x < MAP_W - 2; ++x) {
			if (walk[y][x] < from || walk[y][x] >= to || !stands(x, y, tight)) continue;
			int ways[4], n = 0, score = rng_range(0, 3);
			for (int d = 0; d < 4; ++d) {
				int off = lee(x, y, d);
				if (off > SIDE) continue;
				ways[n++] = d;
				score += off == 0 ? 1 : 5 - off;
			}
			int dir = n ? ways[rng_range(0, n - 1)] : 0;
			if (!n || score <= best) continue;
			best = score;
			*out = (GameSpot){ (uint8_t)x, (uint8_t)y, (uint8_t)dir, { 0 } };
		}
	return best >= 0;
}

void ng_place_firestorm(int want) {
	static int16_t walk[MAP_H][MAP_W];
	ng_walk_from((int)layer.obj[0].x, (int)layer.obj[0].y, walk);
	int far = QUIET;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (ng_way_band[y][x] == 2 && walk[y][x] > far) far = walk[y][x];
	/* (a stretch of the way each, then anywhere for those left, and one at the least) */
	for (int k = 0; k <= 2 * want && layer.game.n < want; ++k) {
		GameSpot p;
		int from = k < want ? QUIET + (far - QUIET) * k / want : QUIET, to = k < want ? QUIET + (far - QUIET) * (k + 1) / want : MAP_W * MAP_H;
		if (k == 2 * want && layer.game.n) break;
		if (!best_place(walk, from, to, k == 2 * want, &p)) continue;
		layer.cell[p.y][p.x] = C_SOLID;
		layer.game.spot[layer.game.n++] = p;
	}
}

int layer_fire_near(int x, int y) {
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		int lx = p->x + dir_dx[p->dir], ly = p->y + dir_dy[p->dir];
		if (abs(x - lx) + abs(y - ly) > NEAR) continue;
		measure_steps(lx, ly);
		if (steps[y - ly + NEAR][x - lx + NEAR] >= 0) return i;
	}
	return -1;
}

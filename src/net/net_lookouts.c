/* Where the Undernet's lookouts stand (net_games.h; docs/game/field-games.md,
 * The Undernet's lookouts). One is a line of sight first and a Navi second:
 * his post is chosen for the walk his line lies along, as a straight run
 * across a line is over before he has seen anything (docs/rom/field-games.md:
 * 20 frames in it, and a run crosses a panel in 16). The walks are those a
 * layer is for: to the exit, and off it to whatever stands there, a
 * Mystery Data's above all. He is no wall, but nobody has to walk through
 * him, and he turns to a side with less of a walk, so there is always a
 * moment to pass. */
#include "net_lookouts.h"

#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "net.h"
#include "net_games.h"
#include "net_gen.h"

#define SIGHT  4   /* the panels one sees at most, BN6's longest */
#define APART  5   /* the panels between two of them */
#define QUIET  7   /* the panels of walk from the arrival nobody watches */
#define FEW    3   /* the lookouts a layer has at the least, where its floor has any post for them */

static const int step[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };   /* (DIR_*'s) */

/* Each panel's walk from the arrival, -1 where there is none; and how much
 * of the layer's walking goes over it, 0 none */
static int16_t walk[MAP_H][MAP_W];
static uint8_t busy[MAP_H][MAP_W];

static void measure_walk(void) {
	static int16_t queue[MAP_W * MAP_H];
	memset(walk, -1, sizeof walk);
	int x = (int)layer.obj[0].x, y = (int)layer.obj[0].y, head = 0, tail = 0;
	walk[y][x] = 0;
	queue[tail++] = (int16_t)(y * MAP_W + x);
	while (head < tail) {
		x = queue[head] % MAP_W;
		y = queue[head++] / MAP_W;
		for (int d = 0; d < 4; ++d) {
			int nx = x + step[d][0], ny = y + step[d][1];
			if (!ng_floor_cell(nx, ny) || walk[ny][nx] >= 0) continue;
			walk[ny][nx] = (int16_t)(walk[y][x] + 1);
			queue[tail++] = (int16_t)(ny * MAP_W + nx);
		}
	}
}

/* The walk to (x, y) from the way, or from the arrival, weighed `worth` */
static void walk_to(int x, int y, int worth) {
	while (walk[y][x] > 0 && ng_way_band[y][x] != 2) {
		if (busy[y][x] < worth) busy[y][x] = (uint8_t)worth;
		int d = 0;
		while (d < 4 && (!ng_floor_cell(x + step[d][0], y + step[d][1]) || walk[y + step[d][1]][x + step[d][0]] != walk[y][x] - 1)) ++d;
		if (d == 4) return;
		x += step[d][0];
		y += step[d][1];
	}
}

static void measure_traffic(void) {
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) busy[y][x] = ng_way_band[y][x] == 2 && walk[y][x] > 0 ? 3 : 0;
	for (int i = 1; i < layer.nobj; ++i)
		walk_to((int)layer.obj[i].x, (int)layer.obj[i].y, layer.obj[i].type != OBJ_MYSTERY ? 1 : layer.obj[i].param ? 3 : 2);
}

/* Whether a look may rest on panel (x, y): not where MegaMan comes in, nor
 * where he stands to talk to somebody or on the way out, busy with a box
 * or a choice; nor past what stands there. */
static bool watchable(int x, int y, int level) {
	if (!ng_floor_cell(x, y) || layer.level[y][x] != level || walk[y][x] < QUIET || ng_reserved[y][x]) return false;
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i) {
		int dx = abs((int)layer.obj[i].x - x), dy = abs((int)layer.obj[i].y - y);
		if (dx > 1 || dy > 1) continue;
		if (layer.obj[i].type != OBJ_MYSTERY || (!dx && !dy)) return false;
	}
	return true;
}

/* What a post's line holds, no longer worth another's */
static void hold(const GameSpot *s) {
	for (int k = 1; k <= s->reach[s->dir]; ++k) busy[s->y + step[s->dir][1] * k][s->x + step[s->dir][0] * k] = 0;
}

/* The panels one at (x, y) sees towards `d`; the walking that goes over
 * them into *worth, the panels of it into *held */
static int sight(int x, int y, int d, int *worth, int *held) {
	int n = 0;
	*worth = *held = 0;
	while (n < SIGHT) {
		int nx = x + step[d][0] * (n + 1), ny = y + step[d][1] * (n + 1);
		if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || !watchable(nx, ny, layer.level[y][x])) break;
		*worth += busy[ny][nx];
		*held += busy[ny][nx] > 0;
		++n;
	}
	return n;
}

/* Whether one can stand on (x, y): off the way itself, with a walk round
 * him, clear of everybody else */
static bool stands(int x, int y) {
	if (walk[y][x] < QUIET || ng_way_band[y][x] == 2 || !ng_cell_free(x, y) || ng_hushed[y][x]) return false;
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if (abs((int)layer.obj[i].x - x) <= 1 && abs((int)layer.obj[i].y - y) <= 1) return false;
	for (int i = 0; i < layer.game.n; ++i)
		if (abs(layer.game.spot[i].x - x) + abs(layer.game.spot[i].y - y) < APART) return false;
	return !ng_near_talker(x, y) && !ng_cuts_way(x, y);
}

typedef struct { int score; GameSpot spot; } Post;

/* The best post between `from` and `to` panels of walk from the arrival,
 * its line on `along` panels of a walk at the least */
static Post best_post(int from, int to, int along) {
	Post best = { 0, { 0 } };
	for (int y = 1; y < MAP_H - 1; ++y)
		for (int x = 1; x < MAP_W - 1; ++x) {
			if (!ng_floor_cell(x, y) || walk[y][x] < from || walk[y][x] >= to || !stands(x, y)) continue;
			for (int d = 0; d < 4; ++d) {
				int worth, held, n = sight(x, y, d, &worth, &held);
				if (held < along) continue;
				int score = worth * 4 + rng_range(1, 6);
				if (score <= best.score) continue;
				best.score = score;
				best.spot = (GameSpot){ (uint8_t)x, (uint8_t)y, (uint8_t)d, { GAME_BLIND, GAME_BLIND, GAME_BLIND, GAME_BLIND } };
				best.spot.reach[d] = (uint8_t)n;
			}
		}
	return best;
}

/* Where he turns from his line and back: the side with least of a walk on
 * it, the panels he sees there whatever they are */
static void turn_away(GameSpot *s) {
	int best = -1000, side = 0, seen = 0;
	for (int k = 1; k < 4; ++k) {
		int d = (s->dir + k) % 4, worth, held, n = sight(s->x, s->y, d, &worth, &held);
		int score = -worth * 4 + (k == 2 ? 0 : 3) + rng_range(0, 3);   /* (a quarter turn before a half one) */
		if (score <= best) continue;
		best = score;
		side = d;
		seen = n;
	}
	s->reach[side] = (uint8_t)seen;
}

void ng_place_lookouts(int want) {
	measure_walk();
	measure_traffic();
	int far = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (busy[y][x] && walk[y][x] > far) far = walk[y][x];
	/* (a stretch of the walks each, his line along one and not across it;
	 * what a stretch has no post for, anywhere; and where the floor has too
	 * few such posts, one whose line a walk crosses) */
	for (int pass = 0; pass < 3; ++pass)
		for (int k = 0, most = pass < 2 ? want : FEW; k < want && layer.game.n < most; ++k) {
			int from = pass ? QUIET : QUIET + (far - QUIET) * k / want, to = pass ? MAP_W * MAP_H : QUIET + (far - QUIET) * (k + 1) / want;
			Post p = best_post(from, to, pass < 2 ? 2 : 1);
			if (p.score <= 0) continue;
			turn_away(&p.spot);
			hold(&p.spot);
			layer.game.spot[layer.game.n++] = p.spot;
		}
}

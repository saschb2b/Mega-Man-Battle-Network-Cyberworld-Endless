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

#include "game.h"
#include "net.h"
#include "net_games.h"
#include "net_gen.h"
#include "net_shapes.h"
#include "net_traffic.h"

#define SIGHT  4   /* the panels one sees at most, BN6's longest */
#define APART  5   /* the panels between two of them */
#define FEW    3   /* the lookouts a layer has at the least, where its floor has any post for them */

/* What a post's line holds, no longer worth another's */
static void hold(const GameSpot *s) {
	for (int k = 1; k <= s->reach[s->dir]; ++k) ng_busy[s->y + dir_dy[s->dir] * k][s->x + dir_dx[s->dir] * k] = 0;
}

/* The panels one at (x, y) sees towards `d`; the walking that goes over
 * them into *worth, the panels of it into *held */
static int sight(int x, int y, int d, int *worth, int *held) {
	int n = 0;
	*worth = *held = 0;
	while (n < SIGHT) {
		int nx = x + dir_dx[d] * (n + 1), ny = y + dir_dy[d] * (n + 1);
		if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || !ng_open_panel(nx, ny, layer.level[y][x])) break;
		*worth += ng_busy[ny][nx];
		*held += ng_busy[ny][nx] > 0;
		++n;
	}
	return n;
}

/* Whether one can stand on (x, y): off the way itself, with a walk round
 * him, clear of everybody else */
static bool stands(int x, int y) {
	if (ng_walk[y][x] < TRAFFIC_QUIET || ng_way_band[y][x] == 2 || !ng_cell_free(x, y) || ng_hushed[y][x]) return false;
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
			if (!ng_floor_cell(x, y) || ng_walk[y][x] < from || ng_walk[y][x] >= to || !stands(x, y)) continue;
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
	int far = ng_measure_traffic();
	/* (a stretch of the walks each, his line along one and not across it;
	 * what a stretch has no post for, anywhere; and where the floor has too
	 * few such posts, one whose line a walk crosses) */
	for (int pass = 0; pass < 3; ++pass)
		for (int k = 0, most = pass < 2 ? want : FEW; k < want && layer.game.n < most; ++k) {
			int from = pass ? TRAFFIC_QUIET : TRAFFIC_QUIET + (far - TRAFFIC_QUIET) * k / want, to = pass ? MAP_W * MAP_H : TRAFFIC_QUIET + (far - TRAFFIC_QUIET) * (k + 1) / want;
			Post p = best_post(from, to, pass < 2 ? 2 : 1);
			if (p.score <= 0) continue;
			turn_away(&p.spot);
			hold(&p.spot);
			layer.game.spot[layer.game.n++] = p.spot;
		}
}

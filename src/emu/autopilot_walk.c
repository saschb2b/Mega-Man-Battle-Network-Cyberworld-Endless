/* The autopilot's walk: over a layer's panels by the shortest path, breadth
 * first on its grid and around whoever stands on them, over a town's or a
 * house's ground straight at the place, the pad held in straight stretches
 * either way (pad_walk.h). */
#include "autopilot.h"

#include "bn6.h"
#include "bn6_fields.h"
#include "director_hold.h"
#include "emu.h"
#include "net.h"
#include "netmap.h"
#include "pad_walk.h"

/* a solid object (a talker), or a piece of the area's game, stands on the panel */
static bool blocked(int x, int y) {
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].solid && (int)layer.obj[i].x == x && (int)layer.obj[i].y == y) return true;
	return autopilot_game_blocks(x, y);
}

/* A walk's next step: the panel after his, the pad's way there, and whether
 * the path keeps it to the end */
typedef struct { int x, y, way; bool straight; } Step;

/* A panel's four neighbours and the way to each: the grid's x is the world's
 * Y, its y the world's -X */
static const struct { int x, y, way; } neighbours[4] = { { 1, 0, 3 }, { -1, 0, 7 }, { 0, 1, 5 }, { 0, -1, 1 } };

/* The panel each one was reached from, -1 where a search hasn't been; its
 * first is its own */
static int16_t prev[MAP_H][MAP_W];

/* The first step of the path found to (tx, ty), read back from there */
static Step first_step(int tx, int ty) {
	Step to = { tx, ty, WAY_NONE, true };
	for (int c = ty * MAP_W + tx, p; (p = prev[c / MAP_W][c % MAP_W]) != c; c = p) {
		int dx = c % MAP_W - p % MAP_W, dy = c / MAP_W - p / MAP_W, was = to.way;
		for (int k = 0; k < 4; ++k) if (neighbours[k].x == dx && neighbours[k].y == dy) to.way = neighbours[k].way;
		to.x = c % MAP_W;
		to.y = c / MAP_W;
		if (was != WAY_NONE && was != to.way) to.straight = false;
	}
	return to;
}

/* The path from (sx, sy) to (tx, ty), its first step into *to. Of the
 * shortest ones the one that keeps on the way he walks (`way`): the panel
 * straight ahead is looked at first, or a wide floor's path went down it in
 * stairs, a turn a panel. */
static bool search(int sx, int sy, int tx, int ty, bool avoid, int way, Step *to) {
	static int16_t q[MAP_W * MAP_H];
	int ahead = 0;
	for (int k = 0; k < 4; ++k) if (neighbours[k].way == way) ahead = k;
	for (int y = 0; y < MAP_H; ++y) for (int x = 0; x < MAP_W; ++x) prev[y][x] = -1;
	int h = 0, t = 0;
	q[t++] = (int16_t)(sy * MAP_W + sx);
	prev[sy][sx] = (int16_t)(sy * MAP_W + sx);
	while (h < t) {
		int c = q[h++], x = c % MAP_W, y = c / MAP_W;
		if (x == tx && y == ty) break;
		for (int k = 0; k < 4; ++k) {
			int ax = x + neighbours[(ahead + k) % 4].x, ay = y + neighbours[(ahead + k) % 4].y;
			if (ax < 0 || ay < 0 || ax >= MAP_W || ay >= MAP_H || prev[ay][ax] >= 0 || layer.cell[ay][ax] != C_PATH || (avoid && blocked(ax, ay) && (ax != tx || ay != ty)) ||
				!layer_step_ok(x, y, ax, ay))
				continue;
			prev[ay][ax] = (int16_t)c;
			q[t++] = (int16_t)(ay * MAP_W + ax);
		}
	}
	if (prev[ty][tx] < 0) return false;
	*to = first_step(tx, ty);
	return true;
}

/* The next step towards (tx, ty): around talkers when possible, else past
 * them (MegaMan fits beside one on a panel). */
static bool next_step(int sx, int sy, int tx, int ty, int way, Step *to) {
	return search(sx, sy, tx, ty, true, way, to) || search(sx, sy, tx, ty, false, way, to);
}

/* The walk he is on */
static PadWalk walk = PAD_WALK_NONE;

uint32_t autopilot_walk_held(void) { return way_keys(walk.way); }

uint32_t autopilot_walk_to(int px, int py, int wx, int wy) { return walk_free(&walk, wx - px, wy - py, 2); }

/* (a path of one stretch is walked on its middle from the start, as nothing
 * on the way brings him there) */
uint32_t autopilot_walk_floor(int px, int py, int ex, int ey) {
	enum { LAST = 3, BESIDE = 8 };   /* units beside the middle he may walk */
	int cx, cy, mx, my;
	Step to = { ex, ey, WAY_NONE, true };
	bool on = netmap_panel(px, py, &cx, &cy) && cx >= 0 && cy >= 0 && cx < MAP_W && cy < MAP_H && next_step(cx, cy, ex, ey, walk.way, &to);
	netmap_world(on ? cx : to.x, on ? cy : to.y, &mx, &my);
	if (to.way == WAY_NONE) return autopilot_walk_to(px, py, mx, my);
	return walk_panels(&walk, px - mx, py - my, to.way, to.straight ? LAST : BESIDE);
}

/* (a Mystery Data, an NPC, a corner: taken, then each way tried in turn.
 * Not while BN6 holds him: a layer began with a dance to the side and back,
 * as the arrival's words had held him that long) */
bool autopilot_walk_stuck(int px, int py, uint32_t *keys) {
	static int last_x, last_y, still, unstick, tries;
	still = px == last_x && py == last_y && !bn6_held() ? still + 1 : 0;
	last_x = px; last_y = py;
	if (still > 45) { still = 0; unstick = 30; ++tries; }
	if (unstick <= 0) return false;
	--unstick;
	walk = (PadWalk)PAD_WALK_NONE;
	*keys = unstick > 24 ? (unstick & 1 ? KEY_A : 0) : way_keys(tries % WAYS);
	return true;
}

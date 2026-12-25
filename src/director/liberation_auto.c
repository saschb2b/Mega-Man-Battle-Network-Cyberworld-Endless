/* The test autopilot on a liberation's board (liberation.h, emu/autopilot.c):
 * a scripted run to the Darkloid. Each phase it liberates the dark panel
 * that brings it nearest the next target (the nearest DarkHole standing,
 * then the Darkloid; a barrier's key where a barrier walls them off), from the clean panel nearest it beside that one,
 * walking there as a player walks MegaMan (the pad, BN6's walk), turning
 * to face it and pressing A; fights a guardian or the Darkloid it faces;
 * passes below two fifths of its HP. Each Navi of the team in his turn,
 * as play passes on. Its presses a frame apart. */
#include "liberation.h"

#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "emu.h"
#include "netmap.h"
#include "liberation_bonus.h"
#include "liberation_state.h"
#include "liberation_team.h"
#include "pad_walk.h"

static const int dirs[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
/* ... as the pad's ways go (pad_walk.h: the grid's x is the world's Y, its y the world's -X) */
static const int ways[4] = { 3, 5, 7, 1 };

/* The walk of the Navi in play, held in straight stretches */
static PadWalk pad = PAD_WALK_NONE;

/* The panels' cost to the target: the dark panels a walk from each
 * liberates on its way there (lib_cost_map: barriers shut; the keys of
 * the barriers before the sealed one where nothing else is reached) */
static int16_t cost[MAP_H][MAP_W];

/* (CYBERWORLD_AUTOPILOT_ROUTE, a test's: the sealed region's route first,
 * its key while its barrier stands, then the route, as the board's own
 * cost map to a target where the Darkloid would stand; docs/game/liberation/special-routes.md,
 * Special routes) */
static bool route_target(void) {
	static int want = -1;
	static LibBoard t;
	if (want < 0) want = getenv("CYBERWORLD_AUTOPILOT_ROUTE") != NULL;
	if (!want || LB.route_found || !LB.b.sealed) return false;
	bool shut = false;
	int tx = -1, ty = -1;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) shut |= LB.b.kind[y][x] == LIB_BAR && LB.b.item[y][x] == LB.b.sealed;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			int it = LB.b.item[y][x];
			if (LB.b.kind[y][x] == LIB_ITEM && (shut ? (it & 15) == LIB_GOT_KEY && it >> 4 == LB.b.sealed : (it & 15) == LIB_GOT_ROUTE)) { tx = x; ty = y; }
		}
	if (tx < 0) return false;
	t = LB.b;
	t.nholes = 0;
	t.boss_x = tx;
	t.boss_y = ty;
	lib_cost_map(&t, cost, false);
	return true;
}

static void cost_from_target(void) {
	if (route_target()) return;
	lib_cost_map(&LB.b, cost, false);
	if (cost[LB.my][LB.mx] >= 0x7F00) lib_cost_map(&LB.b, cost, true);
}

/* Where to stand and which way to face: the clean panel the walk reaches
 * (from MegaMan's, over clean panels) beside the best panel to take, into
 * (*sx, *sy); the first step's way there into *step (-1 there already) */
static bool plan(int *face, int *step, int *sx, int *sy) {
	static int16_t walk[MAP_H][MAP_W], first[MAP_H][MAP_W];
	static uint16_t q[MAP_W * MAP_H];
	memset(walk, 0xFF, sizeof walk);
	int head = 0, tail = 0, best = 1 << 30, bx = -1, by = -1, bf = 0;
	walk[LB.my][LB.mx] = 0;
	first[LB.my][LB.mx] = -1;
	q[tail++] = (uint16_t)(LB.my * MAP_W + LB.mx);
	/* (straight ahead looked at first: of two ways as long, the one that turns him least) */
	int ahead = 0;
	for (int d = 0; d < 4; ++d) if (ways[d] == pad.way) ahead = d;
	while (head < tail) {
		int c = q[head++], x = c % MAP_W, y = c / MAP_W;
		for (int k = 0; k < 4; ++k) {
			int d = (ahead + k) % 4, nx = x + dirs[d][0], ny = y + dirs[d][1];
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H) continue;
			int u = lib_unit_at(nx, ny);
			bool bonus = u < 0 && LB.b.kind[ny][nx] == LIB_BONUS;
			bool unit = u >= 0, take = (u > 0) || (u == 0 && !lib_holes_left(&LB.b)) || (u < 0 && lib_liberable(&LB.b, nx, ny)) || bonus;
			/* (a BonusPanel first where it is near: BN5's, free and no action spent) */
			int score = bonus && walk[y][x] < 8 ? walk[y][x] : take ? cost[ny][nx] * 64 + walk[y][x] : 1 << 30;
			if (score < best) { best = score; bx = x; by = y; bf = d; }
			if (walk[ny][nx] >= 0 || !lib_walkable(&LB.b, nx, ny) || unit || bonus) continue;
			walk[ny][nx] = (int16_t)(walk[y][x] + 1);
			first[ny][nx] = first[y][x] < 0 ? (int16_t)d : first[y][x];
			q[tail++] = (uint16_t)(ny * MAP_W + nx);
		}
	}
	if (bx < 0) return false;
	*face = bf;
	*step = first[by][bx];
	*sx = bx;
	*sy = by;
	return true;
}

bool lib_auto_stand(int *x, int *y, int *face) {
	int step;
	cost_from_target();
	return plan(face, &step, x, y);
}

/* How far he stands from the middle of panel (x, y) */
static void beside(int x, int y, int *ox, int *oy) {
	int wx, wy;
	netmap_world(x, y, &wx, &wy);
	*ox = bn6_player_x() - wx;
	*oy = bn6_player_y() - wy;
}

/* From his panel on toward its neighbour `d` of dirs: onto it as his way
 * goes, or at his stand until he faces it, round as at a corner */
static uint32_t onward(int d) {
	enum { BESIDE = 6 };   /* units beside the panels' middle he may walk */
	int ox, oy;
	beside(LB.mx, LB.my, &ox, &oy);
	return walk_panels(&pad, ox, oy, ways[d], BESIDE);
}

/* At his stand, facing panel `d` of dirs, and not short of its middle */
static bool stands(int d) {
	int ox, oy;
	beside(LB.mx, LB.my, &ox, &oy);
	return LB.tx == LB.mx + dirs[d][0] && LB.ty == LB.my + dirs[d][1] && oy * dirs[d][0] - ox * dirs[d][1] > -2;
}

/* The menu's line to take: a Cross Navi's command where it can be taken
 * (MagnetBarrier where a unit's reach covers him), else Liberation,
 * passing below two fifths of his HP */
static int menu_want(void) {
	int k = lib_in_play(), command = lib_mate_command(k);
	if (LB.can[LIB_CMD_LONGSWRD] && command >= LIB_DO_NAPALM && (command != LIB_DO_MAGNET || lib_threat(&LB.b, LB.mx, LB.my) > 0)) return LIB_CMD_LONGSWRD;
	return LB.can[LIB_CMD_LIBERATE] && lib_mate_hp(k) * 5 > lib_mate_max(k) * 2 ? LIB_CMD_LIBERATE : LIB_CMD_PASS;
}

/* The flier at his stand: onto the plain dark panel he would face, flying
 * over it (the pad's way there), 0 where it is none */
static uint32_t fly_onto(int face) {
	int x = LB.mx + dirs[face][0], y = LB.my + dirs[face][1];
	if (LB.b.kind[y][x] != LIB_DARK || lib_unit_at(x, y) >= 0) return 0;
	int ox, oy;
	beside(x, y, &ox, &oy);
	uint32_t on = walk_free(&pad, -ox, -oy, 4);
	return on ? on : way_keys(ways[face]);
}

uint32_t lib_auto_keys(int frame) {
	/* (a BonusPanel's roulette: A as soon as it is heard) */
	if (lib_bonus_spinning()) return frame & 1 ? 0 : KEY_A;
	/* (the team picked on arrival: the one it opens on) */
	if (LB.step == LIB_STEP_PICK) return frame & 1 ? 0 : KEY_START;
	if (LB.step == LIB_STEP_MENU) {
		if (frame & 1) return 0;   /* (a press, then a frame up) */
		return LB.menu == menu_want() ? KEY_A : KEY_DOWN;
	}
	if (LB.step != LIB_STEP_MOVE) return 0;
	/* (BombLiberation's flier over a plain dark panel: his command) */
	bool flier = lib_mate_command(lib_in_play()) == LIB_DO_BOMB && LB.op > 0;
	if (flier && LB.b.kind[LB.my][LB.mx] == LIB_DARK && lib_unit_at(LB.mx, LB.my) < 0) return frame & 1 ? 0 : KEY_A;
	cost_from_target();
	int face, step, sx, sy;
	if (!plan(&face, &step, &sx, &sy)) return 0;
	uint32_t over = flier && step < 0 ? fly_onto(face) : 0;
	if (over) return over;
	if (step < 0 && stands(face)) return frame & 1 ? 0 : KEY_A;
	return onward(step < 0 ? face : step);
}

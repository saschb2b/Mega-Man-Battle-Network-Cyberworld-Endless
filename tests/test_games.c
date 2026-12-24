/* The areas' games (net_games.h): the layers that play one, and where a
 * layer's lookouts, its vegetables, its steel cubes, its EvilSpirits, and
 * Sky's rounds, batteries and switches stand. See docs/game/field-games.md. */
#include "test_games.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cross_tricks.h"
#include "game.h"
#include "map_bodies.h"
#include "net_blackout.h"
#include "net_firestorm.h"
#include "net_games.h"
#include "net_gen.h"
#include "net_spirits.h"
#include "run.h"

enum { SEEDS = 60, QUIET = 7, APART = 5, SIGHT = 4 };
static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static const int step[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };

/* ---- which layers ---- */

static void chosen(bool *weekly) {
	memset(&run, 0, sizeof run);
	run.seed = 0x5EED;
	for (int d = 1; d <= CYCLE_LAYERS; ++d) {
		int biome = biome_for_depth(d), want = is_boss_depth(d) ? GAME_NONE : biome == BIOME_UNDERNET ? GAME_LOOKOUTS :
			biome == BIOME_GREEN || biome == BIOME_GREEN_HP ? GAME_KITCHEN : biome == BIOME_ROBOT_COMP ? GAME_FIRESTORM : biome == BIOME_SKY ? GAME_BLACKOUT :
			d >= CYCLE_LAYERS - 3 ? GAME_SPIRITS : GAME_NONE;
		CHECK(layer_game(d, biome, LAYER_NORMAL) == want, "layer %d plays %s", d, layer_game_name(layer_game(d, biome, LAYER_NORMAL)));
	}
	CHECK(layer_game(5, BIOME_UNDERNET, LAYER_UNDERNET) == GAME_LOOKOUTS, "a fork's Undernet has its lookouts");
	CHECK(layer_game(14, BIOME_UNDERNET, LAYER_BACK) == GAME_LOOKOUTS, "... and a layer walked back");
	/* (above a Nest, wherever the run's lies) */
	CHECK(layer_game(2 * CYCLE_LAYERS - 3, BIOME_GRAVEYARD, LAYER_NORMAL) == GAME_SPIRITS && !layer_game(7, BIOME_CENTRAL, LAYER_NORMAL), "the endless net is haunted at its seventh layer");
	run.mode = RUN_SHORT;
	CHECK(layer_game(7, BIOME_CENTRAL, LAYER_NORMAL) == GAME_SPIRITS && layer_game(8, BIOME_SEASIDE, LAYER_NORMAL) == GAME_SPIRITS, "no spirits above the short net's Nest");
	CHECK(!layer_game(5, BIOME_CENTRAL, LAYER_NORMAL) && !layer_game(9, BIOME_CENTRAL, LAYER_NORMAL), "spirits an act early, or on the guardian's layer");
	CHECK(layer_game(8, BIOME_GREEN, LAYER_NORMAL) == GAME_KITCHEN && layer_game(8, BIOME_UNDERNET, LAYER_UNDERNET) == GAME_LOOKOUTS, "spirits in the place of an area's own game");
	run.mode = RUN_ENDLESS;
	static const int others[] = { LAYER_SECRET, LAYER_GLITCH, LAYER_CROSSTALK };
	for (int i = 0; i < 3; ++i) CHECK(!layer_game(13, BIOME_UNDERNET, others[i]), "a game on a layer of kind %d", others[i]);
	*weekly = true;
	CHECK(!layer_game(13, BIOME_UNDERNET, LAYER_NORMAL), "a game on the week's dive, whose battles a crew shares");
	*weekly = false;
	run.extras_off = 1 << EXTRA_GAMES;
	CHECK(!layer_game(13, BIOME_UNDERNET, LAYER_NORMAL), "a game with Area games off");
	run.extras_off = 0;
	/* (the vegetables stand in for a patch: not where there are as many as
	 * asked for, nor where a request forbids one) */
	run.helpers = HELP_HEALS;
	CHECK(!layer_game(5, BIOME_GREEN, LAYER_NORMAL), "vegetables beside the Heals helper");
	run.helpers = 0;
	run.job = (Job){ .kind = JOB_VOW, .state = JOB_TAKEN, .depth = 4 };
	CHECK(jobs_vow_holds(&run.job, 5) && !layer_game(5, BIOME_GREEN, LAYER_NORMAL), "vegetables under a vow to take no patch");
	run.job = (Job){ 0 };
}

/* ---- the lookouts ---- */

static int walk[MAP_H][MAP_W];

static void measure_walk(void) {
	static int queue[MAP_W * MAP_H];
	int x = (int)layer.obj[0].x, y = (int)layer.obj[0].y, n = 0;
	memset(walk, -1, sizeof walk);
	walk[y][x] = 0;
	queue[n++] = y * MAP_W + x;
	for (int i = 0; i < n; ++i)
		for (int d = 0; d < 4; ++d) {
			x = queue[i] % MAP_W + step[d][0];
			y = queue[i] / MAP_W + step[d][1];
			if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H || layer.cell[y][x] != C_PATH || walk[y][x] >= 0) continue;
			walk[y][x] = walk[queue[i] / MAP_W][queue[i] % MAP_W] + 1;
			queue[n++] = y * MAP_W + x;
		}
}

static void lookout(int i, unsigned seed, int depth) {
	const GameSpot *p = &layer.game.spot[i];
	CHECK(layer.cell[p->y][p->x] == C_PATH && walk[p->y][p->x] >= QUIET, "seed %u, layer %d: lookout %d stands %d panels of walk in", seed, depth, i, walk[p->y][p->x]);
	CHECK(ng_way_band[p->y][p->x] != 2, "seed %u, layer %d: lookout %d stands on the way itself", seed, depth, i);
	for (int k = 0; k < layer.nobj; ++k)
		CHECK(abs((int)layer.obj[k].x - p->x) > 1 || abs((int)layer.obj[k].y - p->y) > 1, "seed %u, layer %d: lookout %d beside object %d", seed, depth, i, k);
	for (int k = 0; k < i; ++k)
		CHECK(abs(layer.game.spot[k].x - p->x) + abs(layer.game.spot[k].y - p->y) >= APART, "seed %u, layer %d: lookouts %d and %d together", seed, depth, k, i);
	int ways = 0;
	for (int d = 0; d < 4; ++d) {
		if (p->reach[d] == GAME_BLIND) continue;
		++ways;
		CHECK(p->reach[d] <= SIGHT, "seed %u, layer %d: lookout %d sees %d panels", seed, depth, i, p->reach[d]);
		for (int k = 1; k <= p->reach[d]; ++k) {
			int x = p->x + step[d][0] * k, y = p->y + step[d][1] * k;
			CHECK(layer.cell[y][x] == C_PATH && layer.level[y][x] == layer.level[p->y][p->x] && walk[y][x] >= QUIET,
				"seed %u, layer %d: lookout %d watches no floor, another height or the arrival", seed, depth, i);
		}
	}
	/* (a line to keep and one side to turn to, so there is always a moment to pass) */
	CHECK(ways == 2 && p->reach[p->dir] >= 1 && p->reach[p->dir] != GAME_BLIND, "seed %u, layer %d: lookout %d looks %d ways", seed, depth, i, ways);
}

/* (the map's build may change any floor but a post, the panels round it
 * and the line kept; the side he turns to is cut to what is left) */
static void settled(const LayerKit *kit) {
	static uint8_t keep[MAP_H][MAP_W];
	run.seed = 0x5EED;
	layer_generate(run.seed ^ 14u, 14, BIOME_UNDERNET, LAYER_NORMAL, kit);
	LayerGame made = layer.game;
	layer_settle_game();
	CHECK(!memcmp(&made, &layer.game, sizeof made), "lookouts cut on the floor they were made for");
	memset(keep, 0, sizeof keep);
	layer_keep_game(keep);
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (!keep[y][x]) layer.cell[y][x] = C_VOID;
	layer_settle_game();
	for (int i = 0; i < made.n; ++i) {
		const GameSpot *was = &made.spot[i], *is = &layer.game.spot[i];
		CHECK(layer.cell[is->y][is->x] == C_PATH && is->reach[is->dir] == was->reach[was->dir], "lookout %d lost his post or his line", i);
		for (int d = 0; d < 4; ++d)
			for (int k = 1; is->reach[d] != GAME_BLIND && k <= is->reach[d]; ++k)
				CHECK(layer.cell[is->y + step[d][1] * k][is->x + step[d][0] * k] == C_PATH, "lookout %d sees over no floor", i);
	}
}

static void lookouts(const LayerKit *kit) {
	static Layer with;
	int layers = 0, stand = 0;
	for (unsigned s = 1; s <= SEEDS; ++s) {
		static const struct { int depth, kind; } on[] = { { 13, LAYER_NORMAL }, { 14, LAYER_NORMAL }, { 5, LAYER_UNDERNET }, { 32, LAYER_NORMAL } };
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		for (int k = 0; k < 4; ++k) {
			int depth = on[k].depth;
			layer_generate(run.seed ^ (uint32_t)depth, depth, BIOME_UNDERNET, on[k].kind, kit);
			CHECK(layer.game.kind == GAME_LOOKOUTS && layer.game.n >= 1 && layer.game.n <= GAME_SPOTS, "seed %u, layer %d: %d lookouts", s, depth, layer.game.n);
			measure_walk();
			for (int i = 0; i < layer.game.n; ++i) lookout(i, s, depth);
			++layers;
			stand += layer.game.n;
			/* (placed last, on numbers of their own: the same layer without them) */
			with = layer;
			run.extras_off = 1 << EXTRA_GAMES;
			layer_generate(run.seed ^ (uint32_t)depth, depth, BIOME_UNDERNET, on[k].kind, kit);
			run.extras_off = 0;
			CHECK(!layer.game.kind && !layer.game.n, "seed %u, layer %d: lookouts with Area games off", s, depth);
			CHECK(!memcmp(with.cell, layer.cell, sizeof layer.cell) && with.nobj == layer.nobj && !memcmp(with.obj, layer.obj, (size_t)layer.nobj * sizeof *layer.obj),
				"seed %u, layer %d: more than the lookouts changed without them", s, depth);
		}
	}
	CHECK(stand >= layers * 3, "%d lookouts on %d layers", stand, layers);
	settled(kit);
	layer_make_dark = true;
	layer_generate(0x5EED, 14, BIOME_UNDERNET, LAYER_NORMAL, kit);
	layer_make_dark = false;
	CHECK(!layer.game.kind, "lookouts on a dark layer, whose board fills it");
}

/* ---- the vegetables ---- */

static int apart(int ax, int ay, int bx, int by) {
	int dx = abs(ax - bx), dy = abs(ay - by);
	return dx > dy ? dx : dy;
}

static int far;   /* (the vegetables more than five panels from him) */

static void vegetable(int i, const NetObj *cook, unsigned seed, int depth) {
	const GameSpot *p = &layer.game.spot[i];
	int x = p->x + step[p->dir][0], y = p->y + step[p->dir][1];
	CHECK(layer.cell[p->y][p->x] == C_PATH && layer.cell[y][x] == C_PATH, "seed %u, layer %d: vegetable %d or its side is over no floor", seed, depth, i);
	CHECK(layer.level[p->y][p->x] == layer.level[y][x], "seed %u, layer %d: vegetable %d and its side on two heights", seed, depth, i);
	CHECK(ng_way_band[p->y][p->x] != 2, "seed %u, layer %d: vegetable %d stands on the way", seed, depth, i);
	CHECK(apart(p->x, p->y, (int)cook->x, (int)cook->y) <= 24, "seed %u, layer %d: vegetable %d far from its Mr. Prog", seed, depth, i);
	far += apart(p->x, p->y, (int)cook->x, (int)cook->y) > 5;
	for (int k = 0; k < layer.nobj; ++k) {
		CHECK(apart(p->x, p->y, (int)layer.obj[k].x, (int)layer.obj[k].y) > 1, "seed %u, layer %d: vegetable %d beside object %d", seed, depth, i, k);
		CHECK((int)layer.obj[k].x != x || (int)layer.obj[k].y != y, "seed %u, layer %d: object %d where vegetable %d is cut from", seed, depth, k, i);
	}
	for (int k = 0; k < i; ++k)
		CHECK(apart(layer.game.spot[k].x, layer.game.spot[k].y, p->x, p->y) > 1, "seed %u, layer %d: vegetables %d and %d together", seed, depth, k, i);
}

static void kitchens(const LayerKit *kit) {
	static Layer with;
	int layers = 0, cooked = 0;
	for (unsigned s = 1; s <= 2 * SEEDS; ++s) {
		static const struct { int depth, biome, kind; } on[] = { { 4, BIOME_GREEN, LAYER_NORMAL }, { 5, BIOME_GREEN, LAYER_NORMAL }, { 5, BIOME_GREEN_HP, LAYER_NORMAL },
			{ 8, BIOME_GREEN_HP, LAYER_BACK }, { 29, BIOME_GREEN, LAYER_NORMAL } };
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		for (int k = 0; k < 5; ++k) {
			int depth = on[k].depth, biome = on[k].biome, kind = on[k].kind;
			uint32_t seed = run.seed ^ (uint32_t)depth;
			layer_generate(seed, depth, biome, kind, kit);
			const NetObj *cook = NULL;
			for (int i = 0; i < layer.nobj; ++i)
				if (layer.obj[i].type == OBJ_HEAL) cook = &layer.obj[i];
			CHECK(layer.game.kind == (cook ? GAME_KITCHEN : GAME_NONE) && layer.game.n == (cook ? 2 : 0), "seed %u, layer %d of area %d: %d vegetables%s", s, depth, biome, layer.game.n,
				cook ? "" : " and no Mr. Prog");
			CHECK(!(layer_holds(seed, depth, biome, kind) & HOLDS_KITCHEN) == !cook, "seed %u, layer %d: the fork reads another kitchen than there is", s, depth);
			++layers;
			cooked += cook != NULL;
			for (int i = 0; cook && i < layer.game.n; ++i) vegetable(i, cook, s, depth);
			with = layer;
			run.extras_off = 1 << EXTRA_GAMES;
			layer_generate(seed, depth, biome, kind, kit);
			run.extras_off = 0;
			CHECK(!memcmp(with.cell, layer.cell, sizeof layer.cell) && with.nobj == layer.nobj && !memcmp(with.obj, layer.obj, (size_t)layer.nobj * sizeof *layer.obj),
				"seed %u, layer %d: more than the vegetables changed without them", s, depth);
		}
	}
	CHECK(cooked * 2 > layers, "%d kitchens on %d layers", cooked, layers);
	CHECK(far * 20 < cooked * 2, "%d vegetables of %d stand far from their Mr. Prog", far, 2 * cooked);
}

/* ---- the steel cubes ---- */

/* (`walk` measured with the cubes on the floor) */
static void cube(int i, unsigned seed, int depth) {
	const GameSpot *p = &layer.game.spot[i];
	int x = p->x + step[p->dir][0], y = p->y + step[p->dir][1], near = 0;
	CHECK(layer.cell[p->y][p->x] == C_SOLID && walk[y][x] >= 0, "seed %u, layer %d: cube %d is no wall or nobody gets behind it", seed, depth, i);
	CHECK(!layer.level[p->y][p->x] && !layer.level[y][x], "seed %u, layer %d: cube %d or its lee is on raised floor, which the fire flies under", seed, depth, i);
	CHECK(ng_way_band[p->y][p->x] != 2, "seed %u, layer %d: cube %d stands on the way", seed, depth, i);
	CHECK(layer_fire_near((int)layer.obj[0].x, (int)layer.obj[0].y) < 0, "seed %u, layer %d: a storm where MegaMan arrives", seed, depth);
	for (int gy = 0; gy < MAP_H; ++gy)
		for (int gx = 0; gx < MAP_W; ++gx) near += ng_way_band[gy][gx] == 2 && layer.cell[gy][gx] == C_PATH && layer_fire_near(gx, gy) == i;
	CHECK(near > 0, "seed %u, layer %d: cube %d is too far from the way to be met", seed, depth, i);
	for (int k = 0; k < layer.nobj; ++k) {
		int ox = (int)layer.obj[k].x, oy = (int)layer.obj[k].y, t = layer.obj[k].type;
		bool seen = apart(p->x, p->y, ox, oy) > 1 || ((t == OBJ_MYSTERY || t == OBJ_EXIT) && (p->x < ox || p->y < oy));
		CHECK(seen && (ox != x || oy != y), "seed %u, layer %d: cube %d hides object %d, or its lee is taken", seed, depth, i, k);
	}
	/* (far enough apart that one storm over, MegaMan does not stand in reach of another) */
	for (int k = 0; k < i; ++k) {
		const GameSpot *q = &layer.game.spot[k];
		CHECK(abs(q->x + step[q->dir][0] - x) + abs(q->y + step[q->dir][1] - y) > 8, "seed %u, layer %d: cubes %d and %d together", seed, depth, k, i);
	}
}

static void cubes(const LayerKit *kit) {
	static Layer with;
	static int round_them[MAP_H][MAP_W];
	int stand = 0, full = 0;
	for (unsigned s = 1; s <= 2 * SEEDS; ++s) {
		static const struct { int depth, kind; } on[] = { { 4, LAYER_NORMAL }, { 5, LAYER_NORMAL }, { 26, LAYER_NORMAL }, { 7, LAYER_BACK } };
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		for (int k = 0; k < 4; ++k) {
			int depth = on[k].depth, most = k ? 3 : 1;
			uint32_t seed = run.seed ^ (uint32_t)depth;
			layer_generate(seed, depth, BIOME_ROBOT_COMP, on[k].kind, kit);
			CHECK(layer.game.kind == GAME_FIRESTORM && layer.game.n >= 1 && layer.game.n <= most, "seed %u, layer %d: %d cubes", s, depth, layer.game.n);
			CHECK(layer_holds(seed, depth, BIOME_ROBOT_COMP, on[k].kind) & HOLDS_FIRE, "seed %u, layer %d: the fork reads no fire", s, depth);
			measure_walk();
			for (int i = 0; i < layer.game.n; ++i) cube(i, s, depth);
			stand += layer.game.n;
			full += most;
			with = layer;
			memcpy(round_them, walk, sizeof walk);
			run.extras_off = 1 << EXTRA_GAMES;
			layer_generate(seed, depth, BIOME_ROBOT_COMP, on[k].kind, kit);
			run.extras_off = 0;
			measure_walk();
			for (int i = 0; i < with.game.n; ++i) {
				const GameSpot *p = &with.game.spot[i];
				CHECK(layer.cell[p->y][p->x] == C_PATH, "seed %u, layer %d: cube %d on no floor of the layer's", s, depth, i);
				layer.cell[p->y][p->x] = C_SOLID;
				walk[p->y][p->x] = -1;
			}
			CHECK(!memcmp(with.cell, layer.cell, sizeof layer.cell) && with.nobj == layer.nobj && !memcmp(with.obj, layer.obj, (size_t)layer.nobj * sizeof *layer.obj),
				"seed %u, layer %d: more than the cubes changed without them", s, depth);
			int cut = 0;
			for (int y = 0; y < MAP_H; ++y)
				for (int x = 0; x < MAP_W; ++x) cut += walk[y][x] >= 0 && round_them[y][x] < 0;
			CHECK(!cut, "seed %u, layer %d: the cubes cut %d panels off", s, depth, cut);
		}
	}
	CHECK(stand * 3 >= full * 2, "%d cubes stand of %d", stand, full);
}

/* ---- the rounds, and what is left in the dark ---- */

/* (no panel of a round is within one of (x, y)) */
static bool off_rounds(int x, int y, int before) {
	uint8_t at[ROUND_PANELS][2];
	for (int i = 0; i < before && layer.game.spot[i].what == SKY_ROUND; ++i)
		for (int n = layer_round_panels(&layer.game.spot[i], at); n-- > 0;)
			if (apart(at[n][0], at[n][1], x, y) < 2) return false;
	return true;
}

static void patrol(int i, unsigned seed, int depth) {
	const GameSpot *p = &layer.game.spot[i];
	static uint8_t his[MAP_H][MAP_W];
	uint8_t at[ROUND_PANELS][2];
	RoundLeg leg[4];
	int n = layer_round_panels(p, at), legs = layer_round_legs(p, leg), x = p->x, y = p->y;
	for (int k = 0; k < legs; ++k) {
		x += step[leg[k].dir][0] * leg[k].panels;
		y += step[leg[k].dir][1] * leg[k].panels;
	}
	CHECK(n >= 3 && x == p->x && y == p->y, "seed %u, layer %d: round %d of %d panels ends at %d %d", seed, depth, i, n, x, y);
	memset(his, 0, sizeof his);
	for (int k = 0; k < n; ++k) {
		x = at[k][0];
		y = at[k][1];
		his[y][x] = 1;
		CHECK(layer.cell[y][x] == C_PATH && layer.level[y][x] == layer.level[p->y][p->x] && walk[y][x] >= QUIET,
			"seed %u, layer %d: round %d goes over no floor, another height or the arrival", seed, depth, i);
		CHECK(off_rounds(x, y, i), "seed %u, layer %d: round %d beside another", seed, depth, i);
		for (int o = 0; o < layer.nobj; ++o) CHECK((int)layer.obj[o].x != x || (int)layer.obj[o].y != y, "seed %u, layer %d: round %d over object %d", seed, depth, i, o);
	}
	/* (where he goes along with the way there is floor beside him to let him by) */
	for (int k = 0; k + 1 < n; ++k) {
		int ax = at[k][0], ay = at[k][1], bx = at[k + 1][0], by = at[k + 1][1], sides = 0;
		if (ng_way_band[ay][ax] != 2 || ng_way_band[by][bx] != 2) continue;
		for (int s = -1; s <= 1; s += 2) {
			int dx = (by - ay) * s, dy = (bx - ax) * s;
			sides += layer.cell[ay + dy][ax + dx] == C_PATH && layer.cell[by + dy][bx + dx] == C_PATH && !his[ay + dy][ax + dx] && !his[by + dy][bx + dx];
		}
		CHECK(sides, "seed %u, layer %d: round %d fills the way at %d %d", seed, depth, i, ax, ay);
	}
}

static void lit(int i, unsigned seed, int depth) {
	const GameSpot *p = &layer.game.spot[i];
	const char *name = p->what == SKY_BATTERY ? "battery" : "switch";
	CHECK(layer.cell[p->y][p->x] == C_PATH && walk[p->y][p->x] >= QUIET, "seed %u, layer %d: %s %d is over no floor or at the arrival", seed, depth, name, i);
	CHECK(off_rounds(p->x, p->y, i), "seed %u, layer %d: %s %d on a round", seed, depth, name, i);
	for (int k = 0; k < layer.nobj; ++k)
		CHECK(apart(p->x, p->y, (int)layer.obj[k].x, (int)layer.obj[k].y) > 1, "seed %u, layer %d: %s %d beside object %d", seed, depth, name, i, k);
}

/* (the map's build keeps every panel of a round) */
static void rounds_kept(void) {
	static uint8_t keep[MAP_H][MAP_W];
	uint8_t at[ROUND_PANELS][2];
	memset(keep, 0, sizeof keep);
	layer_keep_game(keep);
	for (int i = 0; i < layer.game.n && layer.game.spot[i].what == SKY_ROUND; ++i)
		for (int n = layer_round_panels(&layer.game.spot[i], at); n-- > 0;) CHECK(keep[at[n][1]][at[n][0]], "a round's panel may lose its floor");
}

static void rounds(const LayerKit *kit) {
	static Layer with;
	int walkers = 0, layers = 0, dark = 0, few = 0;
	for (unsigned s = 1; s <= 2 * SEEDS; ++s) {
		static const struct { int depth, kind; } on[] = { { 4, LAYER_NORMAL }, { 5, LAYER_NORMAL }, { 27, LAYER_NORMAL }, { 7, LAYER_BACK } };
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		for (int k = 0; k < 4; ++k) {
			int depth = on[k].depth, has[3] = { 0 };
			uint32_t seed = run.seed ^ (uint32_t)depth;
			layer_generate(seed, depth, BIOME_SKY, on[k].kind, kit);
			CHECK(layer.game.kind == GAME_BLACKOUT && layer.game.level == (depth != 4), "seed %u, layer %d: %s", s, depth, layer_game_name(layer.game.kind));
			CHECK(layer_holds(seed, depth, BIOME_SKY, on[k].kind) & (layer.game.level ? HOLDS_BLACKOUT : HOLDS_PATROLS), "seed %u, layer %d: the fork reads no rounds", s, depth);
			measure_walk();
			for (int i = 0; i < layer.game.n; ++i) {
				int what = layer.game.spot[i].what;
				CHECK(i == 0 || what >= layer.game.spot[i - 1].what, "seed %u, layer %d: a round after what lies there", s, depth);
				++has[what];
				if (what == SKY_ROUND) patrol(i, s, depth);
				else lit(i, s, depth);
			}
			rounds_kept();
			CHECK(has[SKY_ROUND] >= 1 && has[SKY_ROUND] <= 3 + layer.game.level, "seed %u, layer %d: %d rounds", s, depth, has[SKY_ROUND]);
			CHECK(layer.game.level ? has[SKY_BATTERY] >= 1 && has[SKY_BATTERY] <= 2 && has[SKY_SWITCH] <= 2 : !has[SKY_BATTERY] && !has[SKY_SWITCH],
				"seed %u, layer %d: %d batteries and %d switches", s, depth, has[SKY_BATTERY], has[SKY_SWITCH]);
			walkers += has[SKY_ROUND];
			++layers;
			dark += layer.game.level;
			few += layer.game.level && (has[SKY_BATTERY] < 2 || !has[SKY_SWITCH]);
			with = layer;
			run.extras_off = 1 << EXTRA_GAMES;
			layer_generate(seed, depth, BIOME_SKY, on[k].kind, kit);
			run.extras_off = 0;
			CHECK(!memcmp(with.cell, layer.cell, sizeof layer.cell) && with.nobj == layer.nobj && !memcmp(with.obj, layer.obj, (size_t)layer.nobj * sizeof *layer.obj),
				"seed %u, layer %d: more than the rounds changed without them", s, depth);
		}
	}
	CHECK(walkers >= layers * 3, "%d rounds on %d layers", walkers, layers);
	CHECK(few * 20 < dark, "%d of %d dark layers short of a battery or without a switch", few, dark);
}

/* ---- the EvilSpirits ---- */

/* the floor MegaMan gets to past the spirits of `level` */
static int reached(const uint8_t level[GAME_SPOTS]) {
	int n = 0;
	for (int i = 0; i < layer.game.n; ++i) layer.cell[layer.game.spot[i].y][layer.game.spot[i].x] = level[i] ? C_SOLID : C_PATH;
	measure_walk();
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) n += walk[y][x] >= 0;
	return n;
}

/* The strikes a field was made from, one after another: MegaMan gets to
 * each past whoever still hovers there, it leaves nobody beside him to bite
 * him, and the last one leaves nobody at all. */
static void field(unsigned seed, int depth) {
	const LayerGame *g = &layer.game;
	const SoulStrike *way;
	uint8_t level[GAME_SPOTS] = { 0 }, used[4] = { 0 };
	int n = layer_soul_way(&way), floor = reached(level);
	for (int i = 0; i < g->n; ++i) {
		const GameSpot *p = &g->spot[i];
		CHECK(walk[p->y][p->x] >= 0 && ng_way_band[p->y][p->x] != 2 && !layer.level[p->y][p->x], "seed %u, layer %d: spirit %d is off the floor or on the way", seed, depth, i);
		CHECK(p->what >= 1 && p->what <= (g->level ? 3 : 1), "seed %u, layer %d: spirit %d of level %d", seed, depth, i, p->what);
		for (int k = 0; k < layer.nobj; ++k)
			CHECK(apart(p->x, p->y, (int)layer.obj[k].x, (int)layer.obj[k].y) > (layer.obj[k].type != OBJ_MYSTERY), "seed %u, layer %d: spirit %d beside object %d", seed, depth, i, k);
		level[i] = p->what;
	}
	CHECK(reached(level) == floor - g->n, "seed %u, layer %d: the spirits cut floor off", seed, depth);
	for (int k = 0; k < n; ++k) {
		const SoulStrike *s = &way[k];
		CHECK(reached(level) && walk[s->y][s->x] >= 0, "seed %u, layer %d: no way to strike %d", seed, depth, k);
		CHECK(!layer_soul_strike(s, level), "seed %u, layer %d: strike %d leaves one beside MegaMan", seed, depth, k);
		++used[s->weapon & 3];
	}
	for (int i = 0; i < g->n; ++i) CHECK(!level[i], "seed %u, layer %d: spirit %d is left", seed, depth, i);
	for (int w = 0; w < 4; ++w) CHECK(g->strikes[w] == used[w] + (w == SOUL_KNIFE), "seed %u, layer %d: %d strikes with weapon %d", seed, depth, g->strikes[w], w);
	reached(level);
}

static void spirits(const LayerKit *kit) {
	static Layer with;
	static uint8_t keep[MAP_H][MAP_W];
	int layers = 0, without = 0, bites, hard[2] = { 0 }, fields[2] = { 0 };
	for (unsigned s = 1; s <= SEEDS; ++s) {
		static const struct { int depth, mode, biome; } on[] = { { 7, RUN_SHORT, BIOME_CENTRAL }, { 8, RUN_SHORT, BIOME_SEASIDE }, { 16, RUN_ENDLESS, BIOME_GRAVEYARD }, { 17, RUN_ENDLESS, BIOME_GRAVEYARD } };
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		for (int k = 0; k < 4; ++k) {
			int depth = on[k].depth, biome = on[k].biome;
			uint32_t seed = run.seed ^ (uint32_t)depth;
			const SoulStrike *way;
			run.mode = (uint8_t)on[k].mode;
			layer_generate(seed, depth, biome, LAYER_NORMAL, kit);
			CHECK(layer_holds(seed, depth, biome, LAYER_NORMAL) & HOLDS_SPIRITS, "seed %u, layer %d: the fork reads no spirits", s, depth);
			++layers;
			without += !layer.game.kind;
			if (!layer.game.kind) continue;
			CHECK(layer.game.kind == GAME_SPIRITS && layer.game.level == (k & 1), "seed %u, layer %d: %s", s, depth, layer_game_name(layer.game.kind));
			field(s, depth);
			memset(keep, 0, sizeof keep);
			layer_keep_game(keep);
			for (int i = layer_soul_way(&way); i-- > 0;) CHECK(keep[way[i].y][way[i].x], "seed %u, layer %d: strike %d may lose its floor", s, depth, i);
			++fields[layer.game.level];
			hard[layer.game.level] += layer_soul_rash(&bites) > 0;
			with = layer;
			run.extras_off = 1 << EXTRA_GAMES;
			layer_generate(seed, depth, biome, LAYER_NORMAL, kit);
			run.extras_off = 0;
			CHECK(!memcmp(with.cell, layer.cell, sizeof layer.cell) && with.nobj == layer.nobj && !memcmp(with.obj, layer.obj, (size_t)layer.nobj * sizeof *layer.obj),
				"seed %u, layer %d: more than the spirits changed without them", s, depth);
		}
	}
	CHECK(without * 40 <= layers, "%d of %d layers above a Nest have no spirits", without, layers);
	CHECK(hard[0] * 20 <= fields[0] && hard[1] * 4 >= fields[1], "the biggest strike each time leaves some of %d of %d first fields, %d of %d second ones", hard[0], fields[0],
		hard[1], fields[1]);
}

/* What MegaMan can touch from where he stands keeps its place among BN6's
 * bodies (his furthest spot is 8 ahead of him and 8 wide, and he runs 2 a
 * frame), what stands two panels off loses it. */
static void bodies(void) {
	static const int radius[] = { 4, 8, 10, 20 };
	for (int i = 0; i < 4; ++i) {
		int r = radius[i], touch = r + 8 + 8 + 2;
		CHECK(!map_body_far(touch, -touch, r) && !map_body_far(0, touch, r), "a body %d wide is let go within MegaMan's reach", r);
		CHECK(map_body_far(64 + r, 0, r) && map_body_far(3, -64 - r, r), "a body %d wide keeps its place two panels off", r);
	}
}

/* A Cross has its trick with one game alone, the run's own Cross and one
 * won from the last guardian alike, and a Soul run has none. */
static void crosses(void) {
	static const struct { int navi, game; const char *name; } has[] = {
		{ 1, GAME_FIRESTORM, "HeatCross" }, { 2, GAME_BLACKOUT, "ElecCross" }, { 3, GAME_KITCHEN, "SlashCross" }, { 4, GAME_LOOKOUTS, "EraseCross" },
		{ 6, GAME_FIRESTORM, "SpoutCross" }, { 7, GAME_KITCHEN, "TomahawkCross" }, { 8, GAME_BLACKOUT, "TenguCross" }, { 10, GAME_LOOKOUTS, "DustCross" },
	};
	memset(&run, 0, sizeof run);
	run.depth = 4;
	for (int form = 0; form < RUN_FORMS; ++form)
		for (int navi = 0; navi <= RUN_CROSS_NAVIS; ++navi)
			for (int game = 0; game < GAME_KINDS; ++game) {
				run.form = (uint8_t)form;
				run.cross = (uint8_t)(form == RUN_FORM_MIX ? navi : 0);
				run.cross_held = (uint16_t)(form == RUN_FORM_CROSS && navi ? 1u << (navi - 1) : 0);
				const char *want = NULL, *got = cross_trick(game);
				for (size_t i = 0; run_form_crosses() && i < sizeof has / sizeof *has; ++i)
					if (has[i].navi == navi && has[i].game == game) want = has[i].name;
				CHECK(want ? got && !strcmp(want, got) : !got, "form %d, Cross %d and %s: %s, not %s", form, navi, layer_game_name(game), got ? got : "none",
					want ? want : "none");
			}
	memset(&run, 0, sizeof run);
}

int test_games(const LayerKit *kit, bool *weekly) {
	Run before = run;
	chosen(weekly);
	crosses();
	lookouts(kit);
	kitchens(kit);
	cubes(kit);
	rounds(kit);
	spirits(kit);
	bodies();
	run = before;
	return failures;
}

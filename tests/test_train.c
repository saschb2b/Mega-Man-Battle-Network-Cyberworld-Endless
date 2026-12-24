/* ChargeMan's train (run_train.c, net_train.c): where it stops, and that
 * every course it runs can be driven with all four faces green. The ride
 * here is BN6's own as docs/rom/field-games.md has it: the course's script
 * read byte by byte, the engine 4 frames on its way to the next track and
 * deaf for 8, a charge of 80, a Mettaur that hops every 40. And where
 * ChargeMan and his board stand at an exit (net_station.c). */
#include "test_games.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_train.h"
#include "game.h"
#include "net_train.h"
#include "run.h"

enum { SEEDS = 400, PIECES = 24, ENGINE = 60, EDGE = 300, PAST = -32, NO_CHARGE = 1, NO_KEYS = 2 };
static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

typedef struct { bool here, touched; int what, tile, track, was, timer; } Piece;
typedef struct {
	const uint8_t *script;
	int at, waits, tiles;             /* the script's place, the tiles it waits, those gone */
	int gone, speed, aim, gain;       /* 24.8, 8.8 */
	int track, counts_on, changing;   /* the track the engine goes to, the one it is met on */
	int charge, rams, spared, angry, most, left, frames;
	bool arrived, over;
	Piece piece[PIECES];
} Ride;

static void come_up(Ride *r, int what, int track, int hop) {
	int n = 0;
	for (int i = 0; i < PIECES; ++i) n += r->piece[i].here;
	if (++n > r->most) r->most = n;
	for (int i = 0; i < PIECES; ++i)
		if (!r->piece[i].here) {
			r->piece[i] = (Piece){ .here = true, .what = what, .tile = r->tiles, .track = track, .was = hop, .timer = 4 };
			return;
		}
}

static int half(const uint8_t *b) { return b[0] | b[1] << 8; }

static void read_course(Ride *r, int hop) {
	for (;;) {
		const uint8_t *b = r->script + r->at;
		int len = 1;
		switch (b[0]) {
		case BN6_COURSE_END: r->over = true; return;
		case BN6_COURSE_ARRIVE: r->arrived = true; break;
		case BN6_COURSE_TILES:
			if (r->waits < 0) r->waits = b[1];
			if (r->waits > 0) return;
			r->waits = -1;
			len = 2;
			break;
		case BN6_COURSE_UNTIL:
			if (r->speed != half(b + 1)) return;
			len = 3;
			break;
		case BN6_COURSE_SPEED: r->aim = half(b + 1); r->gain = half(b + 3); len = 5; break;
		case BN6_COURSE_PIECE: come_up(r, b[1], b[2], hop); len = 3; break;
		case BN6_COURSE_DARK: case BN6_COURSE_LIGHT: case BN6_COURSE_GOAL: break;
		default: CHECK(false, "a command %02x in a course", b[0]); r->over = true; return;
		}
		r->at += len;
	}
}

static int piece_x(const Ride *r, const Piece *p) { return EDGE - ((r->gone >> 8) - p->tile * 40); }

static TrainView seen(const Ride *r) {
	TrainView v = { .way = (uint32_t)r->gone, .speed = r->rams ? 0x400 : r->speed, .track = r->track, .lacks = BN6_TRAIN_FULL - r->charge,
		.deaf = r->changing > 0 || r->arrived, .met_x = EDGE };
	for (int i = 0; i < PIECES; ++i) {
		const Piece *p = &r->piece[i];
		int x = piece_x(r, p) - ENGINE;
		if (!p->here || p->touched || p->what != BN6_COURSE_METTAUR || x < -40 || x >= v.met_x) continue;
		v.met = true;
		v.met_x = x;
		v.met_on = p->track;
		v.met_to = p->track != 1 ? 1 : 2 - p->was;
		v.met_in = p->timer;
	}
	return v;
}

static void drive(Ride *r, int keys) {
	if (r->changing > 0 && --r->changing == 4) r->counts_on = r->track;
	if (r->arrived || r->changing > 0) return;
	if (!r->rams) {
		if (keys & TRAIN_KEY_HOLD) r->charge += r->charge < BN6_TRAIN_FULL;
		else {
			if (r->charge == BN6_TRAIN_FULL) r->rams = 60;
			r->charge = 0;
		}
	}
	int to = r->track - !!(keys & TRAIN_KEY_UP) + !!(keys & TRAIN_KEY_DOWN);
	if (to == r->track || to < 0 || to > 2) return;
	r->track = to;
	r->changing = 8;
}

static void roll_on(Ride *r) {
	if (!r->rams) {
		if (r->speed < r->aim) r->speed = r->speed + r->gain < r->aim ? r->speed + r->gain : r->aim;
		else r->speed = r->speed - r->gain > r->aim ? r->speed - r->gain : r->aim;
	}
	int before = (r->gone >> 8) / 40;
	r->gone += r->rams ? 0x400 : r->speed;
	int tiles = (r->gone >> 8) / 40 - before;
	r->tiles += tiles;
	if (r->waits > 0) r->waits -= tiles;
	for (int i = 0; i < PIECES; ++i) {
		Piece *p = &r->piece[i];
		if (!p->here) continue;
		if (p->what == BN6_COURSE_METTAUR && !p->touched && --p->timer < 0) {
			int on = p->track;
			p->track = on != 1 ? 1 : 2 - p->was;
			p->was = on;
			p->timer = 39;
		}
		if (piece_x(r, p) >= PAST) continue;
		p->here = false;
		if (p->what != BN6_COURSE_PASSENGER || p->touched) continue;
		++r->angry;
		++r->left;
	}
}

static void meet(Ride *r) {
	if (r->spared) --r->spared;
	for (int i = 0; i < PIECES; ++i) {
		Piece *p = &r->piece[i];
		int x = piece_x(r, p) - ENGINE;
		if (!p->here || p->touched || p->track != r->counts_on || x > 40 || x < -40) continue;
		p->touched = true;
		if (p->what == BN6_COURSE_PASSENGER || r->rams || r->spared) continue;
		++r->angry;
		r->spared = 120;
		r->charge = 0;
	}
	if (r->rams && !--r->rams) r->speed = 0x400;
}

/* The ride to its end, by the driver who knows it: as he leaves A alone
 * (NO_CHARGE), or sleeps (NO_KEYS). The passengers angered. */
static int ride(Ride *r, const TrainCourse *c, const uint8_t *script, int hop, int how) {
	int8_t way[TRAIN_TILES];
	memset(r, 0, sizeof *r);
	r->script = script;
	r->waits = -1;
	r->track = r->counts_on = 1;
	CHECK(train_course_way(c, way), "a course of tier %d without a way", c->tier);
	for (; r->frames < 4000 && !r->over && r->angry < BN6_TRAIN_FACES; ++r->frames) {
		read_course(r, hop);
		TrainView v = seen(r);
		int keys = how & NO_KEYS ? 0 : train_drive(c, way, &v);
		drive(r, how & NO_CHARGE ? keys & ~TRAIN_KEY_HOLD : keys);
		roll_on(r);
		meet(r);
	}
	return r->angry;
}

static void courses(int tier) {
	static Ride r;
	TrainCourse c;
	uint8_t script[TRAIN_BYTES];
	int most = 0, bytes = 0, asleep = 0, waiting = 0, frames = 0;
	for (uint32_t s = 0; s < SEEDS; ++s) {
		train_course(&c, 0x1D872B41u * (s + 1), 4 + 3 * (int)(s % 5), tier);
		int n = train_script(&c, script), here = 0;
		if (n > bytes) bytes = n;
		CHECK(c.goal + 1 < TRAIN_TILES && c.dark > 0 && c.light > c.dark && c.walls == 1 + (tier == 2), "course %u of tier %d: %d tiles", s, tier, c.goal);
		for (int t = 0; t < TRAIN_TILES; ++t)
			for (int k = 0; k < TRAIN_TRACKS; ++k) here += c.piece[t][k] == TRAIN_PASSENGER;
		waiting += here;
		CHECK(here >= 5, "course %u of tier %d: %d passengers", s, tier, here);
		for (int hop = 0; hop <= 2; hop += 2) {
			CHECK(ride(&r, &c, script, hop, 0) == 0 && r.over && r.arrived, "course %u of tier %d, a Mettaur off to %d: %d angry, %d of them left behind", s, tier, 2 - hop, r.angry, r.left);
			if (r.most > most) most = r.most;
			frames += r.frames;
			CHECK(ride(&r, &c, script, hop, NO_CHARGE) == c.walls && r.arrived, "course %u of tier %d without a charge: %d angry at %d walls", s, tier, r.angry, c.walls);
		}
		asleep += ride(&r, &c, script, 0, NO_KEYS) < BN6_TRAIN_FACES;
	}
	/* (five are the train's own, one its charge's) */
	CHECK(most + 6 <= BN6_TRAIN_PIECES_MOST, "tier %d: %d pieces at once", tier, most);
	CHECK(bytes <= TRAIN_BYTES, "tier %d: a script of %d bytes", tier, bytes);
	CHECK(asleep * 50 <= SEEDS, "tier %d: %d of %d courses drive themselves", tier, asleep, SEEDS);
	printf("  the train, tier %d: %d tiles to the GOAL in %d seconds, %d.%d passengers a ride, %d pieces at once, %d bytes at the most\n", tier, c.goal, frames / SEEDS / 120, waiting / SEEDS,
		waiting * 10 / SEEDS % 10, most, bytes);
}

static void stops(void) {
	for (int mode = RUN_ENDLESS; mode <= RUN_SHORT; ++mode) {
		int at[20] = { 0 };
		for (uint32_t s = 0; s < 600; ++s) {
			memset(&run, 0, sizeof run);
			run.mode = (uint8_t)mode;
			run.seed = 0x9E3779B9u * (s + 1);
			for (int loop = 0; loop < (mode == RUN_SHORT ? 1 : 3); ++loop) {
				int n = 0;
				for (int p = 1; p <= (mode == RUN_SHORT ? 11 : CYCLE_LAYERS); ++p) {
					int d = loop * CYCLE_LAYERS + p;
					if (!run_train_at(d)) continue;
					++n;
					++at[p];
					CHECK((p - 1) % 3 == 0 && p > 3 && p < 18, "the train at layer %d", d);
					CHECK(!run_glitch_at(d) && !run_crosstalk_at(d), "the train at layer %d, another way's", d);
				}
				CHECK(n == 1, "%d trains in cycle %d of run %u", n, loop, s);
			}
		}
		for (int p = 4; p <= (mode == RUN_SHORT ? 7 : 16); p += 3) CHECK(at[p] > 100, "the train stops at layer %d in %d cycles", p, at[p]);
	}
	run.extras_off = 1 << EXTRA_GAMES;
	int n = 0;
	for (int d = 1; d < 60; ++d) n += run_train_at(d);
	CHECK(!n, "%d trains with Area games off", n);
	memset(&run, 0, sizeof run);
}

/* ChargeMan and his board on the layer just made: one of him, by the pad
 * and off the way, the board in the void behind */
static bool stands(uint32_t s, int depth) {
	const NetObj *he = NULL, *pad = NULL;
	int n = 0;
	for (int i = 0; i < layer.nobj; ++i) {
		if (layer.obj[i].type == OBJ_TRAIN) { he = &layer.obj[i]; ++n; }
		if (layer.obj[i].type == OBJ_EXIT) pad = &layer.obj[i];
	}
	CHECK(n == 1 && pad, "layer %d of run %u: %d stops", depth, s, n);
	CHECK(layer_npcs() <= LAYER_NPC_MAX, "layer %d of run %u: %d NPCs", depth, s, layer_npcs());
	if (n != 1 || !pad) return false;
	int x = (int)he->x, y = (int)he->y, faces = he->param & ~TRAIN_BOARD_ALONE;
	CHECK(he->solid == !(he->param & TRAIN_BOARD_ALONE), "layer %d of run %u: nobody there to walk into", depth, s);
	CHECK(layer.cell[y][x] == C_PATH && !layer.level[y][x], "layer %d of run %u: he is off the ground", depth, s);
	CHECK(layer.cell[y - (faces == FACES_Y)][x - (faces == FACES_X)] == C_VOID, "layer %d of run %u: his board on the floor", depth, s);
	CHECK(abs(x - (int)pad->x) + abs(y - (int)pad->y) >= 2, "layer %d of run %u: he stands before the pad", depth, s);
	CHECK(!he->solid || !layer_on_way(x, y), "layer %d of run %u: he stands in the way", depth, s);
	for (int i = 0; i < layer.nobj && he->solid; ++i)
		CHECK(&layer.obj[i] == he || !layer.obj[i].solid || abs((int)layer.obj[i].x - x) > 1 || abs((int)layer.obj[i].y - y) > 1, "layer %d of run %u: another beside him", depth, s);
	return he->solid;
}

/* His stop at every exit he can have, in every area, and the floor the
 * same without him */
static void stations(const LayerKit *kit) {
	static uint8_t floor[MAP_H][MAP_W];
	int with = 0, all = 0;
	for (uint32_t s = 0; s < 40; ++s)
		for (int act = 1; act <= 5; ++act) {
			memset(&run, 0, sizeof run);
			run.seed = 0x9E3779B9u * (s + 1);
			int depth = 3 * act + 1;
			run.depth = depth;
			run_debug_train = 1;
			layer_generate(run.seed ^ (uint32_t)depth, depth, (int)(s + 7 * (uint32_t)act) % BIOME_NEST, LAYER_NORMAL, kit);
			with += stands(s, depth);
			++all;
			memcpy(floor, layer.cell, sizeof floor);
			run_debug_train = -1;
			layer_generate(run.seed ^ (uint32_t)depth, depth, (int)(s + 7 * (uint32_t)act) % BIOME_NEST, LAYER_NORMAL, kit);
			for (int i = 0; i < layer.nobj; ++i) CHECK(layer.obj[i].type != OBJ_TRAIN, "layer %d of run %u: he waits for no train", depth, s);
			CHECK(!memcmp(floor, layer.cell, sizeof floor), "layer %d of run %u: another floor for a train", depth, s);
		}
	run_debug_train = 0;
	memset(&run, 0, sizeof run);
	CHECK(with * 10 >= all * 8, "ChargeMan himself at %d of %d stops", with, all);
	printf("  the train's stops: ChargeMan himself at %d of %d\n", with, all);
}

int test_train(const LayerKit *kit) {
	failures = 0;
	stops();
	stations(kit);
	for (int tier = 0; tier < 3; ++tier) courses(tier);
	printf("train: %d failed\n", failures);
	return failures;
}

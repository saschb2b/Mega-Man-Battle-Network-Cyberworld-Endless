/* Where Sky's HeelNavis walk their rounds (net_games.h;
 * docs/game/field-games.md, Lights out). A round is a line there and back or
 * a box, laid over the panels a layer's walking goes over. It never fills
 * them: where he walks along with a walk there is floor beside him, and
 * where he crosses one he is gone again in a moment, so nobody has to meet
 * him. Where the power is out, a battery lies in each half of the layer, a
 * few steps off the way, and a switch on the way before it, to look round
 * from. */
#include "net_blackout.h"

#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "net.h"
#include "net_gen.h"
#include "net_shapes.h"
#include "net_traffic.h"

#define LINE   5   /* the panels of a line at most, two at the least, */
#define LONG   4   /* ... and a box's long side and its short one */
#define SHORT  3
#define FEW    2   /* the Navis a layer has at the least, where its floor has any round for them */
#define ASIDE  2   /* the steps from the way to a battery at the least, */
#define FAR    7   /* ... and those past which it is no better */

/* The panels a round may use, 1 and their height, 0 none: those near
 * another's are his */
static uint8_t open[MAP_H][MAP_W];

int layer_round_legs(const GameSpot *p, RoundLeg leg[4]) {
	uint8_t back = (uint8_t)((p->dir + 2) % 4), side = p->reach[2], home = (uint8_t)((side + 2) % 4);
	leg[0] = (RoundLeg){ p->dir, p->reach[0] };
	if (!p->reach[1]) {
		leg[1] = (RoundLeg){ back, p->reach[0] };
		return 2;
	}
	leg[1] = (RoundLeg){ side, p->reach[1] };
	leg[2] = (RoundLeg){ back, p->reach[0] };
	leg[3] = (RoundLeg){ home, p->reach[1] };
	return 4;
}

int layer_round_panels(const GameSpot *p, uint8_t at[ROUND_PANELS][2]) {
	RoundLeg leg[4];
	int legs = layer_round_legs(p, leg), n = 0, x = p->x, y = p->y;
	if (legs == 2) legs = 1;   /* (back over the same ones) */
	at[n][0] = p->x;
	at[n++][1] = p->y;
	for (int i = 0; i < legs; ++i)
		for (int k = 0; k < leg[i].panels && n < ROUND_PANELS; ++k) {
			x += dir_dx[leg[i].dir];
			y += dir_dy[leg[i].dir];
			if (x == p->x && y == p->y) break;
			at[n][0] = (uint8_t)x;
			at[n++][1] = (uint8_t)y;
		}
	return n;
}

static bool on_round(uint8_t at[ROUND_PANELS][2], int n, int x, int y) {
	for (int i = 0; i < n; ++i)
		if (at[i][0] == x && at[i][1] == y) return true;
	return false;
}

/* Whether there is floor beside the step from panel a to b of a round, on
 * one side of it all along */
static bool beside(uint8_t at[ROUND_PANELS][2], int n, int a, int b) {
	int dx = at[b][0] - at[a][0], dy = at[b][1] - at[a][1], level = layer.level[at[a][1]][at[a][0]];
	for (int s = -1; s <= 1; s += 2) {
		bool ok = true;
		for (int k = 0; k < 2; ++k) {
			int x = at[k ? b : a][0] - dy * s, y = at[k ? b : a][1] + dx * s;
			ok &= ng_floor_cell(x, y) && layer.level[y][x] == level && !on_round(at, n, x, y);
		}
		if (ok) return true;
	}
	return false;
}

/* What a round is worth: the walking it is in the way of, 0 where it does
 * not fit or fills a walk; the panels of a walk it takes into *held */
static int worth_of(const GameSpot *p, int *held) {
	uint8_t at[ROUND_PANELS][2];
	int n = layer_round_panels(p, at), worth = 0;
	*held = 0;
	for (int i = 0; i < n; ++i) {
		int x = at[i][0], y = at[i][1];
		if (!open[y][x] || open[y][x] != open[p->y][p->x]) return 0;
		worth += ng_busy[y][x] ? 4 * ng_busy[y][x] : -2;
		*held += ng_busy[y][x] > 0;
	}
	for (int i = 0; i < (p->reach[1] ? n : n - 1); ++i) {
		int next = (i + 1) % n;
		if (ng_busy[at[i][1]][at[i][0]] && ng_busy[at[next][1]][at[next][0]] && !beside(at, n, i, next)) return 0;
	}
	return worth < 1 ? 1 : worth;
}

typedef struct { int score; GameSpot spot; } Round;

static void try_round(Round *best, GameSpot p, int along) {
	int held, worth = worth_of(&p, &held);
	if (!worth || held < along) return;
	int score = worth + rng_range(1, 10) + (p.reach[1] ? 4 : 0);
	if (score > best->score) *best = (Round){ score, p };
}

/* The best round that begins between `from` and `to` panels of walk from
 * the arrival, `along` panels of a walk under it at the least */
static Round best_round(int from, int to, int along) {
	Round best = { 0, { 0 } };
	for (int y = 1; y < MAP_H - 1; ++y)
		for (int x = 1; x < MAP_W - 1; ++x) {
			if (!open[y][x] || ng_walk[y][x] < from || ng_walk[y][x] >= to) continue;
			for (int d = 0; d < 2; ++d)
				for (int n = 1; n <= LINE && open[y + dir_dy[d] * n][x + dir_dx[d] * n] == open[y][x]; ++n)
					if (n > 1) try_round(&best, (GameSpot){ (uint8_t)x, (uint8_t)y, (uint8_t)d, { (uint8_t)n }, SKY_ROUND }, along);
			for (int w = 1; w <= LONG && open[y][x + w] == open[y][x]; ++w)
				for (int h = 1; h <= (w > SHORT ? SHORT : LONG) && open[y + h][x] == open[y][x]; ++h)
					try_round(&best, (GameSpot){ (uint8_t)x, (uint8_t)y, 0, { (uint8_t)w, (uint8_t)h, 1 }, SKY_ROUND }, along);
		}
	return best;
}

/* The same round begun at another of its ends or corners, one way or the
 * other: no two of them in step */
static void turn_round(GameSpot *p) {
	RoundLeg leg[4];
	int n = layer_round_legs(p, leg), first = rng_range(0, n - 1);
	int x = p->x, y = p->y;
	for (int i = 0; i < first; ++i) {
		x += dir_dx[leg[i].dir] * leg[i].panels;
		y += dir_dy[leg[i].dir] * leg[i].panels;
	}
	const RoundLeg *a = &leg[first], *b = &leg[(first + 1) % n];
	bool other = n == 4 && rng_range(0, 1);
	if (other) { a = &leg[(first + 3) % 4]; b = &leg[(first + 2) % 4]; }
	GameSpot q = { (uint8_t)x, (uint8_t)y, (uint8_t)((a->dir + (other ? 2 : 0)) % 4), { a->panels }, SKY_ROUND };
	if (n == 4) {
		q.reach[1] = b->panels;
		q.reach[2] = (uint8_t)((b->dir + (other ? 2 : 0)) % 4);
	}
	*p = q;
}

/* A round's panels and those beside them, nobody else's */
static void hold(const GameSpot *p) {
	uint8_t at[ROUND_PANELS][2];
	int n = layer_round_panels(p, at);
	for (int i = 0; i < n; ++i)
		for (int y = at[i][1] - 1; y <= at[i][1] + 1; ++y)
			for (int x = at[i][0] - 1; x <= at[i][0] + 1; ++x) open[y][x] = 0;
}

static void place_rounds(int want, int far) {
	/* (as the lookouts' posts: a stretch of the walks each, along one; what
	 * a stretch has no round for, anywhere; and where the floor has too few
	 * such rounds, one that only crosses a walk) */
	for (int pass = 0; pass < 3; ++pass)
		for (int k = 0, most = pass < 2 ? want : FEW; k < want && layer.game.n < most; ++k) {
			int span = far - TRAFFIC_QUIET, from = TRAFFIC_QUIET + (pass ? 0 : span * k / want), to = pass ? MAP_W * MAP_H : TRAFFIC_QUIET + span * (k + 1) / want;
			Round r = best_round(from, to, pass < 2 ? 2 : 1);
			if (r.score <= 0) continue;
			turn_round(&r.spot);
			hold(&r.spot);
			layer.game.spot[layer.game.n++] = r.spot;
		}
}

/* Each panel's steps from the way, -1 where none lead there */
static void steps_aside(int16_t off[MAP_H][MAP_W]) {
	static int16_t qx[MAP_W * MAP_H], qy[MAP_W * MAP_H];
	int head = 0, tail = 0;
	memset(off, -1, sizeof(int16_t[MAP_H][MAP_W]));
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (ng_way_band[y][x] != 2 || !ng_floor_cell(x, y)) continue;
			off[y][x] = 0;
			qx[tail] = (int16_t)x;
			qy[tail++] = (int16_t)y;
		}
	while (head < tail) {
		int x = qx[head], y = qy[head++];
		for (int d = 0; d < 4; ++d) {
			int nx = x + dir_dx[d], ny = y + dir_dy[d];
			if (!ng_floor_cell(nx, ny) || off[ny][nx] >= 0 || !layer_step_ok(x, y, nx, ny)) continue;
			off[ny][nx] = (int16_t)(off[y][x] + 1);
			qx[tail] = (int16_t)nx;
			qy[tail++] = (int16_t)ny;
		}
	}
}

/* Whether something of the game's, a `what`, may lie on panel (x, y):
 * nothing else on it or beside it, no stair, off every round, and `apart`
 * panels from the other of its kind */
static bool lies(int x, int y, int what, int apart) {
	if (!open[y][x] || !ng_cell_free(x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if (abs((int)layer.obj[i].x - x) <= 1 && abs((int)layer.obj[i].y - y) <= 1) return false;
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		if (p->what != SKY_ROUND && abs(p->x - x) + abs(p->y - y) < (p->what == what ? apart : 4)) return false;
	}
	return true;
}

/* The panels beside (x, y) that are floor */
static int sides(int x, int y) {
	int n = 0;
	for (int d = 0; d < 4; ++d) n += ng_floor_cell(x + dir_dx[d], y + dir_dy[d]);
	return n;
}

/* Where a battery or a switch may go: `from` to `to` panels of walk from
 * the arrival, `least` to `most` steps off the way, `apart` from the other */
typedef struct { int from, to, least, most, apart; } Where;

/* The best place there for *at, false where there is none */
static bool best_place(GameSpot *at, int16_t off[MAP_H][MAP_W], const Where *w) {
	int best = 0;
	for (int y = 1; y < MAP_H - 1; ++y)
		for (int x = 1; x < MAP_W - 1; ++x) {
			if (ng_walk[y][x] < w->from || ng_walk[y][x] >= w->to || off[y][x] < w->least || off[y][x] > w->most || !lies(x, y, at->what, w->apart)) continue;
			int score = 1 + rng_range(0, 3) + (at->what == SKY_BATTERY ? 3 * (off[y][x] > FAR ? FAR : off[y][x]) : 4 * sides(x, y));
			if (score <= best) continue;
			best = score;
			at->x = (uint8_t)x;
			at->y = (uint8_t)y;
		}
	return best > 0;
}

/* A battery there, a few steps off the way, or a switch on it. Where the
 * rounds have left it no such place, one farther along or back, and then
 * one nearer the way, or a step or two off it. The second battery lies
 * beside the first before there is none; two switches on one view are one
 * too many. */
static void place_power(int what, int16_t off[MAP_H][MAP_W], int from, int to) {
	static const struct { uint8_t farther, least, most, apart; } steps[] = {   /* (a battery's least steps, a switch's most) */
		{ 0, ASIDE, 0, 10 }, { 8, ASIDE, 0, 10 }, { 8, 1, 1, 8 }, { 255, 0, 2, 8 }, { 255, 0, 2, 4 },
	};
	bool battery = what == SKY_BATTERY;
	GameSpot at = { .what = (uint8_t)what };
	for (int i = 0; i < (battery ? 5 : 4); ++i) {
		int back = from - steps[i].farther;
		Where w = { back < TRAFFIC_QUIET ? TRAFFIC_QUIET : back, to + steps[i].farther, battery ? steps[i].least : 0, battery ? MAP_W * MAP_H : steps[i].most, steps[i].apart };
		if (!best_place(&at, off, &w)) continue;
		layer.game.spot[layer.game.n++] = at;
		return;
	}
}

void ng_place_blackout(int rounds, bool dark) {
	int far = ng_measure_traffic();
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			open[y][x] = x > 0 && y > 0 && x < MAP_W - 1 && y < MAP_H - 1 && !ng_hushed[y][x] && ng_open_panel(x, y, layer.level[y][x]) ? (uint8_t)(1 + layer.level[y][x]) : 0;
	place_rounds(rounds, far);
	if (!dark) return;
	static int16_t off[MAP_H][MAP_W];
	steps_aside(off);
	int half = (TRAFFIC_QUIET + far) / 2;
	place_power(SKY_BATTERY, off, TRAFFIC_QUIET, half);
	place_power(SKY_BATTERY, off, half, MAP_W * MAP_H);
	place_power(SKY_SWITCH, off, TRAFFIC_QUIET, TRAFFIC_QUIET + 6);
	place_power(SKY_SWITCH, off, half - 4, half + 6);
}

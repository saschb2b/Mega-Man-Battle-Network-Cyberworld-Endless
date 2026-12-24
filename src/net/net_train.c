/* The course ChargeMan's train runs (net_train.h; docs/game/field-games.md,
 * The train). BN6 has three, written out by hand, and a player who rides
 * every cycle would know them by the third. These are laid from phrases
 * in the way of its own, a dozen tiles each with one thing to do, drawn,
 * mirrored and ordered by the run's seed. A phrase ends on three clear
 * tiles, so any two fit: whatever track MegaMan leaves one on, he has time
 * for the next. Every course ends on a wall over all three tracks. */
#include "net_train.h"

#include <string.h>

#include "bn6_train.h"

#define PHRASE  12   /* a phrase's tiles */
#define PHRASES 6    /* ... how many a level has */
#define CALM    8    /* the clear tiles before the last wall, for a charge begun anew on them and a phrase's last three */
#define WALL    3    /* a plan's: a wall on the way, */
#define LAST    4    /* ... and the course's end */

/* A phrase's tracks, the upper first: a boulder, a passenger, a Mettaur.
 * A boulder's row leaves two whole tiles for the change to the next. */
static const char *const phrases[3][PHRASES][TRAIN_TRACKS] = {
	{   /* rows you see coming */
		{ "P...........", "....P.......", "........P..." },
		{ "B...B.......", "......P.....", "B...B......." },
		{ "B...B...B...", "P...P...P...", "B...B...B..." },
		{ "....P.......", "B.......B...", "B.......P..." },
		{ "P...B.......", "B.......P...", "B...B......." },
		{ "....B.......", "B.......B...", "....P...P..." },
	}, {   /* ... two tracks at once, and the first Mettaurs */
		{ "B.......B...", "B...B...P...", "....B...B..." },
		{ "........P...", "M...........", "............" },
		{ "P.......B...", "....M.......", "........P..." },
		{ "B...P...B...", "....B...B...", "B...B......." },
		{ "B...B...P...", "P...B.......", "B.......B..." },
		{ "P...B...B...", "....B...P...", "B.......B..." },
	}, {   /* ... rows two tiles apart, read one ahead */
		{ "....B.B.B...", "B.......B...", "B.B.B......." },
		{ "P...B...B...", "B.....B.....", "B.B.....P..." },
		{ "M...........", ".....M......", "............" },
		{ "B...........", "....M...P...", "B..........." },
		{ "B...P...B...", "B...B...P...", "....B...B..." },
		{ "B.B.....P...", "......B.B...", "B.B.....B..." },
	}
};
static const char *const wall[TRAIN_TRACKS] = { "....B...P...", "....B.......", "....B......." };

/* The levels a course's phrases are drawn from, by its tier */
static const uint8_t plans[3][10] = {
	{ 0, 0, 1, 0, 1, 0, 1, LAST },
	{ 0, 1, 2, 1, 1, 2, 1, 2, LAST },
	{ 1, 2, 1, 2, 2, WALL, 1, 2, 2, LAST },
};

/* The engine's speeds, from START, in the tunnel and behind it, as BN6's
 * three lines have them; and what is left of it past the GOAL */
static const uint16_t speeds[3][3] = { { 0x250, 0x265, 0x280 }, { 0x290, 0x305, 0x320 }, { 0x340, 0x360, 0x380 } };
#define GAIN     0x30
#define COASTS   0x200
#define BRAKES   0x10
#define ROLL_OUT 5   /* the tiles from the GOAL coming up to the brakes */

static unsigned roll(uint32_t *h, unsigned n) {
	*h ^= *h << 13;
	*h ^= *h >> 17;
	*h ^= *h << 5;
	return (*h >> 8) % n;
}

static void lay(TrainCourse *c, int at, const char *const p[TRAIN_TRACKS], bool mirrored) {
	for (int k = 0; k < TRAIN_TRACKS; ++k)
		for (int i = 0; i < PHRASE; ++i) {
			char what = p[mirrored ? TRAIN_TRACKS - 1 - k : k][i];
			c->piece[at + i][k] = what == 'B' ? TRAIN_BOULDER : what == 'P' ? TRAIN_PASSENGER : what == 'M' ? TRAIN_METTAUR : TRAIN_CLEAR;
		}
}

void train_course(TrainCourse *c, uint32_t seed, int depth, int tier) {
	uint32_t h = (seed ^ 0x43484F4Fu ^ (uint32_t)depth * 0x9E3779B9u) * 2654435761u | 1;   /* "CHOO" */
	unsigned used[3] = { 0 };
	int n = 0, at = 0;
	memset(c, 0, sizeof *c);
	c->tier = tier;
	while (plans[tier][n] != LAST) ++n;
	for (int i = 0; i < n; ++i, at += PHRASE) {
		int level = plans[tier][i];
		bool mirrored = roll(&h, 2);
		if (i == n / 3) c->dark = at;
		if (i == n - n / 3) c->light = at;
		if (level == WALL) { lay(c, at, wall, mirrored); ++c->walls; continue; }
		/* (none twice on one ride) */
		unsigned p = roll(&h, PHRASES);
		while (used[level] >> p & 1) p = (p + 1) % PHRASES;
		used[level] |= 1u << p;
		lay(c, at, phrases[level][p], mirrored);
	}
	c->wall = at + CALM;
	for (int t = 0; t <= (tier == 2); ++t) memset(c->piece[c->wall + t], TRAIN_BOULDER, TRAIN_TRACKS);
	c->wall += tier == 2;
	++c->walls;
	c->goal = c->wall + TRAIN_REACH + 3;
}

static int put_speed(uint8_t *out, int n, int speed, int gain) {
	out[n++] = BN6_COURSE_SPEED;
	out[n++] = (uint8_t)speed;
	out[n++] = (uint8_t)(speed >> 8);
	out[n++] = (uint8_t)gain;
	out[n++] = (uint8_t)(gain >> 8);
	return n;
}

static int put_until(uint8_t *out, int n, int speed) {
	out[n++] = BN6_COURSE_UNTIL;
	out[n++] = (uint8_t)speed;
	out[n++] = (uint8_t)(speed >> 8);
	return n;
}

int train_script(const TrainCourse *c, uint8_t *out) {
	int waited = 0, n = put_speed(out, 0, speeds[c->tier][0], GAIN);
	for (int t = 0; t <= c->goal; ++t) {
		bool any = t == c->dark || t == c->light || t == c->goal;
		for (int k = 0; k < TRAIN_TRACKS; ++k) any |= c->piece[t][k] != TRAIN_CLEAR;
		if (!any) continue;
		if (t > waited) {
			out[n++] = BN6_COURSE_TILES;
			out[n++] = (uint8_t)(t - waited);
			waited = t;
		}
		if (t == c->dark || t == c->light) {
			out[n++] = t == c->dark ? BN6_COURSE_DARK : BN6_COURSE_LIGHT;
			n = put_speed(out, n, speeds[c->tier][t == c->dark ? 1 : 2], GAIN);
		}
		for (int k = 0; k < TRAIN_TRACKS; ++k)
			if (c->piece[t][k] != TRAIN_CLEAR) {
				out[n++] = BN6_COURSE_PIECE;
				out[n++] = (uint8_t)(BN6_COURSE_BOULDER + c->piece[t][k] - TRAIN_BOULDER);
				out[n++] = (uint8_t)k;
			}
	}
	/* (BN6 rolls to the GOAL at half this for four seconds) */
	out[n++] = BN6_COURSE_ARRIVE;
	n = put_speed(out, n, COASTS, BRAKES);
	n = put_until(out, n, COASTS);
	out[n++] = BN6_COURSE_GOAL;
	out[n++] = BN6_COURSE_TILES;
	out[n++] = ROLL_OUT;
	n = put_speed(out, n, 0, BRAKES);
	n = put_until(out, n, 0);
	out[n++] = BN6_COURSE_END;
	return n;
}

/* ---- the way through it ---- */

static bool walled(const TrainCourse *c, int t) {
	return t >= 0 && t < TRAIN_TILES && c->piece[t][0] == TRAIN_BOULDER && c->piece[t][1] == TRAIN_BOULDER && c->piece[t][2] == TRAIN_BOULDER;
}

/* A boulder to go round on tile t of track k: not a wall's, which is rammed */
static bool rock(const TrainCourse *c, int t, int k) {
	return t >= 0 && t < TRAIN_TILES && c->piece[t][k] == TRAIN_BOULDER && !walled(c, t);
}

/* Whether the engine can go from track j to k as tile t - 1 passes, at any
 * time from there until t does: both, and one between them, clear for it */
static bool can_change(const TrainCourse *c, int t, int j, int k) {
	for (int q = j < k ? j : k; q <= (j < k ? k : j); ++q)
		if (rock(c, t - 2, q) || rock(c, t - 1, q) || rock(c, t, q)) return false;
	return true;
}

/* ... and be on k beside tile t, with everyone who waited on the tile before aboard */
static bool can_be(const TrainCourse *c, int t, int k) {
	if (rock(c, t, k) || rock(c, t - 1, k)) return false;
	for (int q = 0; q < TRAIN_TRACKS; ++q)
		if (q != k && t > 0 && c->piece[t - 1][q] == TRAIN_PASSENGER) return false;
	return true;
}

bool train_course_way(const TrainCourse *c, int8_t way[TRAIN_TILES]) {
	enum { NEVER = 999 };
	static uint8_t from[TRAIN_TILES][TRAIN_TRACKS];
	int cost[TRAIN_TRACKS] = { 1, 0, 1 };   /* (the engine starts in the middle, with time to change) */
	for (int t = 0; t < TRAIN_TILES; ++t) {
		int next[TRAIN_TRACKS];
		for (int k = 0; k < TRAIN_TRACKS; ++k) {
			next[k] = NEVER;
			for (int j = 0; can_be(c, t, k) && j < TRAIN_TRACKS; ++j) {
				int here = cost[j] + (j != k);
				if (here >= next[k] || (j != k && !can_change(c, t, j, k))) continue;
				next[k] = here;
				from[t][k] = (uint8_t)j;
			}
		}
		memcpy(cost, next, sizeof cost);
	}
	int k = cost[0] < cost[1] ? 0 : 1;
	if (cost[2] < cost[k]) k = 2;
	if (cost[k] >= NEVER) return false;
	for (int t = TRAIN_TILES - 1; t >= 0; --t) {
		way[t] = (int8_t)k;
		k = from[t][k];
	}
	return true;
}

/* ---- a driver who knows it ---- */

#define TILE     40   /* its pixels */
#define TOUCHES  40   /* the pixels a piece touches the engine within, ahead and behind */
#define MET_HOPS 40   /* the frames a Mettaur stays on a track */
#define MINDS    (2 * TILE)   /* the pixels before it touches him the driver minds a Mettaur from */
#define LETS_GO  24   /* ... and lets go of A before a wall */

/* The track a Mettaur won't be on while it passes, the nearest */
static int past_mettaur(const TrainView *v) {
	bool taken[TRAIN_TRACKS] = { false };
	int on = v->met_on, to = v->met_to, in = v->met_in;
	for (int x = v->met_x * 256; x >= -(TOUCHES + 4) * 256 && v->speed > 0; x -= v->speed, --in) {
		if (in <= 0) {
			int was = on;
			on = to;
			to = on == 1 ? 2 - was : 1;
			in = MET_HOPS;
		}
		if (x <= (TOUCHES + 4) * 256) taken[on] = true;
	}
	for (int far = 0; far < TRAIN_TRACKS; ++far)
		for (int k = 0; k < TRAIN_TRACKS; ++k)
			if (!taken[k] && (k - v->track == far || v->track - k == far)) return k;
	return v->track;
}

int train_drive(const TrainCourse *c, const int8_t way[TRAIN_TILES], const TrainView *v) {
	int gone = (int)(v->way >> 8), t = gone / TILE - TRAIN_REACH + 1, keys = TRAIN_KEY_HOLD;
	int want = way[t < 0 ? 0 : t < TRAIN_TILES ? t : TRAIN_TILES - 1];
	if (v->met && v->met_x <= TOUCHES + MINDS) want = past_mettaur(v);
	/* (a wall a step ahead) */
	for (int w = t - 1; w <= t + 1; ++w)
		if (walled(c, w) && (w + TRAIN_REACH) * TILE - gone <= LETS_GO && !v->lacks) keys = 0;
	if (v->deaf || v->track == want) return keys;
	return keys | (want < v->track ? TRAIN_KEY_UP : TRAIN_KEY_DOWN);
}

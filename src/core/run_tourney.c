/* The tournament's layers (run.h; docs/game/tournament.md, the owner's calls
 * of 30 November 2026): which layers of a run hold a tournament, an
 * event off the way as the rival's duel is, and who stands in its
 * bracket. A run whose extras leave the tournament out
 * (docs/game/meta/extras.md) never finds one. */
#include "run.h"

#include "pacing.h"
#include "rom.h"

bool run_debug_bracket, run_debug_bracket_yes;
int run_debug_tourney_rank = -1;

bool run_tourney_at(int depth) {
	/* (BN4's ROM read: its bracket's screen shows every tournament, the
	 * owner's call 6) */
	if (depth < 1 || !XR[XROM_BN4_RED_SUN_US].data || !run_extra(EXTRA_TOURNEY)) return false;
	int loop = (depth - 1) / CYCLE_LAYERS, p = (depth - 1) % CYCLE_LAYERS, act = p / 3;
	/* (an act's first layer: the duel keeps the second, the guardian the
	 * third; never the Nest, nor the run's first act, every run's gentle
	 * opening) */
	if (p >= 18 || p % 3 || (!loop && act < 1)) return false;
	if (run.mode == RUN_SHORT && (loop || act > 2)) return false;
	/* (nor the layer whose exit pad leads to the run's Glitch layer: one rare thing a layer) */
	if (run_glitch_at(depth)) return false;
	/* (dev: every such layer) */
	if (run_debug_bracket) return true;
	/* (rare: one act in four, by the seed) */
	uint32_t h = (run.seed ^ 0x54524E59u ^ (uint32_t)(loop * 8 + act) * 0x9E3779B9u) * 2654435761u;   /* "TRNY" */
	return (h >> 9) % 4 == 0;
}

/* (a draw of the act's: the seed's, mixed) */
static uint32_t mix(uint32_t h) {
	h ^= h >> 16;
	h *= 0x7FEB352Du;
	h ^= h >> 15;
	h *= 0x846CA68Bu;
	return h ^ h >> 16;
}

/* A draw: its pool, the act and cycle, the rank */
typedef struct { const BracketPool *p; int act, loop, rank; } Draw;

/* The pool's Navi `i` in round `round` of act `act`: the version and the
 * HP he is fought at, and how far it lies outside the round's band (0
 * inside; on later cycles every one fits, as their guardians do) */
static int round_miss(const Draw *d, int i, int round, int *version, int *hp) {
	const BracketPool *p = d->p;
	int lo, hi, act = d->act, loop = d->loop, rank = d->rank;
	pacing_round_band(act, rank, round, &lo, &hi);
	if (p->older[i]) {
		int h[4] = { p->hp[i][0], p->hp[i][1], p->hp[i][2], p->hp[i][3] };
		*version = pacing_xround_version(h, act, rank, round, loop);
		*hp = h[*version] < 0 ? -1 : pacing_xround_hp(h[*version], act, rank, round, loop);
	} else {
		int h[3] = { p->hp[i][0], p->hp[i][1], p->hp[i][2] };
		*version = pacing_round_version(h, act, rank, round, loop);
		*hp = h[*version];
	}
	if (*hp < 0) return 100000;
	return loop > 0 ? 0 : *hp < lo ? lo - *hp : *hp > hi ? *hp - hi : 0;
}

/* One round's Navi: among those not `out`, each that fits as likely as
 * another, by `h`; where none fits and `nearest`, the nearest by HP; -1
 * none */
static int round_pick(const Draw *d, const bool *out, int round, uint32_t h, bool nearest) {
	const BracketPool *p = d->p;
	int fit[BRACKET_POOL], n = 0, best = -1, best_miss = 1 << 30, v, hp;
	for (int i = 0; i < p->n; ++i) {
		if (out[i]) continue;
		int m = round_miss(d, i, round, &v, &hp);
		if (m == 0) fit[n++] = i;
		if (m < best_miss) { best_miss = m; best = i; }
	}
	return n ? fit[h % (uint32_t)n] : nearest ? best : -1;
}

/* The pool's place of navi `navi`, -1 none */
static int pool_at(const BracketPool *p, int navi) {
	for (int i = 0; i < p->n; ++i)
		if (p->navi[i] == navi) return i;
	return -1;
}

/* Round `round`'s pick: none of the bracket's own, and none of the run's
 * guardians (those met, and the act's, who waits two layers on) wherever
 * another fits; else any but the bracket's own, the nearest by HP */
static int round_draw(const Draw *d, const bool *rounds, const bool *past, int round, uint32_t h) {
	const BracketPool *p = d->p;
	bool out[BRACKET_POOL];
	for (int i = 0; i < p->n; ++i) out[i] = rounds[i] || past[i];
	int k = round_pick(d, out, round, h, false);
	if (k >= 0) return k;
	return round_pick(d, rounds, round, h, true);
}

/* A stand-in's chip for round `round` of a draw whose Navi is a stand_in
 * one: BN6's own Navis (neither another game's nor a stand-in), drawn from
 * the round's band as its Navi is, by `h`; into prize and prize_version */
static void prize_draw(const Draw *d, RunBracket *b, int round, uint32_t h) {
	const BracketPool *p = d->p;
	bool out[BRACKET_POOL];
	for (int i = 0; i < p->n; ++i) out[i] = p->older[i] || p->stand_in[i];
	int k = round_pick(d, out, round, h, true), hp;
	b->prize[round] = k >= 0 ? p->navi[k] : 0;
	b->prize_version[round] = 0;
	if (k >= 0) round_miss(d, k, round, &b->prize_version[round], &hp);
}

void run_bracket_draw(int depth, int rank, int rematch, const BracketPool *p, RunBracket *b) {
	int loop = (depth - 1) / CYCLE_LAYERS, act = (depth - 1) % CYCLE_LAYERS / 3;
	bool rounds[BRACKET_POOL] = { false }, past[BRACKET_POOL] = { false };
	const Draw d = { p, act, loop, rank < 0 ? 0 : rank >= PACING_RANKS ? PACING_RANKS - 1 : rank };
	/* (the guardians of the acts before, in the run's order, and this act's) */
	for (int a = 0; a <= act && a < 6; ++a) {
		int k = pool_at(p, run_guardian(run.biome_order[a]));
		if (k >= 0) past[k] = true;
	}
	/* (the Navi the last tournament's final fell to MegaMan in: back in the
	 * second round, at the version its band takes, The ranks) */
	int back = rematch > 0 ? pool_at(p, rematch) : -1;
	if (back >= 0) rounds[back] = true;
	uint32_t seed = run.seed ^ 0x42524B54u ^ (uint32_t)loop * 0x9E3779B9u ^ (uint32_t)act * 0x85EBCA6Bu;   /* "BRKT" */
	b->rank = d.rank;
	for (int r = 0; r < 3; ++r) {
		int k = r == 1 && back >= 0 ? back : round_draw(&d, rounds, past, r, mix(seed + (uint32_t)r * 0x27D4EB2Fu));
		b->navi[r] = b->prize[r] = k >= 0 ? p->navi[k] : 0;
		b->version[r] = b->hp[r] = b->prize_version[r] = 0;
		if (k < 0) continue;
		rounds[k] = true;
		round_miss(&d, k, r, &b->version[r], &b->hp[r]);
		b->prize_version[r] = b->version[r];
		/* (a stand-in's chip: its own draw, "PRZE", the rounds' unchanged) */
		if (p->stand_in[k]) prize_draw(&d, b, r, mix(seed ^ 0x50525A45u ^ (uint32_t)r * 0x27D4EB2Fu));
	}
	/* (the four who fill BN4's other places and lose their matches: any of
	 * the pool's but the three, by the seed) */
	for (int o = 0; o < BRACKET_OTHERS; ++o) {
		int left[BRACKET_POOL], n = 0;
		for (int i = 0; i < p->n; ++i)
			if (!rounds[i]) left[n++] = i;
		b->others[o] = 0;
		if (!n) continue;
		int k = left[mix(seed + 0x9E37u * (uint32_t)(o + 3)) % (uint32_t)n];
		b->others[o] = p->navi[k];
		rounds[k] = true;
	}
}

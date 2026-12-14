/* The SciLab Link Relay's layers (run.h; docs/game/real-op.md): which layers
 * of a run hold Dad's Real-Op Relay, an optional Operation Battle event off
 * the way on an act's first layer from Act 2 onward, one no other event of
 * that layer holds. Works with BN6 alone. */
#include "run.h"

#include "pacing.h"

bool run_debug_relay, run_debug_relay_yes;
int run_debug_relay_rank = -1;

static uint32_t relay_hash(int loop, int act) {
	uint32_t h = (run.seed ^ 0x52454C59u ^ (uint32_t)(loop * 8 + act) * 0x9E3779B9u) * 2654435761u;   /* "RELY" */
	return h ^ (h >> 15);
}

static bool relay_eligible(int depth) {
	if (depth < 1) return false;
	int loop = (depth - 1) / CYCLE_LAYERS, p = (depth - 1) % CYCLE_LAYERS, act = p / 3;
	/* Act's first layer, from Act 2 onward (keeps Act 1 clean), never the Nest */
	if (p >= 18 || p % 3 || (!loop && act < 1)) return false;
	if (run.mode == RUN_SHORT && (loop || act > 2)) return false;
	/* Never share a layer with a Glitch exit fork, a Tournament or a Virus
	 * Battler (his blue Mr.Prog and the Relay's stood a few panels apart,
	 * one read as the other doubled); his act's whatever the run's extras,
	 * as a layer stands the same with him and without (net_gen.c's
	 * drop_battler) */
	if (run_glitch_at(depth) || run_tourney_at(depth) || run_battler_at(depth)) return false;
	return true;
}

bool run_relay_at(int depth) {
	if (!relay_eligible(depth)) return false;
	if (run_debug_relay) return true;
	int loop = (depth - 1) / CYCLE_LAYERS, p = (depth - 1) % CYCLE_LAYERS, act = p / 3;
	/* ~1 act in 3 by seed */
	if ((relay_hash(loop, act) >> 8) % 3 == 0) return true;
	/* Guarantee at least one Relay per Endless cycle (acts 1..5 in cycle 0, 0..5 later),
	 * where one of them is free of the other events */
	if (run.mode == RUN_ENDLESS) {
		int first = loop ? 0 : 1, fallback = -1;
		for (int a = first; a <= 5; ++a) {
			int d = loop * CYCLE_LAYERS + a * 3 + 1;
			if (!relay_eligible(d)) continue;
			if ((relay_hash(loop, a) >> 8) % 3 == 0) return false;
			if (fallback < 0 || (relay_hash(loop, a) > relay_hash(loop, fallback))) fallback = a;
		}
		return act == fallback;
	}
	return false;
}

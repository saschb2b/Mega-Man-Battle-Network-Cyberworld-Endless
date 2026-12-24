/* ChargeMan's train (run.h; docs/game/field-games.md, The train): the one
 * exit a cycle it stops at, and how hard a course it runs from there. A
 * way on beside the act's others, so it never takes a risked layer's
 * place; the Glitch layer's exit and a stray signal's have enough to say. */
#include "run.h"

#include "pacing.h"
#include "save.h"

int run_debug_train;

bool run_train_due(int depth) {
	int act = pacing_act(depth), loop = pacing_loop(depth), acts = run.mode == RUN_SHORT ? 2 : 5;
	/* (as the areas' games not on the week's dive, which a crew shares) */
	if ((depth - 1) % CYCLE_LAYERS % 3 || act < 1 || act > acts || save_slot_weekly()) return false;
	if (run_debug_train) return run_debug_train > 0;
	int stops[5], n = 0;
	for (int a = 1; a <= acts; ++a) {
		int d = loop * CYCLE_LAYERS + a * 3 + 1;
		if (!run_glitch_at(d) && !run_crosstalk_at(d)) stops[n++] = d;
	}
	uint32_t h = (run.seed ^ 0x54524149u) + (uint32_t)loop * 0x9E3779B9u;   /* "TRAI" */
	h = (h ^ (h >> 16)) * 0x85EBCA6Bu;
	h = (h ^ (h >> 13)) * 0xC2B2AE35u;
	return n && stops[(h >> 12) % (unsigned)n] == depth;
}

bool run_train_at(int depth) { return run_extra(EXTRA_GAMES) && run_train_due(depth); }

int run_train_tier(int depth) {
	if (pacing_loop(depth)) return 2;
	return pacing_act(depth) >= (run.mode == RUN_SHORT ? 2 : 3);
}

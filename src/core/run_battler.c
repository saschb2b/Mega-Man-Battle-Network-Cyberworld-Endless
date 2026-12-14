/* The Virus Battlers' acts (run.h; docs/world/level-design/virus-battler.md):
 * which act's first layer holds which of BN6's five Battlers, from the seed
 * alone. Here in the run, below generation, so that the other events of an
 * act's first layer (SciLab's Link Relay, run_relay.c) can keep off his
 * layer: two blue Mr.Progs a few panels apart read as one doubled. */
#include "run.h"

#include "pacing.h"

/* (net_pieces.c's hash of the layer's pieces, kept the same so the
 * Battlers stand in the acts they always stood in) */
static uint32_t battler_hash(int depth, uint32_t salt) {
	uint32_t h = (run.seed ^ (uint32_t)depth * 0x9E3779B9u ^ salt) * 2654435761u;
	h ^= h >> 15;
	return h * 2246822519u;
}

/* Whether act `act` (0-based) of cycle `loop` holds a Battler, of the acts
 * 1 to `last`: a coin each, and where none came up, one of them anyway */
static bool battler_act(int loop, int act, int last) {
	bool any = false;
	for (int a = 1; a <= last; ++a) any |= battler_hash(loop * 32 + a, 0xBA771E5u) >> 11 & 1;
	if (!any) return act == 1 + (int)(battler_hash(loop * 32, 0xBA771E6u) % (uint32_t)last);
	return battler_hash(loop * 32 + act, 0xBA771E5u) >> 11 & 1;
}

/* (BN6's five in order through the acts that may hold one: the endless
 * net's second act the first, its sixth the fifth; the short net's second
 * act the first, its third the fifth; a later cycle's the fifth) */
int run_battler_at(int depth) {
	if (depth < 1 || run_short_nest(depth)) return 0;
	int act = pacing_act(depth), loop = pacing_loop(depth), last = run.mode == RUN_SHORT ? 2 : 5;
	if ((depth - 1) % CYCLE_LAYERS % 3 != 0 || act < 1 || act > last || !battler_act(loop, act, last)) return 0;
	return loop ? 5 : 1 + (4 * (act - 1) + (last - 1) / 2) / (last - 1);
}

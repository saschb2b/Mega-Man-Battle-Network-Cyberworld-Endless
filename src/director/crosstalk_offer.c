/* The connection check belongs to the fork alone. Even a machine
 * with no radio can rebuild the crossing from its saved wiring. */
#include "crosstalk.h"

#include "crosstalk_state.h"
#include "devtools.h"
#include "director_way.h"
#include "group_pool.h"
#include "loot.h"
#include "net.h"
#include "platform.h"
#include "platform_radio.h"
#include "save.h"
#include "weekly.h"

static int sample;

typedef struct {
	uint32_t roll;
	unsigned n;
	int anchor;
	const GroupFill *trio;
	GroupFill pack;
} PackRoll;

/* A relay has one of the previewed families, supported by a different
 * formation. Never put the cut signal or the other relay in that fight. */
static void relay_candidate(const GroupFill *g, void *ctx) {
	PackRoll *r = ctx;
	if (g->n < 2) return;
	for (int k = 0; k < g->n; ++k)
		for (int i = 0; i < 3; ++i)
			if (i != r->anchor && g->fam[k] == r->trio->fam[i]) return;
	r->roll = r->roll * 1664525u + 1013904223u;
	if ((r->roll >> 8) % ++r->n == 0) r->pack = *g;
}

static bool relay_packs(const GroupFam *pool, int n, int depth, uint32_t seed, const GroupFill *trio, GroupFill *packs) {
	GroupLimits limits = group_limits(depth, loot_stage_allowed(depth), 1);
	for (int i = 0; i < 3; ++i) {
		PackRoll roll = { .roll = seed ^ (unsigned)i * 0x9E3779B9u, .anchor = i, .trio = trio };
		for (int t = 0; t < GROUP_TEMPLATES; ++t)
			group_fillings_with(pool, n, &limits, t, trio->fam[i], relay_candidate, &roll);
		if (!roll.n) return false;
		packs[i] = roll.pack;
	}
	return true;
}

bool radio_groups(int depth, uint32_t seed, GroupFill *out, GroupFill *packs) {
	const GroupFam *pool;
	int n = group_pool(&pool);
	/* The combined fight uses the Server's challenge budget. All three
	 * possible pairs and their supporting fights must work as offered. */
	GroupLimits limits = group_limits_kind(depth, loot_stage_allowed(depth), 1, GROUP_CHALLENGE);
	seed &= ~3u;
	for (int k = 0; k < 12; ++k) {
		if (!group_carriers(pool, n, &limits, seed, out)) return false;
		if (relay_packs(pool, n, depth, seed, out, packs)) return true;
		seed += 0x9e3779b9u;
	}
	return false;
}

bool crosstalk_sample(void) {
	sample = dev.crosstalk ? dev.crosstalk : P.headless ? 0 : platform_radio(NULL);
	return sample >= 1 && sample <= 3;
}

static bool can_wire(int depth) {
	GroupFill check, packs[3];
	return radio_groups(depth, run_layer_seed(depth, LAYER_CROSSTALK), &check, packs);
}

bool crosstalk_offer(int side) {
	if (run.mode != RUN_ENDLESS || weekly_on() || profile_run_seeded()) return false;
	if (side != ALT_UNDERNET && side != ALT_CROSSTALK) return false;
	if (!dev.crosstalk && !run_crosstalk_at(run.depth)) return false;
	return crosstalk_sample() && can_wire(run.depth + 1);
}

void crosstalk_enter(void) {
	/* A development start skips the fork. Apply the same formation
	 * check so a depth with no legal pair never gets a free crossing. */
	if (dev.side == LAYER_CROSSTALK && !can_wire(run.depth)) return;
	run.side_kind = LAYER_CROSSTALK;
	run.layer_seed = (run_layer_seed(run.depth, run.side_kind) & ~3u) | (unsigned)(sample - 1);
}

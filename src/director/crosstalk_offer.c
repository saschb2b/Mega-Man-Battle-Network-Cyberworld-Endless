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

bool radio_trio(int depth, uint32_t seed, GroupFill *out) {
	const GroupFam *pool;
	int n = group_pool(&pool);
	/* Base ROM only. A later cycle can outgrow any two viruses.
	 * Keep every upper limit and relax only the minimum total HP. */
	GroupLimits limits = group_limits(depth, loot_stage_allowed(depth), 1);
	if (group_carriers(pool, n, &limits, seed & ~3u, out)) return true;
	limits.band.lo = 0;
	return group_carriers(pool, n, &limits, seed & ~3u, out);
}

bool crosstalk_sample(void) {
	sample = dev.crosstalk ? dev.crosstalk : P.headless ? 0 : platform_radio(NULL);
	return sample >= 1 && sample <= 3;
}

bool crosstalk_offer(int side) {
	if (run.mode != RUN_ENDLESS || weekly_on() || profile_run_seeded()) return false;
	if (side != ALT_UNDERNET && side != ALT_CROSSTALK) return false;
	if (!dev.crosstalk && !run_crosstalk_at(run.depth)) return false;
	GroupFill check;
	return crosstalk_sample() && radio_trio(run.depth + 1, run_layer_seed(run.depth + 1, LAYER_CROSSTALK), &check);
}

void crosstalk_enter(void) {
	run.side_kind = LAYER_CROSSTALK;
	run.layer_seed = (run_layer_seed(run.depth, run.side_kind) & ~3u) | (unsigned)(sample - 1);
}

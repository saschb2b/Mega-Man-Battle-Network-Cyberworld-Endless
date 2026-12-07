/* legend.h's offer: which deep fork offers which legend, by the run's
 * dress of the act's area and whether he is moved into BN6's engine here
 * (apart from legend.c's numbers, which the unit tests link without the
 * engine's guardians). */
#include "legend.h"

#include "rom.h"
#include "run.h"
#include "xguardian.h"

/* (the game whose area dresses BN6 area `biome` in this run, XROM_*; -1 BN6's own) */
static int dressed_by(int biome) {
	int a = run_dress(biome);
	const NetAreaDef *x = a >= NET_AREAS ? net_area_def(a) : 0;
	return x && x->xrom > 0 ? x->xrom - 1 : -1;
}

int legend_offered(int act) {
	if (run.mode != RUN_ENDLESS || !run_extra(EXTRA_OLDER)) return 0;
	if (act != LEGEND_UNDERNET_ACT && act != LEGEND_GRAVEYARD_ACT) return 0;
	int by = dressed_by(act == LEGEND_UNDERNET_ACT ? BIOME_UNDERNET : BIOME_GRAVEYARD);
	/* (the area's own game first; the Graveyard's Duo where its dress is not BN5's, BN4 dressing no Graveyard) */
	for (int k = 0; legend_at(k); ++k) {
		int navi = legend_at(k), game = legend_game(navi);
		bool here = game == by || (navi == LEGEND_DUO && by != XROM_BN5_COLONEL_US);
		if (legend_act(navi) == act && here && XR[game].data && xguardian_fightable(navi)) return navi;
	}
	return 0;
}


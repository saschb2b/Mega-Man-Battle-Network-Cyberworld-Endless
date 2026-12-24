/* liberation_state.h: the Darkloid of a dark board as BN5's own where its
 * ROM brought him into BN6's engine (docs/game/liberation/building/stage-4-darkloids.md). */
#include "liberation_state.h"

#include <stdio.h>

#include "darkbn6.h"
#include "debug.h"
#include "devtools.h"
#include "director_state.h"
#include "encounter.h"
#include "guardians.h"
#include "loot.h"
#include "pacing.h"
#include "run.h"
#include "save.h"
#include "xguardian.h"

void lib_darkloid_dress(void) {
	/* (BN5's Darkloid in his own sprite and face, copied in as BN5's
	 * guardians' are: guardian_objs.c) */
	if (guardian_darkloid(LB.darkloid)) guardian_set_face(LB.darkloid, xguardian_slot(LB.darkloid));
}

Encounter lib_darkloid_battle(void) {
	if (!guardian_darkloid(LB.darkloid)) return make_boss(run.depth, run.biome, LB.darkloid);
	/* (his moved id at the version the act's band takes, his HP held to
	 * the band as BN5's guardians' are: boss.c) */
	int v = xguardian_version(LB.darkloid, run.depth);
	Encounter e = xguardian_encounter(LB.darkloid, v);
	emu_battle_hp(xguardian_hp(LB.darkloid, v), xguardian_hp_fought(LB.darkloid, v, run.depth));
	if (emu_debug_on()) fprintf(stderr, "liberation: darkloid %d, enemy id %#x, version %d\n", LB.darkloid, e.foes[0].id, v);
	return e;
}

int lib_prize_script(void) {
	/* (over par he pays zenny, dark win or not) */
	int dark = LB.dark_win && LB.prize < 2 ? D.objs.lib_prize[LIB_PRIZE_DARK] : -1;
	return dark >= 0 ? dark : D.objs.lib_prize[LB.prize];
}

void lib_darkloid_beaten(void) {
	LB.dark_win = darkbn6_power_ran();
	/* (his board is free with him, and two phases under par are its best prize) */
	achievement_earn(AC_LIBERATE);
	if (LB.phase <= LB.b.par - 2) achievement_earn(AC_PAR);
	/* (BN5's own, deleted on his board: the version beaten noted for the Battle Lab, as a guardian's is, boss.c;
	 * lab_navis.h) */
	if (!guardian_darkloid(LB.darkloid)) return;
	int v = xguardian_version(LB.darkloid, run.depth);
	if (v < 0 || v >= 8) return;
	profile.lab_navi_versions[LB.darkloid] |= (uint8_t)(1u << v);
	profile_save();
	if (emu_debug_on()) fprintf(stderr, "liberation: darkloid %d deleted at version %d, noted for the Battle Lab\n", LB.darkloid, v);
}

/* His HP on the board by act (0-based), where his battle's version (his
 * attacks) is the act's guardian band's: BN5's own Darkloids' at the
 * missions an act stands for, read in its ROM (BN5_LIB_PTR_UNIT_BATTLES,
 * each mission's Darkloid's battle a V1 of his to mission 5, a V3 from 7:
 * BlizzardMan 400 at mission 1, ShadeMan 600 and CloudMan 700 at 2 and 3,
 * CosmoMan 1000 at 5, ShadeMan 1200, CloudMan 1300 and CosmoMan 1500 at 7
 * to 9), his own held under it (never raised: his battle's max is his
 * own), so a well-built run's three-turn battle takes about two fifths of
 * it: two to three battles, not the guardian band's whole fight three
 * turns at a time (docs/game/liberation/building/board-hp.md, The
 * Darkloid's HP by act) */
static const int16_t board_top[6] = { 500, 500, 700, 1000, 1200, 1500 };

static int board_hp(int own, int depth) {
	int act = pacing_act(depth);
	if (pacing_loop(depth) > 0 || act >= 6) return own;
	int top = board_top[act < 0 ? 0 : act];
	return own > top ? top : own;
}

void lib_darkloid_hp(int *hp, int *max) {
	/* (his own HP at the version his battle takes, BN5's or make_boss's,
	 * held to the board's band) */
	int own;
	if (guardian_darkloid(LB.darkloid)) own = xguardian_hp(LB.darkloid, xguardian_version(LB.darkloid, run.depth));
	else {
		Encounter e = make_boss(run.depth, run.biome, LB.darkloid);
		own = navi_hp(e.foes[0].family, e.foes[0].version);
	}
	*max = board_hp(own, run.depth);
	/* (--dev libhp=N: he begins at N, his heal and his battle from the
	 * board's HP seen) */
	*hp = dev.lib_hp > 0 && dev.lib_hp < *max ? dev.lib_hp : *max;
}

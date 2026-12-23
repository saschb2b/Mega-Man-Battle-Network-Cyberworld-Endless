/* director_board.h's word to a guardian's draft (docs/game/navicust.md, 2
 * and 11), told before a layer's scripts are written: the shapes the
 * profile knows, whether the run's Souls open SoulT+1, and what the next
 * area's floors ask for. */
#include "director_board.h"

#include <stdio.h>

#include "debug.h"
#include "director_state.h"
#include "floors.h"
#include "forms.h"
#include "guardians.h"
#include "meta.h"
#include "save.h"
#include "souls.h"
#include "super_boss.h"
#include "xfields.h"
#include "xncp.h"

void drafts_sync(void) {
	uint64_t codes = 0;
	for (int p = 1; p < NAVICUST_PROGRAMS; ++p) codes |= (uint64_t)profile_code_entered(p) << p;
	navicust_set_codes(codes);
	navicust_set_spins(meta_spins());
}

/* SoulT+1's place in the layer about to be offered (docs/game/navicust.md,
 * 11; navicust_set_soul), by the run's form (docs/game/meta/forms.md):
 * open while the run held a Soul as the layer was made (forms_held_layer:
 * the same on a CONTINUE's rebuild) or its guardian gives one it held none
 * of, whose draft it leads; never in CROSS, which holds no Soul and is
 * given none, nor where the core has no program 48 (BN5's ROM not read).
 * A run of before forms (the mix) by BN5's Souls alone, as it was: a
 * guardian of Team Colonel's or Team ProtoMan's whose Soul it lacks. */
void soult_sync(void) {
	bool mix = run.form == RUN_FORM_MIX, souls = mix || run.form == RUN_FORM_SOUL_BN5 || run.form == RUN_FORM_SOUL_BN4;
	unsigned held = mix ? souls_layer_bn5() : forms_held_layer();
	bool gives = false;
	for (int i = 0; i < layer.nobj; ++i) {
		int navi = layer.obj[i].param;
		if (layer.obj[i].type != OBJ_BOSS) continue;
		/* (the Cybeast and Bass pay no Soul: forms_after_boss) */
		if (mix) gives = (guardian_older(navi) || guardian_team(navi)) && !(held >> (guardian_bn5_ai(navi) - 1) & 1);
		else gives = souls && !super_boss(navi) && forms_pay(run.form, navi, held, run.layer_seed) != 0;
	}
	navicust_set_soul(xncp_installed() && souls && (held || gives), gives);
}

/* The floor of the act after the layer's guardian, for his draft
 * (docs/game/navicust.md, 2): the area the run planned for it, as this run
 * draws it. */
void floor_sync(void) {
	int answer[2] = { 0, 0 }, biome = biome_for_depth(run.depth + 1), tiles = run_dress(biome);
	if (run.side_kind == LAYER_NORMAL && is_boss_depth(run.depth))
		navicust_floor(floors_share(biome, tiles, NAVICUST_HOLES, xfield_type), floors_share(biome, tiles, NAVICUST_BAD_FLOOR, xfield_type), answer);
	navicust_set_floor(answer);
	if (answer[0] && emu_debug_on()) fprintf(stderr, "floor: area %d (%d) asks for program %d, then %d\n", biome, tiles, answer[0], answer[1]);
}

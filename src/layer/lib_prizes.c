/* A dark layer's prizes and finds (layer_objs.h; docs/game/liberation/): the
 * par's prizes, BN5's tiers (two under par a chip a Server's win would
 * pay, at par one a tier lower, over par zenny: lib_par_zenny; the
 * Darkloid's DS chip for a dark win), the chips
 * and zenny its board's item panels hold and the chips its BonusPanels
 * give (a chip of the layer's own band each, the act's zenny, BN5's
 * amounts), each chip in the folder's code where it has one; each from
 * rolls of its own, the layer's seed's. */
#include "layer_objs.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "data.h"
#include "liberation_board.h"
#include "loot.h"
#include "game.h"
#include "guardians.h"
#include "run.h"
#include "scripts.h"
#include "text.h"
#include "xchips.h"

_Static_assert(LIB_LOOT == sizeof ((LayerObjs *)0)->lib_loot / sizeof (int), "a board's loot, a script each");
_Static_assert(LIB_BONUS_CHIPS == sizeof ((LayerObjs *)0)->lib_bonus / sizeof (int), "a board's BonusPanels' chips, a script each");

/* A chip rolled `depth` deep at `bonus` from rolls `salt`, its name and
 * code (0-25, 26 '*') */
static int roll(int depth, int bonus, uint32_t salt, ChipInfo *ci, int *code) {
	rng_seed(run.layer_seed ^ (salt + 1u) * 0x9E3779B9u);
	char c = '*';
	int chip = roll_chip(depth, bonus, &c);
	chip_info(chip, ci);
	char fit = loot_folder_code(chip, true);
	if (fit) c = fit;
	else if (strchr(ci->codes, '*')) c = '*';
	*code = c == '*' ? 26 : c - 'A';
	return chip;
}

int lib_darkloid_prize(int ai, int tier) {
	return xchips_darkloid_chip(ai, tier == LIB_PRIZE_DARK ? XCHIPS_VERSION_DS : tier ? 0 : XCHIPS_VERSION_SP);
}

/* (BN5's better chip and its lesser one: the board's Darkloid's own, his
 * SP two under par and his V1 at par, as BN5's missions pay, and his DS for
 * a dark win in place of either, where the
 * registry holds his chips and they play; else a Server's prize and one a
 * tier lower, as when the Darkloid was a BN6 Navi, dark win or not. The act's
 * Darkloid is the run's seed's, never the game's RAM:
 * docs/game/liberation/building/par-prize.md) */
int lib_prize_chip(int tier, int depth, int *code) {
	static const int tiers[2][2] = { { 2, 4 }, { 1, 2 } };
	ChipInfo ci;
	int own = lib_darkloid_prize(guardian_bn5_ai(run_darkloid((depth - 1) % CYCLE_LAYERS / 3, run.biome)), tier);
	if (own) {
		chip_info(own, &ci);
		char fit = loot_folder_code(own, true);
		char c = fit ? fit : strchr(ci.codes, '*') ? '*' : ci.codes[0];
		*code = c == '*' ? 26 : c - 'A';
		return own;
	}
	if (tier == LIB_PRIZE_DARK) return 0;
	tier = tier ? 1 : 0;
	return roll(depth + tiers[tier][0], tiers[tier][1], 0x180u + (uint32_t)tier, &ci, code);
}

void lib_prizes_install(LayerObjs *out, TextArchive *text) {
	ChipInfo ci;
	int code;
	/* (given straight after the clear's tally, BN5's own words, as BN5's
	 * "You got a battle chip for:" and "You got:" follow its tally) */
	static const int chips[] = { 0, 1, LIB_PRIZE_DARK };
	for (size_t i = 0; i < sizeof chips / sizeof *chips; ++i) {
		int chip = lib_prize_chip(chips[i], run.depth, &code);
		if (!chip) continue;
		chip_info(chip, &ci);
		out->lib_prize[chips[i]] = ta_lib_prize(text, chip, ci.name, code);
	}
	out->lib_prize[2] = ta_lib_prize_zenny(text, lib_par_zenny(run.depth));
	for (int k = 0; k < LIB_LOOT; ++k) {
		int chip = roll(run.depth, 1, 0x190u + (uint32_t)k, &ci, &code);
		out->lib_loot[k] = ta_lib_find_chip(text, chip, ci.name, code);
	}
	out->lib_zenny = ta_lib_find_zenny(text, lib_zenny((run.depth - 1) % CYCLE_LAYERS / 3));
	/* (the BonusPanels' four, the item panels' band: BN5's are a mission's
	 * standard chips, as its item panels' are) */
	for (int k = 0; k < LIB_BONUS_CHIPS; ++k) {
		int chip = roll(run.depth, 1, 0x1A0u + (uint32_t)k, &ci, &code);
		out->lib_bonus[k] = ta_lib_find_chip(text, chip, ci.name, code);
	}
}

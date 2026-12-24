/* Flags found by setting them in a battle and opening CROSSSELECT (see
 * docs/rom/). */
#include "powers.h"

#include <stdio.h>

#include "bn6.h"
#include "flags.h"
#include "forms.h"
#include "guardians.h"
#include "net.h"
#include "run.h"
#include "save.h"
#include "souls.h"
#include "super_boss.h"

/* Gregar's Crosses by navi index: HeatMan 1 .. ChargeMan 5 (what MegaMan
 * feels of each: powers_words.c), the attacks that hit it twice as hard and what it gives
 * (BN6's own Cross tutorials, CompText86D0614: its chips' +50 is theirs
 * that don't dim the screen; a playtester chose a Cross by its weakness
 * alone, the setup naming no strength) */
static const struct { int navi, flag; const char *name, *weak, *strong, *navis; } crosses[] = {
	{ 1, BN6_FLAG_HEAT_CROSS, "HeatCross", "Aqua", "Fire chips +50, Buster +1" },
	{ 2, BN6_FLAG_ELEC_CROSS, "ElecCross", "Wood", "Elec chips +50" },
	{ 3, BN6_FLAG_SLASH_CROSS, "SlashCross", "Breaker", "Sword chips +50" },
	/* (BN6's EraseCross: an elementless chip that doesn't dim the screen
	 * deletes a virus whose HP has a 4 in it, and bugs a Navi, whose HP
	 * then drains; two playtesters had found it by chance and taken it for
	 * counters, and a third saw DiveMan's HP fall with nothing hitting;
	 * a fourth, told only of viruses, met a Navi's bug unexplained) */
	{ 4, BN6_FLAG_ERASE_CROSS, "EraseCross", "Wind", "A 4 in HP: plain chips erase",
	  "Navis: a bug drains their HP" },
	{ 5, BN6_FLAG_CHARGE_CROSS, "ChargeCross", "Aqua", "One more chip each turn" },
	/* (Falzar's five, forms 6-10, which Gregar keeps whole and CROSSSELECT
	 * lists beside its own, crossselect.c; issue #706. Their weaknesses
	 * are Gregar's tables' by form: SpoutCross Aqua and TomahawkCross Wood
	 * by their element, TenguCross's second wheel Sword, GroundCross's and
	 * DustCross's Cursor, data.c's bits; their strengths Gregar's chips'
	 * bonuses by form, 0x0800EF34: Wind chips +10 in TenguCross, Breaker
	 * chips +10 in GroundCross, the chip classes 8 and 9 that Falzar's
	 * own Cross tutorials name, assumed; the other three's as seen in
	 * Gregar's battles: an Aqua chip gives SpoutCross 5% of its max HP
	 * back, an Aqua chip charged in it and a Wood chip in TomahawkCross
	 * do twice as much, and DustCross's button on the Custom screen drops
	 * the chips picked and draws as many, once a turn.
	 * TenguCross stands on form 8, the Souls' proxy's too: soulproxy.c
	 * gives the form to whichever is chosen, never both in one battle) */
	{ 6, BN6_FLAG_SPOUT_CROSS, "SpoutCross", "Elec", "Aqua chips heal, charged 2x" },
	{ 7, BN6_FLAG_SPOUT_CROSS + 1, "TomahawkCross", "Fire", "Charged Wood chips do 2x" },
	{ 8, BN6_FLAG_SPOUT_CROSS + 2, "TenguCross", "Sword", "Wind chips +10" },
	{ 9, BN6_FLAG_SPOUT_CROSS + 3, "GroundCross", "Cursor", "Breaker chips +10" },
	{ 10, BN6_FLAG_SPOUT_CROSS + 4, "DustCross", "Cursor", "Trade picked chips for new" },
};

/* Whether the run has beaten `navi` as an earlier act's guardian (its
 * Cross is MegaMan's already). */
static bool beaten_before(int navi, int depth) {
	for (int d = 1; d < depth; ++d)
		if (is_boss_depth(d) && run_guardian(biome_for_depth(d)) == navi) return true;
	return false;
}

const char *powers_cross_name(int navi) {
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == navi) return crosses[i].name;
	return NULL;
}

const char *powers_cross_strength(int navi) {
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == navi) return crosses[i].strong;
	return NULL;
}

const char *powers_cross_on_navis(int navi) {
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == navi) return crosses[i].navis;
	return NULL;
}

const char *powers_cross_weakness(int navi) {
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == navi) return crosses[i].weak;
	return NULL;
}

bool powers_cross_owned(int navi) {
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == navi) return flag_get(crosses[i].flag);
	return false;
}

bool powers_cross_held(int navi) {
	if (!powers_cross_name(navi)) return false;
	/* (a form's: CROSS's kept in the run, none in a Soul form) */
	if (run.form != RUN_FORM_MIX) return run_cross_in_hand(navi);
	return run.cross ? navi == run.cross : beaten_before(navi, run.depth);
}

void powers_cross_give(int navi) {
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == navi) flag_set(crosses[i].flag);
}

void powers_crosses_hide(bool hide) {
	static uint16_t hidden;
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i) {
		if (hide && flag_get(crosses[i].flag)) { hidden |= (uint16_t)(1u << i); flag_clear(crosses[i].flag); }
		if (!hide && (hidden >> i & 1)) flag_set(crosses[i].flag);
	}
	if (!hide) hidden = 0;
}

void powers_bring(void) {
	forms_note_falls();
	if (run.form != RUN_FORM_MIX) {
		forms_bring();
		return;
	}
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == run.cross) flag_set(crosses[i].flag);
	/* (BN6's own BeastOut: the emblem under OK, its three turns a battle,
	 * as the Cybeast's fall gives it, docs/rom/; a headless start
	 * past the first Net's Nest has it too, as a run has it there) */
	if (run_beast_start() || run.depth > CYCLE_LAYERS) flag_set(BN6_FLAG_BEAST_OUT);
}

const char *powers_reward_text(int navi, int biome, int depth) {
	if (run.form != RUN_FORM_MIX) return forms_reward_words(navi, biome == BIOME_GRAVEYARD && depth <= CYCLE_LAYERS);
	/* (a run that brought a Cross keeps it alone: the choice's cost; the
	 * Graveyard sits over the Nest: its call stirs the Cybeast in MegaMan,
	 * once a run, and unlocks nothing, the Cybeast's fall does: issue
	 * #109) */
	return powers_reward_words(navi, powers_cross_name(navi) && !beaten_before(navi, depth), biome == BIOME_GRAVEYARD && depth <= CYCLE_LAYERS);
}

const char *powers_reward_cross(int navi, int depth) {
	if (run.form != RUN_FORM_MIX) return forms_reward_cross(navi);
	return !powers_cross_name(run.cross) && !beaten_before(navi, depth) ? powers_cross_name(navi) : NULL;
}

const char *powers_den_text(int depth) {
	/* (beat the beast, then its power: the first Net's Cybeast, in a run
	 * that did not bring BeastOut; on the Nets after, the run has it) */
	if (run.form != RUN_FORM_MIX && !run_form_crosses()) return depth <= CYCLE_LAYERS && !run_beast_start() ? forms_beast_words() : NULL;
	return depth <= CYCLE_LAYERS && !run_beast_start() ? powers_beast_words() : NULL;
}

bool powers_after_boss(int navi) {
	forms_note_fall(navi);
	if (run.form != RUN_FORM_MIX) return forms_after_boss(navi);
	for (unsigned i = 0; i < sizeof crosses / sizeof *crosses; ++i)
		if (crosses[i].navi == navi && !run.cross) flag_set(crosses[i].flag);
	/* BN5's guardians their Soul, for every battle of the run (docs/game/meta/souls.md,
	 * Souls) */
	bool soul = (guardian_older(navi) || guardian_team(navi)) && !soul_held(navi);
	soul_give(navi);
	/* the Cybeast's fall gives BeastOut for the rest of the run (issue
	 * #109: beat the beast, then its power), as Dad says in his call
	 * (powers_den_text) */
	if (navi == SUPER_CYBEAST) flag_set(BN6_FLAG_BEAST_OUT);
	return soul;
}

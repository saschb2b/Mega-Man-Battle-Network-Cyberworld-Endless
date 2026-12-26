/* A battle in the state's words (director_describe's), which
 * tests/scenarios reads (docs/devtools/scenarios.md, Battles and the
 * run's spine in the state): what kind it is, the phase it stands in, how
 * it ended, its busting level and what its RESULT paid, the form MegaMan fights in, his
 * buster's attack, the statuses its enemies are held in, the panel under
 * him and the metal cubes on the field, the way he faces
 * and the columns of the foes an attack struck, the Virus Pet's call, a swap's form
 * and what the form taken off left at work (issue #733), and the strikes left on the
 * panels by nobody. On the map after one, how the last ended. Reading changes nothing. */
#include "director_state.h"

#include <stdio.h>

#include "battle_swap.h"
#include "bn6.h"
#include "bn6_battler.h"
#include "bn6_link.h"
#include "bn6_panels.h"
#include "boss.h"
#include "chip_entry.h"
#include "emu.h"
#include "glitch.h"
#include "panel_strikes.h"
#include "partner_call.h"
#include "patrol.h"

/* a guardian's, the rival's, a Navi gate's SP, the Glitch layer's copy, one
 * beside GutsMan, a Server's, the one a layer owed at its exit, a
 * HeelNavi's of the area's game (lookout: he saw MegaMan; patrol: he ran
 * into him on his round; ambush: MegaMan got to him), or the layer's own */
static const char *kind(void) {
	return boss_fighting() ? "guardian" : D.duel ? "duel" : tourney_fighting() ? "tourney" : D.gate_fight ? "gate" : glitch_copy_fighting() ? "copy"
		: patrol_fighting() ? "rescue" : D.red_fight ? "red" : D.challenge ? "server" : D.floor_fight ? "floor" : area_game_battle() ? area_game_battle() : "random";
}

static const char *result(void) {
	int r = emu_read8(BN6_BATTLE_RESULT);
	return r == BN6_RESULT_WON ? "won" : r == BN6_RESULT_LOST ? "lost" : r == BN6_RESULT_RAN ? "ran" : r == BN6_RESULT_DRAW ? "draw" : "none";
}

/* none, a Cross (Gregar's five, Falzar's five), Beast Out, alone or in a Cross, BeastOver */
static const char *form(void) {
	static const char *const cross[] = { "none", "HeatCross", "ElecCross", "SlashCross", "EraseCross", "ChargeCross",
		"SpoutCross", "TomahawkCross", "TenguCross", "GroundCross", "DustCross" };
	int v = emu_read8(BN6_BATTLE_FORM);
	return v < (int)(sizeof cross / sizeof *cross) ? cross[v] : v == BN6_FORM_BEAST ? "BeastOut" : v >= BN6_FORM_BEAST_OVER ? "BeastOver"
		: v >= BN6_FORM_CROSS_BEAST ? "CrossBeast" : "other";
}

/* The statuses the enemies in play are held in, as BN6 acts on a hit's
 * (docs/rom/battle.md, Statuses as a hit leaves them): CurAction 4
 * paralysed, 5 dragged, 6 frozen, 7 bubbled; each once */
static void statuses(FILE *f) {
	static const char *const names[4] = { "paralysed", "dragged", "frozen", "bubbled" };
	unsigned seen = 0;
	for (uint32_t k = 0; k < BN6_T1_COUNT; ++k) {
		uint32_t o = BN6_T1_OBJECTS + k * BN6_T1_SIZE;
		int action = emu_read8(o + BN6_T1_ACTION);
		if ((emu_read8(o + BN6_T1_IN_PLAY) & 1) && emu_read8(o + BN6_T1_ALLIANCE) && action >= 4 && action <= 7) seen |= 1u << (action - 4);
	}
	fprintf(f, "foestatus");
	for (int i = 0; i < 4; ++i)
		if (seen >> i & 1) fprintf(f, " %s", names[i]);
	fprintf(f, "%s\n", seen ? "" : " none");
}

static int panel_type(uint32_t col, uint32_t row) {
	return emu_read8(BN6_FIELD_PANELS + (row * BN6_FIELD_COLUMNS + col) * BN6_PANEL_SIZE + BN6_PANEL_TYPE);
}

/* The field's Ice panels (BN6_PANEL_ICE) on rows 1-3, columns 1-6:
 * December's snowed-in fields (docs/game/seasons/december.md) */
static void ice(FILE *f) {
	int n = 0;
	for (uint32_t row = 1; row <= 3; ++row)
		for (uint32_t col = 1; col <= 6; ++col) n += panel_type(col, row) == BN6_PANEL_ICE;
	fprintf(f, "icepanels %d\n", n);
}

/* The panel MegaMan stands on, in a word (docs/game/progression/encounter-groups.md,
 * MegaMan's panel) */
static void underfoot(FILE *f) {
	static const char *const kinds[] = { "gone", "hole", "plain", "cracked", "poison", "holy", "grass", "ice", "volcano" };
	const char *on = "none";
	for (uint32_t k = 0; k < BN6_T1_COUNT; ++k) {
		uint32_t o = BN6_T1_OBJECTS + k * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || emu_read8(o + BN6_T1_ALLIANCE) || !emu_read8(o + BN6_T1_PANEL_X)) continue;
		int type = panel_type(emu_read8(o + BN6_T1_PANEL_X), emu_read8(o + BN6_T1_PANEL_Y));
		on = type < (int)(sizeof kinds / sizeof *kinds) ? kinds[type] : type <= BN6_PANEL_CONVEYOR_END ? "conveyor" : "other";
		break;
	}
	fprintf(f, "megamanpanel %s\n", on);
}

/* The metal cubes on the field, each its column and row: BlastMan's
 * (docs/game/bosses/guardians.md, His field) */
static void cubes(FILE *f) {
	bool any = false;
	fprintf(f, "metalcubes");
	for (uint32_t k = 0; k < BN6_T3_COUNT; ++k) {
		uint32_t o = BN6_T3_OBJECTS + k * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || emu_read8(o + BN6_T1_TYPE) != BN6_T3_METAL_CUBE) continue;
		fprintf(f, " %d%d", emu_read8(o + BN6_T1_PANEL_X), emu_read8(o + BN6_T1_PANEL_Y));
		any = true;
	}
	fprintf(f, "%s\n", any ? "" : " none");
}

/* The way MegaMan faces (BN6_T1_FLIP: turned round on a Surrounded
 * field's L or R) and the columns of the enemies in play that have lost
 * HP, left to right: where an attack struck (issue #838) */
static void aim(FILE *f) {
	const char *faces = "none";
	char hurt[32] = "";
	size_t n = 0;
	for (int col = 1; col <= 6; ++col)
		for (uint32_t k = 0; k < BN6_T1_COUNT; ++k) {
			uint32_t o = BN6_T1_OBJECTS + k * BN6_T1_SIZE;
			if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || emu_read8(o + BN6_T1_PANEL_X) != col) continue;
			if (!emu_read8(o + BN6_T1_ALLIANCE)) faces = emu_read8(o + BN6_T1_FLIP) ? "left" : "right";
			else if (emu_read16(o + BN6_T1_HP) < emu_read16(o + BN6_T1_MAX_HP) && n + 3 < sizeof hurt) {
				n += (size_t)snprintf(hurt + n, sizeof hurt - n, " %d", col);
				break;
			}
		}
	fprintf(f, "megamanfaces %s\nfoeshurt%s\n", faces, n ? hurt : " none");
}

/* The Virus Pet called in it: its chip, whether it is still out, its HP and its KOs */
static void call(FILE *f) {
	PartnerResult r = partner_call_result();
	if (r.calls) fprintf(f, "called %d %s hp %d finishes %d\n", r.chip, r.out ? "out" : "home", r.hp, r.finishes);
	else fprintf(f, "called none\n");
}

/* what the RESULT gives: a chip by its id and code, zenny, HP or BugFrags
 * by their amount (chip_entry.h's reward) */
static void reward(FILE *f, const char *name, uint16_t r) {
	static const char *const kinds[4] = { "chip", "zenny", "hp", "bugfrags" };
	if (!r || r == REWARD_NONE) fprintf(f, "%s none\n", name);
	else if (reward_is_chip(r)) {
		unsigned code = reward_chip_code(r);
		if (code > 26) fprintf(f, "%s chip %u invalid code %u\n", name, reward_chip_id(r), code);
		else fprintf(f, "%s chip %u %c\n", name, reward_chip_id(r), code == 26 ? '*' : (int)('A' + code));
	} else fprintf(f, "%s %s %u\n", name, kinds[reward_kind(r)], reward_amount(r));
}

void battle_state_describe(FILE *f) {
	if (D.battler || D.lab) return;
	if (main_mode() != BN6_MODE_GAME || emu_read8(BN6_GAMESTATE) != BN6_SUB_BATTLE) {
		/* (on the map: the battle before, once one was fought) */
		if (on_map() && emu_read8(BN6_BATTLE_RESULT))
			fprintf(f, "lastbattle %s\nlastlevel %d\nlasttime %d\n", result(), battle_clock_level(), battle_clock_time());
		return;
	}
	int phase = emu_read8(BN6_BATTLE_PHASE);
	fprintf(f, "battle %s\nphase %s\nform %s\n", kind(),
		phase == BN6_PHASE_CUSTOM ? "custom" : phase == BN6_PHASE_FIGHT ? "fight" : phase == BN6_PHASE_RESULTS ? "results" : "other", form());
	/* (the battle's copy of MegaMan's Attack, its level: a buster shot's damage, BusterUp's +1 on it, bn6f sub_801265A, before a
	 * form's bonus) */
	fprintf(f, "busterattack %d\n", emu_read8(BN6_BATTLE_NAVI + BN6_NS_ATTACK) + 1);
	/* (whose times BN6 judges it by as it ends: its record's options) */
	bool boss = emu_read32(emu_read32(BN6_BATTLE_SETTINGS) + BN6_SETTINGS_OPTIONS) & BN6_OPTION_BOSS;
	fprintf(f, "bustingby %s\n", boss ? "boss" : "virus");
	statuses(f);
	ice(f);
	underfoot(f);
	cubes(f);
	aim(f);
	call(f);
	SwapState sw = battle_swap_state();
	if (sw.armed) fprintf(f, "swapform %d\nleftovers %d\nformstrikes %d\n", sw.form + 1, sw.leftovers, sw.striking);
	fprintf(f, "strays %d\n", panel_strikes_stray());
	if (phase != BN6_PHASE_RESULTS) return;
	fprintf(f, "result %s\n", result());
	if (emu_read8(BN6_BATTLE_RESULT) == BN6_RESULT_WON) {
		fprintf(f, "busting %d\n", emu_read8(BN6_BATTLE_BUSTING));
		reward(f, "reward", emu_read16(BN6_BATTLE_REWARD));
		reward(f, "gemreward", emu_read16(BN6_BATTLE_FIND));
	}
}

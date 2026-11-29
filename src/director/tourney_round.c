/* A tournament's round and its champion's prize (tourney_round.h). */
#include "tourney_round.h"

#include <stdio.h>

#include "bn6_fields.h"
#include "bracket.h"
#include "data.h"
#include "debug.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "guardians.h"
#include "layer_objs.h"
#include "loot.h"
#include "pacing.h"
#include "rivals.h"
#include "save.h"
#include "talk.h"
#include "tourney_words.h"
#include "xguardian.h"

int tourney_round_fight(const RunBracket *b, int round) {
	int navi = b->navi[round], version = b->version[round];
	bool moved = guardian_moved(navi);
	Encounter e = moved ? xguardian_encounter(navi, version) : make_boss(run.depth, run.biome, navi);
	if (!moved) e.foes[0].version = version;
	int own = moved ? xguardian_hp(navi, version) : navi_hp(e.foes[0].family, e.foes[0].version);
	int fought = pacing_clock_hp(moved ? b->hp[round] : own, run.clock);
	emu_encounters_hold(false);
	emu_battle_watch(0, true);
	emu_battle_unpaid();
	emu_battle_hp(own, fought);
	emu_battle_force(&e);
	D.challenge = true;
	if (emu_debug_on()) fprintf(stderr, "tournament: round %d, navi %d, enemy id %#x, version %d, HP %d fought at %d\n", round + 1, navi, e.foes[0].id,
		e.foes[0].version, own, fought);
	return fought;
}

void tourney_round_record(const RunBracket *b, int round, bool won) {
	int navi = b->navi[round], hp = emu_read16(BN6_NAVI_HP), max = emu_read16(BN6_NAVI_MAX_HP);
	rival_result(navi, won ? RIVAL_MEGAMAN_WON : RIVAL_NAVI_WON, &(RivalEnd){ 0, won ? hp : 0, won ? max : 0 }, profile.runs + 1);
	/* (the version beaten, for the Battle Lab: lab_navis.h) */
	if (won && navi > 0 && navi < RIVAL_NAVIS && b->version[round] >= 0 && b->version[round] < 8) {
		profile.navi_beaten[navi] |= (uint8_t)(1u << b->version[round]);
		profile_save();
	}
}

int tourney_prize_chips(int rank) { return rank >= 2 ? 3 : rank == 1 ? 2 : 1; }

bool tourney_prize_talk(const RunBracket *b) {
	static TextArchive t;
	static char names[3][24];
	const char *name[3];
	int chip[3], code[3], n = 0;
	for (int r = 3 - tourney_prize_chips(b->rank); r < 3; ++r) {
		int c, id = bracket_chip(b->prize[r], b->prize_version[r], run.depth, &c);
		if (id <= 0) continue;
		ChipInfo ci;
		chip_info(id, &ci);
		snprintf(names[n], sizeof names[n], "%s", ci.name);
		name[n] = names[n];
		chip[n] = id;
		code[n++] = c;
	}
	ta_begin(&t);
	/* (its script sets the layer's won flag as it ends: a quit before it
	 * comes back into the tournament, never past a prize not given) */
	return talk_archive(&t, ta_tourney_prize(&t, b->rank, chip, name, code, n, LAYER_TOURNEY_WON_FLAG));
}

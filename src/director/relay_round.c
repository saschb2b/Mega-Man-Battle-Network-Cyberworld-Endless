/* A Link Relay protocol's battle and Synchro Pick offer (relay_round.h;
 * docs/game/real-op.md). */
#include "relay_round.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bracket.h"
#include "data.h"
#include "debug.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "guardians.h"
#include "loot.h"
#include "navicust.h"
#include "op_battle.h"
#include "pacing.h"
#include "relay_words.h"
#include "talk.h"
#include "xguardian.h"

static uint8_t code_idx(char ch) {
	if (ch >= 'A' && ch <= 'Z') return (uint8_t)(ch - 'A');
	return 26;
}

void relay_round_fight(int rank, int *out_navi, int *out_ver) {
	*out_navi = 0;
	*out_ver = 0;
	emu_encounters_hold(false);
	emu_battle_watch(0, true);
	emu_battle_unpaid();
	op_battle_arm(true, rank >= 2, false);
	if (rank <= 0) {
		/* Protocol 1: act-band virus squad (at least 2 foes). */
		Encounter e = make_encounter(run.depth, run.biome, ENC_NORMAL);
		for (int tries = 0; tries < 6 && e.nfoes < 2; ++tries)
			e = make_encounter(run.depth, run.biome, ENC_NORMAL);
		emu_battle_force(&e);
		D.challenge = true;
		if (emu_debug_on()) fprintf(stderr, "relay: protocol 1 virus squad (%d foes)\n", e.nfoes);
		return;
	}
	/* Protocols 2 & 3: Rogue Navi from the act's tournament pool. */
	RunBracket b;
	bracket_draw(run.depth, rank >= 2 ? 2 : 1, 0, &b);
	int slot = rank >= 2 ? 2 : (int)((run.seed ^ (uint32_t)run.depth) % 3u);
	int navi = b.navi[slot], ver = b.version[slot];
	if (navi <= 0) { navi = b.navi[0]; ver = b.version[0]; }
	*out_navi = navi;
	*out_ver = ver;
	bool moved = guardian_moved(navi);
	Encounter e = moved ? xguardian_encounter(navi, ver) : make_boss(run.depth, run.biome, navi);
	if (!moved) e.foes[0].version = ver;
	int own = moved ? xguardian_hp(navi, ver) : navi_hp(e.foes[0].family, e.foes[0].version);
	int fought = pacing_clock_hp(moved ? b.hp[slot] : own, run.clock);
	emu_battle_hp(own, fought);
	emu_battle_force(&e);
	D.challenge = true;
	if (emu_debug_on()) fprintf(stderr, "relay: protocol %d navi %d ver %d HP %d\n", rank + 1, navi, ver, fought);
}

static bool offer_has_chip(const PickOffer *o, int id) {
	for (int i = 0; i < o->n; ++i)
		if (o->c[i].what == PICK_CHIP && o->c[i].id == id) return true;
	return false;
}

static void add_chip(PickOffer *o, int id, uint8_t code) {
	if (o->n >= PICK_CHIPS || id <= 0) return;
	PickChoice *c = &o->c[o->n++];
	memset(c, 0, sizeof *c);
	c->what = PICK_CHIP;
	c->id = (uint16_t)id;
	c->code = code;
	c->script = -1;
}

static void add_rolled_chip(PickOffer *o, int depth, int bonus_tier) {
	char ch = '*';
	int id = 0;
	for (int tries = 0; tries < 14; ++tries) {
		id = roll_chip(depth, bonus_tier, &ch);
		if (id > 0 && !offer_has_chip(o, id)) break;
	}
	if (id > 0) add_chip(o, id, code_idx(ch));
}

static bool add_operator_program(PickOffer *o) {
	static const uint8_t ops[] = { 2, 1, 14, 4, 29, 3 };   /* Custom1, SuperArmor, ChpShufl, MegFldr1, FldrPak1, Custom2 */
	int nhave = 0;
	while (nhave < (int)sizeof run.programs && run.programs[nhave]) ++nhave;
	int start = (int)((run.seed ^ (uint32_t)run.depth) % (sizeof ops / sizeof *ops));
	for (unsigned k = 0; k < sizeof ops / sizeof *ops; ++k) {
		int p = ops[(start + (int)k) % (int)(sizeof ops / sizeof *ops)];
		if (!navicust_in_pool(p) || navicust_adds_nothing(p, run.programs, nhave)) continue;
		int color = navicust_color(p);
		if (color < 1 || color > 6) continue;
		PickChoice *c = &o->c[o->n++];
		memset(c, 0, sizeof *c);
		c->what = PICK_PROGRAM;
		c->id = (uint16_t)p;
		c->code = (uint8_t)color;
		c->script = -1;
		return true;
	}
	return false;
}

void relay_round_offer(int rank, int navi, int ver, PickOffer *out) {
	memset(out, 0, sizeof *out);
	out->skip = PICK_B_LEAVES;
	if (rank <= 0) {
		/* Protocol 1: PA-completing chip for live folder if any, then 2 folder-coded Standard chips. */
		uint16_t folder[BN6_FOLDER_ENTRIES];
		director_folder_now(folder);
		int pa_code = 26;
		int pa_id = op_find_pa_missing(folder, BN6_FOLDER_ENTRIES, &pa_code);
		if (pa_id > 0) add_chip(out, pa_id, (uint8_t)pa_code);
		while (out->n < PICK_CHIPS) add_rolled_chip(out, run.depth + 1, 2);
		return;
	}
	if (rank == 1) {
		/* Protocol 2: 2 Rare/Mega chips + 1 Operator NaviCust program (fallback 3rd rare chip). */
		add_rolled_chip(out, run.depth + 2, 3);
		add_rolled_chip(out, run.depth + 2, 4);
		if (!add_operator_program(out)) add_rolled_chip(out, run.depth + 3, 4);
		return;
	}
	/* Protocol 3: defeated Rogue Navi's own chip + 2 high-tier SP/Giga-band chips. */
	if (navi > 0) {
		int c = 26, id = bracket_chip(navi, ver, run.depth, false, &c);
		if (id > 0) add_chip(out, id, (uint8_t)c);
	}
	while (out->n < PICK_CHIPS) add_rolled_chip(out, run.depth + 4, 5);
}

bool relay_round_give(const PickChoice *c, bool full_heal, int taken_flag) {
	static TextArchive t;
	ta_begin(&t);
	int script;
	if (c->what == PICK_PROGRAM) {
		script = ta_relay_take_program(&t, (int)c->id * 4, (int)c->code, taken_flag);
	} else {
		ChipInfo ci;
		chip_info((int)c->id, &ci);
		script = ta_relay_take_chip(&t, (int)c->id, ci.name, (int)c->code, full_heal, taken_flag);
	}
	return talk_archive(&t, script);
}

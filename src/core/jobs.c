/* The board rotates by act. A post costs a decision in this dive and
 * pays from this dive's economy (docs/world/home/jobs.md). */
#include "jobs.h"

#include <string.h>

#include "data.h"
#include "economy.h"
#include "game.h"
#include "loot.h"
#include "pacing.h"

int jobs_act(int depth) { return pacing_act(depth) + PACING_ACTS * pacing_loop(depth); }

/* Disjoint hands make all three offers different. Deal each once before
 * repeating. The first hand eases in with a trade, a battle style and
 * a field trip. Keep the one-layer Nest free of multi-layer errands. */
enum { HAND = PACING_ACTS };
static const uint8_t kinds_of[JOB_ASKERS][HAND] = {
	[JOB_BOARD] = { JOB_BRING, JOB_VOW, JOB_DRY, JOB_RESERVE, JOB_SOLO, JOB_RACE, JOB_EDGE },
	[JOB_CLUB] = { JOB_QUICK, JOB_CLEAN, JOB_STREAK, JOB_RANK, JOB_FLASH, JOB_LOCK, JOB_RALLY },
	[JOB_LAB] = { JOB_EXPLORE, JOB_SURVEY, JOB_PAIR, JOB_PICK, JOB_LINK, JOB_FIELD, JOB_QUIET },
};

int jobs_asker(int kind) {
	for (int k = 0; k < JOB_ASKERS; ++k)
		for (int i = 0; i < HAND; ++i)
			if (kinds_of[k][i] == kind) return k;
	return -1;
}

const char *jobs_name(int kind) {
	static const char *const names[JOB_KINDS] = { "none", "clean", "quick", "explore", "bring", "vow",
		"dry", "race", "reserve", "streak", "flash", "rank", "survey", "pair", "pick", "field",
		"solo", "edge", "lock", "rally", "quiet", "link" };
	return names[kind >= 0 && kind < JOB_KINDS ? kind : 0];
}

static uint8_t deal(uint32_t seed, int a, int k) {
	uint8_t hand[HAND];
	memcpy(hand, kinds_of[k], sizeof hand);
	rng_seed(seed ^ 0x4A4F4253u ^ (uint32_t)(a / HAND + 1) * 0x9E3779B9u ^ (uint32_t)k * 0x85EBCA6Bu);
	/* Deal the Nest first from the last three cards (two for the lab).
	 * They can be finished in one layer. Never overwrite another draw. */
	int nest = rng_range(HAND - (k == JOB_LAB ? 2 : 3), HAND - 1);
	hand[HAND - 1] = hand[nest];
	hand[nest] = kinds_of[k][HAND - 1];
	for (int i = 0; i < HAND - 2; ++i) {
		int last = i == 0 && a < HAND ? (k == JOB_BOARD ? 0 : 1) : HAND - 2;
		int pick = rng_range(i, last);
		uint8_t tmp = hand[i];
		hand[i] = hand[pick];
		hand[pick] = tmp;
	}
	return hand[a % HAND];
}

/* Fixed BN6 prizes. Prefer a wildcard, then one of the folder's codes.
 * Store the actual code now so a later edit can't change the promise. */
static const uint16_t prize[JOB_KINDS] = {
	[JOB_DRY] = 180,     /* Barr200 */
	[JOB_RACE] = 174,    /* FullCust */
	[JOB_RESERVE] = 177, /* Invisibl */
	[JOB_SOLO] = 8,      /* SuprVulc */
	[JOB_EDGE] = 182,    /* LifeAur */
	[JOB_FLASH] = 195,   /* Atk+30 */
	[JOB_LOCK] = 163,    /* AreaGrab */
	[JOB_RALLY] = 161,   /* Recov300 */
	[JOB_FIELD] = 187,   /* AntiDmg */
	[JOB_LINK] = 193,    /* Navi+20 */
};

static void chip_pay(Job *j, int id, char code) {
	j->pay_kind = PAY_CHIP;
	j->pay = (uint16_t)id;
	j->code = (uint8_t)(code == '*' ? 26 : code - 'A');
}

/* what `j` asks and pays, for act `a` beginning on layer `depth` */
static void terms(Job *j, int a, int depth) {
	int id = prize[j->kind];
	if (id) {
		ChipInfo ci;
		chip_info(id, &ci);
		char code = strchr(ci.codes, '*') ? '*' : loot_fit_code(id, ci.ncodes ? ci.codes[0] : '*', true);
		chip_pay(j, id, code);
		j->need = (uint8_t)(j->kind == JOB_LINK ? 2 : 1);
		return;
	}
	switch (j->kind) {
	case JOB_QUIET:
	case JOB_STREAK:
	case JOB_RANK:
		j->need = (uint8_t)(j->kind == JOB_QUIET ? 1 : 2);
		j->pay_kind = PAY_BUGFRAGS;
		j->pay = (uint16_t)(5 + 2 * a);
		break;
	case JOB_SURVEY:
	case JOB_PAIR:
	case JOB_PICK:
	case JOB_CLEAN:
	case JOB_EXPLORE:
		if (j->kind == JOB_CLEAN) j->need = (uint8_t)(a >= 2 ? 3 : 2);
		else if (j->kind == JOB_SURVEY) j->need = (uint8_t)(4 + (a >= 2));
		else if (j->kind != JOB_EXPLORE) j->need = 2;
		j->pay_kind = PAY_ZENNY;
		j->pay = (uint16_t)econ_payout(ECON_REQUEST, depth, 0);
		break;
	case JOB_QUICK:
		j->need = 3;
		j->pay_kind = PAY_BUGFRAGS;
		j->pay = (uint16_t)(5 + 2 * a);
		break;
	case JOB_BRING: {
		static const uint8_t elements[4] = { ELEM_FIRE, ELEM_AQUA, ELEM_ELEC, ELEM_WOOD };
		j->need = elements[rng_range(0, 3)];
		char code;
		id = roll_chip(depth, 1, &code);
		chip_pay(j, id, loot_fit_code(id, code, true));
		break;
	}
	case JOB_VOW:
		/* (two: a kept vow forgoes the act's patches, two or three halves
		 * of MegaMan's HP, and one HPMemory, below a dealer's 800 zenny for
		 * one, read as no reward for the risk, session 69) */
		j->pay_kind = PAY_HPMEMORY;
		j->pay = 2;
		break;
	default:
		break;
	}
}

void jobs_offers(uint32_t seed, int depth, Job out[JOB_ASKERS]) {
	uint32_t was = rng_state();
	/* (home's requests pay in BN6's chips, whatever net the layer before
	 * was: loot.h, loot_older_share) */
	int older = loot_older_share;
	loot_older_share = 0;
	int a = jobs_act(depth);
	memset(out, 0, sizeof *out * JOB_ASKERS);
	for (int k = 0; k < JOB_ASKERS; ++k) {
		Job *j = &out[k];
		j->asker = (uint8_t)k;
		j->kind = deal(seed, a, k);
		/* Separate the price roll from the deal. */
		if (j->kind == JOB_BRING) {
			rng_seed(seed ^ 0x4A4F4253u ^ (uint32_t)depth * 0x9E3779B9u);
			(void)rng_range(0, 1);   /* keep the original first trade */
		}
		j->act = (uint8_t)a;
		j->depth = (uint16_t)depth;
		terms(j, a > 255 ? 255 : a, depth);
	}
	loot_older_share = older;
	rng_restore(was);
}

void jobs_at_hp_cap(Job *j) {
	if (j->pay_kind != PAY_HPMEMORY) return;
	j->pay_kind = PAY_ZENNY;
	j->pay = (uint16_t)econ_payout(ECON_REQUEST, j->depth, 0);
}

bool jobs_due(const Job *j, int depth) { return j->kind != JOB_NONE && j->state && jobs_act(depth) > jobs_act(j->depth); }

bool jobs_vow_holds(const Job *j, int depth) { return j->kind == JOB_VOW && j->state == JOB_TAKEN && !jobs_due(j, depth); }

static bool add(Job *j, int count) {
	if (count <= 0) return false;
	int total = j->got + count;
	j->got = (uint8_t)(total < j->need ? total : j->need);
	if (j->got < j->need) return false;
	j->state = JOB_DONE;
	return true;
}

bool jobs_battle(Job *j, bool won, int hp_lost, int frames, int rank, int ground) {
	if (j->state != JOB_TAKEN) return false;
	bool clean = won && hp_lost <= 0;
	if (j->kind == JOB_STREAK && !clean) j->got = 0;
	if (!won) return false;
	switch (j->kind) {
	case JOB_LOCK: return add(j, ground >= 0 && ground <= 3);
	case JOB_RALLY: return add(j, hp_lost < 0);
	case JOB_QUIET: j->got = 1; return false;
	case JOB_FIELD: if (clean) j->got = 1; return false;
	case JOB_CLEAN:
	case JOB_STREAK: return add(j, clean);
	case JOB_QUICK: return add(j, frames > 0 && frames <= JOB_QUICK_FRAMES);
	case JOB_FLASH: return add(j, clean && frames > 0 && frames <= JOB_FLASH_FRAMES);
	case JOB_RANK: return add(j, rank >= 9);
	default: return false;
	}
}

bool jobs_layer_left(Job *j, int nmd, int opened) {
	if (j->state != JOB_TAKEN) return false;
	switch (j->kind) {
	case JOB_SURVEY: return add(j, opened);
	case JOB_PAIR: return add(j, opened >= 2);
	case JOB_PICK: return add(j, opened == 1);
	case JOB_QUIET:
	case JOB_FIELD:
		if (j->got && (j->kind == JOB_QUIET ? nmd > 0 && !opened : opened >= 2)) break;
		j->got = 0;
		return false;
	case JOB_EXPLORE:
		if (nmd < JOB_EXPLORE_LEAST || opened < nmd) return false;
		break;
	default: return false;
	}
	j->state = JOB_DONE;
	return true;
}

void jobs_recovery(Job *j) {
	if (j->state == JOB_TAKEN && j->kind == JOB_DRY) j->state = JOB_FAILED;
}

void jobs_combo(Job *j, bool advance, bool navi) {
	if (j->state != JOB_TAKEN) return;
	if (j->kind == JOB_SOLO && navi) j->state = JOB_FAILED;
	if (j->kind == JOB_LINK) add(j, advance ? j->need : navi);
}

bool jobs_heal(Job *j) {
	if (j->state != JOB_TAKEN || j->kind != JOB_VOW) return false;
	j->state = JOB_FAILED;
	return true;
}

bool jobs_guardian(Job *j, int hp, int max_hp, int frames) {
	if (j->state != JOB_TAKEN) return false;
	bool met;
	switch (j->kind) {
	case JOB_VOW:
	case JOB_SOLO:
	case JOB_DRY: met = true; break;
	case JOB_RACE: met = frames > 0 && frames <= JOB_RACE_FRAMES; break;
	case JOB_EDGE: met = hp > 0 && hp * 4 <= max_hp; break;
	case JOB_RESERVE: met = max_hp > 0 && hp * 2 > max_hp; break;
	default: return false;
	}
	j->state = met ? JOB_DONE : JOB_FAILED;
	return true;
}

void jobs_dev(Job *j, uint32_t seed, int depth, bool home, int kind, int state) {
	if (kind <= JOB_NONE || kind >= JOB_KINDS) return;
	int at = home && depth > 3 ? depth - 3 : depth, asker = jobs_asker(kind);
	*j = (Job){ .asker = (uint8_t)asker, .kind = (uint8_t)kind, .depth = (uint16_t)at, .act = (uint8_t)jobs_act(at) };
	uint32_t was = rng_state();
	terms(j, j->act, at);
	rng_restore(was);
	j->state = (uint8_t)(state > 0 ? state : JOB_TAKEN);
	j->got = j->state == JOB_DONE ? j->need : 0;
}

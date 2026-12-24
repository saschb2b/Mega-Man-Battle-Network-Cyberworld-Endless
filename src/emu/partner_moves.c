/* A called virus's attack by its family (partner_moves.h).
 *
 * A virus of BN6's hops about, waits its turn among its own kind and only
 * then attacks: a Swordy V3 after three hops, 250 frames from its arrival.
 * Each family's decision is a few steps (BN6_AI_STEP) of which one begins
 * the attack, so a called one is put at that step, with what the steps
 * before it would have left. The attack itself, its aim and its frames stay
 * the family's own code. */
#include "partner_moves.h"

#include <stdlib.h>

#include "bn6.h"
#include "bn6_called.h"
#include "hook.h"
#include "xchips_partner.h"

enum { V1 = 1 << PET_V1, V2 = 1 << PET_V2, V3 = 1 << PET_V3, SP = 1 << PET_SP, RARE = 1 << PET_RARE, RARE2 = 1 << PET_RARE2, ALL = 0x3F };
enum { KILLREYE = 5, PULSBULB = 18, BIGHAT = 19, GUNNER = 23, CRAGGER = 28, NGHTMARE = 29 };
typedef enum { AI, SELF } Where;   /* in its AI data, or in the virus itself */

/* what is written as it decides, by family and form. A Gunner, a StarFish,
 * a WindBox, an Armadill and the Swordys that cut along their row attack by
 * themselves once a foe is there. */
static const struct { uint8_t ai, forms, where, at, size, value; } starts[] = {
	{ 1, ALL, AI, BN6_AI_STEP, 1, 0x0C },            /* Mettaur's wave */
	{ 2, ALL, AI, BN6_AI_STEP, 1, 0x08 },            /* Piranha's arrow */
	{ 3, ALL, AI, BN6_AI_STEP, 1, 0x04 },            /* HeadyA */
	{ 4, V3 | RARE2, AI, BN6_AI_STEP_TURN, 1, 3 },   /* Swordy: its three hops done, the warp to its foe */
	{ KILLREYE, ALL, AI, BN6_AI_STEP, 1, 0x04 },     /* the beam where it looks */
	{ 6, ALL, AI, BN6_AI_STEP, 1, 0x04 },            /* Quaker's jump */
	{ 7, ALL, AI, BN6_AI_STEP, 1, 0x08 },            /* Catack's shot */
	{ 7, ALL, SELF, BN6_VIRUS_TURN, 4, 0 },
	{ 8, ALL, SELF, BN6_VIRUS_TURN, 4, 0 },          /* Champy's punch */
	{ 11, ALL, AI, BN6_AI_STEP, 1, 0x0C },           /* OldStov's fire */
	{ 12, ALL, AI, BN6_AI_STEP, 1, 0x04 },           /* HntdCndl's flame */
	{ 14, ALL, AI, BN6_AI_STEP_TURN, 1, 3 },         /* Puffy: its three drifts done */
	{ 14, ALL, SELF, BN6_VIRUS_FRAMES, 2, 0 },
	{ 16, ALL, AI, BN6_AI_STEP, 1, 0x04 },           /* ErthDrgn's dive */
	{ 17, ALL, SELF, BN6_VIRUS_TURN, 4, 1 },         /* ScarCrow */
	{ PULSBULB, ALL, AI, BN6_AI_STEP, 1, 0x08 },     /* the slide up to its foe, and the pulse */
	{ PULSBULB, ALL, AI, BN6_AI_STEP_AT, 2, 0 },
	{ PULSBULB, ALL, SELF, BN6_VIRUS_FRAMES, 4, 1 },
	{ BIGHAT, ALL, AI, BN6_AI_STEP, 1, 0x04 },       /* the bomb from its hat */
	{ 20, ALL, AI, BN6_AI_STEP_TURN, 1, 0 },         /* BombCorn: a throw, no hop */
	{ 21, ALL, AI, BN6_AI_STEP, 1, 0x08 },           /* Shrubby: its move done */
	{ 21, ALL, AI, BN6_AI_ATTACK_VARS + BN6_ATTACK_MOVED, 1, 1 },
	{ 22, ALL, AI, BN6_AI_STEP, 1, 0x04 },           /* HonyBmbr's bees, no move first */
	{ 22, ALL, AI, BN6_AI_STEP_FRAMES, 2, 0xFF },
	{ 22, ALL, SELF, BN6_VIRUS_TURN, 4, 1 },
	{ 24, ALL, AI, BN6_AI_STEP, 1, 0x04 },           /* FgtrPlne's flight down its row, no bombs */
	{ 24, ALL, AI, BN6_AI_STEP_TURN, 1, 0 },
	{ 26, ALL, AI, BN6_AI_STEP, 1, 0x08 },           /* SnakeArm */
	{ CRAGGER, ALL, AI, BN6_AI_STEP, 1, 0x08 },      /* its fist */
};

enum { CRAGGER_THROWS = 8, GUNNER_FIRES = 8 };   /* the phase of its attack in which its fist is off, its crosshair on its foe */

/* the families that strike along their row with no foe in it: the others' own code asks for one */
#define STRIKES_BLIND (1u << 1 | 1u << 2 | 1u << 3 | 1u << KILLREYE | 1u << 7 | 1u << 11 | 1u << 15 | 1u << 17 | 1u << PULSBULB | \
	1u << 21 | 1u << 24)

/* the families whose own body is the blow: ErthDrgn, FgtrPlne, SnakeArm and Armadill. The others' is a thing they send out. */
#define STRIKES_BODILY (1u << 16 | 1u << 24 | 1u << 26 | 1u << 27)

/* a column's step the way it faces (as BN6's 0x0800E2CA) */
static int ahead(uint32_t o) { return (hook_read8(o + BN6_T1_ALLIANCE) ^ hook_read8(o + BN6_T1_FLIP)) & 1 ? -1 : 1; }

/* an actor of the other side's with HP left */
static bool foe_at(uint32_t foe, unsigned side) {
	return (hook_read8(foe + BN6_T1_IN_PLAY) & 1) && !hook_read8(foe + BN6_T1_TYPE) && hook_read8(foe + BN6_T1_ALLIANCE) != side && hook_read16(foe + BN6_T1_HP);
}

uint32_t partner_foe(uint32_t o, int reach) {
	unsigned side = hook_read8(o + BN6_T1_ALLIANCE);
	int column = hook_read8(o + BN6_T1_PANEL_X), row = hook_read8(o + BN6_T1_PANEL_Y), best = 99;
	uint32_t found = 0;
	for (uint32_t foe = BN6_T1_OBJECTS; foe < BN6_T1_OBJECTS + BN6_T1_COUNT * BN6_T1_SIZE; foe += BN6_T1_SIZE) {
		if (!foe_at(foe, side)) continue;
		int far = (hook_read8(foe + BN6_T1_PANEL_X) - column) * ahead(o), rows = hook_read8(foe + BN6_T1_PANEL_Y) - row;
		bool there = reach == PET_ANY || (far > 0 && far <= reach && !rows) || (reach == PET_NEAR && far == 1 && rows >= -1 && rows <= 1);
		if (far < 0) far = -far;
		if (!there || far >= best) continue;
		best = far;
		found = foe;
	}
	return found;
}

/* the foe nearest to a panel */
static uint32_t foe_by(uint32_t o, int column, int row) {
	unsigned side = hook_read8(o + BN6_T1_ALLIANCE);
	int best = 99;
	uint32_t found = 0;
	for (uint32_t foe = BN6_T1_OBJECTS; foe < BN6_T1_OBJECTS + BN6_T1_COUNT * BN6_T1_SIZE; foe += BN6_T1_SIZE) {
		if (!foe_at(foe, side)) continue;
		int far = abs(hook_read8(foe + BN6_T1_PANEL_X) - column) + abs(hook_read8(foe + BN6_T1_PANEL_Y) - row);
		if (far >= best) continue;
		best = far;
		found = foe;
	}
	return found;
}

/* whether a foe stands in the column in front, any row: where a Nghtmare's slash falls */
static bool in_front(uint32_t o) {
	int column = hook_read8(o + BN6_T1_PANEL_X) + ahead(o);
	uint32_t foe = partner_foe(o, PET_ANY);
	return foe && hook_read8(foe + BN6_T1_PANEL_X) == column;
}

static void put(uint32_t at, unsigned size, unsigned value) {
	if (size == 1) hook_write8(at, (uint8_t)value);
	else if (size == 2) hook_write16(at, (uint16_t)value);
	else hook_write32(at, value);
}

/* A PulsBulb slides up to the panel of the actor it aims at, read from him
 * as it starts. With none in its row it is shown two bytes of its own that
 * say the row's far end. */
static void slides(uint32_t o, uint32_t data, uint32_t foe) {
	uint32_t at = foe ? foe : o;
	hook_write8(o + BN6_VIRUS_FOE_X, foe ? hook_read8(foe + BN6_T1_PANEL_X) : ahead(o) > 0 ? 6 : 1);
	hook_write8(o + BN6_VIRUS_FOE_Y, hook_read8(at + BN6_T1_PANEL_Y));
	hook_write32(data + BN6_AI_ATTACK_VARS + BN6_ATTACK_FOE, foe ? foe : o + BN6_VIRUS_FOE_X - BN6_T1_PANEL_X);
}

void partner_attacks(uint32_t o, int ai, int form) {
	uint32_t data = hook_read32(o + BN6_T1_AI_DATA);
	for (unsigned i = 0; i < sizeof starts / sizeof *starts; ++i)
		if (starts[i].ai == ai && (starts[i].forms & 1u << form))
			put((starts[i].where == AI ? data : o) + starts[i].at, starts[i].size, starts[i].value);
	uint32_t foe = partner_foe(o, partner_blow(ai, form).reach);
	if (ai == KILLREYE) hook_write8(o + BN6_VIRUS_LOOK, hook_read8(o + BN6_T1_PANEL_Y) != 1);
	/* (its step 0x0C is a walk; it has one that shoots and one that cuts) */
	if (ai == PET_DARKMECH && hook_read8(data + BN6_AI_STEP) == 0x0C) hook_write8(data + BN6_AI_STEP, 0x04);
	if (ai == NGHTMARE) hook_write8(data + BN6_AI_STEP, in_front(o) ? 0x04 : 0x08);   /* the slash, or the warp in front of its foe */
	if (ai == PULSBULB) slides(o, data, foe);
}

bool partner_swings(int ai) { return STRIKES_BLIND >> ai & 1; }
bool partner_rams(int ai) { return STRIKES_BODILY >> ai & 1; }

bool partner_aims(uint32_t o, int ai) {
	uint32_t vars = hook_read32(o + BN6_T1_AI_DATA) + BN6_AI_ATTACK_VARS, foe = partner_foe(o, PET_ANY);
	unsigned phase = hook_read8(vars);
	if (hook_read8(o + BN6_T1_ACTION) <= BN6_ACTION_WAITS || !foe) return true;
	if (ai == GUNNER) foe = foe_by(o, hook_read8(vars + BN6_ATTACK_TO_X), hook_read8(vars + BN6_ATTACK_TO_Y));
	uint8_t x = hook_read8(foe + BN6_T1_PANEL_X), y = hook_read8(foe + BN6_T1_PANEL_Y);
	if (ai == BIGHAT && !phase) hook_write8(vars + BN6_ATTACK_AIM, (uint8_t)(y << 4 | x));
	if ((ai == CRAGGER && phase < CRAGGER_THROWS) || (ai == GUNNER && phase == GUNNER_FIRES)) {
		hook_write8(vars + BN6_ATTACK_TO_X, x);
		hook_write8(vars + BN6_ATTACK_TO_Y, y);
	}
	return ai != NGHTMARE || hook_read8(o + BN6_T1_ACTION) != BN6_ACTION_STRIKES || phase || in_front(o);
}

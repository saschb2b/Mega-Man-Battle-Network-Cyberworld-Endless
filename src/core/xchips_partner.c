/* What a called virus does (docs/game/virus-partner-call.md, What a call deals).
 *
 * BN6's own numbers for these attacks run from a Mettaur's 10 to 200 a hit,
 * and a HonyBmbr lands fifteen of them: made against MegaMan, no measure
 * for a chip. A call deals what its chip says, whatever the family: about
 * the Navi chip whose place it takes, a step up a form, some more where it
 * asks more of the player (its own row; two panels' reach) than where it
 * finds its foe by itself. */
#include "xchips_partner.h"

typedef struct {
	uint8_t power[PARTNER_FORMS];   /* V1, V2, V3, SP, Rare, Rare2 */
	uint8_t hits[PARTNER_FORMS], reach[PARTNER_FORMS];
} Family;

#define SIX(n) { n, n, n, n, n, n }
#define FINDS { 80, 110, 140, 180, 140, 180 }, SIX(1), SIX(PET_ANY)
#define LATE { 100, 130, 160, 200, 160, 200 }, SIX(1), SIX(PET_ANY)      /* ... and is a while getting there: a foe that moves is often gone */
#define AHEAD { 90, 120, 150, 190, 150, 190 }, SIX(1), SIX(PET_ROW)

static const Family family[PARTNER_FAMILIES + 1] = {
	[1] = { AHEAD },    /* Mettaur */
	[2] = { AHEAD },    /* Piranha */
	[PET_HEADYA] = { AHEAD },
	[4] = { { 110, 130, 150, 210, 160, 190 }, SIX(1), { PET_NEAR, PET_NEAR, PET_ANY, PET_NEAR, PET_NEAR, PET_ANY } },   /* Swordy */
	[5] = { AHEAD },    /* KillrEye */
	[6] = { FINDS },    /* Quaker */
	[7] = { AHEAD },    /* Catack */
	[8] = { { 90, 120, 150, 190, 150, 190 }, { 1, 1, 2, 2, 2, 2 }, SIX(PET_ROW) },   /* Champy */
	[PET_WINDBOX] = { SIX(0), SIX(0), SIX(PET_ANY) },
	[11] = { AHEAD },   /* OldStov */
	[12] = { FINDS },   /* HntdCndl */
	[14] = { FINDS },   /* Puffy */
	[15] = { { 105, 135, 165, 210, 165, 210 }, SIX(3), SIX(PET_ROW) },   /* StarFish */
	[16] = { FINDS },   /* ErthDrgn */
	[17] = { AHEAD },   /* ScarCrow */
	[18] = { AHEAD },   /* PulsBulb */
	[19] = { LATE },    /* BigHat */
	[20] = { FINDS },   /* BombCorn */
	[21] = { AHEAD },   /* Shrubby */
	[PET_HONYBMBR] = { { 80, 110, 140, 180, 140, 180 }, SIX(5), SIX(PET_ANY) },
	[23] = { { 90, 120, 150, 210, 150, 210 }, { 3, 5, 3, 7, 3, 7 }, SIX(PET_ROW) },   /* Gunner */
	[24] = { AHEAD },   /* FgtrPlne */
	[PET_DARKMECH] = { FINDS },
	[26] = { FINDS },   /* SnakeArm */
	[27] = { AHEAD },   /* Armadill */
	[28] = { FINDS },   /* Cragger */
	[29] = { LATE },    /* Nghtmare */
};

PartnerBlow partner_blow(int ai, int form) {
	if (!partner_family(ai) || form < 0 || form >= PARTNER_FORMS) return (PartnerBlow){ 0, 0, PET_ANY };
	const Family *f = &family[ai];
	return (PartnerBlow){ f->power[form], f->hits[form], f->reach[form] };
}

int partner_wind(int form) {
	static const uint8_t seconds[PARTNER_FORMS] = { 6, 8, 10, 12, 10, 12 };
	return form >= 0 && form < PARTNER_FORMS ? seconds[form] : 0;
}

/* A call is a single Mega chip. Its id also carries the form to another
 * core, including a replay. See docs/game/virus-partner-call.md. */
#ifndef CW_XCHIPS_PARTNER_H
#define CW_XCHIPS_PARTNER_H
#include <stdbool.h>
#include <stdint.h>

enum { PARTNER_FIRST = 768, PARTNER_FORMS = 6, PARTNER_FAMILIES = 29, PARTNER_ATTACK = 0x5F };
enum { PET_V1, PET_V2, PET_V3, PET_SP, PET_RARE, PET_RARE2 };

const char *partner_rank(int form);

static inline bool partner_family(int ai) {
	return ai >= 1 && ai <= PARTNER_FAMILIES && ai != 10 && ai != 13;
}
static inline int partner_id(int ai, int form) { return (ai - 1) * PARTNER_FORMS + form + 1; }
static inline int partner_chip(int ai, int form) { return PARTNER_FIRST + partner_id(ai, form) - 1; }
static inline int partner_ai(int chip) {
	if (chip < PARTNER_FIRST || chip >= PARTNER_FIRST + PARTNER_FAMILIES * PARTNER_FORMS) return 0;
	int ai = (chip - PARTNER_FIRST) / PARTNER_FORMS + 1;
	return partner_family(ai) ? ai : 0;
}
static inline int partner_form(int chip) { return (chip - PARTNER_FIRST) % PARTNER_FORMS; }
/* What a call does (xchips_partner.c): the damage its attack deals in all,
 * which the chip shows (0: a WindBox's wind, which deals none), the hits
 * that share it (a HonyBmbr sends more bees than that), and the foes it
 * reaches: PET_ANY wherever they stand, else those at most so many columns
 * ahead in its own row. */
enum { PET_ANY = 0, PET_NEAR = 2, PET_ROW = 6 };
enum { PET_HEADYA = 3, PET_WINDBOX = 9, PET_HONYBMBR = 22, PET_DARKMECH = 25 };
typedef struct { uint8_t power, hits, reach; } PartnerBlow;
PartnerBlow partner_blow(int ai, int form);
/* A WindBox's wind: the seconds it lasts, and whether it draws the foes to
 * the front, as BN6's V2, SP and Rare2 do (BN6_WINDBOX_BLOWS), where the
 * others push them back. */
int partner_wind(int form);
static inline bool partner_pulls(int form) { return form & 1; }

static inline int partner_mb(int form) {
	static const uint8_t mb[PARTNER_FORMS] = { 4, 8, 12, 20, 12, 20 };
	return form >= 0 && form < PARTNER_FORMS ? mb[form] : 0;
}
#endif

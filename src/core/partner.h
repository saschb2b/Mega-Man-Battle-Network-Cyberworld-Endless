/* A family's run lives beside the checkpoint. Only its story survives.
 * See docs/game/virus-partner.md. */
#ifndef CW_PARTNER_H
#define CW_PARTNER_H

#include "xchips_partner.h"

enum { PARTNER_V2_BATTLES = 2, PARTNER_V3_BATTLES = 5, PARTNER_RARE_FINISHES = 2 };
enum { PET_LOST = 1, PET_WON, PET_LEFT };
enum { PET_GROWN = 1, PET_HURT };

typedef struct {
	uint16_t hp, battles, calls, finishes, guardians, branch;
	uint8_t form, forms, code, visits;
} PartnerTrip;

typedef struct {
	PartnerTrip family[PARTNER_FAMILIES + 1];
	uint8_t active, assigned, reserved, notice;
} PartnerRun;

typedef struct {
	uint32_t runs, calls, finishes, guardians;
	uint16_t last_calls, last_finishes;
	uint8_t forms, high, last_form, end;
} PartnerHistory;

PartnerRun *partner_run(void);
bool partner_open(int ai);
int partner_next(int ai, int dir, bool none);
int partner_max(int ai, int form);
int partner_current(void);
int partner_best(int ai);
void partner_choose(int ai, int code);
void partner_rest(void);
void partner_record(const PartnerRun *trip, int end);
void partner_battle(int chip, int hp, int calls, int finishes, bool guardian);
const char *partner_rank(int form);
#endif

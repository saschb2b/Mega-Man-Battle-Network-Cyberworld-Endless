/* The checkpoint owns current HP. The profile owns the family and its forms.
 * See docs/game/virus-partner.md. */
#ifndef CW_PARTNER_H
#define CW_PARTNER_H

#include "xchips_partner.h"

enum { CARE_PET = 1, CARE_FETCH = 2, CARE_SONG = 4, CARE_POND = 8 };
enum { CARE_NEEDED = 2, RARE_FINISHES = 3 };
enum { FEAT_WIN = 1, FEAT_BOSS = 2, FEAT_LAST = 4 };
enum { PET_LOST = 1, PET_WON, PET_LEFT };
enum { PET_HURT = 2, PET_PROUD = 4 };   /* PartnerRun.notice, what the map is to hear of it: deleted; a feat of its own (1 was an old checkpoint's growth notice) */

typedef struct {
	uint8_t care, food, feats, rare, selected;
} PartnerGrowth;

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
/* The BtlrCard is the player's own: a den at home, and partners from it.
 * The one a Virus Battler lends on the week's dive opens neither. */
bool partner_card(void);
bool partner_open(int ai);
int partner_next(int ai, int dir, bool none);
int partner_max(int ai, int form);
int partner_current(void);
int partner_best(int ai);
void partner_choose(int ai, int code);
/* Restore all partners. Remember one family's change for the homecoming. */
typedef struct { int ai, before, full; } PartnerRecovery;
PartnerRecovery partner_rest(void);
void partner_record(const PartnerRun *trip, int end);
void partner_battle(int chip, int hp, int calls, int finishes, int result);
int partner_home_form(int ai);
int partner_form_now(int ai);
bool partner_learned(int ai, int form);
bool partner_target(int ai, int form);
int partner_food(int form);
int partner_care_count(int ai);
void partner_care(int ai, unsigned activity);
bool partner_ready(int ai, int form);
bool partner_change(int ai, int form);
#endif

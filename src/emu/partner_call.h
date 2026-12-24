/* The one chip that calls a BtlrCard virus. See docs/game/virus-partner-call.md. */
#ifndef CW_PARTNER_CALL_H
#define CW_PARTNER_CALL_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
	uint16_t chip, hp, calls, finishes;
	bool navi, out;   /* a Navi among its finishes; still on the field */
} PartnerResult;

bool partner_call_install(void);
/* Called from the deck hook. Guests on a spare core always start fresh. */
int partner_call_out(void);
void partner_call_share(int slot, unsigned seat, uint16_t hp);
bool partner_call_take(int slot, unsigned seat);
void partner_call_begin(int chip, int hp);
PartnerResult partner_call_result(void);
#endif

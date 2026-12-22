/* Shared by the receiver and its display. Only the update changes it. */
#ifndef CW_CROSSTALK_STATE_H
#define CW_CROSSTALK_STATE_H

#include <stdbool.h>
#include <stdint.h>
#include "groups.h"
#include "rom_text.h"   /* ROM_NAME */

typedef struct {
	bool here, field, known[3];
	int sx[5], sy[5];  /* screen centres of three pads and two relays */
	int shift, cursor, chosen, frame, moved, go, built;
	int relays, fight, note;  /* bit per relay, 1 west / 2 east / 3 finale, last win to announce */
	GroupFill trio, packs[3];
	char names[3][ROM_NAME];
} Radio;
extern Radio CT;

static inline int radio_foe(int signal) { return (signal + CT.shift) % 3; }
bool radio_groups(int depth, uint32_t seed, GroupFill *trio, GroupFill *packs);
void radio_field_update(void);
void radio_pad(int i, int *x, int *y);
void radio_field_reset(void);
#endif

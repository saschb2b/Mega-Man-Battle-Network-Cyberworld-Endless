/* Shared by the receiver and its display. Only the update changes it. */
#ifndef CW_CROSSTALK_STATE_H
#define CW_CROSSTALK_STATE_H

#include <stdbool.h>
#include <stdint.h>
#include "groups.h"
#include "qr.h"

typedef struct {
	bool here, up, paired, pairing, error, ready;
	int shift, cursor, chosen, frame, ping, echo, go, built;
	uint32_t was;
	GroupFill trio;
	char names[3][24];
	uint8_t code[QR_MAX * QR_MAX];
	int size;
} Radio;
extern Radio CT;

static inline int radio_foe(int signal) { return (signal + CT.shift) % 3; }
bool radio_trio(int depth, uint32_t seed, GroupFill *out);
void radio_field_update(void);
void radio_field_reset(void);
void radio_phone_update(void);
void radio_phone_close(void);
#endif

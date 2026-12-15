/* The BtlrCard opens a garden of its own from Lan's HP. */
#ifndef CW_DEN_H
#define CW_DEN_H

#include <stddef.h>
#include <stdint.h>
#include "gfx.h"
#include "partner.h"

enum { DEN_PLAY, DEN_TEAM, DEN_STORY, DEN_ACTIONS };
typedef struct {
	bool up, editing, visible;
	int ai, action, code, ticks, play, joined, flash;
	uint32_t was, release;
	Anim pet;
} Den;
extern Den den;
void den_grown(void);
void den_walk_begin(void);
void den_walk_frame(void);
void den_walk_draw(void);
void den_whistle(void);
void den_toss_or_pat(int ai);
void den_walk_play(int ai);
int den_nearest(void);
const char *den_note(char *line, size_t n, const PartnerTrip *t, const PartnerHistory *h);
#endif

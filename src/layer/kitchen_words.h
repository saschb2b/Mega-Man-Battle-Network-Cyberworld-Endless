/* What is said round Green's vegetables (kitchen.c), in BN6's chat box
 * (docs/voice/rules.md). */
#ifndef CW_KITCHEN_WORDS_H
#define CW_KITCHEN_WORDS_H

#include "scripts.h"

/* The Mr. Prog they stand round, who has no patch: how it goes, for whom
 * the clock runs longer (`cross`, cross_tricks.h's, NULL nobody), and once
 * `told_flag` is set (nothing left to cut) his thanks */
int ta_kitchen_cook(TextArchive *t, int told_flag, const char *cross);
/* Before the clock starts */
int ta_kitchen_ready(TextArchive *t);
/* After the cut, four scripts: the HP it gives, given in the first with
 * its bytes at `meal` (written before it is said) and to full in the
 * second; one gone bad; and MegaMan at full HP before one */
void ta_kitchen_ate(TextArchive *t, HealSpot *meal);

#endif

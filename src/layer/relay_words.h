/* SciLab Link Relay's lines (relay_words.c; docs/game/real-op.md,
 * docs/voice/rules.md): its Mr.Prog's talk on a layer, Dad's first call,
 * the protocol terms, the question, the won/lost lines, and the Synchro
 * Pick prize scripts. */
#ifndef CW_RELAY_WORDS_H
#define CW_RELAY_WORDS_H

#include <stdbool.h>

#include "text.h"

/* Dad's call the first time a profile meets a SciLab Link Relay. */
const char *relay_dad_call(void);
/* The Mr.Prog's terms at protocol rank `rank` (0 Sync Check, 1 Live Fire,
 * 2 Full Synchro); `again`: said on this layer already. */
const char *relay_terms(int rank, bool again);
/* ... and his question (talk_ask's, the cursor on No). */
const char *relay_question(void);
/* Words after a Link Relay battle is won, before opening the Synchro Pick. */
const char *relay_won_words(int rank);
/* Words after a Link Relay battle is lost (spared at 1 HP, or left). */
const char *relay_lost_words(bool spared);
/* Prize script for taking a chip from the Synchro Pick (`full_heal` on
 * Protocol 3), setting `taken_flag`. */
int ta_relay_take_chip(TextArchive *t, int chip, const char *name, int code, bool full_heal, int taken_flag);
/* Prize script for taking an Operator NaviCust program from Protocol 2's
 * Synchro Pick, setting `taken_flag`. */
int ta_relay_take_program(TextArchive *t, int program, int color, int taken_flag);

#endif

/* What the other MegaMan and those two say to each other on the way home
 * and once he is at Dad's lab (docs/game/both-of-them.md; docs/voice/rules.md).
 * What he says out there is echo_words.c's, at the lab camp_words.c's. */
#ifndef CW_OTHER_WORDS_H
#define CW_OTHER_WORDS_H

#include <stdbool.h>

/* At an act's last exit, where he waits for them; `freed` from the core. */
const char *other_exit_words(bool freed);
/* The two of them at Lan's HP: `sent` of MegaMan's `left` HP he got, or
 * none (`freed`); neither where he was met without a call. */
const char *other_gate_words(bool freed, int left, int sent);
/* His `nth` call home from the lab, from 0; NULL past the last. `helped`:
 * whether MegaMan had sent him HP, which decides who rings first; `hand`:
 * whether the battle he was found in was a Navi's, who raised it. */
const char *other_call_words(int nth, bool helped, bool hand);

#endif

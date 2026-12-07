/* settings.ini's `reach` (Options' A's reach): how far A answers on the
 * Net. BN6, as it comes, is BN6's own: A answers what MegaMan faces and
 * touches, its facing probes 8 units ahead and 8 wide. Wide is the reach
 * the Net's layers had before it was a choice: the probes 24 ahead and 20
 * wide (npc_reach), MegaMan turned to what A means within 52 units and
 * walked up to one a step short (director_keys.c), never over a gap or
 * off a ledge (talk_line.c). The real world is BN6's either way
 * (docs/game/fidelity.md, A's reach). */
#ifndef CW_A_REACH_H
#define CW_A_REACH_H

#include <stdbool.h>

void reach_wide_set(bool wide);
bool reach_wide(void);
/* "bn6" or "wide", and back (BN6's for a word it does not know) */
const char *reach_word(bool wide);
bool reach_read(const char *word);

#endif

/* What two of the field's buttons do, as Options sets them.
 *
 * settings.ini's `run` (Options' Run, issue #916): which way BN6's own
 * run is held on the field. Hold B is BN6's: B held runs. Always turns B
 * round there: MegaMan and Lan run with no button held, and B held
 * walks. Only the button changes, never how he moves (docs/game/fidelity.md);
 * where B is turned is the director's (director_run_keys).
 *
 * settings.ini's `reach` (Options' A's reach): how far A answers on the
 * Net. BN6, as it comes, is BN6's own: A answers what MegaMan faces and
 * touches, its facing probes 8 units ahead and 8 wide. Wide is the reach
 * the Net's layers had before it was a choice: the probes 24 ahead and
 * 20 wide (npc_reach), MegaMan turned to what A means within 52 units and
 * walked up to one a step short (director_keys.c), never over a gap or
 * off a ledge (talk_line.c). The real world is BN6's either way
 * (docs/game/fidelity.md, A's reach). */
#ifndef CW_FIELD_BUTTONS_H
#define CW_FIELD_BUTTONS_H

#include <stdbool.h>

void run_always_set(bool always);
bool run_always(void);
/* "hold_b" or "always", and back (Hold B for a word it does not know) */
const char *run_word(bool always);
bool run_read(const char *word);

void reach_wide_set(bool wide);
bool reach_wide(void);
/* "bn6" or "wide", and back (BN6's for a word it does not know) */
const char *reach_word(bool wide);
bool reach_read(const char *word);

/* settings.ini's `realop_hud` (Options' Real-Op HUD): Detailed shows full
 * chip metadata (class, element, power, rank crest, quarter cost/charge);
 * Simple draws cleaner single-row class-colored chip tabs with icon, name
 * and code (docs/game/real-op.md). */
void realop_hud_simple_set(bool simple);
bool realop_hud_simple(void);
/* "detailed" or "simple", and back (detailed for a word it does not know) */
const char *realop_hud_word(bool simple);
bool realop_hud_read(const char *word);

#endif

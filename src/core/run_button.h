/* settings.ini's `run` (Options' Run, issue #916): which way BN6's own
 * run is held on the field. Hold B is BN6's: B held runs. Always turns B
 * round there: MegaMan and Lan run with no button held, and B held
 * walks. Only the button changes, never how he moves (docs/game/fidelity.md);
 * where B is turned is the director's (director_run_keys). */
#ifndef CW_RUN_BUTTON_H
#define CW_RUN_BUTTON_H

#include <stdbool.h>

void run_always_set(bool always);
bool run_always(void);
/* "hold_b" or "always", and back (Hold B for a word it does not know) */
const char *run_word(bool always);
bool run_read(const char *word);

#endif

/* What is said over the line between two dives (home_calls.c;
 * docs/game/unknown-caller.md, docs/voice/rules.md). */
#ifndef CW_CALL_WORDS_H
#define CW_CALL_WORDS_H

#include <stdbool.h>

/* Lan thanks his dad: for the `gift` on the first layer, or, where MegaMan
 * has taken none, for the one who patched him up. */
const char *call_thanks_words(bool gift);

/* On a layer, out of nowhere (layer_story.c), in MegaMan's own voice: what
 * he called to wake Lan on the first morning (camp_words.c). `again`: they
 * have heard it before; `bass`: they know who else has called like that. */
const char *call_your_dad_words(bool again, bool bass);
/* ... and what he said to Lan's dad on the phone, the night it was dinner */
const char *call_dinner_words(void);

/* What growls at the bottom: they have seen the pages of his log. */
const char *bottom_page_words(bool beast);

#endif

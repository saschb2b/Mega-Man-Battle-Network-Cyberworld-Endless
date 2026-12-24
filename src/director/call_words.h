/* What is said over the line between two dives (home_calls.c;
 * docs/game/unknown-caller.md, docs/voice/rules.md). */
#ifndef CW_CALL_WORDS_H
#define CW_CALL_WORDS_H

#include <stdbool.h>

/* Lan thanks his dad: for the `gift` on the first layer, or, where MegaMan
 * has taken none, for the one who patched him up. */
const char *call_thanks_words(bool gift);

/* What it was that stood at the lab's door, told to the two it was for. */
const char *call_sitter_words(void);
/* ... and on a layer after that (layer_story.c), its name; and of what it
 * draws since, the one with him on it. */
const char *call_name_words(void);
const char *call_caught_words(void);
/* ... and at an act's last pad, once it is known to be at work on the next
 * Net: MegaMan says it `first`, and it has it from him. */
const char *call_tomorrow_words(bool first);

/* On a layer, out of nowhere (layer_story.c), in MegaMan's own voice: what
 * he called to wake Lan on the first morning (camp_words.c). `again`: they
 * have heard it before; `bass`: they know who else has called like that. */
const char *call_your_dad_words(bool again, bool bass);
/* ... and what he said to Lan's dad on the phone, the night it was dinner */
const char *call_dinner_words(void);

/* Where whoever came up stands (boss_caller.c; `depth`, its layer): as they
 * get there; over the body of Navi `whose`, before the battle, `again` where
 * MegaMan has been deleted by it; and what it says after that, and is told,
 * in three parts from 0, `gift` where it had one for him on the first layer. */
const char *caller_there_words(int depth);
const char *caller_meets_words(const char *whose, bool again);
const char *caller_tells_words(int part, bool gift);

/* The Glitch layer (layer_story.c; docs/game/unknown-caller.md, What nobody
 * knows): on it, the first time what stands there is beaten; at the pad
 * that leads to it; and out of it again, from Chaud. */
const char *call_us_words(void);
const char *call_not_that_words(void);
const char *call_somewhere_words(void);

/* What growls at the bottom: they have seen the pages of his log. */
const char *bottom_page_words(bool beast);

#endif

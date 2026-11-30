/* A tournament's lines (tourney_words.c; docs/game/tournament.md,
 * docs/voice/rules.md): its Mr.Prog's talk in a layer's archive, his terms
 * by the tournament's rank, the champion's prize, and Lan's and MegaMan's
 * words where it is lost. */
#ifndef CW_TOURNEY_WORDS_H
#define CW_TOURNEY_WORDS_H

#include <stdbool.h>

#include "text.h"

/* (The Mr.Prog's talk on a layer, ta_tourney, is scripts.h's: a box of
 * welcome and the director's cue. His terms come after it from here, as
 * they know the tournament's rank, which the layer's archive cannot: the
 * archive is made again on a CONTINUE, before the run's state is back.) */
/* His terms at rank `rank` (0 The Den Battle Tournament to 3 the Free
 * Tournament), `chips` the Navi chips its champion takes, `back` the Navi
 * who is in it again (NULL none); `again`: said on this layer already, a
 * box and the question */
const char *tourney_terms(int rank, int chips, const char *back, bool again);
/* ... and his question (talk_ask's, the cursor on No) */
const char *tourney_question(void);
/* The champion's prize, in BN6's own "MegaMan got:" boxes after the
 * Mr.Prog's word: the Navi chips `chip` (ids), `name` and `code`, `n` of
 * them, and the full heal, unsaid as a guardian's is; `won` set as it
 * ends (the layer's flag: the prize given); its script */
int ta_tourney_prize(TextArchive *t, int rank, const int *chip, const char *const *name, const int *code, int n, int won);
/* Lan and MegaMan after a round lost (the blow that would have deleted
 * him stopped short, or the battle left) */
const char *tourney_lost_words(bool spared);

#endif

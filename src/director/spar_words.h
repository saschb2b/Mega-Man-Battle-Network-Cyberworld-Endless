/* What the sparring HeelNavi in Lan's HP says (spar_words.c;
 * docs/world/level-design/virus-battler.md, Practice at home;
 * docs/voice/rules.md, a HeelNavi talks tough and cackles), and his
 * screen's words. */
#ifndef CW_SPAR_WORDS_H
#define CW_SPAR_WORDS_H

#include <stdbool.h>

#include "text.h"

/* His talk: his first words once a profile (`first`), else a box; then
 * `flag` set, which opens his screen as the box closes. Its script. */
int ta_spar(TextArchive *t, int flag, bool first);

/* His word in his screen's box, SPAR_SAY_* (spar_state.h): on round
 * `round` (1-based) of `rounds` where it names one */
const char *spar_says(int say, int round, int rounds);
/* The screen's name on its band, his box's label, a series' page (its
 * Battler 0-4, by his colour, and its rounds), and a round's mark by its
 * last result (BN6_RESULT_*; "" none) */
const char *spar_title(void);
const char *spar_label(void);
const char *spar_page(int k, int rounds);
const char *spar_mark(int result);

#endif

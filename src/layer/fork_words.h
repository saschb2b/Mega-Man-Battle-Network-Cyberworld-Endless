/* What MegaMan reads of the layer behind a way at a fork (fork_words.c;
 * docs/world/level-design/fork-read.md). */
#ifndef CW_FORK_WORDS_H
#define CW_FORK_WORDS_H

#include <stdbool.h>

/* Which way he reads on the ROUTE panel (docs/game/ways-on.md): a layer's
 * next past its exit pad, or an act's way from Lan's HP, whose own words
 * have said the guardian */
enum { FORK_PAD, FORK_PORTAL };

/* His read of a layer that holds `holds` (HOLDS_* bits, net.h), `dark` a
 * dark layer's board: up to two calls at a pad, one at home, as ta_talk's boxes;
 * NULL at a portal with nothing to tell (the Net Dealer waits on every
 * act's first layer) */
const char *fork_words(unsigned holds, bool dark, int where);

/* ... of ChargeMan's train, stopping at the pad (train.h) */
const char *fork_train_words(void);
const char *fork_radio_words(void);
const char *fork_radio_gate(void);
const char *fork_radio_read(int row);
const char *fork_radio_clear(int relay, int mask);
#endif

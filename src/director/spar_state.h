/* The sparring HeelNavi's screen, shared by its course (spar.c) and its
 * picture (spar_draw.c): the Battlers' series a page each, their rounds a
 * row each, what each round did this visit and what he says. */
#ifndef CW_SPAR_STATE_H
#define CW_SPAR_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "bn6_battler.h"

#define SPAR_ROUNDS_MOST 10   /* the longest series, Yellow's and Gold's */
#define SPAR_ROWS 4           /* the rounds shown at once */
/* keys rest this long after it opens, its fade in among them; A fights
 * only once the screen has been up SPAR_SEEN frames and A let go
 * SPAR_REST, as the reward pick's (reward_pick_state.h): a mash through
 * his words ran on into a round unseen; the cursor held still and faded
 * till then */
#define SPAR_LOCK 20
#define SPAR_SEEN 60
#define SPAR_REST 20

/* what he says in his box (spar_words.h) */
enum { SPAR_SAY_HELLO, SPAR_SAY_WON, SPAR_SAY_SERIES, SPAR_SAY_LOST, SPAR_SAY_DRAW };

typedef struct {
	bool up;
	int t;                          /* frames since it opened */
	uint32_t was;                   /* the keys of the frame before */
	int rest;                       /* frames since A was last held on it */
	int page;                       /* the series shown, its Battler 0-4 */
	int at[BN6_VB_BATTLERS];        /* the cursor's round on each page, 0-based */
	int top[BN6_VB_BATTLERS];       /* ... the first row shown */
	uint8_t mark[BN6_VB_BATTLERS][SPAR_ROUNDS_MOST];   /* each round's last result this visit (BN6_RESULT_*, 0 none) */
	char pair[BN6_VB_BATTLERS][SPAR_ROUNDS_MOST][48];  /* each round's pair, the ROM's names */
	int say, said_round;            /* SPAR_SAY_*, the round it speaks of (1-based) */
} SparScreen;

extern SparScreen SS;

/* An A pressed next would fight the round under the cursor */
bool spar_ready(void);

#endif

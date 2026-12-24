/* ChargeMan's words at the board of his train and on it, and what his
 * passengers pay (train_stop.c, train.c; docs/voice/rules.md). */
#ifndef CW_TRAIN_WORDS_H
#define CW_TRAIN_WORDS_H

#include <stdbool.h>

#include "bn6_train.h"
#include "text.h"

#define TRAIN_DRIVER 5   /* ChargeMan (guardians.h) */

/* The scripts past those the ride asks for: his words as it arrives, by
 * the faces still green, from one on */
#define TRAIN_PAYS (1 + BN6_TRAIN_GIVEN_UP)

typedef struct {
	int face;           /* his portrait */
	bool keys;          /* the keys said */
	bool cross;         /* MegaMan holds his Cross */
	bool copy;          /* the act's guardian is his copy, one MegaMan has fought before (the ROUTE panel names no other either) */
	int walls;          /* those across all three tracks */
	int pay[BN6_TRAIN_FACES]; /* zenny, by the faces still green, from one on */
} TrainTalk;

/* What he knows of the run, into *w: all but the ride's walls and fares */
void train_talk(TrainTalk *w);
/* At his board: his script in `t` */
int ta_train_stop(TextArchive *t, const TrainTalk *w);
/* The ride's archive, its scripts as BN6 counts them (bn6_train.h) */
void ta_train(TextArchive *t, const TrainTalk *w);

#endif

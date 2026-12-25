/* Every word of Dream Land's (dream_land.h): the names of its dreams, what
 * Lan still mumbles of one as he wakes, and what is said at his bed. */
#ifndef CW_DREAM_WORDS_H
#define CW_DREAM_WORDS_H

#include <stdbool.h>

/* The name in the sky, in capitals (capitals.h) */
extern const char dream_land_name[];

/* A scene of the story as a dream: its name */
const char *dream_title(int scene);
/* ... and awake from it: a line of that scene's, word for word, and what
 * MegaMan makes of it; from none, what Lan was doing instead */
const char *dream_mumble(int scene);
/* Who it is that tells him, once they know its name */
extern const char dream_told_by[];

/* At his bed (home_bed.c) at the town's `hour`, and what is asked there; and
 * on the morning he has only just got out of it */
const char *bed_words(int hour);
extern const char bed_question[], bed_just_up[];

#endif

/* The locks' words (lock_words.c), for the obstacles' talks (blockers.c). */
#ifndef CW_LOCK_WORDS_H
#define CW_LOCK_WORDS_H

#include "text.h"

/* A at the obstacle. Each matching Cross can open it, otherwise MegaMan
 * names the four Link Navis who could help. */
int ta_obstacle(TextArchive *t, int present, const char *what, int kind);

#endif

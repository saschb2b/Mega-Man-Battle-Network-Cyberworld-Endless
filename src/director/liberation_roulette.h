/* A BonusPanel's flashes and roulette drawn as BN5 draws them
 * (liberation_roulette.c), from what liberation_bonus.c shows: the band
 * blended over the board, the slot's icon and its words, BN5's own
 * sprites read from its ROM. Nothing where its ROM is not there. */
#ifndef CW_LIBERATION_ROULETTE_H
#define CW_LIBERATION_ROULETTE_H

#include <stdbool.h>

/* The picture, over the board and its pieces. Draws only. */
void lib_roulette_draw(void);

/* BN5's sprite of the roulette's and the phases' banners' words: its list
 * `sub` (BN5_LIB_WORDS_*) with its origin at (x, y) of the GBA picture, all
 * its OBJs, or the one numbered `obj` where 0 or more */
bool lib_words_there(void);
void lib_words_draw(int sub, int obj, int x, int y);

#endif

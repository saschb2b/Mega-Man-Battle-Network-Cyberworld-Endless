/* A BonusPanel's flashes and roulette drawn as BN5 draws them
 * (liberation_roulette.c), from what liberation_bonus.c shows: the band
 * blended over the board, the slot's icon and its words, BN5's own
 * sprites read from its ROM. Nothing where its ROM is not there. */
#ifndef CW_LIBERATION_ROULETTE_H
#define CW_LIBERATION_ROULETTE_H

#include <stdbool.h>
#include <stdint.h>

#include "gfx.h"

/* The slot's icon after the roulette's frame (lib_bonus_update): its
 * animation begun as the slot comes up, a frame on in each */
void lib_roulette_icon_run(void);
/* ... the one that shows, NULL none (the state's boardart) */
const Anim *lib_roulette_icon(void);
/* The picture, over the board and its pieces. Draws only. */
void lib_roulette_draw(void);

/* One of BN5's sprites as its OBJs show it, `b` its bytes past the 4-byte
 * header: its first frame's sub-animation `sub` with its origin at (x, y) of
 * the GBA picture, all its OBJs, or the one numbered `obj` where 0 or more */
void lib_sprite_draw(const uint8_t *b, int sub, int obj, int x, int y);

/* BN5's sprite of the roulette's and the phases' banners' words: its list
 * `sub` (BN5_LIB_WORDS_*) with its origin at (x, y) of the GBA picture, all
 * its OBJs, or the one numbered `obj` where 0 or more */
bool lib_words_there(void);
void lib_words_draw(int sub, int obj, int x, int y);

#endif

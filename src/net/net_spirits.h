/* The EvilSpirits a layer's floor holds and the strikes MegaMan has for
 * them (net_spirits.c), for net_games.c and the game itself
 * (src/layer/spirits.c). */
#ifndef CW_NET_SPIRITS_H
#define CW_NET_SPIRITS_H

#include <stdbool.h>
#include <stdint.h>

#include "net_games.h"

/* BN6's SoulWeapons in its order: the panel ahead, the two ahead, the three
 * across, and the third one ahead */
enum { SOUL_KNIFE, SOUL_SWORD, SOUL_AXE, SOUL_GUN };
#define SOUL_REACH 3
/* The panels a strike with `weapon` takes from (x, y) towards `dir`: how many */
int layer_soul_reach(int weapon, int x, int y, int dir, int at[SOUL_REACH][2]);

/* A strike: from panel (x, y) towards dir (DIR_*) */
typedef struct { uint8_t weapon, x, y, dir; } SoulStrike;
#define SOUL_STRIKES 5
/* The strikes the layer's field was made from, in their order: each removes
 * all it reaches and leaves nobody beside MegaMan. How many, 0 where the
 * layer has no field. */
int layer_soul_way(const SoulStrike **way);
/* Strike `s` on the layer's spirits, `level` what each of them has left: one
 * comes off each it reaches and all of one that is struck from behind, that
 * looks the way the strike goes. The levels left beside MegaMan, who bite
 * him for it. */
int layer_soul_strike(const SoulStrike *s, uint8_t level[GAME_SPOTS]);
/* The levels a rash player leaves standing, who always takes the strike
 * that takes the most off, 0 where even that clears the field; and those
 * that bite him on the way */
int layer_soul_rash(int *bites);

/* A field into layer.game, a few steps off the way: a small one, all of
 * them weak (`strong` false), or a big one with some to be struck from
 * behind */
void ng_place_spirits(bool strong);

#endif

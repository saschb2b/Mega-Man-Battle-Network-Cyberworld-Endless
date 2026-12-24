/* His Cross is his class (docs/game/field-games.md): in BN6 only the Link
 * Navi can do what an area's game is about, so a Cross the run holds adds
 * his way to it, one of Gregar's and one of Falzar's a game. EraseCross and
 * DustCross take a lookout out with an A, SlashCross and TomahawkCross have
 * longer to cut, HeatCross and SpoutCross walk through the fire, ElecCross
 * and TenguCross keep their light whole. ChargeMan's train has his alone. */
#ifndef CW_CROSS_TRICKS_H
#define CW_CROSS_TRICKS_H

#include "net_games.h"

#define TRICK_TRAIN GAME_KINDS   /* the train (train.h), after the areas' games */

/* The Cross in the run's hands that has a way of its own with `game`
 * (net_games.h's GAME_*, or TRICK_TRAIN), by its name; NULL none, as in a
 * Soul run */
const char *cross_trick(int game);

#endif

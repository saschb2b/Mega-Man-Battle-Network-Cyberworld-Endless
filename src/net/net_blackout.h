/* Sky's HeelNavis on their rounds, its cyberbatteries and floor switches on
 * a layer (net_blackout.c), for net_games.c and the game itself
 * (src/layer/blackout.c). */
#ifndef CW_NET_BLACKOUT_H
#define CW_NET_BLACKOUT_H

#include <stdint.h>

#include "net_games.h"

/* Up to `rounds` Navis into layer.game, spread along the way, and where
 * the power is out (`dark`) the batteries that bring it back and the
 * switches that light it while MegaMan stands on one */
void ng_place_blackout(int rounds, bool dark);

/* A round's legs in the order he walks them, each a way (DIR_*) and its
 * panels: two there and back, four round a box */
typedef struct { uint8_t dir, panels; } RoundLeg;
int layer_round_legs(const GameSpot *p, RoundLeg leg[4]);
/* ... and its panels, the first the one he starts on, each once: how many */
#define ROUND_PANELS 16
int layer_round_panels(const GameSpot *p, uint8_t at[ROUND_PANELS][2]);

#endif

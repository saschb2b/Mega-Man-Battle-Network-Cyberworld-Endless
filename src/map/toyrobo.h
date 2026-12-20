/* ToyRobo Comp's stations, track and paths, from the player's BN4 maps. */
#ifndef CW_TOYROBO_H
#define CW_TOYROBO_H

#include "area_src.h"

typedef struct ToyRobo ToyRobo;

void toyrobo_learn(ToyRobo **kit, const AreaSrc *src);
bool toyrobo_draw(const ToyRobo *kit, uint16_t *map, int tw, int th, bool flat);

#endif

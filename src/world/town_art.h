/* The town's map and December colours (docs/game/seasons/december.md). */
#ifndef CW_TOWN_ART_H
#define CW_TOWN_ART_H

#include <stdbool.h>
#include <stdint.h>

#include "town.h"

/* In the town's arena, after its scripts and sprite load list. */
bool town_art(const TownInfo *town, uint32_t desc, const uint16_t *tiles);

#endif

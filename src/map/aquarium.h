/* Aquarium Comp's free-standing scenery between water lanes. */
#ifndef CW_AQUARIUM_H
#define CW_AQUARIUM_H

#include "decor.h"

/* Add short rows of the area's single pieces in gaps in the finished
 * two-plane tile map. Returns the number of individual pieces placed. */
int aquarium_rows(const DecorBook *book, uint16_t *map, int tw, int th, uint32_t seed);

#endif

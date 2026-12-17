/* SciLab Area's straight circuits, including the wires on the green rim. */
#ifndef CW_CIRCUIT_H
#define CW_CIRCUIT_H

#include "tiles.h"

typedef struct Circuit Circuit;

/* The caller frees the strip kit. NULL for other maps. */
Circuit *circuit_learn(const AreaSrc *a);
bool circuit_socket(const AreaSrc *a, int tx, int ty);
void circuit_fit(const TileGrid *g, TileFloor floor, const void *ctx, TilePick *pick, uint16_t *map);

#endif

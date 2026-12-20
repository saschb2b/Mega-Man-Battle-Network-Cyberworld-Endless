#ifndef CW_BN4_NET_H
#define CW_BN4_NET_H

#include "tiles.h"

typedef struct Bn4Net Bn4Net;
/* The caller frees the kit. NULL for other looks. */
Bn4Net *bn4_net_learn(const AreaSrc *src);
void bn4_net_draw(const Bn4Net *art, const TileGrid *g, TileFloor floor, TileFloor level, uint16_t *map);

#endif

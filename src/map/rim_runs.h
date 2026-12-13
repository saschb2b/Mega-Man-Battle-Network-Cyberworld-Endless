/* A large room's straight lower rims carried on from the clean stretch
 * beside its bottom corner (rim_runs.c). */
#ifndef CW_RIM_RUNS_H
#define CW_RIM_RUNS_H

#include <stdint.h>

#include "tiles.h"   /* TileGrid, TileFloor */

/* In `map` (two planes of g->tw x g->th, the floor's panels placed as g
 * has them), the tiles under each straight lower edge of a room in its
 * pads' look, four panels long or more, taken from the middle of the
 * panel under the edge's last before the bottom corner, half a panel's
 * step at a time. Only void panels with that room's edge whole on both
 * sides and nothing but void or room within two panels (no mouth, no
 * walkway) change or lend; a tile `keep` marks (what was set whole over
 * the picks; NULL none) neither changes nor lends. How many tiles
 * changed. */
int rim_runs_continue(uint16_t *map, const TileGrid *g, TileFloor floor, const void *ctx, const uint8_t *keep);

#endif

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

typedef struct { uint16_t top[9], face[7]; } HubRim;
void rim_learn(HubRim *rim, const AreaSrc *a);

/* Fit long edges to the final floor before the coverage check. Oran
 * also supplies p, the original base grid for its compact hubs and
 * one-wide dead ends. SciLab keeps its own circuit ends. */
void rim_ends(uint16_t *map, const TileGrid *g, TileFloor floor, const uint8_t *keep, const TilePanels *p, const HubRim *rim);

/* Nebula's plate (radius 1) or guardian floor (2 or 3), centred at (a,b).
 * Mark only the opaque tiles set whole over the floor picks. */
typedef struct { int a, b, radius; } RimArena;
void rim_star(uint16_t *map, const TileGrid *g, const TilePanels *p, const TilePanels *lines, uint8_t *marks, RimArena arena);

/* CopyBot Comp's pool from the first plane, with its own rim and wall. */
typedef struct Plateau Plateau;
Plateau *plateau_learn(const AreaSrc *a);
void plateau_draw(const Plateau *p, const TileGrid *g, TileFloor floor, uint16_t *map, const uint8_t *keep);
#endif

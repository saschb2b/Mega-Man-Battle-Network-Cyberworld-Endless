/* What the areas' games share in the director, a file each beside
 * area_game.c: area_lookouts.c, area_storm.c and its embers_draw.c. */
#ifndef CW_AREA_PARTS_H
#define CW_AREA_PARTS_H

#include <stdbool.h>

#include "encounter.h"

/* Whether MegaMan can walk off, and has been able to for a moment: nothing
 * of a game's is on him while a box, a choice, a lane or a scene holds him
 * in place, nor as he comes onto the map */
bool area_free(void);
/* The layer's own next battle, begun by the game: `name` its word in the run log */
void area_battle(const Encounter *e, const char *name);

/* The Undernet's lookouts, a frame */
void area_lookouts_update(void);
/* Robot Control's fire, as a layer begins, and a frame of it */
void area_storm_begin(void);
void area_storm_update(void);
void area_embers_update(void);   /* its embers as they are to be drawn (embers_draw.c) */

#endif

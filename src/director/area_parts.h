/* What the areas' games share in the director, a file each beside
 * area_game.c: area_lookouts.c, area_storm.c and its embers_draw.c,
 * area_blackout.c and its blackout_draw.c, area_picture.c under both, and
 * area_spirits.c. */
#ifndef CW_AREA_PARTS_H
#define CW_AREA_PARTS_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "encounter.h"

/* Whether MegaMan can walk off, and has been able to for a moment: nothing
 * of a game's is on him while a box, a choice, a lane or a scene holds him
 * in place, while he stands and the map is open, nor as he comes onto the
 * layer. Under the open map he can walk, and then he is as free as ever:
 * it hides nobody. */
bool area_free(void);
/* The layer's own next battle, begun by the game: `name` its word in the run log */
void area_battle(const Encounter *e, const char *name);

/* Whoever has MegaMan has something to say, the first on a layer, `flag`
 * his (after him the mark over one says it): true as he begins */
bool area_shout(int flag);
/* ... and the battle: on even ground where he saw MegaMan first, `seen` its
 * word in the run log, with a column of theirs where MegaMan got to him
 * unseen (BN5's fields, liberation_field.h) */
void area_meeting(bool jumped, const char *seen);

/* The Undernet's lookouts, a frame */
void area_lookouts_update(void);
/* Robot Control's fire, as a layer begins, and a frame of it */
void area_storm_begin(void);
void area_storm_update(void);
void area_embers_update(void);   /* its embers as they are to be drawn (embers_draw.c) */
void area_embers_draw(uint32_t *px, const uint32_t *tags, uint8_t *hud);
/* Sky's rounds and its dark, a frame; as a layer begins its light is the
 * layer's at once; and the dark over the picture (blackout_draw.c) */
void area_blackout_update(void);
void area_dark_begin(void);
/* ... the frames since the power last went or came, -1 as it does, and
 * whether the light takes a turn on the given one: it flickers first, as
 * BN6's does */
int area_dark_since(void);
bool area_dark_turns(int frame);
void area_dark_draw(uint32_t *px, const uint32_t *tags, uint8_t *hud);
/* The act's above a Nest: its EvilSpirits, as a layer begins, and a frame */
void area_spirits_begin(void);
void area_spirits_update(void);
void area_spirits_describe(FILE *f);
/* What lies over the world in the core's picture `tags`, its text, MegaMan's
 * HP, the blackout's gauge, an open box (`chat`): the layer's name read out
 * of the game, a frame; the rest found in the picture, once a drawing,
 * `fades` while BN6 fades it and no colour is its own; and then 1 for each
 * of row y's pixels [from, to) that has any of it (area_picture.c) */
void area_world_see(void);
void area_world_find(const uint32_t *tags, bool chat, bool fades);
void area_world_row(const uint32_t *tags, int y, int from, int to, uint8_t *over);

#endif

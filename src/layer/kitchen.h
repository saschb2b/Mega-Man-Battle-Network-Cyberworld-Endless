/* Green's vegetables on a layer (net_games.h's GAME_KITCHEN;
 * docs/game/field-games.md): BN6's own, SlashMan's class's, round the
 * Recovery Mr. Prog, who has no patch of his here. A in front of one starts
 * BN6's game, six keys against its clock, and MegaMan eats what he has cut:
 * HP by the gram, BN6's own heal. */
#ifndef CW_KITCHEN_H
#define CW_KITCHEN_H

#include <stdbool.h>
#include <stdio.h>

#include "npc.h"

/* A vegetable's grams are in: set by its scene, past the gone flags of the
 * most a layer has (BN6_FLAG_COOK_GONE, GAME_SPOTS) in the last map's own
 * sixteen */
#define KITCHEN_CUT_FLAG 0x09C0

/* The sprites the vegetables need loaded with the map's own `npcs`, before
 * mapslot_install */
void kitchen_sprites(NpcList *npcs);
/* Stands the layer's vegetables on map (group, number), after it: true
 * where the layer has none, false where the map has no room for them. */
bool kitchen_install(int group, int number);
/* As a layer begins: nothing is cut */
void kitchen_begin(void);
/* A frame on the layer's map: one just cut heals, by its grams */
void kitchen_update(void);
/* Where the i-th stands in the world, for A's reach (area_game.h), and its
 * ring; 0 where it is gone */
int kitchen_talk(int i, int *x, int *y);
/* The key the game asks for next while its clock runs, one of BN6's eight
 * in its own order (A, B, L, R, UP, RIGHT, DOWN, LEFT); -1 none */
int kitchen_asks(void);
/* In the state's words: each vegetable with its panel, the side it is cut
 * from and whether it is gone, the grams so far and the key asked next */
void kitchen_describe(FILE *f);

#endif

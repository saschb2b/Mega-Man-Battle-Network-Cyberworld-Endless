/* Robot Control's firestorm on a layer (net_games.h's GAME_FIRESTORM;
 * docs/game/field-games.md, Behind the cube): BN6's own, on our places. A
 * steel cube stands by the way. As MegaMan comes near, the floor reddens
 * and embers fly from one side: the fire comes from there, in rows over the
 * whole floor, and stops at the cube. Whom a flame meets burns for a little
 * of his HP and the storm is over. */
#ifndef CW_FIRESTORM_H
#define CW_FIRESTORM_H

#include <stdbool.h>
#include <stdio.h>

#include "npc.h"

/* The first storm of an act has had its words: the first of the flags BN6's
 * third floor sets for its own (0x08084DB2), a floor no layer stands on */
#define FIRESTORM_SAID_FLAG 0x0FD3

/* The sprites the storm needs loaded with the map's own `npcs`, before
 * mapslot_install */
void firestorm_sprites(NpcList *npcs);
/* Stands the layer's cubes on map (group, number), after it: true where the
 * layer has none, false where the map is past a group's first three, BN6's
 * tables' end, or has no room for them. */
bool firestorm_install(int group, int number);
/* As a layer begins: every storm is still to come, and on an act's first
 * layer its words */
void firestorm_begin(void);

/* The cube whose storm, still to come, MegaMan is near enough to set off;
 * -1 none */
int firestorm_near(void);
/* The storm of cube `i` begins: BN6 runs it from here */
void firestorm_start(int i);
/* ... and it is on, from the first ember to the floor's own colours again */
bool firestorm_on(void);
/* A frame of one: a flame that meets MegaMan has him */
void firestorm_update(void);
/* Where the storm that is on leaves MegaMan alone, a panel; false while
 * none is */
bool firestorm_lee(int *x, int *y);
/* Its embers as they are to be drawn: how strong (0 none to 16), the frames
 * they have flown and where to on the screen, a sign each */
typedef struct { int strength, flown, right, down; } Embers;
Embers firestorm_embers(void);
/* In the state's words: each cube with its panel, the side behind it and
 * whether its storm has been, then the storm's part and the way it flies */
void firestorm_describe(FILE *f);

#endif

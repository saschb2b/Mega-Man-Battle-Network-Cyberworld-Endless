/* The game the layer's floor plays, for the director (net_games.h;
 * docs/game/field-games.md): what BN6's own objects report, turned into
 * the layer's battles, its words and its state. */
#ifndef CW_AREA_GAME_H
#define CW_AREA_GAME_H

#include <stdbool.h>
#include <stdio.h>

/* The layer's game put on its map (group, number), once the layer's
 * objects are, and ChargeMan's train at its exit under the sky of its
 * battles, `backdrop`; true where it has none, false where the map has no
 * room */
bool area_game_install(int group, int number, int backdrop);
/* A layer begins: its game as it stands on arrival */
void area_game_begin(void);
/* What MegaMan and Lan say of it on arriving, on an act's own first layer
 * (`act`) or in a layer at its fork; NULL where the arrival's own words
 * stand */
const char *area_game_arrival(bool act);
/* A frame on the layer's map */
void area_game_update(void);
/* Back on the map from a battle */
void area_game_battle_over(void);
/* The battle under way as the run log names it, NULL where the game
 * didn't start it */
const char *area_game_battle(void);
/* The things of the game an A works on, for A's reach (talk_reach.h):
 * where the i-th stands in the world, and its ring; 0 where there is none */
#define AREA_GAME_TALKS 2
int area_game_talk(int i, int *x, int *y);
/* What stands before MegaMan that an A of his opens the game's own scene
 * for, a spirit within a strike's reach: how far off, in the world's units
 * squared; 0 none */
int area_game_ahead(void);
/* Whether a scene of the game's runs: MegaMan and the pad are BN6's */
bool area_game_scene(void);
/* The key the game asks MegaMan for next, in kitchen_asks' order; -1 none */
int area_game_asks(void);
void area_game_describe(FILE *f);
/* How far MegaMan sees on the screen, in pixels, 0 as ever: in the dark his
 * light alone */
int area_game_sight(void);

#endif

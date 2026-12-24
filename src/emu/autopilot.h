/* Test autopilot: walks MegaMan to the layer's exit with the pad
 * (CYBERWORLD_AUTOPILOT=1), fighting its battles and pressing A through
 * messages. */
#ifndef CW_AUTOPILOT_H
#define CW_AUTOPILOT_H

#include <stdbool.h>
#include <stdint.h>

bool autopilot_on(void);
/* GBA keys for this frame. */
uint32_t autopilot_keys(void);

/* At an area's game (autopilot_games.c): the keys its scene asks for while
 * one runs, the panel its HP is got from in place of a Prog's patch, and
 * the one MegaMan waits on until it is over, `there` once he stands on it */
bool autopilot_game_keys(uint32_t frame, uint32_t *keys);
bool autopilot_game_heal(int *x, int *y);
bool autopilot_game_shelter(int *x, int *y, bool *there);
/* ... and the panels a piece of it stands on, walked round as a talker's */
bool autopilot_game_blocks(int x, int y);
/* The row it takes on the ROUTE panel at a layer's exit; and the keys of
 * the train's driver, false off it */
int autopilot_game_row(void);
bool autopilot_game_ride(uint32_t *keys);

#endif

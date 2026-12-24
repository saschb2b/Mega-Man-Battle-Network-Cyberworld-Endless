/* ChargeMan's train at a layer's exit (run_train_at;
 * docs/game/field-games.md, The train): BN6's own ride with a course and
 * words of ours, in the place of the act's second layer. It is a main mode
 * of the game's own, so it runs in the black between two maps, under the
 * pad's warp (director_leave.c). */
#ifndef CW_TRAIN_H
#define CW_TRAIN_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* The layer's course and words into its map's slot, after mapslot_install,
 * the ride's tables pointed at them, and its sky the layer's battles', the
 * background `backdrop` (-1 for the map's own in BN6). No train stops where
 * the slot has no room. */
void train_install(int group, int number, int backdrop);
/* Whether it stands at this layer's exit */
bool train_waits(void);
/* The screen black and the pad's warp waiting: the ride is on */
void train_board(void);
/* A frame of it: false once it is over and its own last black is up */
bool train_rides(void);
/* ... and the faces still green as it came to its GOAL, 1 to 4: 0 where the
 * fourth turned angry on the way */
int train_faces(void);
/* Back under the warp: the game's own mode again */
void train_alight(void);
/* The keys of one who knows the course, a bit each in kitchen_asks' order
 * (area_game.h), for the autopilot and a test's ASKED; 0 off the train */
unsigned train_asks(void);
void train_describe(FILE *f);

#endif

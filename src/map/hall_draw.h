/* The hall's picture (hall_map.h), set a pixel at a time from pieces of
 * three of the player's own maps: the Expo pavilion's walls and platform,
 * the courthouse's carpet, benches and flags, and its entrance hall's
 * flowers, plants and lamp posts. */
#ifndef CW_HALL_DRAW_H
#define CW_HALL_DRAW_H

#include <stdbool.h>
#include <stdint.h>

#include "hall_map.h"

enum { HALL_TW = 68, HALL_TH = 54, HALL_W = 8 * HALL_TW, HALL_H = 8 * HALL_TH };
enum { HALL_SCREEN_X = 208, HALL_SCREEN_Y = 128 };   /* the screen's place in the picture */
enum { HALL_INKS = 208 - HALL_SCREEN_INKS };         /* a real-world map's colours, less the screen's */

/* The lights a colour stands in: the house's, the stage's, the spot's;
 * the lamps on the walls, which go down with the house but never out; and
 * round the posts a pool on the floor, its rim and its middle */
typedef enum { IN_HOUSE, IN_STAGE, IN_SPOT, IN_LAMPS, IN_RIM, IN_POOL, HALL_LIGHTS } HallLight;

typedef struct {
	uint8_t back[HALL_H][HALL_W], front[HALL_H][HALL_W];   /* a colour's number, 0 none; `front`: what hides who stands behind it */
	uint16_t ink[HALL_INKS];                               /* the colours, BGR555, from 1 on */
	uint8_t light[HALL_INKS];                              /* ... and each one's HallLight */
	int inks;
	bool full;                                             /* it has more than HALL_INKS */
} HallPicture;

/* The whole room into an empty picture; false where a map or a colour did not fit */
bool hall_draw(HallPicture *h);

/* How far past its row's end a bench's post stands along it: what hides
 * who goes by reaches so far (hall_map.c) */
enum { HALL_POST = 24 };

#endif

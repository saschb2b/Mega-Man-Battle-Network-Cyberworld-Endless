/* The Navi washroom, off the NetCafe's reading corner.
 * Points are world coordinates. Floor probes use the 8-unit grid. */
#ifndef CW_CAFE_WASH_H
#define CW_CAFE_WASH_H

#include "hp_tiles.h"

enum {
	CAFE_DOOR_X = 120, CAFE_DOOR_Y = -80, CAFE_RETURN_Y = -56,
	WASH_START_X = 0, WASH_START_Y = 32, WASH_EXIT_Y = 56,
	WASH_LEFT_X = -32, WASH_RIGHT_X = 32, WASH_FIXTURE_Y = -48
};

bool cafe_wash(HpTiles *art);
bool cafe_wash_floor(int cx, int cy);

#endif

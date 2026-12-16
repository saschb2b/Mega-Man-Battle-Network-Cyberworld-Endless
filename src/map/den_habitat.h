/* Paths and homes in the Virus Den. Points are pixels in the projected
 * map, where u = x + y and v = (y - x) / 2. See docs/game/virus-partner.md. */
#ifndef CW_DEN_HABITAT_H
#define CW_DEN_HABITAT_H

#include <stdbool.h>
#include <stdint.h>

typedef struct { int u, v; } DenPoint;
enum DenLand { DEN_WOODS, DEN_GREEN, DEN_ROCK, DEN_TIDE, DEN_SKY, DEN_SHADE, DEN_COAL, DEN_FRUIT, DEN_LAKE, DEN_LANDS };

/* Landmarks take root where the path is wide enough to go around. */
typedef struct { enum DenLand land; DenPoint foot; } DenLandmark;
const DenLandmark *den_landmark(int index);

void den_habitat_begin(uint32_t residents);
enum DenLand den_land(int u, int v);
enum DenLand den_native(int ai);
DenPoint den_home(int ai);
bool den_lives_here(int ai);
bool den_roam(DenPoint p);
/* A short stretch of native floor cells. Replan on the next bend if a
 * chase takes a resident further than this in one go. */
typedef struct {
	uint16_t cell[48];
	int next, left, progress, length;
	DenPoint goal, start, delta;
} DenTrail;
bool den_route(DenTrail *trail, DenPoint from, DenPoint goal);
bool den_follow(DenTrail *trail, DenPoint *pos);
const char *den_land_name(enum DenLand land);

#endif

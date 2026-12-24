/* How much of a layer's walking goes over each of its panels
 * (net_traffic.h). */
#include "net_traffic.h"

#include <stdlib.h>

#include "net_gen.h"
#include "net_shapes.h"

int16_t ng_walk[MAP_H][MAP_W];
uint8_t ng_busy[MAP_H][MAP_W];

/* The walk to (x, y) from the way, or from the arrival, weighed `worth` */
static void walk_to(int x, int y, int worth) {
	while (ng_walk[y][x] > 0 && ng_way_band[y][x] != 2) {
		if (ng_busy[y][x] < worth) ng_busy[y][x] = (uint8_t)worth;
		int d = 0;
		while (d < 4 && (!ng_floor_cell(x + dir_dx[d], y + dir_dy[d]) || ng_walk[y + dir_dy[d]][x + dir_dx[d]] != ng_walk[y][x] - 1)) ++d;
		if (d == 4) return;
		x += dir_dx[d];
		y += dir_dy[d];
	}
}

int ng_measure_traffic(void) {
	ng_walk_from((int)layer.obj[0].x, (int)layer.obj[0].y, ng_walk);
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) ng_busy[y][x] = ng_way_band[y][x] == 2 && ng_walk[y][x] > 0 ? 3 : 0;
	for (int i = 1; i < layer.nobj; ++i)
		walk_to((int)layer.obj[i].x, (int)layer.obj[i].y, layer.obj[i].type != OBJ_MYSTERY ? 1 : layer.obj[i].param ? 3 : 2);
	int far = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (ng_busy[y][x] && ng_walk[y][x] > far) far = ng_walk[y][x];
	return far;
}

bool ng_open_panel(int x, int y, int level) {
	if (!ng_floor_cell(x, y) || layer.level[y][x] != level || ng_walk[y][x] < TRAFFIC_QUIET || ng_reserved[y][x]) return false;
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return false;
	for (int i = 0; i < layer.nobj; ++i) {
		int dx = abs((int)layer.obj[i].x - x), dy = abs((int)layer.obj[i].y - y);
		if (dx > 1 || dy > 1) continue;
		if (layer.obj[i].type != OBJ_MYSTERY || (!dx && !dy)) return false;
	}
	return true;
}

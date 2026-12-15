/* Two arms to the relays. A lower return loop lets either be first.
 * Off each arm, a separate cache. The gate on the third arm lets the
 * player through to the crossing once both relays are back on. */
#include "net_crosstalk.h"

#include <string.h>

#include "net_gen.h"

uint8_t ct_tracks[MAP_H][MAP_W];

static void island(int x, int y, int width, int shape) {
	int corner = width / 2;
	carve_shape(shape, x - corner, y - corner, width, width);
	add_room(x - corner, y - corner, width, width, width == 3 ? ROOM_PAD : ROOM_PLATFORM);
}

static void track(int x, int y, int d, int line) {
	uint8_t *cell = &ct_tracks[y][x];
	*cell = (uint8_t)((*cell & 15) | (1 << d) | (line << 4));
	put(x, y);
}

static void leg(int x, int y, int ex, int ey, int line) {
	int d = x < ex ? DIR_E : x > ex ? DIR_W : y < ey ? DIR_S : DIR_N;
	while (x != ex || y != ey) {
		track(x, y, d, line);
		x += dir_dx[d];
		y += dir_dy[d];
		track(x, y, (d + 2) % 4, line);
	}
}

static void wire(int a, int b, int line, bool across) {
	const Room *from = &layer.rooms[a], *to = &layer.rooms[b];
	int x = across ? to->ax : from->ax, y = across ? from->ay : to->ay;
	leg(from->ax, from->ay, x, y, line);
	leg(x, y, to->ax, to->ay, line);
}

void ng_crosstalk(uint32_t seed) {
	memset(ct_tracks, 0, sizeof ct_tracks);
	int west = 29 + (int)(seed >> 5 & 1), east = 29 + (int)(seed >> 6 & 1);
	int far = 20 + (int)(seed >> 8 & 1);
	int cap = seed & 0x200 ? SHAPE_PLUS : SHAPE_OCTAGON;
	/* Fixed anchor order, variable wing offsets, cache approaches,
	 * elbow positions, terminal shapes and span length. */
	island(32, 32, 5, SHAPE_OCTAGON);
	island(west, 39, 5, cap);
	island(39, east, 5, cap == SHAPE_PLUS ? SHAPE_OCTAGON : SHAPE_PLUS);
	island(24, 32, 5, SHAPE_OCTAGON);
	island(24, far, 5, SHAPE_OCTAGON);
	island(25, 37, 3, seed & 0x400 ? SHAPE_OCTAGON : SHAPE_RECT);
	island(37, 25, 3, seed & 0x800 ? SHAPE_OCTAGON : SHAPE_RECT);
	island(40, 40, 5, seed & 0x1000 ? SHAPE_OCTAGON : SHAPE_PLUS);
	island(35, 42 + (int)(seed >> 13 & 1), 3, SHAPE_OCTAGON);
	island(42 + (int)(seed >> 14 & 1), 35, 3, SHAPE_OCTAGON);

	wire(CT_WEST, CT_CORNER_W, CT_LOOP, false);
	wire(CT_CORNER_W, CT_SOUTH, CT_LOOP, false);
	wire(CT_SOUTH, CT_CORNER_E, CT_LOOP, false);
	wire(CT_CORNER_E, CT_EAST, CT_LOOP, false);
	wire(CT_HUB, CT_WEST, CT_CYAN, false);
	wire(CT_HUB, CT_EAST, CT_PINK, true);
	wire(CT_HUB, CT_BANK, CT_GOLD, true);
	wire(CT_BANK, CT_EXIT, CT_GOLD, false);

	const Room *w = &layer.rooms[CT_CACHE_W], *e = &layer.rooms[CT_CACHE_E];
	bridge_l(west, 39, w->ax, w->ay, false);
	bridge_l(39, east, e->ax, e->ay, true);
	layer.exit_room = CT_EXIT;
	layer.arrive_side = SIDE_LEFT;
	layer.sig_room = -1;
}

void ng_crosstalk_data(void) {
	for (int k = CT_CACHE_W; k <= CT_CACHE_E; ++k) {
		const Room *room = &layer.rooms[k];
		NetObj *o = ng_add_obj(OBJ_MYSTERY, room->ax, room->ay);
		if (o) o->param = 0;
	}
}

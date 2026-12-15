/* A tournament on a layer in the generator (net_tourney.h;
 * docs/game/tournament.md): its ring, and who stands on it. */
#include "net_tourney.h"

#include <stddef.h>

#include "net.h"
#include "net_arena.h"
#include "net_detours.h"
#include "net_gen.h"
#include "net_shapes.h"

#define RING_SIZE 3   /* its ring, panels a side */

void ng_ring_attach(int depth, int kind, int rise) {
	ArenaInfo ring;
	layer.ring = layer_tourney(depth, kind) ? arena_attach(RING_SIZE, &ring, false, rise, false) : -1;
	if (layer.ring < 0) return;
	layer.ring_dir = ring.dir;
	/* (a pad as ProtoMan's ring is: the area's props and set pieces leave pads alone) */
	layer.rooms[layer.ring].kind = ROOM_PAD;
}

bool ng_on_ring(int x, int y) {
	if (layer.ring < 0) return false;
	const Room *r = &layer.rooms[layer.ring];
	return x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h;
}

/* Whether the tournament's Mr.Prog stands on the layer already */
static bool stands(void) {
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_TOURNEY) return true;
	return false;
}

void ng_place_ring(void) {
	if (layer.ring < 0) return;
	const Room *r = &layer.rooms[layer.ring];
	int d = layer.ring_dir, cx = r->x + r->w / 2, cy = r->y + r->h / 2;
	/* (param: tourney_objs.h's TOURNEY_*: the Mr.Prog first, the layer's first talker of the kind) */
	static const struct { int8_t far, side, param; } who[] = { { 0, 1, 0 }, { -1, -1, 1 }, { 1, 0, 3 }, { 1, 0, 4 } };
	for (unsigned k = 0; k < sizeof who / sizeof *who; ++k) {
		NetObj *o = ng_add_obj(OBJ_TOURNEY, cx + dir_dx[d] * who[k].far + dir_dy[d] * who[k].side, cy + dir_dy[d] * who[k].far + dir_dx[d] * who[k].side);
		if (!o) return;
		o->param = who[k].param;
	}
}

void ng_place_tourney(uint8_t *taken, const int *order, int n, int *next) {
	int x, y;
	DetourEnd end;
	NetObj *o = NULL;
	if (stands()) return;
	for (int min = DETOUR_BLUE; min >= 1 && !o; min -= 2)
		if (ng_detour_end(min, taken, &end)) o = ng_add_obj(OBJ_TOURNEY, end.x, end.y);
	if (!o) { ng_place(OBJ_TOURNEY, order, n, *next, &x, &y); ++*next; }
}

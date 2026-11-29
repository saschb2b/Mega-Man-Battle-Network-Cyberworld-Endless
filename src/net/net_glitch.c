/* The run's Glitch layer in the generator (net_glitch.h;
 * docs/game/glitch-layer.md): its copy at the Glitch layer's heart, and its
 * data pulled from deeper; its way in is the exit pad's fork of the layer
 * that holds it (docs/game/ways-on.md). */
#include "net_glitch.h"

#include <stdlib.h>
#include <string.h>

#include "net_detours.h"
#include "net_gen.h"

/* A Glitch layer's copy at its heart: the farthest end of its detours, or
 * the next room where it has none so long */
void ng_place_copy(const int *order, int n, int *next) {
	static uint8_t taken[MAP_W * MAP_H];
	memset(taken, 0, sizeof taken);
	DetourEnd end;
	int x, y;
	if (ng_detour_end(DETOUR_BLUE, taken, &end) && ng_add_obj(OBJ_COPY, end.x, end.y)) return;
	ng_place(OBJ_COPY, order, n, *next, &x, &y);
	++*next;
}

/* A Glitch layer's data pulled from deeper in the Net, by how far off the
 * way each lies: an act deeper on a detour, two acts at its far end or
 * past a set piece's lock, and the farthest of them two acts deeper on
 * any layout */
void ng_glitch_deep(void) {
	int far = -1, far_d = 0;
	for (int i = 0; i < layer.nobj; ++i) {
		NetObj *o = &layer.obj[i];
		if (o->type != OBJ_MYSTERY) continue;
		int d = ng_detour[(int)o->y][(int)o->x];
		o->deep = d == 0 ? 0 : d > 0 && d < DETOUR_FAR ? 3 : 6;
		if (d > far_d) { far_d = d; far = i; }
	}
	if (far >= 0) layer.obj[far].deep = 6;
}

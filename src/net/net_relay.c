/* SciLab's Link Relay on a layer in the generator (net_relay.h;
 * docs/game/real-op.md): stands at a detour end or a spare room. */
#include "net_relay.h"

#include <stddef.h>

#include "net.h"
#include "net_detours.h"
#include "net_gen.h"

void ng_place_relay(uint8_t *taken, const int *order, int n, int *next) {
	int x, y;
	DetourEnd end;
	NetObj *o = NULL;
	for (int min = DETOUR_BLUE; min >= 1 && !o; min -= 2)
		if (ng_detour_end(min, taken, &end)) o = ng_add_obj(OBJ_RELAY, end.x, end.y);
	if (!o) {
		ng_place(OBJ_RELAY, order, n, *next, &x, &y);
		++*next;
	}
}

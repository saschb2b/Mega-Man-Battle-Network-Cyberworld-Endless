/* The way to a dark layer (liberation.h; docs/game/ways-on.md): an act that
 * offers one offers it at its first layer's exit pad, a row of the ROUTE
 * panel beside the act's plain second layer, and the row taken is kept
 * for the run until that layer is left (run.dark_taken). Until issue #922
 * it stood behind one way of the act's fork by a coin of the seed, the
 * pink pad's as often as a link's, and that way's portal in Lan's HP was
 * tinted in BN5's dark panels' colours. */
#include "liberation.h"

#include "devtools.h"
#include "run.h"

bool lib_dark_offered(int act) {
	if (act < 1 || act >= 6 || !run_extra(EXTRA_LIBERATION)) return false;
	return dev.dark || run_dark_act(act);
}

bool lib_dark_taken(void) { return run_extra(EXTRA_LIBERATION) && (dev.dark || (run.dark_taken & RUN_DARK_TAKEN)); }

int lib_layer_tiles(int tiles, int biome) {
	int a = lib_look_area(lib_look_mission(biome, (run.depth - 1) % CYCLE_LAYERS / 3));
	return a >= 0 ? a : tiles;
}

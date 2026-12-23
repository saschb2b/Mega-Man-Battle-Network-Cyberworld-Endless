/* The autopilot at an area's game (area_game.h, docs/game/field-games.md):
 * what it walks to for HP there, and the keys BN6's own scene asks for. */
#include "autopilot.h"

#include "emu.h"
#include "kitchen.h"
#include "layer_objs.h"
#include "net.h"

/* (a vegetable's six, one every sixth of a second) */
bool autopilot_game_keys(uint32_t frame, uint32_t *keys) {
	static const uint32_t cut[8] = { KEY_A, KEY_B, KEY_L, KEY_R, KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT };
	int ask = kitchen_asks();
	if (ask >= 0) *keys = frame % 10 < 2 ? cut[ask] : 0;
	return ask >= 0;
}

/* (Green's vegetables, one after the other) */
bool autopilot_game_heal(int *x, int *y) {
	for (int i = 0, wx, wy; layer.game.kind == GAME_KITCHEN && i < layer.game.n; ++i)
		if (kitchen_talk(i, &wx, &wy)) {
			*x = layer.game.spot[i].x;
			*y = layer.game.spot[i].y;
			return true;
		}
	return false;
}

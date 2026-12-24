/* The autopilot at an area's game (area_game.h, docs/game/field-games.md):
 * what it walks to for HP there or to be left alone, and the keys BN6's
 * own scene asks for. */
#include "autopilot.h"

#include <stdlib.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_train.h"
#include "emu.h"
#include "firestorm.h"
#include "kitchen.h"
#include "layer_objs.h"
#include "net.h"
#include "netmap.h"
#include "spirits.h"
#include "train.h"

static const uint32_t cut[8] = { KEY_A, KEY_B, KEY_L, KEY_R, KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT };   /* kitchen_asks' order */

/* (a vegetable's six, one every sixth of a second; out of an aim one of
 * its As has opened) */
bool autopilot_game_keys(uint32_t frame, uint32_t *keys) {
	int ask = spirits_aims() >= 0 ? 1 : kitchen_asks();
	if (ask >= 0) *keys = frame % 10 < 2 ? cut[ask] : 0;
	return ask >= 0;
}

/* (CYBERWORLD_AUTOPILOT_ALT: an act's risked layer, the second row; =2 the
 * train where it stops, the third) */
int autopilot_game_row(void) {
	static int alt = -1;
	const char *v = getenv("CYBERWORLD_AUTOPILOT_ALT");
	if (alt < 0) alt = v ? atoi(v) == 2 ? 2 : 1 : 0;
	return alt < 2 || train_waits() ? alt : 0;
}

bool autopilot_game_ride(uint32_t *keys) {
	if (emu_read8(emu_read32(BN6_TOOLKIT)) != BN6_MODE_TRAIN) return false;
	unsigned ask = train_asks();
	*keys = 0;
	for (int k = 0; k < 8; ++k) if (ask >> k & 1) *keys |= cut[k];
	return true;
}

/* (the spirits, for as long as they stand) */
bool autopilot_game_blocks(int x, int y) {
	for (int i = 0, sx, sy; layer.game.kind == GAME_SPIRITS && i < layer.game.n; ++i)
		if (spirits_stands(i, &sx, &sy) && sx == x && sy == y) return true;
	return false;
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

/* (behind the cube, from a storm's first ember to its last) */
bool autopilot_game_shelter(int *x, int *y, bool *there) {
	if (!firestorm_lee(x, y)) return false;
	int wx, wy;
	netmap_world(*x, *y, &wx, &wy);
	*there = abs(wx - bn6_player_x()) + abs(wy - bn6_player_y()) < 6;
	return true;
}

/* A battle's time and Busting Level, kept from the battle itself
 * (director_state.h). BN6 has both in BattleState (BN6_BATTLE_TIMER,
 * BN6_BATTLE_BUSTING), and a map's own data may lie over it once MegaMan is
 * back on it: its Graveyard's does, where every win read level 57. What asks
 * after a battle asks here. */
#include "director_state.h"

#include "bn6.h"
#include "emu.h"

static struct { int time, level; } C;

void battle_clock_start(void) { C.time = C.level = 0; }

void battle_clock_frame(void) {
	int t = (int)emu_read32(BN6_BATTLE_TIMER), level = emu_read8(BN6_BATTLE_BUSTING);
	if (t > C.time) C.time = t;
	if (level) C.level = level;
}

int battle_clock_time(void) { return C.time; }
int battle_clock_level(void) { return C.level; }

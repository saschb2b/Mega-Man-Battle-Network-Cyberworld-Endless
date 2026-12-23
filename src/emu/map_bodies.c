/* map_bodies.h: far bodies kept out of BN6's list of what overlaps what. */
#include "map_bodies.h"

#include <stdint.h>
#include <stdio.h>

#include "bn6.h"
#include "bn6_field_games.h"
#include "emu.h"
#include "hook.h"

static int map_group = -1, map_number;

void map_bodies_near_only(int group, int number) {
	map_group = group;
	map_number = number;
}

/* (r0 and r1 the body's x and y, 16.16; r3 its radius, and its height << 8) */
static HookAct add(HookRegs *r, void *user) {
	(void)user;
	if (map_group < 0 || hook_read8(BN6_MAP_GROUP) != map_group || hook_read8(BN6_MAP_NUMBER) != map_number) return HOOK_CONTINUE;
	int dx = ((int)r->r[0] >> 16) - ((int)hook_read32(BN6_PLAYER_X) >> 16);
	int dy = ((int)r->r[1] >> 16) - ((int)hook_read32(BN6_PLAYER_Y) >> 16);
	return map_body_far(dx, dy, r->r[3] & 0xFF) ? HOOK_RETURN : HOOK_CONTINUE;
}

void map_bodies_install(void) {
	if (!emu_hook(BN6_OVERLAPS_ADD, add, NULL)) fprintf(stderr, "bodies: no hook at %08x: a crowded map's last bodies are met by nobody\n", (unsigned)BN6_OVERLAPS_ADD);
}

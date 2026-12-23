/* camp_room.h. The room is installed as its scene begins and left behind
 * as it ends. Its people take their poses from the director a frame at a
 * time: an NPC script that loops on one animation, whose byte and whose
 * object's place are written between the game's frames. */
#include "camp_room.h"

#include <string.h>

#include "bn6.h"
#include "emu.h"
#include "indoors.h"
#include "mapslot.h"
#include "npc.h"
#include "sci_lab.h"
#include "xpeople.h"

enum { PEOPLE = 5, HIKARI = 0x25 };   /* sprite list 5, the real world's people, and Dr. Hikari in it: BN5's for his poses */

static uint32_t pose_at[CAMP_CAST];

bool camp_room_here(void) { return emu_read8(BN6_MAP_GROUP) == CAMP_GROUP && emu_read8(BN6_MAP_NUMBER) == CAMP_NUMBER; }

void camp_room_frame(void) { indoors_shut(0); }

bool camp_room_install(int hour, const CampActor *cast, int n) {
	NpcList npcs;
	memset(&npcs, 0, sizeof npcs);
	memset(pose_at, 0, sizeof pose_at);
	if (!sci_lab_install(CAMP_GROUP, CAMP_NUMBER, hour)) return false;
	mapslot_camp(true);
	bool ok = true;
	for (int i = 0; i < n && i < CAMP_CAST; ++i) {
		int sprite = cast[i].sprite == HIKARI ? xpeople_hikari() : cast[i].sprite;
		ok &= npc_need_sprite(&npcs, PEOPLE, sprite);
		uint32_t at = npc_live(PEOPLE, sprite, cast[i].x, cast[i].y, 0, cast[i].anim, &pose_at[i]);
		ok &= at != 0;
		npcs.script[npcs.n++] = at;
	}
	ok = ok && mapslot_install(CAMP_GROUP, CAMP_NUMBER, &npcs, NULL, 0) && mapslot_own_warps(CAMP_GROUP, CAMP_NUMBER, 0, 0, 1);
	mapslot_camp(false);
	return ok;
}

void camp_actor_set(int who, int x, int y, int z, int anim) {
	if (who < 0 || who >= CAMP_CAST || !pose_at[who]) return;
	emu_write8(pose_at[who], (uint8_t)anim);
	/* (the game sets its people down in the list's order) */
	uint32_t o = BN6_NPC_OBJECTS + (uint32_t)who * BN6_NPC_SIZE;
	if (!(emu_read8(o) & 1)) return;
	const struct { uint32_t at; int v; } axis[] = { { BN6_NPC_X16, x }, { BN6_NPC_Y16, y }, { BN6_NPC_Z16, z } };
	for (int i = 0; i < 3; ++i) emu_write(o + axis[i].at, (uint8_t[]){ (uint8_t)axis[i].v, (uint8_t)(axis[i].v >> 8) }, 2);
}

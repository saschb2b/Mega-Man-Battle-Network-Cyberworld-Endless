/* camp_rooms.h. The Teachers' Room (0x02:07) and ResearchLab1 (0x02:09) as
 * BN6 has them (docs/rom/world.md), each installed as its scene begins and
 * left behind as it ends. Its people take their poses from the director a
 * frame at a time: an NPC script that loops on one animation, whose byte
 * and whose object's place are written between the game's frames. */
#include "camp_rooms.h"

#include <string.h>

#include "bn6.h"
#include "emu.h"
#include "indoors.h"
#include "mapslot.h"
#include "npc.h"

static const int map_of[CAMP_ROOMS] = { 0x07, 0x09 };
#define PEOPLE 5   /* (sprite list 5: the real world's people) */

static uint32_t pose_at[CAMP_CAST];

int camp_room_map(int room) { return map_of[room]; }

bool camp_room_here(int room) {
	return emu_read8(BN6_MAP_GROUP) == CAMP_GROUP && emu_read8(BN6_MAP_NUMBER) == map_of[room];
}

void camp_room_frame(void) { indoors_shut(0); }

bool camp_room_install(int room, const CampActor *cast, int n) {
	int map = map_of[room];
	NpcList npcs;
	memset(&npcs, 0, sizeof npcs);
	memset(pose_at, 0, sizeof pose_at);
	/* (BN6's own list first, read before the map is ours: its furniture) */
	npcs.objects = mapslot_objects(CAMP_GROUP, map);
	mapslot_camp(true);
	bool ok = true;
	for (int i = 0; i < n && i < CAMP_CAST; ++i) {
		ok &= npc_need_sprite(&npcs, PEOPLE, cast[i].sprite);
		uint32_t at = npc_live(PEOPLE, cast[i].sprite, cast[i].x, cast[i].y, 0, cast[i].anim, &pose_at[i]);
		ok &= at != 0;
		npcs.script[npcs.n++] = at;
	}
	npc_objects_sprites(&npcs);
	ok = ok && mapslot_install(CAMP_GROUP, map, &npcs, NULL, 0) && mapslot_own_warps(CAMP_GROUP, map, 0, 0, 1);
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

/* camp_room.h. The room is installed as its scene begins and left behind
 * as it ends. Its people take their poses from the director a frame at a
 * time: an NPC script that loops on one animation, whose byte and whose
 * object's place are written between the game's frames. */
#include "camp_room.h"

#include <string.h>

#include "bn6.h"
#include "bn6_expression.h"
#include "emu.h"
#include "indoors.h"
#include "mapslot.h"
#include "npc.h"
#include "sci_lab.h"
#include "xpeople.h"

enum { PEOPLE = 5, HIKARI = 0x25, STAFF = 0x35 };   /* sprite list 5, the real world's people; Dr. Hikari's place is BN5's, for his poses */

/* Dr. Hikari and SciLab's staff are one figure, a head a piece of it, each
 * in his own palette. Whoever is shown hides the other's, as BN6 does by
 * the number of the two it is given (bn6f OverworldNPCSpriteVariations):
 * the last piece is on top. BN5's figure has a third head behind it. */
#define PIECE(k) (0x80000000u >> (k))
static const struct { int sprite; uint32_t hides; uint8_t palette; } heads[] = {
	{ HIKARI, PIECE(4) | PIECE(5), 0 }, { STAFF, PIECE(3), 1 },
};

static struct { uint32_t pose_at, hides; uint8_t palette; } actor[CAMP_CAST];

bool camp_room_here(void) { return emu_read8(BN6_MAP_GROUP) == CAMP_GROUP && emu_read8(BN6_MAP_NUMBER) == CAMP_NUMBER; }

void camp_room_frame(void) { indoors_shut(0); }

bool camp_room_install(int hour, const CampActor *cast, int n) {
	NpcList npcs;
	memset(&npcs, 0, sizeof npcs);
	memset(actor, 0, sizeof actor);
	if (!sci_lab_install(CAMP_GROUP, CAMP_NUMBER, hour)) return false;
	mapslot_camp(true);
	bool ok = true;
	for (int i = 0; i < n && i < CAMP_CAST; ++i) {
		int sprite = cast[i].sprite == HIKARI ? xpeople_hikari() : cast[i].sprite;
		ok &= npc_need_sprite(&npcs, PEOPLE, sprite);
		for (size_t k = 0; k < sizeof heads / sizeof *heads; ++k)
			if (heads[k].sprite == cast[i].sprite) { actor[i].hides = heads[k].hides; actor[i].palette = heads[k].palette; }
		uint32_t at = npc_live(PEOPLE, sprite, cast[i].x, cast[i].y, 0, cast[i].anim, &actor[i].pose_at);
		ok &= at != 0;
		npcs.script[npcs.n++] = at;
	}
	ok = ok && mapslot_install(CAMP_GROUP, CAMP_NUMBER, &npcs, NULL, 0) && mapslot_own_warps(CAMP_GROUP, CAMP_NUMBER, 0, 0, 1);
	mapslot_camp(false);
	return ok;
}

void camp_actor_set(int who, int x, int y, int z, int anim) {
	if (who < 0 || who >= CAMP_CAST || !actor[who].pose_at) return;
	emu_write_data(actor[who].pose_at, &(uint8_t){ (uint8_t)anim }, 1);
	/* (the game sets its people down in the list's order) */
	uint32_t o = BN6_NPC_OBJECTS + (uint32_t)who * BN6_NPC_SIZE;
	if (!(emu_read8(o) & 1)) return;
	const struct { uint32_t at; int v; } axis[] = { { BN6_NPC_X16, x }, { BN6_NPC_Y16, y }, { BN6_NPC_Z16, z } };
	for (int i = 0; i < 3; ++i) emu_write(o + axis[i].at, (uint8_t[]){ (uint8_t)axis[i].v, (uint8_t)(axis[i].v >> 8) }, 2);
	emu_write8(o + BN6_NPC_PALETTE, actor[who].palette);
	emu_write32(o + BN6_NPC_HIDES, actor[who].hides);
}

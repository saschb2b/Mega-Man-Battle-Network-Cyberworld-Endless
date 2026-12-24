/* camp_room.h. The room is installed as its scene begins and left behind
 * as it ends. Its people take their poses from the director a frame at a
 * time: an NPC script that loops on one animation, whose byte and whose
 * object's place are written between the game's frames. */
#include "camp_room.h"

#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_expression.h"
#include "bytes.h"
#include "emu.h"
#include "indoors.h"
#include "mapslot.h"
#include "npc.h"
#include "npc_sprite.h"
#include "rom.h"
#include "sci_lab.h"
#include "xnavi.h"
#include "xpeople.h"

enum { HIKARI = 0x25, STAFF = 0x35 };   /* Dr. Hikari's place is BN5's, for his poses */

/* Dr. Hikari and SciLab's staff are one figure, a head a piece of it, each
 * in his own palette. Whoever is shown hides the other's, as BN6 does by
 * the number of the two it is given (bn6f OverworldNPCSpriteVariations):
 * the last piece is on top. BN5's figure has a third head behind it. */
#define PIECE(k) (0x80000000u >> (k))
static const struct { int sprite; uint32_t hides; uint8_t palette; } heads[] = {
	{ HIKARI, PIECE(4) | PIECE(5), 0 }, { STAFF, PIECE(3), 1 },
};

static struct { uint32_t pose_at, hides; uint8_t palette; int anims; } actor[CAMP_CAST];

static bool stray;   /* one of them was told an animation that is not his */

/* How many animations a figure has, a compressed one's (the stand's)
 * read from the player's ROM; 0 where that cannot be. BN6 takes stray
 * bytes for one past them (npc_sprite.h), and the game under the scene can
 * stand still at that: a PSP's did. */
static int anims_of(int list, int sprite) {
	int n = npc_sprite_anims(list, sprite);
	if (n > 0) return n;
	uint32_t len;
	uint8_t *b = xnavi_sprite_bytes(R.data, R.layout->sprite_lists, list, sprite, &len);
	n = b && len >= 8 ? (int)(get32(b + 4) / 4) : 0;
	free(b);
	return n;
}
static int own(int who, int anim) {
	if (!actor[who].anims || anim < actor[who].anims) return anim;
	stray = true;
	return 0;
}

bool camp_room_here(void) { return emu_read8(BN6_MAP_GROUP) == CAMP_GROUP && emu_read8(BN6_MAP_NUMBER) == CAMP_NUMBER; }

void camp_room_frame(void) { indoors_shut(0); }

bool camp_room_install(int hour, bool drawn, const CampActor *cast, int n) {
	NpcList npcs;
	memset(&npcs, 0, sizeof npcs);
	memset(actor, 0, sizeof actor);
	stray = false;
	if (!sci_lab_install(CAMP_GROUP, CAMP_NUMBER, hour, drawn)) return false;
	mapslot_camp(true);
	bool ok = true;
	for (int i = 0; i < n && i < CAMP_CAST; ++i) {
		bool person = cast[i].list == CAMP_PEOPLE;
		int sprite = person && cast[i].sprite == HIKARI ? xpeople_hikari() : cast[i].sprite;
		ok &= npc_need_sprite(&npcs, cast[i].list, sprite);
		for (size_t k = 0; person && k < sizeof heads / sizeof *heads; ++k)
			if (heads[k].sprite == cast[i].sprite) { actor[i].hides = heads[k].hides; actor[i].palette = heads[k].palette; }
		actor[i].anims = anims_of(cast[i].list, sprite);
		uint32_t at = npc_live(cast[i].list, sprite, cast[i].x, cast[i].y, 0, own(i, cast[i].anim), &actor[i].pose_at);
		ok &= at != 0;
		npcs.script[npcs.n++] = at;
	}
	ok = ok && mapslot_install(CAMP_GROUP, CAMP_NUMBER, &npcs, NULL, 0) && mapslot_own_warps(CAMP_GROUP, CAMP_NUMBER, 0, 0, 1);
	mapslot_camp(false);
	return ok;
}

void camp_actor_set(int who, int x, int y, int z, int anim) {
	if (who < 0 || who >= CAMP_CAST || !actor[who].pose_at) return;
	npc_set_down(who, actor[who].pose_at, x, y, z, own(who, anim));
	uint32_t o = BN6_NPC_OBJECTS + (uint32_t)who * BN6_NPC_SIZE;
	if (!(emu_read8(o) & 1)) return;
	emu_write8(o + BN6_NPC_PALETTE, actor[who].palette);
	emu_write32(o + BN6_NPC_HIDES, actor[who].hides);
}

bool camp_room_poses(void) { return !stray; }

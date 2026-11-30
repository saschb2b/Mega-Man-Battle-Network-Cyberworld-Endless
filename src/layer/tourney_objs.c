/* Who and what stands at a tournament on a layer (tourney_objs.h). */
#include "tourney_objs.h"

#include "bn6.h"
#include "bracket.h"
#include "guardians.h"
#include "layer_objs.h"
#include "npc.h"
#include "rom.h"
#include "run.h"
#include "scripts.h"
#include "xguardian_bn4.h"
#include "xnavi_venue.h"

#define LIST_NAVIS    6
#define LIST_OBJECTS  7
#define HOLOGRAM_RISE 16    /* world units over the projector's floor the hologram stands */

/* The eighth a stander on the ring faces: back down its way in, at whoever
 * walks up (the owner: "the npcs should face my way", not into the void);
 * down-left where the layer gave it no ring. The overworld's animation of
 * a facing: down-right, down-left, up-left, up-right for a DIR_* */
static int facing(void) {
	static const int anim[4] = { 3, 5, 7, 1 };
	return layer.ring >= 0 ? anim[(layer.ring_dir + 2) & 3] : 5;
}

/* The first round's Navi as a hologram: his overworld sprite, BN6's own or
 * his game's, in cyan (xnavi_venue.c); the list-7 number that shows it and
 * the animation he stands in, -1 none */
static int hologram(int *anim) {
	RunBracket b;
	bracket_draw(run.depth, bracket_rank(), bracket_rematch(), &b);
	int navi = b.navi[0];
	*anim = facing();
	if (navi <= 0) return -1;
	if (guardian_bn4(navi)) return xguardian_bn4_ow(navi) ? xnavi_hologram(XROM_BN4_RED_SUN_US, LIST_NAVIS, xguardian_bn4_ow(navi)) : -1;
	if (guardian_moved(navi)) return guardian_older_sprite(navi) ? xnavi_hologram(XROM_BN5_COLONEL_US, LIST_NAVIS, guardian_older_sprite(navi)) : -1;
	NpcBody body = guardian_body(navi, facing());
	*anim = body.anim;
	return xnavi_hologram(-1, body.list, body.index);
}

bool tourney_objs_stand(TextArchive *t, int param, int *cat, int *sprite, int *script, int *anim) {
	if (param != TOURNEY_PROJECTOR) *anim = facing();
	if (param == TOURNEY_PROG) return true;
	if (param == TOURNEY_PROJECTOR) {
		int slot = xnavi_projector(bracket_rank());
		if (slot < 0) return false;
		*cat = LIST_OBJECTS;
		*sprite = slot;
		return true;
	}
	if (param == TOURNEY_FAN || param == TOURNEY_FAN2) {
		*sprite = param == TOURNEY_FAN ? layer_objs_bystander : layer_objs_bystander2;
		*script = ta_tourney_fan(t, param, *sprite, LAYER_TOURNEY_WON_FLAG, LAYER_TOURNEY_LOST_FLAG);
	}
	return false;
}

int tourney_objs_talk(TextArchive *t, int param, int flag) {
	if (param == TOURNEY_PROJECTOR) return ta_tourney_projector(t, flag, LAYER_TOURNEY_IN_FLAG);
	return ta_tourney(t, flag, LAYER_TOURNEY_WON_FLAG, LAYER_TOURNEY_LOST_FLAG);
}

uint32_t tourney_objs_hologram(int x, int y, int z) {
	int anim, slot = xnavi_projector(bracket_rank()) < 0 ? -1 : hologram(&anim);
	/* (gone as the tournament is entered: he is in the ring by then) */
	return slot < 0 ? 0 : npc_mark(LIST_OBJECTS, slot, x, y, z + HOLOGRAM_RISE, anim, LAYER_TOURNEY_IN_FLAG);
}

void tourney_objs_dress(void) {
	int anim;
	if (xnavi_projector(bracket_rank()) >= 0) hologram(&anim);
}

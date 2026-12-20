/* The looks the director switches the Glitch warp and a Glitch layer's
 * copy between (layer_objs.h, LayerObjs.look_*; docs/game/glitch-layer.md):
 * the warp's three currents, the copy's forms' bodies, each with the bit of
 * glitch_looks saying the map loads its sprite. */
#include "layer_objs.h"

#include "guardians.h"
#include "npc.h"

static void look_set(LayerObjs *out, int k, int list, int sprite, int anim) {
	out->look_list[k] = (uint8_t)list;
	out->look_sprite[k] = (uint8_t)sprite;
	out->look_anim[k] = (uint8_t)anim;
}

void glitch_warp_looks(LayerObjs *out, int pad) {
	/* glitch_layer_begin starts on look 1, the regular inward spiral. */
	static const int anim[GLITCH_LOOKS] = { 1, 0, 2 };
	out->glitch_looks = 0;
	if (out->exit_link != LINK_NET) return;
	for (int k = 0; k < GLITCH_LOOKS; ++k) {
		look_set(out, k, 7, pad, anim[k]);
		out->glitch_looks |= (uint8_t)(1u << k);
	}
}

void glitch_copy_looks(NpcList *npcs, LayerObjs *out, const int *forms, int n) {
	for (int k = 0; k < GLITCH_LOOKS; ++k) {
		NpcBody f = guardian_body(k < n ? forms[k] : n ? forms[0] : 1, 5);
		look_set(out, k, f.list, f.index, f.anim);
	}
	out->glitch_looks = npc_need_sprite(npcs, out->look_list[0], out->look_sprite[0]) ? 1 : 0;
}

/* (the others loaded where the map's sprite list still has room once the
 * layer's props took theirs: most are uncompressed and take none; a look
 * whose sprite did not load is never switched to, as it would draw as
 * noise) */
void glitch_copy_looks_more(NpcList *npcs, LayerObjs *out) {
	if (!out->glitch_looks || out->look_list[0] == 7) return;
	for (int k = 1; k < GLITCH_LOOKS; ++k)
		if (out->look_sprite[k] != out->look_sprite[0] && npc_need_sprite(npcs, out->look_list[k], out->look_sprite[k])) out->glitch_looks |= (uint8_t)(1u << k);
}

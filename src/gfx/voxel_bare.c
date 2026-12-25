/* voxel.h's frame for a film's take that leaves the HUD out: the light is
 * laid on what the frame shows, and under the HUD that is the HUD
 * (docs/engine/voxel.md, A film's take). */
#include "voxel.h"

#include <stdlib.h>
#include <string.h>

#include "gba_tiles.h"

/* The frame's colours without its HUD, the sprites' entries without the
 * HUD's, and at each pixel it covered who stands there (the entry + 1, 0
 * nobody) and which of the sprites' colours they show */
typedef struct {
	uint32_t shown[VOX_N];
	uint8_t oam[0x400], who[VOX_N], ink[VOX_N];
} Bare;

/* 1 where the HUD is on top, and its sprites switched off */
static void hud_off(const VoxFrame *f, const GbaVideo *v, Bare *b) {
	const GbaLayers *l = f->layers;
	bool its[GBA_OBJS + 1] = { false };
	memcpy(b->oam, v->oam, sizeof b->oam);
	for (int n = 0; n < GBA_OBJS; ++n)
		if ((its[n + 1] = voxel_hud_obj(f, n))) b->oam[n * 8 + 1] = (uint8_t)((b->oam[n * 8 + 1] & 0xFCu) | 2u);
	for (int i = 0; i < VOX_N; ++i) b->who[i] = l->hud[i] || (l->top[i] == GBA_LAYER_OBJ && its[l->obj[i]]);
}

/* Whoever stands at a pixel the HUD covered: behind a sprite on one of its
 * windows, which is its own, and behind a blended one, a shadow of BN6's */
static uint8_t uncovered(GbaLayers *l, int i) {
	if (l->sheer[i] || (l->hud[i] && l->top[i] == GBA_LAYER_OBJ)) {
		l->obj[i] = l->behind[i];
		l->behind[i] = 0;
	}
	l->sheer[i] = l->hud[i] = 0;
	l->top[i] = l->obj[i] ? GBA_LAYER_OBJ : l->under[i];
	return l->obj[i];
}

void voxel_bare(VoxFrame *f, GbaLayers *l, const GbaVideo *v, const uint32_t *lut) {
	static Bare *b;
	if (!b) b = malloc(sizeof *b);
	if (!b) return;
	hud_off(f, v, b);
	GbaVideo bare = *v;
	bare.oam = b->oam;
	if (!gba_layers(&bare, l)) return;
	for (int i = 0; i < VOX_N; ++i)
		if (b->who[i]) b->who[i] = uncovered(l, i);
	memset(b->ink, 0, sizeof b->ink);
	for (int n = 0; n < GBA_OBJS; ++n) {
		bool them[256] = { false };
		them[n + 1] = true;
		if (l->w[n]) gba_obj_covered(&bare, n, b->who, them, b->ink);
	}
	for (int i = 0; i < VOX_N; ++i) b->shown[i] = b->ink[i] ? lut[gba_rd16(v->pal, 0x200u + b->ink[i] * 2u) & 0x7FFFu] : f->shown[i];
	f->shown = b->shown;
}

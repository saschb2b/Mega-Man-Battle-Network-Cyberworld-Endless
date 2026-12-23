/* people.h. */
#include "people.h"

#include "bn6_expression.h"
#include "gfx.h"
#include "sprite_frame.h"

enum { LOOKS_OUT = 4, CELL = 16, ABOVE = 1 };   /* the pose that faces us; the air over a head */

/* (docs/rom/graphics.md) */
static const struct { uint8_t face, field, portrait; } dressed[] = {
	{ FACE_MICK_NAVI, BN6_OW_MICK_PALETTE, 3 }, { FACE_NAVI_ROSE, 2, 1 }, { FACE_NAVI_BROWN, 8, 2 }, { FACE_TECH_GOLD, 1, 1 }, { FACE_HEEL_RED, 2, 1 }
};

static int dress(int face, bool portrait) {
	for (unsigned i = 0; i < sizeof dressed / sizeof *dressed; ++i)
		if (dressed[i].face == face) return SPRITE_PAL_GROUP + (portrait ? dressed[i].portrait : dressed[i].field);
	return 0;
}

int people_field_palette(int face) { return dress(face, false); }
int people_face_palette(int face) { return dress(face, true); }

void people_portrait(int face, int x, int y) {
	Sprite *s = sprite_get(SPR_MUGSHOT, face);
	if (s) sprite_draw_frame(s, 0, 0, x, y, false, people_face_palette(face), 0);
}

void people_head(int face, int x, int y) {
	Sprite *s = face > BN6_TOWN_FACES ? sprite_get(SPR_NPC, face) : sprite_get(SPR_HIT, face + BN6_TOWN_SPRITE);
	SDL_Rect cell = { x, y, CELL, CELL }, was, ink = s ? sprite_ink(s, LOOKS_OUT, 0) : (SDL_Rect){ 0 };
	if (ink.w <= 0 || !gfx_clip_within(&cell, &was)) return;
	sprite_draw_frame(s, LOOKS_OUT, 0, x + CELL / 2, y + ABOVE - ink.y, false, people_field_palette(face), FX_NO_SHADOW);
	gfx_clip(was.w ? &was : NULL);
}

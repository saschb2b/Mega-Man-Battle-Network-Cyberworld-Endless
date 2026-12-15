/* Full-colour, scaled portraits with a stable centre across poses. */
#include "gfx.h"

#include "bn6_families.h"
#include "data.h"
#include "platform.h"
#include "sprite_frame.h"
#include "xchips_partner.h"

/* A version advances a group of banks. One family can use several
 * banks at once (docs/rom/virus-families.md). */
int virus_palette(int ai, int form) {
	uint8_t stats[BN6_STATS_SIZE], traits[BN6_TRAITS_SIZE];
	int id = partner_id(ai, form);
	const uint8_t *v = enemy_triple(id);
	if (!v || !enemy_raw(id, stats, traits)) return 0;
	return SPRITE_PAL_GROUP + v[0] * traits[BN6_TRAITS_PALETTE];
}

/* The first pose sets the camera for the whole animation. A small
 * resident may occupy only a corner of a much larger OBJ. */
static SDL_Rect ink_bounds(const CachedFrame *c) {
	int l = c->w, t = c->h, r = -1, b = -1;
	for (int j = 0; j < c->h; ++j) {
		for (int i = 0; i < c->w; ++i) {
			if (!c->raw[j * c->w + i]) continue;
			if (i < l) l = i;
			if (i > r) r = i;
			if (j < t) t = j;
			if (j > b) b = j;
		}
	}
	return (SDL_Rect){ c->ox + l, c->oy + t, r - l + 1, b - t + 1 };
}

void anim_portrait(const Anim *a, int x, int y, int size, int pal, int alpha) {
	if (!a->spr || alpha <= 0) return;
	CachedFrame *c = gfx_frame_part(a->spr, a->anim, a->frame, pal, 0);
	CachedFrame *idle = gfx_frame_part(a->spr, 0, 0, 0, RAW_PART);
	if (!c || !c->tex || !idle || !idle->raw) return;
	SDL_Rect box = ink_bounds(idle);
	int span = box.w > box.h ? box.w : box.h;
	if (span < 1) return;
	SDL_Rect dst = { x + ((c->ox - box.x) * 2 - box.w) * size / (2 * span),
		y + ((c->oy - box.y) * 2 - box.h) * size / (2 * span), c->w * size / span, c->h * size / span };
	SDL_SetTextureColorMod(c->tex, 255, 255, 255);
	SDL_SetTextureAlphaMod(c->tex, (Uint8)alpha);
	SDL_RenderCopy(P.renderer, c->tex, NULL, &dst);
	SDL_SetTextureAlphaMod(c->tex, 255);
}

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

/* The small flat OBJ at the feet uses a single ink. Cragger has two
 * halves and a frame of HonyBmbr puts its wing first. Test once as the
 * texture is built, before blitting any feet across the shadow.
 * See docs/rom/virus-families.md, The meadow. */
bool virus_shadow(const uint8_t *o, const uint8_t *tiles, uint32_t len, int w, int h) {
	int y = (int8_t)o[2];
	if (w < 16 || h > 16 || y < -10 || y > 2) return false;
	uint32_t off = o[0] * 32u;
	uint32_t end = off + (unsigned)(w * h / 2);
	if (end > len) return false;
	int ink = 0;
	for (; off < end; ++off) {
		int c = tiles[off];
		for (int j = 0; j < 2; ++j, c >>= 4) {
			if (!(c & 15)) continue;
			if (ink && ink != (c & 15)) return false;
			ink = c & 15;
		}
	}
	return ink != 0;
}

/* These residents carry a second sprite. Its frames have their own
 * durations even when it follows the body pose for pose. */
int virus_part(int ai, int pose) {
	switch (ai) {
	case 3: return BN6_HEADY_FACE;
	case 4: return BN6_BLADE_IDLE + pose;
	case 16: return BN6_DRAGON_BASE;
	case 25: return BN6_MECH_ARM + pose;
	default: return -1;
	}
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

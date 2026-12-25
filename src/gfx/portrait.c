/* Full-colour, scaled portraits with a stable centre across poses. */
#include "gfx.h"

#include <stdlib.h>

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
	case 3: return pose == BN6_HEADY_WAIT ? BN6_HEADY_REACH : BN6_HEADY_FACE;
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

SDL_Texture *sprite_variant_texture(const uint32_t *px, int w, int h, bool half, bool flip) {
	int dw = half ? w / 2 : w, dh = half ? h / 2 : h;
	if (dw < 1 || dh < 1) return NULL;
	uint32_t *out = malloc((size_t)dw * (size_t)dh * 4);
	if (!out) return NULL;
	for (int y = 0; y < dh; ++y) {
		const uint32_t *src = px + (half ? y * 2 : y) * w;
		uint32_t *dst = out + y * dw;
		for (int x = 0; x < dw; ++x) {
			int sx = half ? x * 2 : x;
			dst[flip ? dw - 1 - x : x] = src[sx];
		}
	}
	SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormatFrom(out, dw, dh, 32, dw * 4, SDL_PIXELFORMAT_ARGB8888);
	SDL_Texture *tex = surf ? SDL_CreateTextureFromSurface(P.renderer, surf) : NULL;
	if (tex) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
	if (surf) SDL_FreeSurface(surf);
	free(out);
	return tex;
}

void sprite_draw_mosaic(SDL_Texture *tex, int w, SDL_Rect dst, bool flip, int n) {
	int scale = dst.w > 0 && w > dst.w ? w / dst.w : 1;   /* (2 at FX_HALF) */
	int x0 = dst.x - ((dst.x - P.core_x) % n + n) % n;
	int y0 = dst.y - ((dst.y - P.core_y) % n + n) % n;
	for (int by = y0; by < dst.y + dst.h; by += n) {
		int sy = by - dst.y;
		if (sy < 0) continue;
		for (int bx = x0; bx < dst.x + dst.w; bx += n) {
			int sx = bx - dst.x;
			if (sx < 0) continue;
			SDL_Rect src = { flip ? w - 1 - sx * scale : sx * scale, sy * scale, 1, 1 }, d = { bx, by, n, n };
			SDL_RenderCopy(P.renderer, tex, &src, &d);
		}
	}
}

SDL_Rect sprite_ink(Sprite *spr, int pose, int frame) {
	CachedFrame *c = gfx_frame_part(spr, pose, frame, 0, RAW_PART);
	if (!c || !c->raw) return (SDL_Rect){ 0 };
	if (!c->has_ink) { c->ink = ink_bounds(c); c->has_ink = true; }
	return c->ink;
}

SDL_Rect sprite_shape(Sprite *s, int anim, int frame, bool flip, int fx, int most, uint8_t *out) {
	const CachedFrame *c = gfx_frame_part(s, anim, frame, 0, SHAPE_PART);
	int by = fx & FX_HALF ? 2 : 1;
	if (!c || !c->raw || c->w / by > most || c->h / by > most) return (SDL_Rect){ 0 };
	/* (where draw_cached puts it) */
	SDL_Rect box = { (flip ? -c->ox - c->w : c->ox) / by, c->oy / by, c->w / by, c->h / by };
	for (int y = 0; y < box.h; ++y)
		for (int x = 0; x < box.w; ++x) *out++ = c->raw[y * by * c->w + (flip ? box.w - 1 - x : x) * by] != 0;
	return box;
}

bool anim_shows(const Anim *a) {
	for (int i = 0, n = sprite_frame_count(a->spr, a->anim); i < n; ++i)
		if (sprite_ink(a->spr, a->anim, i).w > 0) return true;
	return false;
}

static void paint(const Anim *a, SDL_Rect box, SDL_Point at, int size, int pal, int alpha, int part) {
	CachedFrame *c = gfx_frame_part(a->spr, a->anim, a->frame, pal, part);
	if (!c || !c->tex) return;
	int span = box.w > box.h ? box.w : box.h;
	if (span < 1) return;
	SDL_Rect dst = { at.x + ((c->ox - box.x) * 2 - box.w) * size / (2 * span),
		at.y + ((c->oy - box.y) * 2 - box.h) * size / (2 * span), c->w * size / span, c->h * size / span };
	SDL_SetTextureColorMod(c->tex, 255, 255, 255);
	SDL_SetTextureAlphaMod(c->tex, (Uint8)alpha);
	SDL_RenderCopy(P.renderer, c->tex, NULL, &dst);
	SDL_SetTextureAlphaMod(c->tex, 255);
}

void anim_portrait(const Anim *a, int x, int y, int size, int pal, int alpha) {
	if (!a->spr || alpha <= 0) return;
	paint(a, sprite_ink(a->spr, 0, 0), (SDL_Point){ x, y }, size, pal, alpha, 0);
}

void sprite_draw_scaled(const Anim *a, int x, int y, int scale, bool flip, int alpha) {
	if (!a->spr || scale < 1 || alpha <= 0) return;
	int part = flip ? VARIANT_PART(false, false, true) : 0;
	CachedFrame *c = gfx_frame_part(a->spr, a->anim, a->frame, 0, part);
	if (!c || !c->tex) return;
	int dx = flip ? -c->ox - c->w : c->ox;
	SDL_Rect dst = { x + dx * scale, y + c->oy * scale, c->w * scale, c->h * scale };
	SDL_SetTextureColorMod(c->tex, 255, 255, 255);
	SDL_SetTextureAlphaMod(c->tex, (Uint8)alpha);
	SDL_RenderCopy(P.renderer, c->tex, NULL, &dst);
	SDL_SetTextureAlphaMod(c->tex, 255);
}

/* Fit the whole resident to the card, including a blade or a base.
 * SnakeArm's mound and Nghtmare's shadow are poor portraits. */
void virus_portrait(const Anim *a, int ai, int ticks, SDL_Point at, int size, int pal, int alpha) {
	if (!a->spr || alpha <= 0) return;
	Anim body = *a;
	if (ai == 26) { body.anim = BN6_SNAKE_TOP; body.frame = 0; }
	if (ai == 29) { body.anim = BN6_NIGHT_FLOAT; body.frame = ticks / 12 % 4; }
	SDL_Rect box = sprite_ink(a->spr, ai == 26 || ai == 29 ? body.anim : 0, 0);
	int part = virus_part(ai, body.anim);
	if (part >= 0) {
		SDL_Rect extra = sprite_ink(a->spr, virus_part(ai, 0), 0);
		SDL_UnionRect(&box, &extra, &box);
	}
	paint(&body, box, at, size, pal, alpha, 0);
	if (part >= 0) {
		Anim layer = { .spr = a->spr, .anim = part, .frame = part == BN6_BLADE_IDLE && ai == 4 ? ticks / 7 % 4 : 0 };
		paint(&layer, box, at, size, pal, alpha, ai == 3 ? SHADOWLESS_PART : 0);
	}
}

/* Internal to gfx. The sprite loader owns these frames and keeps
 * the raw pixels for software drawing and portrait alignment. */
#ifndef CW_SPRITE_FRAME_H
#define CW_SPRITE_FRAME_H
#include "gfx.h"

/* CachedFrame's part for a whole frame kept as pixels, for memory */
#define RAW_PART (-1)
#define SHADOWLESS_PART (-2)
/* ... and one kept as pixels without its shadow, for its shape (sprite_shape) */
#define SHAPE_PART (-3)
#define PART_IS_RAW(part) ((part) == RAW_PART || (part) == SHAPE_PART)
/* Pre-baked 3DS software-renderer sprite variants: avoid per-frame SDL_RenderCopyEx
 * temp-surface allocation/flip/stretch for flipped or FX_HALF sprites. */
#define VARIANT_BASE (-16)
#define VARIANT_PART(no_shadow, half, flip) (VARIANT_BASE - ((no_shadow) ? 4 : 0) - ((half) ? 2 : 0) - ((flip) ? 1 : 0))
#define VARIANT_NO_SHADOW(part) (((VARIANT_BASE - (part)) & 4) != 0)
#define VARIANT_HALF(part)      (((VARIANT_BASE - (part)) & 2) != 0)
#define VARIANT_FLIP(part)      (((VARIANT_BASE - (part)) & 1) != 0)

bool virus_shadow(const uint8_t *o, const uint8_t *tiles, uint32_t len, int w, int h);
SDL_Texture *sprite_variant_texture(const uint32_t *px, int w, int h, bool half, bool flip);
void sprite_draw_mosaic(SDL_Texture *tex, int w, SDL_Rect dst, bool flip, int n);

typedef struct CachedFrame {
	uint32_t frame_off;
	int pal;
	int part;         /* 0 whole frame, n: only its object n-1 */
	SDL_Texture *tex;
	uint32_t *raw;    /* ... or, drawn into memory (sprite_draw_into), its RGBA8888 pixels */
	int ox, oy, w, h; /* bounds relative to origin */
	SDL_Rect ink;     /* cached non-transparent bounds of raw */
	bool has_ink;
	struct CachedFrame *next;
} CachedFrame;

CachedFrame *gfx_frame_part(Sprite *s, int anim, int frame, int pal, int part);
/* The part of a frame that has any ink, from the sprite's origin; w 0 none */
SDL_Rect sprite_ink(Sprite *spr, int anim, int frame);
#endif

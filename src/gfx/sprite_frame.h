/* Internal to gfx. The sprite loader owns these frames and keeps
 * the raw pixels for software drawing and portrait alignment. */
#ifndef CW_SPRITE_FRAME_H
#define CW_SPRITE_FRAME_H
#include "gfx.h"

/* CachedFrame's part for a whole frame kept as pixels, for memory */
#define RAW_PART (-1)
#define SHADOWLESS_PART (-2)

bool virus_shadow(const uint8_t *o, const uint8_t *tiles, uint32_t len, int w, int h);

typedef struct CachedFrame {
	uint32_t frame_off;
	int pal;
	int part;         /* 0 whole frame, n: only its object n-1 */
	SDL_Texture *tex;
	uint32_t *raw;    /* ... or, drawn into memory (sprite_draw_into), its RGBA8888 pixels */
	int ox, oy, w, h; /* bounds relative to origin */
	struct CachedFrame *next;
} CachedFrame;

CachedFrame *gfx_frame_part(Sprite *s, int anim, int frame, int pal, int part);
#endif

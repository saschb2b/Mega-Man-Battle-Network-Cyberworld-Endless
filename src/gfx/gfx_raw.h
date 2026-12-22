/* What gfx.c shares with its text (gfx_text.c): the memory a screen is
 * drawn into, and the textures let go where their colours changed. */
#ifndef CW_GFX_RAW_H
#define CW_GFX_RAW_H

#include <stdint.h>

/* gfx_draw_into's: RGBA8888 pixels, `stride` of them a row; px NULL, the renderer draws */
typedef struct { uint32_t *px; int w, h, stride; } GfxRaw;
extern GfxRaw gfx_raw;

/* a fill's blend over one pixel: (r, g, b) already times a / 255 */
static inline uint32_t gfx_raw_blend(uint32_t d, unsigned r, unsigned g, unsigned b, unsigned a) {
	unsigned inva = 255 - a;
	return (inva * (d >> 24) / 255 + r) << 24 | (inva * (d >> 16 & 0xFF) / 255 + g) << 16
		| (inva * (d >> 8 & 0xFF) / 255 + b) << 8 | (inva * (d & 0xFF) / 255 + a);
}

/* The textures made from colours (sprites' frames, tiles, the font and its
 * lines) made again where lcd_canvas.h's correction came on or off since:
 * Options' Colour correction, or a screen of its own */
void gfx_colours_follow(void);

/* The battle font read from the ROM, once; and its textures let go, the
 * atlas made again at once */
void gfx_text_init(void);
void gfx_text_forget(void);

#endif

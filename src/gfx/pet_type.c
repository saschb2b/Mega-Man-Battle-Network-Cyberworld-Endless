/* White masks, tinted at draw time. The chat strokes come from the
 * same load as the native lettering. The small labels have space for
 * seven rows of letter design here, in the same five logical rows. */
#include "pet_type.h"

#include <stdlib.h>
#include <string.h>

#include "gfx.h"
#include "pixfont.h"
#include "platform.h"

static uint16_t chat[128][12];
enum { CHAT, CAPS, PIXEL, FONTS };
static SDL_Texture *atlas[FONTS];
static int scale, lost;

void pet_type_row(int ch, int y, int x, int length) {
	chat[ch][y] |= (uint16_t)(((1u << length) - 1) << x);
}

static void pet_type_reset(void) {
	for (int i = 0; i < FONTS; ++i) {
		if (atlas[i]) SDL_DestroyTexture(atlas[i]);
		atlas[i] = NULL;
	}
	scale = 0;
}

static bool ink_at(const uint16_t *rows, int x, int y) {
	return (unsigned)x < 16 && (unsigned)y < 12 && (rows[y] & (1u << x));
}

/* Join a diagonal through the inside of a corner, without rounding off
 * horizontal bars, punctuation or a one-pixel counter. */
static bool stroke(const uint16_t *rows, int u, int v, int k) {
	int x = u / k, y = v / k;
	if (ink_at(rows, x, y)) return true;
	int dx = 2 * (u % k) + 1 - k, dy = 2 * (v % k) + 1 - k;
	if (abs(dx) + abs(dy) < k) return false;
	int a = dx < 0 ? -1 : 1, b = dy < 0 ? -1 : 1;
	return ink_at(rows, x + a, y) && ink_at(rows, x, y + b)
		&& !ink_at(rows, x - a, y) && !ink_at(rows, x, y - b)
		&& !ink_at(rows, x + a, y + b);
}

static void label(bool compact, int ch, uint16_t rows[12]) {
	const char *const *bitmap;
	if (compact && ch >= 'a' && ch <= 'z') ch -= 'a' - 'A';
	int w = pixfont_glyph((char)ch, &bitmap);
	if (!bitmap || (compact && w > 5)) return;
	for (int y = 0; y < (compact ? 7 : PIXFONT_H) && bitmap[y]; ++y)
		for (int x = 0; x < w && bitmap[y][x]; ++x)
			if (bitmap[y][x] == '#') rows[y] |= (uint16_t)(1u << (x + (compact ? (5 - w) / 2 : 0)));
}

static const int wide[FONTS] = { 16, 5, 7 }, tall[FONTS] = { 12, 5, PIXFONT_H };

static SDL_Texture *make_font(int face, int k) {
	int w = wide[face] * k, h = tall[face] * k;
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, 16 * w, 8 * h, 32, SDL_PIXELFORMAT_ARGB8888);
	if (!s) return NULL;
	SDL_FillRect(s, NULL, 0);
	for (int c = 1; c < 128; ++c) {
		uint16_t glyph[12] = { 0 };
		if (face != CHAT) label(face == CAPS, c, glyph);
		const uint16_t *rows = face == CHAT ? chat[c] : glyph;
		for (int y = 0; y < h; ++y) {
			uint32_t *line = (uint32_t *)s->pixels + (h * (c / 16) + y) * (s->pitch / 4) + (c % 16) * w;
			int v = face == CAPS ? (y * 7 + 3) / 5 : y;
			for (int x = 0; x < w; ++x)
				if (stroke(rows, x, v, k)) line[x] = 0xffffffffu;
		}
	}
	SDL_Texture *t = SDL_CreateTextureFromSurface(P.renderer, s);
	SDL_FreeSurface(s);
	if (t) SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
	return t;
}

/* Subpixel bearings and the shorter shadow use device texels. The caller
 * still measures words with the PET's advances, including fixed cells. */
static bool draw(int face, int x, int y, const char *s, SDL_Color ink, SDL_Color shade, PetSpacing spacing) {
	int k = P.density;
	if (!k || gfx_in_memory() || SDL_GetRenderTarget(P.renderer) != P.detail) return false;
	if (k != scale || lost != P.textures_lost) {
		pet_type_reset();
		scale = k;
		lost = P.textures_lost;
	}
	SDL_Texture **slot = &atlas[face];
	if (!*slot) *slot = make_font(face, k);
	SDL_Texture *t = *slot;
	if (!t) return false;
	int w = wide[face] * k, h = tall[face] * k;
	/* Spread at most one extra texel between letters when the measured
	 * line has room. Even a tightly wrapped page keeps the same breaks. */
	int cell = spacing.cell, spare = spacing.spare;
	int gaps = spare > 0 ? (int)strlen(s) - 1 : 0;
	int space = gaps > 0 && spare * k < gaps ? spare * k : gaps;
	SDL_RenderSetScale(P.renderer, 1, 1);
	for (int pass = shade.a ? 0 : 1; pass < 2; ++pass) {
		SDL_Color color = lcd_canvas_colour(pass ? ink : shade);
		SDL_SetTextureColorMod(t, color.r, color.g, color.b);
		SDL_SetTextureAlphaMod(t, color.a);
		int offset = pass ? 0 : k / 2, px = x * k + offset, carry = 0;
		for (const unsigned char *p = (const unsigned char *)s; *p; ++p) {
			int ch = *p;
			if (ch >= 128) continue;
			SDL_Rect src = { (ch % 16) * w, (ch / 16) * h, w, h };
			SDL_Rect dst = { px, y * k + offset, face == CAPS && cell == 4 ? 3 * k : w, h };
			if (ch != ' ') SDL_RenderCopy(P.renderer, t, &src, &dst);
			px += (cell ? cell : spacing.widths[ch] + (face == PIXEL)) * k;
			carry += space;
			if (gaps > 0 && carry >= gaps) { ++px; carry -= gaps; }
		}
	}
	SDL_RenderSetScale(P.renderer, (float)k, (float)k);
	return true;
}

bool pet_type_text(int x, int y, const char *s, SDL_Color ink, SDL_Color shade, PetSpacing spacing) {
	return draw(CHAT, x, y, s, ink, shade, spacing);
}

bool pet_type_caps(int x, int y, const char *s, SDL_Color ink, SDL_Color shade) {
	return draw(CAPS, x, y, s, ink, shade, (PetSpacing){ .cell = 6 });
}

bool pet_type_mini(int x, int y, const char *s, SDL_Color ink) {
	return draw(CAPS, x, y, s, ink, rgba(0, 0, 0, 0), (PetSpacing){ .cell = 4 });
}

bool pet_type_pixel(int x, int y, const char *s, SDL_Color ink, SDL_Color shade, const uint8_t *widths) {
	if (gfx_in_memory()) return false;
	float k;
	SDL_RenderGetScale(P.renderer, &k, NULL);
	return k > 1 && draw(PIXEL, x, y, s, ink, shade, (PetSpacing){ .widths = widths });
}

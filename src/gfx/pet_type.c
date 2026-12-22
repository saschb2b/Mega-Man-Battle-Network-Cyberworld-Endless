/* White masks, tinted at draw time. The chat strokes come from the
 * same load as the native lettering. The small labels have space for
 * seven rows of letter design here, in the same five logical rows. */
#include "pet_type.h"

#include <stdlib.h>
#include <string.h>

#include "gfx.h"
#include "minifont.h"
#include "pixfont.h"
#include "platform.h"
#include "rom_text.h"
#include "wide_letter.h"

static uint16_t chat[128][12];
enum { CHAT, CAPS, PIXEL, FONTS };
static SDL_Texture *atlas[FONTS];
static int scale, lost;
/* (a Japanese letter's mask is a texture of its own, made as it is met: the
 * ROM's own two kinds, the labels' small kana) */
enum { WIDE_BOLD, WIDE_THIN, WIDE_SMALL };
#define WIDE_MASKS 128
static struct { int ch, kind; SDL_Texture *mask; } wide_masks[WIDE_MASKS];
static int wide_used;

void pet_type_row(int ch, int y, int x, int length) {
	chat[ch][y] |= (uint16_t)(((1u << length) - 1) << x);
}

static void pet_type_reset(void) {
	for (int i = 0; i < FONTS; ++i) {
		if (atlas[i]) SDL_DestroyTexture(atlas[i]);
		atlas[i] = NULL;
	}
	for (int i = 0; i < WIDE_MASKS; ++i)
		if (wide_masks[i].mask) SDL_DestroyTexture(wide_masks[i].mask);
	memset(wide_masks, 0, sizeof wide_masks);
	scale = 0;
}

/* a glyph's rows, a bit a column */
typedef struct { const uint16_t *row; int h; } Glyph;

static bool ink_at(Glyph g, int x, int y) {
	return (unsigned)x < 16 && y >= 0 && y < g.h && (g.row[y] & (1u << x));
}

/* Join a diagonal through the inside of a corner, without rounding off
 * horizontal bars, punctuation or a one-pixel counter. */
static bool stroke(Glyph g, int u, int v, int k) {
	int x = u / k, y = v / k;
	if (ink_at(g, x, y)) return true;
	int dx = 2 * (u % k) + 1 - k, dy = 2 * (v % k) + 1 - k;
	if (abs(dx) + abs(dy) < k) return false;
	int a = dx < 0 ? -1 : 1, b = dy < 0 ? -1 : 1;
	return ink_at(g, x + a, y) && ink_at(g, x, y + b)
		&& !ink_at(g, x - a, y) && !ink_at(g, x, y - b)
		&& !ink_at(g, x + a, y + b);
}

static void label(bool compact, int ch, uint16_t rows[12]) {
	if (compact && ch >= 'a' && ch <= 'z') ch -= 'a' - 'A';
	const PixLetter *l = pixfont_letter(ch);
	if (compact && l->w > 5) return;
	for (int y = 0; y < (compact ? PIXFONT_CAP : PIXFONT_H); ++y) rows[y] = (uint16_t)(l->row[y] << (compact ? (5 - l->w) / 2 : 0));
}

static const int wide[FONTS] = { 16, 5, 7 }, tall[FONTS] = { 12, 5, PIXFONT_H };

static SDL_Texture *mask_texture(SDL_Surface *s) {
	SDL_Texture *t = SDL_CreateTextureFromSurface(P.renderer, s);
	SDL_FreeSurface(s);
	if (t) SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
	return t;
}

/* its cell, from `up` rows over the line's top */
static SDL_Rect wide_cell(int ch, int kind) {
	return kind == WIDE_SMALL ? (SDL_Rect){ 0, 0, pixfont_letter(ch)->w, PIXFONT_H } : (SDL_Rect){ 0, -WIDE_LETTER_UP, WIDE_LETTER_W, WIDE_LETTER_H };
}

static SDL_Texture *wide_mask(int ch, int kind) {
	for (int i = 0; i < WIDE_MASKS; ++i)
		if (wide_masks[i].ch == ch && wide_masks[i].kind == kind) return wide_masks[i].mask;
	SDL_Rect cell = wide_cell(ch, kind);
	int i = wide_used++ % WIDE_MASKS, w = cell.w * scale, h = cell.h * scale;
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
	if (!s) return NULL;
	Glyph g = { kind == WIDE_SMALL ? pixfont_letter(ch)->row : wide_letter(ch, kind == WIDE_THIN)->ink, cell.h };
	for (int y = 0; y < h; ++y) {
		uint32_t *line = (uint32_t *)s->pixels + y * (s->pitch / 4);
		for (int x = 0; x < w; ++x) line[x] = stroke(g, x, y, scale) ? 0xffffffffu : 0;
	}
	if (wide_masks[i].mask) SDL_DestroyTexture(wide_masks[i].mask);
	wide_masks[i].ch = ch;
	wide_masks[i].kind = kind;
	return wide_masks[i].mask = mask_texture(s);
}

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
				if (stroke((Glyph){ rows, 12 }, x, v, k)) line[x] = 0xffffffffu;
		}
	}
	return mask_texture(s);
}

/* what a letter moves on: a small kana as wide as it is, the others by the line's cell or widths */
static int advance(int face, int ch, const PetSpacing *spacing) {
	if (face == PIXEL || (face == CAPS && ch >= 128)) return pixfont_letter(ch)->w + 1;
	return spacing->cell ? spacing->cell : ch < 128 ? spacing->widths[ch] : WIDE_LETTER_W;
}

/* the face's letters at the screen's scale, made again once the textures were lost */
static bool ready(int face) {
	if (P.density != scale || lost != P.textures_lost) {
		pet_type_reset();
		scale = P.density;
		lost = P.textures_lost;
	}
	if (!atlas[face]) atlas[face] = make_font(face, scale);
	return atlas[face] != NULL;
}

/* A letter from the device's column `px`, on the line at `y` and `offset` texels right of and below it. */
static void draw_letter(int face, int ch, int px, int y, int offset, const PetSpacing *spacing, SDL_Color color) {
	int k = scale, w = wide[face] * k, h = tall[face] * k;
	SDL_Texture *from = atlas[face];
	SDL_Rect src = { (ch % 16) * w, (ch / 16) * h, w, h };
	SDL_Rect dst = { px + offset, y * k + offset, face == CAPS && spacing->cell == 4 ? 3 * k : w, h };
	if (ch >= 128) {
		int kind = face != CHAT ? WIDE_SMALL : spacing->thin ? WIDE_THIN : WIDE_BOLD;
		SDL_Rect own = wide_cell(ch, kind);
		from = wide_mask(ch, kind);
		src = (SDL_Rect){ 0, 0, own.w * k, own.h * k };
		dst = (SDL_Rect){ px + offset, (y + own.y - (face == CAPS ? MINIFONT_KANA_UP : 0)) * k + offset, src.w, src.h };
	}
	SDL_SetTextureColorMod(from, color.r, color.g, color.b);
	SDL_SetTextureAlphaMod(from, color.a);
	SDL_RenderCopy(P.renderer, from, &src, &dst);
}

/* Subpixel bearings and the shorter shadow use device texels. The caller
 * still measures words with the PET's advances, including fixed cells. */
static bool draw(int face, int x, int y, const char *s, SDL_Color ink, SDL_Color shade, PetSpacing spacing) {
	int k = P.density;
	if (!k || gfx_in_memory() || SDL_GetRenderTarget(P.renderer) != P.detail || !ready(face)) return false;
	/* Spread at most one extra texel between letters when the measured
	 * line has room. Even a tightly wrapped page keeps the same breaks. */
	int spare = spacing.spare, gaps = spare > 0 ? text_count(s) - 1 : 0;
	int space = gaps > 0 && spare * k < gaps ? spare * k : gaps;
	SDL_RenderSetScale(P.renderer, 1, 1);
	for (int pass = shade.a ? 0 : 1; pass < 2; ++pass) {
		SDL_Color color = lcd_canvas_colour(pass ? ink : shade);
		int px = x * k, carry = 0;
		const char *p = s;
		for (int ch; (ch = text_next(&p)) != 0;) {
			if (ch != ' ') draw_letter(face, ch, px, y, pass ? 0 : k / 2, &spacing, color);
			px += advance(face, ch, &spacing) * k;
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

bool pet_type_pixel(int x, int y, const char *s, SDL_Color ink, SDL_Color shade) {
	if (gfx_in_memory()) return false;
	float k;
	SDL_RenderGetScale(P.renderer, &k, NULL);
	return k > 1 && draw(PIXEL, x, y, s, ink, shade, (PetSpacing){ 0 });
}

/* gfx.h's text: BN6's battle font read from the player's ROM, 8x16 cells of
 * two tones (fill, shade), into an atlas and into memory. */
#include "gfx.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_chips.h"
#include "chips.h"
#include "gfx_raw.h"
#include "platform.h"
#include "rom.h"

#define FONT_TOP 2

/* A cell a character: ASCII's by its byte (1-6 the version marks), then a
 * Japanese cartridge's letters as they are met, the first again once all
 * are taken. */
#define ASCII 128
#define WIDE 160
#define CELLS (ASCII + WIDE)

static uint8_t vp_glyph[BN6_CHIP_GLYPH];
static SDL_Texture *font_tex;   /* ASCII's alone: a line with other letters is drawn whole */
static uint8_t font_w[CELLS];
/* One list for the atlas and for drawing into memory. Each glyph
 * has up to 8 x 16 texels, with its x, y and a bit for the shade. */
static uint16_t glyph_texels[8 * 16 * ASCII];
static uint16_t glyph_first[ASCII + 1];
static struct { uint16_t ch[WIDE], n[WIDE], (*texels)[8 * 16]; int used; } wide;

/* a glyph's first drawn column in its 8-pixel cell (8: none) */
static int glyph_left(const uint8_t *g) {
	int minx = 8;
	for (int i = 0; i < 64; ++i)
		for (int k = 0; k < 2; ++k)
			if ((k ? g[i] >> 4 : g[i] & 15) && 2 * (i % 4) + k < minx) minx = 2 * (i % 4) + k;
	return minx;
}

/* a glyph of the battle font's (or the menus') as texels at `out`, its row `top` their first: how many, its advance in `*width` */
static int glyph_read(const uint8_t *g, int top, uint16_t *out, uint8_t *width) {
	/* (a narrow glyph stands in its 8-pixel cell with blank columns on
	 * its left, BN6's l, i and ! three: drawn at their advance, those
	 * read as a gap before it, "Co lone l's" (issue #145); each glyph
	 * starts one column in, as the round letters do) */
	int minx = glyph_left(g), shift = minx > 1 && minx < 8 ? minx - 1 : 0;
	int maxx = 0, n = 0;
	for (int py = 0; py < 16; ++py)
		for (int x = shift; x < 8; ++x) {
			uint8_t v = g[py * 4 + x / 2];
			int ci = (x & 1) ? v >> 4 : v & 15, y = py - top;
			if (!ci || y < 0) continue;
			out[n++] = (uint16_t)((ci == 1 ? 0 : 0x100) | (y << 4) | (x - shift));
			if (x - shift + 1 > maxx) maxx = x - shift + 1;
		}
	*width = (uint8_t)maxx;
	return n;
}

/* the cell of a letter past ASCII: a kanji the battle font lacks in the menus' strokes, a row taller */
static int wide_cell(int ch) {
	for (int i = 0; i < WIDE; ++i)
		if (wide.ch[i] == ch) return ASCII + i;
	if (!wide.texels && !(wide.texels = malloc(WIDE * sizeof *wide.texels))) return ' ';
	int i = wide.used++ % WIDE;
	const uint8_t *g = rom_chip_letter(ch), *menu = g ? NULL : rom_menu_letter(ch);
	wide.ch[i] = (uint16_t)ch;
	wide.n[i] = 0;
	font_w[ASCII + i] = 8;
	if (g || menu) wide.n[i] = (uint16_t)glyph_read(g ? g : menu, g ? FONT_TOP : FONT_TOP - 1, wide.texels[i], &font_w[ASCII + i]);
	return ASCII + i;
}

/* the cell of the character at `*s`, which moves past it; -1 at the end */
static int next_cell(const char **s) {
	for (int ch; (ch = text_next(s)) != 0;) {
		if (ch >= ASCII) return wide_cell(ch);
		if (ch <= TEXT_MARK_VP || ch >= ' ') return ch;
	}
	return -1;
}

/* a cell's texels: how many */
static int cell_texels(int cell, const uint16_t **at) {
	*at = cell < ASCII ? glyph_texels + glyph_first[cell] : wide.texels[cell - ASCII];
	return cell < ASCII ? glyph_first[cell + 1] - glyph_first[cell] : wide.n[cell - ASCII];
}

/* an atlas's texel as drawn: the fill white, tinted by the text's colour;
 * the shade corrected (lcd_canvas.h), as the colour is */
static uint32_t font_texel(uint16_t t) { return t & 0x100 ? lcd_canvas_argb(0xFF182040u) : 0xFFFFFFFFu; }

/* a cell's place in the atlas: rows of 32, as a PSP's texture is at most 512
 * pixels wide */
#define ATLAS_ROW 32
static SDL_Rect atlas_cell(int cell) { return (SDL_Rect){ cell % ATLAS_ROW * 16, cell / ATLAS_ROW * 16, 16, 16 }; }

/* Only the upload needs a full atlas. */
static void font_texture(void) {
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, 16 * ATLAS_ROW, 16 * ASCII / ATLAS_ROW, 32, SDL_PIXELFORMAT_ARGB8888);
	if (!s) return;
	uint32_t *px = s->pixels;
	for (int ch = 0; ch < ASCII; ++ch) {
		SDL_Rect at = atlas_cell(ch);
		for (int k = glyph_first[ch]; k < glyph_first[ch + 1]; ++k) {
			uint16_t t = glyph_texels[k];
			px[(at.y + ((t >> 4) & 15)) * 16 * ATLAS_ROW + at.x + (t & 15)] = font_texel(t);
		}
	}
	font_tex = SDL_CreateTextureFromSurface(P.renderer, s);
	SDL_SetTextureBlendMode(font_tex, SDL_BLENDMODE_BLEND);
	SDL_FreeSurface(s);
}

void gfx_text_init(void) {
	if (font_tex) return;
	/* Atlas of 16x16 cells indexed by byte 0-127 (1-6 are version marks,
	 * 32-127 ASCII). Fill is white so it can be tinted; shade stays dark. */
	int n = 0;
	chips_vp_mark(vp_glyph, false);
	for (int ch = 1; ch < ASCII; ++ch) {
		glyph_first[ch] = (uint16_t)n;
		if (ch > TEXT_MARK_VP && ch < ' ') continue;
		const uint8_t *g = ch == TEXT_MARK_VP ? vp_glyph : rom_chip_letter(ch);
		if (g) n += glyph_read(g, FONT_TOP, glyph_texels + n, &font_w[ch]);
		if (!g || ch == ' ') font_w[ch] = 4;
	}
	glyph_first[ASCII] = (uint16_t)n;
	font_texture();
}

void text_draw_cells(int x, int y, const char *s, SDL_Color c, SDL_Color shade) {
	SDL_Rect r[2][256];
	int n[2] = { 0, 0 };
	for (int ch; R.data && (ch = text_next(&s)) != 0; x += 8) {
		const uint8_t *g = ch == TEXT_MARK_VP ? vp_glyph : rom_chip_letter(ch);
		if (!g || ch == ' ') continue;
		for (int i = 0; i < 128; ++i) {
			int row = i / 8 - FONT_TOP, ci = (i & 1) ? g[i / 2] >> 4 : g[i / 2] & 15, k = ci == 1 ? 0 : 1;
			if (ci && row >= 0 && n[k] < 256) r[k][n[k]++] = (SDL_Rect){ x + i % 8, y + row, 1, 1 };
		}
		/* (a long line: what is gathered drawn, and on) */
		if (n[0] > 192 || n[1] > 192) {
			fill_rects(r[1], n[1], shade);
			fill_rects(r[0], n[0], c);
			n[0] = n[1] = 0;
		}
	}
	fill_rects(r[1], n[1], shade);
	fill_rects(r[0], n[0], c);
}

int text_width(const char *s) {
	int w = 0;
	for (int cell; (cell = next_cell(&s)) >= 0;) w += font_w[cell];
	return w;
}

/* ---- a line of text drawn whole ----
 * SDL's software renderer (the 3DS's, the headless captures') blits a
 * string glyph by glyph: each a 16x16 cell of the atlas for a glyph some
 * 6 wide, its colour and alpha applied to every texel, and scaled, a
 * surface made and freed for each glyph. An area's card took 8 to 10 ms
 * a frame of a New 3DS's drawing that way. A string drawn on two frames
 * running (or twice in one) is drawn once into a texture of its own, the
 * atlas's texels at their places and scale, and blitted whole with the
 * same colour and alpha: the same pixels, each blended once, as the
 * glyphs' texels never overlap (a glyph's advance is its texels' width).
 * One that changes each frame (a timer) stays glyph by glyph. One with a
 * letter the atlas has no cell for is drawn whole from the first. */
#define TEXT_LINES 24
#define LINE_CHARS 128
typedef struct { char s[LINE_CHARS]; int scale, w; uint64_t frame; SDL_Texture *tex; } Line;
static Line lines[TEXT_LINES], seen_lines[TEXT_LINES];   /* (drawn whole; and met once, waiting for a second draw) */

static Line *line_find(Line *set, const char *s, int scale) {
	for (int i = 0; i < TEXT_LINES; ++i)
		if (set[i].scale == scale && !strcmp(set[i].s, s)) return &set[i];
	return NULL;
}

static Line *line_oldest(Line *set) {
	Line *o = &set[0];
	for (int i = 1; i < TEXT_LINES; ++i)
		if (!set[i].scale || (o->scale && set[i].frame < o->frame)) o = &set[i];
	return o;
}

/* the string's texels into `px`, `w` pixels wide */
static void line_texels(const char *s, int scale, uint32_t *px, int w) {
	int x = 0;
	for (int cell; (cell = next_cell(&s)) >= 0; x += font_w[cell] * scale) {
		const uint16_t *t;
		for (int k = cell_texels(cell, &t); k-- > 0; ++t) {
			int tx = *t & 15, ty = *t >> 4 & 15;
			uint32_t v = font_texel(*t);
			for (int j = 0; j < scale; ++j)
				for (int i = 0; i < scale; ++i) {
					int qx = x + tx * scale + i;
					if (qx < w) px[(ty * scale + j) * w + qx] = v;
				}
		}
	}
}

/* the string's texture (its texels white and shade, as the atlas's), or
 * NULL where it is to be drawn glyph by glyph */
static SDL_Texture *line_tex(const char *s, int scale) {
	if (!font_tex || strlen(s) >= LINE_CHARS) return NULL;
	uint64_t now = P.frame;
	Line *l = line_find(lines, s, scale);
	if (l) { l->frame = now; return l->tex; }
	Line *met = line_find(seen_lines, s, scale);
	if ((!met || met->frame + 1 < now) && !text_wide(s)) {
		met = met ? met : line_oldest(seen_lines);
		snprintf(met->s, LINE_CHARS, "%s", s);
		met->scale = scale;
		met->frame = now;
		return NULL;
	}
	int w = text_width(s) * scale, h = 16 * scale;
	if (w <= 0) return NULL;
	uint32_t *px = calloc((size_t)w * (size_t)h, 4);
	if (!px) return NULL;
	line_texels(s, scale, px, w);
	SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormatFrom(px, w, h, 32, w * 4, SDL_PIXELFORMAT_ARGB8888);
	SDL_Texture *tex = surf ? SDL_CreateTextureFromSurface(P.renderer, surf) : NULL;
	if (surf) SDL_FreeSurface(surf);
	free(px);
	if (!tex) return NULL;
	SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
	l = line_oldest(lines);
	if (l->tex) SDL_DestroyTexture(l->tex);
	snprintf(l->s, LINE_CHARS, "%s", s);
	l->scale = scale;
	l->w = w;
	l->frame = now;
	l->tex = tex;
	return tex;
}

/* the atlas's texels times the text's colour, as SDL's blit modulates
 * and blends them */
static void raw_text(int x, int y, const char *s, SDL_Color c, int scale) {
	/* (the atlas's two tones, white and the shade 0x182040, times the
	 * colour; every texel drawn is opaque) */
	unsigned sa = c.a;
	if (!sa) return;
	unsigned tone[2][3] = { { c.r, c.g, c.b }, { 0x18 * c.r / 255u, 0x20 * c.g / 255u, 0x40 * c.b / 255u } };
	if (sa < 255)
		for (int k = 0; k < 2; ++k)
			for (int i = 0; i < 3; ++i) tone[k][i] = tone[k][i] * sa / 255;
	for (int cell; (cell = next_cell(&s)) >= 0; x += font_w[cell] * scale) {
		const uint16_t *at;
		for (int k = cell_texels(cell, &at); k-- > 0; ++at) {
			int tx = *at & 15, ty = *at >> 4 & 15;
			const unsigned *t = tone[*at >> 8];
			for (int j = 0; j < scale; ++j)
				for (int i = 0; i < scale; ++i) {
					int px = x + tx * scale + i, py = y + ty * scale + j;
					if (px < 0 || py < 0 || px >= gfx_raw.w || py >= gfx_raw.h) continue;
					uint32_t *d = gfx_raw.px + py * gfx_raw.stride + px;
					*d = sa == 255 ? t[0] << 24 | t[1] << 16 | t[2] << 8 | 255 : gfx_raw_blend(*d, t[0], t[1], t[2], sa);
				}
		}
	}
}

void text_draw_scaled(int x, int y, const char *s, SDL_Color c, int align, int scale) {
	if (align == TEXT_CENTER) x -= text_width(s) * scale / 2;
	else if (align == TEXT_RIGHT) x -= text_width(s) * scale;
	if (gfx_raw.px) { raw_text(x, y, s, c, scale); return; }
	gfx_colours_follow();
	c = lcd_canvas_colour(c);
	SDL_Texture *whole = line_tex(s, scale);
	if (whole) {
		SDL_SetTextureColorMod(whole, c.r, c.g, c.b);
		SDL_SetTextureAlphaMod(whole, c.a);
		SDL_Rect dst = { x, y, text_width(s) * scale, 16 * scale };
		SDL_RenderCopy(P.renderer, whole, NULL, &dst);
		return;
	}
	SDL_SetTextureColorMod(font_tex, c.r, c.g, c.b);
	SDL_SetTextureAlphaMod(font_tex, c.a);
	for (int cell; (cell = next_cell(&s)) >= 0; x += font_w[cell] * scale) {
		SDL_Rect src = atlas_cell(cell), dst = { x, y, 16 * scale, 16 * scale };
		if (cell < ASCII) SDL_RenderCopy(P.renderer, font_tex, &src, &dst);
	}
}

void text_draw(int x, int y, const char *s, SDL_Color c, int align) { text_draw_scaled(x, y, s, c, align, 1); }

void text_drawf(int x, int y, SDL_Color c, int align, const char *fmt, ...) {
	char buf[256];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof buf, fmt, ap);
	va_end(ap);
	text_draw(x, y, buf, c, align);
}

void gfx_text_forget(void) {
	for (int i = 0; i < TEXT_LINES; ++i)
		if (lines[i].tex) SDL_DestroyTexture(lines[i].tex);
	memset(lines, 0, sizeof lines);
	memset(seen_lines, 0, sizeof seen_lines);
	if (font_tex) {
		SDL_DestroyTexture(font_tex);
		font_texture();
	}
}

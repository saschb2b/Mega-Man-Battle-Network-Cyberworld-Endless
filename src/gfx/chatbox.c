/* BN6's chat box (chatbox.h). The frame is drawn here to the measure of the
 * game's own (captured in a chat); the glyphs and their widths are read from
 * the ROM (BN6_CHAT_FONT). */
#include "chatbox.h"

#include <string.h>

#include "bn6.h"
#include "gfx.h"
#include "platform.h"
#include "rom.h"
#include "wide_letter.h"

#define LINE rgba(0x08, 0x6B, 0xC6, 255)
#define BAND rgba(0x4A, 0xBD, 0xF7, 255)
#define PAGE rgba(0xF7, 0xFF, 0xF7, 255)

static void span(int x0, int x1, int y, SDL_Color c) {
	if (x1 >= x0) fill_rect(x0, y, x1 - x0 + 1, 1, c);
}

/* the box's rows alone: its line, band and page, the corners rounded */
static void rows(int x, int y, int w, int h) {
	int r = x + w - 1;
	/* by rows from the nearer edge: the line's, the band's and the page's
	 * insets from the sides (-1 none), which round the corners */
	for (int i = 0; i < h; ++i) {
		int e = i < h - 1 - i ? i : h - 1 - i;
		int line = e == 0 ? 2 : e == 1 ? 1 : 0;
		int band = e == 0 ? -1 : e == 1 ? 3 : e == 2 ? 2 : 1;
		int page = e < 3 ? -1 : e == 3 ? 4 : 3;
		span(x + line, r - line, y + i, LINE);
		if (band >= 0) span(x + band, r - band, y + i, BAND);
		if (page >= 0) span(x + page, r - page, y + i, PAGE);
	}
}

void chatbox_bubble(int x, int y, int w, int h) { rows(x, y, w, h); }

void chatbox_tail(int x, int y, bool left) {
	for (int i = 0; i < 4; ++i) {
		int page = 5 - 2 * i;
		if (left) {
			fill_rect(x + i, y - i, 1, 2 * i + 1, LINE);
			if (i) fill_rect(x + i + 1, y + 1 - i, 1, 2 * i - 1, PAGE);
		} else {
			fill_rect(x + i, y + i, 7 - 2 * i, 1, LINE);
			if (page > 0) fill_rect(x + i + 1, y + i, page, 1, PAGE);
		}
	}
}

void chatbox_frame(int x, int y, int w, int h) {
	int r = x + w - 1;
	rows(x, y, w, h);
	/* the tab: its left side slopes, its band runs into the box's, whose
	 * top-right corner it squares */
	span(r - 48, r - 2, y - 4, LINE);
	span(r - 49, r - 1, y - 3, LINE);
	span(r - 47, r - 3, y - 3, BAND);
	span(r - 50, r, y - 2, LINE);
	span(r - 48, r - 2, y - 2, BAND);
	span(r - 51, r, y - 1, LINE);
	span(r - 49, r - 46, y - 1, BAND);
	span(r - 3, r - 1, y - 1, BAND);
	span(r - 50, r - 47, y, BAND);
	for (int i = 0; i < 3; ++i) {
		span(r - 3, r - 1, y + i, BAND);
		span(r, r, y + i, LINE);
	}
}

/* ---- The chat font: 16x12 cells of 4 bits a pixel, 0x60 bytes a code,
 * rows of 8 bytes, the left pixel in the low nibble; its index 1 is the
 * text and 3 a light shade, the rest the page. The atlas is built at first
 * use, a cell for each byte of text as the battle font's. */

static SDL_Texture *font;
static unsigned font_gen;   /* (lcd_canvas_gen when it was made: its two colours corrected or not) */
static uint8_t widths[128];

/* (rows of 32 cells: a PSP's texture is at most 512 pixels wide) */
#define ATLAS_ROW 32
static SDL_Rect atlas_cell(int ch) { return (SDL_Rect){ ch % ATLAS_ROW * 16, ch / ATLAS_ROW * 12, 16, 12 }; }

static void build(void) {
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, 16 * ATLAS_ROW, 12 * 128 / ATLAS_ROW, 32, SDL_PIXELFORMAT_ARGB8888);
	if (!s) return;
	uint32_t *px = s->pixels;
	for (int ch = 1; ch < 128; ++ch) {
		int w;
		const uint8_t *g = rom_chat_letter(ch, &w);
		if (!g) continue;
		widths[ch] = (uint8_t)w;
		SDL_Rect at = atlas_cell(ch);
		for (int y = 0; y < 12; ++y)
			for (int x = 0; x < widths[ch]; ++x) {
				int v = x & 1 ? g[y * 8 + x / 2] >> 4 : g[y * 8 + x / 2] & 15;
				if (v == 1 || v == 3) px[(at.y + y) * 16 * ATLAS_ROW + at.x + x] = lcd_canvas_argb(v == 1 ? 0xFF423939u : 0xFFDEE7DEu);
			}
	}
	font = SDL_CreateTextureFromSurface(P.renderer, s);
	SDL_SetTextureBlendMode(font, SDL_BLENDMODE_BLEND);
	SDL_FreeSurface(s);
	font_gen = lcd_canvas_gen();
}

int chatbox_text_width(const char *s) {
	if (!font) build();
	int w = 0;
	for (int ch; (ch = text_next(&s)) != 0;) w += ch < 128 ? widths[ch] : WIDE_LETTER_W;
	return w;
}

/* a Japanese letter, its strokes and their shade as the box's own */
static void wide_draw(int x, int y, const WideLetter *l) {
	for (int row = 0; row < WIDE_LETTER_H; ++row)
		for (int i = 0; i < WIDE_LETTER_W; ++i) {
			bool ink = l->ink[row] >> i & 1;
			if (ink || l->shade[row] >> i & 1) fill_rect(x + i, y + row - WIDE_LETTER_UP, 1, 1, ink ? rgba(0x42, 0x39, 0x39, 255) : rgba(0xDE, 0xE7, 0xDE, 255));
		}
}

int chatbox_text(int x, int y, const char *s, int n) {
	if (font && font_gen != lcd_canvas_gen()) {
		SDL_DestroyTexture(font);
		font = NULL;
	}
	if (!font) build();
	int x0 = x;
	const bool thin = text_running(s);
	for (int ch; n != 0 && (ch = text_next(&s)) != 0; --n) {
		if (ch >= 128) {
			wide_draw(x, y, wide_letter(ch, thin));
			x += WIDE_LETTER_W;
			continue;
		}
		SDL_Rect src = atlas_cell(ch), dst = { x, y, 16, 12 };
		SDL_RenderCopy(P.renderer, font, &src, &dst);
		x += widths[ch];
	}
	return x - x0;
}

/* Input Prompts 1.5A by Kenney, CC0. Originals in third_party/kenney-input.
 * At 240x160 a direct reduction loses strokes. Keep the rounded key, round
 * button and handed shoulder silhouettes, grid-fit the inner marks, and
 * set letters in the PET's type. The smaller cut fits an information tag. */
#include "controls_glyph.h"

#include <stdint.h>
#include <string.h>

#include "gfx.h"
#include "minifont.h"
#include "padmap.h"
#include "pet_look.h"

enum {
	PLAIN, KEY, BUTTON, CROSS, CIRCLE, SQUARE, TRIANGLE, MENU, VIEW, PLUS, MINUS,
	ENTER, SPACE, TAB, BACKSPACE, LEFT_LIP, RIGHT_LIP
};

/* The same letter can be a key, a round face button or a shoulder. */
int controls_glyph(int style, const char *name) {
	static const struct { int style, glyph; const char *name; } symbols[] = {
		{ GLYPH_KEYBOARD, ENTER, "Return" }, { GLYPH_KEYBOARD, ENTER, "Enter" },
		{ GLYPH_KEYBOARD, SPACE, "Space" }, { GLYPH_KEYBOARD, TAB, "Tab" },
		{ GLYPH_KEYBOARD, BACKSPACE, "Backspace" }, { GLYPH_KEYBOARD, BACKSPACE, "Bksp" },
		{ PAD_STYLE_PLAYSTATION, CROSS, "Cross" }, { PAD_STYLE_PLAYSTATION, CIRCLE, "Circle" },
		{ PAD_STYLE_PLAYSTATION, SQUARE, "Square" }, { PAD_STYLE_PLAYSTATION, TRIANGLE, "Triangle" },
		{ PAD_STYLE_XBOX, MENU, "Start" }, { PAD_STYLE_XBOX, VIEW, "Back" },
		{ PAD_STYLE_NINTENDO, PLUS, "Plus" }, { PAD_STYLE_NINTENDO, MINUS, "Minus" },
	};
	if (!name || !*name) return PLAIN;
	for (size_t i = 0; i < sizeof symbols / sizeof symbols[0]; ++i)
		if (style == symbols[i].style && !strcmp(name, symbols[i].name)) return symbols[i].glyph;
	if (style == GLYPH_KEYBOARD) return !name[1] && strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789", name[0]) ? KEY : PLAIN;
	if (!name[1] && strchr("ABXY", name[0])) return BUTTON;
	if (!strcmp(name, "L") || !strcmp(name, "LB") || !strcmp(name, "L1")) return LEFT_LIP;
	if (!strcmp(name, "R") || !strcmp(name, "RB") || !strcmp(name, "R1")) return RIGHT_LIP;
	return PLAIN;
}

/* Each mask is one scanline, most significant visible bit at the left.
 * The dark rim gives a white button an edge even on a white page. */
static void mask(int x, int y, const uint16_t *rows, int w, int h, SDL_Color ink) {
	SDL_Rect spans[32];
	int n = 0;
	for (int r = 0; r < h; ++r) {
		int start = 0;
		for (int i = 0; i <= w; ++i) {
			if (i < w && (rows[r] & (1u << (w - 1 - i)))) continue;
			if (i > start) spans[n++] = (SDL_Rect){ x + start, y + r, i - start, 1 };
			start = i + 1;
		}
	}
	fill_rects(spans, n, ink);
}

static const uint16_t marks[][5] = {
	[CROSS] = { 17, 10, 4, 10, 17 },
	[CIRCLE] = { 14, 17, 17, 17, 14 },
	[SQUARE] = { 31, 17, 17, 17, 31 },
	[TRIANGLE] = { 4, 10, 10, 17, 31 },
	[MENU] = { 31, 0, 31, 0, 31 },
	[VIEW] = { 28, 20, 23, 5, 7 },
	[PLUS] = { 4, 4, 31, 4, 4 },
	[MINUS] = { 0, 0, 31, 0, 0 },
	[ENTER] = { 1, 9, 31, 8, 0 },
	[SPACE] = { 0, 0, 17, 31, 0 },
	[TAB] = { 4, 30, 0, 15, 2 },
	[BACKSPACE] = { 0, 8, 31, 8, 0 },
};

static const uint16_t *shape(int glyph, bool small) {
	static const uint16_t round[] = { 0x0f8, 0x1fc, 0x3fe, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x3fe, 0x1fc, 0x0f8 };
	static const uint16_t key[] = { 0x3fe, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x3fe };
	static const uint16_t enter[] = { 0x03e, 0x03f, 0x03f, 0x03f, 0x03f, 0x3ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x3fe };
	static const uint16_t left[] = { 0, 0x0ff, 0x1ff, 0x3ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x3fe, 0 };
	static const uint16_t right[] = { 0, 0x7f8, 0x7fc, 0x7fe, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x7ff, 0x3fe, 0 };
	static const uint16_t small_key[] = { 62, 127, 127, 127, 127, 127, 62 };
	static const uint16_t small_pad[] = { 28, 62, 127, 127, 127, 62, 28 };
	bool square = glyph == KEY || glyph >= ENTER;
	if (small) return square ? small_key : small_pad;
	if (glyph == LEFT_LIP) return left;
	if (glyph == RIGHT_LIP) return right;
	if (glyph == ENTER) return enter;
	return square ? key : round;
}

void controls_glyph_draw(int x, int y, int glyph, const char *name, bool small, bool lit) {
	const uint16_t *rows = shape(glyph, small);
	int n = small ? 7 : 11;
	SDL_Color ink = LOOK_NAVY_LO;
	if (!small) {
		if (lit) --y;
		mask(x, y, rows, n, n, ink);
		mask(x + 2, y, rows, n, n, ink);
		mask(x + 1, y + 1, rows, n, n, ink);
	}
	++x;
	mask(x, y, rows, n, n, lit ? LOOK_GOLD : LOOK_PAGE);
	x += (n - 5) / 2;
	y += (n - 5) / 2;
	if (glyph == KEY || glyph == BUTTON || glyph >= LEFT_LIP) {
		if (name[1] || small) minifont_draw(x + (5 - minifont_width(name, 1)) / 2, y, name, ink, 1);
		else look_title(x + 2 - look_title_width(name) / 2, y - 1, name, ink);
	} else {
		if (!small && glyph == ENTER) { x += 2; y += 2; }
		mask(x, y, marks[glyph], 5, 5, ink);
	}
}

#include "wide_letter.h"

#include <string.h>

#include "rom_text.h"

/* (more than a screen holds apart; the first is read again past them) */
#define KEPT 128
static struct { uint16_t ch; bool thin; WideLetter letter; } kept[KEPT];
static int used;

/* a glyph of either 8 x 16 font (1 the letter, 2 its shade): its cell's first row is always empty */
static void read_rows(WideLetter *l, const uint8_t *g) {
	for (int y = 0; y < WIDE_LETTER_H; ++y)
		for (int x = 0; x < 8; ++x) {
			uint8_t b = g[(y + 1) * 4 + x / 2];
			int v = x & 1 ? b >> 4 : b & 15;
			if (v == 1) l->ink[y] |= (uint16_t)(1u << x);
			else if (v == 2) l->shade[y] |= (uint16_t)(1u << x);
		}
}

const WideLetter *wide_letter(int ch, bool thin) {
	for (int i = 0; i < KEPT; ++i)
		if (kept[i].ch == ch && kept[i].thin == thin) return &kept[i].letter;
	int i = used++ % KEPT;
	WideLetter *l = &kept[i].letter;
	kept[i].ch = (uint16_t)ch;
	kept[i].thin = thin;
	memset(l, 0, sizeof *l);
	const uint8_t *g = thin ? NULL : rom_chip_letter(ch);
	if (!g) g = rom_menu_letter(ch);
	if (g) read_rows(l, g);
	return l;
}

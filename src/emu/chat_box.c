/* BN6's chat box found in a picture (chat_box.h). */
#include "chat_box.h"

#include "emu.h"

/* Its outline and the band in it, five bits a channel (gpSP keeps six of
 * green); the column its height is read at as it opens (rows 100 to 155
 * when it has); its tab, TAB rows over its right half; and how far in from
 * the picture's sides its corners reach */
enum { OUTLINE = 0x61A1, BAND = 0x7AE9, COLUMN = 60, HIGHEST = 96, TAB = 4, CORNER = 8 };

static int from = EMU_H, to = -1;            /* its first row and its last, none where they cross */
static uint8_t left[EMU_H], right[EMU_H];    /* ... and the first and last pixel of each */

static int five_bits(uint32_t c) { return (int)((c >> 3 & 0x1F) | (c >> 6 & 0x3E0) | (c >> 9 & 0x7C00)); }
static bool of_frame(uint32_t c) { return five_bits(c) == OUTLINE || five_bits(c) == BAND; }

/* The frame's first pixel from `x` on, the way `step` goes: the row above's
 * `hidden` where something hides it, the heart that waits for A */
static uint8_t end_of(const uint32_t *row, int x, int step, uint8_t hidden) {
	for (int k = 0; k < CORNER; ++k) if (of_frame(row[x + k * step])) return (uint8_t)(x + k * step);
	return hidden;
}

void chat_box_find(const uint32_t *v, bool open) {
	from = EMU_H;
	to = -1;
	for (int y = HIGHEST; open && y < EMU_H; ++y) {
		if (five_bits(v[y * EMU_W + COLUMN]) != OUTLINE) continue;
		if (from == EMU_H) from = y;
		to = y;
	}
	for (int y = from; y <= to; ++y) {
		left[y] = end_of(v + y * EMU_W, 0, 1, y > from ? left[y - 1] : 0);
		right[y] = end_of(v + y * EMU_W, EMU_W - 1, -1, y > from ? right[y - 1] : EMU_W - 1);
	}
}

bool chat_box_row(int y) { return y <= to && y >= from - TAB; }

bool chat_box_has(uint32_t c, int x, int y) {
	if (!chat_box_row(y)) return false;
	return y >= from ? x >= left[y] && x <= right[y] : x > EMU_W / 2 && of_frame(c);
}

void chat_box_keep(uint32_t *px, const uint32_t *v) {
	for (int y = from - TAB; y <= to; ++y) for (int x = 0; x < EMU_W; ++x) {
		int i = y * EMU_W + x;
		if (chat_box_has(v[i], x, y)) px[i] = v[i];
	}
}

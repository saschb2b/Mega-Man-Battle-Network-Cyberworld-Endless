/* Where the core's picture shows the world, and not text, a gauge or an
 * open box (area_parts.h), for what an area's game puts into the frame: its
 * embers (embers_draw.c) and its dark (blackout_draw.c). mGBA names a
 * pixel's layer in its top byte, and gpSP, the PSP's core, names none. What
 * BN6 draws in sprites goes by its place and its colours. */
#include <string.h>

#include "area_parts.h"
#include "chat_box.h"
#include "emu.h"

/* MegaMan's HP in the corner: its place, its frame's colour and its
 * panel's (picture_five_bits) */
enum { HP_X = 2, HP_W = 44, HP_H = 16, HP_FRAME = 0x7FDE, HP_PANEL = 0x3547 };
/* The layer's name in the one across from it */
enum { NAME_X = 144, NAME_Y = 144, NAME_WHITE = 0x7BFE, NAME_GREY = 0x2928 };
/* The blackout's gauge in the third, a bulb and five cells: its outline's
 * colour, and each row's first pixel and its last from GAUGE_Y on */
enum { GAUGE_Y = 2, GAUGE_ROWS = 22, GAUGE_INK = 0x0C63 };
static const uint8_t cells[GAUGE_ROWS][2] = {
	{ 181, 184 }, { 179, 186 }, { 177, 188 }, { 177, 188 }, { 176, 189 }, { 176, 189 }, { 175, 190 }, { 175, 190 },
	{ 175, 234 }, { 175, 234 }, { 176, 237 }, { 176, 237 }, { 177, 237 }, { 177, 237 }, { 179, 237 }, { 179, 237 },
	{ 179, 237 }, { 179, 237 }, { 179, 237 }, { 179, 237 }, { 180, 234 }, { 181, 234 },
};

static bool hp, gauge;   /* whether the picture has either: they go while a scene is on */

static bool is(const uint32_t *v, int x, int y, int colour) { return picture_five_bits(v[y * EMU_W + x]) == colour; }

void area_world_find(const uint32_t *tags, bool chat, bool fades) {
	chat_box_find(tags, chat);
	hp = fades || (is(tags, HP_X, 0, HP_FRAME) && is(tags, HP_X + HP_W - 1, HP_H - 1, HP_FRAME) && is(tags, HP_X + 2, 1, HP_PANEL));
	gauge = fades || (is(tags, 182, 2, GAUGE_INK) && is(tags, 210, 10, GAUGE_INK) && is(tags, 237, 16, GAUGE_INK) && is(tags, 210, 23, GAUGE_INK));
}

/* `over` 1 where [first, last] and [from, to) meet */
static void cover(uint8_t *over, int from, int to, int first, int last) {
	if (first < from) first = from;
	if (last >= to) last = to - 1;
	if (last >= first) memset(over + first - from, 1, (size_t)(last - first + 1));
}

void area_world_row(const uint32_t *tags, int y, int from, int to, uint8_t *over) {
	const uint32_t *row = tags + y * EMU_W;
	bool named = y >= NAME_Y, boxed = chat_box_row(y);
	for (int x = from; x < to; ++x) {
		unsigned of = row[x] >> 24;
		uint8_t text = (of & 0x08) && !(of >> 4 & 3);
		/* (the name loses its tag where a backdrop shines through under it) */
		if (named && x >= NAME_X && (!of || of == 0xFF)) text |= picture_five_bits(row[x]) == NAME_WHITE || picture_five_bits(row[x]) == NAME_GREY;
		if (boxed) text |= chat_box_has(row[x], x, y);
		over[x - from] = text;
	}
	if (hp && y < HP_H) cover(over, from, to, HP_X, HP_X + HP_W - 1);
	if (gauge && (unsigned)(y - GAUGE_Y) < GAUGE_ROWS) cover(over, from, to, cells[y - GAUGE_Y][0], cells[y - GAUGE_Y][1]);
}

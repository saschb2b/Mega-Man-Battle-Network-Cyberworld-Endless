/* Where the core's picture shows the world, and not text, a gauge or an
 * open box (area_parts.h), for what an area's game puts into the frame: its
 * embers (embers_draw.c) and its dark (blackout_draw.c). mGBA names a
 * pixel's layer in its top byte, but only some of the pixels of the layer's
 * name, and gpSP, the PSP's core, names none. So the name is read as BN6
 * wrote it, and what BN6 draws in sprites goes by its place and its
 * colours. */
#include <string.h>

#include "area_parts.h"
#include "bn6_map.h"
#include "chat_box.h"
#include "display.h"
#include "emu.h"

/* MegaMan's HP in the corner: its place, its frame's colour and its
 * panel's (picture_rgb555) */
enum { HP_X = 2, HP_W = 44, HP_H = 16, HP_FRAME = 0x7FDE, HP_PANEL = 0x3547 };
/* The layer's name in the one across from it: its tiles, TALL to a column,
 * and what BN6 wrote on them, a bit a pixel */
enum { WIDE = 12, TALL = 2, NAME_X = EMU_W - 8 * WIDE, NAME_Y = EMU_H - 8 * TALL };
static uint8_t name[8 * TALL][WIDE];
/* The blackout's gauge in the third, a bulb and five cells: its outline's
 * colour, and each row's first pixel and its last from GAUGE_Y on */
enum { GAUGE_Y = 2, GAUGE_ROWS = 22, GAUGE_INK = 0x0C63 };
static const uint8_t cells[GAUGE_ROWS][2] = {
	{ 181, 184 }, { 179, 186 }, { 177, 188 }, { 177, 188 }, { 176, 189 }, { 176, 189 }, { 175, 190 }, { 175, 190 },
	{ 175, 234 }, { 175, 234 }, { 176, 237 }, { 176, 237 }, { 177, 237 }, { 177, 237 }, { 179, 237 }, { 179, 237 },
	{ 179, 237 }, { 179, 237 }, { 179, 237 }, { 179, 237 }, { 180, 234 }, { 181, 234 },
};

static bool hp, gauge;   /* whether the picture has either: they go while a scene is on */

static bool is(int x, int y, int colour) { return picture_rgb555(emu_video_inks()[y * EMU_W + x]) == colour; }

/* (a film's take has neither the name nor the HP: display_film) */
void area_world_see(void) {
	memset(name, 0, sizeof name);
	if (display_film()) return;
	for (int i = 0; i < WIDE * TALL; ++i) {
		int col = i / TALL, row = i % TALL;
		if ((emu_read16(BN6_BG0_SCREEN + 2u * (uint32_t)(32 * (NAME_Y / 8 + row) + NAME_X / 8 + col)) & 0x3FF) != BN6_NAME_TILE + i) continue;
		for (int y = 0; y < 8; ++y) {
			uint32_t inks = emu_read32(BN6_NAME_TILES + 32u * (uint32_t)i + 4u * (uint32_t)y);
			for (int x = 0; x < 8; ++x) name[8 * row + y][col] |= (uint8_t)((inks >> 4 * x & 15 ? 1 : 0) << x);
		}
	}
}

void area_world_find(bool chat, bool fades) {
	chat_box_find(emu_video_inks(), chat);
	hp = !display_film() && (fades || (is(HP_X, 0, HP_FRAME) && is(HP_X + HP_W - 1, HP_H - 1, HP_FRAME) && is(HP_X + 2, 1, HP_PANEL)));
	gauge = fades || (is(182, 2, GAUGE_INK) && is(210, 10, GAUGE_INK) && is(237, 16, GAUGE_INK) && is(210, 23, GAUGE_INK));
}

/* `over` 1 where [first, last] and [from, to) meet */
static void cover(uint8_t *over, int from, int to, int first, int last) {
	if (first < from) first = from;
	if (last >= to) last = to - 1;
	if (last >= first) memset(over + first - from, 1, (size_t)(last - first + 1));
}

void area_world_row(int y, int from, int to, uint8_t *over) {
	const PictureInk *row = emu_video_inks() + y * EMU_W;
	bool named = y >= NAME_Y, boxed = chat_box_row(y);
	for (int x = from; x < to; ++x) {
		unsigned of = row[x] >> 24;
		uint8_t text = (of & 0x08) && !(of >> 4 & 3);
		if (named && x >= NAME_X) text |= name[y - NAME_Y][(x - NAME_X) / 8] >> ((x - NAME_X) & 7) & 1;
		if (boxed) text |= chat_box_has(row[x], x, y);
		over[x - from] = text;
	}
	if (hp && y < HP_H) cover(over, from, to, HP_X, HP_X + HP_W - 1);
	if (gauge && (unsigned)(y - GAUGE_Y) < GAUGE_ROWS) cover(over, from, to, cells[y - GAUGE_Y][0], cells[y - GAUGE_Y][1]);
}

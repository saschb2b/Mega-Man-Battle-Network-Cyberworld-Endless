/* Coffee and cream outside the windows. The return ring still
 * uses Lan's two scripts. A third cycles the rising steam
 * in BG3 bank zero. No per-frame writes or extra drawing on the host. */
#include "hp_tiles.h"

#include <string.h>
#include "bytes.h"
#include "emu.h"
#include "lz.h"
#include "xbackdrop.h"

enum { SIDE = 32, TILES = 32, PHASES = 8, RECORD = 0, LIST = 28, SCRIPT = 44,
	PALETTES = SCRIPT + 12 + 8 * PHASES + 8, SHEET = PALETTES + 4 + 32 * PHASES };
_Static_assert(SHEET + 8 + LZ_LITERAL_MAX(TILES * 32) + 12 + LZ_LITERAL_MAX(SIDE * SIDE * 2)
	<= FREE_CAFE_SKY_END - FREE_CAFE_SKY, "NetCafe backdrop past its room");

static void pixel(uint8_t *tile, int x, int y, int c) {
	int at = y * 4 + x / 2, shift = 4 * (x & 1);
	tile[at] = (uint8_t)((tile[at] & ~(15 << shift)) | c << shift);
}

/* From the rim down, the handle sits just behind the bowl. */
static int porcelain(int u, int v) {
	int rim = u*u + 8*v*v;
	int handle = (u - 10)*(u - 10) + (v - 4)*(v - 4);
	if (rim < 64) {
		if (v == 0 && u < -1) return 3;
		if (v == -1 && u >= 2 && u <= 5) return 5;
		return 4;
	}
	if (rim < 125) return 6;
	if (v > 8 && v < 12 && u >= -5 && u <= 5) return v == 11 ? 2 : 5;
	if (v >= 0 && u*u + v*v < 121) return (u + 2)*(u + 2) + v*v < 64 ? 6 : 5;
	if (u > 7 && handle >= 6 && handle <= 17) return v < 5 ? 6 : 5;
	if (u*u + 28*(v - 12)*(v - 12) < 169) return v == 13 ? 3 : 5;
	return 1;
}

/* Stagger the two curls. As the palette advances the lightest
 * point moves up a pixel at a time. */
static void cup(uint8_t tiles[][32]) {
	for (int y = 0; y < 32; ++y) {
		for (int x = 0; x < 32; ++x) {
			int u = x - 14, col = porcelain(u, y - 18);
			int bend = (y + (u > 0 ? 2 : 0)) % 8;
			int edge = (u > 0 ? 2 : -4) + (bend > 3);
			if (y >= 4 && y < 15 && (u == edge || u == edge + 1))
				col = 8 + ((15 - bend + u - edge) & 7);
			pixel(tiles[y / 8 * 4 + x / 8], x % 8, y % 8, col);
		}
	}
}

static void bean(uint8_t tiles[][32]) {
	for (int y = 0; y < 16; ++y) {
		for (int x = 0; x < 16; ++x) {
			int u = x + y - 15, v = x - y;
			int edge = u*u*2 + v*v;
			if (edge >= 112) continue;
			int seam = u + (v > 0 ? 1 : -1);
			int c = seam >= -1 && seam <= 1 ? 7 : v > 3 && u < -2 ? 2 : 3;
			pixel(tiles[y / 8 * 2 + x / 8], x % 8, y % 8, c);
		}
	}
}

static void morning(uint8_t tiles[TILES][32], uint16_t *map) {
	memset(tiles, 0x11, TILES * 32);
	cup(tiles);
	bean(tiles + 16);
	/* A scallop of foam every four tiles, continuous at the map seam. */
	for (int k = 0; k < 32; ++k) {
		int h = (k - 16) * (k - 16) / 50;
		pixel(tiles[20 + k / 8], k % 8, h, 2);
		pixel(tiles[20 + k / 8], k % 8, h + 1, 7);
	}
	for (int i = 0; i < 4; ++i) {
		for (int k = 1; k < 6; ++k) {
			pixel(tiles[24 + i], 3, k, 8 + i * 2);
			pixel(tiles[24 + i], k, 3, 8 + i * 2);
		}
	}
	for (int j = 0; j < SIDE; ++j) {
		for (int i = 0; i < SIDE; ++i) {
			int x = (i + 8 * (j / 8)) % 16, y = j % 8;
			/* BG3 numbers this sheet from 1. Tile 29 is plain latte. */
			int t = 29;
			if (x >= 1 && x < 5 && y < 4)
				t = y * 4 + x;
			if (x >= 11 && x < 13 && y >= 3 && y < 5)
				t = 17 + (y - 3) * 2 + x - 11;
			if (y == 7) t = 21 + i % 4;
			if ((y == 1 && x == 7) || (y == 5 && x == 15))
				t = 25 + (i / 8 + j / 8) % 4;
			map[j * SIDE + i] = (uint16_t)t;
		}
	}
}

static void steam(uint8_t *buf) {
	/* Latte, cinnamon and porcelain. */
	static const uint16_t base[] = { 0x531C, 0x531C, 0x573D, 0x46BA, 0x3638, 0x5F7E, 0x67BF, 0x5B5D };
	static const uint16_t pulse[] = { 0x531C, 0x573D, 0x5B5D, 0x5F7E, 0x6FDF, 0x5F7E, 0x5B5D, 0x573D };
	put32(buf + PALETTES, 32);
	put32(buf + SCRIPT + 4, 32);
	put16(buf + SCRIPT + 10, 0xFFFF);
	for (int k = 0; k < PHASES; ++k) {
		int at = PALETTES + 4 + k * 32;
		for (int j = 0; j < 8; ++j) {
			put16(buf + at + 2 * j, base[j]);
			put16(buf + at + 16 + 2 * j, pulse[(j + PHASES - k) % PHASES]);
		}
		put32(buf + SCRIPT + 12 + k * 8, FREE_CAFE_SKY + (uint32_t)at);
		put32(buf + SCRIPT + 16 + k * 8, 14);
	}
	put32(buf + SCRIPT + 12 + PHASES * 8, 1);
}

bool cafe_sky(int group, int number) {
	uint8_t tiles[TILES][32], buf[FREE_CAFE_SKY_END - FREE_CAFE_SKY] = { 0 };
	uint16_t map[SIDE * SIDE];
	morning(tiles, map);
	steam(buf);
	put32(buf + SHEET, TILES * 8);
	put32(buf + SHEET + 4, 8);
	size_t at = SHEET + 8 + lz_literal(tiles[0], sizeof tiles, buf + SHEET + 8);
	buf[at] = buf[at + 1] = SIDE;
	put32(buf + at + 4, 12);
	size_t end = at + 12 + lz_literal((const uint8_t *)map, sizeof map, buf + at + 12);
	put32(buf + RECORD, FREE_CAFE_SKY + SHEET);
	put32(buf + RECORD + 8, FREE_CAFE_SKY + (uint32_t)at);
	put32(buf + RECORD + 16, FREE_CAFE_SKY + PALETTES);
	put32(buf + LIST + 8, FREE_CAFE_SKY + SCRIPT);
	put32(buf + LIST + 12, 0xFFFFFFFFu);
	if (!xbackdrop_cafe(group, number, buf, buf + LIST, buf + SCRIPT)) return false;
	emu_write(FREE_CAFE_SKY, buf, end);
	return true;
}

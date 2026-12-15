#include "town_art.h"

#include <stdlib.h>
#include <string.h>

#include "bn6_map.h"
#include "bytes.h"
#include "emu.h"
#include "lz.h"
#include "mapslot.h"
#include "rom.h"
#include "run.h"
#include "xnavi.h"

#define BUS 0x08000000u

/* Snow on the materials of Central Town (docs/game/seasons/december.md).
 * A cold blue in the joints, near white on the unbroken banks. The road
 * stays darker than either pavement, its crossings picked out in white. */
static uint16_t ice(int r, int g, int b) { return (uint16_t)(r | g << 5 | b << 10); }

static void settle(uint8_t *pal) {
	static const uint8_t surface[][4] = {
		/* sky, kerbs, footpath, cobbles, road */
		{ 0, 11, 16, 24 }, { 2, 30, 31, 31 }, { 3, 21, 25, 30 }, { 4, 24, 27, 30 },
		{ 5, 26, 29, 31 }, { 6, 22, 26, 30 }, { 7, 15, 20, 26 }, { 8, 8, 11, 17 }, { 10, 14, 17, 23 },
		/* grass and the banks at the town's edge */
		{ 11, 31, 31, 31 }, { 12, 29, 31, 31 }, { 13, 27, 30, 31 }, { 14, 22, 27, 30 }, { 15, 12, 19, 24 },
		{ 35, 31, 31, 31 }, { 36, 29, 31, 31 }, { 37, 24, 28, 31 },
		/* plaza brick */
		{ 80, 31, 31, 31 }, { 81, 28, 30, 31 }, { 82, 24, 27, 31 }, { 83, 22, 24, 29 }, { 84, 17, 18, 24 },
		/* roof slopes, leaving their coloured eaves and walls */
		{ 28, 25, 30, 31 }, { 29, 29, 31, 31 }, { 77, 29, 30, 31 }, { 138, 30, 31, 31 },
		{ 139, 26, 29, 31 }, { 107, 28, 29, 31 }, { 129, 26, 29, 31 },
		/* the smaller flower beds by the houses and school */
		{ 38, 22, 25, 30 }, { 48, 30, 31, 31 }, { 97, 30, 31, 31 }, { 98, 26, 28, 31 }, { 99, 22, 25, 30 },
	};
	for (size_t i = 0; i < sizeof surface / sizeof *surface; ++i) {
		const uint8_t *s = surface[i];
		put16(pal + 2 * s[0], ice(s[1], s[2], s[3]));
	}
}

/* Keep bark and the deepest green under each branch. */
static uint16_t canopy(uint16_t c) {
	int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
	if (g <= b || g < 12 || g - r < 4) return c;
	if (g >= 28) return ice(31, 31, 31);
	if (g >= 23) return ice(26, 30, 31);
	if (g >= 18) return ice(19, 25, 30);
	return ice(4, 12, 14);
}

/* The flower bed belongs to the bird. Its petals are the warm ramp
 * in that sprite. Leave the bird's blues and the plinth alone. */
static uint16_t petals(uint16_t c) {
	int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
	if (r < 28 || b > 10) return c;
	return g >= 25 ? ice(31, 31, 31) : g >= 16 ? ice(28, 30, 31) : ice(23, 26, 30);
}

/* Snow builds up beside a kerb, feathering out into the road. Work on
 * just the ground tiles, before the game scrolls or flips any of them.
 * Crossings and lane markings (colour 2) stay clear. */
static void bank(uint8_t *tile) {
	unsigned kerb = 0;
	for (int i = 0; i < 64; ++i) kerb += tile[i] == 7 || tile[i] == 9;
	if (!kerb) return;
	for (int i = 0; i < 64; ++i) {
		if (tile[i] != 10) continue;
		int x = i & 7, y = i >> 3, near = 8;
		for (int j = 0; j < 64; ++j) {
			if (tile[j] != 7 && tile[j] != 9) continue;
			int d = abs(x - (j & 7)) + 2 * abs(y - (j >> 3));
			if (d < near) near = d;
		}
		int rim = 3 + ((x * x + 3 * y) % 4);
		if (near <= rim) tile[i] = near <= 2 ? 35 : near < rim ? 37 : 83;
	}
}

/* Central Town's first tile block is the ground. Keep its second block
 * (buildings) packed as it stands up to the palette, right after it. */
static bool ground(uint32_t desc, uint32_t at) {
	uint32_t set = rom_off(rom_u32(desc)), end = rom_off(rom_u32(desc + 4));
	if (end > ROM_SIZE || set > ROM_SIZE - 24 || set + 24 > end) return false;
	uint32_t first = rom_u32(set + 4), second = rom_u32(set + 16);
	if (first < 24 || second <= first || second >= end - set) return false;
	size_t n;
	uint8_t *raw = lz77_decompress(R.data + set + first, second - first, &n);
	if (!raw) return false;
	size_t keep = end - set - second, room = 24 + LZ_LITERAL_MAX(n) + keep;
	uint8_t *out = room <= FREE_TOWN_TILE_MAP_END - at ? malloc(room) : NULL;
	if (!out) { free(raw); return false; }
	for (size_t i = 0; i + 64 <= n; i += 64) bank(raw + i);
	memcpy(out, R.data + set, 24);
	size_t next = 24 + lz_literal(raw, n, out + 24);
	put32(out + 4, 24);
	put32(out + 16, (uint32_t)next);
	memcpy(out + next, R.data + set + second, keep);
	emu_write(at, out, next + keep);
	emu_write32(BUS + desc, at);
	free(raw);
	free(out);
	return true;
}

/* Retain the compressed sprite's size prefix and load-list slot. */
static bool object(int index, uint16_t (*colour)(uint16_t)) {
	uint32_t slot = rom_u32(R.layout->sprite_lists + 7 * 4) + (unsigned)index * 4;
	if (!rom_is_ptr(slot) || rom_off(slot) > ROM_SIZE - 4) return false;
	uint32_t sprite = rom_u32(rom_off(slot));
	if (run_season() == SEASON_DECEMBER) {
		uint32_t off = rom_off(sprite & 0x7FFFFFFFu);
		if (!(sprite & 0x80000000u) || off >= ROM_SIZE) return false;
		size_t n;
		uint8_t *raw = lz77_decompress(R.data + off, ROM_SIZE - off, &n);
		if (!raw || n < 12 || n > MAPSLOT_SPRITE_BYTES) { free(raw); return false; }
		xnavi_tint(raw + 8, (uint32_t)n - 8, colour);
		uint8_t *out = malloc(LZ_LITERAL_MAX(n));
		uint32_t at = out ? mapslot_alloc(out, (int)lz_literal(raw, n, out)) : 0;
		free(out);
		free(raw);
		if (!at) return false;
		sprite = at | 0x80000000u;
	}
	emu_write32(slot, sprite);
	return true;
}

static bool winter(uint32_t desc, uint32_t at) {
	uint32_t palette = rom_u32(desc + 4);
	if (run_season() == SEASON_DECEMBER) {
		uint8_t block[4 + 512];
		if (!rom_is_ptr(palette) || rom_off(palette) > ROM_SIZE - sizeof block || rom_u32(rom_off(palette)) != 512) return false;
		memcpy(block, R.data + rom_off(palette), sizeof block);
		settle(block + 4);
		palette = mapslot_alloc(block, sizeof block);
		if (!palette || !ground(desc, at)) return false;
	} else emu_write32(BUS + desc, rom_u32(desc));
	emu_write32(BUS + desc + 4, palette);
	return object(BN6_TOWN_TREE, canopy) && object(BN6_TOWN_BIRD, petals);
}

bool town_art(const TownInfo *town, uint32_t desc, const uint16_t *tiles) {
	size_t cells = (size_t)town->tw * town->th, raw = cells * 4;
	size_t room = 12 + LZ_LITERAL_MAX(raw);
	if (room > FREE_TOWN_TILE_MAP_END - FREE_TOWN_TILE_MAP) return false;
	uint8_t *out = malloc(room);
	if (!out) return false;
	out[0] = (uint8_t)town->tw; out[1] = (uint8_t)town->th; out[2] = out[3] = 0;
	put32(out + 4, 12);
	put32(out + 8, (uint32_t)(12 + cells * 2));
	size_t n = 12 + lz_literal((const uint8_t *)tiles, raw, out + 12);
	emu_write(FREE_TOWN_TILE_MAP, out, n);
	free(out);
	emu_write32(BUS + desc + 8, FREE_TOWN_TILE_MAP);
	return town->group != 1 || town->number != 0 || winter(desc, FREE_TOWN_TILE_MAP + (uint32_t)n);
}

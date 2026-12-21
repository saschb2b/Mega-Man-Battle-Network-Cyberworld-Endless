/* The Endless Net and NetCafe seen through their rings in Lan's HP.
 * Replace the moving ink in each opening. Leave the metal rims and
 * the active floor cells in place. docs/rom/net-maps.md. */
#include "hp_tiles.h"

#include <math.h>
#include <string.h>

#include "bn6.h"
#include "bn6_map.h"
#include "bn6_panels.h"
#include "bytes.h"
#include "emu.h"
#include "lanhp.h"

/* The garden packs its static colours from bank 1 upward. The two
 * original colour cycles still own 11 and 12. */
enum { CAFE_BANK = 9, LINK_BANK = 10, DEEP = 8, EDGE = 9, WAVE = 10, STEPS = HP_LINK_STEPS };
#define INK(r, g, b) ((r) | ((g) << 5) | ((b) << 10))
#define NIGHT INK(1, 1, 6)
#define ROAST INK(9, 3, 2)

static void lights(uint8_t *out, unsigned phase, bool cafe) {
	static const uint16_t wave[STEPS] = {
		INK(20, 31, 31), INK(2, 24, 31), INK(3, 11, 31),
		INK(5, 4, 22), INK(10, 4, 24), INK(18, 11, 31)
	};
	static const uint16_t crema[STEPS] = {
		INK(31, 30, 24), INK(31, 24, 15), INK(25, 13, 6),
		INK(16, 6, 3), INK(12, 4, 2), INK(23, 10, 4)
	};
	const uint16_t *ink = cafe ? crema : wave;
	for (int i = 0; i < STEPS; ++i) put16(out + i * 2, ink[(i + phase) % STEPS]);
}

/* The colour buffer belongs to the field only while the HP is up.
 * A menu or another map loading into the same slot has no such ink. */
void lanhp_link_frame(void) {
	uint32_t bank = BN6_BG_PALETTE + LINK_BANK * 32;
	if (emu_read16(bank + DEEP * 2) != NIGHT) return;
	uint8_t cycle[STEPS * 2];
	unsigned frame = emu_read16(BN6_FRAME_COUNT);
	lights(cycle, frame / 8, false);
	emu_write(bank + WAVE * 2, cycle, sizeof cycle);
	bank = BN6_BG_PALETTE + CAFE_BANK * 32;
	if (lanhp_cafe_number() < 0 || emu_read16(bank + DEEP * 2) != ROAST) return;
	lights(cycle, frame / 12, true);
	emu_write(bank + WAVE * 2, cycle, sizeof cycle);
}

/* In the plane of the opening two arms of light wind into a dark well.
 * The turns get tighter toward the centre. The colours advance along
 * the arms toward the centre once every 48 game frames. */
int hp_link_ink(double dx, double dy, bool compact) {
	dy *= 1.8;
	double r = sqrt(dx * dx + dy * dy);
	if (r > 20.0) return 7;
	if (r > 18.2) return EDGE;
	if (r < 3.6) return DEEP;
	double turn = 1.0 + atan2(dy, dx) / 3.14159265;
	double depth = sqrt(r) * (compact ? 1.06 : 1.52) + turn;
	if (depth - floor(depth) > 0.54) return DEEP;
	return WAVE + (int)(r * 0.44 + turn * 3) % STEPS;
}

/* A single ribbon of cream in a pool of coffee. The fixed outer
 * meniscus keeps the moving colours away from the silver rim. */
static int latte(double dx, double dy) {
	dy *= 1.8;
	double r = sqrt(dx * dx + dy * dy);
	if (r > 20.0) return 7;
	if (r > 18.0) return DEEP;
	if (r > 16.8 || r < 2.0) return EDGE;
	double turn = 0.5 + atan2(dy, dx) / 6.28318531;
	return WAVE + (int)(STEPS * (turn + r / 12.0)) % STEPS;
}

/* Only the core tiles need private copies. Preserve their flip bits
 * and address the new pixels in the final, displayed orientation. */
static bool link_tile(HpTiles *art, uint16_t *entry, int x, int y, bool cafe) {
	uint16_t e = *entry;
	if ((e >> 12) != (cafe ? BN6_HP_BLUE_BANK : BN6_HP_EXIT_BANK)) return true;
	uint8_t copy[32];
	memcpy(copy, art->tiles[e & 1023], sizeof copy);
	bool changed = false;
	for (int i = 0; i < 64; ++i) {
		int shift = (i & 1) * 4;
		int ink = (copy[i / 2] >> shift) & 15;
		if (ink < BN6_HP_EXIT_FIRST || ink >= BN6_HP_EXIT_FIRST + BN6_HP_EXIT_COLOURS) continue;
		int u = (i % 8) ^ ((e & 0x400) ? 7 : 0);
		int v = (i / 8) ^ ((e & 0x800) ? 7 : 0);
		double dx = x + u + 0.5, dy = y + v + 2.5;
		int colour = cafe ? latte(dx, dy) : hp_link_ink(dx, dy, false);
		copy[i / 2] = (uint8_t)((copy[i / 2] & ~(15 << shift)) | colour << shift);
		changed = true;
	}
	if (!changed) return true;
	if (art->count >= HP_TILES) return false;
	memcpy(art->tiles[art->count], copy, sizeof copy);
	*entry = (uint16_t)((cafe ? CAFE_BANK : LINK_BANK) << 12 | (e & 0xC00) | art->count++);
	return true;
}

void hp_link_colours(uint8_t *pal, unsigned phase) {
	put16(pal + DEEP * 2, NIGHT);
	put16(pal + EDGE * 2, INK(6, 30, 31));
	lights(pal + WAVE * 2, phase, false);
}

static bool core(HpTiles *art, int u, int v, bool cafe) {
	for (int y = -24; y < 24; y += 8)
		for (int x = -40; x < 40; x += 8) {
			int k = (HP_TH / 2 + (v + y) / 8) * HP_TW + HP_TW / 2 + (u + x) / 8;
			if (!link_tile(art, &art->map[1][k], x, y, cafe)) return false;
		}
	return true;
}

bool hp_link_build(HpTiles *art, int u, int v) {
	if (art->banks > LINK_BANK) return false;
	uint8_t *pal = art->pal[LINK_BANK];
	memcpy(pal, art->pal[BN6_HP_EXIT_BANK], 32);
	hp_link_colours(pal, 0);
	return core(art, u, v, false);
}

bool hp_cafe_link_build(HpTiles *art) {
	if (art->banks > CAFE_BANK) return false;
	uint8_t *pal = art->pal[CAFE_BANK];
	memcpy(pal, art->pal[BN6_HP_BLUE_BANK], 32);
	put16(pal + DEEP * 2, ROAST);
	put16(pal + EDGE * 2, INK(31, 20, 10));
	lights(pal + WAVE * 2, 0, true);
	art->banks = CAFE_BANK + 1;
	return core(art, HP_CAFE_X + HP_CAFE_Y, (HP_CAFE_Y - HP_CAFE_X) / 2, true);
}

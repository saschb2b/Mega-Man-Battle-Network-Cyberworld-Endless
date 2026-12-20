/* The Endless Net seen through the ring in Lan's HP. Only the exit's
 * moving ink is replaced. Both the metal rim and the active floor cells
 * stay where the player's map put them. docs/rom/net-maps.md. */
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
enum { LINK_BANK = 10, DEEP = 8, EDGE = 9, WAVE = 10, STEPS = HP_LINK_STEPS };
#define INK(r, g, b) ((r) | ((g) << 5) | ((b) << 10))
#define NIGHT INK(1, 1, 6)

static void lights(uint8_t *out, unsigned phase) {
	static const uint16_t wave[STEPS] = {
		INK(20, 31, 31), INK(2, 24, 31), INK(3, 11, 31),
		INK(5, 4, 22), INK(10, 4, 24), INK(18, 11, 31)
	};
	for (int i = 0; i < STEPS; ++i) put16(out + i * 2, wave[(i + phase) % STEPS]);
}

/* The colour buffer belongs to the field only while the HP is up.
 * A menu or another map loading into the same slot has no such ink. */
void lanhp_link_frame(void) {
	uint32_t bank = BN6_BG_PALETTE + LINK_BANK * 32;
	if (emu_read16(bank + DEEP * 2) != NIGHT) return;
	uint8_t cycle[STEPS * 2];
	lights(cycle, emu_read16(BN6_FRAME_COUNT) / 8);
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

/* Only the core tiles need private copies. Preserve their flip bits
 * and address the new pixels in the final, displayed orientation. */
static bool link_tile(HpTiles *art, uint16_t *entry, int x, int y) {
	uint16_t e = *entry;
	if ((e >> 12) != BN6_HP_EXIT_BANK) return true;
	uint8_t copy[32];
	memcpy(copy, art->tiles[e & 1023], sizeof copy);
	bool changed = false;
	for (int i = 0; i < 64; ++i) {
		int shift = (i & 1) * 4;
		int ink = (copy[i / 2] >> shift) & 15;
		if (ink < BN6_HP_EXIT_FIRST || ink >= BN6_HP_EXIT_FIRST + BN6_HP_EXIT_COLOURS) continue;
		int u = (i % 8) ^ ((e & 0x400) ? 7 : 0);
		int v = (i / 8) ^ ((e & 0x800) ? 7 : 0);
		int colour = hp_link_ink(x + u + 0.5, y + v + 2.5, false);
		copy[i / 2] = (uint8_t)((copy[i / 2] & ~(15 << shift)) | colour << shift);
		changed = true;
	}
	if (!changed) return true;
	if (art->count >= HP_TILES) return false;
	memcpy(art->tiles[art->count], copy, sizeof copy);
	*entry = (uint16_t)(LINK_BANK << 12 | (e & 0xC00) | art->count++);
	return true;
}

void hp_link_colours(uint8_t *pal, unsigned phase) {
	put16(pal + DEEP * 2, NIGHT);
	put16(pal + EDGE * 2, INK(6, 30, 31));
	lights(pal + WAVE * 2, phase);
}

bool hp_link_build(HpTiles *art, int u, int v) {
	if (art->banks > LINK_BANK) return false;
	uint8_t *pal = art->pal[LINK_BANK];
	memcpy(pal, art->pal[BN6_HP_EXIT_BANK], 32);
	hp_link_colours(pal, 0);
	for (int y = -24; y < 24; y += 8)
		for (int x = -40; x < 40; x += 8) {
			int k = (HP_TH / 2 + (v + y) / 8) * HP_TW + HP_TW / 2 + (u + x) / 8;
			if (!link_tile(art, &art->map[1][k], x, y)) return false;
		}
	return true;
}

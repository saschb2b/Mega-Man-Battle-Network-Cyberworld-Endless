/* arena_bn4.h. Only the carried loadout is supplied. BN6 deals, builds
 * the hand, compiles the board, exchanges the picks and runs the chip. */
#include "arena_bn4.h"

#include <string.h>

#include <mgba/core/core.h>

#include "bn6.h"
#include "bn6_navicust.h"
#include "chip_entry.h"
#include "chips.h"
#include "data.h"
#include "xnavi_recipe.h"
#include "xnavi_sprites.h"

void arena_bn4_loadout(OnlineLoadout *l, int which) {
	*l = (OnlineLoadout){ .hp = 1700, .base_hp = 1700, .max_hp = 1700, .mega_limit = 5, .giga_limit = 1,
		.regular = 0xFF, .tag = { 0xFF, 0xFF } };
	/* Ordinary chips in * so the test can take five at a time. */
	unsigned n = 0;
	for (int id = 1; id <= 200 && n < BN6_FOLDER_ENTRIES; ++id) {
		const uint8_t *record = chips_record(id);
		if (record && memchr(record + BN6_CHIP_CODES, CHIP_CODE_STAR, 4))
			l->folder[n++] = chip_entry((unsigned)id, CHIP_CODE_STAR);
	}
	if (which == 1) {
		/* Attack+1 centred on the command line gives a real Buster bug.
		 * Without a Giga chip, seed 71 deals the second slot first. */
		l->board[0] = 4 * 35;
		l->board[BN6_NCP_PLACED_COLUMN] = l->board[BN6_NCP_PLACED_ROW] = 3;
		l->grid[24] = 1;
		l->attack = 1;
		l->folder[1] = chip_entry(XREG_BUGCHAIN, CHIP_CODE_STAR);
	} else {
		/* Seed 71 deals these three in order after the first ten. */
		l->folder[0] = chip_entry(528, CHIP_CODE_STAR);   /* DrkLine */
		l->folder[4] = chip_entry(XREG_BUGCHAIN, CHIP_CODE_STAR);
		l->folder[29] = chip_entry(which == 2 ? 301 : 306, 'F' - 'A');
	}
}

static void core_reading(FILE *f, struct mCore *c, unsigned side) {
	unsigned hand = c->rawRead16(c, BN6_BATTLE_HAND + BN6_HAND_CHIPS, -1);
	fprintf(f, "arenahand%u %u\n", side, hand);
	fprintf(f, "arenabugs%u", side);
	for (uint32_t i = 0; i < 2; ++i) {
		uint32_t navi = BN6_BATTLE_NAVI + i * BN6_BATTLE_NAVI_SIZE;
		fprintf(f, " %u/%u", c->rawRead8(c, navi + BN6_NS_BUSTER_BUG, -1), c->rawRead8(c, navi + BN6_NS_BUSTER_LEVEL, -1));
	}
	fputc('\n', f);
	unsigned seat = c->rawRead8(c, XN_BN4_HELD + XN_BN4_HELD_CHIP, -1);
	uint32_t entry = seat < XN_BN4_SEATS ? xvirus_list_entry(BN6_SPRITES_NAVIS, XNAVI_SPRITE_BN4 + seat) : 0;
	if (entry && c->rawRead32(c, entry, -1) == XN_BN4_CHIP_SPRITE) fprintf(f, "arenanavi%u %u\n", side, seat);
}

void arena_bn4_describe(FILE *f, const Arena *arena) {
	if (!arena) return;
	if (arena_stage(arena) == ARENA_OVER) fprintf(f, "arenaresult %u\n", arena_result(arena));
	if (arena_stage(arena) != ARENA_BATTLE) return;
	for (unsigned side = 0; side < 2; ++side) core_reading(f, arena_core(arena, side), side);
	struct mCore *c = arena_core(arena, 0);
	fprintf(f, "arenaphase %u\narenagauge %u\n", arena_phase(arena, 0), c->rawRead16(c, BN6_CUSTOM_GAUGE, -1));
	if (arena_phase(arena, 0) != BN6_PHASE_CUSTOM) return;
	fprintf(f, "arenamode %u\narenapicks %u\n", c->rawRead8(c, BN6_CUSTOM_MODE, -1), c->rawRead8(c, BN6_CUSTOM_PICKED, -1));
	fprintf(f, "arenadeck");
	for (uint32_t i = 0; i < 5; ++i) {
		uint16_t e = (uint16_t)c->rawRead16(c, BN6_BATTLE_DECK + 2 * i, -1);
		fprintf(f, " %u/%u", chip_entry_id(e), chip_entry_code(e));
	}
	fputc('\n', f);
}

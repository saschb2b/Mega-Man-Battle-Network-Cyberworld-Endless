/* Red Data is installed after the layer has placed all its special
 * finds. It occupies the original crystal's slot, even in a full room. */
#include "layer_objs.h"

#include <stdio.h>

#include "bn6_map.h"
#include "chip_pool.h"
#include "claims.h"
#include "data.h"
#include "debug.h"
#include "emu.h"
#include "game.h"
#include "loot.h"
#include "rom.h"
#include "run.h"

/* Four- or five-star Standards and Megas. Tier 4 includes Gigas. */
#define RED_CHIP_TIER 3

/* Roll the coin before the chip. Different catalogues, or the All *
 * helper, must never change which data are trapped. */
RedData loot_red_data(void) {
	RedData red = { .slot = -1 };
	if (run.depth < 2 || run.side_kind != LAYER_NORMAL || is_boss_depth(run.depth) || layer.dark) return red;
	uint32_t saved = rng_state();
	rng_seed(run.layer_seed ^ 0x5245444Du);
	if (rng_range(0, 2) == 0) {
		red.trapped = rng_range(0, 1) != 0;
		int id = loot_pool_pick(RED_CHIP_TIER);
		if (id > 0 && chip_pool_tier(id) == RED_CHIP_TIER) {
			ChipInfo ci;
			chip_info(id, &ci);
			if (ci.ncodes) {
				red.chip = id;
				red.code = loot_folder_code(id, true);
				if (!red.code) red.code = ci.codes[rng_range(0, ci.ncodes - 1)];
			}
		}
	}
	rng_restore(saved);
	return red;
}

/* A generated map never uses the gold bank. Turn the cyan ramp red
 * there, keeping the outline, white glint and transparent index. Read
 * from the player's ROM and change only the running core's bank. */
static void crystal_palette(bool red) {
	uint32_t gold = BN6_MD_PALETTES + 32 * BN6_MD_GOLD_BANK;
	const uint8_t *original = R.data + rom_off(gold);
	if (!red) {
		emu_write(gold, original, 32);
		return;
	}
	uint8_t bank[32];
	for (unsigned i = 0; i < 16; ++i) {
		uint16_t c = rom_u16(rom_off(BN6_MD_PALETTES) + i * 2);
		int r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
		if (g > r && b > r) c = (uint16_t)(g | r << 5 | (r + (b - r) / 5) << 10);
		bank[i * 2] = (uint8_t)c;
		bank[i * 2 + 1] = (uint8_t)(c >> 8);
	}
	emu_write(gold, bank, sizeof bank);
}

void red_data_consider(RedData *red, const NetObj *o, int slot, bool chip) {
	if (!red->chip || red->replaces_chip || o->param || o->prize) return;
	if (chip || red->slot < 0) {
		red->slot = slot;
		red->replaces_chip = chip;
	}
}

void layer_red_data(LayerObjs *out, MysteryData *md, NpcList *npcs, const int *slots) {
	out->red_trap_flag = 0;
	RedData red = loot_red_data();
	for (int i = 0; i < out->nmd; ++i)
		if (out->md_colour[i] == MYSTERY_GREEN)
			red_data_consider(&red, &layer.obj[out->md_obj[i]], i, md[i].content[0] == 1);
	int k = red.slot;
	bool here = k >= 0 && out->nchoices < LAYER_MAX_CHOICES;
	claims_begin("Red Data");
	crystal_palette(here);
	claims_end();
	if (!here) return;
	int code = red.code == '*' ? 26 : red.code - 'A';
	int trap = layer_heard_flag(out, CHOICE_RED_TRAP);
	uint32_t archive = red_data_words(red.chip, code, MAPSLOT_MD_FLAG + k, trap, red.trapped);
	uint32_t script = archive ? npc_red_mystery(&md[k], k, archive) : 0;
	if (!script) return;
	npcs->script[slots[k]] = script;
	md[k].type = out->md_colour[k] = MYSTERY_RED;
	md[k].content[0] = 1;
	md[k].content[3] = (uint8_t)code;
	md[k].content[4] = (uint8_t)red.chip;
	md[k].content[5] = (uint8_t)(red.chip >> 8);
	out->md_find[k] = 1u << 16 | (unsigned)red.chip;
	out->red_trap_flag = trap;
	if (emu_debug_on()) fprintf(stderr, "red data: %d %c at %d %d, %s\n", red.chip, red.code, md[k].x, md[k].y, red.trapped ? "viruses" : "chip");
}

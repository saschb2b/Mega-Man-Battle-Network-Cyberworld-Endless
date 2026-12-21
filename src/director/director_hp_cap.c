/* HPMemory at BN6's soft cap (issues 934 and 967;
 * docs/game/progression/structure.md, Max HP). While MegaMan's MaxBaseHP,
 * the count HPMemory goes into, is at BN6's cap of 1000 or past it, no
 * HPMemory is offered for nothing:
 * - the Net Dealer's HPMemory row is out of stock: BN6's list leaves an
 *   entry with no stock out, so the row is not shown, and no zenny is
 *   taken for it. Below the cap its stock is put back. The stock the row
 *   had before the cap hid it is kept in the entry's spare byte (0 in
 *   BN6's entries), so a row bought is never given back;
 * - LAYER_HP_CAPPED_FLAG is set, which a Guardian Data's script reads to
 *   skip the HPMemory (reward_words.c);
 * - a rich Mystery Data that holds an HPMemory holds its stand-in, a chip
 *   three tiers up (LayerObjs.md_rich), in its content in the ROM copy,
 *   and the HPMemory again below the cap (a DarkChip's price takes max HP
 *   back under it).
 * The vow's pay at home is turned into zenny as the visit begins
 * (director_jobs.c). And the shops the layers and home write kept whole
 * for BN6's screen (shop_keep_in_step, issue #929). Run each frame of the
 * director, before the keys of the frame. */
#include "director.h"

#include "bn6.h"
#include "bn6_shop.h"
#include "director_jobs.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "layer_objs.h"
#include "mapslot.h"
#include "run.h"
#include "scripts.h"
#include "shop.h"

/* the entry's spare byte: the stock the row had before the cap hid it; 0 shown */
#define DEALER_ROW_HELD 5

static void dealer_row(bool capped) {
	/* (the Net Dealer's is the first of BN6_SHOP_DESCS: its stock's offset and its entries, as BN6_SHOP_DESC names them) */
	uint32_t desc = emu_read32(BN6_SHOP_DESC);
	if (desc != BN6_SHOP_DESCS) return;
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END) return;
	uint32_t at = data + emu_read32(desc + 8);
	int slots = (int)emu_read32(desc + 12);
	for (int i = 0; i < slots; ++i) {
		uint32_t e = at + 8u * (uint32_t)i;
		if (emu_read8(e) != BN6_SHOP_KIND_ITEM || emu_read16(e + 2) != SCRIPTS_HP_MEMORY) continue;
		uint8_t stock = emu_read8(e + 1), held = emu_read8(e + DEALER_ROW_HELD);
		if (capped && !held && stock) {
			emu_write8(e + DEALER_ROW_HELD, stock);
			emu_write8(e + 1, 0);
		} else if (!capped && held) {
			emu_write8(e + 1, held);
			emu_write8(e + DEALER_ROW_HELD, 0);
		} else return;
		emu_write8(BN6_SHOP_REDRAW, 1);   /* the list made again from its entries, next frame */
		return;
	}
}

/* Mystery Data k's content, its eight copies, made `c` where it is not */
static void md_hold(int k, const uint8_t c[8]) {
	uint32_t at = mapslot_md_content(k);
	if (!at) return;
	for (int b = 0; b < 8; ++b)
		if (emu_read8(at + (uint32_t)b) != c[b]) {
			for (uint32_t copy = 0; copy < 8; ++copy) emu_write(at + copy * 8, c, 8);
			D.objs.md_find[k] = (uint32_t)c[0] << 16 | (uint32_t)(c[4] | c[5] << 8);
			return;
		}
}

/* the layer's rich Mystery Data: an HPMemory's stand-in at the cap, the
 * HPMemory below it (those not yet taken) */
static void rich_data(bool capped) {
	static const uint8_t hp[8] = { 4, 0x20, 0xFF, 0xFF, SCRIPTS_HP_MEMORY, 0, 0, 0 };
	if (D.town) return;
	for (int k = 0; k < D.objs.nmd && k < 16; ++k)
		if (D.objs.md_rich[k][0] && !flag_get(MAPSLOT_MD_FLAG + k)) md_hold(k, capped ? D.objs.md_rich[k] : hp);
}

void director_hp_cap_frame(void) {
	if (!emu_ready()) return;
	bool capped = emu_read16(BN6_NAVI_BASE_MAX_HP) >= BN6_HP_MEMORY_LIMIT;
	if (capped) flag_set(LAYER_HP_CAPPED_FLAG);
	else flag_clear(LAYER_HP_CAPPED_FLAG);
	rich_data(capped);
	dealer_row(capped);
	/* (and the shops' entries as the ROM copy holds them, a few times a
	 * second: a shop opens 24 frames after its keeper's last box; open, its
	 * list made again: issue #929) */
	static unsigned tick;
	bool open = emu_read8(emu_read32(BN6_TOOLKIT)) == BN6_MODE_SHOP;
	if (open) shop_heal_frame();
	if ((open || !(++tick % 8)) && shop_keep_in_step() && open) emu_write8(BN6_SHOP_REDRAW, 1);
}

/* A vow's HPMemory at a visit begun at BN6's cap: their price at the act's
 * Net Dealer in zenny (shop.c's, threat 3's half again among it), which
 * buys the NaviCust's HP+ the cap leaves (issue 967) */
void director_hp_cap_pay(Job *j) {
	if (!D.home_hp_capped || j->pay_kind != PAY_HPMEMORY) return;
	int zenny = j->pay * shop_hp_memory_price(run.depth) * 100;
	j->pay_kind = PAY_ZENNY;
	j->pay = (uint16_t)(zenny > 60000 ? 60000 : zenny);
}

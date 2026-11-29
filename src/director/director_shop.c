/* The Net Dealer's HPMemory row at BN6's soft cap (issue 934;
 * docs/game/progression/structure.md, Max HP). While MegaMan's MaxBaseHP,
 * the count HPMemory goes into, is at BN6's cap of 1000 or past it, the row
 * is out of stock: BN6's list leaves an entry with no stock out, so the row
 * is not shown, and no zenny is taken for it. Below the cap its stock is put
 * back. The stock the row had before the cap hid it is kept in the entry's
 * spare byte (0 in BN6's entries), so a row bought is never given back.
 * Run each frame of the director, before the keys of the frame. */
#include "director.h"

#include "bn6.h"
#include "bn6_shop.h"
#include "emu.h"
#include "scripts.h"

/* the entry's spare byte: the stock the row had before the cap hid it; 0 shown */
#define DEALER_ROW_HELD 5

void director_shop_frame(void) {
	if (!emu_ready()) return;
	/* (the Net Dealer's is the first of BN6_SHOP_DESCS: its stock's offset and its entries, as BN6_SHOP_DESC names them) */
	uint32_t desc = emu_read32(BN6_SHOP_DESC);
	if (desc != BN6_SHOP_DESCS) return;
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SHOP_DATA);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END) return;
	uint32_t at = data + emu_read32(desc + 8);
	int slots = (int)emu_read32(desc + 12);
	bool capped = emu_read16(BN6_NAVI_BASE_MAX_HP) >= BN6_HP_MEMORY_LIMIT;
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

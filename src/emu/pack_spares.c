/* pack_spares.h */
#include "pack_spares.h"

#include <stdint.h>

#include "bn6.h"
#include "chip_entry.h"
#include "chips.h"
#include "emu.h"

/* (an older game's chip in the pack's extension, 0 where a pack counts none
 * of the id: bn6_pack_entry) */
static uint32_t pack_entry(unsigned id) {
	uint32_t pack = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_PACK);
	if (pack < BN6_EWRAM || pack > BN6_EWRAM_END - BN6_PACK_IDS * BN6_PACK_ENTRY) return 0;
	return bn6_pack_entry(pack, id);
}

int pack_held(unsigned id, unsigned code) {
	const uint8_t *rec = chips_record((int)id);
	uint32_t at = pack_entry(id);
	for (unsigned s = 0; rec && at && s < 4; ++s)
		if (rec[BN6_CHIP_CODES + s] == code) return emu_read8(at + s);
	return -1;
}

int pack_in_folders(unsigned id, unsigned code) {
	uint32_t folders = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (folders < BN6_EWRAM || folders > BN6_EWRAM_END - PACK_FOLDERS * 0x3C) return 99;
	int n = 0;
	for (unsigned i = 0; i < PACK_FOLDERS * BN6_FOLDER_ENTRIES; ++i) {
		uint16_t e = emu_read16(folders + 2 * i);
		n += chip_entry_id(e) == id && chip_entry_code(e) == code;
	}
	return n;
}

int pack_spare(unsigned id, unsigned code) {
	int have = pack_held(id, code);
	if (have <= 0) return 0;
	int spare = have - pack_in_folders(id, code);
	return spare > 0 ? spare : 0;
}

/* One call across a run. Replacing it preserves a player's decision to
 * leave it in the Pack and the exact slot they chose in the Folder. */
#include "director_folder.h"

#include "bn6.h"
#include "chip_entry.h"
#include "chips.h"
#include "claims.h"
#include "director_home.h"
#include "director.h"
#include "emu.h"
#include "data.h"
#include "partner_call.h"
#include "save.h"

static void refresh(int id, int code, const PartnerTrip *t) {
	const uint8_t *text = chips_call(id, code, t->hp, partner_max(partner_ai(id), t->form));
	if (!text) return;
	uint32_t at = CHIPS_DESCS3 + emu_read16(CHIPS_DESCS3 + 2u * ((unsigned)id & 255));
	claims_begin("the chip registry (xchips_install.c)");
	emu_write8(CHIPS_RECORDS + BN6_CHIP_RECORD_SIZE * (uint32_t)id + BN6_CHIP_CODES, (uint8_t)code);
	emu_write(at, text, CHIPS_CALL_DESC);
	claims_end();
}

static int chip_class(int id) {
	const uint8_t *r = chips_record(id);
	return r ? r[BN6_CHIP_LIBRARY_TYPE] : -1;
}

static void check_marks(int slot, int mb, uint32_t folder) {
	uint32_t reg = slot < BN6_FOLDER_ENTRIES ? BN6_NAVI_FOLDER1_REG : BN6_NAVI_FOLDER2_REG;
	uint32_t tag = slot < BN6_FOLDER_ENTRIES ? BN6_NAVI_FOLDER1_TAG : BN6_NAVI_FOLDER2_TAG;
	if (slot >= BN6_FOLDER_ENTRIES * 2) return;
	int i = slot % BN6_FOLDER_ENTRIES;
	if (emu_read8(reg) == i && mb > emu_read8(BN6_NAVI_REG)) emu_write8(reg, 0xFF);
	int a = emu_read8(tag), b = emu_read8(tag + 1);
	if (i != a && i != b) return;
	int other = i == a ? b : a;
	if (other >= BN6_FOLDER_ENTRIES) return;
	unsigned id = chip_entry_id(emu_read16(folder + 2u * (uint32_t)(slot - i + other)));
	const uint8_t *r = chips_record((int)id);
	if (r && mb + r[BN6_CHIP_MB] > 60) { emu_write8(tag, 0xFF); emu_write8(tag + 1, 0xFF); }
}

static int initial_slot(uint32_t folder) {
	int slot = -1, mega = 0;
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		uint16_t e = emu_read16(folder + 2u * (uint32_t)i);
		int type = chip_class((int)chip_entry_id(e));
		mega += type == 1;
		if (type == 0 && i != emu_read8(BN6_NAVI_FOLDER1_REG) && i != emu_read8(BN6_NAVI_FOLDER1_TAG)
		    && i != emu_read8(BN6_NAVI_FOLDER1_TAG2)) slot = i;
	}
	return mega < 5 ? slot : -1;
}

static int call_slot(uint32_t folder) {
	for (int i = 0; i < BN6_FOLDER_ENTRIES * BN6_FOLDERS; ++i)
		if (partner_ai((int)chip_entry_id(emu_read16(folder + 2u * (uint32_t)i)))) return i;
	return partner_run()->assigned ? -1 : initial_slot(folder);
}

PartnerPlace partner_place(void) {
	uint32_t folder = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (folder < BN6_EWRAM || folder >= BN6_EWRAM_END) return (PartnerPlace){ -1, 0, false };
	int slot = call_slot(folder);
	if (slot < 0) return (PartnerPlace){ -1, 0, false };
	return (PartnerPlace){ slot, emu_read16(folder + 2u * (uint32_t)slot),
		slot / BN6_FOLDER_ENTRIES == emu_read8(BN6_NAVI_FOLDER) };
}

/* Count only the other chips with that exact letter in the receiving
 * folder. A wildcard is playable with every choice. */
int partner_matches(int slot, int code) {
	if (slot < 0) return 0;
	uint32_t folder = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (folder < BN6_EWRAM || folder >= BN6_EWRAM_END) return 0;
	int first = slot - slot % BN6_FOLDER_ENTRIES, n = 0;
	for (int i = first; i < first + BN6_FOLDER_ENTRIES; ++i) {
		uint16_t e = emu_read16(folder + 2u * (uint32_t)i);
		if (i != slot && chip_entry_code(e) == (unsigned)code) ++n;
	}
	return n;
}

void partner_equip(void) {
	int id = partner_current();
	uint32_t folder = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (!id || !pack_entry(id) || folder < BN6_EWRAM || folder >= BN6_EWRAM_END) return;
	PartnerRun *p = partner_run();
	const PartnerTrip *t = &p->family[p->active];
	int code = run_all_star() ? CHIP_CODE_STAR : t->code;
	refresh(id, code, t);
	int slot = call_slot(folder);
	/* The Pack counts the copy in the Folder too, including the chip
	 * displaced on first joining. An evolution retires the old copy. */
	for (int old = PARTNER_FIRST; old < PARTNER_FIRST + PARTNER_FAMILIES * PARTNER_FORMS; ++old)
		if (partner_ai(old) && old != id && emu_read8(pack_entry(old))) emu_write8(pack_entry(old), 0);
	emu_write8(pack_entry(id), 1);
	p->assigned = 1;
	if (slot < 0) return;
	uint16_t e = chip_entry((unsigned)id, (unsigned)code);
	uint8_t bytes[] = { (uint8_t)e, (uint8_t)(e >> 8) };
	emu_write(folder + 2u * (uint32_t)slot, bytes, 2);
	check_marks(slot, partner_mb(t->form), folder);
}

void partner_home(void) {
	partner_rest();
	partner_equip();
}

void partner_start_battle(void) {
	const PartnerRun *p = partner_run();
	int chip = partner_current();
	partner_call_begin(chip, chip ? p->family[p->active].hp : 0);
}

void partner_end_battle(bool won, bool guardian) {
	PartnerResult r = partner_call_result();
	if (!r.calls || r.chip != partner_current()) return;
	int result = won ? FEAT_WIN : 0;
	if (won && guardian) result |= FEAT_BOSS | (r.navi ? FEAT_LAST : 0);
	partner_battle(r.chip, r.hp, r.calls, r.finishes, result);
	partner_equip();
}

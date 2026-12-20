/* A starter lends its own copies. A Library entry lends one chip in any
 * natural code. Filing a code unlocks the editor's full allowance in it.
 * Always use the chip record, even on an All * run. */
#include "archive_folder.h"

#include <string.h>
#include "archive.h"
#include "bn6.h"
#include "bn6_chips.h"
#include "chip_entry.h"
#include "chips.h"
#include "director_folder.h"
#include "emu.h"
#include "meta.h"
#include "rom.h"

bool archive_folder_preset(int preset, ArchiveFolder *out) {
	if (!R.data || !meta_folder_open(preset)) return false;
	*out = (ArchiveFolder){ .regular = 255, .tag = {255,255}, .preset = (uint8_t)preset };
	const uint16_t *f = meta_folder_chips(preset);
	if (f) memcpy(out->chips, f, sizeof out->chips);
	else for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i)
		out->chips[i] = chip_entry_from9(rom_u16(BN6_PRESET_FOLDERS - 0x08000000u + i * 2));
	return true;
}

static int slot_of(int id, int code) {
	const uint8_t *rec = chips_record(id);
	for (int k = 0; rec && k < 4; ++k)
		if (rec[BN6_CHIP_CODES + k] == code && code <= 26) return k;
	return -1;
}

static int copies(const uint16_t *entries, int n, uint16_t chip) {
	int count = 0;
	for (int j = 0; j < n; ++j) count += entries[j] == chip;
	return count;
}

static bool known(int id) {
	return meta_library_has(id) || archive_mask(id) || (id < BN6_FLAG_LIBRARY_IDS && flag_get(BN6_FLAG_LIBRARY + id));
}

static bool earned(const ArchiveFolder *f, int i, const ArchiveFolder *base, int slot) {
	int id = (int)chip_entry_id(f->chips[i]);
	int mask = archive_mask(id);
	if (mask & (1 << slot)) return true;
	int loose = 0;
	for (int k = 0; k <= i; ++k) {
		uint16_t e = f->chips[k];
		if ((int)chip_entry_id(e) != id || (mask & (1 << slot_of(id, (int)chip_entry_code(e))))) continue;
		if (copies(f->chips, k + 1, e) > copies(base->chips, BN6_FOLDER_ENTRIES, e)) ++loose;
	}
	return !loose || (loose == 1 && known(id));
}

int archive_folder_check(const ArchiveFolder *f, bool collection) {
	ArchiveFolder base;
	if (collection && !archive_folder_preset(f->preset, &base)) return 0;
	int mega = 0, giga = 0;
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		uint16_t e = f->chips[i];
		int id = (int)chip_entry_id(e), slot = slot_of(id, (int)chip_entry_code(e));
		if (slot < 0 || !archive_takes(id)) return i;
		int same = 0;
		for (int k = 0; k < i; ++k) same += chip_entry_id(f->chips[k]) == (unsigned)id;
		if (same >= ARCHIVE_COPIES) return i;
		const uint8_t *rec = chips_record(id);
		if (rec[BN6_CHIP_LIBRARY_TYPE] == 1 && ++mega > ARCHIVE_MEGA) return i;
		if (rec[BN6_CHIP_LIBRARY_TYPE] == 2 && ++giga > ARCHIVE_GIGA) return i;
		if (f->regular == i && rec[BN6_CHIP_MB] > ARCHIVE_REG) return i;
		if (collection && !earned(f, i, &base, slot)) return i;
	}
	if (f->regular >= BN6_FOLDER_ENTRIES && f->regular != 255) return 0;
	if ((f->tag[0] != 255 || f->tag[1] != 255) &&
	    (f->tag[0] >= BN6_FOLDER_ENTRIES || f->tag[1] >= BN6_FOLDER_ENTRIES || f->tag[0] == f->tag[1])) return 0;
	return -1;
}

bool archive_folder_current(ArchiveFolder *out) {
	if (!profile.arena.chips[0]) {
		if (!archive_folder_preset(FOLDER_STANDARD, out)) return false;
	} else *out = profile.arena;
	return archive_folder_check(out, true) < 0;
}

/* Rebuild the editor's Pack from zero. It must never offer the run's
 * spares, and its own supply must never reach the run or a trade. */
static void fill(int id, const ArchiveFolder *base, uint32_t marks) {
	uint32_t at = pack_entry(id);
	if (!at) return;
	const uint8_t *rec = chips_record(id);
	int mask = archive_mask(id);
	bool available = rec && archive_takes(id);
	bool found = available && known(id);
	bool any = false;
	for (unsigned s = 0; s < 4; ++s) {
		int code = available ? rec[BN6_CHIP_CODES + s] : 255;
		int n = 0;
		if (code <= 26) {
			n = copies(base->chips, BN6_FOLDER_ENTRIES, chip_entry((unsigned)id, (unsigned)code));
			if (mask & (1 << s)) n = ARCHIVE_COPIES;
			else if (found && !n) n = 1;
		}
		emu_write8(at + s, (uint8_t)n);
		any |= n != 0;
	}
	if (any && id < BN6_PACK_EXT_IDS && marks >= BN6_EWRAM && marks < BN6_EWRAM_END)
		emu_write8(marks + (unsigned)id, (uint8_t)(emu_read8(BN6_CHIP_KEYS + (unsigned)id) ^ BN6_CHIP_KEY_XOR));
}

void archive_folder_install(const ArchiveFolder *f, uint32_t data) {
	ArchiveFolder base;
	if (!archive_folder_preset(f->preset, &base)) return;
	star_records(false);
	uint32_t marks = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIP_MARKS);
	for (int id = 1; id < PACK_CHIPS; ++id) fill(id, &base, marks);
	for (unsigned k = 0; k < BN6_FOLDER_ENTRIES; ++k) {
		emu_write8(data + 2*k, (uint8_t)f->chips[k]);
		emu_write8(data + 2*k + 1, (uint8_t)(f->chips[k] >> 8));
	}
	emu_write8(BN6_NAVI_REG, ARCHIVE_REG);
	emu_write8(BN6_NAVI_MEGA_LEVEL, ARCHIVE_MEGA);
	emu_write8(BN6_NAVI_GIGA_LEVEL, ARCHIVE_GIGA);
	emu_write8(BN6_NAVI_FOLDER1_REG, f->regular);
	emu_write8(BN6_NAVI_FOLDER1_TAG, f->tag[0]);
	emu_write8(BN6_NAVI_FOLDER1_TAG2, f->tag[1]);
}

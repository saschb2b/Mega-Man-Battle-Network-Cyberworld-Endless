/* The run's chips in the game: its folder and pack as BN6 keeps them, the
 * starting folder, the All * helper's records, the Library and the programs
 * found carried between the profile and the game, and the BugFrag
 * Trader's trade. */
#include "director_folder.h"

#include "chip_entry.h"

#include <stdio.h>
#include <string.h>

#include "bytes.h"
#include "chip_pool.h"
#include "chips.h"
#include "data.h"
#include "devtools.h"
#include "director.h"
#include "director_board.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "gamecall.h"
#include "loot.h"
#include "meta.h"
#include "save.h"
#include "save_blob.h"
#include "souls.h"
#include "trader.h"
#include "xchips_shown.h"

/* The run's folder as the game holds it (30 entries, chip | code << CHIP_ID_BITS;
 * zeros where its data is not there) */
void folder_now(uint16_t folder[BN6_FOLDER_ENTRIES]) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	bool there = data >= BN6_EWRAM && data < BN6_EWRAM_END;
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) folder[i] = there ? emu_read16(data + 2u * (uint32_t)i) : 0;
}

uint32_t pack_entry(int id) {
	uint32_t pack = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_PACK);
	if (id < 0 || id >= PACK_CHIPS || pack < BN6_EWRAM || pack + CHIP_PACK_ENTRY * BN6_PACK_IDS > BN6_EWRAM_END) return 0;
	return bn6_pack_entry(pack, (unsigned)id);
}

int chip_copies(int id) {
	uint32_t pack = pack_entry(id), data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (!pack || data < BN6_EWRAM || data >= BN6_EWRAM_END) return -1;
	int n = 0;
	for (uint32_t k = 0; k < 4; ++k) n += emu_read8(pack + k);
	for (uint32_t i = 0; i < BN6_FOLDER_ENTRIES; ++i) n += chip_entry_id(emu_read16(data + 2 * i)) == (uint32_t)id;
	return n;
}

/* The Pack's chips, how many; those `ours` says are of an older net written by id after `word`: a total alone cannot tell a
 * Navi's regular chip from his SP or DS */
static int pack_describe(FILE *f, const char *word, bool (*ours)(int id)) {
	int chips = 0;
	fputs(word, f);
	for (int id = 1; id < PACK_CHIPS; ++id) {
		int before = chips;
		for (uint32_t k = 0, e = pack_entry(id); e && k < 4; ++k) chips += emu_read8(e + k);
		if (chips > before && ours(id)) fprintf(f, " %d", id);
	}
	fputc('\n', f);
	return chips;
}

void holds_describe(FILE *f) {
	int chips = pack_describe(f, "packbn4", chips_bn4), programs = 0;
	pack_describe(f, "packbn5", chips_bn5);
	for (int v = 0; v < BN6_NCMENU_RUN - BN6_PROGRAM_ITEMS; ++v) programs += key_item(BN6_PROGRAM_ITEMS + v);
	/* (Reg memory as BN6 sums it, bn6f sub_803CFB0: 4 MB and the RegUPs') */
	int reg = 4 + key_item(SCRIPTS_REG_UP1) + 2 * key_item(SCRIPTS_REG_UP1 + 1) + 3 * key_item(SCRIPTS_REG_UP1 + 2);
	fprintf(f, "chips %d\nprograms %d\nunlockers %d\nrushfood %d\nregmemory %d\n", chips, programs, key_item(SUB_UNLOCKER), key_item(ITEM_RUSH_FOOD), reg);
}

void pack_report(int id) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS), entry = pack_entry(id);
	if (id <= 0 || id > (int)CHIP_ID_MASK || data < BN6_EWRAM || data >= BN6_EWRAM_END) {
		printf("chip: %d is no id (1-%d), or the folder is not there\n", id, (int)CHIP_ID_MASK);
		return;
	}
	ChipInfo held;
	chip_info(id, &held);
	int in_folder = 0, n[4] = { -1, -1, -1, -1 };
	unsigned stamp[4] = { 0, 0, 0, 0 };
	for (uint32_t i = 0; i < BN6_FOLDER_ENTRIES; ++i) in_folder += (int)chip_entry_id(emu_read16(data + 2 * i)) == id;
	/* (the stamps by bytes: an entry in the save RAM reads a halfword as one byte twice, xchips_pack.h) */
	for (uint32_t k = 0; entry && k < 4; ++k) {
		n[k] = emu_read8(entry + k);
		stamp[k] = emu_read8(entry + 4 + 2 * k) | (unsigned)emu_read8(entry + 5 + 2 * k) << 8;
	}
	printf("chip: %s (%d) held: the pack's counts %d %d %d %d, its stamps %04x %04x %04x %04x, %d in the folder, %s the Library\n", held.name, id,
		n[0], n[1], n[2], n[3], stamp[0], stamp[1], stamp[2], stamp[3], in_folder, meta_library_has(id) ? "in" : "not in");
	fflush(stdout);   /* (a play session's log is read while the game runs) */
}

bool pack_listed(int id) { return (id > 0 && id <= 314) || chips_bn5(id) || (chips_bn4(id) && !chips_sits_out(id)); }

/* The folder as the layer was made: its codes are the run's (run.codes),
 * its copies of each chip beside the checkpoint ("run.folder"), so a
 * CONTINUE makes the same stock before the game's memory is back. */
static uint16_t folder_made[BN6_FOLDER_ENTRIES];
_Static_assert(sizeof folder_made == 60, "Folder save layout changed");
#define FOLDER_MADE_MAGIC 0x43464C44u   /* "CFLD" */

/* ... saved beside the checkpoint, and back on CONTINUE (none for a run
 * saved before it was kept, which made its stock without it) */
void folder_made_save(void) { save_write_blob("run.folder", FOLDER_MADE_MAGIC, folder_made, sizeof folder_made); }

void folder_made_load(void) {
	if (!save_read_blob("run.folder", FOLDER_MADE_MAGIC, folder_made, sizeof folder_made)) memset(folder_made, 0, sizeof folder_made);
	else if (save_state_nine()) chip_entries_from9(folder_made, BN6_FOLDER_ENTRIES);
	loot_folder_counts(folder_made, BN6_FOLDER_ENTRIES);
}

/* The folder's codes, for the layer about to be made (loot_fit_code): read
 * from the game as MegaMan moves on, kept with the run, so a checkpoint
 * rebuilds the layer as it was without the game's memory; and the Souls
 * held, whose kinds its finds and stock lean to (loot_souls.h); and the
 * NaviCust's board, which the guardian's draft fits its programs beside;
 * and the Library, which a vault's lock counts (as the checkpoint after
 * keeps it, which a CONTINUE's rebuild reads). */
void note_folder_codes(void) {
	library_from_game();
	own_folder_chips();
	memset(run.programs, 0, sizeof run.programs);
	board_programs(run.programs, (int)sizeof run.programs);
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END) return;
	uint32_t hash = 2166136261u;
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		folder_made[i] = emu_read16(data + 2u * (uint32_t)i);
		hash = (hash ^ folder_made[i]) * 16777619u;
	}
	runlog_folder(hash);   /* (the run's choices: an edit since the last layer) */
	loot_folder_codes(folder_made, BN6_FOLDER_ENTRIES, run.codes);
	loot_folder_counts(folder_made, BN6_FOLDER_ENTRIES);
	souls_note_layer();
	run.cross_layer = run.cross_held;   /* (a CROSS run's Crosses, as its Souls: forms.h) */
	souls_lean();
}

void folder_souls_load(void) { souls_lean(); }

/* The folder's chips owned, as BN6 marks a chip it gives (bn6f
 * encryption_applyPack, Gregar 0x08006E70): its byte in the table at
 * Toolkit+0x7C is its key (0x020008A0 + chip) XOR 0x17, and a chip whose
 * byte does not match is taken for a cheat's and drawn blank in battle, no
 * name and no effect. A chip only written into the folder had none: a
 * playtester's LongSwrd, PanlGrab and Barrier came up blank in every hand,
 * where the Standard folder's chips, given at NEW GAME, played (session
 * 30). Every fresh layer and CONTINUE mark the folder's chips again, so a
 * run saved before this is mended. */
/* (whether the pack counts folder entry `e`, its chip in its code: it
 * does every chip the run holds in a folder, whose copies its counts
 * hold; none a code the chip's record lacks) */
static bool pack_holds(uint16_t e) {
	const uint8_t *rec = chips_record((int)chip_entry_id(e));
	uint32_t at = pack_entry((int)chip_entry_id(e));
	for (uint32_t k = 0; rec && at && k < 4; ++k)
		if (rec[BN6_CHIP_CODES + k] == chip_entry_code(e)) return emu_read8(at + k) > 0;
	return false;
}

/* (an entry a boot state of a nine-bit build gave, src/emu/boot.c: one
 * of the Standard folder's nine-bit entries, which the pack counts as
 * GiveFolder did, in its nine bits, and not as ten bits read it) */
static bool boot_nine(uint16_t e) { return chips_preset_nine(e) && !pack_holds(e) && pack_holds(chip_entry_from9(e)); }

/* Folder1, Folder2 and the ExtraFolder (eToolkit +0x48, 30 entries each)
 * in this build's form: every entry where `all` (a run saved with
 * nine-bit folders, its state just loaded where this build's are ten:
 * save_state_nine), else each one a run begun from a boot-3.state holds
 * (boot_nine); the entries changed */
static int folders_from9(uint32_t data, bool all) {
	int n = 0;
	for (uint32_t i = 0; i < BN6_FOLDERS * BN6_FOLDER_ENTRIES; ++i) {
		uint16_t was = emu_read16(data + 2 * i), e = chip_entry_from9(was);
		if (e == was || (!all && !boot_nine(was))) continue;
		const uint8_t b[2] = { (uint8_t)e, (uint8_t)(e >> 8) };
		emu_write(data + 2 * i, b, 2);
		++n;
	}
	return n;
}

void own_folder_chips(void) {
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS), marks = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIP_MARKS);
	if (data < BN6_EWRAM || data >= BN6_EWRAM_END || marks < BN6_EWRAM || marks >= BN6_EWRAM_END) return;
	bool all = save_state_nine();
	save_state_nine_done();
	int widened = folders_from9(data, all);
	if (widened && !all) printf("folder: %d of the Standard folder's entries widened, nine-bit as a boot state before ten-bit chip ids gave them\n", widened);
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		int id = (int)chip_entry_id(emu_read16(data + 2u * (uint32_t)i));
		if (id > 0 && id < BN6_PACK_EXT_IDS) emu_write8(marks + (uint32_t)id, (uint8_t)(emu_read8(BN6_CHIP_KEYS + (uint32_t)id) ^ BN6_CHIP_KEY_XOR));
	}
}

/* --dev pack=N: a copy of each of the first N chips in the pack, in its
 * first code (one more: outside the folder editor the counts hold the
 * folder's copies too), each owned as BN6 marks one it gives
 * (own_folder_chips: BN6's count of a chip unmarked reads 0, and a
 * request's hand-over found none) */
static void dev_pack(void) {
	uint32_t marks = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIP_MARKS);
	for (int id = 1; id <= dev.pack && id < PACK_CHIPS; ++id) {
		uint32_t at = pack_entry(id);
		if (!at) continue;
		int c = emu_read8(at);
		if (c < 99) emu_write8(at, (uint8_t)(c + 1));
		if (marks >= BN6_EWRAM && marks < BN6_EWRAM_END) emu_write8(marks + (uint32_t)id, (uint8_t)(emu_read8(BN6_CHIP_KEYS + (uint32_t)id) ^ BN6_CHIP_KEY_XOR));
	}
}

/* (dev: folder=ID, the run's folder all chip ID in *, or in its first code
 * where its record has no * (BN6 draws a chip in a code its record lacks
 * blank, with no code and no effect: BN6's own JustcOne and FireBrn2 in *),
 * owned as the folder's chips are: a capture of one chip's battles, the
 * first hand all of it; folder=ID/N its first N entries; pack=N, dev_pack) */
void dev_folder(void) {
	dev_pack();
	enemy_drops_all(dev.reward);   /* (reward=ID: every battle's reward that chip) */
	if (dev.zenny > 0) game_call(BN6_GIVE_ZENNY, (uint32_t)dev.zenny, 0);
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (dev.folder <= 0 || dev.folder >= CHIPS_IDS || data < BN6_EWRAM || data >= BN6_EWRAM_END) return;
	ChipInfo ci;
	chip_info(dev.folder, &ci);
	int code = !ci.ncodes || strchr(ci.codes, '*') || ci.codes[0] < 'A' || ci.codes[0] > 'Z' ? CHIP_CODE_STAR : ci.codes[0] - 'A';
	uint16_t entry = chip_entry((unsigned)dev.folder, (unsigned)code);
	uint8_t e[2] = { (uint8_t)entry, (uint8_t)(entry >> 8) };
	for (uint32_t i = 0; i < BN6_FOLDER_ENTRIES && (int)i < dev.folder_n; ++i) emu_write(data + 2 * i, e, sizeof e);
	own_folder_chips();
}

/* A folder entry's count in the pack (bn6f getOffsetToQuantityOfChipCode:
 * the code's place among the chip record's four, else the first) */
static uint32_t pack_count_at(int entry) {
	int id = (int)chip_entry_id(entry), code = (int)chip_entry_code(entry), slot = 0;
	const uint8_t *rec = chips_record(id);
	for (int k = 0; rec && k < 4; ++k) if (rec[BN6_CHIP_CODES + k] == code) { slot = k; break; }
	uint32_t at = pack_entry(id);
	return at ? at + (uint32_t)slot : 0;
}

/* The run's starting folder in the game's first folder (docs/game/meta/): the
 * chosen one's 30 chips over the game's own (BN6's Standard keeps those; a
 * Soul form's Standard is its game's start, meta_start_chips), as BN6's
 * GiveFolder copies a folder in (bn6f sub_8021AB4). */
void set_start_folder(void) {
	const uint16_t *chips = meta_start_chips(run.folder, run.form);
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	if (!chips || data < BN6_EWRAM || data >= BN6_EWRAM_END) return;
	/* the pack as if this folder had been given at NEW GAME, not the
	 * Standard one (GiveFolder counts a folder's chips in the pack): a
	 * playtester's Blade run kept the Standard folder's CrakShot and
	 * Cannons as spares, and the folder's promise with them (session 31) */
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		uint32_t at = pack_count_at(emu_read16(data + 2u * (uint32_t)i));
		int n = at ? emu_read8(at) : 0;
		if (n > 0) emu_write8(at, (uint8_t)(n - 1));
	}
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		uint32_t at = pack_count_at(chips[i]);
		int n = at ? emu_read8(at) : 99;
		if (n < 99) emu_write8(at, (uint8_t)(n + 1));
	}
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		uint8_t b[2] = { (uint8_t)chips[i], (uint8_t)(chips[i] >> 8) };
		emu_write(data + 2u * (uint32_t)i, b, 2);
		/* (in the Library, as GiveFolder puts them) */
		if (chip_entry_id(chips[i]) < BN6_FLAG_LIBRARY_IDS) flag_set(BN6_FLAG_LIBRARY + (int)chip_entry_id(chips[i]));
		else library_chip_given((int)chip_entry_id(chips[i]));
	}
	own_folder_chips();
}

/* The All * helper in the game (docs/game/meta/all-star-helper.md, issue #18): every chip's
 * record holds * alone in the core's ROM copy, so the pack keeps a chip in
 * * whatever code it was given in (bn6f getOffsetToQuantityOfChipCode
 * counts a code the record lacks as its first), the folder's EDIT moves it
 * in in *, and the check of a Program Advance of one chip in codes in a
 * row takes all three in * (BN6's own takes one). Without it the ROM's own
 * again, where a run before had it: the copy lasts the session. */
void star_records(bool on) {
	/* (the records where the game reads them: the chips' table in the
	 * core's copy, src/core/chips.h) */
	uint32_t table = chips_table_bus();
	const uint8_t *cannon = chips_record(1);   /* (Cannon's: A B C *) */
	uint16_t limit = rom_u16(BN6_PA_STAR_LIMIT - 0x08000000u);
	if (on && limit == 0x2A01) limit = BN6_PA_STAR_ANY;
	if (!cannon || (emu_read8(table + BN6_CHIP_RECORD_SIZE) == (on ? CHIP_CODE_STAR : cannon[0]) && emu_read16(BN6_PA_STAR_LIMIT) == limit)) return;
	static const uint8_t star[4] = { CHIP_CODE_STAR, 0xFF, 0xFF, 0xFF };
	for (int id = 1; id < PACK_CHIPS; ++id) {
		const uint8_t *rec = chips_record(id);
		emu_write(table + BN6_CHIP_RECORD_SIZE * (uint32_t)id, on ? star : rec + BN6_CHIP_CODES, sizeof star);
	}
	uint8_t b[2] = { (uint8_t)limit, (uint8_t)(limit >> 8) };
	emu_write(BN6_PA_STAR_LIMIT, b, sizeof b);
}

/* (before the game's own NEW GAME, which counts the folder it gives in the
 * pack by the records, and a boot state keeps it) */
void director_before_boot(void) { star_records(false); }

/* ... and the run's folder and pack in * as it begins (the folder it
 * brought, the pack BN6's NEW GAME counted it in): each entry's code *,
 * each chip's counts in its one code's */
void star_folder_pack(void) {
	if (!run_all_star()) return;
	uint32_t data = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	for (uint32_t i = 0; data >= BN6_EWRAM && data < BN6_EWRAM_END && i < BN6_FOLDER_ENTRIES; ++i) {
		uint16_t e = chip_entry_star(emu_read16(data + 2 * i));
		uint8_t b[2] = { (uint8_t)e, (uint8_t)(e >> 8) };
		emu_write(data + 2 * i, b, sizeof b);
	}
	for (int id = 1; id < PACK_CHIPS; ++id) {
		uint32_t at = pack_entry(id);
		if (!at) continue;
		uint8_t e[CHIP_PACK_ENTRY], was[CHIP_PACK_ENTRY];
		for (uint32_t k = 0; k < CHIP_PACK_ENTRY; ++k) e[k] = was[k] = emu_read8(at + k);
		chip_pack_star(e);
		if (memcmp(e, was, sizeof e)) emu_write(at, e, sizeof e);
	}
}

/* The profile's Library (docs/game/meta/) in the run's game: the PET's Library
 * shows every chip held in any run, and a Chip Trader's prize, new to the
 * Library first, is new across runs. */
void library_to_game(void) {
	for (int id = 1; id < BN6_FLAG_LIBRARY_IDS; ++id)
		if (meta_library_has(id)) flag_set(BN6_FLAG_LIBRARY + id);
	own_library_chips();
}

/* The Library's chips owned as BN6 marks one it gives (own_folder_chips):
 * BN6's PET Library drew no names and counted 0 wherever an unmarked chip
 * stood on its page, and every chip of an earlier run came into a run
 * unmarked (a player's Library of 23 hours: "visually broken"; one
 * HiCannon of an earlier run did it). At a run's start and after every
 * CONTINUE, so a run saved before has them too. */
void own_library_chips(void) {
	uint32_t marks = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CHIP_MARKS);
	if (marks < BN6_EWRAM || marks >= BN6_EWRAM_END) return;
	for (uint32_t id = 1; id < BN6_FLAG_LIBRARY_IDS; ++id)
		if (flag_get(BN6_FLAG_LIBRARY + (int)id)) emu_write8(marks + id, (uint8_t)(emu_read8(BN6_CHIP_KEYS + id) ^ BN6_CHIP_KEY_XOR));
}

/* ... and back: the chips the run's game has put in its Library since. */
void library_from_game(void) {
	bool added = false;
	/* (a run begun by a build before the Library: its count starts here,
	 * not at 0; a playtester's chips of earlier runs read "+32" at its end) */
	if (run.active && profile.library_run != run.seed) {
		profile.library_start = (uint16_t)meta_library_count(-1);
		profile.library_run = run.seed;
		added = true;
	}
	/* (BN6's chips a run can hold, and the older net's own: issue #82, the
	 * run's collection counts every registered chip) */
	for (int id = 1; id < BN6_FLAG_LIBRARY_IDS; ++id)
		if ((chip_pool_class(id) >= 0 || chip_pool_older(id)) && flag_get(BN6_FLAG_LIBRARY + id)) added |= meta_library_add(id);
	if (added) profile_save();
}

/* A chip past 511 as BN6 gives it (EV_CHIP_GIVEN_WIDE): into the Library
 * at once, as no flag of BN6's holds it for library_from_game. */
void library_chip_given(int id) {
	if ((chip_pool_class(id) >= 0 || chip_pool_older(id)) && meta_library_add(id)) profile_save();
}

/* ... and the programs MegaMan has, into the programs found, which later
 * runs' NaviCust vendors keep (docs/game/navicust.md, 7). */
void programs_from_game(void) {
	uint8_t now[10];
	int n = board_programs(now, (int)sizeof now);
	bool added = false;
	for (int i = 0; i < n; ++i) {
		int p = now[i] / 4;
		if (p <= 0 || p >= 64 || shop_program_found(p)) continue;
		profile.programs_found[p / 8] |= (uint8_t)(1u << (p % 8));
		added = true;
	}
	if (added) profile_save();
}

void director_folder_now(uint16_t *folder) { folder_now(folder); }

int director_pack_now(uint16_t *entry, uint8_t *count, int most) {
	int n = 0;
	for (int id = 1; id < PACK_CHIPS && n < most; ++id) {
		uint32_t at = pack_listed(id) ? pack_entry(id) : 0;
		ChipInfo ci;
		bool known = false;
		for (uint32_t k = 0; at && k < 4 && n < most; ++k) {
			int c = emu_read8(at + k);
			if (!c) continue;
			if (!known) chip_info((int)id, &ci);
			known = true;
			int code = (int)k < ci.ncodes ? (ci.codes[k] == '*' ? 26 : ci.codes[k] - 'A') : 26;
			entry[n] = chip_entry((unsigned)id, (unsigned)code);
			count[n++] = (uint8_t)c;
		}
	}
	return n;
}

/* A BugFrag Trader's trade (issue #12). After Yes, BN6's script holds
 * (ts_wait_hold) for the trader machine on the Undernet's map, which rolls
 * the prize, gives it, takes the ten BugFrags, saves and runs the script
 * that shows it (bn6f sub_809A078); after No it closes the box and holds
 * for the machine's scene to end the chat. A layer's trader stands without
 * the machine: its chat held for good after Yes, and after No MegaMan
 * walked with the chat still open, the PET shut. The director does what
 * the machine does where the chat holds, but takes the ten BugFrags before
 * it gives: the script's "not enough" line holds as its Yes does, and
 * read as a Yes it gave a chip for none, TakeBugfrags taking nothing
 * (issue #21: A mashed through "Try again?" traded on at 0 BugFrags). */
void bugfrag_trade(void) {
	static bool howl;
	if (!emu_read8(BN6_CHATBOX)) {
		/* (the machine clears its howl as it shows the prize) */
		if (howl) flag_clear(BN6_FLAG_TRADER_HOWL);
		howl = false;
		return;
	}
	uint32_t f = emu_read32(BN6_CHATBOX_FLAGS);
	if (D.objs.trader_kind != TRADER_BUGFRAG || !(f & 0x80) || !(f & 0x08) ||
	    emu_read32(BN6_CHATBOX_ARCHIVE) != BN6_TRADER_TEXT) return;
	/* (after No the box is closed: the chat ends as the Chip Trader's No
	 * ends it, with its script 5, a bare end) */
	if (f & 7) { game_call(BN6_CHAT_RUN_SCRIPT, BN6_TRADER_TEXT, 5); return; }
	uint32_t prize[2], took[2];
	game_call(BN6_TRADER_RESET, 0, 0);
	if (!game_call_ret(BN6_TRADER_PRIZE, 0, 0, 0, prize)) return;
	/* (TakeBugfrags: 0 where it took them, else it took none) */
	if (!game_call_ret(BN6_TAKE_BUGFRAGS, 10, 0, 0, took) || took[0]) {
		game_call(BN6_CHAT_RUN_SCRIPT, BN6_TRADER_TEXT, 5);
		return;
	}
	uint16_t chip = (uint16_t)prize[0], code = (uint16_t)prize[1];
	uint8_t v[4];
	put16(v, chip);
	put16(v + 2, code);
	emu_write(BN6_TRADER_STATE_PRIZE, v, 4);
	game_call_ret(BN6_GIVE_CHIPS, chip, code, 1, NULL);
	/* (the map saved on) */
	put16(v, emu_read16(BN6_MAP_ID));
	emu_write(BN6_LAST_MAP, v, 2);
	game_call(BN6_SAVE_GAME, 0, 0);
	/* (the script names the prize from the chat box's two words) */
	emu_write32(BN6_CHATBOX_WORD0, chip);
	emu_write32(BN6_CHATBOX_WORD1, code);
	game_call(BN6_CHAT_RUN_SCRIPT, BN6_TRADER_TEXT, 15);
	memset(v, 0, sizeof v);
	emu_write(BN6_TRADER_STATE_PRIZE, v, 4);
	emu_write(BN6_TRADER_STATE_30, v, 2);
	howl = true;
}

/* (a run's battles only: the title's and the town's none) */
void folder_milestone_chip(int id) {
	if (D.active) meta_chip_used(id, !D.town && !D.lab && !D.battler);
}

void folder_milestone_guardian(void) {
	if (D.active) meta_guardian_deleted();
}

int folder_foe_ground(void) {
	int n = 0;
	for (uint32_t y = 1; y <= 3; ++y)
		for (uint32_t x = 1; x <= 6; ++x) {
			uint32_t p = BN6_FIELD_PANELS + (y * BN6_FIELD_COLUMNS + x) * BN6_PANEL_SIZE;
			int t = emu_read8(p + BN6_PANEL_TYPE);
			n += emu_read8(p + BN6_PANEL_ALLIANCE) == 1 && t != 0 && t != BN6_PANEL_HOLE;
		}
	return n;
}

void folder_milestone_battle(bool won, int ground) {
	if (D.active && won && ground >= 0) meta_battle_won(ground);
}

void folder_describe(FILE *f) {
	uint16_t folder[BN6_FOLDER_ENTRIES];
	folder_now(folder);
	if (!folder[0]) return;
	unsigned sum = 0, code = chip_entry_code(folder[0]);
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) sum = sum * 31u + folder[i];
	ChipInfo ci;
	chip_info((int)chip_entry_id(folder[0]), &ci);
	fprintf(f, "folder first %s %c sum %04x\n", ci.name, code == CHIP_CODE_STAR ? '*' : (char)('A' + code % 26), sum & 0xFFFFu);
	/* (whose picture its card draws: its own, BN6's blank, or another chip's, named; issue #731) */
	int art = chips_art_of((int)chip_entry_id(folder[0]));
	char other[ROM_NAME] = "own";
	if (art >= 0 && art != (int)chip_entry_id(folder[0])) chips_name(art, other, sizeof other);
	if (!*other) snprintf(other, sizeof other, "%d", art);
	fprintf(f, "foldercard %s\n", art == CHIPS_ART_BLANK ? "blank" : art < 0 ? "none" : other);
	/* (the power the folder editor's card last drew, as BN6 drew it, and its chip: issue 835, CosmoMn SP's 6544) */
	int drawn, power;
	if (xchips_shown_card(&drawn, &power)) fprintf(f, "cardpower %d\ncardchip %d\n", power, drawn);
}

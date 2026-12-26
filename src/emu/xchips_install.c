/* BN6's chip tables in the core's copy (xchips_install.h). */
#include "xchips_install.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "chips.h"
#include "claims.h"
#include "debug.h"
#include "devtools.h"
#include "emu.h"
#include "hook.h"
#include "partner_call.h"
#include "rom.h"
#include "xchips_charge.h"
#include "xchips_code.h"
#include "xchips_pack.h"
#include "xchips_registry.h"
#include "xchips_shown.h"
#include "xchips_wide.h"
#include "xinstall_log.h"
#include "xncp.h"
#include "xchips_record.h"
#include "xvirus_tx.h"
#include "xnavi_dark.h"

#define BUS 0x08000000u

/* The engine's own Thumb routines, at CHIPS_CODE: the pack's (xchips_pack.c) */
#define ROUTINE(at) (CHIPS_CODE + (at) + 1u)   /* (Thumb) */
#define LO(v) (uint16_t)((v) & 0xFFFF)
#define HI(v) (uint16_t)((v) >> 16)

/* One change of BN6's: halfwords at `at`, BN6's own (`was`), then the
 * install's (`now`) */
typedef struct { uint32_t at; int n; uint16_t was[7], now[7]; } Change;

#define NOP 0x46C0          /* mov r8,r8 */
#define MOV_LR_PC 0x46FE    /* mov lr,pc: the call's return past the bx */

static const Change code_changes[] = {
	/* ldr r7,[pc,#4]; bx r7; nop; .word: on to the routine */
	{ BN6_PACK_OFFSET_TAIL, 5, { 0x4657, 0x6CFF, 0x210C, 0x4351, 0x187F }, { 0x4F01, 0x4738, NOP, LO(ROUTINE(XPACK_OFFSET)), HI(ROUTINE(XPACK_OFFSET)) } },
	/* ldr r7,[pc,#0]; bx r7; .word */
	{ BN6_PACK_TOTAL_TAIL, 4, { 0x4657, 0x6CFF, 0x210C, 0x4341 }, { 0x4F00, 0x4738, LO(ROUTINE(XPACK_TOTAL)), HI(ROUTINE(XPACK_TOTAL)) } },
	/* ldr r7,[pc,#8]; mov lr,pc; bx r7; b past the word; nop; .word */
	{ BN6_PACK_SUM_COUNT, 7, { 0x4657, 0x6CFF, 0x210C, 0x4351, 0x187F, 0x18F9, 0x7809 },
		{ 0x4F02, MOV_LR_PC, 0x4738, 0xE002, NOP, LO(ROUTINE(XPACK_COUNT)), HI(ROUTINE(XPACK_COUNT)) } },
	/* (every id, to 1023: one a pack counts none of reads 0 through the routines) */
	{ BN6_PACK_SUM_END, 2, { 0x0140, 0 }, { CHIPS_IDS, 0 } },
	{ BN6_PACK_LIST_END, 2, { 0x013A, 0 }, { CHIPS_IDS - 1, 0 } },
	/* ldr r2,[pc,#0]; bx r2; .word, for bl ZeroFillByWord; pop {pc} */
	{ BN6_PACK_CLEAR_CALL, 4, { 0xF7DE, 0xFE36, 0xBD00, 0x0000 }, { 0x4A00, 0x4710, LO(ROUTINE(XPACK_CLEAR)), HI(ROUTINE(XPACK_CLEAR)) } },
	/* (its ldr r3 now loads the routine) mov lr,pc; bx r3; nop for cmp; blt; movs r1,#1 */
	{ BN6_PSEUDO_TEST, 3, { 0x429A, 0xDB00, 0x2101 }, { MOV_LR_PC, 0x4718, NOP } },
	{ BN6_PSEUDO_POOL, 2, { 0x0170, 0 }, { LO(ROUTINE(XPACK_PSEUDO)), HI(ROUTINE(XPACK_PSEUDO)) } },
	{ BN6_PSEUDO_TEST_NAVI, 3, { 0x429A, 0xDB00, 0x2101 }, { MOV_LR_PC, 0x4718, NOP } },
	{ BN6_PSEUDO_POOL_NAVI, 2, { 0x0170, 0 }, { LO(ROUTINE(XPACK_PSEUDO)), HI(ROUTINE(XPACK_PSEUDO)) } },
	/* an order stamp's three routines on to the engine's, which reach it by bytes (the save RAM's entries: xchips_pack.h):
	 * ldr r2,[pc,#0]; bx r2; .word (r2 theirs to load) */
	{ BN6_PACK_STAMP_SET, 4, { 0x4A15, 0x8813, 0x1A40, 0x0049 }, { 0x4A00, 0x4710, LO(ROUTINE(XPACK_STAMP_SET)), HI(ROUTINE(XPACK_STAMP_SET)) } },
	{ BN6_PACK_STAMP_GET, 4, { 0x4A10, 0x8813, 0x1A40, 0x0049 }, { 0x4A00, 0x4710, LO(ROUTINE(XPACK_STAMP_GET)), HI(ROUTINE(XPACK_STAMP_GET)) } },
	{ BN6_PACK_STAMP_CLEAR, 4, { 0x1A40, 0x0049, 0x1840, 0x2200 }, { 0x4A00, 0x4710, LO(ROUTINE(XPACK_STAMP_CLEAR)), HI(ROUTINE(XPACK_STAMP_CLEAR)) } },
	/* (the Library's P.A. tab's builder to 349: the registry's 350 on are Program Advances of library type 4 and no library
	 * number, which it would list at the slot before its buffer once formed: docs/rom/chips-code.md, BN5's Program Advances) */
	{ BN6_PA_LIBRARY_BOUND, 2, { 0x001E, 0 }, { 0x001D, 0 } },
};
#define NCODE (int)(sizeof code_changes / sizeof *code_changes)

/* The words that name the chip records and the names' and descriptions'
 * archives (each found by a scan of Gregar for the word; docs/rom/chips-code.md,
 * The chip registry): which (0 the records, 1-2 the names' archives, 3-4
 * the descriptions', 5 the descriptions' first where the PET's two readers
 * of a description load it: the four archives' words, CHIPS_TABLES + 0x10,
 * which xchips_wide.c's change of each reader indexes by the id's high
 * byte), where */
static const struct { uint8_t which; uint32_t at; } refs[] = {
	{ 0, BN6_CHIP_TABLE_REF },
	{ 1, 0x08027D2Cu }, { 1, 0x0802C7C4u }, { 1, 0x08042038u }, { 1, 0x08042050u }, { 1, 0x080476B4u }, { 1, 0x08121F54u },
	{ 1, 0x08121FF4u }, { 1, 0x0812204Cu }, { 1, 0x08128194u },
	{ 2, 0x08027D30u }, { 2, 0x0802C7C8u }, { 2, 0x0804203Cu }, { 2, 0x080476B8u }, { 2, 0x08121F58u }, { 2, 0x08121FF8u },
	{ 2, 0x08122050u }, { 2, 0x08128198u },
	{ 3, 0x08027D50u }, { 5, BN6_CHIP_DESC_READ + 0x130u }, { 5, BN6_CHIP_DESC_READ2 + 0x13Cu },
	{ 4, 0x08027D54u }, { 4, 0x0811A9C0u }, { 4, 0x0811B3C0u },
};
#define NREFS (int)(sizeof refs / sizeof *refs)

/* a word's value in BN6 (`own`) or the install's */
static uint32_t ref_value(int which, bool own) {
	if (own) {
		const uint32_t bn6[6] = { R.layout->chip_data, R.layout->chip_names[0], R.layout->chip_names[1], R.layout->chip_descs[0], R.layout->chip_descs[1],
			R.layout->chip_descs[0] };
		return BUS + bn6[which];
	}
	static const uint32_t ours[6] = { CHIPS_RECORDS, CHIPS_NAMES0, CHIPS_NAMES1, CHIPS_DESCS0, CHIPS_DESCS1, CHIPS_TABLES + 0x10u };
	return ours[which];
}

/* Check the unpatched core against both the expected instructions and
 * the verified cartridge before writing a single change. */
static char why[160];

static bool unchanged(void) {
	for (int i = 0; i < NCODE; ++i) {
		const Change *c = &code_changes[i];
		for (int k = 0; k < c->n; ++k) {
			uint32_t at = c->at + 2u * (uint32_t)k;
			if (emu_read16(at) == c->was[k] && rom_u16(at - BUS) == c->was[k]) continue;
			snprintf(why, sizeof why, "unexpected instruction at %08x", (unsigned)at);
			return false;
		}
	}
	for (int i = 0; i < NREFS; ++i) {
		uint32_t at = refs[i].at, expected = ref_value(refs[i].which, true);
		if (emu_read32(at) == expected && rom_u32(at - BUS) == expected) continue;
		snprintf(why, sizeof why, "unexpected table reference at %08x", (unsigned)at);
		return false;
	}
	return true;
}

/* the place from `from` (`n` bytes) free: 0xFF, as emu.c pads the copy */
static bool place_free(uint32_t from, uint32_t n) {
	for (uint32_t a = from; a < from + n; a += 4)
		if (emu_read32(a) != 0xFFFFFFFFu) {
			snprintf(why, sizeof why, "%08x is not free", (unsigned)a);
			return false;
		}
	return true;
}

/* ---- the deck as it is dealt ---- */

static uint8_t sits[XREG_IDS / 8];   /* (the hook's copy, written between frames) */
static bool dark_shelved;            /* (BN5's DarkChips of their own kept in the deck: soulmood.c's shelf has them) */

/* the registry's own DarkChips taken out of the copy, where they are shelved */
static void sits_shelved(void) {
	for (int i = 0; dark_shelved && i < xreg_count; ++i)
		if (xreg_rows[i].how == XREG_DARK) sits[xreg_rows[i].bn6 >> 3] &= (uint8_t)~(1u << (xreg_rows[i].bn6 & 7));
}

void xchips_dark_shelved(bool on) {
	dark_shelved = on;
	const uint8_t *bits = chips_sit_bits();
	if (bits) memcpy(sits, bits, sizeof sits);
	sits_shelved();
}

static bool operator_deck;

void xchips_deal_operator(bool on) { operator_deck = on; }

static HookAct deal(HookRegs *r, void *user) {
	(void)r;
	(void)user;
	uint16_t deck[BN6_DECK_SIZE];
	for (uint32_t i = 0; i < BN6_DECK_SIZE; ++i) deck[i] = hook_read16(BN6_BATTLE_DECK + 2 * i);
	int reg = hook_read8(BN6_BATTLE_REGULAR_FIRST) ? 1 : 0, tags = hook_read8(BN6_BATTLE_TAGS_FIRST) ? 2 : 0;
	unsigned gone;
	uint8_t here[sizeof sits];
	memcpy(here, sits, sizeof here);
	if (operator_deck) {
		for (int id = XREG4_CANN_MODE; id <= XREG4_FINAL_GUN; ++id)
			here[id >> 3] &= (uint8_t)~(1u << (id & 7));
	}
	int out = partner_call_out();
	if (out) here[out >> 3] |= (uint8_t)(1u << (out & 7));
	int taken = xrec_deck_sit_out(deck, BN6_DECK_SIZE, here, reg + tags, &gone);
	if (!taken) return HOOK_CONTINUE;
	for (uint32_t i = 0; i < BN6_DECK_SIZE; ++i) hook_write16(BN6_BATTLE_DECK + 2 * i, deck[i]);
	if (emu_debug_on()) fprintf(stderr, "chips: %d of the folder's chips sat out of the battle's deck\n", taken);
	/* (the Regular chip or a TagChip sat out: the deck's first chips are
	 * others now) */
	if (reg && (gone & 1)) hook_write8(BN6_BATTLE_REGULAR_FIRST, 0);
	if (tags && (gone >> reg & 3)) hook_write8(BN6_BATTLE_TAGS_FIRST, 0);
	return HOOK_CONTINUE;
}

/* ---- the install ---- */

/* the image, the routines and the changes written (all checked) */
static void write_all(const uint8_t *img, uint32_t len) {
	emu_write(CHIPS_FREE, img, len);
	uint8_t code[XPACK_SIZE];
	xchips_pack_code(code);
	emu_write(CHIPS_CODE, code, sizeof code);
	for (int i = 0; i < NCODE; ++i)
		for (int k = 0; k < code_changes[i].n; ++k) {
			uint16_t v = code_changes[i].now[k];
			uint8_t b[2] = { (uint8_t)v, (uint8_t)(v >> 8) };
			emu_write(code_changes[i].at + 2u * (uint32_t)k, b, 2);
		}
	for (int i = 0; i < NREFS; ++i) {
		uint32_t v = ref_value(refs[i].which, false);
		uint8_t b[4] = { (uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24) };
		emu_write(refs[i].at, b, sizeof b);
	}
}

static void install_hooks(void) {
	if (!emu_hook(BN6_DECK_DEALT, deal, NULL)) fprintf(stderr, "chips: no hook on the deck's deal: BN5's chips play where they sit out\n");
	/* (without it the routine's own loop zeroes the save RAM's entries, a third of a frame's work: xchips_pack.h) */
	if (!emu_hook(CHIPS_CODE + XPACK_CLEAR_HOOK, xchips_pack_cleared, NULL))
		fprintf(stderr, "chips: no hook on the pack's clear: its loop zeroes the save RAM's entries\n");
	if (!xchips_shown_install()) fprintf(stderr, "chips: no hook on the PET's computed powers: a moved SP's card reads past BN6's Navis\n");
}

static void install_vp_mark(void) {
	uint8_t mark[BN6_CHAT_GLYPH];
	uint32_t cell = (uint32_t)rom_glyph(CHIPS_VP_MARK);
	chips_vp_mark(mark, false);
	emu_write(BN6_CHIP_FONT + cell * BN6_CHIP_GLYPH, mark, BN6_CHIP_GLYPH);
	chips_vp_mark(mark, true);
	emu_write(BN6_CHAT_FONT + cell * BN6_CHAT_GLYPH, mark, BN6_CHAT_GLYPH);
	emu_write8(BN6_CHAT_FONT_WIDTHS + cell, 8);
}

static bool install(void) {
	if (!emu_ready() || !R.data || !R.layout) return false;
	/* The complete set is fixed before a core starts. */
	if (chips_table_bus() == CHIPS_RECORDS) return true;
	xchips_code_install();
	xchips_bn4_code_install();
	if (dev.alias) chips_alias(dev.alias, 1);
	uint32_t len;
	const uint8_t *img = chips_image(&len);
	why[0] = 0;
	if (!img || len > CHIPS_FREE_END - CHIPS_FREE || !unchanged() || !place_free(CHIPS_FREE, len)) {
		fprintf(stderr, "chips: BN6's chip tables not moved: %s\n", why[0] ? why : "no image, or the core's copy changed since");
		return false;
	}
	claims_begin("the chip registry (xchips_install.c)");
	write_all(img, len);
	install_vp_mark();
	xchips_charge_install();   /* (a Cross's charge takes the registry's chips; BN6's own way where it cannot) */
	/* (BN6's own records where the game reads them now, as a range moved: what reads BN6's record at its own place, a
	 * trace or the differential's pokes, reads the copy) */
	xv_moved_add(ref_value(0, true), CHIPS_RECORDS, CHIPS_BN6_RECORDS * BN6_CHIP_RECORD_SIZE);
	memcpy(sits, chips_sit_bits(), sizeof sits);
	sits_shelved();
	install_hooks();
	claims_end();
	if (!partner_call_install()) fprintf(stderr, "chips: virus call could not be installed\n");
	xchips_wide_install();
	xncp_install();   /* (BN5's NaviCust program SoulT+1 as BN6's program 48, from Double Team DS) */
	xnavi_dark_records_remake();   /* (the chip AI's records from the grown tables: the moved chips' among them, xnavi_dark.h) */
	chips_installed(true);
	if (emu_debug_on()) fprintf(stderr, "chips: %d slots, names and art in the core's copy (%u bytes)\n", CHIPS_IDS, (unsigned)len);
	return true;
}

bool xchips_install(void) {
	/* (written down for the Arena's cores as they are made: xinstall_log.h) */
	xlog_begin();
	bool ok = install();
	xlog_end();
	return ok;
}

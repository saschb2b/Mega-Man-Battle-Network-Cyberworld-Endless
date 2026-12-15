/* A carried MegaMan in an Arena core (arena_loadout.h). The addresses
 * are the ones the carried record is read from (online_snapshot.c), each
 * a bn6.h name (docs/rom/). */
#include "arena_loadout.h"

#include "chip_entry.h"
#include "xchips_partner.h"

#include <stdio.h>

#include "bn6.h"
#include "online_chips.h"
#include "protocol.h"

#define CHIP_ID(e)   chip_entry_id(e)   /* a folder entry (chip_entry.h) */
#define CHIP_CODE(e) (chip_entry_code(e) & 0x1Fu)
#define CODE_STAR    26                          /* '*', the last code */
#define HP_MOST      9999

/* false, the reason said in `why` */
#define REFUSE(...) ((why && n ? (void)snprintf(why, n, __VA_ARGS__) : (void)0), false)

/* a chip id the cores hold: one this game has a record of, BN6's own or
 * the chip registry's (BN5's chips and BN4's from protocol v17, the same
 * in every game of the NetPass's full set, docs/multirom/chip-registry.md;
 * online_chips.h), a pending one sitting out of the deck on both cores */
static bool chip_held(unsigned id) { return partner_ai((int)id) || online_chip_known(id); }

bool arena_loadout_check(const OnlineLoadout *l, char *why, size_t n) {
	int calls = 0;
	for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		uint16_t e = l->folder[i];
		if (e == 0xFFFF || !CHIP_ID(e)) continue;
		if (partner_ai((int)CHIP_ID(e)) && ++calls > 1) return REFUSE("only one virus partner fits in a folder");
		if (!chip_held(CHIP_ID(e))) return REFUSE("the folder holds chip %u, which this game has no record of", CHIP_ID(e));
		if (CHIP_CODE(e) > CODE_STAR) return REFUSE("the folder holds a chip of code %u, which BN6 has not", CHIP_CODE(e));
	}
	if (!l->max_hp || l->max_hp > HP_MOST) return REFUSE("MegaMan's max HP (%u) is not one BN6 holds", l->max_hp);
	return true;
}

static void write16(const ArenaMemory *m, uint32_t at, uint16_t v) {
	m->write8(m->context, at, (uint8_t)v);
	m->write8(m->context, at + 1, (uint8_t)(v >> 8));
}

static void write_bytes(const ArenaMemory *m, uint32_t at, const uint8_t *data, unsigned count) {
	for (unsigned i = 0; i < count; ++i) m->write8(m->context, at + i, data[i]);
}

static uint8_t read8(const ArenaMemory *m, uint32_t at) {
	return (uint8_t)(m->read32(m->context, at & ~3u) >> (8 * (at & 3u)));
}

static uint32_t marks_base(const ArenaMemory *m) {
	uint32_t marks = m->read32(m->context, BN6_TOOLKIT + BN6_TOOLKIT_CHIP_MARKS);
	return marks >= BN6_EWRAM && marks <= BN6_EWRAM_END - BN6_PACK_EXT_IDS ? marks : 0;
}

static void mark_id(const ArenaMemory *m, uint32_t marks, unsigned id) {
	if (id > 0 && id < BN6_PACK_EXT_IDS)
		m->write8(m->context, marks + id, (uint8_t)(read8(m, BN6_CHIP_KEYS + id) ^ BN6_CHIP_KEY_XOR));
}

void arena_loadout_mark_chips(const ArenaMemory *m, const uint16_t *entries, unsigned count) {
	uint32_t marks = marks_base(m);
	if (!marks || !entries) return;
	for (unsigned i = 0; i < count; ++i)
		if (entries[i] != 0xFFFF) mark_id(m, marks, CHIP_ID(entries[i]));
}

void arena_loadout_mark_range(const ArenaMemory *m, unsigned first, unsigned last) {
	uint32_t marks = marks_base(m);
	if (!marks) return;
	for (unsigned id = first; id <= last && id < BN6_PACK_EXT_IDS; ++id) mark_id(m, marks, id);
}

/* an event flag set or cleared (BN6_EVENT_FLAGS: a bit a flag, its byte's highest first) */
static void write_flag(const ArenaMemory *m, unsigned flag, bool on) {
	uint32_t at = BN6_EVENT_FLAGS + flag / 8;
	uint8_t byte = read8(m, at);
	uint8_t bit = (uint8_t)(0x80u >> (flag & 7));
	m->write8(m->context, at, on ? (uint8_t)(byte | bit) : (uint8_t)(byte & ~bit));
}

bool arena_loadout_install(const ArenaMemory *m, const OnlineLoadout *l, char *why, size_t n) {
	if (!arena_loadout_check(l, why, n)) return false;
	uint32_t folder = m->read32(m->context, BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	uint32_t pack = m->read32(m->context, BN6_TOOLKIT + BN6_TOOLKIT_PACK);
	if ((folder & 1u) || folder < BN6_EWRAM || folder > BN6_EWRAM_END - 2 * BN6_FOLDER_ENTRIES ||
		pack < BN6_EWRAM || pack > BN6_EWRAM_END - BN6_PACK_IDS * BN6_PACK_ENTRY)
		return REFUSE("the core's folder is not where BN6 keeps it (%#x)", folder);
	/* the first folder, its ownership marks (BN6's Custom screen and battle hand anti-cheat turns unmarked chips into
	 * blank chip 389), and the pack's own ids (its extension, BN5's chips' counts, is the pack's clear's at NEW GAME: a
	 * carried pack is the folder's alone, arena_wire.h) */
	for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) write16(m, folder + 2 * i, l->folder[i]);
	arena_loadout_mark_chips(m, l->folder, BN6_FOLDER_ENTRIES);
	for (unsigned id = 0; id < BN6_PACK_IDS; ++id) write_bytes(m, pack + id * BN6_PACK_ENTRY, l->pack[id], BN6_PACK_ENTRY);
	write_bytes(m, BN6_NAVICUST_PLACED, l->board, ONLINE_BOARD_BYTES);
	write_bytes(m, BN6_NAVICUST_GRID, l->grid, ONLINE_BOARD_CELLS);
	/* (a NetBattle begins whole: HP at its max) */
	write16(m, BN6_NAVI_HP, l->max_hp);
	write16(m, BN6_NAVI_MAX_HP, l->max_hp);
	write16(m, BN6_NAVI_BASE_MAX_HP, l->base_hp);
	const struct { uint32_t at; uint8_t v; } bytes[] = {
		{ BN6_NAVI_ATTACK, l->attack }, { BN6_NAVI_SPEED, l->speed }, { BN6_NAVI_CHARGE, l->charge },
		{ BN6_NAVI_REG, l->regular_mb }, { BN6_NAVI_MEGA_LEVEL, l->mega_limit }, { BN6_NAVI_GIGA_LEVEL, l->giga_limit },
		{ BN6_NAVI_FOLDER1_REG, l->regular }, { BN6_NAVI_FOLDER1_TAG, l->tag[0] }, { BN6_NAVI_FOLDER1_TAG2, l->tag[1] },
	};
	for (size_t i = 0; i < sizeof bytes / sizeof *bytes; ++i) m->write8(m->context, bytes[i].at, bytes[i].v);
	for (unsigned i = 0; i < 5; ++i) write_flag(m, BN6_FLAG_HEAT_CROSS + i, l->crosses >> i & 1u);
	write_flag(m, BN6_FLAG_BEAST_OUT, l->beast != 0);
	return true;
}

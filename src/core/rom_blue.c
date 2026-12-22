/* Blue Moon (USA) as the source for BN4's existing installers. The recipes
 * name Red Sun addresses, including the targets inside code blocks. Rebase
 * just the regions they read, in place. The native map, encounter, chip art,
 * sprite and song pointers stay in Blue Moon coordinates. docs/rom/bn4.md,
 * Blue Moon. tools/bn4_blue.py checks the resulting blocks against both ROMs. */
#include "rom_blue.h"

#include <string.h>

#include "bn4.h"
#include "bn4_blue.h"
#include "bn6_chips.h"
#include "bytes.h"
#include "chip_entry.h"
#include "thumb_reloc.h"

#define BUS 0x08000000u
#define OFF(a) ((a) - BUS)

/* Only the target bands reached by BLs crossing a move boundary. Calls
 * within a band retain their displacement. */
static uint32_t call_shift(uint32_t to, uint32_t shift) {
	if (to <= OFF(BN4_GET_CHIP)) return 0;
	if (to >= BN4_MAP_CALLS + BN4_BLUE_MAPS && to <= BN4_MAP_CALLS_LAST + BN4_BLUE_MAPS) return BN4_BLUE_MAPS;
	if (to >= BN4_MENU_CALLS + BN4_BLUE_SCREEN && to <= BN4_MENU_CALLS_LAST + BN4_BLUE_SCREEN) return BN4_BLUE_SCREEN;
	if (to >= BN4_ACTOR_CALLS + BN4_BLUE_ACTORS && to <= BN4_ACTOR_PTR_LAST + BN4_BLUE_ACTORS) return BN4_BLUE_ACTORS;
	if (to >= OFF(BN4_REMAINDER) + BN4_BLUE_SOUND && to <= BN4_DIV_LAST + BN4_BLUE_SOUND) return BN4_BLUE_SOUND;
	return shift;
}

/* Aligned pointers, including their Thumb bit. The bands are narrow:
 * packed numbers and pairs of instructions can also start with 08. */
static uint32_t target(uint32_t a) {
	if (a == OFF(BN4_MENU_SPRITE_PTRS) + BN4_BLUE_MAPS) return a - BN4_BLUE_MAPS;
	if (a >= BN4_BRACKET_DATA + BN4_BLUE_SCREEN && a < BN4_SPAWN_LISTS_END + BN4_BLUE_SCREEN) return a - BN4_BLUE_SCREEN;
	if (a == OFF(BN4_MENU_SPRITE_TYPES) + BN4_BLUE_ACTORS ||
	    (a >= BN4_ACTORS + BN4_BLUE_ACTORS && a <= BN4_ACTOR_PTR_LAST + BN4_BLUE_ACTORS)) return a - BN4_BLUE_ACTORS;
	if (a >= BN4_LATE_PTR_FIRST + BN4_BLUE_SOUND && a <= BN4_LATE_PTR_LAST + BN4_BLUE_SOUND) return a - BN4_BLUE_SOUND;
	if (a == BN4_MENU_FIRST + BN4_BLUE_LINES || (a >= BN4_PLATE_LINES + BN4_BLUE_LINES && a < OFF(BN4_PLATE_SHEET_A) - BN4_BLUE_LINES))
		return a - BN4_BLUE_LINES;
	if (a == OFF(BN4_PLATE_SHEET_A) - BN4_BLUE_LINES || a == OFF(BN4_PLATE_SHEET_B) - BN4_BLUE_LINES) return a + BN4_BLUE_LINES;
	if (a == OFF(BN4_BRACKET_TILES) - BN4_BLUE_TILES) return a + BN4_BLUE_TILES;
	if ((a >= OFF(BN4_BRACKET_PALETTE) - BN4_BLUE_ART && a < OFF(BN4_BRACKET_ART_END) - BN4_BLUE_ART) ||
	    a == BN4_CHIP_ICON_FIRST - BN4_BLUE_ART) return a + BN4_BLUE_ART;
	return a;
}

static void code(uint8_t *d, uint32_t begin, uint32_t end, uint32_t shift) {
	if (shift) memmove(d + begin, d + begin + shift, end - begin);
	for (uint32_t i = begin; i + 4 <= end; i += 2) {
		uint32_t to;
		if (thumb_bl_read(d, i, shift, &to)) {
			uint32_t delta = call_shift(to, shift);
			if (delta != shift) thumb_bl_write(d, i, 0, to - delta);
			i += 2;
		} else if (!(i & 3)) {
			uint32_t a = OFF(get32(d + i));
			if (a < 0x800000u) put32(d + i, BUS + target(a));
		}
	}
}

static void table(uint8_t *d, uint32_t at, int n, int delta) {
	for (int i = 0; i < n; ++i, at += 4) put32(d + OFF(at), get32(d + OFF(at)) + (uint32_t)delta);
}

/* Both the compressed tiles and the lit lines are shorter. Keep the
 * sheets and maps at the offsets the bracket installer expects. */
static void bracket(uint8_t *d) {
	code(d, BN4_MENU_LOOKUP, BN4_MENU_LOOKUP_END, 0);
	code(d, OFF(BN4_MENU_SPRITE_PTRS), OFF(BN4_MENU_SPRITE_PTRS) + 6 * 4, BN4_BLUE_MAPS);
	code(d, BN4_BRACKET_DATA, BN4_BRACKET_END, BN4_BLUE_SCREEN);
	code(d, BN4_SPAWN_LISTS, BN4_SPAWN_LISTS_END, BN4_BLUE_SCREEN);
	code(d, BN4_FREE_PLATES, BN4_FREE_PLATES_END, BN4_BLUE_SCREEN);
	code(d, OFF(BN4_MENU_SPRITE_TYPES), BN4_MENU_TYPES_END, BN4_BLUE_ACTORS);
	code(d, BN4_PLATE_DATA, BN4_PLATE_END, BN4_BLUE_ACTORS);
	uint32_t sheets = OFF(BN4_PLATE_SHEET_A), pal = OFF(BN4_BRACKET_PALETTE), tiles = OFF(BN4_BRACKET_TILES);
	memmove(d + BN4_PLATE_LINES, d + BN4_PLATE_LINES + BN4_BLUE_LINES, sheets - BN4_PLATE_LINES - 2 * BN4_BLUE_LINES);
	memmove(d + sheets, d + sheets - BN4_BLUE_LINES, OFF(BN4_PLATE_SHEET_B_END) - sheets);
	memset(d + sheets - 2 * BN4_BLUE_LINES, 0, 2 * BN4_BLUE_LINES);
	memmove(d + pal, d + pal - BN4_BLUE_ART, OFF(BN4_BRACKET_ART_END) - pal);
	uint32_t gap = BN4_BLUE_ART - BN4_BLUE_TILES;
	memmove(d + tiles, d + tiles - BN4_BLUE_TILES, pal - tiles - gap);
	memset(d + pal - gap, 0, gap);
}

/* The same run has the same drops with either cartridge. These are
 * the differing (enemy, column, code) triples in the virus rows. The
 * same edits apply to both HP bands. Three late Navi rows change ids. */
static void rewards(uint8_t *rows) {
	static const struct { uint8_t enemy, column, code; } fixes[] = {
		{ 1, 5, 11 }, { 2, 5, 11 }, { 3, 5, 6 }, { 3, 7, 6 }, { 4, 5, 6 }, { 5, 7, 5 },
		{ 6, 6, 5 }, { 7, 7, 5 }, { 7, 9, 7 }, { 8, 7, 5 }, { 8, 9, 7 }, { 9, 7, 3 },
		{ 9, 9, 5 }, { 10, 7, 4 }, { 10, 9, 5 }, { 13, 5, 11 }, { 13, 6, 11 }, { 13, 7, 11 },
		{ 14, 7, 11 }, { 15, 7, 7 }, { 16, 7, 7 }, { 17, 7, 8 }, { 18, 7, 8 }, { 19, 8, 14 },
		{ 19, 9, 14 }, { 21, 8, 9 }, { 21, 9, 9 }, { 23, 8, 21 }, { 23, 9, 21 }, { 43, 5, 13 },
		{ 43, 7, 13 }, { 44, 7, 19 }, { 45, 7, 19 }, { 46, 7, 2 }, { 55, 5, 14 }, { 55, 7, 14 },
		{ 56, 7, 14 }, { 57, 7, 24 }, { 58, 7, 24 }, { 59, 8, 14 }, { 59, 9, 14 }, { 67, 6, 8 },
		{ 68, 6, 8 }, { 69, 8, 18 }, { 69, 9, 18 }, { 71, 8, 5 }, { 71, 9, 5 }, { 73, 7, 9 },
		{ 74, 5, 14 }, { 75, 7, 11 }, { 76, 7, 22 }, { 77, 6, 9 }, { 77, 7, 11 }, { 77, 8, 14 },
		{ 79, 6, 11 }, { 79, 7, 11 }, { 81, 6, 24 }, { 81, 7, 24 }, { 83, 6, 14 }, { 83, 7, 14 },
		{ 91, 7, 25 }, { 92, 7, 25 }, { 93, 7, 6 }, { 94, 7, 6 }, { 95, 7, 12 }, { 96, 7, 12 },
		{ 97, 8, 12 }, { 97, 9, 12 }, { 99, 8, 10 }, { 99, 9, 10 }, { 101, 8, 24 }, { 101, 9, 24 },
		{ 109, 7, 13 }, { 110, 7, 21 }, { 111, 7, 8 }, { 112, 7, 11 }, { 113, 6, 21 }, { 113, 7, 11 },
		{ 114, 7, 8 }, { 114, 8, 13 }, { 115, 7, 9 }, { 116, 7, 9 }, { 117, 7, 22 }, { 118, 7, 22 },
		{ 119, 7, 19 }, { 120, 7, 19 },
	};
	memmove(rows, rows + BN4_BLUE_ACTORS, BN4_ENEMY_COUNT * 40);
	for (int band = 0; band < 2; ++band) {
		uint8_t *base = rows + band * 20;
		for (size_t i = 0; i < sizeof fixes / sizeof *fixes; ++i) {
			uint8_t *p = base + fixes[i].enemy * 40 + fixes[i].column * 2;
			put16(p, chip9_entry(chip9_id(get16(p)), fixes[i].code));
		}
		for (int j = 0; j < 10; ++j) put16(base + 228 * 40 + 2 * j, chip9_entry(301, 23));
		for (int k = 229; k <= 230; ++k)
			for (int j = 6; j < 10; ++j) put16(base + k * 40 + 2 * j, chip9_entry(308, 0));
	}
}

static uint8_t *icon(uint8_t *d, unsigned chip) {
	uint32_t rec = OFF(BN4_CHIP_RECORDS) + chip * BN6_CHIP_RECORD_SIZE;
	return d + OFF(get32(d + rec + BN6_CHIP_ICON_PTR));
}

/* The Arena compares every installed byte, including the chip icons.
 * The four edition stripes use the same pairs of tile rows as chip 180
 * in this cartridge. Leave their pictures, palettes and pointers alone. */
static void battle_icons(uint8_t *d) {
	static const unsigned chips[] = { 5, 6, 42, 43 };
	const uint8_t *from = icon(d, 180);
	for (size_t i = 0; i < sizeof chips / sizeof *chips; ++i) {
		uint8_t *to = icon(d, chips[i]);
		memcpy(to + 80, from + 4, 8);
		memcpy(to + 112, from + 100, 8);
	}
}

void rom_blue_prepare(uint8_t *d) {
	code(d, BN4_BATTLE_HELPERS, BN4_HELPERS_END, 0);
	code(d, BN4_ATTACK_CALLS, BN4_ATTACK_CALLS_END, 0);
	code(d, BN4_EFFECT_CALLS, BN4_EFFECT_CALLS_END, 0);
	code(d, BN4_FIELD_CALLS, BN4_FIELD_CALLS_END, 0);
	code(d, BN4_HIT_CALLS, BN4_HIT_CALLS_END, 0);
	code(d, BN4_STATUS_CALLS, BN4_STATUS_CALLS_END, 0);
	code(d, BN4_ICON_CALLS, BN4_ICON_CALLS_END, 0);
	code(d, BN4_ACTORS, BN4_ACTORS_END, BN4_BLUE_ACTORS);
	table(d, BN4_T1_TYPES, BN4_TYPES_T1_COUNT, -(int)BN4_BLUE_ACTORS);
	table(d, BN4_T3_TYPES, BN4_TYPES_T3_COUNT, -(int)BN4_BLUE_ACTORS);
	table(d, BN4_T4_TYPES, BN4_TYPES_T4_COUNT, -(int)BN4_BLUE_ACTORS);
	rewards(d + OFF(BN4_REWARD_ROWS));
	memmove(d + OFF(BN4_REMAINDER), d + OFF(BN4_REMAINDER) + BN4_BLUE_SOUND, 6);
	/* The MP2K copier includes key zero. Its unused kit entry starts
	 * with a pointer, which survives in the Arena's install record. */
	table(d, BN4_DRUM_KIT + BN4_BLUE_SOUND, 1, -(int)BN4_BLUE_SOUND);
	battle_icons(d);
	bracket(d);
	uint32_t panels = OFF(BN4_PANEL_TILESET), names = OFF(BN4_CHIP_ICON_PAL), descs = OFF(BN4_CHIP_DESCS);
	memmove(d + panels, d + panels - BN4_BLUE_ART, BN4_FACE_PALS_END - panels);
	table(d, BN4_PANEL_ANIM_1, BN4_PANEL_ANIM_FRAMES, BN4_BLUE_ART);
	table(d, BN4_PANEL_ANIM_5, BN4_PANEL_ANIM_FRAMES, BN4_BLUE_ART);
	memmove(d + names, d + names - BN4_BLUE_ART, BN4_NAMES_END - names);
	memmove(d + descs, d + descs - BN4_BLUE_DESCS, BN4_DESCS_END - descs);
}

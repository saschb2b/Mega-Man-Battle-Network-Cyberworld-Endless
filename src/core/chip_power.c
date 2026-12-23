/* A chip's power on its card (chip_power.h). */
#include "chip_power.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "bn4.h"
#include "bn5_chips.h"
#include "bn6.h"
#include "bytes.h"
#include "chips.h"
#include "rom.h"
#include "xchips_moved.h"

#define BUS 0x08000000u
#define LAST_STEP (BN6_NAVI_POWER_STEPS - 1)   /* a row's last column: no best time, or one past every step's */

static uint8_t best[2 * BN6_NAVI_POWER_ROWS];   /* MegaMan's best times as BN6 keeps them (chip_power_times) */
static bool timed;
static struct { int id, power; } written[4];    /* (chip_power_written: BN6's four DarkChips) */

void chip_power_times(const uint8_t *times) {
	timed = times != NULL;
	if (times) memcpy(best, times, sizeof best);
}

void chip_power_written(int id, int power) {
	for (int i = 0; i < (int)(sizeof written / sizeof *written); ++i) {
		if (written[i].id && written[i].id != id) continue;
		written[i].id = id;
		written[i].power = power;
		return;
	}
}

/* frames as BN6 times them, h:m:s and hundredths in BCD (bn6f
 * memory_bcd_8000D84; a u16 never reaches its cap) */
static uint32_t bcd2(unsigned v) { return (v / 10 % 10) << 4 | v % 10; }
static uint32_t time_bcd(unsigned frames) {
	return bcd2(frames / 216000) << 24 | bcd2(frames % 216000 / 3600) << 16 | bcd2(frames % 3600 / 60) << 8 | bcd2(frames % 60 * 100 / 60);
}

/* the column of BN6's Navi `row` by MegaMan's best time against him: the
 * first of ten times it is not past, the last past them all (bn6f
 * sub_8010C76) */
static int step_of(int row) {
	uint32_t t = time_bcd(get16(best + 2 * row));
	int step = 0;
	while (step < LAST_STEP && t > rom_u32(rom_off(BN6_NAVI_TIME_STEPS) + 4u * (uint32_t)step)) ++step;
	return step;
}

/* a game's table of its Navis' powers, a row a Navi of the same eleven columns in each */
static int table_power(const uint8_t *rom, uint32_t table, int row, int step) {
	return get16(rom + (table - BUS) + 2u * (uint32_t)(BN6_NAVI_POWER_STEPS * row + step));
}

/* Another game's computed power, `entry` of BN6's grown table
 * (docs/multirom/chips-code.md, Computed powers), as the routine moved there
 * answers in the PET (src/emu/xchips_shown.h): no time is kept of its Navis,
 * so the last of the Navi's row */
static int moved_power(int entry) {
	if (entry >= XREG4_POWER_FIRST) {
		if (!xrom_loaded(XROM_BN4_RED_SUN_US)) return CHIP_POWER_NONE;
		const uint8_t *bn4 = XR[XROM_BN4_RED_SUN_US].data;
		int power = BN6_CHIP_POWER_FIRST + entry - XREG4_POWER_FIRST;
		if (power == BN4_REDSUN_POWER_NO) return bn4[BN4_REDSUN_POWER - BUS + BN4_SUN_BASE];
		if (power == BN4_BLUEMOON_POWER_NO) return bn4[BN4_BLUEMOON_POWER - BUS + BN4_SUN_BASE];
		/* (the SPs, then the DS chips by the same rows: no Hole on a field that is none) */
		int row = power - (power < BN4_DS_POWER_FIRST ? BN4_SP_POWER_FIRST : BN4_DS_POWER_FIRST);
		return row >= 0 && row < BN4_DS_POWER_ROWS ? table_power(bn4, BN4_DS_POWERS, row, LAST_STEP) : CHIP_POWER_NONE;
	}
	for (int i = 0; i < xchips_powers_count && xrom_loaded(XROM_BN5_DS_US); ++i) {
		int row = xchips_powers[i].bn5 + BN6_CHIP_POWER_FIRST - BN5_SP_POWER_FIRST;
		if (xchips_powers[i].bn6 == entry && row >= 0 && row < BN5_SP_POWER_ROWS)
			return table_power(XR[XROM_BN5_DS_US].data, BN5_SP_POWERS, row, LAST_STEP);
	}
	return CHIP_POWER_NONE;
}

/* BN6's card's own tests in its order (Gregar 0x0811A830), its record's power `power` */
static int power_of(const uint8_t *rec, int power, bool by_times) {
	uint8_t flags = rec[BN6_CHIP_EFFECT_FLAGS];
	if (flags & BN6_SORT_ODD_FLAG) return CHIP_POWER_ODD;
	if (!(flags & BN6_CHIP_SHOWS_POWER)) return CHIP_POWER_NONE;
	if (power < BN6_NAVI_POWER_FIRST) return power;
	int row = power - BN6_NAVI_POWER_FIRST;
	if (row < BN6_NAVI_POWER_ROWS) return table_power(R.data, BN6_NAVI_POWERS, row, by_times ? step_of(row) : LAST_STEP);
	return moved_power(power - BN6_CHIP_POWER_FIRST);
}

int chip_power_fresh(int id) {
	const uint8_t *rec = chips_record(id);
	return rec ? power_of(rec, get16(rec + BN6_CHIP_ATTACK_POWER), false) : CHIP_POWER_NONE;
}

int chip_power_shown(int id) {
	const uint8_t *rec = chips_record(id);
	if (!rec) return CHIP_POWER_NONE;
	int power = get16(rec + BN6_CHIP_ATTACK_POWER);
	for (int i = 0; i < (int)(sizeof written / sizeof *written); ++i)
		if (written[i].id && written[i].id == id) power = written[i].power;
	return power_of(rec, power, timed);
}

void chip_power_words(int id, char *out, size_t n) {
	int power = chip_power_shown(id);
	if (power >= 0) snprintf(out, n, "%d", power);
	else snprintf(out, n, "%s", power == CHIP_POWER_ODD ? "???" : "");
}

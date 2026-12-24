/* A chip's power on its card (src/core/chip_power.h; docs/multirom/
 * chips-code.md, A chip's power on a card), over a made-up BN6 ROM: its
 * record's flags, a Navi chip SP's by MegaMan's best time, a power the
 * engine wrote, and another game's computed ones over made-up tables. */
#include "test_chip_power.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "bn5_chips.h"
#include "bn6.h"
#include "bytes.h"
#include "chip_power.h"
#include "chips.h"
#include "data.h"
#include "rom.h"
#include "xchips_moved.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define BUS 0x08000000u
enum { RECORDS = 0x1000, NAMES = 0x8000, DESCS = 0xA000 };   /* (the made-up ROM's tables, clear of BN6_NAVI_POWERS) */
enum { PLAIN = 1, HIDDEN, ODD, NAVI, SUN, MOON, SP4, DS4, SP5 };   /* (its chips) */

/* chip `id`'s record: its power and its effect flags */
static void record(int id, int power, int flags) {
	uint8_t *r = R.data + RECORDS + (uint32_t)id * BN6_CHIP_RECORD_SIZE;
	put16(r + BN6_CHIP_ATTACK_POWER, (uint16_t)power);
	r[BN6_CHIP_EFFECT_FLAGS] = (uint8_t)flags;
}

/* a game's table of its Navis' powers: row `row`'s eleven, 10 a step from `first` */
static void row_of(uint8_t *rom, uint32_t table, int row, int first) {
	for (int k = 0; k < BN6_NAVI_POWER_STEPS; ++k)
		put16(rom + (table - BUS) + 2 * (uint32_t)(BN6_NAVI_POWER_STEPS * row + k), (uint16_t)(first + 10 * k));
}

/* MegaMan's best time against every Navi `frames` */
static void timed(unsigned frames) {
	uint8_t t[2 * BN6_NAVI_POWER_ROWS];
	for (int i = 0; i < BN6_NAVI_POWER_ROWS; ++i) put16(t + 2 * i, (uint16_t)frames);
	chip_power_times(t);
}

static const char *words(int id) {
	static char out[12];
	chip_power_words(id, out, sizeof out);
	return out;
}

static void own_chips(void) {
	CHECK(chip_power_shown(PLAIN) == 220 && !strcmp(words(PLAIN), "220"), "a plain power is its record's number (%s)", words(PLAIN));
	CHECK(chip_power_shown(HIDDEN) == CHIP_POWER_NONE && !strcmp(words(HIDDEN), ""), "a record's power its flags hide is none (%s)", words(HIDDEN));
	/* (NumbrBl: the Net Square's trade had 1021 on its card) */
	CHECK(chip_power_shown(ODD) == CHIP_POWER_ODD && !strcmp(words(ODD), "???"), "one BN6 works out in the battle is ??? (%s)", words(ODD));
	CHECK(chip_power_shown(0) == CHIP_POWER_NONE && chip_power_shown(CHIPS_IDS) == CHIP_POWER_NONE && chip_power_shown(-1) == CHIP_POWER_NONE,
		"no chip has no power");
	ChipInfo ci;
	chip_info(NAVI, &ci);
	CHECK(ci.power == 200, "a Navi chip SP's power for the rolls is his row's last (%d)", ci.power);
	chip_info(ODD, &ci);
	CHECK(ci.power == 1021, "one of ??? keeps its record's for them (%d)", ci.power);
}

/* BN6's ten limits on a best time, 10 to 28 seconds: the row's column is that of the first the time is not past */
static void best_times(void) {
	static const struct { unsigned frames; int power; } at[] = { { 0, 100 }, { 600, 100 }, { 601, 110 }, { 720, 110 }, { 721, 120 }, { 1680, 190 },
		{ 1681, 200 }, { 3600, 200 }, { 0xFFFF, 200 } };
	chip_power_times(NULL);
	CHECK(chip_power_shown(NAVI) == 200, "a Navi chip SP before any game runs is his row's last (%d)", chip_power_shown(NAVI));
	for (unsigned i = 0; i < sizeof at / sizeof *at; ++i) {
		timed(at[i].frames);
		CHECK(chip_power_shown(NAVI) == at[i].power, "a Navi chip SP at a best time of %u frames is %d (%d)", at[i].frames, at[i].power, chip_power_shown(NAVI));
		CHECK(chip_power_fresh(NAVI) == 200, "... for the rolls his row's last whatever the time (%d)", chip_power_fresh(NAVI));
	}
	chip_power_times(NULL);
}

static void engine_wrote(void) {
	chip_power_written(PLAIN, 400);
	CHECK(chip_power_shown(PLAIN) == 400 && chip_power_fresh(PLAIN) == 220, "a power the engine wrote shows, the rolls' stays the ROM's (%d %d)",
		chip_power_shown(PLAIN), chip_power_fresh(PLAIN));
	chip_power_written(HIDDEN, 80);
	CHECK(chip_power_shown(HIDDEN) == CHIP_POWER_NONE, "... none where its record's flags hide it");
	chip_power_written(PLAIN, 220);
	CHECK(chip_power_shown(PLAIN) == 220, "... until it writes another (%d)", chip_power_shown(PLAIN));
}

/* Another game's computed powers: the last of a Navi's row whatever MegaMan's times, a sun's and a moon's in their
 * routines, none without its ROM */
static void other_games(uint8_t *five, uint8_t *four) {
	enum { SHOWN = BN6_CHIP_SHOWS_POWER | BN6_CHIP_COMPUTED_POWER, BN4 = XREG4_POWER_FIRST };
	record(SUN, BN4 + BN4_REDSUN_POWER_NO, SHOWN);
	record(MOON, BN4 + BN4_BLUEMOON_POWER_NO, SHOWN);
	record(SP4, BN4 + BN4_SP_POWER_FIRST + 1, SHOWN);
	record(DS4, BN4 + BN4_DS_POWER_FIRST + 3, SHOWN);
	record(SP5, BN6_CHIP_POWER_FIRST + xchips_powers[0].bn6, SHOWN);
	chips_forget();
	CHECK(chip_power_shown(SUN) == CHIP_POWER_NONE && chip_power_shown(SP4) == CHIP_POWER_NONE && chip_power_shown(SP5) == CHIP_POWER_NONE,
		"another game's computed powers are none without its ROM");
	four[BN4_REDSUN_POWER - BUS + BN4_SUN_BASE] = 100;
	four[BN4_BLUEMOON_POWER - BUS + BN4_SUN_BASE] = 200;
	row_of(four, BN4_DS_POWERS, 1, 30);
	row_of(four, BN4_DS_POWERS, 3, 130);
	row_of(five, BN5_SP_POWERS, xchips_powers[0].bn5 + BN6_CHIP_POWER_FIRST - BN5_SP_POWER_FIRST, 230);
	XR[XROM_BN5_DS_US].data = five;
	XR[XROM_BN4_RED_SUN_US].data = four;
	timed(0);
	CHECK(chip_power_shown(SUN) == 100 && chip_power_shown(MOON) == 200, "BN4's RedSun and BlueMoon by their routines (%d %d)",
		chip_power_shown(SUN), chip_power_shown(MOON));
	CHECK(chip_power_shown(SP4) == 130 && chip_power_shown(DS4) == 230, "BN4's Navi chips SP and DS the last of their rows (%d %d)",
		chip_power_shown(SP4), chip_power_shown(DS4));
	CHECK(chip_power_shown(SP5) == 330, "BN5's Navi chip SP the last of his row (%d)", chip_power_shown(SP5));
	chip_power_times(NULL);
}

int test_chip_power(void) {
	static RomLayout layout;
	const RomLayout *was = R.layout;
	uint8_t *six = R.data, *five = XR[XROM_BN5_DS_US].data, *four = XR[XROM_BN4_RED_SUN_US].data;
	uint8_t *made[3];
	for (int i = 0; i < 3; ++i) made[i] = calloc(ROM_SIZE, 1);
	if (!made[0] || !made[1] || !made[2]) { printf("FAIL %s: no memory for the made-up ROMs\n", __FILE__); exit(1); }
	layout.chip_data = RECORDS;
	for (int i = 0; i < 2; ++i) { layout.chip_names[i] = NAMES; layout.chip_descs[i] = DESCS; }
	R.data = made[0];
	R.layout = &layout;
	XR[XROM_BN5_DS_US].data = XR[XROM_BN4_RED_SUN_US].data = NULL;
	record(PLAIN, 220, BN6_CHIP_SHOWS_POWER);
	record(HIDDEN, 10, 0);
	record(ODD, 1021, BN6_CHIP_SHOWS_POWER | BN6_CHIP_COMPUTED_POWER | BN6_SORT_ODD_FLAG);
	record(NAVI, BN6_NAVI_POWER_FIRST + 2, BN6_CHIP_SHOWS_POWER | BN6_CHIP_COMPUTED_POWER);
	for (uint32_t k = 0; k < BN6_NAVI_TIME_STEP_COUNT; ++k) put32(R.data + (BN6_NAVI_TIME_STEPS - BUS) + 4 * k, 0x1000u + 0x200u * k + (k >= 5 ? 0x600u : 0));
	row_of(R.data, BN6_NAVI_POWERS, 2, 100);
	own_chips();
	best_times();
	engine_wrote();
	other_games(made[1], made[2]);
	R.data = six;
	R.layout = was;
	XR[XROM_BN5_DS_US].data = five;
	XR[XROM_BN4_RED_SUN_US].data = four;
	chips_forget();
	for (int i = 0; i < 3; ++i) free(made[i]);
	return failures;
}

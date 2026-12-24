/* What a chip is worth to a run (src/core/chip_worth.h;
 * docs/game/progression/chip-worth.md), over made-up ROMs: its records' MB,
 * BN5's brought to BN6's scale, the chips a run sees otherwise, and which
 * chips attack. */
#include "test_chip_worth.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn5.h"
#include "bn6.h"
#include "bytes.h"
#include "chip_worth.h"
#include "chips.h"
#include "rom.h"
#include "xchips_registry.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

enum { RECORDS = 0x1000, NAMES = 0x8000, DESCS = 0xA000 };   /* (the made-up BN6's tables) */
/* BN6's own ids, and the registry's for BN5's: the values of the project's own are by them */
enum { CANNON = 1, M_CANNON = 3, DRILARM = 51, CORNSHOT = 66, NUMBRBL = 138, AREAGRAB = 163, SLOGAUGE = 172, FULLCUST = 174, INVISIBL = 177, ANTINAVI = 186, BUGRSWRD = 305 };
enum { DRILARM1 = 208, DRILARM2, DRILARM3, REDFRUT3 = 440, NUMBRMAN_SP = 490, NUMBRMAN_DS };

/* a chip's record at `r`: its class, its MB, its power, its effect flags, and whether it strikes outright */
static void record(uint8_t *r, int type, int mb, int power, int flags, int lock_on) {
	r[BN6_CHIP_LIBRARY_TYPE] = (uint8_t)type;
	r[BN6_CHIP_MB] = (uint8_t)mb;
	put16(r + BN6_CHIP_ATTACK_POWER, (uint16_t)power);
	r[BN6_CHIP_EFFECT_FLAGS] = (uint8_t)flags;
	r[BN6_CHIP_LOCK_ON] = (uint8_t)lock_on;
}
static void six(int id, int mb, int power, int flags, int lock_on) {
	record(R.data + RECORDS + BN6_CHIP_RECORD_SIZE * (uint32_t)id, 0, mb, power, flags, lock_on);
}
/* (`gate`: 0 at any time, 1 while MegaMan is not dark, 2 while he is) */
static void five(uint8_t *rom, int id, int type, int mb, int power, int gate) {
	const XChipReg *r = xreg_at(id);
	CHECK(r != NULL, "chip %d is one of BN5's", id);
	if (!r) return;
	uint8_t *at = rom + BN5_CHIP_RECORDS + BN6_CHIP_RECORD_SIZE * (uint32_t)r->bn5;
	record(at, type, mb, power, power ? BN6_CHIP_SHOWS_POWER : 0, 0);
	at[BN5_CHIP_DARK_GATE] = (uint8_t)gate;
}

static void worth(void) {
	CHECK(chip_worth(CANNON) == 6 && chip_worth(M_CANNON) == 38, "a chip is worth its MB (%d %d)", chip_worth(CANNON), chip_worth(M_CANNON));
	CHECK(chip_worth(FULLCUST) > chip_worth(M_CANNON), "one that helps beside one that hits, by the same scale (%d %d)", chip_worth(FULLCUST), chip_worth(M_CANNON));
	/* (a record of ??? holds 1021, which no Cannon's 180 came near) */
	CHECK(chip_worth(NUMBRBL) < chip_worth(M_CANNON) && chip_worth(NUMBRBL) > chip_worth(CANNON), "a ??? chip among the others and not over them (%d)",
		chip_worth(NUMBRBL));
	CHECK(chip_worth(AREAGRAB) > chip_worth(M_CANNON) && chip_worth(INVISIBL) > chip_worth(M_CANNON), "AreaGrab's 8 MB and Invisibl's 30 count for more (%d %d)",
		chip_worth(AREAGRAB), chip_worth(INVISIBL));
	CHECK(chip_worth(ANTINAVI) < chip_worth(CANNON) && chip_worth(SLOGAUGE) < chip_worth(CANNON), "AntiNavi's 50 MB and SloGauge's 42 for less than a Cannon's 6 (%d %d)",
		chip_worth(ANTINAVI), chip_worth(SLOGAUGE));
	CHECK(chip_worth(0) == 0 && chip_worth(-1) == 0 && chip_worth(CHIPS_IDS) == 0, "no chip is worth nothing");
}

static void attacks(void) {
	CHECK(chip_attacks(CANNON) && chip_attacks(NUMBRBL), "a number or ??? on its card hits");
	CHECK(chip_attacks(CORNSHOT), "one that strikes outright hits, its card without a number");
	CHECK(chip_attacks(BUGRSWRD), "BugRSwrd hits, though neither says so");
	CHECK(!chip_attacks(FULLCUST) && !chip_attacks(AREAGRAB) && !chip_attacks(0), "one that helps doesn't, whatever its record's power, nor no chip");
}

/* BN5's last versions hold more MB than BN6's for the same damage; its Navis' chips and those that help don't */
static void other_games(uint8_t *rom) {
	five(rom, DRILARM1, 0, 28, 60, 0);
	five(rom, DRILARM2, 0, 51, 70, 0);
	five(rom, DRILARM3, 0, 64, 80, 0);
	five(rom, REDFRUT3, 0, 62, 0, 0);
	five(rom, NUMBRMAN_SP, 1, 66, 40, 1);
	five(rom, NUMBRMAN_DS, 1, 66, 1003, 2);
	XR[XROM_BN5_DS_US].data = rom;
	chips_forget();
	CHECK(chip_worth(DRILARM1) == 28, "BN5's up to 30 MB count as they are (%d)", chip_worth(DRILARM1));
	CHECK(chip_worth(DRILARM2) == 38 && chip_worth(DRILARM3) == 43, "past it two fifths of the rest (%d %d)", chip_worth(DRILARM2), chip_worth(DRILARM3));
	CHECK(chip_worth(DRILARM) == 32, "BN6's DrilArm keeps its own (%d)", chip_worth(DRILARM));
	CHECK(chip_worth(REDFRUT3) == 62 && chip_worth(NUMBRMAN_SP) == 66, "nor does it touch a chip that helps or a Navi's (%d %d)", chip_worth(REDFRUT3), chip_worth(NUMBRMAN_SP));
	/* (NumbrMan's DS chip did nothing in a run's battle, and stood in one Server in eight) */
	CHECK(chip_worth(NUMBRMAN_DS) < chip_worth(CANNON), "a chip BN5 lets out only for a dark MegaMan counts for less than a Cannon (%d)", chip_worth(NUMBRMAN_DS));
}

int test_chip_worth(void) {
	static RomLayout layout;
	const RomLayout *was = R.layout;
	uint8_t *own6 = R.data, *own5 = XR[XROM_BN5_DS_US].data, *own4 = XR[XROM_BN4_RED_SUN_US].data;
	uint8_t *made[2];
	for (int i = 0; i < 2; ++i) made[i] = calloc(ROM_SIZE, 1);
	if (!made[0] || !made[1]) { printf("FAIL %s: no memory for the made-up ROMs\n", __FILE__); exit(1); }
	layout.chip_data = RECORDS;
	for (int i = 0; i < 2; ++i) { layout.chip_names[i] = NAMES; layout.chip_descs[i] = DESCS; }
	R.data = made[0];
	R.layout = &layout;
	XR[XROM_BN5_DS_US].data = XR[XROM_BN4_RED_SUN_US].data = NULL;
	chips_forget();
	six(CANNON, 6, 40, BN6_CHIP_SHOWS_POWER, 1);
	six(M_CANNON, 38, 180, BN6_CHIP_SHOWS_POWER, 1);
	six(DRILARM, 32, 70, BN6_CHIP_SHOWS_POWER, 0);
	six(CORNSHOT, 38, 70, 0, 1);
	six(NUMBRBL, 69, 1021, BN6_CHIP_SHOWS_POWER | BN6_CHIP_COMPUTED_POWER | BN6_SORT_ODD_FLAG, 0);
	six(AREAGRAB, 8, 10, 0, 0);
	six(SLOGAUGE, 42, 0, 0, 0);
	six(FULLCUST, 50, 0, 0, 0);
	six(INVISIBL, 30, 0, 0, 0);
	six(ANTINAVI, 50, 0, 0, 0);
	six(BUGRSWRD, 80, 0, 0, 0);
	worth();
	attacks();
	other_games(made[1]);
	R.data = own6;
	R.layout = was;
	XR[XROM_BN5_DS_US].data = own5;
	XR[XROM_BN4_RED_SUN_US].data = own4;
	chips_forget();
	for (int i = 0; i < 2; ++i) free(made[i]);
	return failures;
}

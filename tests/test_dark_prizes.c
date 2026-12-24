/* What pays BN5's chips that wait for a dark power (docs/game/meta/darkchips.md,
 * Dark victories), over made-up ROMs whose records hold BN5's dark gates: no
 * find holds one, a results row pays a Navi's first chip in his DS chip's
 * place, and a dark win over a Darkloid pays his DS. */
#include "test_dark_prizes.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn5.h"
#include "bn6.h"
#include "bytes.h"
#include "chip_entry.h"
#include "chips.h"
#include "rom.h"
#include "xchips.h"
#include "xchips_registry.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

enum { RECORDS = 0x1000, NAMES = 0x8000, DESCS = 0xA000 };   /* (the made-up BN6's tables) */
enum { ANY_TIME, NOT_DARK, WHILE_DARK };                     /* (BN5_CHIP_DARK_GATE) */
/* BN5's ids: a Navi's chips are his V1, SP and DS in a row */
enum { HOLYDREM = 213, BLAKWING = 214, FIRST_NAVI = 224, LAST_NAVI = 278, OTHER = 208 };
enum { CODE_G = 6, CODE_S = 18 };
#define ZENNY(n) (uint16_t)(1u << 14 | (n))

/* a made-up BN5 record: its gate, a Navi chip's version, its one code */
static void five(uint8_t *rom, int x, int gate, int version, int code) {
	uint8_t *r = rom + BN5_CHIP_RECORDS + BN6_CHIP_RECORD_SIZE * (uint32_t)x;
	memset(r + BN6_CHIP_CODES, 0xFF, 4);
	r[BN6_CHIP_CODES] = (uint8_t)code;
	r[BN5_CHIP_DARK_GATE] = (uint8_t)gate;
	r[BN6_CHIP_PARAMS] = (uint8_t)version;
}

static uint16_t paid(int x, int code) { return xchips_reward_bn6((uint16_t)((unsigned)code << 9 | (unsigned)x)); }

static void finds(void) {
	int out = 0, kept = 0;
	for (int v1 = FIRST_NAVI; v1 <= LAST_NAVI; v1 += 3) {
		int id[3];
		for (int v = 0; v < 3; ++v) id[v] = xchips_run_chip(v1 + v);
		CHECK(id[0] && id[1] && id[2], "BN5's Navi chips %d on are a run's (%d %d %d)", v1, id[0], id[1], id[2]);
		out += xchips_kept_out(id[2]) && xchips_for_dark(id[2]);
		kept += xchips_kept_out(id[0]) || xchips_kept_out(id[1]);
	}
	CHECK(out == (LAST_NAVI - FIRST_NAVI) / 3 + 1 && !kept, "of each of BN5's Navis the DS chip alone is no find (%d out, %d wrongly)", out, kept);
	CHECK(xchips_kept_out(xchips_run_chip(BLAKWING)) && !xchips_kept_out(xchips_run_chip(HOLYDREM)) && !xchips_kept_out(xchips_run_chip(OTHER)),
		"nor is BlakWing, HolyDrem and a chip of any time are");
	CHECK(!xchips_for_dark(1) && !xchips_kept_out(1) && !xchips_for_dark(0), "BN6's own wait for nothing");
}

static void rows(void) {
	int other = 0;
	for (int v1 = FIRST_NAVI; v1 <= LAST_NAVI; v1 += 3) {
		uint16_t first = paid(v1, CODE_G), ds = paid(v1 + 2, CODE_G), sp = paid(v1 + 1, CODE_G);
		other += ds != first || (int)reward_chip_id(first) != xchips_run_chip(v1) || (int)reward_chip_id(sp) != xchips_run_chip(v1 + 1);
	}
	CHECK(!other, "a row's DS chip comes as its Navi's first, his others as they are (%d off)", other);
	CHECK(reward_chip_code(paid(FIRST_NAVI + 2, CODE_G)) == CODE_G && reward_chip_code(paid(FIRST_NAVI + 2, CODE_S)) == CODE_G, "... in a code that one has");
	CHECK(paid(BLAKWING, CODE_S) == ZENNY(XCHIPS_STAND_IN), "BlakWing, no Navi's, as the stand-in's zenny (%#x)", paid(BLAKWING, CODE_S));
}

static void darkloids(void) {
	static const int v1[] = { 260, 263, 266, 269 };
	for (int i = 0; i < 4; ++i) {
		int ai = BN5_NAVI_SHADEMAN + i, ds = xchips_darkloid_chip(ai, XCHIPS_VERSION_DS);
		CHECK(ds && ds == xchips_run_chip(v1[i] + 2) && xchips_kept_out(ds) && xchips_darkloid_chip(ai, 0) == xchips_run_chip(v1[i]),
			"the Darkloid of AI %d pays his DS for a dark win (%d)", ai, ds);
	}
	CHECK(!xchips_darkloid_chip(BN5_NAVI_BASS, XCHIPS_VERSION_DS), "another Navi of BN5's none here");
}

int test_dark_prizes(void) {
	static RomLayout layout;
	const RomLayout *was = R.layout;
	uint8_t *own6 = R.data, *own5 = XR[XROM_BN5_DS_US].data, *own4 = XR[XROM_BN4_RED_SUN_US].data;
	uint8_t *made6 = calloc(ROM_SIZE, 1), *made5 = calloc(ROM_SIZE, 1);
	if (!made6 || !made5) { printf("FAIL %s: no memory for the made-up ROMs\n", __FILE__); exit(1); }
	layout.chip_data = RECORDS;
	for (int i = 0; i < 2; ++i) { layout.chip_names[i] = NAMES; layout.chip_descs[i] = DESCS; }
	five(made5, OTHER, ANY_TIME, 0, CODE_G);
	five(made5, HOLYDREM, NOT_DARK, 0, CODE_G);
	five(made5, BLAKWING, WHILE_DARK, 0, CODE_S);
	for (int v1 = FIRST_NAVI; v1 <= LAST_NAVI; v1 += 3) {
		five(made5, v1, NOT_DARK, 0, CODE_G);
		five(made5, v1 + 1, NOT_DARK, XCHIPS_VERSION_SP, CODE_G);
		five(made5, v1 + 2, WHILE_DARK, XCHIPS_VERSION_DS, CODE_G);
	}
	R.data = made6;
	R.layout = &layout;
	XR[XROM_BN5_DS_US].data = made5;
	XR[XROM_BN4_RED_SUN_US].data = NULL;
	chips_forget();
	finds();
	rows();
	darkloids();
	R.data = own6;
	R.layout = was;
	XR[XROM_BN5_DS_US].data = own5;
	XR[XROM_BN4_RED_SUN_US].data = own4;
	chips_forget();
	free(made6);
	free(made5);
	return failures;
}

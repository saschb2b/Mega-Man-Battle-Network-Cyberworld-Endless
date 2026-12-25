/* The field a battle begins on: the panels MegaMan can begin on and the
 * traps he would slide into (docs/game/progression/encounter-groups.md,
 * MegaMan's panel; footing.h), and a Navi's battle set out by BN6's own
 * record of him (docs/game/bosses/guardians.md, His field; boss_field.h),
 * read from a made-up ROM. */
#include "test_battle_field.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_battler.h"
#include "boss_field.h"
#include "bytes.h"
#include "footing.h"
#include "rom.h"
#include "visitor_families.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

enum { HOLE = 1, PLAIN, CRACKED, POISON, HOLY, GRASS, ICE, VOLCANO, CONVEYOR, LAVA = 13 };   /* (BN6_PANEL_TYPE's numbers) */
enum { BN5_MAGNET = 5, BN5_LAVA = 8, BN5_HOLY = 9 };                                        /* (BN5's) */
enum { METTAUR = 1, WUNOTE = 52, HEATMAN = 1, BLASTMAN = 12 };
enum { IDS = 0x1000, LISTS = 0x2000, BLASTMAN_ID = 0x143 };   /* (the made-up ROM's tables) */

/* (visitor_families.c's, which reads the two games' fields: here the test's own) */
static int field[3][6];
int visitor_panel(const Encounter *e, int col, int row) {
	(void)e;
	return field[row][col];
}

static void plain_field(void) {
	for (int k = 0; k < 18; ++k) field[k / 6][k % 6] = PLAIN;
}

static void test_footing(void) {
	Encounter e = { 0 };
	CHECK(footing_start(&e) == 0x22, "MegaMan begins at column 2, row 2");
	for (int type = -1; type < 18; ++type) {
		bool sound = type == PLAIN || type == CRACKED || type == HOLY || type == GRASS || type == ICE;
		CHECK(footing_sound(type) == sound, "a panel of type %d %s", type, sound ? "is one to begin on" : "hurts, moves him or is none");
	}
	plain_field();
	field[1][1] = HOLE;
	CHECK(!footing_sound_at(&e, footing_start(&e)), "he begins over a hole");
	e.player = 0x21;
	CHECK(footing_start(&e) == 0x21 && footing_sound_at(&e, 0x21), "beside the hole he stands");
	field[1][0] = POISON;
	CHECK(!footing_sound_at(&e, 0x21), "he begins on poison");
	/* (BN5's records keep BN5's numbers) */
	field[1][0] = HOLY;
	CHECK(footing_sound_at(&e, 0x21), "holy is one of BN6's");
	e.xrecord = 0x08100000;
	field[1][0] = BN5_MAGNET;
	CHECK(!footing_sound_at(&e, 0x21), "BN5's magnet panel is no holy one");
	field[1][0] = BN5_HOLY;
	CHECK(footing_sound_at(&e, 0x21), "BN5's holy panel is no conveyor");
	field[1][0] = BN5_LAVA;
	CHECK(!footing_sound_at(&e, 0x21), "BN5's lava");
}

static void test_traps(void) {
	Encounter e = { 0 };
	e.nfoes = 2;
	e.foes[0].family = METTAUR;
	e.foes[1].family = WUNOTE;
	plain_field();
	CHECK(!footing_traps(&e), "WuNote's bushes on a plain field");
	field[0][3] = field[1][4] = ICE;
	CHECK(!footing_traps(&e), "ice on his own side moves no MegaMan");
	field[2][0] = ICE;
	CHECK(footing_traps(&e), "WuNote's bushes ahead of MegaMan's ice");
	field[2][0] = CONVEYOR + 3;
	CHECK(footing_traps(&e), "... and of a conveyor");
	e.foes[1].family = METTAUR;
	CHECK(!footing_traps(&e), "no trap without WuNote");
	e.foes[1] = (Foe){ FOE_NAVI, WUNOTE, 0, 0, 0, -1 };
	CHECK(!footing_traps(&e), "a Navi of WuNote's number is no WuNote");
}

/* one battle: its record `n` of the list, naming the entities `ents` */
static void record(int n, uint32_t at, const uint8_t (*ents)[4], int count) {
	uint8_t *rec = R.data + (BN6_BATTLE_LIST0 - 0x08000000u) + 16 * n;
	rec[0] = 0;   /* (the plain field) */
	put32(rec + 12, 0x08000000u + at);
	memcpy(R.data + at, ents, 4u * (size_t)count);
	R.data[at + 4u * (uint32_t)count] = 0xF0;
	rec[16] = 0xFF;   /* (the list's end, until the next is written over it) */
}

static Encounter navi_at(int family, int version) {
	Encounter e = { 0 };
	e.nfoes = 1;
	e.foes[0] = (Foe){ FOE_NAVI, family, version, 2, 2, -1 };
	e.nobj = 1;   /* (left from another version of him) */
	e.player = 0x11;
	boss_field_set(&e);
	return e;
}

static void test_navis(void) {
	static RomLayout layout;
	Encounter e = navi_at(BLASTMAN, 0);
	CHECK(e.foes[0].col == 4 && e.foes[0].row == 1 && !e.player && !e.nobj, "without a ROM he stands at column 5, row 2, on a bare field");
	R.data = calloc(ROM_SIZE, 1);
	if (!R.data) { CHECK(false, "no memory for a made-up ROM"); return; }
	layout.enemy_ids = IDS;
	R.layout = &layout;
	for (uint8_t v = 0; v < 2; ++v) memcpy(R.data + IDS + 3 * (BLASTMAN_ID + v), (uint8_t[3]){ v, 1, BLASTMAN }, 3);
	/* (a scripted fight beside a virus, then his own at V1 and at EX, a Mystery Data on the field with the cubes) */
	record(0, LISTS, (const uint8_t[][4]){ { 0x11, 0x34, 1, 0 }, { 0x11, 0x25, 0x43, 1 } }, 2);
	record(1, LISTS + 0x40, (const uint8_t[][4]){ { 0, 0x22, 0, 0 }, { 0x11, 0x25, 0x43, 1 }, { 0xA0, 0x31, 0, 0 }, { 0xA0, 0x14, 0, 0 } }, 4);
	record(2, LISTS + 0x80, (const uint8_t[][4]){ { 0, 0x21, 0, 0 }, { 0x11, 0x26, 0x44, 1 }, { 0xA0, 0x22, 0, 0 }, { 0x20, 0x13, 0x1F, 0 }, { 0xA0, 0x25, 0, 0 } }, 5);
	e = navi_at(BLASTMAN, 0);
	CHECK(e.foes[0].col == 4 && e.foes[0].row == 1 && e.player == 0x22, "BlastMan V1's places (%d,%d and %02x)", e.foes[0].col, e.foes[0].row, (unsigned)e.player);
	CHECK(e.nobj == 2 && e.obj[0].kind == FIELD_METAL << 4 && e.obj[0].panel == 0x31 && e.obj[1].kind == FIELD_METAL << 4 && e.obj[1].panel == 0x14,
		"BlastMan V1's metal cubes (%d: %02x, %02x)", e.nobj, (unsigned)e.obj[0].panel, (unsigned)e.obj[1].panel);
	for (int v = 1; v < 3; ++v) {   /* (his SP, whom this ROM has no battle of, as his EX) */
		e = navi_at(BLASTMAN, v);
		CHECK(e.foes[0].col == 5 && e.foes[0].row == 1 && e.player == 0x21 && e.nobj == 2 && e.obj[0].panel == 0x22 && e.obj[1].panel == 0x25 && e.foes[0].version == v,
			"BlastMan's field at version %d (%d,%d and %02x, %d objects)", v, e.foes[0].col, e.foes[0].row, (unsigned)e.player, e.nobj);
	}
	e = navi_at(HEATMAN, 0);
	CHECK(e.foes[0].col == 4 && e.foes[0].row == 1 && !e.player && !e.nobj, "a Navi BN6 has no battle of stands at column 5, row 2");
	free(R.data);
	R.data = NULL;
	R.layout = NULL;
}

int test_battle_field(void) {
	failures = 0;
	test_footing();
	test_traps();
	test_navis();
	return failures;
}

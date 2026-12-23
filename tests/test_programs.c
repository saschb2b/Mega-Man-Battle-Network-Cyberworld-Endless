/* BN6's programs that work on the net (docs/game/navicust.md, 12): how the
 * drafts offer them, which of Humor's and Poem's words the map leads to (on
 * a made-up archive), and the groups a lure changes. And the vendor's
 * workbench (4): a program on the board given its compressed shape, and the
 * drafts' packing by the codes the profile knows. And where a layer's own
 * programs lie, and the draft that answers the next area's floor (2). */
#include "test_programs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_shop.h"
#include "data.h"
#include "game.h"
#include "group_arc.h"
#include "group_endless.h"
#include "layer_objs.h"
#include "navicust.h"
#include "program_talk.h"
#include "rom.h"
#include "run.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

enum { OILBODY = 17, FISH, BATTERY, JUNGLE, MILLIONS = 22, HUMOR, POEM, SLIPRUNR };

/* ---- the drafts ---- */

/* Act 1's guardians' Field picks: the four elements' programs as one
 * between them, Humor and Poem as one, beside Millions and SlipRunr */
static void drafts(void) {
	static const int in[] = { OILBODY, FISH, BATTERY, JUNGLE, MILLIONS, HUMOR, POEM }, out[] = { 16, 32, 33, 34 };
	for (unsigned i = 0; i < sizeof in / sizeof *in; ++i)
		CHECK(navicust_offerable(in[i], 1) && navicust_build(in[i]) == BUILD_FIELD && navicust_about(in[i]), "program %d is a Field program from act 1", in[i]);
	for (unsigned i = 0; i < sizeof out / sizeof *out; ++i) CHECK(!navicust_in_pool(out[i]), "program %d is left out", out[i]);
	int got[49] = { 0 }, field = 0;
	for (uint32_t seed = 1; seed <= 4000; ++seed) {
		rng_seed(seed * 2654435761u);
		NaviProgram p[NAVICUST_DRAFT];
		int n = navicust_draft(3, p);
		for (int k = 0; k < n; ++k)
			if (navicust_build(p[k].program) == BUILD_FIELD) { ++got[p[k].program]; ++field; }
	}
	int lures = got[OILBODY] + got[FISH] + got[BATTERY] + got[JUNGLE], talks = got[HUMOR] + got[POEM];
	const int share[4] = { lures, talks, got[MILLIONS], got[SLIPRUNR] };
	for (int i = 0; i < 4; ++i)
		CHECK(share[i] * 100 > field * 21 && share[i] * 100 < field * 29, "act 1's Field picks: %d of %d of kind %d, not a quarter", share[i], field, i);
	for (int p = OILBODY; p <= JUNGLE; ++p) CHECK(got[p] * 5 > lures, "program %d: %d of the elements' %d", p, got[p], lures);
	CHECK(got[HUMOR] * 5 > talks * 2 && got[POEM] * 5 > talks * 2, "Humor %d and Poem %d alike", got[HUMOR], got[POEM]);
	/* (in a dive its battles are every diver's: no lure offered) */
	navicust_set_lures(false);
	CHECK(!navicust_offerable(FISH, 18) && navicust_in_pool(FISH) && navicust_offerable(MILLIONS, 18), "a dive's drafts leave the elements' programs out");
	for (uint32_t seed = 1; seed <= 400; ++seed) {
		rng_seed(seed * 2654435761u);
		NaviProgram p[NAVICUST_DRAFT];
		int n = navicust_draft(3, p);
		for (int k = 0; k < n; ++k) CHECK(!navicust_lure(p[k].program), "program %d drafted in a dive", p[k].program);
	}
	navicust_set_lures(true);
	const uint8_t held[] = { FISH * 4, HUMOR * 4 };
	CHECK(navicust_adds_nothing(FISH, held, 2) && !navicust_adds_nothing(BATTERY, held, 2) && navicust_adds_nothing(HUMOR, held, 2) &&
		!navicust_adds_nothing(POEM, held, 2), "a second Fish or Humor adds nothing, Battery and Poem do");
	CHECK(navicust_lure(OILBODY) == ELEM_FIRE && navicust_lure(FISH) == ELEM_AQUA && navicust_lure(BATTERY) == ELEM_ELEC &&
		navicust_lure(JUNGLE) == ELEM_WOOD && !navicust_lure(MILLIONS) && !navicust_lure(HUMOR) && !navicust_lure(99), "each element's program");
}

/* ---- what L says ---- */

/* An archive as BN6's two are made: script 0 leads group 0x91 to script 1,
 * numbers 3 and 4 of any other to 2, the rest to its own words; 1 leads
 * Gregar to 3, which draws one of three, itself the first; 6 leads to
 * itself, 7 has no words */
static const uint8_t archive[] = {
	16, 0, 30, 0, 34, 0, 36, 0, 56, 0, 58, 0, 61, 0, 67, 0,
	0xEF, 4, 0x91, 0x91, 1, 0xFF, 0xEF, 2, 3, 4, 2, 0xFF, 0x10, 0xE6,
	0xEF, 5, 3, 0xFF,
	0x12, 0xE6,
	0xF0, 0x47, 1, 0, 1, 0, 0, 1, 0, 0, 0xFF, 9, 4, 9, 9, 5, 9, 9, 0x13, 0xE6,
	0x14, 0xE6,
	0x15, 0x16, 0xE6,
	0xEF, 4, 0x91, 0x91, 6, 6,
	0xE6,
};

static int said(const uint8_t *a, int n, int group, int number, unsigned turn, const char *what) {
	const uint8_t *at = NULL;
	int len = program_talk_pick(a, n, group, number, turn, &at);
	CHECK(!len || (at >= a && at + len <= a + n && at[len - 1] == 0xE6), "%s: its words end inside the archive", what);
	return len ? at[0] : 0;
}

static void words(void) {
	int n = sizeof archive;
	CHECK(said(archive, n, 0x90, 0, 0, "another map") == 0x10 && said(archive, n, 0x92, 4, 3, "a map's number") == 0x12, "the map's group, then its number");
	static const int turns[] = { 0x13, 0x14, 0x15 };
	for (unsigned t = 0; t < 9; ++t)
		CHECK(said(archive, n, 0x91, 0, t, "a draw") == turns[t % 3], "turn %u: the draw's come round, those of no weight left out", t);
	const uint8_t *at = NULL;
	CHECK(program_talk_pick(archive, n, 0x91, 0, 2, &at) == 3 && at == archive + 58, "the whole script to its end");
	/* (an archive that reads otherwise: no words, and no way out of it) */
	uint8_t bad[sizeof archive];
	memcpy(bad, archive, sizeof bad);
	bad[20] = 6;   /* (group 0x91 to the script that leads to itself) */
	CHECK(!said(bad, n, 0x91, 0, 0, "a ring"), "a ring of scripts ends");
	bad[20] = 7;
	CHECK(!said(bad, n, 0x91, 0, 0, "no words"), "a script of its end alone has no words");
	bad[20] = 40;
	CHECK(!said(bad, n, 0x91, 0, 0, "no script"), "a script the archive lacks");
	CHECK(!said(archive, 20, 0x91, 0, 0, "cut") && !said(archive, 1, 0x91, 0, 0, "empty"), "an archive cut short");
	static TextArchive ta;
	CHECK(!program_talk_script(false, 0x91, 0, 0, &ta), "no words without a ROM");
}

/* ---- the groups a lure changes ---- */

static void lured_arc(void) {
	const GroupVer none = { -1, 0, 0, 0 };
	GroupFam pool[4] = {
		{ 1, 0, GROUP_FRONT, 0, 0, 60, { { 10, 40, 10, ELEM_FIRE }, { 11, 80, 20, ELEM_FIRE }, none, none, none, none } },
		{ 2, 0, GROUP_BACK, 0, 0, 40, { { 20, 50, 10, ELEM_AQUA }, { 21, 90, 30, ELEM_AQUA }, none, none, none, none } },
		{ 33, 1, GROUP_FREE, 0, 0, 40, { { 0x230, 60, 30, 0 }, { 0x231, 70, 40, 0 }, none, none, none, none } },
		{ 64, 2, GROUP_BACK, 0, 0, 20, { { 0x310, 50, 10, ELEM_ELEC }, none, none, none, none, none } },
	};
	GroupLimits l = { { 90, 200, 30 }, { 1, 1, 1 }, 0, GROUP_NETS_ALL, 220, GROUP_NO_COST };
	static const struct { int elem, fam; } want[] = { { ELEM_AQUA, 1 }, { ELEM_ELEC, 3 } };
	for (unsigned k = 0; k < 2; ++k)
		for (uint32_t roll = 1; roll <= 50; ++roll) {
			GroupFill g, again;
			bool ok = group_arc_lured(pool, 4, &l, &(ArcLure){ 0, ARC_PAIR, want[k].elem, roll }, &g);
			CHECK(ok && g.n == 2 && (g.fam[0] == 0 || g.fam[1] == 0) && (g.fam[0] == want[k].fam || g.fam[1] == want[k].fam) && group_fill_holds(pool, &g, want[k].elem),
				"a lured pair keeps the signature beside the element's");
			CHECK(ok && g.hp <= l.band.hi && g.pressure <= l.pressure, "a lured pair inside the beat's limits (HP %d, pressure %d)", g.hp, g.pressure);
			CHECK(group_arc_lured(pool, 4, &l, &(ArcLure){ 0, ARC_PAIR, want[k].elem, roll }, &again) && !memcmp(g.fam, again.fam, sizeof g.fam), "one roll, one pair");
			if (group_arc_lured(pool, 4, &l, &(ArcLure){ 0, ARC_CONSTELLATION, want[k].elem, roll }, &g))
				CHECK(group_fill_holds(pool, &g, want[k].elem) && (g.fam[0] == 0 || g.fam[1] == 0 || (g.n == 3 && g.fam[2] == 0)), "a lured constellation holds both");
		}
	GroupFill g;
	CHECK(!group_arc_lured(pool, 4, &l, &(ArcLure){ 0, ARC_PAIR, ELEM_WOOD, 1 }, &g) && !group_arc_lured(pool, 4, &l, &(ArcLure){ 0, ARC_PAIR, 0, 1 }, &g) &&
		!group_arc_lured(pool, 4, &l, &(ArcLure){ -1, ARC_PAIR, ELEM_AQUA, 1 }, &g), "no pair where none holds the element");
}

static void lured_endless(void) {
	const GroupVer none = { -1, 0, 0, 0 };
	GroupFam pool[] = {
		{ 101, 0, GROUP_FRONT, 0, 0, 10, { { 1, 100, 20, 0 }, none, none, none, none, none } },
		{ 102, 0, GROUP_FRONT, 0, 0, 10, { { 2, 120, 25, ELEM_AQUA }, none, none, none, none, none } },
		{ 103, 0, GROUP_BACK, 0, 0, 10, { { 3, 125, 30, 0 }, none, none, none, none, none } },
		{ 104, 0, GROUP_FREE, 0, 0, 10, { { 4, 105, 30, ELEM_WOOD }, none, none, none, none, none } },
	};
	EndlessFight f = { .seed = 3, .depth = 24, .nets = 1, .signature = -1 };
	GroupFill g = { 0 };
	family_mask_add(&f.last, 102);
	CHECK(group_endless_pick(pool, 4, &f, &g) && !group_fill_holds(pool, &g, ELEM_AQUA), "the rebuilt Net's fresh front, without a lure");
	f.elem = ELEM_AQUA;
	CHECK(group_endless_pick(pool, 4, &f, &g) && group_fill_holds(pool, &g, ELEM_AQUA), "... with one, the element's before a fresh one");
	f.elem = ELEM_ELEC;
	CHECK(group_endless_pick(pool, 4, &f, &g) && g.n >= 2, "... and a group all the same where none holds it");
	f.elem = ELEM_WOOD;
	f.depth = 40;
	f.index = 1;
	CHECK(group_endless_pick(pool, 4, &f, &g) && g.n == 3 && group_fill_holds(pool, &g, ELEM_WOOD), "... among the three of a later fight");
}

/* ---- a program compressed on the board ---- */

/* A shape from its rows, '#' a block */
static NaviShape shape_of(const char *const rows[7], int kind, int color) {
	NaviShape s = { .kind = kind, .color = color };
	for (int i = 0; i < 49; ++i) s.cell[i / 7][i % 7] = rows[i / 7][i % 7] == '#';
	return s;
}

/* The grid's rows as text, '.' an empty cell, else a program's index + 1 */
static bool grid_is(const uint8_t *grid, const char *const rows[NAVICUST_GRID]) {
	for (int i = 0; i < NAVICUST_GRID * NAVICUST_GRID; ++i) {
		char c = grid[i] ? (char)('0' + grid[i]) : '.';
		if (c == rows[i / NAVICUST_GRID][i % NAVICUST_GRID]) continue;
		for (int y = 0; y < NAVICUST_GRID; ++y) {
			for (int x = 0; x < NAVICUST_GRID; ++x) printf("%c", grid[y * NAVICUST_GRID + x] ? '0' + grid[y * NAVICUST_GRID + x] : '.');
			printf(" %s\n", rows[y]);
		}
		return false;
	}
	return true;
}

static void grid_set(uint8_t *grid, const char *const rows[NAVICUST_GRID]) {
	for (int i = 0; i < NAVICUST_GRID * NAVICUST_GRID; ++i) {
		char c = rows[i / NAVICUST_GRID][i % NAVICUST_GRID];
		grid[i] = c == '.' ? 0 : (uint8_t)(c - '0');
	}
}

enum { RED = 4, BLUE = 5, GREEN = 6 };

/* On a 4x4 board, its command line the grid's fourth row: a hat, seven
 * blocks, that loses its lowest row */
static void shrink(void) {
	static const char *const full[7] = { ".......", ".......", "...#...", "..###..", "..###..", ".......", "......." };
	NaviShape small = shape_of(full, NAVI_PART, RED);
	for (int x = 0; x < 7; ++x) small.cell[4][x] = false;
	CHECK(navicust_blocks(&small) == 4, "a shape's blocks");
	uint8_t grid[NAVICUST_GRID * NAVICUST_GRID];
	NaviPart parts[3] = { { "SuperArmor", NAVI_PART, RED }, { "HP", NAVI_PLUS, BLUE }, { "Attack", NAVI_PLUS, RED } };
	NaviBoard b = { grid, parts, 2, 4, 4 };
	NaviSpot at = { 2, 3, 0 };
	grid_set(grid, (const char *const[]){ ".......", ".......", "..1.2..", ".1112..", ".111...", ".......", "......." });
	CHECK(navicust_shrink(&b, 0, &small, &at) && at.col == 2 && at.row == 3 &&
		grid_is(grid, (const char *const[]){ ".......", ".......", "..1.2..", ".1112..", ".......", ".......", "......." }), "it loses its blocks where it stands, on the line still");
	/* (its lowest row was the one on the line) */
	at = (NaviSpot){ 2, 2, 0 };
	grid_set(grid, (const char *const[]){ ".......", "..1.2..", ".1112..", ".111...", ".......", ".......", "......." });
	CHECK(navicust_shrink(&b, 0, &small, &at) && at.col == 2 && at.row == 3 &&
		grid_is(grid, (const char *const[]){ ".......", "....2..", "..1.2..", ".111...", ".......", ".......", "......." }), "off the line, it goes a row down onto it");
	/* (a program of its colour there) */
	b.n = 3;
	at = (NaviSpot){ 2, 2, 0 };
	grid_set(grid, (const char *const[]){ ".......", "..1....", ".111...", ".1113..", ".......", ".......", "......." });
	CHECK(navicust_shrink(&b, 0, &small, &at) && at.col == 2 && at.row == 4 &&
		grid_is(grid, (const char *const[]){ ".......", ".......", ".......", "..1.3..", ".111...", ".......", "......." }), "... past the place beside its own colour");
	/* (its colour all round it) */
	at = (NaviSpot){ 2, 2, 0 };
	static const char *const packed[NAVICUST_GRID] = { ".......", ".313...", ".1113..", ".1113..", ".3333..", ".......", "......." };
	grid_set(grid, packed);
	CHECK(!navicust_shrink(&b, 0, &small, &at) && at.row == 2 && grid_is(grid, packed), "... and keeps its blocks where there is none");
	/* (off the line before, by the player's own hand: a bug he chose) */
	at = (NaviSpot){ 2, 1, 0 };
	grid_set(grid, (const char *const[]){ "..1....", ".111...", ".111...", "....2..", ".......", ".......", "......." });
	CHECK(navicust_shrink(&b, 0, &small, &at) && at.row == 1 &&
		grid_is(grid, (const char *const[]){ "..1....", ".111...", ".......", "....2..", ".......", ".......", "......." }), "a program off the line stays off it, past the edge or not");
	/* (a plus part needs no line, and must not lie on it) */
	parts[0].kind = NAVI_PLUS;
	at = (NaviSpot){ 2, 2, 0 };
	grid_set(grid, (const char *const[]){ ".......", "..1....", ".111...", ".111...", ".......", ".......", "......." });
	CHECK(navicust_shrink(&b, 0, &small, &at) && at.row == 2 &&
		grid_is(grid, (const char *const[]){ ".......", "..1....", ".111...", ".......", ".......", ".......", "......." }), "a plus part stays where it is");
	parts[0].kind = NAVI_PART;
	/* (a quarter turn: the hat's top to the right, its lowest row the left column) */
	at = (NaviSpot){ 2, 3, 1 };
	grid_set(grid, (const char *const[]){ ".......", ".......", ".11....", ".111...", ".11....", ".......", "......." });
	CHECK(navicust_shrink(&b, 0, &small, &at) && at.col == 2 && at.row == 3 &&
		grid_is(grid, (const char *const[]){ ".......", ".......", "..1....", "..11...", "..1....", ".......", "......." }), "turned, it loses the same blocks");
}

/* ---- the drafts by the codes known ---- */

/* A made-up ROM where every program fills three rows of the 4x4 board, and
 * compressed a block */
static uint8_t *rom_was;
static const RomLayout *layout_was;

static bool rom_made(void) {
	enum { TABLE = 0x13B22C, FULL = 0x1000, SMALL = 0x1040 };
	static const RomLayout layout = { .navicust_programs = TABLE };
	uint8_t *d = calloc(ROM_SIZE, 1);
	CHECK(d, "no memory for a made-up ROM");
	if (!d) return false;
	for (int p = 1; p < 47; ++p) {
		uint8_t *rec = d + TABLE + p * 4 * 16;
		rec[1] = NAVI_PART;
		rec[3] = (uint8_t)(p % 6 + 1);
		uint32_t full = 0x08000000u + FULL, small = 0x08000000u + SMALL;
		for (int i = 0; i < 4; ++i) { rec[8 + i] = (uint8_t)(full >> 8 * i); rec[12 + i] = (uint8_t)(small >> 8 * i); }
	}
	for (int y = 2; y < 5; ++y)
		for (int x = 1; x < 5; ++x) d[FULL + y * 7 + x] = 1;
	d[SMALL + 3 * 7 + 3] = 1;
	rom_was = R.data;
	layout_was = R.layout;
	R.data = d;
	R.layout = &layout;
	return true;
}

static void rom_back(void) {
	navicust_set_codes(0);
	free(R.data);
	R.data = rom_was;
	R.layout = layout_was;
}

static void roll(uint32_t seed) { rng_seed(seed * 2654435761u); }

/* Millions on the board, one fits beside it once either is known */
static void codes(void) {
	const uint8_t held[] = { MILLIONS * 4 };
	NaviProgram p[NAVICUST_DRAFT];
	if (!rom_made()) return;
	for (int k = 0; k < 4; ++k) {
		uint64_t known = (k & 1 ? 1ull << MILLIONS : 0) | (k & 2 ? 1ull << SLIPRUNR : 0);
		navicust_set_codes(known);
		int slip = 0, others = 0;
		for (uint32_t seed = 1; seed <= 200; ++seed) {
			roll(seed);
			int n = navicust_draft_fitting(3, p, held, 1, 4, 4);
			for (int i = 0; i < n; ++i) { slip += p[i].program == SLIPRUNR; others += p[i].program != SLIPRUNR; }
		}
		if (!k) CHECK(!slip && !others, "nothing fits beside it, no code known");
		else CHECK(slip && (others > 0) == (k & 1), "codes %d: SlipRunr %d times, others %d", k, slip, others);
	}
	rom_back();
}

/* ---- the next area's floor ---- */

/* The drafts of `depth` with `have` on the board, asked for FlotShoe, then
 * AirShoes: how many of a hundred Field picks are `program`. The rest of
 * each as it is unasked. */
static int answered(int depth, const uint8_t *have, int nhave, int program) {
	static const int none[2] = { 0, 0 }, both[2] = { PROGRAM_FLOTSHOE, PROGRAM_AIRSHOES };
	int field = 0, hits = 0;
	for (uint32_t seed = 1; seed <= 1000; ++seed) {
		NaviProgram was[NAVICUST_DRAFT], is[NAVICUST_DRAFT];
		navicust_set_floor(none);
		roll(seed);
		int n = navicust_draft_fitting(depth, was, have, nhave, 4, 4);
		navicust_set_floor(both);
		roll(seed);
		CHECK(navicust_draft_fitting(depth, is, have, nhave, 4, 4) == n, "seed %u: as many picks", seed);
		for (int k = 0; k < n; ++k) {
			bool same = was[k].program == is[k].program && was[k].color == is[k].color;
			if (navicust_build(was[k].program) == BUILD_FIELD) {
				++field;
				hits += is[k].program == program;
				same |= is[k].program == program && is[k].color == program % 6 + 1;
			}
			CHECK(same, "seed %u, pick %d: program %d for %d", seed, k, is[k].program, was[k].program);
		}
	}
	navicust_set_floor(none);
	return field ? hits * 100 / field : -1;
}

static void floors(void) {
	static const struct { int holes, bad, first, second; } want[] = {
		{ 25, 25, 0, 0 }, { 26, 0, PROGRAM_AIRSHOES, 0 }, { 25, 26, PROGRAM_FLOTSHOE, 0 }, { 30, 40, PROGRAM_FLOTSHOE, PROGRAM_AIRSHOES },
		{ 40, 30, PROGRAM_AIRSHOES, PROGRAM_FLOTSHOE }, { 40, 40, PROGRAM_AIRSHOES, PROGRAM_FLOTSHOE },
	};
	for (unsigned i = 0; i < sizeof want / sizeof *want; ++i) {
		int a[2] = { -1, -1 };
		navicust_floor(want[i].holes, want[i].bad, a);
		CHECK(a[0] == want[i].first && a[1] == want[i].second, "holes %d, bad floors %d: program %d, then %d", want[i].holes, want[i].bad, a[0], a[1]);
	}
	CHECK(!(NAVICUST_HOLES & NAVICUST_BAD_FLOOR), "a panel is one shoe's or the other's");
	if (!rom_made()) return;
	navicust_set_codes(~0ull);
	const uint8_t shoe[] = { PROGRAM_FLOTSHOE * 4 }, body[] = { 28 * 4 };
	int n = answered(9, NULL, 0, PROGRAM_FLOTSHOE);
	CHECK(n > 48 && n < 65, "the floor's program: %d of 100 Field picks, not every other and its own share", n);
	n = answered(9, shoe, 1, PROGRAM_AIRSHOES);
	CHECK(n > 48 && n < 65, "FlotShoe held, the other: %d of 100", n);
	CHECK(!answered(9, body, 1, PROGRAM_FLOTSHOE) && !answered(6, NULL, 0, PROGRAM_FLOTSHOE), "nor one BodyPack gives, nor before its act");
	rom_back();
}

/* ---- the programs a layer holds ---- */

static void found(void) {
	const uint8_t held[] = { MILLIONS * 4 };
	if (!rom_made()) return;
	for (uint32_t seed = 1; seed <= 200; ++seed) {
		navicust_set_codes(0);
		roll(seed);
		NaviProgram p = navicust_find(3, NULL, 0, 4, 4);
		CHECK(navicust_offerable(p.program, 3) && p.color == p.program % 6 + 1, "seed %u: program %d, colour %d", seed, p.program, p.color);
		CHECK(!navicust_find(3, held, 1, 4, 4).program, "seed %u: none where none fits", seed);
		navicust_set_codes(1ull << SLIPRUNR);
		CHECK(navicust_find(3, held, 1, 4, 4).program == SLIPRUNR, "seed %u: the one that does, whatever its build", seed);
	}
	/* (its Mystery Data's content, and its own where nothing fits) */
	Run was = run;
	memset(&run, 0, sizeof run);
	run.depth = 3;
	run.programs[0] = MILLIONS * 4;
	MysteryData m = { .content = { 1, 2, 3, 4, 5, 6, 7, 8 } };
	layer_program_put(&m);
	const uint8_t in[8] = { MD_KIND_PROGRAM, 0x20, 0xFF, SLIPRUNR % 6 + 1, (BN6_PROGRAM_ITEMS + SLIPRUNR * 4) & 255, (BN6_PROGRAM_ITEMS + SLIPRUNR * 4) >> 8, 0, 0 };
	CHECK(!memcmp(m.content, in, 8), "a program in a Mystery Data as BN6's own lists have it");
	navicust_set_codes(0);
	m.content[0] = 1;
	layer_program_put(&m);
	CHECK(m.content[0] == 1, "nothing fits: the data keeps what it holds");
	/* (the Server's: none the vendor lists) */
	run.programs[0] = 0;
	ShopItem list[4] = { { .kind = BN6_SHOP_KIND_PROGRAM, .id = 1 * 4 + 1 }, { .kind = BN6_SHOP_KIND_PROGRAM, .id = 35 * 4 }, { .kind = BN6_SHOP_KIND_PROGRAM, .id = 41 * 4 + 2 },
		{ .kind = BN6_SHOP_KIND_PROGRAM + 1, .id = 7 * 4 } };
	int seen = 0;
	for (uint32_t seed = 1; seed <= 400; ++seed) {
		ScriptsVault v = { 0 };
		roll(seed);
		layer_program_server(&v, list, 4);
		CHECK(v.program && v.color == v.program % 6 + 1 && v.program != 1 && v.program != 35 && v.program != 41, "seed %u: the Server's program %d", seed, v.program);
		seen += v.program == 7;
	}
	CHECK(seen, "a chip of the vendor's list keeps no program out");
	run = was;
	rom_back();
}

/* The layer's data as `param` has them, and which hides the program */
static int hidden(const int *param, int n, int spin, int others) {
	const int taken[LAYER_FINDS] = { spin, -1, -1 };
	layer.nobj = n;
	for (int i = 0; i < n; ++i) layer.obj[i] = (NetObj){ .type = param[i] < 0 ? OBJ_NPC : OBJ_MYSTERY, .param = param[i] < 0 ? 0 : param[i] };
	return layer_program_md(taken, others);
}

static void hiding(void) {
	static Layer was;
	was = layer;
	static const int a[] = { 0, 2, 1, -1, 1, MD_PURPLE, 2 };
	CHECK(hidden(a, 7, -1, 0) == 4, "the last of the least blue ones");
	CHECK(hidden(a, 7, 4, 0) == 2 && hidden(a, 7, 4, 2) == 2, "... but one another find has");
	CHECK(hidden(a, 7, -1, 3) == 4 && hidden(a, 7, -1, 4) == -1 && hidden(a, 7, 4, 3) == -1, "... and only where blue ones are left for the layer's others");
	static const int none[] = { 0, MD_PURPLE, -1, 0 };
	CHECK(hidden(none, 4, -1, 0) == -1, "none in a green one or a purple one");
	/* (BN6's list holds sixteen) */
	int many[20];
	for (int i = 0; i < 20; ++i) many[i] = i < 16 ? 2 : 1;
	CHECK(hidden(many, 20, -1, 0) == 15, "none past the sixteenth");
	layer = was;
	CHECK(layer_hides_program(LAYER_UNDERNET, BIOME_CENTRAL) && layer_hides_program(LAYER_NORMAL, BIOME_UNDERNET) && !layer_hides_program(LAYER_NORMAL, BIOME_CENTRAL),
		"the Undernet's layers hide one, the side layer's too");
}

int test_programs(void) {
	failures = 0;
	shrink();
	codes();
	floors();
	found();
	hiding();
	drafts();
	words();
	lured_arc();
	lured_endless();
	return failures;
}

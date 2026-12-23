/* BN6's programs that work on the net (docs/game/navicust.md, 12): how the
 * drafts offer them, which of Humor's and Poem's words the map leads to (on
 * a made-up archive), and the groups a lure changes. */
#include "test_programs.h"

#include <stdio.h>
#include <string.h>

#include "data.h"
#include "game.h"
#include "group_arc.h"
#include "group_endless.h"
#include "navicust.h"
#include "program_talk.h"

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

int test_programs(void) {
	failures = 0;
	drafts();
	words();
	lured_arc();
	lured_endless();
	return failures;
}

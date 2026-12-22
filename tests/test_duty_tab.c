/* Every pack for each of the twelve travellers, walked by the scene's own
 * rules: two or three good ways to pack, none of them the obvious one, and
 * a careless pack that gets most of them home. See
 * docs/game/friend-duties/rescue-pack.md. */
#include "test_duty_tab.h"

#include <stdio.h>
#include <string.h>
#include "duty_tab_rules.h"

enum { DEALS = 80, CARELESS = 12 };
static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static uint32_t dice = 1;
static int below(int n) {
	dice = dice * 1103515245u + 12345u;
	return (int)((dice >> 16) % (uint32_t)n);
}

/* Things as they come to hand, each into the first gap it fits */
static TabBag careless(const TabDeal *d) {
	TabBag b = { 0 };
	if (d->fixed.thing < THINGS) b.put[b.n++] = d->fixed;
	for (int left = 2 + below(4), tries = 0; left && tries < 30; ++tries) {
		int thing = d->shelf[below(d->shelves)];
		bool had = false;
		for (int i = 0; i < b.n; ++i) had |= b.put[i].thing == thing;
		for (int at = 0; !had && at < PACK_W * PACK_H; ++at) {
			if (!tab_fits(d, &b, thing, at)) continue;
			b.put[b.n++] = (TabPut){ (uint8_t)thing, (uint8_t)at };
			--left;
			had = true;
		}
	}
	return b;
}

static void deals(int navi) {
	int home = 0, clean = 0, walks = 0, always[THINGS] = { 0 }, shelf[THINGS] = { 0 };
	for (unsigned k = 0; k < DEALS; ++k) {
		uint32_t seed = 77u + k * 7919u;
		TabDeal d = tab_deal(seed, navi), again = tab_deal(seed, navi);
		TabSolved s = tab_solve(&d);
		CHECK(!memcmp(&d, &again, sizeof d), "traveller %d, seed %u: another deal after a CONTINUE", navi, seed);
		CHECK(tab_fair(&s), "traveller %d, seed %u: %d good packs, the obvious one sits %d with %d finds", navi, seed, s.good, s.obvious_sits, s.obvious_finds);
		CHECK(d.shelves >= SHELF_STOCK && d.shelves <= SHELF_MOST, "traveller %d: %d things", navi, d.shelves);
		for (int i = 0; i < d.shelves; ++i) {
			int in = 0;
			for (int g = 0; g < s.good; ++g) in += s.good_set[g] >> i & 1;
			++shelf[d.shelf[i]];
			always[d.shelf[i]] += in == s.good;
		}
		for (int i = 0; i < CARELESS; ++i, ++walks) {
			TabBag b = careless(&d);
			TabWalk w = tab_walk(&d, &b);
			CHECK(w.steps < WALK_MOST && w.step[w.steps - 1].what == (w.home ? STEP_HOME : STEP_STAY), "traveller %d, seed %u: a walk with no end", navi, seed);
			CHECK(w.finds <= GLITTER && w.sits <= tab_patience(&d), "traveller %d: %d finds, %d sits", navi, w.finds, w.sits);
			home += w.home;
			clean += w.home && !w.sits;
		}
	}
	CHECK(home * 100 >= 75 * walks, "traveller %d: a careless pack gets home %d of %d times", navi, home, walks);
	CHECK(clean * 100 <= 45 * walks, "traveller %d: a careless pack does well %d of %d times", navi, clean, walks);
	/* (the singer's throat wants tea, whatever else there is) */
	for (int t = 0; t < THINGS; ++t)
		CHECK(always[t] * 10 <= 9 * shelf[t] || (navi == LOST_SINGER && t == THING_TEA), "traveller %d: thing %d is right every time", navi, t);
}

/* A way home made by hand, all of the pack's squares there */
static TabWalk walk(int navi, const uint8_t place[PLACES], const TabBag *b) {
	TabDeal d = { .navi = (uint8_t)navi, .room = 0xFFF, .glitter = 1u << PLACES, .fixed = { THINGS, 0 } };
	memcpy(d.place, place, PLACES);
	return tab_walk(&d, b);
}

static void twists(void) {
	static const uint8_t way[PLACES] = { PLACE_DARK, PLACE_WIND, PLACE_STAIRS, PLACE_GAP };
	TabBag b = { 3, { { THING_LAMP, 0 }, { THING_UMBRELLA, 1 }, { THING_CAKE, 5 } } };
	CHECK(!walk(LOST_ONE_MORE, way, &b).sits, "one thing for each place, the umbrella for two");
	CHECK(walk(LOST_WHISPERS, way, &b).sits == 2, "an umbrella wakes his operator");
	CHECK(walk(LOST_BROTHERS, way, &b).sits == 1, "a slice for one of them is none");
	CHECK(walk(LOST_THERE_YET, way, &b).sits == 1, "the cake doesn't last to the stairs");
	CHECK(walk(LOST_GUIDE, way, &b).sits == 1, "the guide starts again with the lamp at his fourth stop");
	CHECK(walk(LOST_SINGER, way, &b).sits == 1, "her throat's dry at the top");
	static const uint8_t twice[PLACES] = { PLACE_STAIRS, PLACE_DARK, PLACE_WIND, PLACE_GAP };
	CHECK(walk(LOST_CIRCLES, twice, &b).sits == 1, "the stairs come twice, the cake doesn't");
	b.put[b.n++] = (TabPut){ THING_YARN, 11 };
	CHECK(!walk(LOST_CIRCLES, twice, &b).sits, "yarn shows him where he's been");

	/* Eaten cake leaves room for a find, an empty flask doesn't. */
	static const uint8_t up[PLACES] = { PLACE_STAIRS, PLACE_DRAGON, PLACE_DRAGON, PLACE_DRAGON };
	TabDeal d = { .navi = LOST_MAP, .place = { up[0], up[1], up[2], up[3] }, .room = 0x003, .glitter = 1u << PLACES, .fixed = { THINGS, 0 } };
	TabBag cake = { 1, { { THING_CAKE, 0 } } }, tea = { 1, { { THING_TEA, 0 } } };
	CHECK(tab_walk(&d, &cake).finds == 1, "the cake's gone and a find goes in");
	d.room = 0x011;
	CHECK(tab_walk(&d, &tea).finds == 0, "the flask is still there");
}

int test_duty_tab(void) {
	for (int navi = 0; navi < LOST_COUNT; ++navi) deals(navi);
	twists();
	return failures;
}

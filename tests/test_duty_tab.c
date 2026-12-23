/* Every rescue box of the twelve on the phone, at every size: it can be
 * packed, in as many ways as the solver says, with what the stickers ask
 * for, and all of it has room on the counter first. See
 * docs/game/friend-duties/rescue-pack.md. */
#include "test_duty_tab.h"

#include <stdio.h>
#include <string.h>
#include "duty_tab_rules.h"

enum { DEALS = 20 };
static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- the slow way ---- */

/* Everything anywhere, any way round, and only then a look at it: what the
 * solver should find */
static int slow(const TabBox *b, TabPut *put, int i, uint32_t taken) {
	if (i == b->n) return !tab_clashes(b, put, (1u << b->n) - 1, true, (TabClash[CLASHES]){ { 0 } });
	if (b->packed && !i) {
		put[0] = b->way[0];
		return slow(b, put, 1, tab_mask(b, &put[0]));
	}
	int n = 0;
	for (int turn = 0; turn < (tab_stickers(b->thing[i]) & STICK_UP ? 1 : 4); ++turn)
		for (int at = 0; at < SQUARES && !tab_form(b->thing[i], turn)->again; ++at) {
			put[i] = (TabPut){ b->thing[i], (uint8_t)turn, (uint8_t)at };
			uint32_t m = tab_mask(b, &put[i]);
			if (m && !(m & taken) && !(m & ~tab_room(b))) n += slow(b, put, i + 1, taken | m);
		}
	return n;
}

/* ---- a box ---- */

static void packed(const TabBox *b, const TabPut *way, unsigned seed) {
	uint32_t taken = 0;
	TabClash c[CLASHES];
	for (int i = 0; i < b->n; ++i) {
		uint32_t m = tab_mask(b, &way[i]);
		CHECK(m && !(m & taken) && way[i].thing == b->thing[i], "navi %d, seed %u: thing %d lies on another", b->navi, seed, i);
		CHECK(!way[i].turn || !(tab_stickers(b->thing[i]) & STICK_UP), "navi %d, seed %u: thing %d is on its head", b->navi, seed, i);
		taken |= m;
	}
	CHECK(taken == tab_room(b), "navi %d, seed %u: not full", b->navi, seed);
	CHECK(!tab_clashes(b, way, (1u << b->n) - 1, true, c), "navi %d, seed %u: somebody minds the solver's way", b->navi, seed);
}

/* Beside the box and not on each other */
static void counter(const TabBox *b, unsigned seed) {
	int l = tab_box_x(b) - BOX_RIM, r = tab_box_x(b) + b->w * SQUARE + BOX_RIM;
	for (int i = b->packed; i < b->n; ++i) {
		const TabForm *f = tab_form(b->thing[i], 0);
		int x = b->x[i], y = b->y[i], w = f->w * SQUARE, h = f->h * SQUARE;
		CHECK(x >= 0 && x + w <= 240 && y >= COUNTER_TOP && y + h <= COUNTER_FOOT && (x + w <= l || x >= r), "navi %d, seed %u: thing %d at %d, %d", b->navi, seed, i, x, y);
		for (int k = b->packed; k < i; ++k) {
			const TabForm *o = tab_form(b->thing[k], 0);
			CHECK(x + w <= b->x[k] || b->x[k] + o->w * SQUARE <= x || y + h <= b->y[k] || b->y[k] + o->h * SQUARE <= y,
				"navi %d, seed %u: things %d and %d in one place", b->navi, seed, i, k);
		}
	}
}

static void boxes(int navi, int size) {
	static TabPut way[WAYS_MOST + 1][THINGS_MOST];
	int stuck = 0;
	for (unsigned k = 0; k < DEALS; ++k) {
		unsigned seed = 77u + k * 7919u;
		TabBox b = tab_deal(seed, navi, size), again = tab_deal(seed, navi, size);
		CHECK(!memcmp(&b, &again, sizeof b), "navi %d, seed %u: another box after a CONTINUE", navi, seed);
		CHECK(b.n >= 4 + size && b.n <= THINGS_MOST && b.navi == navi, "navi %d, size %d, seed %u: %d things", navi, size, seed, b.n);
		int n = tab_ways(&b, false, way, WAYS_MOST + 1), all = tab_ways(&b, true, NULL, 1000);
		CHECK(n && n >= b.ways && n <= WAYS_MOST, "navi %d, size %d, seed %u: %d ways, it says %d", navi, size, seed, n, b.ways);
		CHECK(all >= n, "navi %d, seed %u: %d ways with the stickers, %d without", navi, seed, n, all);
		stuck += all > n;
		for (int i = 0; i < n; ++i) packed(&b, way[i], seed);
		packed(&b, b.way, seed);
		counter(&b, seed);
		if (size || k % 10) continue;
		TabPut put[THINGS_MOST];
		int seen = slow(&b, put, 0, 0);
		CHECK(seen == n, "navi %d, seed %u: %d ways, the slow way finds %d", navi, seed, n, seen);
	}
	/* (the first box of the late one is too full of his present for that) */
	CHECK(!size || stuck == DEALS, "navi %d, size %d: the stickers matter in %d of %d boxes", navi, size, stuck, DEALS);
}

/* ---- the stickers, one by one ---- */

static int minds(TabBox b, TabPut one, TabPut two, bool full, TabClash *c) {
	TabPut put[] = { one, two };
	b.n = 2;
	b.w = b.h = 4;
	b.socket = 3;
	b.thing[0] = one.thing;
	b.thing[1] = two.thing;
	return tab_clashes(&b, put, 3, full, c);
}

static void stickers(void) {
	TabClash c[CLASHES];
	TabBox b = { 0 }, heel = { .navi = LOST_HEEL };
	enum { DOWN = BOX_W };
	CHECK(minds(b, (TabPut){ THING_TEA, 0, 0 }, (TabPut){ THING_ICE, 0, 1 }, false, c) == 1 && c[0].what == CLASH_HEAT, "tea beside an ice pop");
	CHECK(!minds(b, (TabPut){ THING_TEA, 0, 0 }, (TabPut){ THING_ICE, 0, 2 * DOWN + 1 }, false, c), "tea and an ice pop, corner to corner");
	CHECK(minds(b, (TabPut){ THING_RICE, 0, 0 }, (TabPut){ THING_FISH, 0, DOWN }, false, c) == 1 && c[0].what == CLASH_TOP && c[0].a == 1, "a rice ball on the fish");
	CHECK(!minds(b, (TabPut){ THING_FISH, 0, 0 }, (TabPut){ THING_RICE, 0, DOWN }, false, c), "the fish on a rice ball");
	CHECK(!minds(b, (TabPut){ THING_FISH, 0, DOWN + 3 }, (TabPut){ THING_RICE, 0, 0 }, true, c), "the fish under Beat");
	CHECK(minds(heel, (TabPut){ THING_TEDDY, 0, 0 }, (TabPut){ THING_RICE, 0, 2 }, false, c) >= 1 && c[0].what == CLASH_SEEN, "a HeelNavi's teddy on top");
	CHECK(!minds(heel, (TabPut){ THING_TEDDY, 0, DOWN }, (TabPut){ THING_RICE, 0, 0 }, false, c), "... below, and something may still come over it");
	CHECK(minds(heel, (TabPut){ THING_TEDDY, 0, DOWN }, (TabPut){ THING_RICE, 0, 2 }, true, c), "... below, and nothing did");
	CHECK(!minds(b, (TabPut){ THING_TEDDY, 0, 0 }, (TabPut){ THING_RICE, 0, 2 }, true, c), "anybody else's teddy on top");
}

static void forms(void) {
	for (int t = 0; t < THINGS; ++t)
		for (int turn = 0; turn < 4; ++turn) {
			const TabForm *f = tab_form(t, turn), *half = tab_form(t, turn + 2), *next = tab_form(t, turn + 1);
			CHECK(f->n >= 1 && f->n <= FORM_MOST && f->w <= 4 && f->h <= 4, "thing %d has %d squares, %d by %d", t, f->n, f->w, f->h);
			CHECK(f->w == half->w && f->h == half->h && f->w == next->h && f->n == next->n, "thing %d changes as it turns", t);
			CHECK(!f->x[0] || !(f->mask & 1), "thing %d: the first square isn't first", t);
		}
}

int test_duty_tab(void) {
	forms();
	stickers();
	for (int navi = 0; navi < LOST_COUNT; ++navi)
		for (int size = 0; size < BOX_SIZES; ++size) boxes(navi, size);
	return failures;
}

/* Every family can be the first to join the starters, or the last to
 * find a space in an almost complete garden. See docs/game/virus-partner.md. */
#include "test_den.h"

#include <stdio.h>
#include <string.h>
#include "den_habitat.h"
#include "hp_garden.h"
#include "xchips_partner.h"

enum { SIDE = 96, MID = SIDE / 2, CELLS = SIDE * SIDE };
static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static int index_of(int x, int y) { return x + MID + (y + MID) * SIDE; }

/* The return pad ends the visit, so don't take a shortcut through it. */
static bool open_cell(int k) {
	int x = k % SIDE - MID, y = k / SIDE - MID;
	return den_floor(x, y) && !hp_den_pad(x * 8 + 4, y * 8 + 4, true);
}

static int explore(bool seen[CELLS]) {
	static const int delta[] = { -1, 1, -SIDE, SIDE };
	int queue[CELLS], n = 1;
	memset(seen, 0, CELLS * sizeof *seen);
	queue[0] = index_of(DEN_STEP_X >> 3, DEN_EXIT_Y >> 3);
	seen[queue[0]] = true;
	for (int i = 0; i < n; ++i) {
		for (int d = 0; d < 4; ++d) {
			int k = queue[i] + delta[d];
			if ((unsigned)k >= CELLS || seen[k] || !open_cell(k)) continue;
			seen[k] = true;
			queue[n++] = k;
		}
	}
	return n;
}

/* A favourite song calls a resident round the lake to the Jukebox.
 * Trace the detour pixel by pixel, including every turn. */
static bool reaches_song(DenPoint p) {
	DenPoint goal = { -86, -8 };
	for (int i = 0; i < 4; ++i) {
		DenTrail route;
		if (!den_route(&route, p, goal)) return false;
		while (den_follow(&route, &p))
			if (!den_roam(p)) return false;
		if (((p.u / 2 - p.v) >> 3) == ((goal.u / 2 - goal.v) >> 3) &&
		    ((p.u / 2 + p.v) >> 3) == ((goal.u / 2 + goal.v) >> 3)) return true;
	}
	return false;
}

static int garden(uint32_t card, bool seen[CELLS]) {
	HpVisit visit = { .spar = true, .residents = card };
	hp_garden_begin(&visit);
	int n = explore(seen);
	for (int k = 0; k < CELLS; ++k)
		CHECK(seen[k] || !open_cell(k), "unreachable ground at cell %d on card %x", k, card);
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		bool here = partner_family(ai) && (card & (1u << ai));
		CHECK(den_lives_here(ai) == here, "family %d on card %x", ai, card);
		if (!here) continue;
		DenPoint p = den_home(ai);
		int k = index_of((p.u / 2 - p.v) >> 3, (p.u / 2 + p.v) >> 3);
		CHECK(seen[k] && den_native(ai) == den_land(p.u, p.v), "walk to family %d on card %x", ai, card);
		CHECK(reaches_song(p), "family %d reaches the Jukebox on card %x", ai, card);
	}
	CHECK(!den_floor(DEN_JUKE_X >> 3, DEN_JUKE_Y >> 3), "the cabinet has a wall");
	CHECK(!den_floor(10, -10), "the pond stays closed");
	return n;
}

int test_den(void) {
	uint32_t starters = (1u << 1) | (1u << 23);
	bool first[CELLS], last[CELLS], current[CELLS];
	int lawn = garden(starters, first);
	int full = garden(UINT32_MAX, last);
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		uint32_t family = 1u << ai;
		if (!partner_family(ai) || (starters & family)) continue;
		CHECK(garden(starters | family, current) > lawn, "first arrival %d adds ground", ai);
		for (int k = 0; k < CELLS; ++k)
			CHECK(!first[k] || current[k], "family %d closed part of the lawn", ai);
		CHECK(garden(~family, current) < full, "last arrival %d adds ground", ai);
		for (int k = 0; k < CELLS; ++k)
			CHECK(!current[k] || last[k], "last family %d closed a path", ai);
	}
	return failures;
}

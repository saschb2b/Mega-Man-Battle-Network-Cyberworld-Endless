/* What Beat brings back from each box, what one of them costs, and the way
 * from the question to the thanks (duty_plan.c). The chips are the layer's
 * own, by its seed alone, so a CONTINUE finds the same ones. */
#include "duty_tab.h"

#include "bn6.h"
#include "chip_pool.h"
#include "chip_power.h"
#include "data.h"
#include "director_state.h"
#include "economy.h"
#include "emu.h"
#include "flags.h"
#include "layer_objs.h"
#include "loot.h"

enum { GOOD_TIER = 2, POOL = 200 };

static uint32_t roll(uint32_t *h) {
	*h += 0x9E3779B9u;
	uint32_t v = *h;
	v = (v ^ v >> 15) * 0x2C1B3C6Du;
	v = (v ^ v >> 12) * 0x297A2D39u;
	return v ^ v >> 15;
}

/* The good chips this folder has a code for and room for: the ones that
 * hit, or the ones that help */
static int choice(const TabPrize *z, bool hits, short *out) {
	short all[POOL];
	int n = chip_pool_list(CHIP_NET_BN6, all, POOL), m = 0;
	for (int i = 0; i < n; ++i) {
		bool had = chip_pool_tier(all[i]) != GOOD_TIER || !loot_folder_code(all[i], true) || loot_folder_full(all[i]);
		for (int k = 0; k < z->n; ++k) had |= z->chip[k] == all[i];
		if (had) continue;
		/* (by the number on its card: a Recov200 has none and helps) */
		if ((chip_power_fresh(all[i]) > 0) == hits) out[m++] = all[i];
	}
	return m;
}

/* One to hit with, the hardest of three, then one that helps, then any */
static void find(TabPrize *z, uint32_t *h) {
	short from[POOL];
	bool hits = z->n != 1;
	int n = choice(z, hits, from);
	if (!n) n = choice(z, !hits, from);
	if (!n) return;
	int best = from[roll(h) % (uint32_t)n];
	for (int i = 0; i < 2 && !z->n; ++i) {
		int other = from[roll(h) % (uint32_t)n];
		if (chip_power_fresh(other) > chip_power_fresh(best)) best = other;
	}
	char code = loot_folder_code(best, true);
	z->code[z->n] = code == '*' ? CHIP_CODE_STAR : code - 'A';
	z->chip[z->n++] = best;
}

/* A dealer's price for one box, a bit off for two and a third off for all
 * three */
static int asked(int chip, int sent) {
	int full = econ_retail(chip_price(chip) / 100, run.threat);
	return 100 * (sent < 2 ? full : sent < CALLS ? full - (full + 6) / 7 : (2 * full + 1) / 3);
}

/* A chip for every box that got there */
TabPrize tab_prize(int sent) {
	TabPrize z = { .sent = sent, .purse = (int)emu_read32(BN6_ZENNY) };
	uint32_t h = duty_here() ^ 0x7AB0F00Du;
	for (int i = 0; i < sent && i < CALLS; ++i) find(&z, &h);
	if (z.n) z.price = asked(z.chip[0], sent);
	return z;
}

/* ---- kept ---- */

void tab_remember(void) {
	uint8_t *own = friendship.duty[FRIEND_TAB].own;
	own[TAB_WHO] = (uint8_t)(tab.navi[0] + 1);
	own[TAB_SENT] = (uint8_t)tab.sent;
}

TabPrize tab_prize_kept(void) { return tab_prize(friendship.duty[FRIEND_TAB].own[TAB_SENT]); }

/* ---- the way through it ---- */

static const char *tell(int how, bool back) {
	(void)how;
	TabPrize z = tab_prize_kept();
	return tab_tell(back || flag_get(LAYER_DUTY_FLAG), &z);
}

static bool offer(int how, PickOffer *o) {
	(void)how;
	TabPrize z = tab_prize_kept();
	if (z.purse < z.price) return false;
	for (int i = 0; i < z.n; ++i)
		o->c[o->n++] = (PickChoice){ .what = PICK_CHIP, .id = (uint16_t)z.chip[i], .code = (uint8_t)z.code[i], .script = -1 };
	return o->n > 0;
}

static DutyGift give(int row) {
	(void)row;
	TabPrize z = tab_prize_kept();
	return tab_give(&z);
}

/* No chip he could use is worth a BugFrag. With a purse too light they
 * stay with him. He has said so already, and need not cheer again. */
static bool small(int how) {
	(void)how;
	if (!tab_prize_kept().n) return duty_gift_frags(friend_face(FRIEND_TAB), tab_small(), tab_bye(), 1);
	flag_set(LAYER_DUTY_FLAG);
	return true;
}

const DutyPlan tab_plan = { .ask = tab_ask, .row = tab_rows, .rows = 2, .deal = tab_begin, .stage = &tab_stage, .how = tab_how,
	.tell = tell, .offer = offer, .give = give, .small = small };

/* What came up with the pack, what one of them costs, and the way from the
 * question to the thanks (duty_plan.c). The chips are the layer's own, by
 * its seed alone, so a CONTINUE finds the same ones. */
#include "duty_tab.h"

#include "bn6.h"
#include "chip_pool.h"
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
		ChipInfo c;
		bool had = chip_pool_tier(all[i]) != GOOD_TIER || !loot_folder_code(all[i], true) || loot_folder_full(all[i]);
		for (int k = 0; k < z->n; ++k) had |= z->chip[k] == all[i];
		if (had) continue;
		chip_info(all[i], &c);
		if ((c.power > 0) == hits) out[m++] = all[i];
	}
	return m;
}

static int power(int chip) {
	ChipInfo c;
	chip_info(chip, &c);
	return c.power;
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
		if (power(other) > power(best)) best = other;
	}
	char code = loot_folder_code(best, true);
	z->code[z->n] = code == '*' ? CHIP_CODE_STAR : code - 'A';
	z->chip[z->n++] = best;
}

/* A dealer's price where they sat down twice, a bit off for once and a
 * third off for never */
static int asked(int chip, int sits) {
	int full = econ_retail(chip_price(chip) / 100, run.threat);
	return 100 * (sits > 1 ? full : sits ? full - (full + 6) / 7 : (2 * full + 1) / 3);
}

TabPrize tab_prize(int finds, int sits) {
	TabPrize z = { .sits = sits, .purse = (int)emu_read32(BN6_ZENNY) };
	uint32_t h = duty_here() ^ 0x7AB0F00Du;
	for (int i = 0; i < finds && i < GLITTER; ++i) find(&z, &h);
	if (z.n) z.price = asked(z.chip[0], sits);
	return z;
}

/* ---- kept ---- */

void tab_remember(void) {
	uint8_t *own = friendship.duty[FRIEND_TAB].own;
	own[TAB_WHO] = (uint8_t)(tab.deal.navi + 1);
	own[TAB_SITS] = (uint8_t)tab.walk.sits;
	own[TAB_FINDS] = (uint8_t)(tab.walk.home ? tab.walk.finds : 0);
}

TabPrize tab_prize_kept(void) {
	const uint8_t *own = friendship.duty[FRIEND_TAB].own;
	return tab_prize(own[TAB_FINDS], own[TAB_SITS]);
}

/* ---- the way through it ---- */

static const char *tell(int how, bool back) {
	TabPrize z = tab_prize_kept();
	return tab_tell(how, back || flag_get(LAYER_DUTY_FLAG), &z);
}

static bool offer(int how, PickOffer *o) {
	TabPrize z = tab_prize_kept();
	if (how != DUTY_WELL || z.purse < z.price) return false;
	for (int i = 0; i < z.n; ++i)
		o->c[o->n++] = (PickChoice){ .what = PICK_CHIP, .id = (uint16_t)z.chip[i], .code = (uint8_t)z.code[i], .script = -1 };
	return o->n > 0;
}

static DutyGift give(int row) {
	(void)row;
	TabPrize z = tab_prize_kept();
	return tab_give(&z);
}

/* Nothing in the pack is worth a BugFrag. With a purse too light the finds
 * stay with them. They've said so already, and need not cheer again. */
static bool small(int how) {
	TabPrize z = tab_prize_kept();
	if (how != DUTY_WELL || !z.n) return duty_gift_frags(friend_face(FRIEND_TAB), tab_small(how), tab_bye(), 1);
	flag_set(LAYER_DUTY_FLAG);
	return true;
}

const DutyPlan tab_plan = { .ask = tab_ask, .row = tab_rows, .rows = 2, .deal = tab_begin, .stage = &tab_stage, .how = tab_how,
	.tell = tell, .instead = true, .offer = offer, .give = give, .small = small };

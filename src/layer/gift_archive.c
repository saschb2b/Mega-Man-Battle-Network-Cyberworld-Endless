/* The first layer's gift. Both offers are made with the layer, before
 * the player sees either one. Only the original rolls advance its RNG. */
#include "gift_archive.h"

#include "chip_pool.h"
#include "data.h"
#include "game.h"
#include "loot.h"
#include "meta.h"
#include "run.h"
#include "save.h"
#include "scripts.h"
#include "shop.h"

#define GIFT_ATTACK_MIN 60
_Static_assert(GIFT_MORE == ARCHIVE_PACK_MOST - 1, "the gift holds the archive's whole pack");

/* A displayed power alone can be recovery, a conditional hit or an index
 * into the game's variable powers. Use the folder as the layer was made. */
static bool lead(int id) {
	if (!chip_standard(id) || !chip_direct(id) || loot_folder_full(id)) return false;
	ChipInfo ci;
	chip_info(id, &ci);
	return ci.power >= GIFT_ATTACK_MIN && ci.power <= 1000 && chip_def(id)->kind != CK_RECOVER && loot_folder_code(id, true);
}

/* Uniform among fits in the usual tier. Use a lower tier only if
 * needed. A reroll excludes the previous lead. */
static int attack(int net, int exclude) {
	short pool[META_LIBRARY_IDS];
	int n = chip_pool_list(net, pool, META_LIBRARY_IDS), best = -1, count = 0;
	for (int i = 0; i < n; ++i) {
		int id = pool[i], tier = chip_pool_tier(id);
		if (tier < 0 || tier < best || tier > 2 || id == exclude || !lead(id)) continue;
		if (tier > best) { best = tier; count = 0; }
		pool[count++] = (short)id;
	}
	return count ? pool[rng_range(0, count - 1)] : 0;
}

static int support(int original, int exclude) {
	if (original != exclude && lead(original)) return original;
	int id = 0;
	if (loot_older_share && rng_range(0, 99) < loot_older_share) id = attack(loot_older_net, exclude);
	if (!id) id = attack(CHIP_NET_BN6, exclude);
	return id ? id : original;
}

static bool in_first(const ScriptsGift *first, int id) {
	if (!first) return false;
	if (id == first->chip) return true;
	for (int i = 0; i < first->more; ++i)
		if (id == first->more_chip[i]) return true;
	return false;
}

/* Shuffle without replacement. Prefer a new kind within each group.
 * A small collection can still fill the pack with off-code extras. */
static int extras(const int *pool, int n, int *ids, int size, const ScriptsGift *first) {
	int got = 1;
	for (int pass = 0; pass < 6 && got < size; ++pass) {
		for (int j = 0; j < n && got < size; ++j) {
			int id = pool[j];
			if (id == ids[0]) continue;
			int group = loot_folder_full(id) ? 2 : loot_folder_code(id, true) ? 0 : 1;
			if (2 * group + in_first(first, id) == pass) ids[got++] = id;
		}
	}
	return got - 1;
}

static void pack(ScriptsGift *g, ChipInfo *ci, uint32_t seed, const ScriptsGift *first) {
	static int pool[META_LIBRARY_IDS];
	int size = archive_pack();
	int n = size ? archive_pack_pick(seed, pool, META_LIBRARY_IDS) : 0;
	int ids[ARCHIVE_PACK_MOST] = {0};
	int exclude = first ? first->chip : 0;
	for (int i = 0; i < n; ++i) {
		int id = pool[i];
		if (id == exclude || !lead(id)) continue;
		if (!ids[0]) ids[0] = id;
		if (!in_first(first, id)) { ids[0] = id; break; }
	}
	g->archive = ids[0] != 0;
	if (!g->archive) ids[0] = support(g->chip, exclude);
	g->more = extras(pool, n, ids, size, first);
	uint32_t pick = seed * 2654435761u;
	for (int k = 0; k <= g->more; ++k) {
		chip_info(ids[k], &ci[k]);
		int code = loot_folder_code(ids[k], true);
		if (!code && ci[k].ncodes) code = ci[k].codes[(pick >> (k * 8)) % (uint32_t)ci[k].ncodes];
		code = !code || code == '*' ? CHIP_CODE_STAR : code - 'A';
		if (!k) { g->chip = ids[0]; g->code = code; g->chip_name = ci[0].name; continue; }
		g->more_chip[k - 1] = ids[k];
		g->more_code[k - 1] = code;
		g->more_name[k - 1] = ci[k].name;
	}
}

/* Preserve the layer's draws and the week's standard offer. */
static void original(ScriptsGift *g, ChipInfo *ci) {
	char code = '*';
	int chip = -1;
	for (int tries = 0; tries < 24; ++tries) {
		int c = loot_pool_pick(2);
		if (c <= 0) break;
		chip_info(c, ci);
		chip = c;
		if (ci->power >= GIFT_ATTACK_MIN && ci->ncodes && chip_def(c)->kind != CK_RECOVER) break;
	}
	if (chip <= 0) chip = roll_chip(run.depth, 3, &code);
	chip_info(chip, ci);
	code = loot_fit_code(chip, ci->ncodes ? ci->codes[rng_range(0, ci->ncodes - 1)] : '*', true);
	g->chip = chip;
	g->code = code == '*' ? CHIP_CODE_STAR : code - 'A';
	g->chip_name = ci->name;
	ShopItem program;
	shop_pick_gift_program(&program, 0);
	g->program = program.id;
	g->color = program.code;
}

int gift_archive(TextArchive *text, int flag) {
	ScriptsGift g = { .flag = flag, .hp = 2, .comfort = profile.last_depth >= 1 && profile.last_depth <= 3,
		.brief = profile.runs >= 2, .head_start = (run.helpers & HELP_HEAD_START) != 0 };
	ChipInfo chips[ARCHIVE_PACK_MOST], others[ARCHIVE_PACK_MOST];
	original(&g, chips);
	if (save_slot_weekly()) return ta_gift(text, &g, NULL);
	uint32_t was = rng_state();
	rng_seed(run.layer_seed ^ 0x47494654u);
	pack(&g, chips, run.layer_seed, NULL);
	/* A fresh stream keeps the coin flip independent of the collection. */
	rng_seed(run.layer_seed ^ 0x524F4C4Cu);
	ScriptsGift again = { .flag = flag, .hp = rng_range(0, 1) ? 3 : 1, .chip = g.chip };
	ShopItem program;
	shop_pick_gift_program(&program, g.program);
	again.program = program.id;
	again.color = program.code;
	pack(&again, others, rng_next(), &g);
	rng_restore(was);
	return ta_gift(text, &g, &again);
}

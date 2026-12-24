/* The three chips a won Server offers (docs/game/progression/structure.md,
 * Risk the player chooses), well past Mystery Data: each the best of four
 * from where the Net Dealer finds his picks, two layers deeper. One of them
 * attacks, one helps and one is of either kind, so that the pick is between
 * ways to play the run and not three numbers. */
#include "server_chips.h"

#include <string.h>

#include "chip_worth.h"
#include "data.h"
#include "loot.h"

enum { ATTACKS, HELPS, EITHER };   /* the three, in the order they stand */
enum { DRAWN = 4, ROLLS = 48 };    /* (one roll in five is a chip that helps) */

/* A chip in the folder's codes or * goes with others in a hand and counts for
 * three of one that is played alone. (A Blade folder's Server gave HeatManEX H
 * before codes counted, and Thunder over an M-Cannon while they came first) */
enum { FITS = 3 };

typedef struct {
	ServerChip chip;
	bool fresh;
	int worth;
} Found;

/* One the layer's Net Dealer doesn't sell first (a playtester won a third
 * MoonBld A beside the two he had just bought), then the more useful */
static bool better(const Found *a, const Found *b) {
	return a->fresh != b->fresh ? a->fresh : a->worth > b->worth;
}

static bool sold(int id, const ShopItem *stock, int n) {
	for (int i = 0; i < n; ++i)
		if (stock[i].kind == 2 && stock[i].id == id) return true;
	return false;
}

static ServerChip roll(int depth) {
	ServerChip c = { 0, '*' };
	c.id = roll_chip(depth + 2, 4, &c.code);
	return c;
}

/* The folder's code for it, else its *, for any folder: an M-Cannon R went
 * with nothing a playtester carried */
static char fitted(ServerChip c) {
	ChipInfo ci;
	char fit = loot_folder_code(c.id, true);
	chip_info(c.id, &ci);
	return fit ? fit : strchr(ci.codes, '*') ? '*' : c.code;
}

void server_chips(int depth, const ShopItem *stock, int n, ServerChip out[SERVER_CHIPS]) {
	for (int k = 0; k < SERVER_CHIPS; ++k) {
		Found best = { 0 };
		for (int drawn = 0, rolls = 0; drawn < DRAWN && rolls < ROLLS; ++rolls) {
			Found f = { .chip = roll(depth) };
			if (f.chip.id <= 0 || (k != EITHER && chip_attacks(f.chip.id) != (k == ATTACKS))) continue;
			++drawn;
			bool again = false;
			for (int i = 0; i < k; ++i) again |= out[i].id == f.chip.id;
			/* (one that stands there already comes last, and is drawn all the same: how often this rolls
			 * is the seed's, never the folder's, and the layer's next object rolls after it) */
			f.fresh = !again && !sold(f.chip.id, stock, n);
			f.worth = again ? 0 : chip_worth(f.chip.id) * (loot_folder_code(f.chip.id, true) ? FITS : 1);
			if (best.chip.id <= 0 || better(&f, &best)) best = f;
		}
		if (best.chip.id <= 0) best.chip = roll(depth);
		out[k] = best.chip;
		out[k].code = fitted(best.chip);
	}
}

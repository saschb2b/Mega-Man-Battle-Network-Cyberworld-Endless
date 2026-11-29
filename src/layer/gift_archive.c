/* gift_archive.h */
#include "gift_archive.h"

#include <stdio.h>

#include "data.h"
#include "debug.h"
#include "loot.h"
#include "meta.h"
#include "run.h"
#include "save.h"

/* The chip archive's pack (docs/game/meta/archive.md): once enough kinds
 * are archived, the gift's chip is one of them, and more come with it;
 * drawn by the layer's seed in a stream of their own, after the gift's own
 * draws, so the layer's other rolls stay as they were. Each in the
 * folder's code where it has one, else one of its own. Not in the week's
 * net, whose profile is a standard one. False where the archive gives
 * none. */
_Static_assert(GIFT_MORE == ARCHIVE_PACK_MOST - 1, "the gift holds the archive's whole pack");
bool gift_archive(ScriptsGift *g, ChipInfo *ci) {
	int ids[ARCHIVE_PACK_MOST], n = save_slot_weekly() ? 0 : archive_pack_pick(run.layer_seed, ids, archive_pack());
	if (n <= 0) return false;
	uint32_t pick = run.layer_seed * 2654435761u;
	for (int k = 0; k < n; ++k) {
		chip_info(ids[k], &ci[k]);
		int code = ci[k].ncodes ? loot_fit_code(ids[k], ci[k].codes[(pick >> (k * 8)) % (uint32_t)ci[k].ncodes], true) : '*';
		code = code == '*' ? 26 : code - 'A';
		if (!k) { g->chip = ids[0]; g->code = code; g->power = ci[0].power; g->chip_name = ci[0].name; continue; }
		g->more_chip[k - 1] = ids[k];
		g->more_code[k - 1] = code;
		g->more_name[k - 1] = ci[k].name;
	}
	g->more = n - 1;
	g->archive = true;
	if (emu_debug_on()) fprintf(stderr, "gift: the archive's pack of %d, first %d \"%s\"\n", n, g->chip, g->chip_name);
	return true;
}

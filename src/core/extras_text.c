/* extras_text.h. Menu words, short and plain: what each extra brings to a
 * run, as KeyItem's box says what an item is, two lines at most. */
#include "extras_text.h"

#include <stddef.h>

#include "run.h"
#include "season.h"

const HelperInfo *extra_words(int e) {
	/* (in EXTRA_*'s order; the third, a note dim under the line, none
	 * now that the tournament is in runs, docs/game/tournament.md) */
	static const HelperInfo extras[EXTRAS] = {
		{ "Liberation", "BN5's Liberation Missions, on a dark layer past some forks", NULL },
		{ "Tournament", "A rare event on a layer: three Navis in a row for a prize", NULL },
		{ "Glitch", "A rare glitching pad to a layer that comes apart", NULL },
		{ "Virus Battler", "BN6's Virus Battler at a side path's end, in some acts", NULL },
		{ "DarkChips", "A flame of darkness offers a DarkChip in each act", NULL },
		{ "Older nets", "Other games' areas, Navis and viruses in BN6's net", NULL },
		{ "Seasonal", "The time of year, in town and in the Net", NULL },
		{ "Area games", "Each area's own game, like the Undernet's lookouts", NULL },
	};
	return &extras[e >= 0 && e < EXTRAS ? e : 0];
}

const char *extra_season_note(void) {
	return season_today() == SEASON_DECEMBER ? "On now: December" : "Next: December";
}

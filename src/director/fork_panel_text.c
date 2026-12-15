/* fork_panel_text.h. The panel speaks as the PET's own screens do: a name
 * on the band, a list's lines in the chat font, a fact a line and never a
 * sentence, BN6's comma without a space (docs/voice/rules.md, the PET's
 * text). What a way holds is its kind, never its contents: no chip, no
 * price in zenny, no count (docs/world/level-design/fork-read.md).
 * MegaMan's own words on a way are his reads' (fork_words.c,
 * home_words.c, service_words.c), shown in the NAVIGATOR box. The words
 * were small capitals at first, three lines a row; a review by players of
 * other run-based games and the owner found them hard to read, and what
 * a risked way gives up unsaid (docs/game/ways-on.md, The review). */
#include "fork_panel_text.h"

#include <stdio.h>

#include "fork_panel.h"
#include "net.h"

const char *fork_text_title(int page) { return page ? "GO BACK" : "ROUTE"; }

const char *fork_text_navigator(void) { return "NAVIGATOR"; }

const char *fork_text_turn(void) { return "L/R"; }

const char *fork_text_radio(void) { return "Crosstalk"; }
const char *fork_text_air(void) { return "Cut a signal,win two chips"; }

const char *fork_text_unknown(void) { return "???"; }

/* a layer's strongest call, as the fork's read ranks them */
static const char *call(unsigned holds, bool portal) {
	static const struct { unsigned holds; bool portal; const char *call; } calls[] = {
		{ HOLDS_GUARDIAN, false, "Strong Navi signal" },
		{ HOLDS_TOURNEY, true, "Tournament" },   /* (a tournament on the layer: docs/game/tournament.md) */
		{ HOLDS_RELAY, true, "Link Relay" },   /* (SciLab's Link Relay: docs/game/real-op.md) */
		{ HOLDS_SERVER, true, "Strong virus signal" },
		{ HOLDS_PROGRAMS, true, "NaviCust programs" },
		{ HOLDS_TRADER, true, "Chip Trader" },
		{ HOLDS_BUGTRADER, true, "BugFrag Trader" },
		{ HOLDS_DEALER, false, "Net Dealer" },
	};
	for (size_t i = 0; i < sizeof calls / sizeof *calls; ++i)
		if ((holds & calls[i].holds) && (!portal || calls[i].portal)) return calls[i].call;
	return "";
}

void fork_text_first(char *out, size_t n, unsigned holds) { snprintf(out, n, "%s", call(holds, true)); }

void fork_text_middle(char *out, size_t n, unsigned holds) {
	bool rest = (holds & HOLDS_DEALER) && (holds & HOLDS_HEAL);
	const char *more = holds & HOLDS_SERVER ? "virus signal" : holds & HOLDS_PROGRAMS ? "programs" : holds & HOLDS_TRADER ? "trader" : "";
	if (rest) snprintf(out, n, "Shop,heal%s%s", more[0] ? " and " : "", more);
	else snprintf(out, n, "%s", call(holds, false));
}

void fork_text_guardian(char *out, size_t n, const char *name) { snprintf(out, n, "%s", name ? name : "NEW"); }

const char *fork_text_undernet(void) { return "Tough viruses,richer data"; }

const char *fork_text_dark(void) { return "Liberation,speed pays"; }

const char *fork_text_dark_name(void) { return "Dark layer"; }

const char *fork_text_glitch(void) { return "It keeps changing"; }

const char *fork_text_stake(void) { return "No shop/heal"; }


const char *fork_text_sealed(void) { return "Sealed"; }

const char *fork_text_sealed_side(void) { return "Clear Secret Area"; }

const char *fork_text_missed_side(void) { return "Left in the dark"; }

const char *fork_text_page(int page) { return fork_text_title(page); }

const char *fork_text_back(void) { return "More data,a shop,a heal"; }

void fork_text_back_price(char *out, size_t n, int clock) { snprintf(out, n, "+%d%%", (clock + 1) * 10); }

void fork_text_back_note(char *out, size_t n, int clock) { snprintf(out, n, "GUARDIANS|+%d%% HP", (clock + 1) * 10); }

void fork_text_hp(char *out, size_t n, int hp, int max) { snprintf(out, n, "HP %d/%d", hp, max); }

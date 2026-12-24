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
#include "net_games.h"
#include "run.h"

const char *fork_text_title(void) { return "ROUTE"; }

const char *fork_text_navigator(void) { return "NAVIGATOR"; }

const char *fork_text_radio(void) { return "Crosstalk"; }
const char *fork_text_air(void) { return "3 crossed signals"; }

const char *fork_text_train(void) { return "Rescue train"; }
const char *fork_text_ride(void) { return "Straight to the guardian"; }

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

void fork_text_first(char *out, size_t n, int game, unsigned holds) {
	static const char *const games[GAME_KINDS] = { [GAME_LOOKOUTS] = "Lookouts", [GAME_KITCHEN] = "Fresh veggies", [GAME_FIRESTORM] = "Firestorm", [GAME_BLACKOUT] = "HeelNavi patrols", [GAME_SPIRITS] = "EvilSpirits" };
	snprintf(out, n, "%s", game > GAME_NONE && game < GAME_KINDS ? games[game] : call(holds, true));
}

void fork_text_middle(char *out, size_t n, unsigned holds) {
	const char *stops = holds & HOLDS_HEAL ? "Shop + Heal" : "Shop";
	const char *more = holds & HOLDS_SERVER ? "Server" : holds & HOLDS_PROGRAMS ? "NaviCust" : holds & HOLDS_TRADER ? "Chip Trader" : "";
	if (holds & HOLDS_DEALER) snprintf(out, n, "%s%s%s", stops, more[0] ? " + " : "", more);
	else snprintf(out, n, "%s", call(holds, false));
}

void fork_text_guardian(char *out, size_t n, const char *name) { snprintf(out, n, "%s", name ? name : "NEW"); }

/* (with its lookouts, which are what the way asks of a player: the
 * viruses are MegaMan's read's, undernet_way_words) */
const char *fork_text_undernet(void) {
	return layer_game(run.depth, BIOME_UNDERNET, LAYER_UNDERNET) == GAME_LOOKOUTS ? "Lookouts,better data" : "Tough viruses,better data";
}

const char *fork_text_dark(void) { return "Liberation / Par bonus"; }

const char *fork_text_dark_name(void) { return "Dark layer"; }

const char *fork_text_glitch(void) { return "Unstable signal"; }

const char *fork_text_stake(unsigned holds) { return holds & HOLDS_HEAL ? "No shop" : "No shop/heal"; }

const char *fork_text_sealed(void) { return "Sealed"; }

const char *fork_text_sealed_side(void) { return "Clear Secret Area"; }

const char *fork_text_missed_side(void) { return "Signal lost"; }

const char *fork_text_page(int page) { return page == FORK_PAGE_BACK ? "REVISIT AREAS" : "NEXT ACT"; }

const char *fork_text_back(unsigned holds) { return holds & HOLDS_HEAL ? "Shop + Heal + Data" : "Shop + Data"; }

void fork_text_back_price(char *out, size_t n, int clock) { snprintf(out, n, "+%d%%", clock * RUN_CLOCK_PERCENT); }

void fork_text_back_note(char *out, size_t n, int clock) { snprintf(out, n, "GUARDIANS|+%d%% HP", clock * RUN_CLOCK_PERCENT); }

void fork_text_hp(char *out, size_t n, int hp, int max) { snprintf(out, n, "HP %d/%d", hp, max); }

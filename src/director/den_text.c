/* How a partner responds to a visit. */
#include "den.h"

#include <stdio.h>
#include "chip_entry.h"
#include "chips.h"
#include "data.h"
#include "den_game.h"
#include "save.h"
#include "xchips_text.h"

/* Order is also the saved keepsake bit. New hosts follow the existing ones. */
static const struct { int ai; const char *name, *goal, *place; } games[] = {
	{ DIG, "Gem Dig", "6 swings. Tap on impact!", "MINI-GAME" },
	{ RALLY, "Pond Rally", "Line up. Shoot the gems!", "MINI-GAME" },
	{ MANOR, "Manor Lights", "Flip four. Light them all!", "CASTILLO" },
	{ CASTLE, "Castle Cut", "One cut. Get more gems!", "GARGOYLE CASTLE" },
	{ SCHOOL, "School Call", "Echo the fish in order!", "SEASIDE AQUARIUM" },
	{ PINBALL, "Tree Pinball", "Light all 4. Shoot the gate!", "JUDGE TREE" },
	{ LUNCH, "Lunch Rush", "Tap to keep heat in gold!", "CLASS 6-1" },
	{ BOUNCE, "Buoy Hop", "Steer onto the floats!", "AQUARIUM COMP" },
};

_Static_assert(sizeof games / sizeof games[0] == DEN_GAMES, "Each game has a resident");
_Static_assert(TRIP_FIRST - GARDEN_GAMES == sizeof profile.story_best / sizeof profile.story_best[0], "One record per story");
_Static_assert(DEN_GAMES - TRIP_FIRST == sizeof profile.trip_best / sizeof profile.trip_best[0], "One record per trip");
_Static_assert(DEN_GAMES <= 8, "Each keepsake needs a bit");

int den_host(int index) {
	return index >= 0 && index < DEN_GAMES ? games[index].ai : 0;
}

int den_host_index(int ai) {
	for (int i = 0; den_host(i); ++i)
		if (den_host(i) == ai) return i;
	return -1;
}

static const char *partner_goal(char *out, size_t n) {
	int form = den_goal(den.ai);
	if (partner_learned(den.ai, form)) {
		snprintf(out, n, "All forms earned!|{A}Choose form");
		return "FORMS";
	}
	const PartnerGrowth *g = &profile.growth[den.ai];
	if (partner_ready(den.ai, form)) snprintf(out, n, "%s is ready!|{A}View form", partner_rank(form));
	else snprintf(out, n, "%s    Care %d/2   Chips %d/%d|{A}Check goals", partner_rank(form),
		partner_care_count(den.ai) >= 2 ? 2 : partner_care_count(den.ai), g->food, partner_food(form));
	/* (raising one takes time and chips: how long it is for, before any of it is spent. A dive has no den, but for one
	 * begun before it stayed home) */
	return save_slot_weekly() ? "THIS DIVE ONLY" : "KEPT ACROSS RUNS";
}

static void journal(char *out, size_t n, const PartnerTrip *t, const PartnerHistory *h) {
	if (!h->runs) {
		snprintf(out, n, "Calls %u    Visits %u|Guardian KOs %u", t->calls, t->visits, t->guardians);
		return;
	}
	const char *end = h->end == PET_WON ? "Cleared" : h->end == PET_LEFT ? "Retired" : "Deleted";
	snprintf(out, n, "%u runs %u calls %u KOs|%u bosses  %s %s", h->runs, h->calls, h->finishes, h->guardians, partner_rank(h->last_form), end);
}

const char *den_destination(void) {
	if (den.editing) return den.place.slot < 0 ? "TO PACK" : "TO FOLDER";
	return den.place.slot < 0 ? "IN PACK" : "IN FOLDER";
}

/* Before Team up, describe the chip that will actually move. A second
 * partner replaces the call. Only a first call can displace a Standard. */
static void preview(char *s, size_t n) {
	int old = (int)chip_entry_id(den.place.entry);
	int code = (int)chip_entry_code(den.place.entry);
	bool same = den.ai == partner_run()->active;
	char name[32] = "";
	if (den.place.slot < 0) {
		snprintf(s, n, "%s", partner_current() ? "Stays in the Pack." : "No room for a Mega.");
	} else if (same) {
		snprintf(s, n, "Change the chip code.");
	} else {
		chips_name(old, name, sizeof name);
		snprintf(s, n, partner_ai(old) ? "Replaces %s %c" : "%s %c to Pack", name, code == CHIP_CODE_STAR ? '*' : 'A' + code);
	}
}

void den_team_note(char *s, size_t n) {
	if (den.editing) {
		char first[64];
		preview(first, sizeof first);
		snprintf(s, n, "%s|{A}%s {B}Cancel", first, den.ai == partner_run()->active ? "Keep" : "Team up");
		return;
	}
	char name[32] = "";
	enemy_name(partner_id(den.ai, PET_V1), name, sizeof name);
	if (den.place.slot < 0) snprintf(s, n, "Equip in ChipFolder|to call %s.", name);
	else if (!den.place.in_use) snprintf(s, n, "Equip this folder|to call %s.", name);
	else {
		xchips_text_call(name, sizeof name, den.ai, partner_form_now(den.ai));
		snprintf(s, n, "{}%s|Needs room in your row.", name);
	}
}

static const char *team(char *s, size_t n) {
	char call[32];
	xchips_text_call(call, sizeof call, den.ai, partner_form_now(den.ai));
	if (partner_run()->active == den.ai) {
		const char *status = den.place.slot < 0 ? "Equip to call in battle." :
			den.place.in_use ? call : "Folder not equipped.";
		snprintf(s, n, "%s|{A}Change code", status);
		return den_destination();
	}
	if (partner_current()) {
		char name[32];
		chips_name(partner_current(), name, sizeof name);
		snprintf(s, n, "%s|{A}Swap out %s", call, name);
	} else snprintf(s, n, "%s|{A}Pick code", call);
	return "PARTNER CHIP";
}

const char *den_note(char *line, size_t n, const PartnerTrip *t, const PartnerHistory *h) {
	const char *title;
	int game = den_host_index(den.ai);
	if (den.action == DEN_STORY) { journal(line, n, t, h); title = h->runs ? "DEN RECORD" : "THIS RUN"; }
	else if (den.action == DEN_TEAM) {
		title = team(line, n);
	} else if (den.action == DEN_GROW) {
		title = partner_goal(line, n);
	} else if (game >= 0) {
		snprintf(line, n, "{A}Play %s|%s", games[game].name, games[game].goal);
		title = games[game].place;
	} else { snprintf(line, n, "{A}Call over and pet|{A}Play fetch nearby"); title = "PET"; }
	return title;
}

const char *den_mood(int ai) {
	static const char *const traits[] = {
		"BUILDER", "DANCER", "SLEEPY", "CURIOUS", "FRIENDLY"
	};
	return traits[den_trait(ai)];
}

const char *den_game_name(int ai) {
	int i = den_host_index(ai);
	return i < 0 ? NULL : games[i].name;
}

const char *den_pond_label(void) {
	const char *name = den_game_name(profile.host);
	if (name && profile.pond == 2 && partner_open(profile.host)) return name;
	return profile.pond ? "TOSS" : "FLOAT";
}

const char *den_pond_status(void) {
	if (!den.bank || !den.news || profile.pond != 1) return NULL;
	return "After the next Guardian";
}

static const char *chip_note(char *s, size_t n) {
	const DenSpare *spare = den_spare(den.pick);
	int favorite = den_favorite(den.ai);
	char name[32] = "";
	if (den.page == DEN_GIVE && spare) {
		chips_name(spare->id, name, sizeof name);
		snprintf(s, n, "Give 1 %s %c?|{A}Give {B}Keep", name, spare->code == 26 ? '*' : 'A' + spare->code);
		return "FEED";
	}
	if (den.page == DEN_PACK && !spare) {
		snprintf(s, n, "No spare Standard chips.|Check the Pack later.");
		return "PACK";
	}
	if (profile.growth[den.ai].food >= partner_food(den.goal)) {
		snprintf(s, n, "Full for %s", partner_rank(den.goal));
		return "CHIPS";
	}
	if (favorite) {
		chips_name(favorite, name, sizeof name);
		snprintf(s, n, "%s  +2   Others  +1|{A}%s", name, den.page == DEN_PACK ? "Choose chip" : "Open Pack");
	} else snprintf(s, n, "A spare Standard chip|adds one point.");
	return favorite ? "FAVORITE" : "CHIPS";
}

static void feat_note(char *s, size_t n) {
	static const char *const feats[] = { "",
		"Win with a partner KO|or survive a Guardian.",
		"Beat a Guardian with|your pet at full HP.",
		"As V3, land the last|hit on a Guardian.",
		"",
		"As Rare, score 2 KOs|in one battle."
	};
	/* (its wind takes no HP: what falls in it is its KO, partner_call.c) */
	static const char *const wind[] = { "",
		"Delete a foe in its wind|or survive a Guardian.",
		"Beat a Guardian with|your pet at full HP.",
		"As V3, delete a Guardian|in its wind.",
		"",
		"As Rare, delete 2 foes|in its wind in a battle."
	};
	bool blows = den.ai == PET_WINDBOX;
	if (den.goal == PET_RARE) snprintf(s, n, blows ? "Foes deleted in its wind|at V2 or higher   %u/%d" : "Partner KOs at V2|or higher    %u/%d",
		profile.growth[den.ai].rare, RARE_FINISHES);
	else snprintf(s, n, "%s", (blows ? wind : feats)[den.goal]);
}

const char *den_goal_note(char *s, size_t n) {
	const PartnerGrowth *g = &profile.growth[den.ai];
	if (den.page == DEN_PACK || den.page == DEN_GIVE || den.row == GROW_FOOD) return chip_note(s, n);
	if (den.row == GROW_CARE) {
		if (partner_care_count(den.ai) >= CARE_NEEDED) snprintf(s, n, "Care complete!|{A}Play outside");
		else if (g->care & CARE_PET) snprintf(s, n, "{A}Call for fetch|Or play a favorite song");
		else snprintf(s, n, "{A}Pet on the grass|Then fetch or dance.");
		return "CARE";
	}
	if (den.row == GROW_FEAT) { feat_note(s, n); return "PARTNER FEAT"; }
	if (partner_learned(den.ai, den.goal)) {
		if (den.goal == partner_form_now(den.ai)) snprintf(s, n, "Current form|{<>}Browse");
		else snprintf(s, n, "{A}Use %s|For this run and the next", partner_rank(den.goal));
		return "FORMS";
	}
	char call[32];
	xchips_text_call(call, sizeof call, den.ai, den.goal);
	if (partner_ready(den.ai, den.goal)) {
		snprintf(s, n, "{A}Evolve into %s|%s", partner_rank(den.goal), call);
		return "READY";
	}
	/* (what the form is raised for, to weigh one branch against the other before the first chip) */
	snprintf(s, n, "{}%d HP   %dMB|{}%s", partner_max(den.ai, den.goal), partner_mb(den.goal), call);
	return "NEXT FORM";
}

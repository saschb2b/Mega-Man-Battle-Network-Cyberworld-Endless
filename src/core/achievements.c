#include "achievements.h"

#include <stddef.h>

#include "jobs.h"
#include "meta.h"
#include "save.h"

#define EMBLEMS profile.achievements
_Static_assert(AC_COUNT <= 64 && JOB_KINDS <= 32, "extend the profile record before adding more goals");

/* Five folders may all prove the same point. Keep the actual starts so a
 * different set of five works just as well and replay never adds a win. */
static const int starts[] = {
	FOLDER_STANDARD, FOLDER_BLADE, FOLDER_STORM, FOLDER_ZCANON, FOLDER_BUSTING, FOLDER_LEAN,
	FOLDER_STEADY, FOLDER_NAVI, FOLDER_EMBER, FOLDER_TIDE, FOLDER_BREAKER
};

_Static_assert(sizeof starts / sizeof starts[0] == AC_VARIETY - AC_STANDARD, "every starting folder has an emblem");

static const struct { const char *name; int first, count; } pages[] = {
	{ "The Net", AC_GUARD, 8 }, { "Battle", AC_S, 8 }, { "Side trips", AC_ORDER, 8 },
	{ "Requests", AC_PAID, 8 }, { "Collection", AC_SHELF, 8 }, { "Folders I", AC_STANDARD, 6 }, { "Folders II", AC_STEADY, 6 },
	{ "Trials", AC_ADVANCE, 7 }
};

static const struct { const char *name, *goal; int target, grade; } goals[AC_COUNT] = {
	[AC_GUARD] = { "Open the gate", "Delete a guardian.", 1, EMBLEM_STANDARD },
	[AC_SHORT] = { "Home in time", "Clear the short Net.", 1, EMBLEM_STANDARD },
	[AC_DEEP] = { "Past the shallows", "Reach layer 13 in Endless.", 13, EMBLEM_STANDARD },
	[AC_CYCLE] = { "Round again", "Reach layer 20 in Endless.", 20, EMBLEM_MEGA },
	[AC_SECRET] = { "Behind the lock", "Clear the Secret Area.", 1, EMBLEM_MEGA },
	[AC_THREE] = { "Rising tide", "Clear the short Net at threat 3 or higher.", 3, EMBLEM_MEGA },
	[AC_SIX] = { "High voltage", "Clear the short Net at threat 6 or higher.", 6, EMBLEM_MEGA },
	[AC_TEN] = { "Double trouble", "Clear the short Net at threat 10.", 10, EMBLEM_GIGA },
	[AC_S] = { "Top marks", "Earn an S in a field battle.", 1, EMBLEM_STANDARD },
	[AC_FLASH] = { "Blink", "Win in 5s or less with no HP lost in the field.", 1, EMBLEM_MEGA },
	[AC_THIN] = { "Nowhere to go", "Win with 3 enemy panels or fewer in the field.", 1, EMBLEM_MEGA },
	[AC_QUICK] = { "Photo finish", "Beat a guardian in 30 seconds or less.", 1, EMBLEM_MEGA },
	[AC_FULL] = { "Good as new", "Finish a guardian battle at full HP.", 1, EMBLEM_STANDARD },
	[AC_THREAD] = { "Hanging on", "Beat a guardian with at most 10% HP left.", 1, EMBLEM_MEGA },
	[AC_SPRINT] = { "Perfect tempo", "Beat a guardian at full HP in 15s or less.", 1, EMBLEM_GIGA },
	[AC_DRY] = { "Travel light", "No Recovery chips till the guardian falls.", 1, EMBLEM_MEGA },
	[AC_ORDER] = { "Special order", "Order a chip at AsterLand.", 1, EMBLEM_STANDARD },
	[AC_DUEL] = { "Quick draw", "Win a duel against ProtoMan.", 1, EMBLEM_STANDARD },
	[AC_PROTO] = { "Clearance", "Win a NetBattle against ProtoMan.", 1, EMBLEM_MEGA },
	[AC_UNDER] = { "Below the Net", "Take a detour into the Undernet.", 1, EMBLEM_STANDARD },
	[AC_GLITCH] = { "Signal lost", "Enter a Glitch layer.", 1, EMBLEM_STANDARD },
	[AC_POT] = { "Cash out", "Take a Virus Battler pot after a win.", 1, EMBLEM_STANDARD },
	[AC_LAB] = { "Test pilot", "Fight a test battle in the Battle Lab.", 1, EMBLEM_STANDARD },
	[AC_CUP] = { "On the podium", "Win a tournament.", 1, EMBLEM_MEGA },
	[AC_PAID] = { "First request", "Turn in a finished request at home.", 1, EMBLEM_STANDARD },
	[AC_TRADE] = { "From the Pack", "Trade a requested chip to the NetBattler.", 1, EMBLEM_STANDARD },
	[AC_VOW] = { "My word", "Turn in the no-patch vow.", 1, EMBLEM_STANDARD },
	[AC_TOWN] = { "Around town", "Finish a job for each of the three clients.", 3, EMBLEM_STANDARD },
	[AC_BOARD] = { "Bet on it", "Turn in 3 different NetBattler jobs.", 3, EMBLEM_MEGA },
	[AC_CLUB] = { "Club captain", "Turn in 3 different club challenges.", 3, EMBLEM_MEGA },
	[AC_LAB_JOBS] = { "Field notes", "Turn in 3 different lab assignments.", 3, EMBLEM_MEGA },
	[AC_DOZEN] = { "Word gets around", "Turn in 12 different request types.", 12, EMBLEM_GIGA },
	[AC_SHELF] = { "Bookworm", "Record 50 different chips in the Library.", 50, EMBLEM_STANDARD },
	[AC_LIBRARY] = { "Librarian", "Record 180 different chips in the Library.", 180, EMBLEM_MEGA },
	[AC_SPINS] = { "Full rotation", "Find all six Spin colors across your runs.", 6, EMBLEM_MEGA },
	[AC_PROGRAMS] = { "Toolbox", "Find 16 different NaviCust programs.", 16, EMBLEM_MEGA },
	[AC_CODES] = { "Small wonders", "Enter 5 different compression codes.", 5, EMBLEM_MEGA },
	[AC_SONGS] = { "On the air", "Collect 6 recordings for the jukebox.", 6, EMBLEM_MEGA },
	[AC_ARCHIVE] = { "Second copies", "Archive 20 different chips at the lab.", 20, EMBLEM_MEGA },
	[AC_COLORS] = { "Color wheel", "Collect 5 palettes beyond Classic.", 5, EMBLEM_MEGA },
	[AC_STANDARD] = { "Old faithful", "Clear the short Net starting with Standard.", 1, EMBLEM_STANDARD },
	[AC_BLADE] = { "Close quarters", "Clear the short Net starting with Blade.", 1, EMBLEM_MEGA },
	[AC_STORM] = { "Thunderhead", "Clear the short Net starting with Storm.", 1, EMBLEM_MEGA },
	[AC_ZCANON] = { "In formation", "Clear the short Net starting with Z-Canon.", 1, EMBLEM_MEGA },
	[AC_BUSTING] = { "Heavy hitter", "Clear the short Net starting with Busting.", 1, EMBLEM_MEGA },
	[AC_LEAN] = { "One letter", "Clear the short Net starting with Lean.", 1, EMBLEM_MEGA },
	[AC_STEADY] = { "Long game", "Clear the short Net starting with Steady.", 1, EMBLEM_MEGA },
	[AC_NAVI] = { "Roll call", "Clear the short Net starting with Navi.", 1, EMBLEM_MEGA },
	[AC_EMBER] = { "Brush fire", "Clear the short Net starting with Ember.", 1, EMBLEM_MEGA },
	[AC_TIDE] = { "High water", "Clear the short Net starting with Tide.", 1, EMBLEM_MEGA },
	[AC_BREAKER] = { "Fault line", "Clear the short Net starting with Breaker.", 1, EMBLEM_MEGA },
	[AC_VARIETY] = { "Change of plan", "Win the short Net with 5 different folders.", 5, EMBLEM_GIGA },
	[AC_ADVANCE] = { "All together", "Use a Program Advance in the Net.", 1, EMBLEM_STANDARD },
	[AC_SURGE] = { "Quick fix", "Field win in 10s or less with a net HP gain.", 1, EMBLEM_MEGA },
	[AC_GRIDLOCK] = { "Gridlock", "Field S with at most 3 enemy panels left.", 1, EMBLEM_GIGA },
	[AC_DARES] = { "Double dare", "Turn in Solo Act and On The Edge.", 2, EMBLEM_MEGA },
	[AC_CLOCK] = { "Overtime", "Win the short Net after 2+ trips back.", 1, EMBLEM_MEGA },
	[AC_STOCK] = { "Factory spec", "Win short at threat 6+ starting with Standard.", 1, EMBLEM_GIGA },
	[AC_TWICE] = { "Second lap", "Reach layer 39 in Endless.", 39, EMBLEM_GIGA },
};

static uint64_t pending;   /* earned together, before the next free moment */
static unsigned bit(int id) { return 1u << (id % 32); }
static bool earned(int id) { return (EMBLEMS.earned[id / 32] & bit(id)) != 0; }
static bool fresh(int id) { return earned(id) && !(EMBLEMS.seen[id / 32] & bit(id)); }

bool achievements_available(void) { return !save_slot_weekly(); }
static bool eligible(void) { return achievements_available() && !profile_run_seeded(); }

static bool award(int id) {
	if (earned(id)) return false;
	EMBLEMS.earned[id / 32] |= bit(id);
	if (EMBLEMS.pinned == (unsigned)id + 1) EMBLEMS.pinned = 0;
	pending |= UINT64_C(1) << id;
	return true;
}

void achievement_earn(int id) {
	if (eligible() && id >= 0 && id < AC_COUNT && award(id)) profile_save();
}

/* Only this batch. There may be older unread emblems on earlier pages.
 * Taking the notice never marks the emblems read. */
int achievement_notice(int *page, int *row) {
	uint64_t batch = pending;
	pending = 0;
	if (!batch || !eligible()) return 0;
	int count = 0;
	for (int p = 0; p < achievement_pages(); ++p)
		for (int i = 0; i < pages[p].count; ++i) {
			int id = pages[p].first + i;
			if (!(batch & (UINT64_C(1) << id)) || !fresh(id)) continue;
			if (!count) { *page = p; *row = i; }
			++count;
		}
	return count;
}

bool achievement_won_with(int folder) {
	for (int i = 0; i < AC_VARIETY - AC_STANDARD; ++i)
		if (starts[i] == folder) return earned(AC_STANDARD + i);
	return false;
}

void achievement_win(int folder, int trips, int threat) {
	if (trips >= 2) achievement_earn(AC_CLOCK);
	if (folder == FOLDER_STANDARD && threat >= 6) achievement_earn(AC_STOCK);
	for (int i = 0; i < AC_VARIETY - AC_STANDARD; ++i)
		if (starts[i] == folder) achievement_earn(AC_STANDARD + i);
}

bool achievement_filed(int kind) {
	return kind > JOB_NONE && kind < JOB_KINDS && (EMBLEMS.jobs & bit(kind));
}

void achievement_paid(int kind) {
	if (!eligible() || kind <= JOB_NONE || kind >= JOB_KINDS || achievement_filed(kind)) return;
	EMBLEMS.jobs |= bit(kind);
	profile_save();
}

void achievement_battle(int lost, int frames, int rank, int ground) {
	if (!eligible()) return;
	bool changed = false;
	if (rank == 11) changed |= award(AC_S);
	if (lost <= 0 && frames > 0 && frames <= JOB_FLASH_FRAMES) changed |= award(AC_FLASH);
	if (lost < 0 && frames > 0 && frames <= JOB_QUICK_FRAMES) changed |= award(AC_SURGE);
	if (ground >= 0 && ground <= 3) {
		changed |= award(AC_THIN);
		if (rank == 11) changed |= award(AC_GRIDLOCK);
	}
	if (changed) profile_save();
}

void achievement_guardian(int hp, int max_hp, int frames) {
	if (!eligible()) return;
	bool changed = award(AC_GUARD);
	if (frames > 0 && frames <= JOB_RACE_FRAMES) changed |= award(AC_QUICK);
	if (max_hp > 0 && hp >= max_hp) {
		changed |= award(AC_FULL);
		if (frames > 0 && frames <= 900) changed |= award(AC_SPRINT);
	}
	if (hp > 0 && hp * 10 <= max_hp) changed |= award(AC_THREAD);
	if (changed) profile_save();
}

static int bits(unsigned v) {
	int n = 0;
	for (; v; v &= v - 1) ++n;
	return n;
}

static int set_size(const uint8_t *set, size_t len) {
	int n = 0;
	for (size_t i = 0; i < len; ++i) n += bits(set[i]);
	return n;
}

static int collected(int id) {
	int n = 0;
	switch (id) {
	case AC_SHELF:
	case AC_LIBRARY:
		return set_size(profile.library, sizeof profile.library) + set_size(profile.library_x, sizeof profile.library_x) +
			set_size(profile.library_w, sizeof profile.library_w);
	case AC_PROGRAMS: return set_size(profile.programs_found, sizeof profile.programs_found);
	case AC_SPINS: return bits(meta_spins());
	case AC_CODES: return set_size(profile.codes_entered, sizeof profile.codes_entered);
	case AC_SONGS:
		for (size_t i = 0; i < sizeof profile.songs / sizeof profile.songs[0]; ++i) n += profile.songs[i] != 0;
		break;
	case AC_ARCHIVE:
		for (int i = 0; i < ARCHIVE_BYTES; ++i) n += ((profile.archive[i] & 15) != 0) + ((profile.archive[i] >> 4) != 0);
		break;
	case AC_COLORS: return bits(profile.looks_owned & ~1u);
	}
	return n;
}

static int paid(int id) {
	int n[JOB_ASKERS] = { 0 };
	for (int k = 1; k < JOB_KINDS; ++k)
		if (achievement_filed(k)) ++n[jobs_asker(k)];
	if (id == AC_TRADE) return achievement_filed(JOB_BRING);
	if (id == AC_VOW) return achievement_filed(JOB_VOW);
	if (id == AC_TOWN) return !!n[0] + !!n[1] + !!n[2];
	if (id >= AC_BOARD && id <= AC_LAB_JOBS) return n[id - AC_BOARD];
	return bits(EMBLEMS.jobs);
}

static int value(int id) {
	if (earned(id)) return goals[id].target;
	if (id >= AC_SHELF && id <= AC_COLORS) return collected(id);
	if (id >= AC_PAID && id <= AC_DOZEN) return paid(id);
	switch (id) {
	case AC_GUARD: return profile.bosses > 0 || profile.short_wins > 0;
	case AC_SHORT: return profile.short_wins > 0;
	case AC_DEEP:
	case AC_CYCLE:
	case AC_TWICE: return profile.best_depth;
	case AC_DARES: return achievement_filed(JOB_SOLO) + achievement_filed(JOB_EDGE);
	case AC_SECRET: return profile.secret_clears > 0;
	case AC_THREE:
	case AC_SIX:
	case AC_TEN: {
		int best = 0;
		for (int i = 0; i < 4; ++i) if (meta_form_best(i) > best) best = meta_form_best(i);
		return best;
	}
	case AC_VARIETY: {
		int n = 0;
		for (int i = AC_STANDARD; i < AC_VARIETY; ++i) n += earned(i);
		return n;
	}
	default: return 0;
	}
}

/* Historical facts are credited on load. A known collection remains a
 * collection even on a typed seed. Performance goals use live events or
 * established personal records only. Never infer a winning starting folder. */
void achievements_refresh(bool loading) {
	if (achievements_available())
		for (int i = 0; i < AC_COUNT; ++i)
			if (!earned(i) && value(i) >= goals[i].target) award(i);
	if (loading) pending = 0;
}

const char *achievement_grade(int grade) {
	return grade == EMBLEM_GIGA ? "GIGA" : grade == EMBLEM_MEGA ? "MEGA" : "STANDARD";
}

int achievement_pages(void) { return (int)(sizeof pages / sizeof pages[0]); }
const char *achievement_page(int page) { return pages[page].name; }
int achievement_rows(int page) { return pages[page].count; }
int achievement_total(void) { return AC_COUNT; }

int achievement_count(bool unread) {
	int n = 0;
	for (int i = 0; i < AC_COUNT; ++i) n += unread ? fresh(i) : earned(i);
	return n;
}

AchievementRow achievement_row(int page, int row) {
	int id = pages[page].first + row;
	return (AchievementRow){ goals[id].name, goals[id].goal, value(id), goals[id].target, earned(id), fresh(id),
		EMBLEMS.pinned == (unsigned)id + 1, id, goals[id].grade };
}

void achievement_read(int page, int row) {
	int id = pages[page].first + row;
	if (!fresh(id)) return;
	EMBLEMS.seen[id / 32] |= bit(id);
	profile_save();
}

void achievement_pin(int page, int row) {
	int id = pages[page].first + row;
	if (earned(id) || !achievements_available()) return;
	EMBLEMS.pinned = EMBLEMS.pinned == (unsigned)id + 1 ? 0 : (unsigned)id + 1;
	profile_save();
}

const char *achievement_target(void) {
	return EMBLEMS.pinned && EMBLEMS.pinned <= AC_COUNT && eligible() ? goals[EMBLEMS.pinned - 1].goal : NULL;
}

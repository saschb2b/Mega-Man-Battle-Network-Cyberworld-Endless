#include "achievements.h"

#include <stddef.h>
#include <string.h>

#include "achievement_list.h"
#include "battle_data.h"
#include "bn6.h"
#include "chip_pool.h"
#include "jobs.h"
#include "meta.h"
#include "rivals.h"
#include "run.h"
#include "save.h"
#include "super_boss.h"

#define EMBLEMS profile.achievements
#define MORE profile.achievements_more
enum { WORDS = (AC_IDS + 31) / 32 };
_Static_assert(AC_COUNT <= 128 && AC_FRIENDS == 128 && AC_IDS <= 160 && JOB_KINDS <= 32, "extend the profile record before adding more goals");

/* Five folders may all prove the same point. Keep the actual starts so a
 * different set of five works just as well and replay never adds a win. */
static const int starts[] = {
	FOLDER_STANDARD, FOLDER_BLADE, FOLDER_STORM, FOLDER_ZCANON, FOLDER_BUSTING, FOLDER_LEAN,
	FOLDER_STEADY, FOLDER_NAVI, FOLDER_EMBER, FOLDER_TIDE, FOLDER_BREAKER
};

_Static_assert(sizeof starts / sizeof starts[0] == AC_VARIETY - AC_STANDARD, "every starting folder has an emblem");

static const FriendEmblems *friends;
static uint32_t pending[WORDS];   /* earned together, before the next free moment */
static int dive;                  /* how deep the run on the field has come. The profile learns it as the run ends */

void achievement_friends(const FriendEmblems *store) { friends = store; }

/* The profile had room for 64. The next ones stand at its end, and the
 * friends' in their own file. */
static uint32_t *word(int id, bool seen) {
	int w = id / 32;
	if (id >= AC_FRIENDS) return seen ? friends->seen : friends->earned;
	if (w < 2) return seen ? &EMBLEMS.seen[w] : &EMBLEMS.earned[w];
	return seen ? &MORE.seen[w - 2] : &MORE.earned[w - 2];
}

static uint32_t bit(int id) { return UINT32_C(1) << (id % 32); }
static bool known(int id) { return (id >= 0 && id < AC_COUNT) || (friends && id >= AC_FRIENDS && id < AC_IDS); }
static bool earned(int id) { return (*word(id, false) & bit(id)) != 0; }
static bool fresh(int id) { return earned(id) && !(*word(id, true) & bit(id)); }
static int at(int page, int row) { return achievement_log[page].ids[row]; }

bool achievements_available(void) { return !save_slot_weekly(); }
static bool eligible(void) { return achievements_available() && !profile_run_seeded(); }

static bool award(int id) {
	if (earned(id)) return false;
	*word(id, false) |= bit(id);
	if (EMBLEMS.pinned == (unsigned)id + 1) EMBLEMS.pinned = 0;
	pending[id / 32] |= bit(id);
	return true;
}

static void keep(int id) {
	if (id >= AC_FRIENDS) friends->save();
	else profile_save();
}

void achievement_earn(int id) {
	if (eligible() && known(id) && award(id)) keep(id);
}

static bool take(uint32_t batch[WORDS]) {
	uint32_t any = 0;
	for (int w = 0; w < WORDS; ++w) any |= batch[w] = pending[w];
	memset(pending, 0, sizeof pending);
	return any != 0;
}

/* Only this batch. There may be older unread emblems on earlier pages.
 * Taking the notice never marks the emblems read. */
int achievement_notice(int *page, int *row) {
	uint32_t batch[WORDS];
	if (!take(batch) || !eligible()) return 0;
	int count = 0;
	for (int p = 0; p < achievement_pages(); ++p)
		for (int i = 0; i < achievement_rows(p); ++i) {
			int id = at(p, i);
			if (!(batch[id / 32] & bit(id)) || !fresh(id)) continue;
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

void achievement_battle(const AchievementBattle *b) {
	if (!eligible()) return;
	bool changed = false;
	if (b->rank == 11) changed |= award(AC_S);
	if (b->lost <= 0 && b->frames > 0 && b->frames <= JOB_FLASH_FRAMES) changed |= award(AC_FLASH);
	if (b->lost < 0 && b->frames > 0 && b->frames <= JOB_QUICK_FRAMES) changed |= award(AC_SURGE);
	if (b->ground >= 0 && b->ground <= 3) {
		changed |= award(AC_THIN);
		if (b->rank == 11) changed |= award(AC_GRIDLOCK);
	}
	if (b->synchro) changed |= award(AC_SYNC);
	if (changed) profile_save();
}

void achievement_guardian(int hp, int max_hp, int frames, int form) {
	if (!eligible()) return;
	bool changed = award(AC_GUARD);
	if (frames > 0 && frames <= JOB_RACE_FRAMES) changed |= award(AC_QUICK);
	if (max_hp > 0 && hp >= max_hp) {
		changed |= award(AC_FULL);
		if (frames > 0 && frames <= 900) changed |= award(AC_SPRINT);
	}
	if (hp > 0 && hp * 10 <= max_hp) changed |= award(AC_THREAD);
	/* (a Cross, Falzar's too, or the Souls' proxy; in BeastOver the
	 * Cybeast fights, not we) */
	if (form > 0 && form < BN6_FORM_BEAST) changed |= award(AC_CROSS);
	if (form >= BN6_FORM_BEAST && form < BN6_FORM_BEAST_OVER) changed |= award(AC_BEAST);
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
	case AC_STD: return meta_library_count(0);
	case AC_GUIDE: return battle_data_families_complete();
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
	if (id == AC_DARES) return achievement_filed(JOB_SOLO) + achievement_filed(JOB_EDGE);
	if (id == AC_TRADE) return achievement_filed(JOB_BRING);
	if (id == AC_VOW) return achievement_filed(JOB_VOW);
	if (id == AC_TOWN) return !!n[0] + !!n[1] + !!n[2];
	if (id >= AC_BOARD && id <= AC_LAB_JOBS) return n[id - AC_BOARD];
	return bits(EMBLEMS.jobs);
}

/* What the Navis' own records say of us (rivals.h) */
static int navis(int id) {
	if (id == AC_BASS) return rival(SUPER_BASS)->megaman_won > 0;
	int beaten = 0, repaid = 0;
	for (int k = 1; k < RIVAL_NAVIS; ++k) {
		const Rival *r = rival(k);
		beaten += r->megaman_won > 0;
		repaid |= r->navi_won > 0 && r->last == RIVAL_MEGAMAN_WON;
	}
	return id == AC_WHO ? beaten : repaid;
}

/* A family's own form is the one it came in */
static int den(int id) {
	int n = 0;
	if (id == AC_GAMES) return bits(profile.keepsakes);
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		const PartnerHistory *h = &profile.den[ai];
		switch (id) {
		case AC_PARTNER: n |= h->calls > 0; break;
		case AC_GROWN: n |= (h->forms & ~(1u << PET_V1)) != 0; break;
		case AC_FINISH: n |= h->guardians > 0; break;
		case AC_RARE: n |= (h->forms & (1u << PET_SP | 1u << PET_RARE2)) != 0; break;
		case AC_TUNES: n += profile.danced[ai - 1] > 0; break;
		default: n += partner_open(ai);
		}
	}
	return n;
}

void achievement_dive(void) { dive = eligible() && run.mode == RUN_ENDLESS ? run_reached() : 0; }

static int highest_threat(void) {
	int best = 0;
	for (int i = 0; i < 4; ++i) if (meta_form_best(i) > best) best = meta_form_best(i);
	return best;
}

static int reached(int id) {
	switch (id) {
	case AC_GUARD: return profile.bosses > 0 || profile.short_wins > 0;
	case AC_SHORT: return profile.short_wins > 0;
	case AC_DEEP:
	case AC_CYCLE:
	case AC_TWICE: return dive > profile.best_depth ? dive : profile.best_depth;
	case AC_SECRET: return profile.secret_clears > 0;
	case AC_THREE:
	case AC_SIX:
	case AC_TEN: return highest_threat();
	case AC_RELAY: return profile.realop_wins > 0;
	case AC_PROTOCOL: return profile.realop_best;
	case AC_DINNER: return (profile.mom & MOM_DINED) != 0;
	case AC_VARIETY: {
		int n = 0;
		for (int i = AC_STANDARD; i < AC_VARIETY; ++i) n += earned(i);
		return n;
	}
	default: return 0;
	}
}

static int target(int id) {
	if (id != AC_STD) return achievement_goals[id].target;
	int all = chip_pool_class_count(0);
	return all > 0 ? all : 1;
}

static int value(int id) {
	if (earned(id)) return target(id);
	if (id >= AC_FRIENDS) return friends->value(id);
	if ((id >= AC_SHELF && id <= AC_COLORS) || id == AC_GUIDE || id == AC_STD) return collected(id);
	if ((id >= AC_PAID && id <= AC_DOZEN) || id == AC_DARES) return paid(id);
	if (id == AC_PAYBACK || id == AC_WHO || id == AC_BASS) return navis(id);
	if (id >= AC_PARTNER && id <= AC_DEN) return den(id);
	return reached(id);
}

/* Historical facts are credited on load. A known collection remains a
 * collection even on a typed seed. Performance goals use live events or
 * established personal records only. Never infer a winning starting folder. */
void achievements_refresh(bool loading) {
	if (loading) dive = 0;
	if (achievements_available())
		for (int p = 0; p < achievement_pages(); ++p)
			for (int i = 0; i < achievement_rows(p); ++i) {
				int id = at(p, i);
				if (!earned(id) && value(id) >= target(id)) award(id);
			}
	if (loading) memset(pending, 0, sizeof pending);
}

void achievements_loaded(void) {
	if (friends) friends->load();
	achievements_refresh(true);
}

const char *achievement_grade(int grade) {
	return grade == EMBLEM_GIGA ? "GIGA" : grade == EMBLEM_MEGA ? "MEGA" : "STANDARD";
}

int achievement_pages(void) { return LOG_PAGES + (friends ? LOG_FRIEND_PAGES : 0); }
const char *achievement_page(int page) { return achievement_log[page].name; }
int achievement_rows(int page) { return achievement_log[page].count; }

int achievement_total(void) {
	int n = 0;
	for (int p = 0; p < achievement_pages(); ++p) n += achievement_rows(p);
	return n;
}

int achievement_page_count(int page, bool unread) {
	int n = 0;
	for (int i = 0; i < achievement_rows(page); ++i) n += unread ? fresh(at(page, i)) : earned(at(page, i));
	return n;
}

int achievement_count(bool unread) {
	int n = 0;
	for (int p = 0; p < achievement_pages(); ++p) n += achievement_page_count(p, unread);
	return n;
}

AchievementRow achievement_row(int page, int row) {
	int id = at(page, row), no = row + 1;
	for (int p = 0; p < page; ++p) no += achievement_rows(p);
	const AchievementGoal *g = &achievement_goals[id];
	return (AchievementRow){ g->name, g->goal, value(id), target(id), earned(id), fresh(id),
		EMBLEMS.pinned == (unsigned)id + 1 && !earned(id), id, g->grade, no };
}

void achievement_read(int page, int row) {
	int id = at(page, row);
	if (!fresh(id)) return;
	*word(id, true) |= bit(id);
	keep(id);
}

void achievement_pin(int page, int row) {
	int id = at(page, row);
	if (earned(id) || !achievements_available()) return;
	EMBLEMS.pinned = EMBLEMS.pinned == (unsigned)id + 1 ? 0 : (unsigned)id + 1;
	profile_save();
}

bool achievement_pinned(AchievementRow *row) {
	int id = (int)EMBLEMS.pinned - 1;
	if (!known(id) || earned(id) || !eligible()) return false;
	for (int p = 0; p < achievement_pages(); ++p)
		for (int i = 0; i < achievement_rows(p); ++i)
			if (at(p, i) == id) { *row = achievement_row(p, i); return true; }
	return false;
}

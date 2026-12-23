/* The Navi Log's goals: what earns each, where it is kept, and what its
 * pages hold. See docs/game/meta/achievements.md. */
#include "test_emblems.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "achievement_list.h"
#include "achievements.h"
#include "bn6.h"
#include "duel_record.h"
#include "emblem_text.h"
#include "jobs.h"
#include "meta.h"
#include "net.h"
#include "rivals.h"
#include "run.h"
#include "save.h"
#include "super_boss.h"
#include "xchips_partner.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* (save.c's, which these tests do not link: no duel fought) */
DuelRecord duel_record(void) { return (DuelRecord){ 0 }; }

/* A goal by its ID, wherever its page stands; its place kept */
static int page, line;
static AchievementRow emblem(int id) {
	for (page = 0; page < achievement_pages(); ++page)
		for (line = 0; line < achievement_rows(page); ++line)
			if (achievement_row(page, line).id == id) return achievement_row(page, line);
	return (AchievementRow){ .id = -1 };
}
static bool has(int id) { return emblem(id).earned; }

static void pin(int id) {
	emblem(id);
	achievement_pin(page, line);
}

static void empty(void) {
	memset(&profile, 0, sizeof profile);
	rivals_load();   /* (no saves in these tests: every record blank) */
	achievements_refresh(true);
}

/* What the log holds, whichever way it is ordered */
static void catalogue(int total, int standard, int mega, int giga) {
	int grades[4] = { 0 }, on[AC_IDS] = { 0 }, no = 0;
	for (int p = 0; p < achievement_pages(); ++p) {
		CHECK(achievement_rows(p) >= 1 && achievement_rows(p) <= 10, "%s has %d, two lines of five are the most", achievement_page(p), achievement_rows(p));
		for (int i = 0; i < achievement_rows(p); ++i) {
			AchievementRow r = achievement_row(p, i);
			++on[r.id];
			CHECK(r.no == ++no, "%s is number %d, not %d", r.name, no, r.no);
			CHECK(r.grade >= EMBLEM_STANDARD && r.grade <= EMBLEM_GIGA, "grade for %s", r.name);
			CHECK(r.name && r.goal && r.target > 0 && emblem_memory(r.id), "%d has a name, a goal and a memory", r.id);
			CHECK(!emblem_subject(r.id) == (r.id >= AC_FRIENDS), "%s shows a chip, a friend's a face", r.name);
			++grades[r.grade & 3];
		}
	}
	CHECK(achievement_total() == total && no == total, "%d Emblems, not %d", total, achievement_total());
	CHECK(grades[1] == standard && grades[2] == mega && grades[3] == giga, "%d Standard, %d Mega, %d Giga", grades[1], grades[2], grades[3]);
	for (int id = 0; id < AC_IDS; ++id) {
		bool ours = id < AC_COUNT || (id >= AC_FRIENDS && achievement_pages() > LOG_PAGES);
		CHECK(on[id] == ours, "%d stands on %d pages", id, on[id]);
		for (int other = 0; other < id; ++other)
			CHECK(!on[id] || !emblem_subject(id) || emblem_subject(id) != emblem_subject(other), "%d and %d show one chip", id, other);
	}
}

static void old_profiles(void) {
	Profile old = { .best_depth = 15, .short_wins = 1, .spins = 63, .realop_wins = 1, .realop_best = 3 };
	memset(&profile, 0, sizeof profile);
	memcpy(&profile, &old, 3568);
	rivals_load();
	achievements_refresh(true);
	CHECK(has(AC_DEEP) && !has(AC_CYCLE) && has(AC_SPINS), "old records credited");
	CHECK(has(AC_RELAY) && has(AC_PROTOCOL), "and by goals that came later");
	CHECK(!achievement_won_with(FOLDER_STANDARD) && !achievement_notice(&page, &line), "don't guess a starting folder or flood the map");
	/* (both sides of the first 64: a bit of one never reads as the other's) */
	empty();
	achievement_earn(AC_GUARD);
	achievement_earn(AC_DARK);
	achievement_earn(AC_STD);
	CHECK(achievement_count(false) == 3 && has(AC_GUARD) && has(AC_DARK) && has(AC_STD), "three goals, three bits");
	CHECK(profile.achievements_more.earned[0] == UINT32_C(1) << (AC_STD - 64) && !profile.achievements_more.earned[1], "the later ones at the profile's end");
	achievement_earn(AC_COUNT);
	CHECK(achievement_count(false) == 3 && !profile.achievements_more.earned[1], "no goal, no bit");
}

static void notices(void) {
	empty();
	AchievementRow r;
	pin(AC_S);
	CHECK(achievement_pinned(&r) && r.id == AC_S && emblem(AC_S).pinned, "pin a goal");
	profile.personal = 1;
	achievement_battle(&(AchievementBattle){ .lost = 1, .frames = 601, .rank = 11, .ground = 4 });
	CHECK(!achievement_pinned(&r) && achievement_count(true) == 1, "an S on another slot clears the pin");
	emblem(AC_S);
	achievement_read(page, line);
	achievement_battle(&(AchievementBattle){ .lost = 1, .frames = 601, .rank = 11, .ground = 4 });
	CHECK(!achievement_count(true) && achievement_count(false) == 1, "replay doesn't grant or announce twice");
	achievement_battle(&(AchievementBattle){ .lost = 0, .frames = 300, .rank = 10, .ground = 3 });
	CHECK(achievement_count(true) == 2, "one victory may meet several goals");
	int p, at;
	CHECK(achievement_notice(&p, &at) == 2 && achievement_row(p, at).id == AC_FLASH, "one notice, both emblems");
	CHECK(!achievement_notice(&p, &at) && achievement_count(true) == 2, "no repeat or automatic read");
	achievement_earn(AC_POT);
	CHECK(achievement_notice(&p, &at) == 1 && achievement_row(p, at).id == AC_POT, "skip older unread emblems");
	CHECK(achievement_page_count(p, true) == 1 && achievement_page_count(p, false) == 1 && !achievement_page_count(0, false), "and a page knows its own");
}

static void battles(void) {
	empty();
	achievement_battle(&(AchievementBattle){ .lost = -1, .frames = 601, .rank = 9, .ground = -1 });
	CHECK(!achievement_count(false), "no rush or known panels");
	achievement_battle(&(AchievementBattle){ .lost = -1, .frames = 600, .rank = 11, .ground = 3 });
	CHECK(has(AC_SURGE) && has(AC_GRIDLOCK) && !has(AC_SYNC), "both feats in one fight");
	achievement_battle(&(AchievementBattle){ .lost = 9, .frames = 900, .rank = 5, .ground = 9, .synchro = true });
	CHECK(has(AC_SYNC), "his mood as the last foe goes");

	achievement_guardian(100, 100, 900, BN6_FORM_BEAST_OVER);
	CHECK(has(AC_SPRINT) && has(AC_FULL) && !has(AC_THREAD), "full HP and fifteen seconds together");
	CHECK(!has(AC_CROSS) && !has(AC_BEAST), "in BeastOver the Cybeast wins");
	achievement_guardian(10, 100, 0, 1);
	CHECK(has(AC_THREAD) && has(AC_CROSS) && !has(AC_BEAST), "ten percent is enough, in a Cross");
	achievement_guardian(50, 100, 0, BN6_FORM_BEAST);
	CHECK(has(AC_BEAST), "and in Beast Out");
}

static void requests(void) {
	empty();
	achievement_paid(JOB_BRING);
	achievement_paid(JOB_BRING);
	achievements_refresh(false);
	CHECK(emblem(AC_DOZEN).value == 1 && has(AC_TRADE), "distinct jobs, not number of payments");
	for (int k = 1; k < JOB_KINDS; ++k) achievement_paid(k);
	achievements_refresh(false);
	for (int id = AC_PAID; id <= AC_DOZEN; ++id) CHECK(has(id), "request emblem %d", id);
	CHECK(has(AC_DARES), "both dares filed");
}

static void folders(void) {
	empty();
	achievement_win(FOLDER_STANDARD, 0, 0);
	achievement_win(FOLDER_STANDARD, 0, 0);
	achievement_win(FOLDER_BLADE, 0, 0);
	achievement_win(FOLDER_EMBER, 0, 0);
	achievement_win(FOLDER_TIDE, 0, 0);
	CHECK(emblem(AC_VARIETY).value == 4, "four different folders");
	achievement_win(FOLDER_BREAKER, 0, 0);
	achievements_refresh(false);
	CHECK(achievement_won_with(FOLDER_BREAKER) && has(AC_VARIETY), "five folders, including late starts");
	achievement_win(FOLDER_BLADE, 1, 6);
	achievement_win(FOLDER_STANDARD, 1, 5);
	CHECK(!has(AC_CLOCK) && !has(AC_STOCK), "combine conditions within one win");
	achievement_win(FOLDER_STANDARD, 2, 6);
	CHECK(has(AC_CLOCK) && has(AC_STOCK), "two trips and Standard at threat six");
	profile.best_depth = 39;
	achievements_refresh(true);
	CHECK(has(AC_TWICE), "two complete cycles on record");
}

static void advances(void) {
	Run saved_run = run;
	run.depth = 4;
	run.home_depth = 0;
	run.side_kind = LAYER_NORMAL;
	jobs_dev(&run.job, 1, 4, false, JOB_LINK, 0);
	meta_chip_used(320, false);
	CHECK(!has(AC_ADVANCE) && !run.job.got, "a practice Advance counts for neither goal");
	run.home_depth = 4;
	meta_chip_used(257, true);
	CHECK(!run.job.got, "a trip back cannot advance Link Test");
	run.home_depth = 0;
	meta_chip_used(320, true);
	CHECK(has(AC_ADVANCE) && run.job.state == JOB_DONE, "one live Advance meets both goals");
	run = saved_run;
}

static void navis(void) {
	empty();
	rival_result(3, RIVAL_NAVI_WON, NULL, 1);
	achievements_refresh(false);
	CHECK(!has(AC_PAYBACK), "a loss is no payback yet");
	rival_result(3, RIVAL_MEGAMAN_WON, NULL, 1);
	achievements_refresh(false);
	CHECK(has(AC_PAYBACK) && emblem(AC_WHO).value == 1, "beaten the next time");
	for (int k = 4; k < 14; ++k) rival_result(k, RIVAL_MEGAMAN_WON, NULL, 1);
	achievements_refresh(false);
	CHECK(emblem(AC_WHO).value == 11 && !has(AC_WHO), "eleven Navis");
	rival_result(SUPER_BASS, RIVAL_MEGAMAN_WON, NULL, 1);
	achievements_refresh(false);
	CHECK(has(AC_WHO) && has(AC_BASS), "Bass the twelfth");
	rivals_load();
}

static void den(void) {
	empty();
	int families = 0;
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) families += partner_family(ai);
	CHECK(emblem(AC_DEN).target == families, "%d families to bring home, not %d", families, emblem(AC_DEN).target);
	profile.btlr_card = BTLR_CARD_HELD;
	profile.btlr_data = 1u << 1 | 1u << 23;
	profile.den[23].forms = 1u << PET_V1;
	achievements_refresh(false);
	CHECK(emblem(AC_DEN).value == 2 && !has(AC_GROWN) && !has(AC_PARTNER), "two at home, as they came");
	profile.den[23] = (PartnerHistory){ .calls = 1, .guardians = 1, .forms = 1u << PET_V1 | 1u << PET_SP };
	for (int k = 0; k < 5; ++k) profile.danced[k] = 1;
	profile.danced[PARTNER_FAMILIES - 1] = 1;
	profile.keepsakes = 0x7F;
	achievements_refresh(false);
	CHECK(has(AC_PARTNER) && has(AC_FINISH) && has(AC_GROWN) && has(AC_RARE) && has(AC_TUNES), "one partner's whole life");
	CHECK(emblem(AC_GAMES).value == 7 && !has(AC_GAMES), "seven of the eight games");
	profile.keepsakes = 0xFF;
	profile.btlr_data = 0x3FFFFFFE;
	achievements_refresh(false);
	CHECK(has(AC_GAMES) && has(AC_TEN_HOME) && has(AC_DEN), "everybody home");
}

/* The friends' store, as src/world/friends.c hands it over */
static uint32_t theirs, theirs_seen;
static int saves, loads, together;
static int friends_value(int id) { return id == AC_FIVE ? together : 0; }
static void friends_kept(void) { ++saves; }
static void friends_read(void) { ++loads; theirs = theirs_seen = 0; }

static void friends(void) {
	static const FriendEmblems store = { &theirs, &theirs_seen, friends_value, friends_kept, friends_read };
	empty();
	achievement_earn(AC_DUCKS);
	CHECK(!theirs && !achievement_count(false), "no friends' goal before their file is read");
	achievement_friends(&store);
	catalogue(98, 32, 55, 11);
	achievement_earn(AC_DUCKS);
	achievement_earn(AC_TWELVE);
	CHECK(theirs == (1u | UINT32_C(1) << (AC_TWELVE - AC_FRIENDS)) && saves == 2 && achievement_count(true) == 2, "two of theirs, kept by them");
	Achievements none = { 0 };
	AchievementsMore more = { 0 };
	CHECK(!memcmp(&none, &profile.achievements, sizeof none) && !memcmp(&more, &profile.achievements_more, sizeof more), "and nothing of it in the profile");
	emblem(AC_TWELVE);
	achievement_read(page, line);
	CHECK(achievement_count(true) == 1 && saves == 3, "read in their file too");
	pin(AC_FIVE);
	together = 4;
	achievements_refresh(false);
	AchievementRow r;
	CHECK(achievement_pinned(&r) && r.value == 4 && r.target == 5, "four friends' chairs");
	achievement_friends(NULL);
	CHECK(!achievement_pinned(&r) && !achievement_count(false), "without them, theirs out of sight");
	catalogue(82, 26, 46, 10);
	achievement_friends(&store);
	together = 5;
	achievements_refresh(false);
	CHECK(has(AC_FIVE) && has(AC_DUCKS) && !achievement_pinned(&r), "and back again with them, the fifth earned");
	together = 0;
	achievements_loaded();
	CHECK(loads == 1 && !achievement_count(false) && !achievement_count(true), "a backup put back: their file read again with the profile");
	achievement_friends(NULL);
}

static void others_runs(bool *weekly) {
	empty();
	*weekly = true;
	rival_result(3, RIVAL_NAVI_WON, NULL, 1);
	rival_result(3, RIVAL_MEGAMAN_WON, NULL, 1);
	achievement_earn(AC_CUP);
	achievements_refresh(true);
	*weekly = false;
	profile.seeded_on = 1;
	profile.seeded_run = run.seed;
	achievement_earn(AC_CUP);
	CHECK(!achievement_count(false), "weekly and typed runs do not claim a personal win");
	rivals_load();
}

int test_emblems(bool *weekly) {
	Profile keep = profile;
	catalogue(82, 26, 46, 10);
	old_profiles();
	notices();
	battles();
	requests();
	folders();
	advances();
	navis();
	den();
	friends();
	others_runs(weekly);
	profile = keep;
	rivals_load();
	achievements_refresh(true);
	return failures;
}

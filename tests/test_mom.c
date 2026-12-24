/* test_mom.h. */
#include "test_mom.h"

#include <stdio.h>
#include <string.h>

#include "guardians.h"
#include "mom_words.h"
#include "town.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* All that is on her mind, and how much that is */
static int minds(void (*talk)(const char *what, const char *s), const MomKnows *m) {
	int n = 0;
	for (const char *said; (said = mom_mind(m, n)); ++n) talk("on Mom's mind", said);
	return n;
}

int test_mom(void (*talk)(const char *what, const char *s)) {
	for (int bits = 0; bits < 4 * 8; ++bits) {
		MomKnows m = { .hour = bits / 8, .runs = bits % 4, .december = bits & 4 };
		for (int at = 0; at < MOM_CHORES; ++at)
			for (int nth = 0; nth < 2; ++nth) talk("what Mom is at", mom_chore_words(&m, (MomChore)at, nth));
		talk("dinner", mom_dinner_words(&m, m.runs == 0));
	}
	for (int id = 1; id <= GUARDIAN_OLDER_LAST; ++id)
		for (int k = 0; k < 8; ++k) {
			MomKnows m = { .hour = MOM_AFTERNOON, .runs = k % 4, .guardian = guardian(id)->name, .beaten = 1 + k / 4, .seen = true };
			CHECK(minds(talk, &m) == 2 && strstr(mom_mind(&m, 1), (m.runs + m.beaten) % 2 ? "plant" : "letter"),
				"a guardian down, and one small thing on her mind: her plant, or a letter");
		}
	MomKnows night = { .hour = MOM_NIGHT, .runs = 2 };
	CHECK(!minds(talk, &night), "nothing on her mind the night he is home");
	/* (the story's words before any other, and none of them at the table) */
	static const struct { int call; const char *word; } story[] = {
		{ TOWN_CALL_MORNING, "street" }, { TOWN_CALL_HOME, "Then why" }, { TOWN_CALL_DEEPER, "breakfast" }, { TOWN_CALL_FED, "made breakfast" } };
	for (size_t i = 0; i < sizeof story / sizeof *story; ++i) {
		MomKnows m = { .hour = MOM_MORNING, .call = story[i].call };
		int n = minds(talk, &m);
		const char *first = mom_mind(&m, 0);
		CHECK(n == 4 && first && strstr(first, story[i].word), "call %d: %d things on her mind, first \"%s\"", story[i].call, n, first ? first : "");
	}
	/* (what copies everything, then who rang her: one of them a visit) */
	MomKnows copies = { .hour = MOM_AFTERNOON, .runs = 2, .copies = true, .rang = true }, rang = { .hour = MOM_AFTERNOON, .runs = 2, .rang = true };
	CHECK(minds(talk, &copies) == 4 && mom_mind(&copies, 0) == mom_copies, "all it copied seen: Lan asks her what does that, before anything else");
	CHECK(minds(talk, &rang) == 4 && mom_mind(&rang, 0) == mom_rang, "it rang her, too, and she says so");
	/* (and the house it drew: no other letter goes to that one after it) */
	MomKnows letter = { .hour = MOM_AFTERNOON, .runs = 2, .letter = true, .moved = true }, moved = { .hour = MOM_AFTERNOON, .runs = 2, .moved = true };
	CHECK(minds(talk, &letter) == 4 && mom_mind(&letter, 0) == mom_letter, "a letter came to the right house, and she says so");
	CHECK(minds(talk, &moved) == 3 && strstr(mom_mind(&moved, 2), "plant"), "his letters still go to the old house");
	MomKnows quiet = { .hour = MOM_MORNING, .runs = 2, .mailed = true };
	CHECK(minds(talk, &quiet) == 3 && strstr(mom_mind(&quiet, 1), "front row"), "no call: the last dive, then the video nobody watched");
	for (int nth = 0; nth < 2; ++nth) {
		talk("Mom on her way", mom_walking_words(nth));
		talk("Mom, late", mom_late_words(nth));
		talk("Dad at the table", mom_husband_words(nth));
		talk("Dad by the stove", mom_breakfast_words(nth));
	}
	/* (a plate for each of them, one a dinner, in the order they came home) */
	MomKnows plates = { .hour = MOM_NIGHT, .runs = 2, .five = true, .six = true };
	talk("five plates", mom_dinner_words(&plates, false));
	CHECK(strstr(mom_dinner_words(&plates, false), "Five plates"), "the sixth plate is there before the fifth");
	plates.five = false;
	talk("six plates", mom_dinner_words(&plates, false));
	CHECK(strstr(mom_dinner_words(&plates, false), "SIX plates") && strstr(mom_dinner_words(&plates, false), "For Unknown"), "the sixth plate is somebody else's");
	static const char *const unasked[] = { mom_calls, mom_keynote, mom_dinner_calls, mom_running, mom_fridge, mom_pan, mom_recording };
	for (size_t i = 0; i < sizeof unasked / sizeof *unasked; ++i) talk("Mom, unasked", unasked[i]);
	return failures;
}

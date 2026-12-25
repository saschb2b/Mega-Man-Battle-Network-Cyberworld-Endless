/* test_dream.h. */
#include "test_dream.h"

#include <stdio.h>
#include <string.h>

#include "camp.h"
#include "camp_dreamt.h"
#include "camp_stage.h"
#include "camp_words.h"
#include "director_home.h"
#include "dream_land.h"
#include "dream_words.h"
#include "save.h"
#include "story.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- the camp's part, as its words ask for it ---- */

static struct { int last; bool told_by; } S;
bool camp_dreamt(void) { return false; }
bool camp_knew(int scene) { return camp_story_told(scene); }
bool camp_never_fell(void) { return !profile.runs; }
int camp_stands_on(void) { return story_stands_on(); }
int dream_land_last(void) { return S.last; }
bool camp_story_told_by(void) { return S.told_by; }

/* Whether somebody says `words` in that scene */
static bool said_in(int scene, const char *words, size_t len) {
	for (const CampBeat *b = camp_beats(scene); b->op != CB_END; ++b) {
		const char *line = b->op == CB_SAY ? camp_line(b->a) : NULL;
		for (; line && *line; ++line) if (!strncmp(line, words, len)) return true;
	}
	return false;
}

/* What he mumbles: his own box, a "..." of his before it or not, then MegaMan's */
static void mumbles(int scene) {
	enum { DOTS = 3 };
	const char *s = dream_mumble(scene), *his = s + 3, *end = strchr(s, '|');
	CHECK(!strncmp(s, "@Z ", 3) && end && !strncmp(end, "|@M ", 4) && !strchr(end + 1, '|'), "scene %d: he mumbles, and MegaMan has an answer: \"%s\"", scene, s);
	if (!end) return;
	if (!strncmp(his, "...", DOTS)) his += DOTS;
	CHECK(said_in(scene, his, (size_t)(end - his)), "scene %d: nobody has said \"%.*s\" in it", scene, (int)(end - his), his);
}

int test_dream(void (*talk)(const char *what, const char *s)) {
	enum { TITLE = 21 };   /* (the letters between the two arrows) */
	for (int scene = 1; scene < CAMP_SCENES; ++scene) {
		const CampBeat *b = camp_beats(scene);
		CHECK(b && b->op == CB_ROOM, "scene %d begins at the lab", scene);
		const char *title = dream_title(scene);
		CHECK(title[0] && strlen(title) <= TITLE, "scene %d: \"%s\" is no name, or runs over its arrows", scene, title);
		for (int other = 1; other < scene; ++other) CHECK(strcmp(title, dream_title(other)), "scenes %d and %d have one name, \"%s\"", other, scene, title);
		mumbles(scene);
		talk("what Lan mumbles", dream_mumble(scene));
		S.last = scene;
		CHECK(camp_line(SAY_MUMBLES) == dream_mumble(scene), "he mumbles of another dream than his last");
	}
	S.last = CAMP_NONE;
	CHECK(strstr(camp_line(SAY_MUMBLES), "Mettaurs"), "he has dreamt of nothing, and still counts: \"%s\"", camp_line(SAY_MUMBLES));
	talk("what Lan mumbles", camp_line(SAY_MUMBLES));
	/* (who tells him all that: once it has a name, and only of a dream) */
	for (int k = 0; k < 4; ++k) {
		S.last = k & 1 ? CAMP_OPENING : CAMP_NONE;
		S.told_by = k & 2;
		CHECK((camp_line(SAY_TOLD_BY) != NULL) == (k == 3), "a dream %d, still to be said %d: who called", k & 1, k >> 1);
	}
	talk("who tells him", dream_told_by);
	for (int hour = HOME_MORNING; hour <= HOME_NIGHT; ++hour) {
		char asked[160];
		CHECK(strstr(bed_words(hour), camp_line(SAY_FIVE_MINUTES) + 4), "he wants something else than his dad does: \"%s\"", bed_words(hour));
		talk("at his bed", bed_words(hour));
		snprintf(asked, sizeof asked, "@M %s", bed_question);
		talk("at his bed", asked);
	}
	talk("at his bed", bed_just_up);
	for (int scene = CAMP_NAP; scene <= CAMP_DREAMS; ++scene) CHECK(camp_beats(scene) != NULL, "scene %d has beats", scene);
	return failures;
}

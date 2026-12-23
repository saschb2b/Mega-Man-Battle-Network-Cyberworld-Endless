/* The story told at the base camp (camp.h; docs/game/base-camp.md): which
 * scene is due, what the profile keeps of it, and the ways in from a run's
 * start, its homecomings, its loss and its win. A scene is told once a
 * profile, in the runs the title begins or continues (emu_story): never in
 * a dive of the week's, nor a typed seed's, which anyone may be racing. */
#include "camp.h"

#include "camp_stage.h"
#include "director.h"
#include "director_home.h"
#include "friends.h"
#include "game.h"
#include "meta.h"
#include "run.h"
#include "save.h"
#include "town.h"

#define AS_FROM_TITLE 99    /* --dev story=99: a headless run as the title's (tests/scenarios/) */
#define DEEPER_HEARD  1u    /* profile.story's first bit, no scene's: Dad's call before the endless net */
#define TRUSTED       3     /* friendship.close: he waits for Lan in town, his own job next (friends.h) */
#define DEEP_MOVES    10    /* the endless net's layer from which the second signal is seen moving */
enum { PROMISED = 29, ASKED };     /* ... and its last two, no scenes' either: what Lan promised the other MegaMan, and MegaMan asked about it */
enum { EVENING = 2, NIGHT = 3 };   /* home_hour's; the last, before a Nest, has him home for dinner (mom.h) */

static bool core_due;       /* a deletion's scene waits for the core booted again */
static struct { uint32_t seed; int depth; } visit;   /* the homecoming the last scene was told at: one a visit */

/* --dev story=N, one scene as the run begins, the profile left as it is */
static bool rehearsed(void) { return director_dev_story && director_dev_story != AS_FROM_TITLE; }
static bool on(void) { return (emu_story || director_dev_story == AS_FROM_TITLE) && !save_slot_weekly() && !profile_run_seeded(); }
static bool told(int scene) { return (profile.story | (uint32_t)director_dev_told) >> scene & 1; }
/* Whoever has been past the endless net's first Nest has met the other
 * MegaMan there (docs/game/progression/structure.md, The last command). To
 * them the story up to him is told where it is at home, in a short net, and
 * from its ending on as to anyone. */
static bool met_him(void) { return profile.best_depth > CYCLE_LAYERS || run.depth > CYCLE_LAYERS; }
static bool its_place(void) { return told(CAMP_ENDING) || run.mode == RUN_SHORT || !met_him(); }

/* ---- what the scenes leave (camp_stage.h) ---- */

void camp_scene_begun(int scene) {
	/* (a profile that has dived already looks back on the night it began, one
	 * that knows what comes after it on the night it did not end) */
	camp.past = scene == CAMP_OPENING ? profile.seen_intro : scene == CAMP_ENDING && (told(CAMP_ENDING) || met_him());
	if (rehearsed()) return;
	profile.story_now = (uint8_t)scene;
	profile_save();
}

void camp_scene_told(int scene, int count) {
	if (rehearsed()) return;
	profile.story |= 1u << scene;
	profile.story_now = CAMP_NONE;
	/* (Dad's first call is the scene's; and Lan's mother has had his of the evening) */
	if (scene == CAMP_OPENING) profile.seen_intro = true;
	if (scene == CAMP_LATE) town_call = TOWN_CALL_HOME;
	if (count > profile.story_count) profile.story_count = (uint8_t)count;
	profile_save();
}

int camp_count_before(void) { return rehearsed() ? 0 : profile.story_count; }

/* (a deletion hands it what MegaMan had on him: always more than the last
 * scene left, never as much as the next one finds) */
int camp_count_fallen(void) { return told(CAMP_LAST_NIGHT) ? 98 : told(CAMP_LATE) ? 78 : told(CAMP_FIRST_HOME) ? 31 : 4; }

/* ---- a run's start ---- */

bool camp_story_start(void) {
	if (rehearsed()) return camp_begin(director_dev_story, CAMP_TO_ROOM, CAMP_AT_ONCE);
	if (!on()) return false;
	/* (an ending quit halfway: the run it ended is over and kept, so it is
	 * told here, before the next) */
	if (profile.story_now == CAMP_ENDING && !told(CAMP_ENDING)) return camp_begin(CAMP_ENDING, CAMP_TO_ROOM, CAMP_AT_ONCE);
	return !told(CAMP_OPENING) && camp_begin(CAMP_OPENING, CAMP_TO_ROOM, CAMP_AT_ONCE);
}

int camp_story_call(void) {
	if (!on()) return TOWN_CALL_NONE;
	/* (asked before the opening begins, and whoever has dived already only
	 * looks back on that night) */
	if (!told(CAMP_OPENING)) return profile.seen_intro ? TOWN_CALL_NONE : TOWN_CALL_MORNING;
	return told(CAMP_ENDING) && !(profile.story & DEEPER_HEARD) && run.mode == RUN_ENDLESS ? TOWN_CALL_DEEPER : TOWN_CALL_NONE;
}

void camp_story_called(int call) {
	if (call != TOWN_CALL_DEEPER) return;
	profile.story |= DEEPER_HEARD;
	profile_save();
}

/* ---- the promise ---- */

void camp_story_promised(void) {
	if (told(PROMISED)) return;
	profile.story |= 1u << PROMISED;
	profile_save();
}

bool camp_story_asks(void) { return told(PROMISED) && !told(ASKED); }

void camp_story_asked(void) {
	profile.story |= 1u << ASKED;
	profile_save();
}

/* ---- home ---- */

static int friend_due(void) {
	if (!friends_enabled()) return CAMP_NONE;
	for (int who = 0; who < FRIEND_COUNT; ++who)
		if (friendship.close[who] == TRUSTED && !told(CAMP_FOR_FRIEND + who)) return CAMP_FOR_FRIEND + who;
	return CAMP_NONE;
}

/* The next scene of the story this homecoming has the hour for. The
 * evening's is left out once the last night has been told. */
static int story_due(void) {
	int hour = home_hour();
	if (!its_place()) return CAMP_NONE;
	if (!told(CAMP_ENDING)) {
		if (!told(CAMP_FIRST_HOME)) return CAMP_FIRST_HOME;
		if (hour == EVENING && !told(CAMP_LATE) && !told(CAMP_LAST_NIGHT)) return CAMP_LATE;
		return hour == NIGHT && !told(CAMP_LAST_NIGHT) ? CAMP_LAST_NIGHT : CAMP_NONE;
	}
	if (run.mode != RUN_ENDLESS || run.depth > CYCLE_LAYERS) return CAMP_NONE;
	if (!told(CAMP_TWO_SIGNALS)) return CAMP_TWO_SIGNALS;
	if (run.depth >= DEEP_MOVES && !told(CAMP_ONE_MOVES)) return CAMP_ONE_MOVES;
	return hour == NIGHT && !told(CAMP_CALLING) ? CAMP_CALLING : CAMP_NONE;
}

bool camp_story_home(void) {
	if (!on() || !told(CAMP_OPENING) || (visit.seed == run.seed && visit.depth == run.depth)) return false;
	int scene = story_due();
	if (!scene) scene = friend_due();
	/* (on the night he is home for dinner, only what ends with him on his way there) */
	if (home_hour() == NIGHT && scene != CAMP_LAST_NIGHT && scene != CAMP_CALLING) scene = CAMP_NONE;
	if (!scene || !camp_begin(scene, CAMP_BACK, CAMP_FADE)) return false;
	visit.seed = run.seed;
	visit.depth = run.depth;
	return true;
}

/* ---- the run's end ---- */

bool camp_story_fell(void) {
	core_due = on() && told(CAMP_OPENING) && !told(CAMP_ENDING) && !told(CAMP_FELL) && its_place();
	return core_due;
}
bool director_camp_boots(void) { return core_due; }
void director_camp_booted(void) {
	core_due = false;
	if (!camp_begin(CAMP_FELL, CAMP_TO_TITLE, CAMP_AT_ONCE)) scene_set(&scene_title);
}

/* Every short net won ends there, the first time as it happens and then
 * looked back on (START leaves it for the run's card). A run begun before
 * the opening was told goes on without: the ending would be the first its
 * player sees of the camp. */
bool camp_story_ends(void) { return on() && run.mode == RUN_SHORT && told(CAMP_OPENING); }

bool camp_story_won(void) {
	if (!camp_story_ends() || !camp_begin(CAMP_ENDING, CAMP_TO_TITLE, CAMP_BY_EXIT)) return false;
	/* (what it opened is what the scene tells, and the next setup starts on it) */
	meta_endless_unsaid();
	if (profile.setup_new & SETUP_NEW_NET) profile.last_net = RUN_ENDLESS;
	profile_save();
	return true;
}

/* ---- for a headless run's state ---- */

void camp_describe(FILE *f) {
	static const char *const places[] = { [AT_LAB] = "lab", [AT_NEST] = "nest", [AT_DARK] = "dark", [AT_HOME] = "home" };
	static const char *const shots[] = { [SHOT_NONE] = "none", [SHOT_AIMS] = "aims", [SHOT_FIRES] = "fires", [SHOT_FALLS] = "falls" };
	fprintf(f, "storytold %x\nstorynow %d\nstorycount %d\nstorycall %d\ncampmorning %d\ncamp %d\n", (unsigned)profile.story, profile.story_now, profile.story_count,
		town_call, camp.morning, camp.scene);
	if (camp_playing()) fprintf(f, "campbeat %d\ncampplace %s\ncampcount %d\ncampline %d\ncampblack %d\ncampback %s\ncampcard %s\ncampshot %s\n", camp.beat, places[camp.place], camp.count,
		camp.chat ? camp.line : -1, camp.black, camp.past ? "yes" : "no", !camp.result ? "none" : camp.runs_on ? "runs-on" : "up", shots[camp.shot]);
}

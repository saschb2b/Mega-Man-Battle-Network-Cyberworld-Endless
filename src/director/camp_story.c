/* The story told at the base camp (camp.h; docs/game/base-camp.md): which
 * scene is due, what the profile keeps of it, and the ways in from a run's
 * start, its homecomings, its loss and its win. A scene is told once a
 * profile, in the runs the title begins or continues (emu_story): never in
 * a dive of the week's, nor a typed seed's, which anyone may be racing. */
#include "camp.h"

#include "camp_drawing.h"
#include "camp_room.h"
#include "camp_screens.h"
#include "camp_stage.h"
#include "director.h"
#include "director_echo.h"
#include "director_home.h"
#include "duty.h"
#include "flags.h"
#include "friends.h"
#include "game.h"
#include "layer_objs.h"
#include "low_note.h"
#include "meta.h"
#include "other_mega.h"
#include "run.h"
#include "save.h"
#include "town.h"

#define AS_FROM_TITLE 99    /* --dev story=99: a headless run as the title's (tests/scenarios/) */
#define DEEPER_HEARD  1u    /* profile.story's first bit, no scene's: Dad's call before the endless net */
#define TRUSTED       3     /* friendship.close: he waits for Lan in town, his own job next (friends.h) */
#define DEEP_MOVES    10    /* the endless net's layer from which the second signal is seen moving */
#define FIRST_ACT     3     /* the layers before the first way home */
enum { VOICE = 27, CALLED, PROMISED, ASKED };   /* ... and its last four, no scenes' either: a call heard that was not the other MegaMan's, Dad told Lan who calls from where he lost, what Lan promised that MegaMan, and MegaMan asked about it */

static int fell;            /* a deletion's scene, waiting for the core booted again */
static struct { uint32_t seed; int depth; } visit;   /* the homecoming the last scene was told at: one a visit */

/* --dev story=N, one scene as the run begins, the profile left as it is */
static bool rehearsed(void) { return director_dev_story && director_dev_story != AS_FROM_TITLE; }
static bool on(void) { return (emu_story || director_dev_story == AS_FROM_TITLE) && !save_slot_weekly() && !profile_run_seeded(); }
static bool told(int scene) { return story_told(scene); }
bool camp_story_on(void) { return on(); }
bool camp_story_told(int scene) { return told(scene); }
/* Whoever has been past the endless net's first Nest has met the other
 * MegaMan there (docs/game/progression/structure.md, The last command). To
 * them the story up to him is told where it is at home, in a short net, and
 * from its ending on as to anyone. */
static bool met_him(void) { return profile.best_depth > CYCLE_LAYERS || run.depth > CYCLE_LAYERS; }
static bool its_place(void) { return told(CAMP_ENDING) || run.mode == RUN_SHORT || !met_him(); }
static bool knows_him(void) { return told(CAMP_ENDING) || met_him(); }

/* ---- what the scenes leave (camp_stage.h) ---- */

void camp_scene_begun(int scene) {
	/* (at home that flag is AsterLand's: aster_land.c sets it anew) */
	flag_clear(LAYER_VOICE_FACE_FLAG);
	/* (a profile that has dived already looks back on the night it began, one
	 * that knows what comes after it on the night it did not end) */
	camp.past = scene == CAMP_OPENING ? profile.seen_intro : scene == CAMP_ENDING && (told(CAMP_ENDING) || met_him());
	if (rehearsed()) return;
	profile.story_now = (uint8_t)scene;
	profile_save();
}

static bool clean(int scene) {
	bool friends = scene >= CAMP_FOR_FRIEND && scene < CAMP_FOR_FRIEND + FRIEND_COUNT;
	return friends && told(CAMP_DUST) && story_noted(NOTE_US) && !story_noted(NOTE_SLEEVE);
}
bool camp_story_clean(void) { return clean(camp.scene); }

void camp_scene_told(int scene, int count) {
	if (rehearsed()) return;
	if (clean(scene)) profile.story_more |= 1u << NOTE_SLEEVE;
	profile.story |= 1u << scene;
	profile.story_now = CAMP_NONE;
	/* (Dad's first call is the scene's; and Lan's mother has had his of the evening) */
	if (scene == CAMP_OPENING) profile.seen_intro = true;
	if (scene == CAMP_LATE) {
		town_call = TOWN_CALL_HOME;
		profile.story |= 1u << CAMP_WINDOW;
	}
	if (scene >= CAMP_TYPED) profile.story_dive = run.seed;
	if (count > profile.story_count) profile.story_count = (uint8_t)count;
	profile_save();
}

int camp_count_before(void) { return rehearsed() ? 0 : profile.story_count; }

/* (a deletion hands it what MegaMan had on him: always more than the last
 * scene left, never as much as the next one finds) */
int camp_count_fallen(void) { return told(CAMP_LAST_NIGHT) ? 98 : told(CAMP_LATE) ? 78 : told(CAMP_FIRST_HOME) ? 31 : 4; }

/* ---- what else has been ---- */

bool camp_story_noted(int note) { return story_noted(note); }

void camp_story_note(int note) {
	if (!on() || camp_story_noted(note)) return;
	profile.story_more |= 1u << note;
	profile_save();
}

void camp_story_left(void) {
	/* (a friend's thanks in its place sends Mr.Prog off, his gift not taken) */
	if (duty_gift_gone() && duty_gift_row() < 0) camp_story_note(NOTE_GIFT);
	if (flag_get(LAYER_HEAL_TOLD_FLAG)) camp_story_note(NOTE_PATCHED);
}

/* ---- a run's start ---- */

/* Its steps come one a dive: whether this one has had none so far */
static bool no_step_yet(void) { return profile.story_dive != run.seed; }

/* The breakfast he promised them that night, on the dive after they have
 * seen what the raised hand was */
static bool feeds(void) { return camp_story_noted(NOTE_WAVED) && !told(CAMP_BREAKFAST); }

bool camp_story_start(void) {
	if (rehearsed()) return camp_begin(director_dev_story, CAMP_TO_ROOM, CAMP_AT_ONCE);
	if (!on()) return false;
	/* (an ending quit halfway: the run it ended is over and kept, so it is
	 * told here, before the next) */
	if (profile.story_now == CAMP_ENDING && !told(CAMP_ENDING)) return camp_begin(CAMP_ENDING, CAMP_TO_ROOM, CAMP_AT_ONCE);
	if (!told(CAMP_OPENING)) return camp_begin(CAMP_OPENING, CAMP_TO_ROOM, CAMP_AT_ONCE);
	int scene = !no_step_yet() ? CAMP_NONE : told(CAMP_RISES) && !told(CAMP_STOPPED) ? CAMP_STOPPED : feeds() ? CAMP_BREAKFAST : CAMP_NONE;
	return scene && camp_begin(scene, CAMP_TO_ROOM, CAMP_AT_ONCE);
}

/* (what plays elsewhere leads elsewhere, and all of it is gone with the title: director_camp_shut) */
bool camp_story_opened(void) { return camp.beat && camp.then == CAMP_TO_ROOM; }

/* Whether whoever waits down there has come up again since the last dive:
 * not on the one that began with it standing there */
static bool comes_closer(void) {
	return told(CAMP_STOPPED) && !camp_story_noted(NOTE_MET) && no_step_yet() && story_stands_on() > FIRST_ACT && story_closer() < STORY_ACTS_CLOSER;
}

/* Once it has drawn that night: what they make of it, the breakfast, and
 * the other MegaMan's two calls about it, one of them a dive */
static int after_it_drew(void) {
	if (!told(CAMP_DREW) || !no_step_yet()) return TOWN_CALL_NONE;
	if (!camp_story_noted(NOTE_WAVED)) return TOWN_CALL_WAVED;
	if (feeds()) return TOWN_CALL_FED;
	return !camp_story_noted(NOTE_GOING) ? TOWN_CALL_GOING : !camp_story_noted(NOTE_BED) ? TOWN_CALL_BED : TOWN_CALL_NONE;
}

int camp_story_call(void) {
	if (rehearsed() && director_dev_story == CAMP_BREAKFAST) return TOWN_CALL_FED;
	if (!on()) return TOWN_CALL_NONE;
	/* (asked before the opening begins, and whoever has dived already only
	 * looks back on that night) */
	if (!told(CAMP_OPENING)) return profile.seen_intro ? TOWN_CALL_NONE : TOWN_CALL_MORNING;
	if (told(VOICE) && told(CAMP_ALBUM) && !camp_story_noted(NOTE_SAID_SO)) return TOWN_CALL_SCARED;
	if (comes_closer()) {
		story_comes_closer();
		profile.story_dive = run.seed;
		profile_save();
		return TOWN_CALL_CLOSER;
	}
	int of_it = after_it_drew();
	if (of_it) return of_it;
	if (run.mode != RUN_ENDLESS) return TOWN_CALL_NONE;
	/* (whoever has heard him wait down there knows whose voice it is) */
	if (told(CAMP_ENDING) && !told(CAMP_CALLING) && !other_home() && !(profile.story & DEEPER_HEARD)) return TOWN_CALL_DEEPER;
	return !other_waits() ? TOWN_CALL_NONE : told(CALLED) ? TOWN_CALL_WAITS : TOWN_CALL_SOMEONE;
}

bool camp_story_more_to_say(void) { return run_beast_start() && !(profile.beast & BEAST_TAUGHT); }

void camp_story_called(int call) {
	int note = call == TOWN_CALL_WAVED ? NOTE_WAVED : call == TOWN_CALL_GOING ? NOTE_GOING : call == TOWN_CALL_BED ? NOTE_BED : 0;
	if (call == TOWN_CALL_SCARED) camp_story_note(NOTE_SAID_SO);
	if (note && !rehearsed()) {
		profile.story_dive = run.seed;
		camp_story_note(note);
	}
	if (call != TOWN_CALL_DEEPER && call != TOWN_CALL_SOMEONE) return;
	profile.story |= call == TOWN_CALL_DEEPER ? DEEPER_HEARD : 1u << CALLED;
	profile_save();
}

/* ---- the promise ---- */

void camp_story_promised(void) {
	if (told(PROMISED)) return;
	profile.story |= 1u << PROMISED;
	profile_save();
}

bool camp_story_asks(void) { return told(PROMISED) && !told(ASKED) && !other_home(); }

void camp_story_asked(void) {
	profile.story |= 1u << ASKED;
	profile_save();
}

bool camp_story_voice(void) { return told(VOICE); }

void camp_story_voiced(void) {
	if (told(VOICE)) return;
	profile.story |= 1u << VOICE;
	profile_save();
}

/* ---- home ---- */

static int friend_due(void) {
	if (!friends_enabled()) return CAMP_NONE;
	for (int who = 0; who < FRIEND_COUNT; ++who)
		if (friendship.close[who] == TRUSTED && !told(CAMP_FOR_FRIEND + who)) return CAMP_FOR_FRIEND + who;
	return CAMP_NONE;
}

bool camp_story_door(void) { return on() && camp_story_noted(NOTE_MET) && !told(CAMP_DOOR); }
/* ... and at the end of whichever dive is next to end, once it has a name,
 * it draws; and once there was something under its bed, it's asleep */
static int at_an_end(void) {
	if (camp_story_noted(NOTE_NAMED) && !told(CAMP_DREW)) return CAMP_DREW;
	return camp_story_noted(NOTE_BED) && !told(CAMP_SHH) ? CAMP_SHH : CAMP_NONE;
}

/* The next scene of the story this homecoming has the hour for: the other
 * MegaMan's first evening at the lab before anything else, then Lan at his
 * window for whoever has been past that evening without it. The first
 * evening's is left out once the last night has been told, what the second
 * signal does down there once the lab has seen him wait, and all of them
 * once he lives there: whoever fetched him before a short net of theirs
 * ended has no first way home any more. */
static int story_due(void) {
	int hour = home_hour();
	if (camp_story_door()) return CAMP_DOOR;
	if (other_home() && !told(CAMP_HE_IS_HOME)) return CAMP_HE_IS_HOME;
	if (hour == HOME_EVENING && !told(CAMP_WINDOW) && (told(CAMP_LATE) || told(CAMP_LAST_NIGHT) || knows_him())) return CAMP_WINDOW;
	if (!its_place() || other_home()) return CAMP_NONE;
	if (!told(CAMP_ENDING)) {
		if (!told(CAMP_FIRST_HOME)) return CAMP_FIRST_HOME;
		if (hour == HOME_EVENING && !told(CAMP_LATE) && !told(CAMP_LAST_NIGHT)) return CAMP_LATE;
		return hour == HOME_NIGHT && !told(CAMP_LAST_NIGHT) ? CAMP_LAST_NIGHT : CAMP_NONE;
	}
	if (run.mode != RUN_ENDLESS || run.depth > CYCLE_LAYERS || told(CAMP_CALLING)) return CAMP_NONE;
	if (!told(CAMP_TWO_SIGNALS)) return CAMP_TWO_SIGNALS;
	return run.depth >= DEEP_MOVES && !told(CAMP_ONE_MOVES) ? CAMP_ONE_MOVES : CAMP_NONE;
}

/* Once the other MegaMan has rung from the lab: what else calls there, a
 * step a dive (docs/game/unknown-caller.md, After he's home). Each waits
 * for what it answers: the gift Lan thanked for, and Dad's word that he
 * will say it next time. */
static int later_due(void) {
	if (!told(CAMP_HE_IS_HOME) || !profile.other_calls || profile.story_dive == run.seed) return CAMP_NONE;
	if (!told(CAMP_TYPED)) return CAMP_TYPED;
	if (!told(CAMP_ALBUM)) return camp_story_noted(NOTE_THANKED) ? CAMP_ALBUM : CAMP_NONE;
	return camp_story_noted(NOTE_SAID_SO) && !told(CAMP_RISES) ? CAMP_RISES : CAMP_NONE;
}

/* ... and the first with nothing else to tell, once the short net is won */
static bool dust_due(void) { return told(CAMP_ENDING) && !told(CAMP_DUST); }

bool camp_story_visited(void) { return visit.depth && visit.seed == run.seed && visit.depth == run.depth; }
void camp_story_visit(void) {
	visit.seed = run.seed;
	visit.depth = run.depth;
}

bool camp_story_home(void) {
	if (!on() || !told(CAMP_OPENING) || camp_story_visited()) return false;
	int scene = story_due();
	if (!scene) scene = later_due();
	if (!scene) scene = friend_due();
	if (!scene && dust_due()) scene = CAMP_DUST;
	/* (on the night before a Nest, when Dad is home for dinner (mom.h), only
	 * what ends with him on his way there, and what nothing puts off) */
	if (home_hour() == HOME_NIGHT && scene != CAMP_LAST_NIGHT && scene != CAMP_HE_IS_HOME) scene = CAMP_NONE;
	if (!scene || !camp_begin(scene, CAMP_BACK, CAMP_FADE)) return false;
	camp_story_visit();
	return true;
}

/* ---- the run's end ---- */

/* MegaMan's first deletion, and later his first in the endless net once the
 * lab knows of the other one: he waits where MegaMan fell. Then, for whoever
 * has not come home this time, what a way home would have told. */
static int fall_scene(void) {
	if (!on() || !told(CAMP_OPENING)) return CAMP_NONE;
	if (!told(CAMP_ENDING) && !told(CAMP_FELL) && its_place() && !other_home()) return CAMP_FELL;
	if (run.mode == RUN_ENDLESS && knows_him() && !other_home() && !told(CAMP_CALLING)) return CAMP_CALLING;
	if (camp_story_door()) return CAMP_DOOR;
	int scene = at_an_end();
	return scene || run.depth > FIRST_ACT ? scene : later_due();
}

bool camp_story_fell(void) { return (fell = fall_scene()) != CAMP_NONE; }
bool director_camp_boots(void) { return fell != CAMP_NONE; }
void director_camp_booted(void) {
	int scene = fell;
	fell = CAMP_NONE;
	if (!camp_begin(scene, CAMP_TO_TITLE, CAMP_AT_ONCE)) scene_set(&scene_title);
}

/* Every short net won ends there, the first time as it happens and then
 * looked back on (START leaves it for the run's card), but for the times
 * the lab has something else to show. A run begun before
 * the opening was told goes on without: the ending would be the first its
 * player sees of the camp. */
bool camp_story_ends(void) { return on() && run.mode == RUN_SHORT && told(CAMP_OPENING); }

bool camp_story_won(void) {
	int scene = told(CAMP_ENDING) ? at_an_end() : CAMP_NONE;
	if (!camp_story_ends() || !camp_begin(scene ? scene : CAMP_ENDING, CAMP_TO_TITLE, CAMP_BY_EXIT)) return false;
	/* (what it opened is what the scene tells, and the next setup starts on it) */
	meta_endless_unsaid();
	if (profile.setup_new & SETUP_NEW_NET) profile.last_net = RUN_ENDLESS;
	profile_save();
	return true;
}

/* ---- for a headless run's state ---- */

void camp_describe(FILE *f) {
	static const char *const places[] = { [AT_LAB] = "lab", [AT_NEST] = "nest", [AT_DARK] = "dark", [AT_HOME] = "home", [AT_HOUSE] = "house" };
	static const char *const shots[] = { [SHOT_NONE] = "none", [SHOT_AIMS] = "aims", [SHOT_FIRES] = "fires", [SHOT_FALLS] = "falls" };
	fprintf(f, "storytold %x\nstorynoted %x\nstorynow %d\nstorycount %d\nstorycall %d\ncampmorning %d\ncamp %d\n", (unsigned)profile.story, (unsigned)profile.story_more,
		profile.story_now, profile.story_count, town_call, camp.morning, camp.scene);
	layer_story_describe(f);
	fprintf(f, "lownotes %d\n", low_note_count());
	if (camp_playing()) fprintf(f, "campbeat %d\ncampplace %s\ncampcount %d\ncampline %d\ncampblack %d\ncampback %s\ncampcard %s\ncampshot %s\n", camp.beat, places[camp.place], camp_count_shown(),
		camp.chat ? camp.line : -1, camp.black, camp.past ? "yes" : "no", !camp.result ? "none" : camp.runs_on ? "runs-on" : "up", shots[camp.shot]);
	if (camp_playing()) fprintf(f, "campclean %s\ncampposes %s\n", camp_story_clean() ? "yes" : "no", camp_room_poses() ? "own" : "stray");
	if (camp_playing() && (camp.scene == CAMP_RISES || camp.scene == CAMP_DOOR)) fprintf(f, "campdeep %d\n", camp_deep_shown());
	if (camp_playing() && camp.scene == CAMP_DOOR) fprintf(f, "campholds %d\ncamplamp %s\n", camp_door_holds(), camp.lamp.to ? "on" : "off");
	if (camp_playing() && camp.scene == CAMP_DREW) fprintf(f, "campdraws %d\ncampdrawn %d\n", camp.rows, camp_drawing_done());
}

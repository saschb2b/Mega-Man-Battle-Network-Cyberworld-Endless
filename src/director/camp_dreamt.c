/* camp_dreamt.h. */
#include "camp_dreamt.h"

#include "camp.h"
#include "camp_stage.h"
#include "director_home.h"
#include "other_mega.h"
#include "run.h"
#include "save.h"

/* The scenes as the story goes, which is not how they are numbered, nor how
 * each of its players came by them; and the hour of those that have the
 * run's */
static const struct { uint8_t scene, hour; } story[] = {
	{ CAMP_OPENING, HOME_NIGHT }, { CAMP_FELL, HOME_MORNING }, { CAMP_FIRST_HOME, HOME_AFTERNOON }, { CAMP_LATE, HOME_EVENING }, { CAMP_WINDOW, HOME_EVENING },
	{ CAMP_LAST_NIGHT, HOME_NIGHT }, { CAMP_ENDING, HOME_NIGHT }, { CAMP_DUST, HOME_MORNING },
	{ CAMP_FOR_FRIEND + FRIEND_ROLL, HOME_AFTERNOON }, { CAMP_FOR_FRIEND + FRIEND_GUTS, HOME_AFTERNOON }, { CAMP_FOR_FRIEND + FRIEND_GLIDE, HOME_EVENING },
	{ CAMP_FOR_FRIEND + FRIEND_MICK, HOME_MORNING }, { CAMP_FOR_FRIEND + FRIEND_TAB, HOME_EVENING },
	{ CAMP_TWO_SIGNALS, HOME_MORNING }, { CAMP_ONE_MOVES, HOME_AFTERNOON }, { CAMP_CALLING, HOME_EVENING }, { CAMP_HE_IS_HOME, HOME_AFTERNOON },
	{ CAMP_TYPED, HOME_EVENING }, { CAMP_ALBUM, HOME_AFTERNOON }, { CAMP_RISES, HOME_EVENING }, { CAMP_STOPPED, HOME_NIGHT }, { CAMP_DOOR, HOME_EVENING },
	{ CAMP_DREW, HOME_EVENING }, { CAMP_BREAKFAST, HOME_NIGHT }, { CAMP_SHH, HOME_NIGHT },
};
enum { STORY = sizeof story / sizeof *story };
_Static_assert(STORY == CAMP_SCENES - 1, "A scene has no place in the story");

static int place_of(int scene) {
	int n = 0;
	while (n < STORY && story[n].scene != scene) ++n;
	return n;
}

/* (Lan at his window is the end of that evening's, where it was told whole) */
static bool dreams_of(int scene) { return camp_story_told(scene) && !(scene == CAMP_WINDOW && camp_story_told(CAMP_LATE)); }

int camp_dreams(void) {
	int n = 0;
	for (int i = 0; i < STORY; ++i) n += dreams_of(story[i].scene);
	return n;
}

int camp_dream(int n) {
	for (int i = 0; i < STORY; ++i) if (dreams_of(story[i].scene) && !n--) return story[i].scene;
	return CAMP_NONE;
}

bool camp_dreamt(void) { return camp_playing() && camp.then == CAMP_TO_DREAM && camp.scene < CAMP_SCENES; }

bool camp_knew(int scene) { return camp_story_told(scene) && (!camp_dreamt() || place_of(scene) < place_of(camp.scene)); }
bool camp_knew_him(void) { return camp_dreamt() ? place_of(camp.scene) >= place_of(CAMP_HE_IS_HOME) : other_home() != 0; }
bool camp_knew_its_name(void) { return camp_dreamt() ? camp_knew(CAMP_DOOR) : camp_story_noted(NOTE_NAMED); }
/* (the scene of it comes once its run is over) */
bool camp_never_fell(void) { return camp_dreamt() ? !camp_knew(CAMP_FELL) : profile.runs <= (camp.scene == CAMP_FELL); }

int camp_hour(void) { return camp_dreamt() ? story[place_of(camp.scene)].hour : home_hour(); }
int camp_stands_on(void) { return camp_dreamt() ? story_stood_on() : story_stands_on(); }
int camp_fell_on(void) { return profile.echo_depth ? profile.echo_depth : camp_dreamt() ? 0 : run.depth; }

int camp_count_dreamt(void) {
	int most = 0;
	for (int i = 0; i < STORY && story[i].scene != camp.scene; ++i) {
		int left = dreams_of(story[i].scene) ? camp_count_of(story[i].scene) : 0;
		if (left > most) most = left;
	}
	return most;
}

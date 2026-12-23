/* The base camp's scenes (camp.h), a beat a line. */
#include "camp_stage.h"

#include <stddef.h>

#include "bn6_expression.h"
#include "camp.h"
#include "camp_words.h"

/* The lab: the camera where the display fills the picture's upper left and
 * the globe stands in its bay, three in a row between them, Dad nearest the
 * console, and a clerk at its other end. Facings: 1 +x, along the wall to
 * the right; 3 +y, into the room; 5 -x, along the wall to the left; 7 -y,
 * to the wall. */
enum { VIEW_X = 27, VIEW_Y = 7, CONSOLE_X = 2, CONSOLE_Y = 14, AWAY_X = 60, AWAY_Y = 130, OFF_X = -130, OFF_Y = 15 };
/* the bay from below, the night in it; and his own corner */
enum { BAY_X = 146, BAY_Y = -2, CORNER_X = -98, CORNER_Y = -26 };
enum { RIGHT = 1, OUT = 3, LEFT = 5, WALL = 7 };
enum { TO_US = 4, ASIDE = 6 };   /* (the one who forms: BN6's Navis') */
#define THE_VIEW { CB_PAN, VIEW_X, VIEW_Y, 0 }
#define CREW \
	{ CB_CAST, DAD, 21, 17 }, { CB_TURN, DAD, WALL }, \
	{ CB_CAST, MAN, 40, 32 }, { CB_TURN, MAN, WALL }, \
	{ CB_CAST, WOMAN, 55, 51 }, { CB_TURN, WOMAN, WALL }, \
	{ CB_CAST, CLERK, -49, 15 }, { CB_TURN, CLERK, WALL }
#define TO_CONSOLE { CB_WALK, DAD, CONSOLE_X, CONSOLE_Y }, { CB_THERE }, { CB_TURN, DAD, WALL }
#define THE_PHONE  { CB_SOUND, BN6_SOUND_PHONE }, { CB_WAIT, 56 }

/* His corner in the evening: he stands at his desk, the way out past the
 * sofas */
enum { DESK_X = -125, DESK_Y = -25, BY_X = -109, BY_Y = -9, DOOR_X = -40, DOOR_Y = 130 };

/* Lan's room, his bed under its window: the camera on it */
enum { BED_X = 2, BED_Y = 46 };

/* BN6's songs a scene plays (docs/rom/world.md's real-world music) */
enum { SONG_HOME = 0x04, SONG_UP = 0x0B, SONG_CRISIS = 0x0C, SONG_RUSH = 0x0F /* the jack-in's */, SONG_CREDITS = 0x1D };
enum { RED = 256, WHOLE = 999 };   /* the alarm's light; a screen as it stands once it is drawn */

static const CampBeat opening[] = {
	{ CB_ROOM, 3 },
	CREW,
	{ CB_TURN, WOMAN, LEFT },
	{ CB_PAN, BAY_X, BAY_Y, 0 },
	{ CB_CARD, READ_THAT_NIGHT, 150 },
	{ CB_SONG, SONG_UP },
	{ CB_WALL, WALL_AREA },
	{ CB_HOUR, READ_FIRST_HOUR },
	{ CB_LIGHT, 80 },
	{ CB_WAIT, 60 },
	{ CB_PAN, VIEW_X, VIEW_Y, 170 },
	{ CB_WAIT, 100 },
	{ CB_WALL, WALL_AREA },
	{ CB_WAIT, 110 },
	{ CB_SOUND, BN6_SOUND_RANK_UP },
	{ CB_HOP, WOMAN },
	{ CB_WAIT, 40 },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_SEALED },
	{ CB_WAIT, 20 },
	{ CB_SAY, SAY_COUNT },
	{ CB_SONG, CAMP_HUSH },
	{ CB_TURN, MAN, WALL },
	{ CB_WALL, WALL_TWICE },
	{ CB_WAIT, 40 },
	{ CB_ALARM, RED },
	{ CB_SONG, SONG_CRISIS },
	{ CB_WAIT, 110 },
	{ CB_HOP, MAN },
	{ CB_SAY, SAY_TWO },
	{ CB_SAY, SAY_SEAL_TOO },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_SEND_WHAT },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_NOT_COPY },
	TO_CONSOLE,
	{ CB_WAIT, 16 },
	{ CB_PAGE, PAGE_FILES },
	{ CB_WAIT, 150 },
	{ CB_SAY, SAY_SAME_NAME },
	{ CB_SOUND, BN6_SOUND_APPEAR },
	{ CB_PAGE, PAGE_WHO },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_SIXTH },
	{ CB_SOUND, BN6_SOUND_APPEAR },
	{ CB_PAGE, PAGE_PAIR },
	{ CB_WAIT, 80 },
	{ CB_SAY, SAY_HIS_NAVI },
	{ CB_SAY, SAY_NOT_THOSE },
	{ CB_WAIT, 50 },
	{ CB_SONG, CAMP_HUSH },
	{ CB_DARK, 50 },
	{ CB_WAIT, 30 },
	/* six in the morning, by the one he calls: dark and quiet, then the PET */
	{ CB_HOME },
	{ CB_PAN, BED_X, BED_Y, 0 },
	{ CB_HOUR, READ_SIX },
	{ CB_LIGHT, 110 },
	{ CB_WAIT, 130 },
	{ CB_RING, PET_RINGS },
	THE_PHONE,
	THE_PHONE,
	{ CB_SAY, SAY_WAKE_UP },
	{ CB_LAN, LAN_HIDES },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_FIVE_MORE },
	{ CB_WAIT, 16 },
	THE_PHONE,
	{ CB_SHAKE, 12, 2 },
	{ CB_LAN, LAN_UP },
	{ CB_SAY, SAY_LAN },
	{ CB_RING, PET_ON },
	{ CB_WAIT, 24 },
	{ CB_SAY, SAY_IT_IS_SIX },
	{ CB_WAIT, 30 },
	{ CB_LAN, LAN_NODS },
	{ CB_WAIT, 80 },
	{ CB_SAY, SAY_COPYING },
	{ CB_LAN, LAN_UP },
	{ CB_WAIT, 16 },
	{ CB_SAY, SAY_EVERYONE },
	{ CB_WAIT, 16 },
	{ CB_SAY, SAY_REACH_IT },
	{ CB_WAIT, 30 },
	/* (what gets him out of bed is that they need him: the sun with it) */
	{ CB_SONG, SONG_HOME },
	{ CB_DAWN, 256, 240 },
	{ CB_WAIT, 24 },
	{ CB_LAN, LAN_JUMPS },
	{ CB_RING, PET_DARK },
	{ CB_WAIT, LAN_JUMP + 4 },
	{ CB_LAN, LAN_LISTENS },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_LEAVE_IT },
	{ CB_WAIT, 20 },
	{ CB_SAY, SAY_WHAT_STAYS },
	{ CB_WAIT, 30 },
	{ CB_SAY, SAY_FROM_PC },
	{ CB_LAN, LAN_HERE },
	{ CB_PAN, CAMP_BESIDE_X, CAMP_BESIDE_Y, 50 },
	{ CB_WAIT, 50 },
	{ CB_END },
};

/* An act won: the second area goes out, and what it copies now shows */
static const CampBeat first_home[] = {
	{ CB_ROOM, CAMP_NOW },
	CREW,
	THE_VIEW,
	{ CB_SONG, SONG_CRISIS },
	{ CB_ALARM, RED, 1 },
	{ CB_WALL, WALL_TWICE, WHOLE },
	{ CB_LIGHT, 40 },
	{ CB_WAIT, 40 },
	{ CB_WALL, WALL_GONE },
	{ CB_WAIT, 70 },
	{ CB_SONG, SONG_UP },
	{ CB_ALARM, 0 },
	{ CB_WAIT, 70 },
	{ CB_HOP, WOMAN },
	{ CB_TURN, WOMAN, LEFT },
	{ CB_SAY, SAY_ONE_AGAIN },
	{ CB_HOP, MAN },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_MY_BOYS },
	{ CB_WAIT, 20 },
	{ CB_SONG, CAMP_HUSH },
	{ CB_TURN, WOMAN, WALL },
	{ CB_WALL, WALL_COUNT },
	{ CB_WAIT, 30 },
	{ CB_COUNT, 12, 90 },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_STOPPED },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_WHAT_NOW },
	{ CB_WAIT, 30 },
	THE_PHONE,
	{ CB_SAY, SAY_CHAUD },
	{ CB_WAIT, 50 },
	{ CB_DARK, 50 },
	{ CB_END },
};

/* The evening: the others sent home, and he will not go */
static const CampBeat late[] = {
	{ CB_ROOM, CAMP_NOW },
	{ CB_CAST, DAD, DESK_X, DESK_Y }, { CB_TURN, DAD, WALL },
	{ CB_CAST, WOMAN, BY_X, BY_Y }, { CB_TURN, WOMAN, LEFT },
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_COUNT },
	{ CB_COUNT, 58, 0 },
	{ CB_LIGHT, 60 },
	{ CB_COUNT, 61, 900 },
	{ CB_WAIT, 60 },
	{ CB_PAN, CORNER_X, CORNER_Y, 130 },
	{ CB_WAIT, 150 },
	{ CB_SAY, SAY_GO_HOME },
	{ CB_WAIT, 20 },
	{ CB_SAY, SAY_YESTERDAY },
	{ CB_WALK, WOMAN, BY_X, DOOR_Y },
	{ CB_THERE },
	{ CB_WALK, WOMAN, DOOR_X, DOOR_Y },
	{ CB_WAIT, 150 },
	{ CB_SAY, SAY_ONE_NIGHT },
	{ CB_SAY, SAY_ALL_DAY },
	{ CB_WAIT, 60 },
	THE_PHONE,
	{ CB_TURN, DAD, OUT },
	{ CB_SAY, SAY_ASK },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_THANKS },
	{ CB_WAIT, 60 },
	{ CB_DARK, 60 },
	{ CB_END },
};

/* The night before the Nest */
static const CampBeat last_night[] = {
	{ CB_ROOM, CAMP_NOW },
	CREW,
	THE_VIEW,
	{ CB_SONG, SONG_CRISIS },
	{ CB_ALARM, RED, 1 },
	{ CB_WALL, WALL_COUNT },
	{ CB_COUNT, 97, 0 },
	{ CB_LIGHT, 60 },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_BACKUP },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_CHECK_AGAIN },
	{ CB_WAIT, 20 },
	{ CB_TURN, WOMAN, LEFT },
	{ CB_SAY, SAY_THIRD_TIME },
	{ CB_WAIT, 60 },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_HUNDRED },
	{ CB_SONG, CAMP_HUSH },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_FIRST },
	{ CB_WAIT, 40 },
	{ CB_DARK, 60 },
	{ CB_END },
};

/* MegaMan's first deletion, from the other end of the line */
static const CampBeat fell[] = {
	{ CB_ROOM, CAMP_NOW },
	CREW,
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_SIGNAL },
	{ CB_LIGHT, 20 },
	{ CB_WAIT, 24 },
	{ CB_SOUND, BN6_SOUND_BEEP },
	{ CB_ALARM, RED },
	{ CB_WAIT, 40 },
	{ CB_HOP, WOMAN },
	{ CB_TURN, WOMAN, LEFT },
	{ CB_SAY, SAY_GONE },
	TO_CONSOLE,
	{ CB_WAIT, 30 },
	{ CB_WALL, WALL_BACK },
	{ CB_SOUND, BN6_SOUND_LOG_IN },
	{ CB_ALARM, 0 },
	{ CB_WAIT, 100 },
	{ CB_HOP, MAN },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_HOME_SAFE },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_GOOD },
	{ CB_TURN, WOMAN, WALL },
	{ CB_WALL, WALL_COUNT },
	{ CB_WAIT, 50 },
	{ CB_SOUND, BN6_SOUND_BEEP },
	{ CB_COUNT, CAMP_JUMP, 30 },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_MOVED },
	{ CB_WAIT, 30 },
	{ CB_SAY, SAY_NOTHING },
	{ CB_WAIT, 20 },
	{ CB_DARK, 50 },
	{ CB_END },
};

/* The short net won: it stops. Then the run's card, as any run's, and the
 * best on it does not. */
static const CampBeat ending[] = {
	{ CB_ROOM, 3 },
	CREW,
	THE_VIEW,
	{ CB_CARD, READ_NO_END_YET, 150 },
	{ CB_SONG, SONG_CRISIS },
	{ CB_ALARM, RED, 1 },
	{ CB_WALL, WALL_COUNT },
	{ CB_COUNT, 97, 0 },
	{ CB_LIGHT, 40 },
	{ CB_COUNT, 99, 110 },
	{ CB_WAIT, 140 },
	{ CB_HALT, 1 },
	{ CB_SONG, CAMP_HUSH },
	{ CB_ALARM, 0 },
	{ CB_WAIT, 90 },
	{ CB_SONG, SONG_UP },
	{ CB_SOUND, BN6_SOUND_RANK_UP },
	{ CB_HOP, MAN },
	{ CB_HOP, WOMAN },
	{ CB_TURN, MAN, RIGHT },
	{ CB_TURN, WOMAN, LEFT },
	{ CB_SAY, SAY_IT_STOPPED },
	{ CB_WAIT, 40 },
	{ CB_TURN, DAD, RIGHT },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_SLEEP },
	{ CB_WALK, WOMAN, AWAY_X, AWAY_Y },
	{ CB_WALK, CLERK, OFF_X, OFF_Y },
	{ CB_WAIT, 30 },
	{ CB_WALK, MAN, AWAY_X, AWAY_Y },
	{ CB_THERE },
	{ CB_WAIT, 40 },
	{ CB_DARK, 50 },
	{ CB_RESULT, SONG_CREDITS },
	{ CB_SONG, CAMP_HUSH },
	{ CB_RUNS_ON },

	/* he has stayed */
	{ CB_ROOM, 3 },
	{ CB_CAST, DAD, CONSOLE_X, CONSOLE_Y },
	{ CB_TURN, DAD, WALL },
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_COUNT, WHOLE },
	{ CB_COUNT, 99, 0 },
	{ CB_HALT, 1 },
	{ CB_WAIT, 40 },
	{ CB_LIGHT, 60 },
	{ CB_WAIT, 90 },
	{ CB_SOUND, BN6_SOUND_BEEP },
	{ CB_HALT, 0 },
	{ CB_COUNT, 100, 12 },
	{ CB_ALARM, RED },
	{ CB_WAIT, 60 },
	{ CB_WALL, WALL_NAME },
	{ CB_WAIT, 150 },
	{ CB_WALL, WALL_DEPTH },
	{ CB_WAIT, 170 },
	THE_PHONE,
	{ CB_SAY, SAY_IS_HE_THERE },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_WHO },
	{ CB_WAIT, 30 },
	{ CB_DARK, 40 },
	{ CB_WAIT, 30 },
	{ CB_NEST },
	{ CB_LIGHT, 70 },
	{ CB_WAIT, 30 },
	{ CB_SOUND, BN6_SOUND_APPEAR },
	{ CB_COPY, 170 },
	{ CB_WAIT, 60 },
	{ CB_COPY_TURN, TO_US },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_HEAR_ME },
	{ CB_WAIT, 40 },
	{ CB_SHAKE, 60, 3 },
	{ CB_SOUND, BN6_SOUND_RUMBLE },
	{ CB_SAY, SAY_GROWL },
	{ CB_COPY_TURN, ASIDE },
	{ CB_SHAKE, 26, 2 },
	{ CB_SOUND, BN6_SOUND_RUMBLE },
	{ CB_WAIT, 26 },
	{ CB_DARK, 8 },
	{ CB_WAIT, 24 },

	/* what growled sees him aim, and what his shot opens */
	{ CB_SHOT, SHOT_AIMS },
	{ CB_WAIT, 10 },
	{ CB_SOUND, BN6_SOUND_BUSTER_CHARGE },
	{ CB_WAIT, 38 },
	{ CB_SOUND, BN6_SOUND_BUSTER_CHARGE },
	{ CB_WAIT, 38 },
	{ CB_SOUND, BN6_SOUND_CHARGED },
	{ CB_WAIT, 50 },
	{ CB_SHOT, SHOT_FIRES },
	{ CB_SOUND, BN6_SOUND_SHOT },
	{ CB_SOUND, BN6_SOUND_REVEAL },
	{ CB_WAIT, 15 },
	/* (the jack-in's rush is over as the name is on its way; the wind of it
	 * is loudest as it stands there, and again as it goes past) */
	{ CB_SHOT, SHOT_FALLS, 420 },
	{ CB_SONG, SONG_RUSH },
	{ CB_WAIT, 186 },
	{ CB_SOUND, BN6_SOUND_GUST },
	{ CB_WAIT, 64 },
	{ CB_SOUND, BN6_SOUND_RUMBLE },
	{ CB_WAIT, 104 },
	{ CB_SOUND, BN6_SOUND_SWELL },
	{ CB_WAIT, 24 },
	{ CB_SOUND, BN6_SOUND_REVEAL },
	{ CB_SHOWN },
	{ CB_END },
};

/* ---- the endless net ---- */

static const CampBeat two_signals[] = {
	{ CB_ROOM, CAMP_NOW },
	CREW,
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_BOTH },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 70 },
	{ CB_SAY, SAY_TWO_SIGNALS },
	{ CB_WAIT, 50 },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_TELL_THEM },
	{ CB_WAIT, 60 },
	{ CB_DARK, 50 },
	{ CB_END },
};

static const CampBeat one_moves[] = {
	{ CB_ROOM, CAMP_NOW },
	CREW,
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_MOVES },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 60 },
	{ CB_HOP, MAN },
	{ CB_SAY, SAY_SECOND_MOVES },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_LOOKING },
	{ CB_WAIT, 80 },
	{ CB_DARK, 50 },
	{ CB_END },
};

static const CampBeat calling[] = {
	{ CB_ROOM, CAMP_NOW },
	CREW,
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_BOTH },
	{ CB_LIGHT, 60 },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_THEN_WHAT },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_CALLING },
	{ CB_WAIT, 40 },
	TO_CONSOLE,
	{ CB_WAIT, 40 },
	{ CB_TURN, DAD, RIGHT },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_BOTH_HOME },
	{ CB_WAIT, 50 },
	{ CB_DARK, 60 },
	{ CB_END },
};

/* ---- before a friend's job: who is lost, and why the camp cannot help ---- */

#define FOR_FRIEND(name, line) \
	static const CampBeat name[] = { \
		{ CB_ROOM, CAMP_NOW }, \
		CREW, \
		THE_VIEW, \
		{ CB_SONG, SONG_CRISIS }, \
		{ CB_WALL, WALL_MOVES }, \
		{ CB_LIGHT, 40 }, \
		{ CB_WAIT, 50 }, \
		{ CB_HOP, WOMAN }, \
		{ CB_SAY, line }, \
		{ CB_WAIT, 50 }, \
		{ CB_DARK, 50 }, \
		{ CB_END }, \
	}
FOR_FRIEND(for_roll, SAY_FOR_ROLL);
FOR_FRIEND(for_guts, SAY_FOR_GUTS);
FOR_FRIEND(for_glide, SAY_FOR_GLIDE);
FOR_FRIEND(for_mick, SAY_FOR_MICK);
FOR_FRIEND(for_tab, SAY_FOR_TAB);

const CampBeat *camp_beats(int scene) {
	static const CampBeat *const of[CAMP_SCENES] = {
		[CAMP_OPENING] = opening, [CAMP_FIRST_HOME] = first_home, [CAMP_LATE] = late, [CAMP_LAST_NIGHT] = last_night,
		[CAMP_FELL] = fell, [CAMP_ENDING] = ending,
		[CAMP_TWO_SIGNALS] = two_signals, [CAMP_ONE_MOVES] = one_moves, [CAMP_CALLING] = calling,
		[CAMP_FOR_FRIEND] = for_roll, for_guts, for_glide, for_mick, for_tab,
	};
	return scene > CAMP_NONE && scene < CAMP_SCENES ? of[scene] : NULL;
}

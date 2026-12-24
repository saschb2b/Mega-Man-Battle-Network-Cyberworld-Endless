/* The base camp's scenes from the endless net on (camp.h), a beat a line:
 * the second signal, where it stops, and who comes home; something on the
 * glass; and the friends. */
#include "camp_stage.h"

#include <stddef.h>

#include "bn6_expression.h"
#include "camp.h"
#include "camp_places.h"
#include "camp_words.h"
#include "xpeople.h"

static const CampBeat two_signals[] = {
	{ CB_ROOM, CAMP_NOW },
	AT_WORK,
	BEHIND_THEM,
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_BOTH },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 70 },
	{ CB_SAY, SAY_TWO_SIGNALS },
	{ CB_WAIT, 50 },
	{ CB_TURN, MAN, OUT },
	{ CB_SAY, SAY_TELL_THEM },
	{ CB_WAIT, 30 },
	/* (he is on his way out of it before he answers) */
	{ CB_WALK, DAD, NEAR_X, BEHIND_Y }, { CB_ON, DAD, HALFWAY, BEHIND_Y },
	{ CB_FOLLOW, DAD },
	{ CB_THERE },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_WHEN_SURE },
	{ CB_WALK, DAD, BY_X, BY_Y },
	{ CB_WAIT, 10 },
	{ CB_DARK, 60 },
	{ CB_END },
};

static const CampBeat one_moves[] = {
	{ CB_ROOM, CAMP_NOW },
	AT_WORK,
	AT_HIS_DESK,
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_MOVES },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 60 },
	{ CB_HOP, MAN },
	HE_COMES,
	{ CB_SAY, SAY_SECOND_MOVES },
	{ CB_THERE },
	{ CB_WALK, DAD, HIS_KEYS_X, HIS_KEYS_Y },
	{ CB_PAN, VIEW_X - 14, VIEW_Y - 8, 150 },
	{ CB_THERE },
	{ CB_TURN, DAD, WALL },
	{ CB_WAIT, 120 },
	{ CB_SAY, SAY_LOOKING },
	/* (there has been a small one over him all the while) */
	{ CB_WAIT, 70 },
	{ CB_SAY, SAY_LOOKS_FOR_HIM },
	{ CB_WAIT, 110 },
	{ CB_DARK, 50 },
	{ CB_END },
};

/* The man at the spot, which is there as long as nobody asks what it is.
 * One after the other they have looked enough, he last; and in the blink
 * in which nobody does, it grows. */
enum { AT_SPOT_X = 34, AT_SPOT_Y = -6, A_GOOD_LOOK = 230, A_BLINK = 16 };
static const CampBeat dust[] = {
	{ CB_ROOM, CAMP_NOW },
	AT_WORK,
	BEHIND_THEM,
	ON_HIS_STAND,
	THE_VIEW,
	{ CB_CAST, MAN, AT_SPOT_X, AT_SPOT_Y }, { CB_TURN, MAN, WALL },
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_NOW, WHOLE },
	{ CB_TYPE, MAN, LONG, 1 },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 110 },
	{ CB_SAY, SAY_COME_OFF },
	{ CB_WAIT, 90 },
	{ CB_TYPE, MAN, 0 },
	{ CB_WAIT, 20 },
	{ CB_TURN, MAN, OUT },
	{ CB_SAY, SAY_NEW_GLASS },
	{ CB_WAIT, 16 },
	{ CB_SAY, SAY_DUST },
	{ CB_TURN, MAN, WALL },
	{ CB_WAIT, 16 },
	{ CB_TURN, WOMAN, RIGHT },
	{ CB_TURN, CLERK, LEFT },
	{ CB_WAIT, A_GOOD_LOOK },
	{ CB_TURN, WOMAN, WALL }, { CB_TYPE, WOMAN, 110 },
	{ CB_WAIT, 50 },
	{ CB_TURN, CLERK, WALL },
	{ CB_WAIT, 34 },
	{ CB_WALK, DAD, BEHIND_X, BEHIND_Y },
	{ CB_THERE },
	{ CB_TURN, MAN, LEFT },
	{ CB_WAIT, A_BLINK / 2 },
	{ CB_GROWS },
	{ CB_WAIT, A_BLINK },
	{ CB_TURN, MAN, WALL }, { CB_WAIT, 70 },
	{ CB_SAY, SAY_BIGGER }, { CB_WAIT, 130 },
	{ CB_DARK, 60 }, { CB_END },
};

/* MegaMan deleted in the endless net: his backup, as on any night, and
 * where the second signal has come to rest */
static const CampBeat calling[] = {
	{ CB_ROOM, CAMP_NOW },
	AT_WORK,
	AT_HIS_DESK,
	THE_VIEW,
	{ CB_SONG, SONG_CRISIS },
	{ CB_ALARM, RED },
	{ CB_WALL, WALL_SIGNAL },
	{ CB_LIGHT, 40 },
	{ CB_WAIT, 30 },
	{ CB_SOUND, BN6_SOUND_BEEP },
	{ CB_HOP, WOMAN },
	{ CB_SAY, SAY_ALREADY },
	/* (nobody there has touched a key) */
	HE_COMES,
	{ CB_WAIT, 40 },
	{ CB_WALL, WALL_BACK },
	{ CB_SOUND, BN6_SOUND_LOG_IN },
	{ CB_ALARM, 0 },
	{ CB_WAIT, 50 },
	{ CB_TURN, WOMAN, RIGHT },
	{ CB_SAY, SAY_WHO_STARTED },
	{ CB_TURN, MAN, LEFT },
	{ CB_WAIT, 60 },
	{ CB_THERE },
	{ CB_TURN, DAD, WALL },
	{ CB_WAIT, 60 },
	{ CB_TURN, MAN, OUT },
	{ CB_SAY, SAY_HOME_SAFE },
	{ CB_SONG, CAMP_HUSH }, { CB_TURN, DAD, HIKARI_PANTS },
	{ CB_WAIT, 60 },

	/* and the other one? */
	{ CB_WALL, WALL_WAITS },
	{ CB_WAIT, 80 },
	{ CB_SOUND, BN6_SOUND_PING },
	{ CB_WAIT, 40 },
	{ CB_TURN, WOMAN, OUT }, { CB_TURN, DAD, WALL },
	{ CB_SAY, SAY_STANDS },
	{ CB_TURN, MAN, WALL },
	{ CB_WALK, DAD, HIS_KEYS_X, HIS_KEYS_Y },
	{ CB_THERE },
	{ CB_TURN, DAD, WALL },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_WHAT_FOR },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_CALLING },
	{ CB_WAIT, 60 },
	{ CB_TURN, DAD, OUT },
	{ CB_TURN, MAN, LEFT },
	{ CB_TURN, WOMAN, RIGHT },
	{ CB_SAY, SAY_BOTH_BACKUPS },
	{ CB_SONG, CAMP_HOPE },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_BOTH_HOME },
	/* (the two of them at it, him back to his desk, and the town they are all coming home to) */
	{ CB_TURN, MAN, WALL }, { CB_TYPE, MAN, LONG },
	{ CB_TURN, WOMAN, WALL }, { CB_TYPE, WOMAN, LONG },
	{ CB_WALK, DAD, HIS_KEYS_X, PACE_Y }, { CB_ON, DAD, DOOR_X, DOOR_Y },
	{ CB_WAIT, 50 },
	{ CB_PAN, BAY_X, BAY_Y, 130 },
	{ CB_WAIT, 170 },
	{ CB_FADE, 160 },
	{ CB_DARK, 90 },
	{ CB_WAIT, 60 },
	{ CB_END },
};

#define A_LETTER { CB_SOUND, BN6_SOUND_TYPE }, { CB_WAIT, CAMP_LETTER_FRAMES }

/* Brought home by a dive: a body for him, a name he has already, and what
 * they all want to know */
static const CampBeat he_is_home[] = {
	{ CB_ROOM, CAMP_NOW },
	AT_WORK,
	BEHIND_THEM,
	THE_STAND, { CB_TURN, STAND, POD_DARK },
	{ CB_CAST, DUMMY, POD_X, POD_Y }, { CB_TURN, DUMMY, 0 },
	THE_VIEW,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_SAFE },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 60 },
	{ CB_HOP, WOMAN },
	{ CB_SAY, SAY_AT_LANS },
	{ CB_WAIT, 10 },
	THE_PHONE,
	{ CB_SAY, SAY_HERE_HE_COMES },
	{ CB_WALK, DAD, BY_POD_X, POD_Y },
	{ CB_THERE },
	{ CB_TURN, DAD, RIGHT },
	{ CB_TURN, MAN, OUT },
	{ CB_SAY, SAY_A_BODY },
	{ CB_WAIT, 20 },

	/* he gets into it, and there is more of him to carry than there was */
	{ CB_TURN, STAND, POD_LIT },
	{ CB_SOUND, BN6_SOUND_LOG_IN },
	{ CB_WAIT, 30 },
	{ CB_CAST, DUMMY, AWAY, AWAY },
	{ CB_CAST, HIM, POD_X, POD_Y }, { CB_TURN, HIM, BN6_OW_ANIM_LOG_IN + LEFT },
	{ CB_WAIT, 17 },
	{ CB_TURN, HIM, LEFT },
	{ CB_TURN, WOMAN, OUT },
	{ CB_TURN, CLERK, OUT },
	{ CB_WAIT, 50 },
	{ CB_TURN, HIM, OUT },
	{ CB_WAIT, 34 },
	{ CB_TURN, HIM, WALL },
	{ CB_WAIT, 34 },
	{ CB_TURN, HIM, LEFT },
	{ CB_WAIT, 30 },
	{ CB_WALK, HIM, OFF_IT_X, POD_Y },
	{ CB_THERE },
	{ CB_TURN, HIM, BN6_OW_ANIM_KNEEL },
	{ CB_SOUND, BN6_SOUND_FALL },
	{ CB_SHAKE, 12, 2 },
	{ CB_HOP, MAN }, { CB_HOP, WOMAN },
	{ CB_SAY, SAY_HEAVY }, { CB_WAIT, 20 },
	{ CB_TURN, HIM, LEFT }, { CB_WAIT, 40 },
	{ CB_SAY, SAY_HIS_NAME }, { CB_WAIT, 40 },
	{ CB_SONG, CAMP_HOPE }, { CB_SAY, SAY_STILL_DAD },
	{ CB_WAIT, 70 },

	/* what he is, once and in his own words; and Lan is still on the line */
	{ CB_SAY, SAY_REMEMBERS }, { CB_WAIT, 40 },
	{ CB_SAY, SAY_THAT_BATTLE }, { CB_WAIT, 50 },
	{ CB_TURN, DAD, OUT },
	{ CB_SAY, SAY_SINCE_WHEN }, { CB_WAIT, 20 },
	{ CB_SAY, SAY_SAY_SO }, { CB_WAIT, 60 },

	/* and then he would know */
	{ CB_TURN, DAD, WALL },
	{ CB_WAIT, 30 },
	{ CB_SAY, SAY_WHO_COPIES },
	{ CB_TURN, HIM, WALL },
	{ CB_FADE, 90 },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_LOOKED },
	/* (all of them look at it now, and it gets the only name the glass has) */
	{ CB_WALL, WALL_NOBODY },
	{ CB_WAIT, CAMP_UNKNOWN_FROM },
	A_LETTER, A_LETTER, A_LETTER, A_LETTER, A_LETTER, A_LETTER, A_LETTER,
	{ CB_WAIT, 130 },
	{ CB_DARK, 60 },
	{ CB_END },
};

/* ---- before a friend's job: who is lost, why the camp cannot help, and
 * him on his way to the phone (the other MegaMan on his stand, once he is
 * home); and once, before that, the man and his sleeve ---- */

#define FOR_FRIEND(name, line) \
	static const CampBeat name[] = { \
		{ CB_ROOM, CAMP_NOW }, \
		AT_WORK, \
		BEHIND_THEM, \
		ON_HIS_STAND, \
		THE_VIEW, \
		{ CB_SONG, SONG_CRISIS }, \
		{ CB_WALL, WALL_MOVES }, \
		{ CB_TYPE, MAN, 100 }, \
		{ CB_LIGHT, 40 }, \
		{ CB_WAIT, 60 }, \
		{ CB_SAY, SAY_CAME_OFF, 3 }, { CB_HOP, MAN }, { CB_SAY, SAY_OTHER_SLEEVE }, { CB_WAIT, 40 }, \
		{ CB_HOP, WOMAN }, \
		{ CB_TURN, WOMAN, OUT }, \
		{ CB_SAY, line }, \
		{ CB_WAIT, 20 }, \
		TO_HIS_PHONE, \
		{ CB_SOUND, BN6_SOUND_PHONE }, \
		{ CB_WAIT, 30 }, \
		{ CB_DARK, 40 }, \
		{ CB_END }, \
	}
FOR_FRIEND(for_roll, SAY_FOR_ROLL);
FOR_FRIEND(for_guts, SAY_FOR_GUTS);
FOR_FRIEND(for_glide, SAY_FOR_GLIDE);
FOR_FRIEND(for_mick, SAY_FOR_MICK);
FOR_FRIEND(for_tab, SAY_FOR_TAB);

const CampBeat *camp_endless_beats(int scene) {
	static const CampBeat *const of[CAMP_TYPED] = {
		[CAMP_TWO_SIGNALS] = two_signals, [CAMP_ONE_MOVES] = one_moves, [CAMP_CALLING] = calling,
		[CAMP_FOR_FRIEND] = for_roll, for_guts, for_glide, for_mick, for_tab, [CAMP_HE_IS_HOME] = he_is_home, [CAMP_DUST] = dust,
	};
	return scene >= CAMP_TYPED ? camp_unknown_beats(scene) : scene > CAMP_NONE ? of[scene] : NULL;
}

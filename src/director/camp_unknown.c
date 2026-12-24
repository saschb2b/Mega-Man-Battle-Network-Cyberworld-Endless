/* The base camp's scenes about the caller nobody knows, once the other
 * MegaMan is home (camp.h; docs/game/unknown-caller.md): what Dr. Hikari
 * was typing the night it began; everywhere MegaMan has ever been; and
 * that it comes up. Only the people in them are ever wrong: the pictures
 * show it as it is. */
#include "camp_stage.h"

#include <stddef.h>

#include "bn6_expression.h"
#include "camp.h"
#include "camp_places.h"
#include "camp_words.h"

/* The lab as it is these days: all of them, him on his stand */
#define ALL_OF_THEM { CB_ROOM, CAMP_NOW }, AT_WORK, BEHIND_THEM, ON_HIS_STAND, THE_VIEW

/* Whose is it? The game's first picture again, the minute before the
 * ground shook, and we stand behind him: he tells a new helper what it's to
 * do, and stops to answer her in the middle of a sentence. It takes that
 * for the end, and goes. None of them has seen it. */
static const CampBeat typed[] = {
	ALL_OF_THEM,
	{ CB_SONG, CAMP_HUSH },
	{ CB_WALL, WALL_NOBODY, WHOLE },
	{ CB_TYPE, MAN, 150 },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 120 },
	{ CB_TURN, MAN, OUT },
	{ CB_HOP, MAN },
	{ CB_SAY, SAY_SOMEBODY },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_OF_MINE },
	{ CB_WAIT, 40 },
	{ CB_DARK, 40 },
	{ CB_CARD, READ_THAT_NIGHT, 110, 1 },

	{ CB_ROOM, 3 },
	{ CB_CAST, DAD, DESK_X, DESK_Y }, { CB_TURN, DAD, WALL },
	{ CB_CAST, WOMAN, BY_X, BY_Y }, { CB_TURN, WOMAN, LEFT },
	{ CB_PAN, CORNER_X, CORNER_Y, 0 },
	{ CB_WALL, WALL_ONE },
	{ CB_TYPE, DAD, LONG },
	{ CB_HOUR, READ_FIRST_HOUR },
	{ CB_LIGHT, 60 },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_PROMISED },
	{ CB_WAIT, 20 },
	{ CB_TYPE, DAD, 0 },
	{ CB_SOUND, BN6_SOUND_APPEAR },
	{ CB_PAGE, PAGE_TYPED },
	{ CB_WAIT, 80 },
	{ CB_ROWS, 1 }, { CB_WAIT, 184 },
	{ CB_ROWS, 2 }, { CB_WAIT, 214 },
	{ CB_ROWS, 3 }, { CB_WAIT, 124 },
	/* (over his shoulder, while he talks to her) */
	{ CB_ROWS, 4 },
	{ CB_SAY, SAY_FIVE_MINUTES },
	{ CB_GONE },
	{ CB_WAIT, 110 },
	{ CB_PAGE, PAGE_NONE },
	{ CB_WAIT, 24 },
	{ CB_SOUND, BN6_SOUND_FAR_RUMBLE },
	{ CB_SHAKE, 50, 1 },
	{ CB_WAIT, 40 },
	{ CB_TURN, DAD, RIGHT },
	{ CB_WAIT, 40 },
	{ CB_DARK, 40 },

	/* and today: it is gone, so somebody has it. And he asks at last. */
	ALL_OF_THEM,
	{ CB_TURN, DAD, OUT },
	{ CB_TURN, MAN, LEFT },
	{ CB_TURN, WOMAN, RIGHT },
	{ CB_WALL, WALL_NOBODY, WHOLE },
	{ CB_LIGHT, 40 },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_WATCH_HIM },
	{ CB_WAIT, 20 },
	{ CB_TURN, MAN, OUT },
	{ CB_HOP, MAN },
	{ CB_SAY, SAY_TOOK_YOURS },
	{ CB_WAIT, 60 },
	{ CB_TURN, DAD, WALL },
	{ CB_WAIT, 30 },
	{ CB_SAY, SAY_WHO_STARTS },
	{ CB_WAIT, 16 },
	{ CB_TURN, MAN, LEFT },
	{ CB_SAY, SAY_SHE_DOES },
	{ CB_TURN, WOMAN, RIGHT }, { CB_HOP, WOMAN },
	{ CB_SAY, SAY_HE_DOES },
	/* (they look at each other. Then at that) */
	{ CB_WAIT, 90 },
	{ CB_TURN, WOMAN, WALL },
	{ CB_WAIT, 14 },
	{ CB_TURN, MAN, WALL },
	{ CB_WALL, WALL_STARTED },
	{ CB_WAIT, 420 },
	{ CB_DARK, 60 },
	{ CB_END },
};

/* A page for every area of MegaMan's log, and one that is none of his. The
 * two at home are on the line, and Lan says thank you for something that
 * was never sent. */
static const CampBeat album[] = {
	ALL_OF_THEM,
	{ CB_SONG, SONG_HOME },
	{ CB_WALL, WALL_ALBUM },
	{ CB_LIGHT, 50 },
	{ CB_WAIT, 20 },
	{ CB_CLOSE, 1 },
	{ CB_WAIT, 390 },
	{ CB_SAY, SAY_EVERYWHERE },
	{ CB_WAIT, 20 },
	{ CB_SAY, SAY_HIS_LOG },
	{ CB_WAIT, 14 },
	{ CB_SAY, SAY_ACDC },
	{ CB_FADE, 120 },
	{ CB_WAIT, 60 },
	{ CB_SAY, SAY_GREY_PAGE },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_NOT_MY_LOG },
	{ CB_WAIT, 120 },
	{ CB_CLOSE, 0 },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_SENT_US },
	{ CB_SONG, CAMP_HUSH }, { CB_WAIT, 50 },
	{ CB_TURN, DAD, OUT }, { CB_WAIT, 20 },
	{ CB_SAY, SAY_DID_NOT_SEND },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_YOU_SAID },
	{ CB_WAIT, 70 },
	{ CB_TURN, MAN, OUT }, { CB_HOP, MAN },
	{ CB_SAY, SAY_BAIT },
	{ CB_WAIT, 30 },
	{ CB_TURN, WOMAN, RIGHT },
	{ CB_SAY, SAY_PATCHES_UP },
	{ CB_TURN, MAN, LEFT },
	{ CB_WAIT, 130 },
	{ CB_DARK, 60 },
	{ CB_END },
};

/* It climbs all through this one, and nothing they do is any of it. The
 * phone on the wall has what the man called after his Navi that night. */
static const CampBeat rises[] = {
	ALL_OF_THEM,
	{ CB_SONG, SONG_CRISIS },
	{ CB_ALARM, RED },
	{ CB_WALL, WALL_RISES },
	{ CB_DEEP, 34 },
	{ CB_DEEP, 31, 150 },
	{ CB_LIGHT, 40 },
	{ CB_WAIT, 100 },
	{ CB_HOP, MAN },
	{ CB_DEEP, 30, 60 },
	{ CB_SAY, SAY_IT_MOVES },
	{ CB_DEEP, 23, 600 },
	{ CB_TYPE, WOMAN, 120 },
	{ CB_WAIT, 60 },
	{ CB_SONG, CAMP_HUSH },
	{ CB_ALARM, 0 },
	THE_PHONE,
	{ CB_TURN, WOMAN, OUT }, { CB_TURN, CLERK, LEFT },
	THE_PHONE,
	{ CB_SAY, SAY_SCARE_ME },
	{ CB_WAIT, 50 },
	{ CB_TURN, WOMAN, RIGHT }, { CB_WAIT, 40 },
	{ CB_TURN, MAN, OUT }, { CB_WAIT, 20 },
	{ CB_SAY, SAY_THATS_ME },
	{ CB_WAIT, 40 },
	{ CB_SAY, SAY_ONE_AREA },
	{ CB_WAIT, 40 },
	{ CB_TURN, WOMAN, WALL },
	{ CB_WAIT, 30 },
	{ CB_SONG, SONG_CRISIS },
	{ CB_ALARM, RED },
	{ CB_SAY, SAY_HOW_MANY },
	{ CB_DEEP, 17, 360 },
	{ CB_TURN, MAN, LEFT }, { CB_HOP, MAN },
	{ CB_SAY, SAY_SHUT_IT_OFF },

	/* the one it has caught before */
	{ CB_WALK, HIM, HIS_KEYS_X, HIS_KEYS_Y },
	{ CB_WAIT, 30 },
	{ CB_FADE, 100 },
	{ CB_THERE },
	{ CB_TURN, HIM, WALL },
	{ CB_WAIT, 50 },
	{ CB_SAY, SAY_WANTS_ME },
	{ CB_DEEP, 12, 300 },
	{ CB_WALK, DAD, HIS_KEYS_X, BEHIND_Y },
	{ CB_THERE },
	{ CB_TURN, DAD, WALL },
	{ CB_WAIT, 30 },
	{ CB_SAY, SAY_NOT_ALONE },
	{ CB_WAIT, 130 },
	{ CB_DARK, 60 },
	{ CB_END },
};

const CampBeat *camp_unknown_beats(int scene) {
	return scene == CAMP_TYPED ? typed : scene == CAMP_ALBUM ? album : scene == CAMP_RISES ? rises : NULL;
}

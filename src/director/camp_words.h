/* What is said at Dr. Hikari's base camp (camp.h), and what its screens
 * read: every word of the story's scenes, camp_words.c. */
#ifndef CW_CAMP_WORDS_H
#define CW_CAMP_WORDS_H

/* The lines, in the order they are heard: talk.h's boxes, S the man in the
 * white coat, F the woman with him, 1 his Navi, Z Lan asleep */
enum CampLine {
	/* the opening */
	SAY_BREAKFAST, SAY_DOCTOR, SAY_TWO_AREAS, SAY_SAME_PROGS, SAY_SAME_WARPS, SAY_PATHS, SAY_SENDING, SAY_KEEP_OUT,
	SAY_ANSWER, SAY_HES_OUT, SAY_MADE_IT, SAY_WHICH, SAY_I_AM, SAY_CUT_IT, SAY_NO, SAY_ON_THE_FLOOR, SAY_ALL_RIGHT, SAY_ALL_DARK, SAY_TOOK_HIM, SAY_GET_BACK,
	SAY_SAME_NAME, SAY_MY_SON, SAY_HIS_NAVI, SAY_WONT_ASK,
	/* ... and Lan's room, at six */
	SAY_WAKE_UP, SAY_FIVE_MORE, SAY_LAN, SAY_IT_IS_SIX, SAY_COPYING, SAY_EVERYONE, SAY_REACH_IT, SAY_LEAVE_IT, SAY_WHAT_STAYS, SAY_FROM_PC,
	/* the first homecoming */
	SAY_ONE_AGAIN, SAY_HES_HOME, SAY_MY_BOYS, SAY_NOBODY_THERE, SAY_WHICH_SAYS, SAY_LET_GO, SAY_WHAT_NOW, SAY_CHAUD,
	/* the evening, at the lab and at home */
	SAY_GO_HOME, SAY_YESTERDAY, SAY_ONE_NIGHT, SAY_ALL_DAY, SAY_LATE_AGAIN, SAY_HES_FINE, SAY_MAYL, SAY_A_MINUTE,
	SAY_HOME_YET, SAY_NOT_YET, SAY_NOT_WAITING, SAY_NOT_TIRED, SAY_GOOD_NIGHT,
	/* the night before the Nest */
	SAY_BACKUP, SAY_CHECK_AGAIN, SAY_THIRD_TIME, SAY_HUNDRED, SAY_FIRST, SAY_DINNER, SAY_NEVER_HOME,
	/* MegaMan's first deletion */
	SAY_GONE, SAY_NO_ANSWER, SAY_HOW_HOME, SAY_NOT_AGAIN, SAY_HOME_SAFE, SAY_GOOD, SAY_MOVED, SAY_NOTHING,
	/* the short net won */
	SAY_IT_STOPPED, SAY_SLEEP, SAY_IS_HE_THERE, SAY_WHO, SAY_HEAR_ME, SAY_GROWL,
	/* the endless net: two of them, and what the second one does; */
	SAY_TWO_SIGNALS, SAY_TELL_THEM, SAY_WHEN_SURE, SAY_SECOND_MOVES, SAY_LOOKING, SAY_LOOKS_FOR_HIM,
	/* ... what won't come off the display, */
	SAY_COME_OFF, SAY_NEW_GLASS, SAY_DUST, SAY_BIGGER,
	/* ... MegaMan deleted there, and he waits where he fell; */
	SAY_ALREADY, SAY_WHO_STARTED, SAY_STANDS, SAY_WHAT_FOR, SAY_CALLING, SAY_BOTH_BACKUPS, SAY_BOTH_HOME,
	/* ... and he's home */
	SAY_AT_LANS, SAY_HERE_HE_COMES, SAY_A_BODY, SAY_HEAVY, SAY_HIS_NAME, SAY_STILL_DAD,
	SAY_REMEMBERS, SAY_THAT_BATTLE, SAY_SINCE_WHEN, SAY_SAY_SO, SAY_WHO_COPIES, SAY_LOOKED,
	/* what calls down there since: the page he was at that night; */
	SAY_SOMEBODY, SAY_OF_MINE, SAY_PROMISED, SAY_FIVE_MINUTES, SAY_WATCH_HIM, SAY_TOOK_YOURS, SAY_WHO_STARTS, SAY_SHE_DOES, SAY_HE_DOES,
	/* ... everywhere MegaMan has ever been; */
	SAY_EVERYWHERE, SAY_HIS_LOG, SAY_ACDC, SAY_GREY_PAGE, SAY_NOT_MY_LOG, SAY_SENT_US, SAY_DID_NOT_SEND, SAY_YOU_SAID, SAY_BAIT, SAY_PATCHES_UP,
	/* ... and it comes up */
	SAY_IT_MOVES, SAY_SCARE_ME, SAY_THATS_ME, SAY_ONE_AREA, SAY_HOW_MANY, SAY_SHUT_IT_OFF, SAY_WANTS_ME, SAY_NOT_ALONE,
	/* ... and has stopped, and they ring before anybody is up; */
	SAY_IS_LAN_UP, SAY_LET_IT, SAY_IT_STANDS, SAY_THE_WORD, SAY_ASK_IT,
	/* ... and it's at the door */
	SAY_AT_THE_DOOR, SAY_LIKE_THAT_NIGHT, SAY_CUTTING_IT, SAY_LEAVE_OPEN, SAY_SORRY_LATE, SAY_I_HEAR_YOU, SAY_ITS_GOOD, SAY_YOUR_LAMP,
	/* ... and what it draws of that first night */
	SAY_IT_DRAWS, SAY_WAS_ASLEEP, SAY_OLD_HOUSE, SAY_ADDRESS, SAY_THAT_WAS_YOU, SAY_IT_IS_SIR, SAY_MINES_MINE, SAY_SHUT_THE_DOOR, SAY_IS_THAT_IT, SAY_NOT_UNKNOWN,
	/* ... and that night once more, with another end, and the morning after it; */
	SAY_THE_TOWN, SAY_HER_LINE, SAY_LOOK, SAY_LIGHTS_ON, SAY_IM_GOING, SAY_IN_THE_KITCHEN, SAY_IM_UP, SAY_ITS_SMOKING, SAY_IS_IT_BREAKFAST, SAY_IT_IS, SAY_OVERSLEPT,
	/* ... and the last of it */
	SAY_ASLEEP, SAY_WHICH_ONE,
	/* before each friend's job: Roll, GutsMan, Glide, Mick's Navi, Tab's (friends.h's order); */
	SAY_FOR_ROLL, SAY_FOR_GUTS, SAY_FOR_GLIDE, SAY_FOR_MICK, SAY_FOR_TAB,
	/* ... and in one of those, with a clean display, something first */
	SAY_CAME_OFF, SAY_OTHER_SLEEVE,
	/* and as he wakes from a nap: a line of the scene he dreamt, and once who told him all that */
	SAY_MUMBLES, SAY_TOLD_BY,
	CAMP_LINES
};
/* NULL: nothing to say this time */
const char *camp_line(int line);

/* The screens' own words */
enum CampRead {
	READ_AREA, READ_NAVI,
	READ_MADE, READ_YEARS, READ_PROGS, READ_WARPS, READ_PATHS,
	READ_FILES, READ_SIGNED, READ_PAIR,
	READ_FIRST_HOUR, READ_THAT_NIGHT, READ_NO_END_YET, READ_SIX,
	READ_NAME, READ_ENDING, READ_SIGNAL, READ_LOST, READ_NO_END, READ_UNKNOWN, READ_ITS_NAME,
	READ_NEW, READ_NAME_OF, READ_TELL, READ_LISTENS, READ_THINKS, READ_STARTS,   /* (the page he was at that night, */
	READ_WATCH, READ_BRING, READ_THIRD,   /* and what he wrote on it: '|' its next line; */
	READ_REST, READ_DONE, READ_FIVE,   /* the end of the third, much later; */
	READ_NIGHT, READ_ASLEEP,   /* and one more, the last) */
	READ_STARTED, READ_BY,
	READ_THE, READ_ENDLESS,   /* (in the letters of capitals.c) */
	READ_SKIP,
	READ_CAMP, READ_DREAMS,   /* (where one is, on the second screen and Discord) */
	CAMP_READS
};
const char *camp_word(int word);
/* The old files, first to last. */
#define CAMP_FILES 5
const char *camp_file(int k);

#endif

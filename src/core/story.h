/* How far the base camp's story is told (docs/game/base-camp.md,
 * docs/game/unknown-caller.md): its scenes and what else of it the profile
 * keeps, for whoever has a word on it, on a layer or in town. When a scene
 * comes, and what it shows, is the director's (camp.h). */
#ifndef CW_STORY_H
#define CW_STORY_H

#include <stdbool.h>

/* Each is told once a profile, its bit in profile.story by its number: a
 * number once given keeps its scene. */
enum CampScene {
	CAMP_NONE,
	CAMP_OPENING,      /* before the first dive: the copy, the old files, and Lan called out of bed */
	CAMP_FIRST_HOME,   /* an act won: one of the two areas goes dark */
	CAMP_LATE,         /* the evening: Dad alone with it, and Lan at his window */
	CAMP_LAST_NIGHT,   /* the night before the Nest */
	CAMP_FELL,         /* MegaMan's first deletion: the backup */
	CAMP_ENDING,       /* the short net won: the count reaches the end */
	CAMP_TWO_SIGNALS,  /* the endless net: an act won, */
	CAMP_ONE_MOVES,    /* ... later, */
	CAMP_CALLING,      /* MegaMan deleted there: the other one waits where he fell */
	CAMP_FOR_FRIEND,   /* before each friend's job, FRIEND_COUNT of them (friends.h) */
	CAMP_HE_IS_HOME = CAMP_FOR_FRIEND + 5,   /* the other MegaMan brought home (other_mega.h) */
	CAMP_WINDOW,       /* Lan at his window, the end of the evening's: alone for whoever had it before that was there */
	CAMP_DUST,         /* the short net won: the man at a spot on the display, with his sleeve */
	/* and from the first call the other MegaMan has made from the lab on, a step a dive: */
	CAMP_TYPED,        /* what Dr. Hikari was at that night, before the ground shook */
	CAMP_ALBUM,        /* everywhere MegaMan has ever been, and a page that is not his */
	CAMP_RISES,        /* something comes up, and nobody may shut off what brings him home */
	CAMP_STOPPED,      /* a run begins before anybody is up: it has stopped, and stands there */
	CAMP_DOOR,         /* it is at the lab's door with all of the Net, and Dr. Hikari ends his sentence */
	CAMP_DREW,         /* at that dive's end: it draws the night it began, and Lan has come up to see it */
	CAMP_BREAKFAST,    /* a run begins: that night once more, and this time Dr. Hikari goes home */
	CAMP_SHH,          /* and at a dive's end, the last of them: it's asleep */
	CAMP_SCENES,
	/* and two the profile keeps nothing of (docs/game/dream-land.md): */
	CAMP_NAP = CAMP_SCENES,   /* Lan lies down in the middle of the day, */
	CAMP_DREAMS               /* ... and where he is then, until he wakes */
};
bool story_told(int scene);

/* What else of it the profile keeps, a bit each of its story_more: a number
 * once given keeps its thing. */
enum CampNote {
	NOTE_GIFT,      /* the first layer's Mr.Prog had a gift for MegaMan, */
	NOTE_PATCHED,   /* ... and one down there patched him up */
	NOTE_THANKED,   /* Lan has thanked his dad for one of them (home_calls.c) */
	NOTE_FILED,     /* and the Archiver knows of no gift he sent */
	NOTE_HAND,      /* the battle the other MegaMan was found in was a Navi's: he raised his hand (other_words.h) */
	NOTE_YOUR_DAD,  /* on a layer, in his voice: "It's your dad!" (layer_story.c), */
	NOTE_DINNER,    /* ... and that somebody's dinner is getting cold */
	NOTE_SAID_SO,   /* Lan's dad has said what he knows of it (town.h's TOWN_CALL_SCARED) */
	NOTE_BOTTOM,    /* and what growls at the bottom is a page of MegaMan's own */
	NOTE_MET,       /* whoever came up has been met, and what was said after it is read (boss_caller.c), */
	NOTE_SCARED,    /* ... and had deleted MegaMan before that */
	NOTE_SITTER,    /* Lan and MegaMan have it from his dad what it is (home_calls.c), */
	NOTE_NAMED,     /* ... and it has a name (layer_story.c) */
	NOTE_WAVED,     /* MegaMan has seen what that raised hand was (town.h's TOWN_CALL_WAVED), */
	NOTE_CAUGHT,    /* ... and the other one what had been after him as he fell (layer_story.c) */
	NOTE_FETCHED,   /* and the Archiver who comes for the gifts (archive_intro.c) */
	NOTE_GOING,     /* it is at work on tomorrow's Net, and nobody goes down alone (town.h's TOWN_CALL_GOING), */
	NOTE_BED,       /* ... and there is something under its bed (TOWN_CALL_BED) */
	NOTE_LUCKY,     /* Chaud has heard of the breakfast (duel_words.c), */
	NOTE_PICKED_UP, /* ... Mayl has been rung by it (friend_words.c), */
	NOTE_TOMORROW,  /* ... MegaMan has said "See you tomorrow!" to it (layer_story.c), */
	NOTE_COUNTED,   /* ... and Yai knows of the old address (friend_words.c) */
	NOTE_THING,     /* MegaMan has met what stands on a Glitch layer, */
	NOTE_US,        /* ... has beaten it, and they have wondered who "us" is (layer_story.c), */
	NOTE_SLEEVE,    /* ... and for one scene the lab's display was clean (camp_story.c); */
	NOTE_NOT_THAT,  /* the other MegaMan would rather they walked around it, */
	NOTE_SOMEWHERE, /* ... and Chaud has asked who is in there (layer_story.c) */
	NOTE_TOLD_BY,   /* Lan has it from MegaMan whose light he dreams by (dream_words.h) */
	NOTE_CLOSER = 28   /* two bits, a number: the acts it has come up since it stopped */
};
bool story_noted(int note);

/* The layer it stands on in this run, an act's last: the third act's, in the
 * short net the second's, and for whoever did not get there, or not past it,
 * an act higher on every dive since, up to the first's. As many acts as
 * that; and one more, for the dives after this one. And where it stood as
 * they were first told of it. */
#define STORY_ACTS_CLOSER 2
int story_stands_on(void);
int story_stood_on(void);
int story_closer(void);
void story_comes_closer(void);

/* --dev storytold=N, storynoted=N: ... and these, in a headless run */
extern int story_dev_told, story_dev_noted;

#endif

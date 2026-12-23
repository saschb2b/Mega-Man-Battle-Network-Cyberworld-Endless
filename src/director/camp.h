/* Base camp (docs/game/base-camp.md): Dr. Hikari and the night crew, seen
 * between Lan's dives. A scene is a list of beats (camp_scenes.c, camp_endless.c) played in
 * their lab, and in Lan's room the morning he is called, on BN6's own
 * engine (camp.c), its lines in BN6's chat box (camp_words.c), its light,
 * its screens and the dark drawn over it (camp_wall.c, camp_bed.c,
 * camp_paint.c, camp_terminal.c, camp_nest.c). Which one is due, and what
 * the profile keeps of the story, is camp_story.c's. */
#ifndef CW_CAMP_H
#define CW_CAMP_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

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
	CAMP_SCENES
};

/* How the game gets to a scene, and where the scene leads. */
enum CampWay { CAMP_AT_ONCE, CAMP_FADE, CAMP_BY_EXIT };
enum CampThen { CAMP_TO_ROOM, CAMP_BACK, CAMP_TO_TITLE };

/* `scene` begun: its room installed, the game sent there by `way`, at once
 * (a run's start), after the picture has gone dark, or by the layer's exit.
 * It ends in Lan's room, where MegaMan stood, or on the title. False where
 * it cannot be: the caller goes on as without it. */
bool camp_begin(int scene, int then, int way);
/* A scene is under way (from camp_begin to its end). */
bool camp_playing(void);
/* ... and its room shows. */
bool camp_here(void);
/* A frame of it, after the game's; true while it has the frame. */
bool camp_frame(void);
/* The keys that reach the game in one: START ends its part, the last one
 * the scene. */
uint32_t camp_keys(uint32_t keys);
/* The hour the opening leaves Lan's house and the town at, until the run's
 * first way home: director.h's TOWN_DAWN, 0 where it is over. */
int camp_morning(void);
/* In the state's words: the scene, its beat, the count on the wall, and
 * the scenes the profile has been told. */
void camp_describe(FILE *f);

/* ---- the story (camp_story.c) ---- */

/* Whether this run tells it (one of the title's: no dive of the week's,
 * no typed seed's), and whether `scene` has been told. */
bool camp_story_on(void);
bool camp_story_told(int scene);
/* The scene the run begins with, begun: the opening before a profile's
 * first dive (an older profile looks back on that night), or an ending
 * quit halfway. False where none is due. */
bool camp_story_start(void);
/* What Dad's call as the run begins is about (town.h's TOWN_CALL_*), and
 * that it was said. */
int camp_story_call(void);
void camp_story_called(int call);
/* Home, the run saved there and its words said: the scene of the visit,
 * once; true where one begins. */
bool camp_story_home(void);
/* ... one was, at this visit */
bool camp_story_visited(void);
/* What else of the story the profile keeps, a bit each of its story_more:
 * a number once given keeps its thing. Whether it has been, and that it has
 * now, in a run that tells the story. */
enum CampNote {
	NOTE_GIFT,      /* the first layer's Mr.Prog had a gift for MegaMan, */
	NOTE_PATCHED,   /* ... and one down there patched him up */
	NOTE_THANKED,   /* Lan has thanked his dad for one of them (home_calls.c) */
	NOTE_FILED,     /* and the Archiver knows of no gift he sent */
	NOTE_HAND       /* the battle the other MegaMan was found in was a Navi's: he raised his hand (other_words.h) */
};
bool camp_story_noted(int note);
void camp_story_note(int note);
/* MegaMan leaves the layer he stands on for a deeper one, its objects and
 * flags as he leaves it: what he met there is noted. */
void camp_story_left(void);
/* Lan has promised the other MegaMan to come and get him (echo_words.c,
 * the endless net's layer 22): the profile keeps it, for what comes of it
 * (docs/game/both-of-them.md). The first time home after that MegaMan asks
 * about him (home_words.c): whether it is due, and that he did. */
void camp_story_promised(void);
bool camp_story_asks(void);
void camp_story_asked(void);
/* Once he is home, whoever calls down there is somebody else
 * (other_mega.h's other_voice): whether they have heard it before, and
 * that they have now. */
bool camp_story_voice(void);
void camp_story_voiced(void);
/* The run just ended, by a deletion or on the short net's last exit: true
 * where a scene comes before the title's summary. After a deletion the
 * game is booted again for it first (director.h's director_camp_boots). */
bool camp_story_fell(void);
bool camp_story_won(void);
/* Whether the short net's win leads on to the ending: its last words on the
 * map leave out what the ending says (story_words.c). */
bool camp_story_ends(void);
#endif

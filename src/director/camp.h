/* Base camp (docs/game/base-camp.md): Dr. Hikari and the night crew, seen
 * between Lan's dives. A scene is a list of beats (camp_scenes.c, camp_endless.c,
 * camp_unknown.c) played in their lab, and in Lan's room the morning he is called, on BN6's own
 * engine (camp.c), its lines in BN6's chat box (camp_words.c), its light,
 * its screens and the dark drawn over it (camp_wall.c, camp_bed.c,
 * camp_paint.c, camp_album.c, camp_terminal.c, camp_nest.c). Which one is due, and what
 * the profile keeps of the story, is camp_story.c's. */
#ifndef CW_CAMP_H
#define CW_CAMP_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "story.h"   /* (its scenes) */

/* How the game gets to a scene, and where the scene leads. */
enum CampWay { CAMP_AT_ONCE, CAMP_FADE, CAMP_BY_EXIT };
enum CampThen { CAMP_TO_ROOM, CAMP_BACK, CAMP_TO_TITLE, CAMP_TO_DREAM, CAMP_STAYS };

/* `scene` begun: its room installed, the game sent there by `way`, at once
 * (a run's start), after the picture has gone dark, or by the layer's exit.
 * It ends in Lan's room, where MegaMan stood, on the title, or in Dream
 * Land, where Lan has dreamt it (dream_land.h). False where it cannot be:
 * the caller goes on as without it. */
bool camp_begin(int scene, int then, int way);
/* Lan lies down for a nap, from where he stands in his room, and has him
 * back beside his bed once he wakes. */
void camp_nap(void);
/* A scene is under way (from camp_begin to its end). */
bool camp_playing(void);
/* ... and its room shows. */
bool camp_here(void);
/* A frame of it, after the game's; true while it has the frame. */
bool camp_frame(void);
/* The keys that reach the game in one: START ends its part, the last one
 * the scene. */
uint32_t camp_keys(uint32_t keys);
/* ... and after its end: the START that ended it is not the game's either,
 * until it is let go, nor any START or R before the picture is back. */
uint32_t camp_keys_after(uint32_t keys);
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
/* Whether it did, from that scene's end until the title. */
bool camp_story_opened(void);
/* What Dad's call as the run begins is about (town.h's TOWN_CALL_*; asked
 * once a run: where it is that somebody has come closer, they have from
 * here on), and that it was said. And whether a run that begins with a
 * scene in Lan's room has more to say there after it: a power brought for
 * the first time. */
int camp_story_call(void);
bool camp_story_more_to_say(void);
void camp_story_called(int call);
/* Home, the run saved there and its words said: the scene of the visit,
 * once; true where one begins. */
bool camp_story_home(void);
/* Whoever came up has been met and has gone on ahead of them (boss_caller.c):
 * they are at the lab's door next */
bool camp_story_door(void);
/* ... one was, at this visit; or a call from the lab was, which it has
 * no scene after */
bool camp_story_visited(void);
void camp_story_visit(void);
/* Whether Lan has anything to dream of in this run (camp_nap); and whether
 * it is still to be said who tells him all that. */
bool camp_story_dreams(void);
bool camp_story_told_by(void);
/* What else of the story has been (story.h's enum CampNote): whether it
 * has, and that it has now, in a run that tells the story. */
bool camp_story_noted(int note);
void camp_story_note(int note);
/* The one scene, before a friend's job, with a clean display: MegaMan has
 * beaten what stands on a Glitch layer (docs/game/unknown-caller.md, What
 * nobody knows). */
bool camp_story_clean(void);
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

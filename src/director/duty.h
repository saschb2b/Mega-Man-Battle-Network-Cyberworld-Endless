/* What Lan's other four friends do on a dive once MegaMan has met them at
 * work (docs/game/friend-duties/). One is on duty at the entrance of a
 * first floor (patrol.c). Each job is a file of its own, duty_*.c, and
 * fills in a Duty. What they share is here: who is on, what a friend
 * remembers, the way from the question to the thanks (duty_plan.c), a
 * scene over the held game (duty_stage.c) and handing something over
 * (duty_gift.c). */
#ifndef CW_DUTY_H
#define CW_DUTY_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "friends.h"
#include "patrol_crew.h"
#include "reward_pick.h"

/* A scene over the held game: a wipe in, a song of its own, the 240x160
 * picture and the pad, a wipe out. Nothing of the run's goes on meanwhile,
 * and a quit in the middle keeps the run as it stood before it. */
typedef struct {
	/* A frame of it, from the moment the wipe has opened: `press` the keys
	 * down since the last one. Ends with duty_stage_close */
	void (*play)(uint32_t keys, uint32_t press);
	void (*draw)(int x, int y);   /* changes nothing */
	void (*shut)(void);           /* gone from the screen, however it ended: free what the picture took */
	int game, song;               /* 0 BN6's, JUKE_BN5 or JUKE_BN4 (jukebox_text.h), and its song's number there */
	void (*open)(void);           /* or NULL: the song has just begun and the wipe is next, for one that starts
	                               * with a few of its parts (audio_theme_part) */
} DutyStage;

/* The way through a job: they ask, the scene, their words about it, their
 * thanks on the pick's screen, good-bye. B leaves the thanks with them and
 * A asks for it again. A quit before the scene's end is a fresh try, after
 * it a CONTINUE picks up at their words and pays once. */
typedef struct { const char *before, *after; int zenny; } DutyGift;
typedef struct {
	/* Beside them: what they ask, shorter once they have. The rows under
	 * it, two or three, the last one (and B) "not now" */
	const char *(*ask)(bool again);
	const char *const *row;
	int rows;
	/* The row MegaMan took: this layer's game from its start */
	void (*deal)(int row);
	const DutyStage *stage;
	/* The scene has closed: DUTY_WELL, DUTY_SHORT, or DUTY_NEVER where he
	 * left before anything came of it, and can be asked again */
	int (*how)(void);
	/* Their words about it. `back`: after a CONTINUE, or when he comes for
	 * what he left with them */
	const char *(*tell)(int how, bool back);
	/* Their thanks, a pick of up to three. False: nothing to pick, and
	 * `small` instead. `instead`: it takes the place of Mr.Prog's Dive
	 * Gift, so with that one gone it is `small` as well */
	bool instead;
	bool (*offer)(int how, PickOffer *o);
	DutyGift (*give)(int row);
	/* A talk that ends it (duty_gift_frags): true once it is open. Left out
	 * where they have said good-bye in `tell`, so no box closes and opens
	 * in between */
	bool (*small)(int how);
} DutyPlan;

/* A friend's job. Whatever it leaves out stays as it is without one: the
 * picture of them at work, their short chat, nothing at the cafe. */
typedef struct {
	/* The usual way through it. `resume` and `frame` are then the job's own
	 * additions to it, `talk` is not used */
	const DutyPlan *plan;
	/* The layer is made and they stand at its entrance. False: only the
	 * chat here. The same for a CONTINUE: go by run.layer_seed alone. */
	bool (*begin)(Patrol *p);
	/* CONTINUE: the layer's flags are back (LAYER_DUTY_FLAG and what the
	 * won and paid ones say). Not called where nothing is left here. */
	void (*resume)(Patrol *p);
	/* A beside them, or the reunion's last box closed: open the next box
	 * (duty_ask, talk_start), true once it is */
	bool (*talk)(Patrol *p);
	/* A frame on the map with nobody talking and no card up, at work
	 * (MISSION) and once they have left (AWAY). A stage that has closed is
	 * first seen here too */
	void (*frame)(Patrol *p);
	/* Each frame on the map, before anybody is drawn: where things of its
	 * own stand (patrol_floor_at, patrol_floor_stand) */
	void (*place)(Patrol *p);
	/* The people at the entrance and things of its own, from the back of
	 * the picture to the front (patrol_floor_row). x, y the picture's
	 * corner. Changes nothing */
	void (*draw)(const Patrol *p, int x, int y, bool chat);
	/* Without a `draw`: the face of whoever stands with them now, 0 their
	 * usual company */
	int (*guest)(void);
	void (*describe)(const Patrol *p, FILE *f);
	/* What they tell at the cafe and their operator in town, once after a
	 * job, by how it ended (friendship.duty[who].news and .word: he may
	 * have walked past them since, which is what .last says) */
	const char *(*news)(void), *(*town)(void);
} Duty;
extern const Duty duty_roll, duty_glide, duty_mick, duty_tab;

/* ---- for a job ---- */

/* The layer they are on, never 0 */
uint32_t duty_here(void);
/* Which of `n` stories it is tonight: the next one after each that went
 * well, the same again where the layer has been counted already */
int duty_story(int who, int n);
/* Over: how it ended (DUTY_WELL, DUTY_SHORT) remembered, for the cafe and
 * the town as well. A good one is counted once for a layer */
void duty_ended(int who, int how);
/* They leave, and nothing more is to be had here, CONTINUE or not */
void duty_leave(Patrol *p);
/* One Navi is lost on each half of a trip, the next of patrol_lines.c's
 * twelve who is not home yet: on the phone with Roll or hiding from Mick's
 * Navi on its first floor, out of strength on its second act's, cornered on
 * its third's, where GutsMan is. An index for patrol_passenger_face and
 * the like. */
int duty_lost(void);
/* The friend on duty got through to them, and so they know MegaMan when
 * GutsMan finds them. The friend's number and one, 0 nobody has */
void duty_lost_heard(void);
int duty_lost_voice(void);
/* Whether that one has been brought home, and by GutsMan just now */
bool duty_home(int navi);
void duty_brought_home(int navi);
/* patrol_ask's question without its scenes, and its answer once it has
 * closed: the row, or -1 for the last one and for B */
bool duty_ask(const char *line, int face, int asker, const char *const *option, int n, const char *const *reply);
int duty_answer(void);

/* The stage, for a job without a plan (a plan opens its own), and what
 * its `play` calls */
void duty_stage_open(const DutyStage *s);
void duty_stage_close(void);
bool duty_stage_up(void);
/* Another song from its top, a win's jingle or a fade (cafe_music.h's
 * results: WON, DRAWN, MISSED) */
void duty_stage_song(int game, int song);
void duty_stage_result(int result);

/* Something handed over on the reward pick's screen, FRIEND DATA. B leaves
 * it with them where the offer says so (PICK_B_LEAVES). duty_gift_row: the
 * row taken, -1 not yet, -2 left with them. duty_gift_give: the words, the
 * thing itself for `zenny` (0 a present) and LAYER_RESCUE_PAID_FLAG, once.
 * False while a box is still open. */
void duty_gift_open(const PickOffer *o);
int duty_gift_row(void);
bool duty_gift_give(int face, const char *before, const char *after, int zenny);
/* A small thanks with no pick, that many BugFrags or 0 for words alone:
 * the same flag, and the Dive Gift is left alone */
bool duty_gift_frags(int face, const char *before, const char *after, int frags);
/* The run's first layer has Mr.Prog's Dive Gift too, and MegaMan takes one
 * of the two: whether he has had it. Giving something sends Mr.Prog off. */
bool duty_gift_gone(void);

/* ---- duty_plan.c, for duty.c ---- */

void duty_plan_begin(void);
void duty_plan_resume(Patrol *p);
bool duty_plan_talk(const DutyPlan *d, Patrol *p);
void duty_plan_frame(const DutyPlan *d, Patrol *p);

/* ---- for patrol.c and patrol_draw.c ---- */

/* Who is at the entrance of `floor`, -1 nobody */
int duty_shift(int floor);
void duty_begin(Patrol *p);
void duty_resume(Patrol *p);
void duty_left(const Patrol *p);
bool duty_talk(Patrol *p);
void duty_frame(Patrol *p);
void duty_place(Patrol *p);
bool duty_draw(const Patrol *p, int x, int y, bool chat);
int duty_guest(const Patrol *p);
void duty_describe(const Patrol *p, FILE *f);
/* A new layer, or the scene left: no gift or stage of the last one */
void duty_gift_forget(void);

#endif

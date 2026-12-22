#ifndef CW_PATROL_CREW_H
#define CW_PATROL_CREW_H

#include <stdbool.h>
#include <stdio.h>
#include "den_motion.h"
#include "friends.h"

enum { GONE, WAITING, PICK_END, EXERCISE, COUNTING, BEND, JOINING, ESCORT, LEAVING, LINKING, ARRIVING,
	ON_DUTY, DUTY_CHAT, SIGN_OFF,
	/* a lost Navi cornered on the way down (patrol_rescue.c) */
	TRAPPED, BATTLE, FREED, THANKING, REWARD,
	/* the job of whoever is on duty, and what stays once they have left (duty.h) */
	MISSION, AWAY };
enum { JUNIOR_MET = 1, JUNIOR_GUNNER = 23 }; /* Gregar families, as on the BtlrCard */
enum { HAMMER_HIT = 31, HAMMER_END = 54, TRANSFER_TICKS = 36, COME_TICKS = 24 };
/* Who stands where in Patrol.spot: GutsMan or the friend on duty, the
 * lost Navi or whoever is with the friend, then a virus on either side */
enum { LEAD, GUEST, VIRUS, PATROL_MOST = VIRUS + 2 };

typedef struct {
	int scene, age, tick, side, sign;
	int come;                           /* ticks until they have materialized, after the last run's call */
	int gx, gy, z;                      /* the panel to walk up to, the floor's height */
	SDL_Point spot[PATROL_MOST], at[PATROL_MOST], me;   /* each one's feet in the world and on the picture; MegaMan's */
	int people, close;                  /* how many stand there, and who A would talk to */
	SDL_Point in;                       /* where MegaMan stands once he has arrived */
	int foe, swing, story, who;
	int hammer;                         /* the way GutsMan swings: -1 left, 1 right */
	bool tried, won, near, visible, seen, swung, hit;
	bool rescue;                        /* the Navi here is cornered: a real fight and a chip */
	bool job, quiet, go;                /* the friend on duty has a job here (duty.h); nobody to talk to just now; on with it without another A */
	int aim;                            /* the virus his question's cursor is on, -1 none */
	uint32_t seed;                      /* the run and layer they stand on */
	int depth;
	DenMotion virus[2];                 /* the two flanks, and the version each is in */
	int form[2];
} Patrol;

/* patrol.c's: a panel free for somebody, no service within the square
 * root of `near` panels, and GutsMan's question. `ask`
 * says `line` and offers `option`, whose row duty_answer gives; the
 * last row (and B) goes back on it unless `reply` answers every row. */
bool patrol_vacant(int x, int y, int near);
/* MegaMan can still go every way with those people on that floor */
bool patrol_passable(const Patrol *p, int level);
bool patrol_ask(const char *line, int face, int asker, const char *const *option, int n, const char *const *reply);

/* The rescue on the first floors of the third and sixth acts */
bool patrol_rescue_begin(Patrol *p);
bool patrol_rescue_ask(Patrol *p);
void patrol_rescue_fight(Patrol *p);
void patrol_rescue_over(Patrol *p, bool won);
void patrol_rescue_resume(Patrol *p);
void patrol_rescue_left(const Patrol *p);
void patrol_rescue_frame(Patrol *p);
void patrol_rescue_describe(const Patrol *p, FILE *f);

/* patrol_words.c */
const char *patrol_invite(bool again);
const char *patrol_waits(void);
const char *patrol_result(int end, int side);
/* `voice`: who got through to them further up (duty_lost_voice) */
const char *patrol_alarm(int story, bool deep, bool ran, int voice);
const char *patrol_freed(int story, bool pick);
const char *patrol_freed_again(bool pick);
const char *patrol_present(bool punch);
const char *patrol_until_then(void);

/* patrol_lines.c: who gets lost, in the order they turn up */
enum { PATROL_PASSENGERS = LOST_NAVIS };
int patrol_passenger_face(int story);
const char *patrol_passenger(int story);
const char *patrol_plea(int story);
const char *patrol_regards(int story);

void patrol_hammer_draw(const Patrol *p);
void patrol_crew_draw(const Patrol *p);
/* ... and its parts for a job with a picture of its own (duty.h): the
 * friend on duty at work, as when there is none, and somebody arriving or
 * leaving in BN6's beam, `t` of its 20 frames in (not there yet: standing) */
void patrol_work_draw(const Patrol *p, int x, int y, bool chat);
void patrol_beam_draw(int face, int pose, int x, int y, int t, bool arriving);

#endif

/* Lan's mother in his house, and his father at its table on a run's last
 * night and one morning (docs/world/home/mom.md): BN6's own characters as its own NPCs,
 * whose scripts the engine moves between frames. She has chores about the
 * house, others at each hour of the run's day, and walks from one to the
 * next. What they say is the director's (src/director/home_mom.c), which
 * a flag tells that A was pressed at them. */
#ifndef CW_MOM_H
#define CW_MOM_H

#include <stdbool.h>

#include "mapslot.h"   /* NpcList */

/* A pressed at her, at him: two of the Net Square's own flags, which mean
 * nothing at home (its RAM is thrown away on the way back) */
enum { MOM_FLAG = 0x1480, DAD_FLAG = 0x1481 };

typedef enum {
	MOM_SINK, MOM_WINDOW, MOM_PLANT, MOM_TV,           /* a morning */
	MOM_FRIDGE, MOM_SHOES, MOM_PICTURE,                /* ... an afternoon */
	MOM_STOVE, MOM_COUNTER, MOM_DOOR,                  /* ... an evening: she cooks, and listens for her husband */
	MOM_DINNER,                                        /* ... and the night he is home */
	MOM_WATCHING,                                      /* his keynote, which the TV recorded */
	MOM_CHORES
} MomChore;

enum { MOM_MORNING, MOM_AFTERNOON, MOM_EVENING, MOM_NIGHT, MOM_BREAKFAST /* the one morning he is home: he has made it */, MOM_HOURS };

/* The house as Lan finds it from now on: the hour (his father home at
 * night, and for breakfast: said before mom_indoors), and whether she
 * watches the keynote. */
void mom_day(int hour, bool watching);
/* Them among the people of map (group, number), where that is the house. */
void mom_indoors(NpcList *npcs, int group, int number);
/* A frame of the house: they go on, or, spoken with, stand and face Lan. */
void mom_frame(bool spoken_with);
/* Lan is elsewhere: she goes about it anew when he comes in. */
void mom_away(void);
/* That breakfast is a scene (camp.h): one of them, or a Lan of its own, at
 * world (x, y), `z` above the floor, as animation `anim` until told again. */
enum MomCast { MOM_HERSELF, MOM_HUSBAND, MOM_SON };
void mom_scene_set(int who, int x, int y, int z, int anim);

/* What she is at or on her way to, and whether she walks; where she is. */
MomChore mom_chore(bool *walks);
void mom_place(int *x, int *y);
/* The way to her from world (x, y), one of the pad's eight: 0 up in the picture, then clockwise. */
int mom_towards(int x, int y);
bool mom_husband_home(void);

#endif

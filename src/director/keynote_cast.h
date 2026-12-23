/* The people of SciLab's keynote (docs/game/keynote.md): BN6's own
 * characters as its own NPCs in the hall (src/map/hall_map.h), whose
 * scripts the show moves between frames. Everything is in world units and
 * the game's facings (0 up the picture, then clockwise in eighths). */
#ifndef CW_KEYNOTE_CAST_H
#define CW_KEYNOTE_CAST_H

#include <stdbool.h>
#include <stdint.h>

#include "looks.h"
#include "mapslot.h"

/* On the stage, then in the hall, who has a part up there first: BN6 keeps
 * 16 NPCs on a map at most and gives a picture's sprites 15 colour sets,
 * in this order, so whoever goes without is at the picture's foot */
enum {
	CAST_DAD, CAST_MEGAMAN, CAST_VIRUS,
	CAST_HEEL, CAST_PROG_TOO, CAST_MICK, CAST_ELDER,
	CAST_MAYL, CAST_DEX, CAST_YAI, CAST_CHAUD, CAST_MOM, CAST_PROG, CAST_WILY, CAST_ROLL, CAST_SCIENTIST,
	CAST_COUNT,
	CAST_HALL = CAST_HEEL,          /* the first who sits in the hall */
};
_Static_assert(CAST_COUNT <= 16, "BN6's overworld NPC objects");

/* Their scripts, into `npcs` and the map's space (mapslot_hall): false where they do not fit */
bool cast_make(NpcList *npcs);
/* A frame of everybody's course, written to the game */
void cast_frame(void);

typedef struct { int16_t x, y, z; } CastPlace;
CastPlace cast_place(int who);
CastPlace cast_seat(int who);
/* Which way who sits there looks: at the stage */
int cast_seat_facing(int who);
/* The one whose face speaks (text.h's FACE_*), -1 nobody of theirs */
int cast_of_face(int face);

/* There at once; or on foot over `n` places (CAST_LEGS at most), `speed`
 * in 16ths of a unit a frame: a step up or down on the way is a hop */
enum { CAST_LEGS = 4 };
void cast_put(int who, CastPlace to);
void cast_walk(int who, const CastPlace *to, int n, int speed);
void cast_pace(int who, const CastPlace *to, int n, int speed);   /* ... over them again and again */
bool cast_walks(int who);
void cast_show(int who, bool on);
void cast_turn(int who, int facing);
/* The sprite's animation `anim` till another turn, walk or pose; -1 its standing one */
void cast_pose(int who, int anim);
/* `times` hops of `high` pixels, from `wait` frames on */
void cast_hop(int who, int high, int times, int wait);
/* From `high` pixels up down onto the floor it stands on, with a bounce */
void cast_drop(int who, int high);
/* The light on them, 0 to HALL_LIT: with none BN6's own darkening of a sprite */
void cast_light(int who, int level);
/* Another of BN6's sprites from here on (`sprite` of `list`: 6 its people and Navis, 7 its objects), or its own again */
void cast_dress(int who, int list, int sprite);
void cast_virus(int who);        /* a Mettaur */
void cast_undress(int who);
/* MegaMan as BN6's net sends him: the beam, then he stands there; another
 * operator's in `look` (NULL: BN6's MegaMan himself) */
void cast_beam_in(int who, const Look *look);
void cast_beam_out(int who);

#endif

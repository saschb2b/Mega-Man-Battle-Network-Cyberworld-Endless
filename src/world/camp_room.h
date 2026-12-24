/* Dr. Hikari's base camp (docs/game/base-camp.md): his lab at SciLab
 * (sci_lab.h), standing in for a room of the Cyber Academy's while a scene
 * between dives plays in it. No one but the scene's own people is there. */
#ifndef CW_CAMP_ROOM_H
#define CW_CAMP_ROOM_H

#include <stdbool.h>
#include <stdint.h>

/* ResearchLab1 (bn6f constants/enums/GameAreas.inc): nothing in BN6 moves
 * its tiles or colours (docs/rom/world.md), and no run goes there */
enum { CAMP_GROUP = 0x02, CAMP_NUMBER = 0x09 };

#define CAMP_CAST 7
enum { CAMP_PEOPLE = 5, CAMP_NAVIS, CAMP_THINGS };   /* BN6's sprite lists: the real world's people, the Navis, what stands about */
/* One of the scene's people: sprite `sprite` of `list` at world (x, y),
 * standing as animation `anim` (facings 1 +x, 3 +y, 5 -x, 7 -y; walking 8
 * more, running 16; Dr. Hikari's own past those in xpeople.h). Of the
 * people 0x25 is Dr. Hikari and 0x35 one of SciLab's staff, each with the
 * head that is his. */
typedef struct { int list, sprite, x, y, anim; } CampActor;

/* The room built for `hour` (home_hour's), `drawn` with what hangs on its
 * wall since (sci_lab.h), with the `n` people of `cast`. False where it
 * could not be. */
bool camp_room_install(int hour, bool drawn, const CampActor *cast, int n);
/* Whether the game stands there. */
bool camp_room_here(void);
/* Each frame there: no trigger on its floor leads anywhere. */
void camp_room_frame(void);
/* Actor `who` of the cast installed last: animation `anim`, its first
 * where it has no such one, at world (x, y), `z` above the floor. */
void camp_actor_set(int who, int x, int y, int z, int anim);
/* Whether nobody in the room was told an animation he hasn't (a headless
 * run's state). */
bool camp_room_poses(void);

#endif

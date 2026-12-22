/* Dr. Hikari's base camp (docs/game/base-camp.md): two of BN6's own rooms
 * at the Cyber Academy, taken over while a scene between dives plays in
 * them. No one but the scene's own people stands there. */
#ifndef CW_CAMP_ROOMS_H
#define CW_CAMP_ROOMS_H

#include <stdbool.h>
#include <stdint.h>

#define CAMP_GROUP 0x02   /* the Academy's maps (bn6f constants/enums/GameAreas.inc) */
enum { CAMP_WAR_ROOM, CAMP_LAB, CAMP_ROOMS };   /* the Teachers' Room, its screen a wall long; the research lab behind it */

#define CAMP_CAST 5
/* One of the scene's people: sprite `sprite` of list 5 at world (x, y),
 * standing as animation `anim` (facings 1 +x, 3 +y, 5 -x, 7 -y; walking 8
 * more). */
typedef struct { int sprite, x, y, anim; } CampActor;

/* `room`'s map taken over with its furniture and the `n` people of `cast`.
 * False where it could not be written. */
bool camp_room_install(int room, const CampActor *cast, int n);
/* The room's map number in CAMP_GROUP. */
int camp_room_map(int room);
/* Whether the game stands on `room`'s map. */
bool camp_room_here(int room);
/* Each frame there: no trigger on its floor leads anywhere. */
void camp_room_frame(void);
/* Actor `who` of the cast installed last: animation `anim`, at world
 * (x, y), `z` above the floor. */
void camp_actor_set(int who, int x, int y, int z, int anim);

#endif

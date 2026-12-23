/* The hall SciLab shows its new PET in (docs/game/keynote.md): a room of
 * ours set from pieces of the player's own maps (hall_draw.h), in the slot
 * of a map no run visits. It stands only while the keynote plays, inside
 * rom_undo.h's visit.
 *
 * World (0, 0) is the stage's middle. The stage is a square a step above
 * the floor, its near corner towards the camera, and the benches stand in
 * two wings below its two near sides, their backs to the camera. */
#ifndef CW_HALL_MAP_H
#define CW_HALL_MAP_H

#include <stdbool.h>
#include <stdint.h>

#include "mapslot.h"

enum { HALL_GROUP = 3, HALL_NUMBER = 3 };   /* Seaside Town's hall of BN6's own story, no run's */

/* FREE_KEYNOTE_HALL's parts, from its start: the room's tiles, colours and
 * tile map up to HALL_WALLS, its coordinate data (coords.c) up to
 * HALL_FOLK, its people's scripts and its map's lists (mapslot.c) */
enum { HALL_WALLS = 0x18000, HALL_FOLK = 0x20000 };

/* The stage reaches HALL_STAGE from its middle on each side, HALL_RISE above the floor */
enum { HALL_STAGE = 48, HALL_RISE = 16 };
/* The benches' rows, front to back: the left wing's r stands along world y,
 * from y to y + HALL_SEAT * seats, its back at x; the right wing's is its
 * mirror, (-y, -x) for (x, y) */
enum { HALL_ROWS = 3, HALL_SEAT = 32 };
typedef struct { int x, y, seats; } HallRow;
extern const HallRow hall_rows[HALL_ROWS];
/* Where the player waits meanwhile, out of every picture */
enum { HALL_AWAY_X = -196, HALL_AWAY_Y = 196 };

/* The room and `npcs` in it, in the slot; false where it could not be made */
bool hall_map_install(const NpcList *npcs);

/* How bright it is, 0 to HALL_LIT: the house, the stage, and the spot on
 * the stage's middle. The buffer of the game's own it writes is the map's
 * colours, so only while the hall is the map */
enum { HALL_LIT = 256 };
void hall_lights(int house, int stage, int spot);

/* The screen over the stage: HALL_SCREEN_W x HALL_SCREEN_H pixels, each 0
 * to HALL_SCREEN_INKS - 1 of `inks` (BGR555); the tiles that changed since
 * the picture before it, `was` (all 0 as the hall is made), are written */
enum { HALL_SCREEN_W = 128, HALL_SCREEN_H = 56, HALL_SCREEN_INKS = 64 };
void hall_screen(const uint8_t *pixels, const uint8_t *was, const uint16_t *inks);

#endif

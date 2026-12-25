/* Home's indoor places, for the director (home_places.c, docs/world/home/):
 * Lan's house and room, AsterLand, the Cyber Academy's open maps. */
#ifndef CW_HOME_PLACES_H
#define CW_HOME_PLACES_H

#include <stdbool.h>
#include <stdint.h>

/* Which of them map (group, number) is */
enum { HOME_PLACE_NONE, HOME_PLACE_ROOM, HOME_PLACE_HOUSE, HOME_PLACE_ASTER, HOME_PLACE_ACADEMY };
int home_places_at(int group, int number);

/* All of them installed, Lan's PC jacking in to world (x, y) of map
 * (to_group, to_number). False where one cannot be. */
bool home_places_install(int to_group, int to_number, int x, int y);
/* Their shops set again over a CONTINUE's state (aster_land_shops). */
void home_places_shops(void);
/* The name the map's label shows ("AsterLand"); NULL for none of them. */
const char *home_places_name(int group, int number);
/* The way on in one of them from where Lan stands: the PC in Lan's room,
 * the stairs up in his house (past the sofa's end first from in front of
 * it, lan_house_way), elsewhere the way out (world units); false for
 * none. */
bool home_places_way(int group, int number, int *x, int *y);
/* Where AsterLand's door is in the town, as Lan comes out of it (the
 * town's world units); false before it is installed. */
bool home_places_aster_front(int *x, int *y);
/* Where Lan's house's front door is, in the house (world units); false
 * elsewhere. */
bool home_places_door(int group, int number, int *x, int *y);
/* Each frame in one of them: the doors it keeps shut. */
void home_places_frame(int group, int number);
/* What A reads from world (x, y) facing `face` (0-7) in one of them where
 * the place answers instead of BN6 (the playing TV and AsterLand's Number Trader); NULL
 * elsewhere (its request board BN6's own Request BBS, request_bbs.c). */
const char *home_places_check(int group, int number, int x, int y, int face, bool tv_playing);
/* Whether A from world (x, y) facing `face` is at Lan's bed, in his room */
bool home_places_bed(int group, int number, int x, int y, int face);
/* Whether A from world (x, y) facing `face` talks to a keeper across a
 * counter in one of them (AsterLand's clerk and SubChip seller), whose
 * talk is script `script` of text archive `archive`. */
bool home_places_counter(int group, int number, int x, int y, int face, uint32_t *archive, int *script);

#endif

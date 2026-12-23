/* What Lan's friends have with them at the entrance: Glide's signs, the
 * rescue pack beside Tab's Navi and what goes into it. Small pictures of
 * our own on the map, their foot in the middle at (x, y). */
#ifndef CW_PATROL_PROPS_H
#define CW_PATROL_PROPS_H

#include <stdbool.h>

enum { SUPPLY_LAMP, SUPPLY_BLANKET, SUPPLY_THERMOS, SUPPLY_CAKE, SUPPLY_NOTE };
enum { PACK_FRONT = 11 };   /* the height of the pack's front */

/* Under the line `floor` it is hidden, on its way into the pack */
void prop_supply(int kind, int x, int y, int floor);
/* The open pack in two halves, what drops in goes between them. With
 * `names` the note everybody has signed hangs out. */
void prop_pack_back(int x, int y);
void prop_pack_front(int x, int y, bool names);
/* A pair of contradictory signs. On the way back Glide has turned the
 * lower one around. */
void prop_signpost(int x, int y, bool fixed, int side);

#endif

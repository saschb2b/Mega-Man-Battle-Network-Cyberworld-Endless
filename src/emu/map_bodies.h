/* What is too far from MegaMan to meet him, kept out of BN6's list of what
 * overlaps what (docs/rom/field-games.md, What overlaps what on the map).
 *
 * Everything on a map that can be met adds its body to BN6_OVERLAPS each
 * frame, and every pair of them is tested. The list holds 32 and drops the
 * rest without a word: MegaMan takes two or three, an NPC two or three,
 * then come the map's objects. BN6's own maps never fill it. A crowded
 * layer's fifteen Navis do, and the area's game's things are no longer
 * there: A in front of a vegetable did nothing (depth 29, seed 2).
 *
 * Whatever a body is asked about, MegaMan or a spot ahead of him is the
 * other half, but for an NPC's next step onto a map object. So a body whose
 * edge lies more than MAP_BODY_NEAR from him, either way, never gets in: a
 * hook at the add routine's entry, on a layer whose area's game has put
 * something down. BN6 keeps its list everywhere else, and its time with it:
 * the pairs go with the square of the list, and a frame that much shorter
 * draws other random numbers (battle_mystery_data.py's prizes). */
#ifndef CW_MAP_BODIES_H
#define CW_MAP_BODIES_H

#include <stdbool.h>

/* World units, a panel and a half: his furthest spot is 8 ahead of him, 8 wide */
#define MAP_BODY_NEAR 48

/* A body dx and dy from MegaMan (world units), its radius: too far to meet him */
static inline bool map_body_far(int dx, int dy, int radius) {
	int x = dx < 0 ? -dx : dx, y = dy < 0 ? -dy : dy;
	return (x > y ? x : y) - radius > MAP_BODY_NEAR;
}

/* The hook, as the core starts (npc_reach_install) */
void map_bodies_install(void);
/* The map it is for, the layer's as it is installed; group -1 none */
void map_bodies_near_only(int group, int number);

#endif

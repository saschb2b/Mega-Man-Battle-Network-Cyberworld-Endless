/* A's reach held to what MegaMan could walk (talk_line.c, issue #1018). */
#ifndef CW_TALK_LINE_H
#define CW_TALK_LINE_H

#include <stdbool.h>

/* BN6's own talking reach, from MegaMan's place to the ring of an object
 * he faces: its facing probe 8 units ahead and 8 wide (0x0809F164,
 * docs/rom/scripts-and-shops.md, Talking reach), before the engine widened
 * it in the Net. */
#define TALK_LINE_BN6_REACH 16

/* Whether MegaMan, at (x0, y0) and height z on the layer's map, could
 * walk straight towards (x1, y1) until BN6's own reach
 * (TALK_LINE_BN6_REACH plus the object's ring, `ring`) would meet it: no
 * wall of the map's coordinate data, as the game holds it now, stands
 * across that line at his height touching a panel the layer leaves void. A gap,
 * a ledge or another walkway's edge stops it; a ramp does not (its walls
 * stand beside it), nor a counter (its ring on its own panels: BN6 talks
 * across one). */
bool talk_line_clear(int x0, int y0, int z, int x1, int y1, int ring);

#endif

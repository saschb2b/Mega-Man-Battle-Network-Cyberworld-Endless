/* Looking straight down through the Net as one falls (jack_in.c, the way
 * into it; camp_fall.c, what the short net's end opens): a map far under a
 * map (net_picture.h), the dark between them, and bits of their light coming
 * up past the eye. Drawn into the core's 240 x 160 picture, red in the low
 * byte. */
#ifndef CW_NET_FALL_H
#define CW_NET_FALL_H

#include <stdint.h>

#include "net_picture.h"

/* From a floor to the one under it. How deep a floor lies is the log of how
 * much smaller it is than the first: equal steps take equal times. */
#define FALL_GAP 1.62f

/* A floor: the pixel of its map that is under the eye, how deep it lies, and
 * how much of its light the dark keeps at the least, 0 to 1 */
typedef struct { const NetPicture *map; int u, v; float deep, dim; } FallFloor;

/* The floors, the first the nearest, as they are seen from `at` deep, the
 * eye `sway` of their pixels aside, over (x, y): the nearest goes past and
 * is gone, the farthest come up out of the dark */
void net_fall_floors(uint32_t *px, const FallFloor *f, int n, float at, int sway, int x, int y);

/* The dark between them, lighter about (x, y) */
void net_fall_dark(uint32_t *px, int x, int y, int most);
/* The bits of light coming up from (x, y) and past the eye, `t` how far
 * they are on their way */
void net_fall_bits(uint32_t *px, float x, float y, float t, int strength);

#endif

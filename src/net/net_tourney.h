/* A tournament on a layer in the generator (net_tourney.c;
 * docs/game/tournament.md), for net_gen.c. */
#ifndef CW_NET_TOURNEY_H
#define CW_NET_TOURNEY_H

#include <stdbool.h>
#include <stdint.h>

/* Its ring carved onto the layout just built, where the layer holds a
 * tournament (layer_tourney) and has room: a platform of its own off a
 * far room by one bridge, as a guardian's arena is carved, a third its
 * size; layer.ring and layer.ring_dir, -1 none */
void ng_ring_attach(int depth, int kind, int rise);
/* Whether cell (x, y) is on the layer's ring: no data lands there, it is
 * the three's who stand on it */
bool ng_on_ring(int x, int y);
/* The ring's three stood, before anything else is placed: the Mr.Prog at
 * its back, facing the way in, and beside its middle the two who came to
 * watch (param 1 and 2) */
void ng_place_ring(void);
/* The Mr.Prog where the layer had no room for a ring: off the way at a
 * side path's end the data left free (`taken`), the longest first; else
 * in the next room of `order` (*next on) */
void ng_place_tourney(uint8_t *taken, const int *order, int n, int *next);

#endif

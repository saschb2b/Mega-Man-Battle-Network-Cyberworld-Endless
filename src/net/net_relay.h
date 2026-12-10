/* SciLab's Link Relay on a layer in the generator (net_relay.c;
 * docs/game/real-op.md), for net_gen.c. */
#ifndef CW_NET_RELAY_H
#define CW_NET_RELAY_H

#include <stdint.h>

/* Place the Link Relay's Mr.Prog off the way at a side path's end the
 * data left free (`taken`), the longest first; else in the next room of
 * `order` (*next on). */
void ng_place_relay(uint8_t *taken, const int *order, int n, int *next);

#endif

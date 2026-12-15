/* The crossing is a circuit. The map, its conductors, the live
 * terminals and the route finder use the same room anchors. */
#ifndef CW_NET_CROSSTALK_H
#define CW_NET_CROSSTALK_H

#include <stdint.h>
#include "net.h"

enum { CT_HUB, CT_WEST, CT_EAST, CT_BANK, CT_EXIT, CT_CACHE_W, CT_CACHE_E, CT_SOUTH, CT_CORNER_W, CT_CORNER_E, CT_ROOMS };
enum { CT_CYAN, CT_PINK, CT_LOOP, CT_GOLD };
#define CT_GATE_X 28
#define CT_GATE_Y 32
/* Low nibble: one bit per grid direction. High nibble: the line. */
extern uint8_t ct_tracks[MAP_H][MAP_W];
void ng_crosstalk(uint32_t seed);
void ng_crosstalk_data(void);
#endif

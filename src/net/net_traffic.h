/* Where a layer's walking goes (net_traffic.c): to the exit, and off the
 * way to whatever stands there, a Mystery Data's above all. The areas'
 * games that put a Navi in its way go by it (net_lookouts.c,
 * net_blackout.c). */
#ifndef CW_NET_TRAFFIC_H
#define CW_NET_TRAFFIC_H

#include <stdbool.h>
#include <stdint.h>

#include "net.h"

#define TRAFFIC_QUIET 7   /* the panels of walk from the arrival nobody is on */

/* Each panel's walk from the arrival, -1 where there is none; and how much
 * of the layer's walking goes over it, 0 none */
extern int16_t ng_walk[MAP_H][MAP_W];
extern uint8_t ng_busy[MAP_H][MAP_W];
/* Both measured, once the layer's objects stand; the walk of its farthest
 * busy panel returned */
int ng_measure_traffic(void);
/* Whether a Navi may look at panel (x, y) or walk over it, of height
 * `level`: not where MegaMan comes in, nor where he stands to talk to
 * somebody or on the way out, busy with a box or a choice; nor past what
 * stands there. */
bool ng_open_panel(int x, int y, int level);
/* Each panel's steps from the way, -1 where none lead there */
void ng_steps_aside(int16_t off[MAP_H][MAP_W]);

#endif

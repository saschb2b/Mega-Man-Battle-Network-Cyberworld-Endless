/* A headless run's watch over the walk the pad makes, for whoever records
 * or checks it: a wiggle is a turn taken back, or a stop walked on from,
 * within a fifth of a second. BN6 begins his walk again at each, so in a
 * picture he slides and shakes (src/emu/pad_walk.h walks him without). */
#ifndef CW_WALK_WATCH_H
#define CW_WALK_WATCH_H

#include <stdio.h>

/* A frame of the run, before the game's */
void walk_watch_frame(void);
/* The wiggles so far, and the state's line of them, `wiggles N`, with the
 * last one's frame once there is one */
int walk_wiggles(void);
void walk_watch_describe(FILE *f);

#endif

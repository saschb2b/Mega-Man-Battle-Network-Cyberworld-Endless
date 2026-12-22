/* Class 6-1's rescue duty on a personal dive: the drill, the reunion and
 * the Navis cornered on the way down (docs/game/last-one-back.md) */
#ifndef CW_PATROL_H
#define CW_PATROL_H

#include <stdbool.h>
#include <stdio.h>

void patrol_begin(void);
void patrol_resume(void);
void patrol_update(void);
void patrol_dissolve(void);
void patrol_battle_frame(void);
/* A rescue's battle is the run's own: under way, over, or MegaMan's last */
bool patrol_fighting(void);
void patrol_over(bool won);
void patrol_lost(void);
bool patrol_action(void);
bool patrol_starting(void);
/* The "by patrol" step's: the panel somebody waits on, and a world spot
 * beside it brought within reach of him */
bool patrol_panel(int *x, int *y);
void patrol_beside(int *x, int *y);
void patrol_describe(FILE *f);

#endif

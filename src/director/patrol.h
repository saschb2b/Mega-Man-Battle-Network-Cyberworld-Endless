/* Class 6-1's optional exercise on a personal dive.
 * docs/game/last-one-back.md */
#ifndef CW_PATROL_H
#define CW_PATROL_H

#include <stdbool.h>
#include <stdio.h>

void patrol_begin(void);
void patrol_update(void);
void patrol_battle_frame(void);
bool patrol_action(void);
bool patrol_starting(void);
bool patrol_panel(int *x, int *y);
void patrol_describe(FILE *f);

#endif

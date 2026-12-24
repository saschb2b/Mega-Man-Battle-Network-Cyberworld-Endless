/* The next layer made as MegaMan leaves one, by the way he took
 * (director_next.c): what the run keeps of the one left, its new depth and
 * kind, and the layer itself, D.warping while it stands. Under a black
 * screen, BN6's warp waiting (director_leave.c). */
#ifndef CW_DIRECTOR_NEXT_H
#define CW_DIRECTOR_NEXT_H

#include <stdbool.h>

void next_by_pad(void);
void next_by_gate(void);
void next_by_side(int side);   /* director_way.h's ALT_* */
void next_by_train(int faces);
/* Nobody looks (`on`): the game run on at a quit */
void next_unwatched(bool on);

#endif

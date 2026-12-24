/* MegaMan leaves for the next layer (director_leave.c;
 * docs/engine/emulation/layer.md, Leaving a layer): by the exit pad, by a
 * side layer's way in, or out of Lan's HP. BN6's warp begins as he takes
 * it; what leaving does to the run, and the next layer itself, are made
 * once BN6's fade has the screen black. */
#ifndef CW_DIRECTOR_LEAVE_H
#define CW_DIRECTOR_LEAVE_H

#include <stdbool.h>
#include <stdio.h>

/* Each frame on a layer: the exit pad stepped on, or a warp under way
 * followed until MegaMan has arrived; true while he is on his way. */
bool leave_frame(void);
/* ... and at home, where the way out of Lan's HP is made (leave_home) */
void leave_home_frame(void);

/* Into the Secret Area by its gate; into the side layer `side`
 * (director_way.h's ALT_*) in the place of the act's second, chosen at the
 * exit pad; out of Lan's HP by the ROUTE panel's way `k` (home_fork.c):
 * the warp begun, the layer made under its black. */
void leave_by_gate(void);
void leave_to_side(int side);
void leave_home(int k);

/* Aboard ChargeMan's train at the exit pad (train.h), which rides on past
 * the act's second layer, or throws MegaMan off on it */
void leave_by_train(void);
/* ... from there until the ride is over: a quit keeps the save made as he
 * boarded */
bool leave_rides(void);

/* Whether the warp under way leads home, its layer not made yet: a quit
 * keeps the run's last save there (director_settle.c). */
bool leave_homeward(void);
/* The game run on unseen at a quit (`on`): the layer made without the
 * frames that have the black shown first. */
void leave_unwatched(bool on);
/* No layer waits to be made any more: one was, or the game is left. */
void leave_forget(void);
/* The small light that comes to a layer's exit pad as he is gone
 * (leave_light.c, drawn by director.h's director_draw_leave_light): it sets
 * out with a way out by the pad (`on`), or there is none; its frame, each of
 * the director's; and whether it is on its way, there, or dropping after him. */
void leave_light(bool on);
void leave_light_frame(void);
const char *leave_light_is(void);
bool leave_light_shows(void);   /* under way, or about to set out */
/* For a state: `leaving` fade (the warp under way, the next layer not made
 * yet), home (the same, the way leading home), ride (the train under way),
 * made (on his way into it) or no; `fade` how much of the picture BN6's
 * fade has taken, 100% its black or its white alone; `padlight` none,
 * comes, there or drops */
void leave_describe(FILE *f);

#endif

/* Who an A on the Net is meant for (Options' A's reach, field_buttons.h):
 * MegaMan turned to him, or walked up to him, so that BN6's own check finds
 * him; and where BN6 measures those he can talk to. */
#ifndef CW_TALK_REACH_H
#define CW_TALK_REACH_H

#include <stdbool.h>
#include <stdint.h>

#define TALK_NPCS 16   /* BN6's NPC slots, the first of an A's targets */
/* the pad, which a turn or a walk up takes from the player for a frame */
#define PAD_KEYS (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT)

/* The player's choice, and the autopilot's always, whose walks were timed
 * on it (director_keys.c). BN6's own else: the probes as the ROM has them,
 * and A goes to the game as it was pressed, no turn and no walk up. */
bool talk_reach_wide(void);
/* A frame on a map: BN6's facing probes as far as A reaches there */
void talk_reach_probes(void);
/* Where target `i` stands as BN6 measures it for talking and collision, and
 * its ring; false where it is gone. Past the NPCs, the things of the area's
 * game an A works on (area_game.h). */
bool talk_target_at(int i, int *x, int *y, int *r);
/* A pressed on the Net: the keys as they go on to the game; `walk`: up to
 * one out of reach */
uint32_t talk_net_a(uint32_t keys, bool walk);
/* A frame of the walk up to the target an A was meant for (D.walk_t runs) */
uint32_t talk_walk(uint32_t keys);
/* A frame: the rings hidden for a press given back */
void talk_only_update(void);

#endif

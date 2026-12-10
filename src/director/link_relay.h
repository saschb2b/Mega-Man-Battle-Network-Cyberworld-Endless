/* SciLab's Link Relay on a layer (link_relay.c; docs/game/real-op.md): Dad's
 * Real Operation link test, where MegaMan fights autonomously and the
 * player slots chips live on the bottom 3-chip bar. One try per Relay;
 * defeat is spared at 1 HP. */
#ifndef CW_LINK_RELAY_H
#define CW_LINK_RELAY_H

#include <stdio.h>

/* (Its course's hooks for the director's frame, a layer's begin and a
 * CONTINUE are declared in director_state.h: relay_begin_layer,
 * relay_resume, relay_asked, relay_update, relay_fighting,
 * relay_battle_over.) */

/* The Link Relay in a state's words (director_describe): `relay none` on a
 * layer without one, else waiting, dad, asking, fighting, won, lost, or
 * done, plus `relayrank N` (0..2). */
void relay_describe(FILE *f);

#endif

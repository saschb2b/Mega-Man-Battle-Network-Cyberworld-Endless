/* Operation Battle mode inside BN6's battle engine (docs/game/real-op.md):
 * skips the Custom screen, drives a live 3-chip bar + Custom gauge + Program
 * Advances + tactical column orders while MegaMan fights autonomously. */
#ifndef CW_OP_BATTLE_H
#define CW_OP_BATTLE_H

#include <stdbool.h>
#include <stdint.h>

/* Install the three battle hooks once after boot (called by game_hooks_after_boot). */
void op_battle_install(void);

/* Arm or disarm Operation Battle for the upcoming / current battle.
 * `overclock`: Protocol 3 FastGauge + Counter-Hit 25% gauge restore.
 * `lab_exit`: allow START-then-SELECT to exit back to the Battle Lab. */
void op_battle_arm(bool on, bool overclock, bool lab_exit);

/* (op_battle_active, op_battle_keys and op_battle_update are declared in
 * director_state.h for director.c / director_keys.c.) */

/* True once when the player requested early exit from a Battle Lab Real-Op fight. */
bool op_battle_lab_leave(void);

/* Inspect the player's 30-chip folder for any 2-of-3 Program Advance pair and
 * return the missing 3rd chip id + code (0 if none found). Used by Link Relay
 * Protocol 1's Synchro Pick reward. */
int op_find_pa_missing(const uint16_t *folder, int n, int *out_code);

#endif

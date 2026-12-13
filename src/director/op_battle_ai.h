/* Autonomous MegaMan battle AI for Operation Battle (op_battle_ai.c;
 * docs/game/real-op.md): steers MegaMan via virtual GBA keys while honouring
 * the player's tactical column order and slotted chips. */
#ifndef CW_OP_BATTLE_AI_H
#define CW_OP_BATTLE_AI_H

#include <stdint.h>

/* Reset AI state at battle start. */
void op_ai_reset(void);

/* Read the completed frame's panels for the next decision and return
 * the frontmost owned column for the HUD. */
int op_ai_field(void);

/* Compute virtual GBA keys (UP/DOWN/LEFT/RIGHT/A/B) for MegaMan this frame. */
uint32_t op_ai_keys(void);

#endif

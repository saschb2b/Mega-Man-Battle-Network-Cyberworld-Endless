/* Operation Battle 240x160 HUD overlay (op_battle_draw.c; docs/game/real-op.md):
 * 3-chip live bar, Custom gauge threshold tick, tactical line pill, and spatial
 * column bracket on BN6's battle field. */
#ifndef CW_OP_BATTLE_DRAW_H
#define CW_OP_BATTLE_DRAW_H

/* Draw Operation Battle's HUD over BN6's live battle frame (called in scene_emu.c). */
void director_draw_op_battle(void);

#endif

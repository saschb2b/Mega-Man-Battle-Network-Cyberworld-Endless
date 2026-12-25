/* Depth lighting on the game's picture (docs/engine/voxel.md): the frame's
 * world lit (src/gfx/voxel.h) at the screen's scale, which the platform
 * shows under the canvas (platform_set_under); the canvas keeps the HUD
 * and what the engine draws, clear where the world shows. */
#ifndef CW_VOXEL_SCENE_H
#define CW_VOXEL_SCENE_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include <SDL.h>

/* This frame of the core's (`shown`: its colours as the picture shows
 * them), at `at` on the canvas (a boss's landing jolts it a few pixels),
 * made into the lit picture, where display.h's voxel is on and the frame is
 * of a map, a battle or the train. True where it was: `hud` then holds 1 for
 * each pixel the canvas keeps (as the last call left it, for a frame the
 * loop does not show: the last picture stays). */
bool voxel_scene_frame(const uint32_t *shown, SDL_Point at, uint8_t *hud);

/* The lit picture's colour at the frame's pixel `at` (y * 240 + x), 0 where
 * none is shown: MegaMan's again before somebody of ours, whose own the
 * canvas has not (emu_picture_front) */
uint32_t voxel_scene_pixel(int at);

/* What the frame is of, for depth lighting and the 3DS's 3D depth: a net
 * layer, another map (the town, Lan's HP), a battle, or none they draw (a
 * menu, a battle beginning, a liberation's board, a visit to another's
 * Square) */
enum { VOXEL_SCENE_NONE, VOXEL_SCENE_LAYER, VOXEL_SCENE_FLAT, VOXEL_SCENE_BATTLE };
int voxel_scene_kind(void);
/* ... and the rows whose sprites are the HUD's (voxel_lift's hud_rows) */
int voxel_scene_hud_rows(int kind);

/* The state's lines where depth lighting is on: `lit` and what the picture
 * shown is of, a layer, another map, a battle or the train, `none` where it
 * is BN6's own; `litours` and how many of ours it has the shadow of
 * (docs/devtools/agents-tools.md) */
void voxel_scene_describe(FILE *f);

#endif

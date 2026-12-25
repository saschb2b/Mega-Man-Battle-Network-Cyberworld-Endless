/* Those the engine draws over depth lighting's picture itself (docs/engine/
 * voxel.md, The shadows): GutsMan in a battle, a lost Navi and the viruses
 * on a layer, a giant in the arena. The light has their shape alone, taken
 * as they are drawn, for the next frame's picture. */
#ifndef CW_VOXEL_OURS_H
#define CW_VOXEL_OURS_H

#include "gfx.h"
#include "voxel.h"

/* This frame's picture is lit: a new one, on which nobody of ours stands yet
 * (`made`), or the last one's again, under a frame the loop does not show,
 * and whoever stood on it stays */
void voxel_ours_open(bool made);

/* Somebody drawn over it: `s`'s frame as sprite_draw_frame has it, its feet
 * on the floor at the canvas's `feet`, itself `hop` rows over them
 * (gfx_obj_alpha of it there), BN6's blob under it `blob` wide (-1: the
 * frame is a shadow and nothing else). True where the picture is lit: it has
 * their shadow from the next frame on, so the caller draws none. */
typedef struct { Sprite *s; int anim, frame; bool flip; int fx, hop, blob; } VoxelFigure;
bool voxel_ours_stands(const VoxelFigure *who, SDL_Point feet);

/* How many stood on the last picture, and in *who they themselves, moved by
 * the columns and rows its world has moved since */
int voxel_ours(const VoxActor **who, int columns, int rows);

#endif

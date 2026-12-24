/* BN6's chat box in the core's own picture, read off its outline: for what
 * changes a picture's colours and leaves the box as it is, the town's hour
 * (emu_picture.c) and the base camp's light (camp_wall.c). mGBA names a
 * pixel's layer in its top byte, but gpSP, the PSP's core, names none. */
#ifndef CHAT_BOX_H
#define CHAT_BOX_H

#include <stdbool.h>

#include "picture_ink.h"

/* Finds it in the core's frame `v` (emu_video_inks), `open` where one is up. */
void chat_box_find(const PictureInk *v, bool open);
/* Whether row `y` of that picture has any of it, and whether the pixel at
 * (x, y), `c` there, is the box's. */
bool chat_box_row(int y);
bool chat_box_has(PictureInk c, int x, int y);
/* ... and the first and last pixel of row `y` that are, all between them
 * too; false where it has none and on the rows of its tab */
bool chat_box_span(int y, int *first, int *last);
/* What row `y` has of the box in `px`, a copy of that row of `v` in other
 * colours, as it is in `v`. */
void chat_box_keep(PictureInk *px, const PictureInk *v, int y);

#endif

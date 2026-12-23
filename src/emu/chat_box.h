/* BN6's chat box in the core's own picture, read off its outline: for what
 * changes a picture's colours and leaves the box as it is, the town's hour
 * (emu_picture.c) and the base camp's light (camp_wall.c). mGBA names a
 * pixel's layer in its top byte, but gpSP, the PSP's core, names none. */
#ifndef CHAT_BOX_H
#define CHAT_BOX_H

#include <stdbool.h>
#include <stdint.h>

/* A pixel's colour as the GBA has it, five bits a channel, red lowest
 * (gpSP keeps six of green) */
static inline int picture_five_bits(uint32_t c) { return (int)((c >> 3 & 0x1F) | (c >> 6 & 0x3E0) | (c >> 9 & 0x7C00)); }

/* Finds it in the picture `v`, `open` where one is up. */
void chat_box_find(const uint32_t *v, bool open);
/* Whether row `y` of that picture has any of it, and whether the pixel at
 * (x, y), `c` there, is the box's. */
bool chat_box_row(int y);
bool chat_box_has(uint32_t c, int x, int y);
/* The box in `px`, a copy of `v` in other colours, as it is in `v`. */
void chat_box_keep(uint32_t *px, const uint32_t *v);

#endif

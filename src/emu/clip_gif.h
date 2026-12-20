/* A streaming GIF of whole GBA frames. The caller owns the file. */
#ifndef CW_CLIP_GIF_H
#define CW_CLIP_GIF_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct ClipGif ClipGif;
ClipGif *clip_gif_open(FILE *file);
bool clip_gif_frame(ClipGif *gif, const uint32_t *pixels, unsigned delay_cs);
bool clip_gif_end(ClipGif *gif);
#endif

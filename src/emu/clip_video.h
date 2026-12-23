/* The export core supplies the image and the sound. The caller owns the file. */
#ifndef CW_CLIP_VIDEO_H
#define CW_CLIP_VIDEO_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Exported pictures at 30 fps. The gallery skips the cards and seeks
 * between groups of pictures without decoding the intervening frames. */
enum { CLIP_GOP = 60, CLIP_INTRO = 66, CLIP_OUTRO = 48, CLIP_CARDS = CLIP_INTRO + CLIP_OUTRO };

struct mCore;
typedef struct ClipVideo ClipVideo;
ClipVideo *clip_video_open(FILE *file, struct mCore *player, bool compress);
/* A frame's sound taken from the core, `over` given its samples to add to
 * (CLIP_RATE of clip_mov.h, stereo) */
bool clip_video_audio(ClipVideo *v, void (*over)(int16_t *samples, int n));
bool clip_video_picture(ClipVideo *v, const uint32_t *pixels, bool first, bool last);
bool clip_video_card(ClipVideo *v, const uint32_t *pixels, const int16_t *music, unsigned frame);
bool clip_video_end(ClipVideo *v, bool keep);
#endif

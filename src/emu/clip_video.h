/* The export core supplies the image and the sound. The caller owns the file. */
#ifndef CW_CLIP_VIDEO_H
#define CW_CLIP_VIDEO_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

struct mCore;
typedef struct ClipVideo ClipVideo;
ClipVideo *clip_video_open(FILE *file, struct mCore *player, bool compress);
bool clip_video_audio(ClipVideo *v);
bool clip_video_picture(ClipVideo *v, const uint32_t *pixels, bool first, bool last);
bool clip_video_card(ClipVideo *v, const uint32_t *pixels, const int8_t *music, unsigned frame, int gain);
bool clip_video_end(ClipVideo *v, bool keep);
#endif

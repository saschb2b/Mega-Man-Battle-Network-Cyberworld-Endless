/* AVC pictures and stereo AAC or PCM. Both tracks count time
 * in stereo samples so there is no rounding at GBA frame boundaries. */
#ifndef CW_CLIP_MOV_H
#define CW_CLIP_MOV_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define CLIP_RATE 32000
typedef struct ClipMov ClipMov;
ClipMov *clip_mov_open(FILE *file, bool compress);
void clip_mov_nal(const unsigned char *data, int bytes, void *token);
bool clip_mov_audio(ClipMov *m, const int16_t *audio, unsigned samples);
bool clip_mov_end(ClipMov *m, bool keep);
#endif

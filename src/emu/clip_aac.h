/* Android's AAC encoder streams into the same file as the pictures.
 * The movie writer needs only its packet index and AudioSpecificConfig. */
#ifndef CW_CLIP_AAC_H
#define CW_CLIP_AAC_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define CLIP_AAC_RATE 96000
#define CLIP_AAC_FRAME 1024u

typedef struct {
	uint32_t offset, size;
} ClipPacket;

typedef struct {
	ClipPacket *packets;
	unsigned count, delay, config_size;
	uint8_t config[32];
} ClipAac;

ClipAac *clip_aac_open(FILE *file);
bool clip_aac_write(ClipAac *a, const int16_t *pcm, unsigned samples);
bool clip_aac_finish(ClipAac *a);
void clip_aac_free(ClipAac *a);
#endif

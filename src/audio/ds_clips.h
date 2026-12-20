/* Double Team DS sound test. Play one recording at a time from the
 * verified cartridge. The game thread loads, starts and stops. The
 * device thread adds the samples. Synchronization belongs to audio.c. */
#ifndef CW_DS_CLIPS_H
#define CW_DS_CLIPS_H

#include <stdbool.h>
#include <stdint.h>

#include "bn5_ds.h"

enum { DS_CLIP_CALLS = BN5_DS_VOICE_COUNT };

/* Zero for the stereo stream, 1..DS_CLIP_CALLS in SSAR order. */
bool ds_clip_start(int id);
void ds_clip_stop(void);
/* Last frame's peak per side, read and reset where supplied. */
bool ds_clip_playing(uint8_t levels[2]);
/* Add 48 kHz stereo. Level is in 256ths. */
void ds_clip_mix(int16_t *out, int frames, int level);

#endif

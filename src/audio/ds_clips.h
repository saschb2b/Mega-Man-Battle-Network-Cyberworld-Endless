/* Developer cartridge check for Double Team DS. The report loads and
 * mixes each clip synchronously, outside the game's audio device. */
#ifndef CW_DS_CLIPS_H
#define CW_DS_CLIPS_H

#include <stdbool.h>
#include <stdint.h>

#include "bn5_ds.h"

enum { DS_CLIP_CALLS = BN5_DS_VOICE_COUNT };

/* Zero for the stereo stream, 1..DS_CLIP_CALLS in SSAR order. */
bool ds_clip_start(int id);
void ds_clip_stop(void);
bool ds_clip_playing(void);
/* Add 48 kHz stereo. Level is in 256ths. */
void ds_clip_mix(int16_t *out, int frames, int level);

#endif

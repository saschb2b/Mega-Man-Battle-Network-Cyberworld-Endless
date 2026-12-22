/* Developer cartridge check for Double Team DS. The report loads and
 * mixes each clip synchronously, outside the game's audio device. */
#ifndef CW_DS_CLIPS_H
#define CW_DS_CLIPS_H

#include <stdbool.h>
#include <stdint.h>

/* Zero for the stereo stream, then the voice calls in SSAR order. */
int ds_clip_calls(void);
bool ds_clip_start(int id);
void ds_clip_stop(void);
bool ds_clip_playing(void);
/* Add 48 kHz stereo. Level is in 256ths. */
void ds_clip_mix(int16_t *out, int frames, int level);

#endif

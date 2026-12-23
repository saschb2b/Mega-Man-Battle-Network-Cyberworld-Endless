/* A hall of people that clap (SciLab's keynote, docs/game/keynote.md): noise
 * of our own made as it is heard, no recording. Each pair of hands is a short
 * burst, the more of them the closer they fall, and the room answers. */
#ifndef CW_APPLAUSE_H
#define CW_APPLAUSE_H

#include <stdint.h>

/* How many clap from now on, 0 nobody to 256 all of them; the hall takes a
 * moment to follow. Called from the frame's thread */
void applause_set(int level);
/* ... added to `frames` of `out` (48 kHz stereo) at `gain`, in 256ths, on the sound's */
void applause_mix(int16_t *out, int frames, int gain);

#endif

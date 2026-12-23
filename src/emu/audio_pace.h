/* The core's sound kept in step with the device (emu_sound.c's ring): the
 * GBA makes 59.73 frames of sound a second and the loop runs 60, so the
 * rate the core's sound is resampled to is nudged by how full the ring is.
 * After a hole the ring is filled again with the sound itself. */
#ifndef AUDIO_PACE_H
#define AUDIO_PACE_H

#include <stdbool.h>
#include <stdint.h>

/* Allow one more 60 Hz frame (800 stereo samples) for a late 3DS update. */
#define AUDIO_TARGET_3DS (1536 + 800)

typedef struct {
	double fill;   /* the ring's fill, averaged over about two thirds of a second */
	int lacks;     /* what it lacks after a hole and is still to be given (audio_pace_lacks) */
	bool primed;
} AudioPace;

/* The ring's fill after a frame's sound in: the factor on the core's output
 * rate (1 the device's own). From the average, not the fill itself, as the
 * device reads in blocks of up to a few frames: the fill seen after each
 * frame swings by a block, and the pitch followed it frame to frame (10 to
 * 40 cents, a warble on every held note). */
double audio_pace(AudioPace *p, int fill, int target);
/* The ring cut to `fill`, too full: the average starts there again. */
void audio_pace_reset(AudioPace *p, int fill);

/* A frame's `n` samples on their way into the ring, which holds `fill`: how
 * much longer they should be (audio_longer). None but after a hitch that
 * took `lost` samples, or a `hole`, a read since the last frame that found
 * the ring dry. The loop lets the time go (frame_pace.h), so the ring would
 * stay as low until the nudge has filled it, a second or two, and every
 * frame a little late meanwhile be another hole. Filled to half a read
 * (`block`) over its target at most, as the device's next read may come at
 * once. */
int audio_pace_lacks(AudioPace *p, bool hole, int lost, int fill, int n, int target, int block);
/* `n` stereo samples into `out` (room for twice as many), longer by about
 * `more`, or as much as they have room for: their end heard twice, joined
 * by a crossfade where it is most like what came before. How many they are. */
int audio_longer(int16_t *out, const int16_t *in, int n, int more);

#endif

/* One low note (docs/game/glitch-layer.md, Its note), our own: made as it is
 * heard, no recording. It comes in softly and is gone before the next. */
#ifndef CW_LOW_NOTE_H
#define CW_LOW_NOTE_H

#include <stdint.h>

/* It sounds now, as loud as `level`, 0 to 256. Called from the frame's
 * thread. And how many have since the game began (a state's `lownotes`). */
void low_note(int level);
int low_note_count(void);
/* ... added to `frames` of `out` (48 kHz stereo) at `gain`, in 256ths, on the sound's */
void low_note_mix(int16_t *out, int frames, int gain);

#endif

/* The core's sound on its way to the device (emu_sound.c): the ring both
 * cores write (emu.c's mGBA, emu_gpsp.c's gpSP) and emu.h's emu_audio_*
 * read. */
#ifndef CW_EMU_SOUND_H
#define CW_EMU_SOUND_H

#include <stdbool.h>
#include <stdint.h>

/* Whether the ring is made (emu_audio_open) */
bool emu_sound_ready(void);
/* `n` stereo frames into the ring, past those of a rollback's sound heard
 * already; the rest dropped where it is full */
void emu_sound_put(const int16_t *frames, int n);
/* A step that adds to each frame's sound heard of BN6's own core before it
 * goes into the ring (fast forward's music, music_fast.c: the engine's
 * MP2K playing the game's song at the GBA's pace, in step with the
 * effects); NULL none. On the core's thread where it has one. */
void emu_sound_mixer(void (*mix)(int16_t *frames, int n));
/* `n` stereo frames of a frame of BN6's own core into the ring (emu.c's,
 * emu_gpsp.c's): joined to other sound (below), that step run on them, and
 * made longer after a hole by what the ring lacks (audio_pace.h) */
void emu_sound_heard(int16_t *frames, int n);
/* The core stands still on purpose from `on` till it is off again, and
 * frames run at once fill the ring after it (director_leave.c): what the
 * device reads meanwhile is no hole, for the ring or the frame log */
void emu_sound_stands(bool on);
/* Where the core's sound goes on after other sound than its own last (the
 * frames fast forward left out, emu.c; the engine's in its place,
 * music_carry.c): `frames`, what that would have gone on with (`n`,
 * EMU_SOUND_JOIN at most), faded out under the first the core has heard
 * next. While the core runs no frame. */
#define EMU_SOUND_JOIN 240   /* 5 ms at 48 kHz, a third of a frame's */
void emu_sound_join(const int16_t *frames, int n);
/* A sound made beside BN6's own core and put into its frames' (Double Team
 * DS's effects, src/audio/effects_ds.c): `mix` after each frame, over its
 * sound, or with NULL where that is not heard, so that it keeps the game's
 * time under fast forward too; `loaded` as a state is loaded over what the
 * game played. NULL none. On the core's thread where it has one */
void emu_sound_beside(void (*mix)(int16_t *frames, int n), void (*loaded)(void));
/* ... run on `n` frames, and told of a state (emu.c, emu_gpsp.c) */
void emu_sound_beside_mix(int16_t *frames, int n);
void emu_sound_beside_loaded(void);
/* After a frame's sound: the ring cut back where it ran too far ahead, and
 * the nudge to the resampler's output rate that holds its fill near the
 * target (audio_pace.h) */
double emu_sound_settle(void);

#endif

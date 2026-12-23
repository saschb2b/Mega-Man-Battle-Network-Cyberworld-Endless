/* A song's notes ahead of time (mp2k_tune.c), read from its data in the
 * player's ROM as MPlayMain will come to them (docs/rom/sound.md), so a
 * scene can show what a track is about to sing. The player that runs is
 * left alone, on whatever thread it is.
 *
 * A song counts in ticks, 24 a beat. Each frame its tempo is added to a
 * count and every TUNE_TICK of that is a tick, so how far a song has come
 * is that count since its start: a note of tick t sounds from the frame
 * that reaches t x TUNE_TICK (audio.h, audio_theme_place). */
#ifndef CW_MP2K_TUNE_H
#define CW_MP2K_TUNE_H

#include <stdint.h>

enum { TUNE_TICK = 150, TUNE_BEAT = 24, TUNE_BAR = 4 * TUNE_BEAT };

typedef struct { int tick, len, key; } TuneNote;   /* its MIDI key, KEYSH and all; its length in ticks */
typedef struct { int tick, tempo; } TuneTempo;     /* what each frame after the one that reaches the tick adds */

/* The notes track `track` of song `song` of ROM `rom` (0 BN6's, 1 + XRomId
 * another's) begins from tick `from` to before `to`, round its loop as
 * often as that takes, `most` at most: how many */
int mp2k_tune_notes(int rom, int song, int track, int from, int to, TuneNote *out, int most);
/* ... its changes of tempo from its start to before tick `to`, whichever
 * track they are on. The first is before its first tick. */
int mp2k_tune_tempos(int rom, int song, int to, TuneTempo *out, int most);

#endif

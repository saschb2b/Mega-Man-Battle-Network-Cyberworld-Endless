/* Playback of the two tracks written by clip_mov.c. Times are stereo
 * sample positions at CLIP_RATE. A thumbnail needs no sound decoder. */
#ifndef CW_REPLAY_MOVIE_H
#define CW_REPLAY_MOVIE_H

#include <stdint.h>
#include <stdbool.h>

typedef struct ReplayMovie ReplayMovie;
ReplayMovie *replay_open(const char *path, bool thumbnail);
void replay_close(ReplayMovie *m);
unsigned replay_length(const ReplayMovie *m);
/* The returned pixels last until the next picture or close. */
const uint32_t *replay_picture(ReplayMovie *m, unsigned *until);
/* Video-only thumbnail reader. Loops through excerpts of the battle. */
const uint32_t *replay_sample(ReplayMovie *m);
/* One chunk at a time, into a buffer of 2048 stereo frames. */
int replay_sound(ReplayMovie *m, int16_t *out);
#endif

/* What the TV in Lan's house recorded by itself, as BN6 says it does
 * (docs/world/home/mom.md): SciLab's keynote, a few pictures from the start
 * of every slide, in the set's own pixels. They are taken from the game's
 * picture while the show plays and kept beside the profile, in
 * house-tape.sav. */
#ifndef CW_HOUSE_TAPE_H
#define CW_HOUSE_TAPE_H

#include <stdbool.h>
#include <stdint.h>

enum { HOUSE_TV_W = 32, HOUSE_TV_H = 18 };   /* its glass (house_tv.c) */
enum { HOUSE_TAPE_HOLD = 12 };               /* frames from one picture to the next, recorded and played */

/* The show begins; a frame of it, `t` frames into its slide, `video` BN6's picture; it is over, and kept where it is more than was */
void house_tape_begin(void);
void house_tape_take(const uint32_t *video, int t);
void house_tape_end(void);

/* A tape is kept; its next picture, round and round, 15-bit colours with red low, NULL where it cannot be read; the set goes off */
bool house_tape_kept(void);
const uint16_t *house_tape_next(void);
void house_tape_stop(void);

#endif

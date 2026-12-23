/* MegaMan in the air on his way into the Net (docs/world/home/jack-in.md):
 * Battle Network 4 draws him leaping, tucked and head over heels. Its frames,
 * from the player's cartridge, in the look he wears, smooth at any size and
 * turn. Drawn into the core's 240 x 160 picture, red in the low byte. */
#ifndef CW_JACK_IN_DIVER_H
#define CW_JACK_IN_DIVER_H

#include <stdbool.h>
#include <stdint.h>

#include "looks.h"

typedef struct Diver Diver;

typedef enum { DIVER_LEAPS, DIVER_TUCKS, DIVER_DIVES, DIVER_KICKS, DIVER_LANDS, DIVER_POSES } DiverPose;

/* About (x, y) in the picture, `size` times as large as in the field, his
 * head pointing `turn` radians clockwise from straight up; `swing` pixels
 * is how far the wind has his feet and his head aside of the middle of him */
typedef struct { DiverPose pose; float x, y, size, turn, swing; } DiverAt;

/* NULL where BN4's sprite cannot be had; the poses are made by the steps
 * that follow, one a call, true once they all are */
Diver *diver_begin(const Look *worn);
bool diver_step(Diver *d);
void diver_free(Diver *d);
/* `strength` of him and `blue` of the blue he comes out of, both of 256.
 * The light he falls in lies on him from above. */
void diver_draw(const Diver *d, uint32_t *px, DiverAt at, int strength, int blue);

#endif

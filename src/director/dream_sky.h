/* The night Lan dreams in (dream_land.h): the sky, the moon behind a piece
 * of fence, and the meadow that stands on. Painted whole each frame, in the
 * picture's own pixels (emu.h's emu_picture_blank). */
#ifndef CW_DREAM_SKY_H
#define CW_DREAM_SKY_H

#include <stdint.h>

/* The moon's middle; the fence's top rail, and the meadow before it */
enum { MOON_X = 120, MOON_Y = 94, FENCE_Y = 107, MEADOW_Y = 127 };

/* The sky at frame `t`, moved `along` pixels on to the left; and over what
 * stands in it the moon and the ground */
void dream_sky(uint32_t *px, int t, int along);
void dream_ground(uint32_t *px);

#endif

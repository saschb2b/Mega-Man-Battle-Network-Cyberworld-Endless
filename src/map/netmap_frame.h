/* The screen rectangle of a game's two-layer tile map. */
#ifndef CW_NETMAP_FRAME_H
#define CW_NETMAP_FRAME_H

#include "netmap_parts.h"

bool nm_centre(const NetLayout *lay, const Learned *source, bool final);
bool nm_frame_size(const NetLayout *lay, const Learned *source, int *tw, int *th);

#endif

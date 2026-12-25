/* The engine's floor sprites (npc.c: a layer's pads, the gate in Lan's HP)
 * told among a frame's. BN6 draws one as it draws people, at priority 2, so
 * its entries in OAM say nothing of its lying on the floor: its object does,
 * by the centre npc.c shifts back to where it is. */
#ifndef CW_FLOOR_SPRITES_H
#define CW_FLOOR_SPRITES_H

#include <stdint.h>

#include "gba_layers.h"

/* The entries of `oam` that are theirs (GbaVideo's `laid`), on a map as the
 * frame ends, `io` the registers it was drawn with. */
void floor_sprites(const uint8_t *oam, const uint8_t *io, uint8_t laid[GBA_OBJS]);

#endif

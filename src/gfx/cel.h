/* The cels of Double Team DS's opening film: MegaMan drawn as large as the
 * screen, and the board of circuits he flies over. Read from the player's
 * own BN5 cartridge (docs/rom/bn5-ds.md). */
#ifndef CW_CEL_H
#define CW_CEL_H

#include <stdbool.h>
#include <stdint.h>

enum { CEL_W = 256, CEL_H = 192, CEL_BOARD_H = 256 };   /* (the board fills its rows, and lies end to end) */
typedef enum { CEL_BOARD, CEL_BURSTS_IN, CEL_ARM_PAST, CEL_AIMS, CEL_FIRES, CELS } CelId;

/* `id`'s pixels, CEL_W a row, as indexes into its 256 colours (BGR555), 0
 * clear. False where the cartridge is not there. */
bool cel_read(CelId id, uint8_t *px, uint16_t colour[256]);

#endif

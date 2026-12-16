#ifndef CW_ROM_BLUE_H
#define CW_ROM_BLUE_H

#include <stdint.h>

/* Prepare the verified Blue Moon buffer for BN4's shared recipes, once.
 * Only for reading content, never for a file copy or the reference core. */
void rom_blue_prepare(uint8_t *data);

#endif

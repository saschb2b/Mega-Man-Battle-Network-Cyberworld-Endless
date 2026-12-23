/* Room inside the two other games' 8 MB for the pages gpSP copies as the
 * engine writes them (src/emu/emu_gpsp.c): what the engine never reads of
 * BN5 and BN4, a page at a time. The PSP's heap would need another 4.1 MB.
 * docs/engine/emulation/small-handhelds.md */
#ifndef CW_ROM_SPARE_H
#define CW_ROM_SPARE_H

#include <stdint.h>

#define ROM_SPARE_PAGE 32768u   /* gpSP's page of the ROM, at any address of four bytes */

/* The next one, each given once; NULL when all are taken. */
uint8_t *rom_spare_page(void);

/* A developer's build of any other system writes 0xDB over all of them as
 * the core starts. Whatever reads there after all shows on this computer
 * and in the scenarios, not first on a PSP. */
void rom_spare_poison(void);

#endif

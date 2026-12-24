/* A visit's writes into the core's ROM copy, taken back at its end (the
 * keynote's hall, docs/game/keynote.md): between rom_undo_begin and
 * rom_undo_end every 256 bytes the engine writes into are kept as they
 * were before the first write, and put back. A core's state holds no ROM,
 * so with one of those (emu_snapshot) the whole game stands as it stood,
 * whatever room of the free space (free_space.plan) and whichever of BN6's
 * tables the visit borrowed. Hooks are the core's own, not writes: none
 * may be set during a visit. */
#ifndef CW_ROM_UNDO_H
#define CW_ROM_UNDO_H

#include <stdbool.h>
#include <stdint.h>

bool rom_undo_begin(void);   /* false for want of memory: no visit then */
bool rom_undo_on(void);      /* a visit is on */
/* `len` bytes at `at` are about to be written (emu.c's and emu_gpsp.c's
 * writes call it); nothing but a comparison while no visit is on. */
void rom_undo_note(uint32_t at, uint32_t len);
/* All put back; false where a page could not be kept for want of memory
 * (told on stderr), the others put back all the same. */
bool rom_undo_end(void);

#endif

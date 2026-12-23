/* A visit's writes into the ROM copy taken back (src/emu/rom_undo.c), on
 * test_emu.c's core after its emu_init (tests/test_rom_undo.c). The checks
 * that failed. */
#ifndef CW_TEST_ROM_UNDO_H
#define CW_TEST_ROM_UNDO_H

int rom_undo_checks(void);

#endif

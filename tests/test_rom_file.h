/* ROM-free checks of a ROM's file (src/core/rom_file.c, inflate.c): raw
 * DEFLATE's three kinds of block, and .zips holding a made-up .gba stored,
 * deflated, or none; their failure count. */
#ifndef CW_TEST_ROM_FILE_H
#define CW_TEST_ROM_FILE_H

int test_rom_file(void);

#endif

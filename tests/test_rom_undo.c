/* What a visit writes into the ROM copy, through each of emu.c's writes, is
 * gone at its end (src/emu/rom_undo.c, the keynote's hall): a page written
 * twice as it was before the first, one that holds the end of a region of
 * the free space and the start of the next, a write over many pages. What
 * was written before the visit and after it stays, and the RAM is not its. */
#include "test_rom_undo.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "debug.h"
#include "emu.h"
#include "free_space.h"
#include "free_space_watch.h"
#include "rom_undo.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define HALL FREE_KEYNOTE_HALL
#define EDGE FREE_NO_MYSTERY   /* (where FREE_CALL_RETURN ends, in the middle of a page) */
#define RAM 0x02030000u

/* (rom_undo.c's debug line is the game's) */
bool emu_debug_on(void) { return false; }

int rom_undo_checks(void) {
	static uint8_t many[3000], back[sizeof many];
	int strays = free_space_strays();
	memset(many, 0x5A, sizeof many);
	emu_write32(HALL + 0x10, 0x11111111);
	emu_write32(EDGE - 4, 0x22222222);
	emu_write32(EDGE, 0x33333333);
	uint32_t code = emu_read32(0x080000D0);
	emu_read_bytes(HALL + 0x1000, back, sizeof back);

	CHECK(rom_undo_begin(), "no memory for a visit");
	emu_write32(HALL + 0x10, 0xAAAAAAAA);
	emu_write8(HALL + 0x11, 0xBB);
	emu_write32(HALL + 0x10, 0xCCCCCCCC);
	emu_write(HALL + 0x1000, many, sizeof many);
	emu_write_audio(HALL + 0x3000, many, NULL, 64);
	emu_write32(EDGE - 4, 0xDDDDDDDD);
	emu_write32(EDGE, 0xEEEEEEEE);
	emu_write32(0x080000D0, 0);
	emu_write32(RAM, 0x44444444);
	CHECK(emu_read32(HALL + 0x10) == 0xCCCCCCCC && emu_read8(HALL + 0x1000 + sizeof many - 1) == 0x5A, "the visit's own writes stand while it is on");
	CHECK(rom_undo_end(), "all of it kept");

	CHECK(emu_read32(HALL + 0x10) == 0x11111111, "a page written three times: %08x, not as before the first", emu_read32(HALL + 0x10));
	CHECK(emu_read32(EDGE - 4) == 0x22222222 && emu_read32(EDGE) == 0x33333333, "two regions' edge: %08x %08x", emu_read32(EDGE - 4), emu_read32(EDGE));
	CHECK(emu_read32(0x080000D0) == code, "BN6's own bytes: %08x, not %08x", emu_read32(0x080000D0), code);
	emu_read_bytes(HALL + 0x1000, many, sizeof many);
	CHECK(!memcmp(many, back, sizeof many), "a write over twelve pages is still there");
	CHECK(emu_read32(HALL + 0x3000) == 0xFFFFFFFF, "the sound's write: %08x, not the copy's fill", emu_read32(HALL + 0x3000));
	CHECK(emu_read32(RAM) == 0x44444444, "the RAM's word %08x is the state's to put back", emu_read32(RAM));

	/* (none on: a write stays, and an end alone does nothing) */
	emu_write32(HALL + 0x10, 0x55555555);
	CHECK(rom_undo_end() && emu_read32(HALL + 0x10) == 0x55555555, "a write after the visit: %08x", emu_read32(HALL + 0x10));
	CHECK(free_space_strays() == strays, "a put-back write ran over two regions");
	return failures;
}

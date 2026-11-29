/* HPMemory past 1000 max HP (hpmemory_cap.h; issue 934). */
#include "hpmemory_cap.h"

#include <stdio.h>

#include "bn6.h"
#include "bytes.h"
#include "claims.h"
#include "emu.h"
#include "rom.h"

#define BUS 0x08000000u
#define HP_MEMORY_CLAIMS "HPMemory's cap"

void hpmemory_cap_install(void) {
	if (!emu_ready() || !R.data) return;
	if (emu_read32(BN6_HP_MEMORY_CAP) == HPMEMORY_CEILING) return;
	/* (BN6's own word, as the player's ROM has it: the patch is for that
	 * ROM alone) */
	if (rom_u32(BN6_HP_MEMORY_CAP - BUS) != BN6_HP_MEMORY_LIMIT) {
		fprintf(stderr, "hpmemory cap: BN6's HPMemory word is not %u here; the cap stays\n", (unsigned)BN6_HP_MEMORY_LIMIT);
		return;
	}
	uint8_t v[4];
	put32(v, HPMEMORY_CEILING);
	claims_begin(HP_MEMORY_CLAIMS);
	emu_write(BN6_HP_MEMORY_CAP, v, sizeof v);
	claims_end();
}

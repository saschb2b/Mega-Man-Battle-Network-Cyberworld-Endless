/* BN6's chip charge and a chip past BN6's ids (xchips_charge.h). */
#include "xchips_charge.h"

#include <stdint.h>
#include <stdio.h>

#include "bn6_forms.h"
#include "emu.h"
#include "rom.h"

#define BUS 0x08000000u

/* BN6_CHARGE_IDS, BN6's halfwords and ours, the chip in r0. The branch goes on to its record, the one past it to the
 * test's no, both BN6's own; the word the push leaves on the stack is the one BN6's two instructions leave there. BN6
 * tells the same eleven apart this way in the hand (0x08010918) */
static const struct { uint16_t was, now; } ids[] = {
	{ 0xB081, 0xB401 },   /* sub sp,#4         push {r0} */
	{ 0x9000, 0x496A },   /* str r0,[sp]       ldr r1,=0x190 (BN6_CHARGE_IDS_FIRST) */
	{ 0x4969, 0x1A41 },   /* ldr r1,=0x190     subs r1,r0,r1 */
	{ 0x4288, 0x2900 | (BN6_CROSS_CHIPS_COUNT - 1) },   /* cmp r0,r1         cmp r1,#10 */
	{ 0xDB00, 0xD800 },   /* blt the record    bhi the record: below them, wrapped round, or past them */
};
#define NIDS (sizeof ids / sizeof *ids)

bool xchips_charge_install(void) {
	bool own = emu_read32(BN6_CHARGE_IDS_FIRST) == BN6_CROSS_CHIPS && rom_u32(BN6_CHARGE_IDS_FIRST - BUS) == BN6_CROSS_CHIPS;
	for (uint32_t i = 0; own && i < NIDS; ++i)
		own = emu_read16(BN6_CHARGE_IDS + 2 * i) == ids[i].was && rom_u16(BN6_CHARGE_IDS + 2 * i - BUS) == ids[i].was;
	if (!own) {
		fprintf(stderr, "chips: BN6's chip charge is not the code expected at %08x: a Cross charges BN6's own chips alone\n", (unsigned)BN6_CHARGE_IDS);
		return false;
	}
	uint8_t code[2 * NIDS];
	for (uint32_t i = 0; i < NIDS; ++i) {
		code[2 * i] = (uint8_t)ids[i].now;
		code[2 * i + 1] = (uint8_t)(ids[i].now >> 8);
	}
	emu_write(BN6_CHARGE_IDS, code, sizeof code);
	return true;
}

/* BN4's tournament venue in BN6 (xnavi_venue.h). */
#include "xnavi_venue.h"

#include <stdio.h>
#include <stdlib.h>

#include "bn4_tournament.h"
#include "bn6.h"
#include "bytes.h"
#include "debug.h"
#include "emu.h"
#include "free_space.h"
#include "rom.h"
#include "xnavi.h"

#define BUS            0x08000000u
#define LIST_OBJECTS   7
#define PROJECTOR_AT   FREE_VENUE
#define PROJECTOR_END  (FREE_VENUE + 0x1000u)
#define HOLOGRAM_AT    PROJECTOR_END
#define HOLOGRAM_END   FREE_VENUE_END

/* BN6's list-7 entry `slot`, where it still points at Gregar's placeholder
 * in the player's ROM (a free number: docs/rom/); 0 else */
static uint32_t free_entry(int slot) {
	if (!R.data || !R.layout || !R.layout->sprite_lists) return 0;
	uint32_t at = get32(R.data + R.layout->sprite_lists + LIST_OBJECTS * 4u) - BUS + (uint32_t)slot * 4u;
	return at + 4 <= ROM_SIZE && get32(R.data + at) == XNAVI_OBJECT_PLACEHOLDER ? BUS + at : 0;
}

int xnavi_projector(int rank) {
	static const uint8_t sprite[3] = { BN4_PROJECTOR_DEN, BN4_PROJECTOR_EAGLE, BN4_PROJECTOR_RED_SUN };
	const XRom *x = &XR[XROM_BN4_RED_SUN_US];
	uint32_t entry = free_entry(BN6_PROJECTOR_SLOT), len;
	if (!entry || !x->data || !x->layout->sprite_lists) return -1;
	uint8_t *d = xnavi_sprite_bytes(x->data, x->layout->sprite_lists, LIST_OBJECTS, sprite[rank < 0 ? 0 : rank > 2 ? 2 : rank], &len);
	if (!d || PROJECTOR_AT + len > PROJECTOR_END) { free(d); return -1; }
	emu_write(PROJECTOR_AT, d, len);
	free(d);
	emu_write32(entry, PROJECTOR_AT);
	if (emu_debug_on()) fprintf(stderr, "venue: BN4's projector of rank %d at list 7 %#x, %u bytes\n", rank, BN6_PROJECTOR_SLOT, (unsigned)len);
	return BN6_PROJECTOR_SLOT;
}

/* a palette colour (BGR555) as a hologram's: its brightness alone, in cyan
 * towards white (BN4's own hologram palettes: docs/rom/bn4.md) */
static uint16_t cyan(uint16_t c) {
	int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31, l = (r + 2 * g + b) / 4;
	r = l * 14 / 31;
	g = 9 + l * 22 / 31;
	b = 13 + l * 18 / 31;
	return (uint16_t)(r | g << 5 | b << 10 | (c & 0x8000));
}

int xnavi_hologram(int xrom, int list, int index) {
	const uint8_t *rom = xrom < 0 ? R.data : xrom < XROM_COUNT ? XR[xrom].data : NULL;
	uint32_t lists = !rom ? 0 : xrom < 0 ? R.layout->sprite_lists : XR[xrom].layout->sprite_lists;
	uint32_t entry = free_entry(BN6_HOLOGRAM_SLOT), len;
	if (!entry || !lists) return -1;
	uint8_t *d = xnavi_sprite_bytes(rom, lists, list, index, &len);
	if (!d || len <= 4 || HOLOGRAM_AT + len > HOLOGRAM_END) { free(d); return -1; }
	xnavi_tint(d + 4, len - 4, cyan);
	emu_write(HOLOGRAM_AT, d, len);
	free(d);
	emu_write32(entry, HOLOGRAM_AT);
	if (emu_debug_on()) fprintf(stderr, "venue: a hologram of list %d %#x (rom %d) at list 7 %#x, %u bytes\n", list, index, xrom, BN6_HOLOGRAM_SLOT, (unsigned)len);
	return BN6_HOLOGRAM_SLOT;
}

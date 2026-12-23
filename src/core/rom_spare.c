/* rom_spare.h. BN5's room is what no piece of the cartridge fills in its
 * prepared view (rom_ds.c); BN4's is what the engine has no use for.
 * Every scenario was played on 23 December 2026 with a mark for each 4 KB
 * read of a view, once with Red Sun and once with Blue Moon, and no page of
 * these was ever marked. A feature that comes to want one of them takes its
 * line out here (the poison says so: rom_spare_poison). The Japanese
 * cartridges and Blue Moon are laid out as Red Sun, 1,392 bytes apart at
 * most, but for their titles, so each span keeps 4 KB clear of what is read
 * beside it. */
#include "rom_spare.h"

#include <stddef.h>
#include <string.h>

#include "rom.h"
#include "rom_ds.h"

static const struct { uint32_t from, to; } bn4_unread[] = {
	{ 0x751000, 0x7D8000 },   /* its story's words, */
	{ 0x7DF400, 0x7EF400 },   /* ... between a Japanese cartridge's title and a USA one's (launcher_label.c), */
	{ 0x7F5400, 0x800000 },   /* ... and the end of the cartridge */
	{ 0x688000, 0x6C3000 },   /* its menus' pictures */
	{ 0x6C9000, 0x703000 },   /* ... and the rest of them, its menus' sprites */
	{ 0x4E8000, 0x572000 },   /* its towns: map groups 0 to 5, their tiles, colours and maps, */
	{ 0x579000, 0x586000 },   /* ... but for NAXA's control room, in Dr. Hikari's lab (sci_lab.c) */
	{ 0x61D000, 0x637000 },   /* ... where their walls and steps are */
	{ 0x3E9000, 0x44F000 },   /* its people and Navis as they walk its maps (sprite list 6), as far as MegaMan, who falls into the Net (jack_in_diver.c) */
};

static uint8_t *bn4_page(void) {
	static size_t span;
	static uint32_t used;
	if (!xrom_loaded(XROM_BN4_RED_SUN_US)) return NULL;
	for (; span < sizeof bn4_unread / sizeof *bn4_unread; ++span, used = 0) {
		uint32_t at = bn4_unread[span].from + used;
		if (at + ROM_SPARE_PAGE > bn4_unread[span].to) continue;
		used += ROM_SPARE_PAGE;
		return XR[XROM_BN4_RED_SUN_US].data + at;
	}
	return NULL;
}

uint8_t *rom_spare_page(void) {
	uint8_t *p = rom_ds_spare_page();
	return p ? p : bn4_page();
}

void rom_spare_poison(void) {
	for (uint8_t *p; (p = rom_spare_page()); ) memset(p, 0xDB, ROM_SPARE_PAGE);
}

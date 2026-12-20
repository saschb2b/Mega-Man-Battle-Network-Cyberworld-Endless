/* The ROMs as the launcher has them (launcher_roms.c): which cartridge is
 * read, what a file chosen or dropped turns out to be, the copies kept in
 * the ROM folder, the ROM folder looked at again, and the first visit (launcher.ini in the data folder). */
#ifndef CW_LAUNCHER_ROMS_H
#define CW_LAUNCHER_ROMS_H

#include <stdbool.h>
#include <stddef.h>

#include "launcher_text.h"

/* Whether cartridge `slot` (launcher_text.h's SLOT_*) is read: BN6's ROM
 * (rom.h's R) or an extra one's (XR) */
bool roms_have(int slot);
/* ... whether it is on the screen: BN6's always, an extra one's where its
 * ROM is offered (rom.h's xrom_offered) */
bool roms_shown(int slot);
/* One selection, drop or automatic scan. Initialise before with the
 * slots already in use. The rest starts empty. */
typedef struct {
	unsigned before, local, already;
	int rejected;
	bool copy_failed;
	char problem[400], near_miss[SLOTS][400];
	char beside[1024];
} RomScan;
void roms_take(const char *path, RomScan *scan);
void roms_reload(const char *rom_dir, bool defaults, RomScan *scan);
/* Keep new copies once and return the colour and words of the result. */
int roms_result(RomScan *scan, const char *rom_dir, char *out, size_t n);

/* The first complete start shows the verified set. An older launcher.ini
 * also counts as a visit, but can never substitute for a missing file. */
bool roms_visited(void);
void roms_record_write(void);

#endif

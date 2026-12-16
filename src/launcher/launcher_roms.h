/* The ROMs as the launcher has them (launcher_roms.c): which cartridge is
 * read, what a file chosen or dropped turns out to be, the copies kept in
 * the ROM folder, the ROM folder looked at again, and what the last start
 * played with (launcher.ini in the data folder). */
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
/* The cartridges shown, as bits (1 << SLOT_*); `read` those read alone */
unsigned roms_shown_set(bool read);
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

/* What a start played with: each cartridge's ROM read or not
 * (launcher_text.h's SLOT_*) */
typedef struct {
	bool known;     /* (false: no start has passed the launcher yet) */
	bool have[SLOTS];
} RomRecord;
RomRecord roms_record_read(void);
/* ... this start's: as read now, and written */
RomRecord roms_record_now(void);
void roms_record_write(void);
/* Whether the launcher shows at a start (`asked`: --launcher open, the
 * icon's ROMs shortcut), with the ROMs found now and the last start's: no
 * BN6, a first start, or an extra one gone since the last (one newly
 * found is said on the title) */
static inline bool roms_launcher_wanted(bool asked, RomRecord now, RomRecord last) {
	for (int s = 0; s < SLOTS; ++s)
		if (!now.have[s] && (last.have[s] || (ROMS_REQUIRED & (1u << s)))) return true;
	return asked || !last.known;
}

#endif

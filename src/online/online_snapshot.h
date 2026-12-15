/* The carried MegaMan's data, read without changing his run (issue #120).
 * A local experiment record; it is deliberately not a network format. */
#ifndef CW_ONLINE_SNAPSHOT_H
#define CW_ONLINE_SNAPSHOT_H

#include <stdbool.h>
#include <stdint.h>

#include "bn6.h"
#include "looks.h"
#include "online_types.h"

#define ONLINE_PACK_IDS 512
#define ONLINE_BOARD_BYTES (BN6_NAVICUST_SLOTS * 8)
#define ONLINE_BOARD_CELLS 49
#define ONLINE_FOLDERS 3   /* Folder 1, Folder 2 and the Extra folder: BN6_FOLDER_ENTRIES each, 0x3C apart */

typedef struct {
	uint16_t folder[BN6_FOLDER_ENTRIES];   /* the folder carried: the first, until arena_format_carry picks one */
	uint8_t pack[ONLINE_PACK_IDS][BN6_PACK_ENTRY];
	uint8_t board[ONLINE_BOARD_BYTES];
	uint8_t grid[ONLINE_BOARD_CELLS];
	uint16_t hp, max_hp, base_hp;
	uint8_t attack, speed, charge;
	uint8_t regular_mb, mega_limit, giga_limit, regular, tag[2];
	uint8_t crosses, souls, beast;
	/* all three folders as the run holds them, and each one's Regular and
	 * TagChips (0xFF none; the Extra folder has none of its own) */
	uint16_t folders[ONLINE_FOLDERS][BN6_FOLDER_ENTRIES];
	uint8_t regulars[ONLINE_FOLDERS], tags[ONLINE_FOLDERS][2];
	/* a shared dive's: his crew's pull-back spent this dive (crew_pull.h),
	 * the loadout's flags' second bit (v22) */
	bool pulled;
	uint16_t call_hp;   /* a shared run only, one plus HP (1 deleted). 0 in the Square */
	/* his look, where it is not BN6's own colours (the loadout's flags'
	 * third bit): the shared dive's field draws each seat's MegaMan in it
	 * (party_looks.h; issue #879) */
	bool looked;
	Look look;
} OnlineLoadout;

/* Between emulator frames. The caller supplies souls_held(), which is a
 * run-side record rather than BN6 RAM. False before the folder/pack exist. */
bool online_snapshot_read(OnlineLoadout *out, unsigned souls);
bool online_snapshot_square(OnlineLoadout *out, unsigned souls);

/* ... from another core's memory, a byte at a time (the Arena's reading
 * of a checkpoint's state: arena_carry.c) */
typedef struct {
	uint8_t (*read8)(void *context, uint32_t address);
	void *context;
} OnlineMemory;
bool online_snapshot_read_from(const OnlineMemory *m, OnlineLoadout *out, unsigned souls);

/* The public card of the MegaMan carried, as the others read it: his HP
 * and buster, his Crosses and Souls, the NaviCust's colours, and the run's
 * layer `depth` and its act (`short_net`: the short net's), with the
 * profile's best layer and marks */
void online_snapshot_card(const OnlineLoadout *navi, int depth, bool short_net, int best_depth, unsigned marks, OnlineProfile *out);

#endif

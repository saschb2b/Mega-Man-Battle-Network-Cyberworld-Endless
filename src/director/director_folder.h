/* The run's chips in the game (director_folder.c), for the director's other parts. */
#ifndef CW_DIRECTOR_FOLDER_H
#define CW_DIRECTOR_FOLDER_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "flags.h"

/* partner_folder.c and partner_words.c */
/* The same destination before a Team change and on confirmation.
 * slot is zero-based across the three folders, -1 for the Pack. */
typedef struct {
	int slot;
	uint16_t entry;
	bool in_use;
} PartnerPlace;
PartnerPlace partner_place(void);
int partner_matches(int slot, int code);
void partner_equip(void);
void partner_start_battle(void);
void partner_words(void);
void folder_now(uint16_t folder[BN6_FOLDER_ENTRIES]);
void folder_made_save(void);
void folder_made_load(void);
void note_folder_codes(void);
/* The Souls the layer was made with (souls_layer_bn5) for its finds and stock
 * again on a CONTINUE, after souls_load (loot_souls.h) */
void folder_souls_load(void);
void own_folder_chips(void);
void own_library_chips(void);
void dev_folder(void);
/* The starting folders' milestones (meta.h) a battle of the run reached:
 * a chip MegaMan used (EV_CHIP_WATCHED's), a guardian deleted */
void folder_milestone_chip(int id);
void folder_milestone_guardian(void);
/* The enemies' panels standing on the field now (theirs and not holes,
 * BN6_FIELD_PANELS), read each battle frame; and a battle's end, won or
 * lost, with the last frame's count (Breaker's milestone) */
int folder_foe_ground(void);
void folder_milestone_battle(bool won, int ground);

/* The pack's ids: BN6's pack holds 0-319 (eToolkit +0x4C, 12 bytes an id;
 * past it lie the key items' counts: a BblStar2 bought once read as no
 * change), its extension 411-511 and, in the entries of 320-410, which no
 * pack counts, the ids 512-602 (BN6_PACK_EXT), and the cart's save RAM
 * the ids from 635 (BN6_PACK_SAVE), which the engine points BN6's pack
 * routines at: bn6_pack_entry, src/emu/xchips_pack.c. Every id is asked;
 * one without an entry (a Program Advance's, a pseudo-chip's) has none. */
#define PACK_CHIPS BN6_PACK_SAVE_END
/* Chip `id`'s pack entry, a bus address (12 bytes: a count per code of its
 * record's four, then four u16 order stamps), 0 where the pack cannot be
 * read or counts none of the id (a Program Advance, a pseudo-chip) */
uint32_t pack_entry(int id);
/* A chip's copies in the Pack and the folder, -1 where they cannot be read */
int chip_copies(int id);
/* The dev step "chip ID" alone: what the game holds of chip `id` (the
 * pack's counts and order stamps, the folder's copies, the Library),
 * printed; nothing changed */
void pack_report(int id);
/* Whether the pack lists chip `id`: BN6's 1-314, as its list does (0x13A,
 * BN6_PACK_LIST_END), and the registry's of BN5's */
bool pack_listed(int id);

/* Whether the run's folder holds chips of BN5's that sit out for want of
 * its ROM (their placeholders: src/core/chips.h) */
bool folder_old_chips_out(void);
void set_start_folder(void);
void star_records(bool on);
void star_folder_pack(void);
void library_to_game(void);
void library_from_game(void);
/* A chip past 511 given (EV_CHIP_GIVEN_WIDE): into the Library at once. */
void library_chip_given(int id);
void programs_from_game(void);
void bugfrag_trade(void);
/* What MegaMan holds, for a state (director_describe; tests/scenarios
 * reads them): `chips` the chips he owns, the Folder's and the Pack's (BN6's
 * pack counts both), copies counted, `programs` the
 * NaviCust programs of every colour, placed or not, `unlockers` and
 * `rushfood` the keys a lock asks for, `regmemory` the Reg memory's MB;
 * nothing changed */
void holds_describe(FILE *f);
/* ... and the folder the next battle draws from, for a state (pet.h):
 * `folder first NAME CODE sum XXXX`, its first chip and a sum over all
 * thirty, so a chip swapped in shows; nothing changed */
void folder_describe(FILE *f);

#endif

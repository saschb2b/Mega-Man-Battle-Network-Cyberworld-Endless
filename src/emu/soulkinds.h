/* BN6's chips as BN5's UNITE reads them (the Souls track's S2; docs/
 * docs/multirom/souls.md): a Soul unites with the last chip
 * picked of its kind, and BN5 tells a chip's kind and whether it is a
 * DarkChip from its own record (BN5_CHIP_KIND, its +9's 0x20). A chip of
 * BN6's goes into BN5's battles as BN5's chip of its name (the guest
 * battles' rule, xchips.h), so its kind there is BN5's chip's: BN6's own
 * kind is taken only where BN5 has no chip of its name, read by name
 * (BN6 has neither Recovery nor Invisible, and numbers the rest otherwise:
 * soulkinds_bn5). The same chip lights the same Soul in both nets. */
#ifndef CW_SOULKINDS_H
#define CW_SOULKINDS_H

#include <stdbool.h>
#include <stdint.h>

#define SOULKIND_NONE 12   /* BN5_CHIP_KIND: no kind (BN5's 12) */

/* BN6's kind (BN6_CHIP_ELEMENT: 0 Fire, 1 Aqua, 2 Elec, 3 Wood, 4 Plus,
 * 5 Sword, 6 Cursor, 7 Obstacle, 8 Wind, 9 Break, 10 none) as BN5 numbers
 * the kind of that name (BN5_CHIP_KIND); SOULKIND_NONE for none and for
 * any other number */
int soulkinds_bn5(int bn6_kind);

/* Each chip a folder holds (1-511: BN6's, and the registry's of BN5's,
 * chips.h) its kind and DarkChip as BN5 has them, from both ROMs' records
 * and names (R, XR; the records as the game reads them): once, after both
 * are read; false where BN5's ROM is not */
bool soulkinds_make(void);
/* (after soulkinds_make) BN6 chip `chip`'s kind as BN5 has it, SOULKIND_NONE
 * where none; and whether BN5 counts it a DarkChip */
int soulkinds_of(int chip);
bool soulkinds_dark(int chip);
/* The DS Crosses use the same test in UNITE and when stocking a layer. */
bool soulkinds_cross(int chip, bool sol);
/* ... and its kind as BN4 has it (BN4_CHIP_KIND: BN5's numbers but 8,
 * panel-cracking where BN5's is Cursor), the one BN4's Souls unite by: a
 * BN4 chip's own (the registry's, xreg4_at) or its BN4 namesake's where
 * BN4's ROM is read, else BN5's kind (soulkinds_of) with Cursor none, as
 * BN4 has no Cursor */
int soulkinds_bn4_of(int chip);

/* What UNITE's check reads of the Souls a core has (soulunite.c fills it
 * from BN5's and BN4's ROMs) */
typedef struct {
	const uint8_t *kinds5;   /* BN5's twelve Souls' kinds by its number 1-12 (BN5_SOUL_KINDS) */
	const int8_t *bits5;     /* ... each one's bit in the Souls held, -1 the other version's */
	const uint8_t *kinds4;   /* BN4's moved Souls' kinds in BN5's numbering (soulbn4.h), 0xFF one not read */
	int n4;                  /* ... how many */
	int first4, held4;       /* BN6's Soul number of BN4's first, and its bit in the Souls held */
	unsigned moved4;         /* bit k: BN4's k-th Soul's charged shot stands in this core */
	bool by4;                /* the chip's BN4 kind given (kind4: soulkinds_bn4_of), BN4's Souls lit by it; else by `kind` */
	int kind4;
} SoulTables;
#define SOULKINDS_BN5 12

/* BN5's check of the last chip picked (BN5_UNITE_CHECK), over both games'
 * Souls: BN6's number of the Soul a chip of `kind` lights, 0 none; *chaos
 * 1 for a DarkChip (`dark`) of a BN5 Soul's kind. `held` the Souls held,
 * `used` a side's used word (BN5_SOULS_USED's layout: a Soul's bit, its
 * Chaos Unison's 16 higher). BN5's Soul of the kind comes first where it
 * is this version's and held: lit unless united this battle already. Where
 * it is the other version's or not held, BN4's Soul of the kind, held, its
 * charged shot moved and not united this battle, by the chip's kind as BN4
 * has it where the tables give it (by4); a DarkChip lights none of
 * BN4's (no Chaos Unison of theirs). A run holding both Souls of a kind
 * unites BN5's alone until the owner's call (issue #499). */
int soulkinds_lights(const SoulTables *t, int kind, bool dark, unsigned held, uint32_t used, int *chaos);

#endif

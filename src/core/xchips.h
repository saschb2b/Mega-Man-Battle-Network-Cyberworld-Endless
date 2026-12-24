/* Another game's chips as BN6's, by name (docs/multirom/one-net.md and
 * Guest battles): the tables the translation runs on, worked out from the
 * names and codes it is handed, so the tests run it on made-up ones; and
 * BN5's chips paired with the run's, read from both ROMs as the game runs,
 * on every build (none where BN5's ROM is not read). */
#ifndef CW_XCHIPS_H
#define CW_XCHIPS_H

#include <stdbool.h>
#include <stdint.h>

#define XCHIP_NAME 20   /* a name's room, as ChipInfo's */
#define XCHIPS_BN6 314           /* BN6's standard, Mega and Giga chips, those a folder holds (ids 1-313) */
#define XCHIPS_BN6_STANDARD 203  /* ... its standard ones, 1-202 */

/* BN6's chip of BN5's chip `x`'s name, 0 none (its DarkChips): BN6's
 * chips paired with BN5's of the same name the first time both ROMs are
 * read (BN5's names in BN6's text codes, rom.h's xrom_text_bn6) */
int xchips_bn6_of(int x);
/* The run's chip for BN5's chip `x` (issue #82, docs/multirom/one-net.md, One
 * net): the registry's id for it where it registers it (BN6's own for a
 * name both games have) and it plays in BN6's battles (chips.h,
 * chips_sits_out), else BN6's of its name; 0 none (0 without BN5's ROM) */
int xchips_run_chip(int x);
/* The run's chip of BN5's Darkloid of AI `ai` (bn5.h BN5_NAVI_SHADEMAN
 * and on) in `version` (0 V1, XCHIPS_VERSION_SP, XCHIPS_VERSION_DS): the
 * registry's where it holds him and the chip plays (BN5's ROM read), 0
 * otherwise (docs/game/liberation/building/par-prize.md) */
int xchips_darkloid_chip(int ai, int version);
/* True for a chip of BN5's own that BN5 lets out only while MegaMan is dark
 * (its record's gate: BlakWing, a Navi's DS chip), which in a run is the
 * rest of a battle a dark power ran in (soulmood.h). Used at any other time
 * it does nothing. */
bool xchips_for_dark(int id);
/* BN6's standard chips whose namesake in BN5 is of kind `kind` (its chip
 * records' BN5_CHIP_KIND), their ids into `out`, in BN6's order; how many */
int xchips_kind(int kind, uint16_t *out, int max);
/* A reward entry of BN5's (its rows' and its Mystery Data's: BN6's
 * encoding, bits 14-15 0 a chip with its code << 9, 1 zenny, 2 HP, 3
 * BugFrags; 0xFFFF none) as BN6's: a chip as the registry's id for it
 * (xchips_registry.h: BN6's own for a name both games have), else BN6's
 * of its name, in its code where that record has it, else its *, else its
 * first (xchips_code); XCHIPS_STAND_IN zenny where there is none, or where
 * it sits out of BN6's battles (its code not moved yet, chips.h); the
 * others as they are. A Navi's DS chip comes as his first, which the rest
 * of his row is */
#define XCHIPS_STAND_IN 200
uint16_t xchips_reward_bn6(uint16_t v);
/* ... and one of BN4 Red Sun's (its reward rows', BN4_REWARD_ROWS: BN6's
 * encoding) as BN6's: a chip as the run's chip it is (xchips_bn4_paid),
 * in its code where that record has it, else its *, else its first;
 * XCHIPS_STAND_IN zenny where the run has none, where it is kept out
 * (xchips_kept_out) or where it sits out (its code not moved yet); the
 * others as they are
 * (docs/multirom/bn4.md, Its viruses' rewards) */
uint16_t xchips_reward_bn4(uint16_t v);
/* Ordinary finds never pay out a mode-specific loan, BN4's dark chips or
 * those of BN5's that wait for a DarkChip (xchips_for_dark). BN4's cost 20
 * max HP a battle and BN5's do nothing on their own, which a find cannot
 * say, so the flame and dark victories hand them out
 * (docs/game/meta/darkchips.md, Dark victories). */
bool xchips_kept_out(int id);
/* The run's chip BN4's chip `x` is, 0 none (docs/multirom/bn4-chips.md,
 * the build plan's unit 0): BN6's own of its name, whatever their classes;
 * else the registry's own id of BN5's chip of its name (BN5's ROM read);
 * else, for an SP or DS, the run's chip of its V1's Navi in that version
 * (xchips_v1_of, xchips_sp); a pseudo-chip or Program Advance none.
 * Read once both ROMs are (0 without BN4's). */
int xchips_bn4_paid(int x);
/* ... and BN4's chip `x`'s run id by its name alone, whatever its class:
 * a chip no folder holds that a Soul's shot names (JunkSoul's Poltrgst,
 * BN4's 381, a secret one), the run's of that name; 0 none */
int xchips_bn4_named(int x);

/* A Navi chip's version, its record's first parameter in BN4 and BN5 alike
 * (BN6 numbers its own otherwise: xchips_sp) */
#define XCHIPS_VERSION_SP 3
#define XCHIPS_VERSION_DS 4
#define XCHIPS_GIGA 2        /* a record's class (BN4's +8, BN6's library type): 0 standard, 1 Mega, 2 Giga, more no folder chip */
/* The V1 of BN4's Navi chip `x` of n (its records' versions, family <<
 * 8 | subfamily and classes): where `x` is an SP or DS Mega, the Mega one
 * (SP) or two (DS) ids before it of version 0 and the same family and
 * subfamily, as BN4 orders them; 0 otherwise. */
int xchips_v1_of(const uint8_t *version, const uint16_t *navi, const uint8_t *cls, int n, int x);
/* Whether BN6's chip `id` is a Navi's SP: from HeatMan's on its Navis'
 * chips are V1, EX and SP in turn (their names' marks, tools/
 * chip_namesakes.py) */
#define XCHIPS_SP_FIRST 226
#define XCHIPS_SP_LAST 277
bool xchips_sp(int id);

/* The number of the name of chip `id` of game `game` (6 a run's chip,
 * BN6's or the registry's; 5 and 4 BN5's and BN4's), 0 none: two chips
 * have one number where the USA cartridges spell their names alike
 * (xchips_names.inc), so chips pair the same whichever cartridges are
 * read, a Japanese one's names spelt otherwise (docs/rom/japan.md). */
int xchips_name_no(int game, int id);

/* Pairs BN6's chips 1 to n6 - 1 with the other game's 1 to nx - 1 whose
 * names' numbers match (names6[i] and namesx[j], 0 for none): to_x[i] the other
 * game's chip of BN6's chip i's name (its first), from_x[j] BN6's chip of
 * the other game's chip j's name (its first), 0 for none; how many of
 * BN6's chips paired. */
int xchips_pair(const uint16_t *names6, int n6, const uint16_t *namesx, int nx, uint16_t *to_x, uint16_t *from_x);

/* The code a chip whose record holds `codes` (its four: 0-25 A to Z, 26 *,
 * 0xFF none) takes for `code`, crossing between the games: `code` where
 * the record has it, else its *, else its first; `code` where it has none.
 * A chip in a code its record lacks is drawn as nothing in BN5's Custom
 * screen. */
int xchips_code(const uint8_t codes[4], int code);

/* The chips of a folder (n BN6 entries, chip | code << 9; 0 and 0xFFFF
 * empty) that sit out where to_x (n6 long) pairs none: each chip once, in
 * the folder's order, the first `max` into `out`; how many there are. */
int xchips_out(const uint16_t *folder, int n, const uint16_t *to_x, int n6, uint16_t *out, int max);

/* A reward in one of the folder's codes (folder: three, 1 + the letter, 0
 * none) where both games' records of the chip have it (bn6 and other: four
 * codes each, as xchips_code's), on every other `row` of a virus's rows (a
 * reward's row comes of the busting level): about half the chips a battle
 * gives, as BN6's rewards lean to the folder; `code` itself elsewhere. */
int xchips_fit(const uint8_t other[4], const uint8_t bn6[4], const uint8_t folder[3], int code, int row);

#endif

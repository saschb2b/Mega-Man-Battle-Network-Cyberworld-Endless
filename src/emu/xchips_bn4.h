/* BN4's chips' code as units moved into BN6's battle engine
 * (docs/multirom/bn4-chips.md, The build plan's units 3 and 5;
 * docs/devtools/chip-recipe-generator.md, The BN4 path): a unit is one
 * routine of BN4's support state's table (BN4_CHIP_ROUTINES, its support
 * and Navi chips' by subfamily), a spawner of a fourth-kind object, with
 * that object's type and every routine and object it reaches that BN6 has
 * no twin of. Numbers alone, written by tools/xchiprecipe_bn4.py from the
 * two ROMs into xchips_bn4.c; src/emu/xchips_code.c installs them where
 * BN4's ROM is read, each at BN6's grown support routines' XC4_FIRST_SUPPORT
 * + BN4's subfamily (a routine of BN4's misc state's table, BN4_MISC_ROUTINES,
 * likewise in BN6's misc routines grown, XC4_MISC), which its chips' records take under BN6's support
 * family (the registry's XREG_MOVED rows, src/core/xchips_registry_bn4.c). */
#ifndef CW_XCHIPS_BN4_H
#define CW_XCHIPS_BN4_H

#include "bn6_forms.h"
#include "free_space.h"
#include "xattack_grow.h"
#include "xchips_bn5.h"

/* Their places, FREE_BN4_CHIPS (free_space.plan): */
#define XC4_HOMES     FREE_BN4_CHIPS       /* each unit's home, XC4_HOME_SIZE apart: its veneers (XC4_HOME_VENEERS bytes), then */
#define XC4_HOME_SIZE 0x400u
#define XC4_HOME_VENEERS 0x300u            /* ... its shims (xvirus_shim.h: a sound past a byte played through one), which the installer
                                              puts at its code's `home` + XV_HOME_SHIMS: */
#define XC4_SHIMS_HOME(home) ((home) + XC4_HOME_VENEERS - XV_HOME_SHIMS)
#define XC4_WAIT_SIZE 0x40u               /* ... and, where the unit waits (XChipUnit.wait), its wrapper at its home's end, the
                                              project's own Thumb (xchips_code.c wait_stage): the misc run's routine each frame
                                              of the wait, which calls the unit's routine once and counts as BN4's run does */
#define XC4_HOME_WAIT (XC4_HOME_SIZE - XC4_WAIT_SIZE)
#define XC4_HOME_R3   (XC4_HOME_SIZE - 0x10u)  /* ... or, where a Navi chip's spawner is handed r3 (XChipUnit.r3: no wait or step-in
                                              sound of its own), its wrapper in the last 0x10 bytes there: */
#define XC4_R3_SIDE   1                    /* ... his side, from the user BN6's object hands in r5 (RollAro's), */
#define XC4_R3_ZERO   2                    /* ... or 0 (ColdMan's height), */
#define XC4_R3_SIDE_XY 3                   /* ... or his side with his panel joined into r1 (the column | the row << 8: MetalMan's),
                                              its wrapper 0x14 bytes, from XC4_HOME_R3_XY */
#define XC4_HOME_R3_XY (XC4_HOME_SIZE - 0x14u)
#define XC4_HOME_STATES (XC4_HOME_WAIT - 0x40u)   /* ... and, where its moved object is an actor (its code's `states`: an
                                                     object the actors' runner runs, TimeBomb's bomb), its state table in
                                                     BN6's layout, XV_STATES_MAX entries at most, which the object's update's
                                                     pool word names (a number row of its code) */
#define XC4_HOME_IN_NOW XC4_HOME_STATES   /* ... and, where its object steps MegaMan in at once (XChipUnit.in_now), its state 8's stub
                                              there (no actor's states and no waits' stubs in such a unit) */
#define XC4_UNITS     96                   /* ... maximum combined chip and Navi units */
#define XC4_CODE      (XC4_HOMES + XC4_HOME_SIZE * XC4_UNITS)   /* the units' code, block by block, to: */
#define XC4_ART       (FREE_BN4_CHIPS + 0x30000u)                /* the room what they draw is put into as an object loads it
                                                                   * (xchips_bn4_art.h; the code's room 96 KB), to: */
#define XC4_END       XC4_PAGE
#define XC4_PAGE      (FREE_BN4_CHIPS_END - 0xA00u)   /* BN4's chips' page of the second-level dispatch (xvirus_dispatch.h): */
#define XC4_PAGE_MOVED XC4_PAGE            /* ... its MOVED table, 256 words by BN4's own third-kind type, */
#define XC4_PAGE_CODE (XC4_PAGE + 0x400u)  /* ... its code, the project's own Thumb: its dispatch type's routine, */
#define XC4_PAGE_CODE_SIZE 0x100u
#define XV_SPAWN4_3   (XC4_PAGE_CODE + 0x20u)   /* ... its spawners, as XV_SPAWN_3, XV_SPAWN_3_LAST and XV_SPAWN_3_FIRST (BN4's 0x080032F0, */
#define XV_SPAWN4_3_LAST (XC4_PAGE_CODE + 0x60u)   /* ... 0x0800330C, */
#define XV_SPAWN4_3_FIRST (XC4_PAGE_CODE + 0xA0u)  /* ... 0x08003328) */
#define XC4_FIRST_ACTOR FREE_BN4_CHIP_STUBS /* a side's first actor (r0 the side): the first of its four in BN6's battle state's
                                       * actors (BN6_BATTLE_PLAYERS + side * BN6_BATTLE_PLAYER_STEP) that is one, else 0; BN4's
                                       * 0x0800C456 for the other side's three, which BN6's twin (0x080103BC) answers with its
                                       * MegaMan alone: the project's own Thumb (xchips_code.c), BugCurse's target */
/* Where a unit's code and art may go and its calls go besides BN6's routines (xvirus_recipe.h XvRegion): the code and the art's
 * rows, the chips' stubs (xchips_code.h XC_STUBS) and BN4's own (XC4_FIRST_ACTOR on) */
#define XC4_REGION { XC4_CODE, XC4_ART, XC4_ART, XC4_END, XC_STUBS, XC_STUBS_END, .rows = XC4_ROOM_ROW(0), .rows_end = XC4_ROOM_ROW(XC4_ROWS), \
	.stubs2 = FREE_BN4_CHIP_STUBS, .stubs2_end = FREE_BN4_CHIP_STUBS_END }
#define XC4_COLL_PANEL_WORD (FREE_BN4_CHIP_STUBS + 0x20u) /* r5 an object: the word of its collision data that BN4 keeps at
                                       * +8 to +0xB (its panel's column and row, BN4_COLL_PANEL_BYTE, its counter time), from BN6's
                                       * +0xA to +0xD, the same fields in the same order but off a word's alignment: two halfwords
                                       * joined in r0, r1 kept (AirHoc's puck's move test, 0x080D288C: XvCallIn) */
#define XC4_SOULS_SIDE (FREE_BN4_CHIP_STUBS + 0x30u) /* r5 a MegaMan: r3 his side's Souls block (BN6_SOULS + side *
                                       * BN6_SOULS_SIDE, by his +0x16), r0 0, where BN4's code clears fields of his AI data that
                                       * BN6 keeps there (GutsSoul's rapid buster's count, 0x080EBE82: XvCallIn; soulrapid.h) */
#define XC4_SOULS_BASE BN6_SOULS          /* ... its literal */
#define XC4_STEP_OUT (FREE_BN4_CHIP_STUBS + 0x40u) /* r5 MegaMan: the step his pad asks (BN6_STEP_ASK) where its panel
                                       * takes him (BN6_STEP_ASK_PANEL), in r0, else 0: for BN4_STEP_ASK_PANEL in RollSoul's charged shot's
                                       * lag (0x080EC622), whose step BN4 lays out by its panel and BN6 by its direction */
#define XC4_STEP_START (FREE_BN4_CHIP_STUBS + 0x68u) /* ... r0 that step: BN6's begun, its style and kind BN6's (BN6_STEP_ASK_STYLE,
                                       * BN6_STEP_ASK_KIND, BN6_STEP_ASK_START), for BN4_STEP_ASK_START (0x080EC63C) after the attack's end */
#define XC4_BUSTER_DAMAGE 0x0801265Au   /* r5 MegaMan: his plain buster's damage as BN6's own plain shot makes it (its power attack 0's,
                                       * 0x08011A44: NaviStats +1 and more), where BN4's adds 1 to its NaviStats +5 (0x0800CC34), a field
                                       * BN6 keeps otherwise: MetlSoul's plain shot (tools/xchiprecipe_bn4.py UNIT_AIMS) */
#define XC4_HP_BUG_PERIODS (FREE_BN4_CHIP_STUBS + 0x120u) /* the eight periods in BN6_HP_BUG_PERIODS, then BlakWeap's */
#define XC4_BODY_STAT_SET (FREE_BN4_CHIP_STUBS + 0x110u) /* BlakWeap's writes to battle NaviStats */
#define XC4_BODY_ADD (FREE_BN4_CHIP_STUBS + 0xC0u)  /* r5 the temporary body, r7 the address of its decoration word */
#define XC4_BODY_REMOVE (XC4_BODY_ADD + 0x24u)      /* ... release its decoration by the player at the body's +0x4C */
#define XC4_AI_OF_SIDE (FREE_BN4_CHIP_STUBS + 0xA0u) /* r0 a side: its player's AI data (his object's +0x58, the side's first actor as
                                       * XC4_FIRST_ACTOR finds him), else 0: BN4_AI_OF_SIDE's place, its one AI data a side (0x02035B20 +
                                       * 0xC0 a side) where BN6 keeps a pool. LaserMan's Navi chip reads his user's held keys there
                                       * (0x080CAD18: BN4's +0x24, BN6's +0x2A, BN4_AI_KEYS' second set) */
#define XC4_MISC      (FREE_BN4_CHIPS_END - 0x400u)   /* BN6's misc family's routines grown, 256 (BN6's own 23, a unit's at XC4_FIRST_SUPPORT + BN4's subfamily) */
#define XC4_FIRST_SUPPORT 0x80             /* BN4's subfamily 0 in BN6's grown support routines (BN6's 0-0x29, BN5's from 0x2A) */
/* An attack family of BN4's (a state of its MegaMan's, BN4_PLAYER_STATES by a chip's record's +0xB: the spread chips' 0x1E)
 * is a unit too, XCHIP_ATTACK: the state's code whole, every subfamily of it, at a number of BN6's grown attack families
 * the chips of BN4 have for their own (xattack_grow.h XATTACK_BN4 on, in the units' order: tools/xchiprecipe_bn4.py
 * ATTACK_NUMBERS), `bn5` BN4's family. Its chips' records take that number as their family and keep BN4's subfamily; a
 * registry row names it in `sub` (XC4_FIRST_ATTACK on: past every support and misc routine's number) */
#define XC4_FIRST_ATTACK XATTACK_BN4

bool xchips_barrier_install(void);
bool xchips_support_install(void);

/* Only the two fighting cores of the Arena may pass BugChain's gate.
 * Register after attaching their hooks, clear before detaching them. */
struct mCore;
bool xchips_netbattle_core(struct mCore *core, bool on);

/* The units (XChipUnit, xchips_bn5.h: `bn5` BN4's subfamily, `navis` 0) */
extern const XChipUnit xchips_bn4[];
extern const int xchips_bn4_count;
/* MegaMan's animations the attack units give BN6's art's numbers (tools/xchiprecipe_bn4.py's IMMS): each row the unit's family,
 * BN6's number, BN4's; a BN4 Soul, which wears BN4's art, takes BN4's back (soullook.c) */
extern const uint8_t xchips_bn4_anims[][3];
extern const int xchips_bn4_anims_count;
/* BN4's computed powers by its table's entry (bn4_chips.h BN4_CHIP_POWERS, power less 1000): the routine its power unit
 * moved (a block of an XCHIP_HELPER's), 0 for one it did not (BN6's stub, power 0); src/emu/xchips_code.c powers4_stage */
extern const uint32_t xchips_bn4_powers[];
extern const int xchips_bn4_powers_count;

#endif

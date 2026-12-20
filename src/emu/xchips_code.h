/* BN5's chips' code in BN6's battle engine (issue #82's C3; docs/multirom/chips-code.md,
 * The chips' code; docs/engine/emulation/memory.md, its free space): the units of
 * xchips_bn5.h installed into the core's copy as the core starts, where
 * BN5's ROM is read, on xvirus's machinery (their blocks copied, their calls
 * through veneers, their objects through the second-level dispatch, each
 * step staged and checked), with BN6's attack families grown (xattack_grow.h)
 * and its support and Navi chips' routines grown here: BN6_CHIP_ROUTINES and
 * BN6_NAVI_ROUTINES copied to 256 entries each, BN6's own as the player's
 * ROM has them, the rest a stub, their four words pointed at the copies.
 * The chips that run a unit (src/core/xchips_moved.h) take its family or
 * subfamily in their records (chips.c). All or nothing: one unit's check
 * failing writes nothing. */
#ifndef CW_XCHIPS_CODE_H
#define CW_XCHIPS_CODE_H

#include <stdbool.h>
#include <stdint.h>

#include "bn6.h"
#include "free_space.h"

/* Its places, from FREE_CHIP_MOVED (the region's start past the grown attack families) */
#define XC_AT        FREE_CHIP_MOVED
#define XC_SUPPORT   (XC_AT + 0x000u)      /* the support routines grown: a Thumb routine per subfamily, 256 */
#define XC_NAVI      (XC_AT + 0x400u)      /* the Navi chips' routines grown, 256 */
#define XC_STUBS     (XC_AT + 0x800u)      /* their stubs: a support routine's (+0, nothing spawned: r0 0, a unit's call to
                                            * a panel claim's spawner too: tools/xchiprecipe.py, STUBS; an unused computed
                                            * power's), a Navi's (+4), r0 1 (+8: tools/xchiprecipe.py, UNIT_STUBS), MegaMan's
                                            * point (-1, 26) in r0, r1 (+0x10: UNIT_STUBS, BN5's point 0x14 in every row of his),
                                            * his point 0x1D, (40, 20) by his facing (+0x18: HolyDrem's, BN5's in every row of his).
                                            * Each returns by mov pc, lr, as BN6's own code does: the tables' readers call through
                                            * mov lr, pc (BN6 0x080109CA, 0x080ED100, 0x080E2BE6, 0x08017B1E), a return address
                                            * without the Thumb bit, which a bx lr would go on from in ARM state */
#define XC_STUB_DARKINVS 0x24u             /* ... and DarkInvs's (tools/xchiprecipe.py, UNIT_STUBS): its chip AI's state cleared
                                            * (+0x24), entered (+0x28), his statuses cleared (+0x2C), each mov pc,lr, hooked
                                            * (src/emu/darkinvs.c) */
#define XC_SP_TIMES  (XC_STUBS + 0x30u)    /* BN5's best deletion times of its Navis' SPs as the SP powers read them (BN5's battle
                                            * copy 0x0203E560: u16 frames by the Navi's AI index, XC_SP_SIDE a side, 0xFFFF none),
                                            * none: BN6 keeps no deletion time of BN5's Navis */
#define XC_SP_SIDE   0x2Cu
#define XC_STUBS_END (XC_STUBS + 0x90u)
#define XC_HELPERS   (XC_STUBS + 0x90u)    /* the helpers' code (XCHIP_HELPER: BN5's code several units call, installed once), to: */
#define XC_POWERS    (XC_AT + 0x2000u)     /* BN6's computed powers' routines grown to 256 (BN6_CHIP_POWERS' 45 as the ROM has them,
                                              BN5's entry i at XC_POWER_FIRST + i where a helper moved its routine, the rest the
                                              stub: power 0), BN6_CHIP_POWERS_REF pointed at them */
#define XC_POWER_FIRST 0x80
#define XC_HOMES     (XC_AT + 0x2400u)     /* each unit's veneers, XC_HOME_SIZE apart, */
#define XC_HOME_SIZE 0x400u
#define XC_UNITS     80                    /* ... this many units (64 until the bubbles' helper and BN5's last Program Advances) */
#define XC_CODE      (XC_HOMES + XC_HOME_SIZE * XC_UNITS)   /* the units' code, block by block, to: */
#define XC_CODE_END  FREE_CHIP_MOVED_END                    /* (0x29800 bytes, the units' blocks 61,328 of them; the plan's free span after it) */
#define XC_ART       FREE_CHIP_ART                          /* what they draw, to XC_END */
#define XC_END       FREE_CHIP_ART_END
/* Whether `to` lies in the chips' moved code, its tables or what it draws (not in the span between, another's or none's) */
#define XC_HOLDS(to) (((to) >= FREE_CHIP_MOVED && (to) < XC_CODE_END) || ((to) >= XC_ART && (to) < XC_END))
#define XC_ROUTINES  256                   /* entries in each grown routines' table */
#define XC_FIRST_SUPPORT BN6_CHIP_ROUTINE_COUNT    /* the units' support routines from here, */
#define XC_FIRST_NAVI    BN6_NAVI_ROUTINE_COUNT    /* ... their Navi routines from here */

/* Who its bytes are (claims.h) */
#define XC_CLAIMS "the chips' moved code (xchips_code.c)"

/* The units installed, once a core (again it does nothing): true once they
 * are, now or before; false where BN5's ROM is not read yet, or a check
 * failed (nothing of them written, the log says which). */
bool xchips_code_install(void);
/* Install the chips that spawn the late BN5 bosses' objects. */
void xchips_boss_install(void);
/* Both cartridges' support and Navi routines installed in this core. */
bool xchips_code_ready(void);
/* BN4's units (xchips_bn4.h) likewise, where BN4's ROM is read: each a
 * support routine at XC4_FIRST_SUPPORT + BN4's subfamily, its code in
 * FREE_BN4_CHIPS; the stubs and the grown tables staged by whichever of the
 * two installs first. */
bool xchips_bn4_code_install(void);
/* ... and its Navi chips' units (XCHIP_NAVI: the chip's own Navi, at XC_NAVI's XC4_FIRST_SUPPORT + BN4's subfamily, run by
 * BN6's Navi chip object), which the step above leaves out: after BN4's Navis' install (xinstall.c), whose copies of their
 * attack objects those units call and spawn. */
bool xchips_bn4_navi_install(void);

/* Whether `to` lies in BN4's units' code (XC4_CODE to XC4_ART: xchips_bn4.h), for a tool that tells whose a copy is. */
bool xchips_bn4_code_at(uint32_t to);
/* Whether chip `id` (BN6's tables') is one of BN4's whose code is a unit's (the registry's XREG_MOVED row) */
bool xchips_bn4_moved(int id);
/* (after xchips_bn4_code_install) Where BN4's address `bn4` is in its units' moved code (its Thumb bit kept), 0 where none
 * moved it: a BN4 Soul's charged shot (its power attack copied with its family's unit: tools/xchiprecipe_bn4.py SOUL_POWERS) */
uint32_t xchips_bn4_moved_at(uint32_t bn4);
/* ... and the effect of BN6's its units draw BN4's effect `from` as (moved with them: Repair's 7), -1 where none does */
int xchips_bn4_effect(int from);
/* ... and the song slot its units copied BN4's sound `song` into (Repair's 0x9A at 0x39), -1 where none does */
int xchips_bn4_sound(int song);

#endif

/* BN6's chip charge and a chip past BN6's ids (docs/multirom/chips-code.md,
 * A chip charged in a Cross). A Cross that charges its element's chips
 * with A held asks one test of the hand's next chip (BN6_CHARGE_TEST, by
 * the form and the chip's record), which refuses every id from 0x190 on
 * before it reads the record: in BN6 only the Crosses' own eleven
 * pseudo-chips are there (BN6_CROSS_CHIPS). The registry's chips from 411
 * on (xchips_registry.h) fell under it, SideBub1 used as A was pressed
 * where SpoutCross charges a chip of BN6's. Those eleven alone are refused
 * now; every other id goes by its record, as BN6's own do: its kind, its
 * power shown and not left alone. Five of them stay out of it, BN4's GunSol
 * and BN5's GunDelEX: they shine while A is held, and a chip that charges is
 * used as A is let go. */
#ifndef CW_XCHIPS_CHARGE_H
#define CW_XCHIPS_CHARGE_H

#include <stdbool.h>

/* Once a core as the chip registry installs (xchips_install.c). Its own
 * check: false, told on stderr and nothing written, where the core's copy
 * is not BN6's there, and BN6's test then stays as it is. */
bool xchips_charge_install(void);

#endif

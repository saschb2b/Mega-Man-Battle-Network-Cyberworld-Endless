/* BN5's and BN4's extra panel types in BN6's own battle engine (xpanels.c; issue #82,
 * docs/multirom/one-net.md; docs/rom/bn5-world.md, BN5's lava and sea in
 * BN6's engine), at panel types BN6 leaves free, so that BN5's
 * battlefields with them translate (xfields.c):
 * - their flags (BN6's table grown to 18 words, its IWRAM literal pointed
 *   at it);
 * - what they do to what stands on them: an object on lava not of Fire,
 *   floating or invulnerable takes 50, doubled where Fire beats it, and
 *   the lava cools plain under a spark; a Fire object on sea takes
 *   poison's damage (hooks on BN6's code, BN5's rules in C and a little
 *   Thumb of the project's own);
 * - an Aqua hit cools lava, an Elec hit on what stands on sea deals its
 *   damage twice, and a chip's lava or sea runs out after BN5's frames;
 * - how they look (xpanels_look.c): BN5's tiles and colours.
 * BN5's magnet panel (MagnetMan's) at 15, and BN4's Hole (BN4_PANEL_HOLE;
 * docs/multirom/bn4-chips.md, call 8) at the type after it: plain's flags, BN4's tiles and colours, and nothing it
 * does to what stands on it (BN4's one rule for it, an object of a side
 * whose karma is light making it plain, has no karma to read in BN6).
 * A holding panel stops a non-floating object's slide and holds it for
 * the rest of the panel's 190 frames.
 * Whichever of the two ROMs comes first grows the tables; the other adds
 * its own. Numbers alone here: their tiles and colours come from the
 * player's ROMs as the core starts. */
#ifndef CW_XPANELS_H
#define CW_XPANELS_H

#include <stdbool.h>
#include <stdint.h>

#define XPANEL_LAVA 13   /* BN6_PANEL_TYPE: BN5's lava (BN5_PANEL_LAVA), at BN6's first free type (BN6_PANEL_TYPES) */
#define XPANEL_SEA  14   /* ... BN5's sea (BN5_PANEL_SEA) */
#define XPANEL_MAGNET 15 /* ... BN5's magnet panel (BN5_PANEL_MAGNET), MagnetMan's: its flags, its push and its look (no field
                          * of BN5's is translated with it, xfields.c) */
#define XPANEL_HOLE 16   /* ... BN4's Hole (BN4_PANEL_HOLE), which a DS Navi chip's power counts (BN6_PANEL_COUNT with it): past
                          * BN6's 0-15, its flags update ORing the type into bits 0-4, so 16-31 always give bit 4, which plain's
                          * word, the Hole's, holds anyway (docs/rom/battle.md, BN6's panel types and who holds each) */
#define XPANEL_HOLDING 17 /* BN4's holding panel (BN4_PANEL_HOLDING), made by SandRing */
#define XPANEL_TYPES 18  /* the grown tables' types (flags, tiles) */

/* Into the core's copy as it starts, where BN5's ROM is read (xfields.c
 * calls it before it translates a field) and where BN4's is (xvirus.c):
 * each patch site checked to be BN6's own first; all or nothing for each
 * game, the log saying why not. */
void xpanels_install(int xrom);
/* Whether BN6's engine has lava and sea now */
bool xpanels_ready(void);
/* An object that takes BN5's lava its own way (own(obj) true: FireSoul, soullava.c): at the lava's sites, in place of its damage
 * and cooling, the Thumb at `at` runs, entered as the cooling's stub is (r5 the object, r3 the hooked instruction with its
 * Thumb bit, lr as the code had it) and back there with r3-r11, sp and lr as they were */
void xpanels_lava_own(bool (*own)(uint32_t obj), uint32_t at);
/* ... and panel type `type` of the five (XPANEL_LAVA to XPANEL_HOLDING): its game's ROM read and its install whole */
bool xpanels_has(int type);
/* An object coming onto a magnet panel (BN5_MAGNET_ARRIVED), from BN6's arrival test (BN6_ARRIVED_TYPE, xsea.c's hook): `obj`
 * the object, `coll` its collision data; pushed as BN5 pushes it */
void xpanels_magnet_arrived(uint32_t obj, uint32_t coll);

#endif

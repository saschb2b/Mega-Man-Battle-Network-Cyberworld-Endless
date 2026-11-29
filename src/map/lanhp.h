/* Lan's HP taken over (lanhp.c, docs/world/home/): MegaMan's homepage, where
 * every jack-in of a run arrives and the run's portals stand. */
#ifndef CW_LANHP_H
#define CW_LANHP_H

#include <stdbool.h>
#include <stdint.h>

#define LANHP_GROUP  0x88   /* bn6f HOMEPAGES */
#define LANHP_NUMBER 0x00   /* ... LAN_HP */
#define LANHP_PORTALS 5     /* its warp spots but the arrival pad */

/* Set while the town holds nothing for this visit: the courier stays away
 * (the director keeps it, docs/world/home/lans-hp.md piece 2). */
#define LANHP_COURIER_GONE_FLAG 0x146C
/* Set once the player has talked to him: his "!!" goes, as a BN6 person's
 * does once heard (his words set it; the director clears it as they
 * change). */
#define LANHP_COURIER_TOLD_FLAG 0x1472

/* Lan's HP installed: BN6's own tiles, walls and decorations, no map
 * scripts or Mystery Data, its own warp list (every entry back to the
 * arrival until a portal is pointed) and its song; of people, the courier,
 * a Mr.Prog with BN6's "!!" over his head, who is there while
 * LANHP_COURIER_GONE_FLAG is clear, and says nothing until
 * lanhp_courier_say; the Net Square's gate and its keeper, who says
 * nothing until lanhp_keeper_say. False where the map's warp spots cannot be read. */
bool lanhp_install(void);
/* The courier's words: a text archive's bytes (ta_build, his talk its
 * script 0), written over his last; false where they do not fit. */
bool lanhp_courier_say(const uint8_t *archive, int n);
/* The Net Square's gate (docs/world/home/square-gate.md): its keeper's words, a
 * text archive's bytes (his talk its script 0), written over his last;
 * false where they do not fit. */
bool lanhp_keeper_say(const uint8_t *archive, int n);
/* The Battle Lab's keeper (docs/game/battle-lab.md, How it is earned): a
 * Navi of Dad's lab, there while LANHP_LAB_GONE_FLAG is clear, who
 * says nothing until lanhp_lab_say */
#define LANHP_LAB_GONE_FLAG 0x146E
bool lanhp_lab_say(const uint8_t *archive, int n);
/* The sparring HeelNavi (docs/world/level-design/virus-battler.md, Practice
 * at home): a Virus Battler's series without a stake, there while
 * LANHP_SPAR_GONE_FLAG is clear, who says nothing until lanhp_spar_say */
#define LANHP_SPAR_GONE_FLAG 0x14DD
bool lanhp_spar_say(const uint8_t *archive, int n);
/* The chip archive's Mr.Prog (docs/game/meta/archive.md): there while
 * LANHP_ARCHIVE_GONE_FLAG is clear, who says nothing until
 * lanhp_archive_say */
#define LANHP_ARCHIVE_GONE_FLAG 0x14E3
bool lanhp_archive_say(const uint8_t *archive, int n);
/* The gate's core flickering while a call is under way (each frame), else
 * lit. */
void lanhp_gate_calling(bool on);
/* Whether world (x, y) stands on the gate's core. */
bool lanhp_on_gate(int x, int y);
/* Where BN6's jack-in to Lan's HP sets MegaMan down (world units): on its
 * blue pad, the arrival. */
void lanhp_arrival(int *x, int *y);
/* Portal `k` (0 the pink pad, then the link squares on the floor) leads to
 * world (x, y) of map (group, number), MegaMan facing `facing`. */
void lanhp_portal(int k, int group, int number, int x, int y, int facing);
/* The portal a warp entry (BN6_WARP_INDEX) is; -1 the arrival or none. */
int lanhp_portal_of(int entry);
/* The portals in `lit` on (bit k portal k), the rest off (BN6's warp-off
 * flags, which entering a map clears: again after each entry); those in
 * `back`, ways back, in a look of their own and locked until lanhp_take
 * (issue #110). The blue pad stays BN6's jack-out. */
void lanhp_lit(unsigned lit, unsigned back);
/* Portal `k` taken: BN6's link warp to where it points, as its cells'. */
void lanhp_take(int k);
/* The portal MegaMan at world (x, y) faces (`face` 0-7) for A; -1 none. */
int lanhp_portal_ahead(int x, int y, int face);
/* Portal `k`'s spot: the middle of its cells (world units). */
void lanhp_portal_spot(int k, int *x, int *y);
/* The portal whose spot holds world (x, y), or lies within `reach` of it
 * (world units from its cells, pixels from its art); -1 none. A portal's
 * spot is its cells and its art as MegaMan stands on it (pad_art.h). */
int lanhp_portal_near(int x, int y, int reach);
/* MegaMan at world (x, y) on the pink pad as it is drawn, where BN6's own
 * trigger, behind the art, may not reach: its warp taken as the trigger
 * takes it, while it is lit and no warp is under way; whether it was. */
bool lanhp_pad_take(int x, int y);

#endif

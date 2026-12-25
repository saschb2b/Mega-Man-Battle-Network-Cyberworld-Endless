/* Lan's HP taken over (lanhp.c, docs/world/home/): MegaMan's homepage, where
 * every jack-in of a run arrives and the run's portals stand. */
#ifndef CW_LANHP_H
#define CW_LANHP_H

#include <stdbool.h>
#include <stdint.h>

#include "hp_garden.h"

#define LANHP_GROUP  0x88   /* bn6f HOMEPAGES */
#define LANHP_NUMBER 0x00   /* ... LAN_HP */
/* A spare homepage, chosen after the next layer is installed. -1 without
 * a den, or once a layer has taken its map. */
int lanhp_den_number(void);
/* Step the Endless Net link's lights under the field sprites. */
void lanhp_link_frame(void);
/* In each map's own list, clear of the jack-out and all five routes. */
#define LANHP_CAFE_WARP 8
int lanhp_cafe_number(void);
bool lanhp_wash_save(int number);
#define LANHP_WASH_WARP 9
int lanhp_wash_number(void);
bool lanhp_open_cafe(void);
void lanhp_cafe_link(uint32_t back);
#define LANHP_DEN_WARP 7
#define LANHP_PORTALS 5     /* its warp spots but the arrival pad */

/* Set while the town holds nothing for this visit: the courier stays away
 * (the director keeps it, docs/world/home/lans-hp.md piece 2). */
#define LANHP_COURIER_GONE_FLAG 0x146C
/* Set once the player has talked to him: his "!!" goes, as a BN6 person's
 * does once heard (his words set it; the director clears it as they
 * change). */
#define LANHP_COURIER_TOLD_FLAG 0x1472

/* Install the garden and its residents on Lan's HP, keeping the
 * jack-in, jack-out, song and the run's portal destinations. */
bool lanhp_install(const HpVisit *visit, int layer_group, int layer_number);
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
#define LANHP_DEN_FLAG 0x14FB
#define LANHP_SPAR_GONE_FLAG 0x14DD
bool lanhp_spar_say(const uint8_t *archive, int n);
/* The chip archive's Mr.Prog (docs/game/meta/archive.md): there while
 * LANHP_ARCHIVE_GONE_FLAG is clear, who says nothing until
 * lanhp_archive_say */
#define LANHP_ARCHIVE_GONE_FLAG 0x14E3
bool lanhp_archive_say(const uint8_t *archive, int n);
/* The other MegaMan of a visit with a `guest` in it (docs/game/both-of-them.md),
 * set down at world (x, y) in animation `anim`, off the map until then;
 * nobody bumps into him. */
void lanhp_guest(int x, int y, int anim);
/* The gate's core flickering while a call is under way (each frame), else
 * lit. */
void lanhp_gate_calling(bool on);
/* Whether world (x, y) stands on the gate's core. */
bool lanhp_on_gate(int x, int y);
/* Where BN6's jack-in to Lan's HP sets MegaMan down (world units): on its
 * blue pad, the arrival. */
void lanhp_arrival(int *x, int *y);
/* Set a route destination, a layer's map, with MegaMan facing `facing` on
 * arrival. A room of home's that had borrowed the map gives it up.
 * Slot 0 is the pink pad. The other four retain the old link indices. */
void lanhp_portal(int k, int group, int number, int x, int y, int facing);
/* The portal a warp entry (BN6_WARP_INDEX) is; -1 the arrival or none. */
int lanhp_portal_of(int entry);
/* Only the pink pad leads on. The fork can hold it for the ROUTE panel.
 * The blue pad stays BN6's jack-out. */
void lanhp_lit(unsigned lit);
/* Take the link warp for the chosen route. */
void lanhp_take(int k);
/* The portal MegaMan at world (x, y) faces (`face` 0-7) for A; -1 none. */
int lanhp_portal_ahead(int x, int y, int face);
/* Portal `k`'s spot: the middle of its cells (world units). */
void lanhp_portal_spot(int k, int *x, int *y);
/* 0 if the pink pad is within `reach` of (x, y), -1 otherwise.
 * Check its cells in world units and its art in pixels (pad_art.h). */
int lanhp_portal_near(int x, int y, int reach);
/* MegaMan at world (x, y) on the pink pad as it is drawn, where BN6's own
 * trigger, behind the art, may not reach: its warp taken as the trigger
 * takes it, while it is lit and no warp is under way; whether it was. */
bool lanhp_pad_take(int x, int y);

#endif

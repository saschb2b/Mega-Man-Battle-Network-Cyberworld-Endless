/* A Link Relay protocol's battle and Synchro Pick offer (relay_round.c;
 * docs/game/real-op.md), for relay.c. */
#ifndef CW_RELAY_ROUND_H
#define CW_RELAY_ROUND_H

#include "reward_pick.h"

/* Start the Operation Battle for protocol `rank` (0 Sync Check virus squad,
 * 1 Live Fire Rogue Navi, 2 Full Synchro Overclock EX/SP Navi). Stores the
 * fought Navi id/version in *out_navi / *out_ver (0 for Protocol 1). */
void relay_round_fight(int rank, int *out_navi, int *out_ver);

/* Build the 3-choice Synchro Pick offer for protocol `rank` (live folder-
 * aware: Protocol 1 tries to put a PA-completing chip in slot 0; Protocol 2
 * offers 2 rare chips + 1 Operator NaviCust program; Protocol 3 offers the
 * defeated Navi's chip + 2 high-tier chips). */
void relay_round_offer(int rank, int navi, int ver, PickOffer *out);

/* Give the chosen reward `c` via BN6's own "MegaMan got:" chat script,
 * setting `taken_flag` (and full-healing when `full_heal` is true). */
bool relay_round_give(const PickChoice *c, bool full_heal, int taken_flag);

#endif

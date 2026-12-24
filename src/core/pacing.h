/* How hard a run is at each depth (docs/game/progression/): the act a depth
 * belongs to, what a battle there may hold, which areas and guardians each
 * act draws from. Numbers only; the ROM's HP values reach it through the
 * callers, so it builds and tests without a ROM. */
#ifndef CW_PACING_H
#define CW_PACING_H

#include <stdbool.h>
#include <stdint.h>

#define PACING_ACTS 7       /* six acts of three layers, then the Nest */

/* The act of a depth, 0-5, and 6 for the Nest; the cycle, 0 on the first. */
int pacing_act(int depth);
int pacing_loop(int depth);

/* What one battle may hold: its viruses' HP together (lo is the aim, hi the
 * limit) and the strongest one's damage. A challenge is held to the next
 * act's; `easy` keeps to the lower half. */
typedef struct { int lo, hi, cap; } PacingBand;
PacingBand pacing_band(int depth, bool challenge, bool easy);
/* The same band one act further, for an area that has nothing inside it. */
PacingBand pacing_band_wider(PacingBand b);

/* The highest virus version (0 V1 .. 3 SP) a battle at `depth` aims for. */
int pacing_virus_version(int depth, bool challenge);
/* The versions pacing_virus_version can roll at `depth`, lowest and highest,
 * without a roll (what an area's battles can hold there). */
void pacing_virus_versions(int depth, bool challenge, int *lo, int *hi);
/* Whether a battle there may turn one virus rare (from the third act on,
 * more often on later cycles), on a roll of 0-99. */
bool pacing_rare(int depth, int roll);

/* Acts 1-4 take four areas by their own battles: the first from the
 * opening areas, the second from those or the middle ones, the third from
 * the middle or late ones, the fourth from the late ones (BIOME_* values). */
void pacing_area_order(uint8_t out[4]);
/* The areas act `act` (0-3) may take, as pacing_area_order draws them;
 * how many (at most PACING_AREA_POOL). */
#define PACING_AREA_POOL 15
int pacing_area_pool(int act, uint8_t out[PACING_AREA_POOL]);

/* A guardian's HP band in an act (the Nest's is open). */
void pacing_guardian_band(int act, int *lo, int *hi);
/* The version (0 V1, 1 EX, 2 SP) navi is fought at in an act: SP in the
 * Nest, the Secret Area and later cycles; else the first allowed version
 * whose HP (hp(navi, version), -1 unknown) lies in the act's band, or the
 * one nearest to it. Acts 1-3 fight V1 only. */
int pacing_guardian_version(int navi, int act, int loop, bool always_sp, int (*hp)(int navi, int version));
/* The HP navi is fought at in an act, from his own `hp` at that version: his
 * own, but act 2 holds three V1s of 800 to its band's top, as it holds BN5's
 * and BN4's guardians (pacing_xguardian_hp): SlashMan, TenguMan and JudgeMan.
 * The band by itself fits HeatMan, SpoutMan and CircusMan alone, 93 of 100
 * act 2 fights players had (docs/game/progression/structure.md, Choosing
 * guardians). Not EraseMan: his fight at 800 narrowed the band. */
int pacing_guardian_hp(int navi, int act, int loop, int version, int hp);
/* How far navi's HP as fought at that version lies outside the act's band (0 inside). */
int pacing_guardian_miss(int navi, int act, int loop, bool always_sp, int (*hp)(int navi, int version));
/* The guardian of an area in an act: from `pool` (4 slots, repeats weigh
 * more) the navis whose HP fits, else one of `others` that fits, else the
 * pool's nearest. */
int pacing_guardian_pick(const uint8_t pool[4], const uint8_t *others, int nothers, int act, int loop,
                         bool always_sp, int (*hp)(int navi, int version));

/* The version (0 V1, 1 V2, 2 V3, 3 SP) another game's Navi guards act
 * `act` at (docs/game/bosses/bn5-navis.md), from his HP at each (hp[v], -1
 * none): the lowest of V1-V3 whose HP reaches the act's band (its floor),
 * else the strongest; at least V2 from act 4, as BN6's guardians fight EX
 * there, and from act 2 where `ex_early` (threat 4); SP on later cycles
 * and in the Nest. BN6's guardians' band (pacing_guardian_band): the
 * three-quarters discount went with his own engine, which no Cross could
 * come into (docs/multirom/one-net.md: the finer calls). */
int pacing_xguardian_version(const int hp[4], int act, int loop, bool ex_early);
/* ... and the HP he is fought at: his own, capped at the act's band's top
 * (as he spawns), never raised; his own on later cycles and in the Nest */
int pacing_xguardian_hp(int hp, int act, int loop);

/* The tournament's rounds (docs/game/tournament.md, The ranks): round
 * `round`'s band (0, 1, 2 the final) in act `act` at rank `rank` (0 The
 * Den Battle Tournament to 3 the Free Tournament, PACING_RANKS), shares of
 * the act's guardian band that rise with the rank: the Den's final under
 * the band, the Eagle's at it, the Red Sun's and the Free Tournament's
 * past it. */
#define PACING_ROUNDS 3
#define PACING_RANKS 4
void pacing_round_band(int act, int rank, int round, int *lo, int *hi);
/* The version (0 V1, 1 EX) one of BN6's Navis fights a round at, from his
 * HP at each (hp[v], -1 none): V1 through act 3, EX first from act 4, and
 * in any act in the final from The Red Sun Tournament on, where it fits
 * the round's band, else V1; EX on later cycles (a version under their
 * guardians' SP). */
int pacing_round_version(const int hp[3], int act, int rank, int round, int loop);
/* ... another game's (0 V1 .. 2 V3): the lowest whose HP reaches the
 * round's floor, else the strongest; V3 on later cycles */
int pacing_xround_version(const int hp[4], int act, int rank, int round, int loop);
/* ... and the HP he is fought at there: his own, held to the round's
 * top, never raised; his own on later cycles */
int pacing_xround_hp(int hp, int act, int rank, int round, int loop);

/* The layer of an act (0-2) that always has a heal and the Net Dealer, and
 * whether the heal is still certain on this cycle. */
bool pacing_heal_certain(int depth);

/* The acts a trip back from home may go to before the layer at `depth`
 * (docs/world/home/going-back.md): the last two the run has won, newest first,
 * the Nest's never; each as the depth of its second layer, whose band and
 * area its trip takes. How many. */
#define PACING_OLDER 2
int pacing_older_acts(int depth, int out[PACING_OLDER]);
/* A guardian's HP with the Net's clock at `clock` notches (docs/world/home/going-back.md,
 * going back): RUN_CLOCK_PERCENT more a notch, at most PACING_HP_MOST (the
 * 12 bits the games' stats rows hold). */
#define PACING_HP_MOST 4095
int pacing_clock_hp(int hp, int clock);

#endif

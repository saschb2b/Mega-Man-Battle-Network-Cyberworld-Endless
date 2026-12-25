/* Encounters, rewards and prices, scaled by depth and biome. */
#ifndef LOOT_H
#define LOOT_H

#include <stdbool.h>
#include <stdint.h>

#include "foes.h"

/* A random battle: plain, from the lower half of the act's band (the run's
 * first battles, the first after a guardian), or a challenge (the next act's
 * band, one version up). */
/* ENC_FIRST: the run's very first battle, one virus where the area has
 * such battles (else as ENC_EASY) */
enum { ENC_NORMAL, ENC_EASY, ENC_CHALLENGE, ENC_FIRST, ENC_RED_DATA };
/* The same challenge band, but only a Server can bring an SP Navi. */
static inline bool encounter_challenge(int kind) { return kind == ENC_CHALLENGE || kind == ENC_RED_DATA; }
Encounter make_encounter(int depth, int biome, int kind);
/* A layer's random battle (the step counter's): make_encounter's, or the
 * act's beat where the layer's battles fought so far (`index`) make it
 * the one (loot_arc below) */
Encounter loot_random_battle(int depth, int biome, int kind, uint32_t layer_seed, int index);
/* (dev: every plain random battle an encounter group's, group_pool.h:
 * --dev groups; 0 none, 1 of any template, 1 + N of template N from 1,
 * --dev group=N. The build's step 1: no run of a player's sets it) */
extern int loot_groups_always;
/* The element whose viruses a program on the NaviCust's board brings
 * (ELEM_FIRE to ELEM_WOOD: OilBody's, Fish's, Battery's and Jungle's; 0
 * none), set by the director around a layer's own rolls alone. As BN6's
 * roll keeps the area's records that hold one where it has any
 * (docs/rom/navicust.md, The net's programs), so do these: the area's
 * battles that hold one inside the act's band, else its battles as they
 * come; and the act's arc keeps its signature, with one of the element
 * beside it (docs/game/navicust.md, 12). Never a Server's or a duel's. */
extern int loot_lure;
/* Whether a virus of element `elem` is among battle `e`'s foes */
bool loot_holds(const Encounter *e, int elem);
/* The acts' arcs (group_arc.h; docs/game/progression/encounter-groups.md):
 * each layer of the main path has one group battle, its first random
 * battle (on the run's first layer its second), and the Server's challenge
 * is the signature's hardest constellation. On; a side layer has none, and
 * --dev noarc turns them off (the director sets it as a layer is built) */
extern bool loot_arc;
/* A layer's Server's battle at `depth` in area `biome`: a challenge of
 * the area's own (make_encounter's ENC_CHALLENGE); with the arcs on, and
 * where that roll holds no Navi, the act's signature's hardest
 * constellation */
Encounter loot_challenge_battle(int depth, int biome);
/* The enemy a group's battle pays from (the reward pick's one enemy,
 * src/director/encounter.c): the first foe of its act's signature family
 * (Encounter.signature) where its row holds a chip, else the foe of the
 * group whose row holds the most (the owner's call 5: the rule never
 * costs a chip); 0 where the battle is no arc's, or no row of it holds
 * one, and BN6's own pick among the enemies stands */
int loot_paying_id(const Encounter *e);
/* The act's signature family at `depth` in area `biome`, as its V1's
 * enemy id (its name the act's card's: story_words.c), where the arcs
 * are on and the act has one; -1 none */
int loot_arc_signature(int depth, int biome);
/* ... and whether that family is one of the area's own (false where the
 * act has no arc) */
bool loot_arc_home(int depth, int biome);
/* The area (NET_AREAS + k, rom.h) whose own game's battle records a
 * layer's random battles are, fought in BN6's engine (xbattles.h, issue
 * #82), as make_encounter rolls them; -1 none (BN6's area's own) */
extern int loot_territory;
/* ... and the act's area's, for the act's arc (group_pool.h): the layer's
 * own (loot_layer_nets sets it so), but on a dark layer, which wears a
 * dark area that is no territory, the area the act's other layers wear
 * (loot_arc_area, the director's). The arc's home is the act's, never
 * the layer's: a dark layer in an older net's area made another arc for
 * its one layer, in one session too. */
extern int loot_arc_territory;
void loot_arc_area(int tiles);
/* The deep (docs/multirom/one-net.md: the deep converges): the older
 * net's areas a deep act's random battles draw on beside BN6's own area's,
 * a coin a battle between the nets (and between the two where both are
 * named: the Nest's), as make_encounter rolls them; -1 none. Set by the
 * director where BN5's ROM is read and its records fought in BN6's
 * engine: the Undernet's with BN5's Undernet, the Graveyard's with Nebula
 * Area, the Nest's with both. */
extern int loot_deep[2];
/* The share (percent) of the chips the run finds and buys that come from
 * the older Net's catalogue (roll_chip), and whose (chip_pool.h's
 * CHIP_NET_*): half on another game's areas' layers, that game's (BN5's on
 * BN5's ground, BN4's on BN4's), and in the deep, every game's read
 * (CHIP_NET_OLDER); 0 elsewhere and where the catalogue's ROM is not read */
extern int loot_older_share, loot_older_net;
#define LOOT_OLDER_SHARE 50
/* The layer's nets, for a layer of BN6 area `biome` drawn in area `tiles`
 * (another game's where it dresses it, run_dress; -1 none: home): sets
 * loot_territory where every record of the area can be fought in BN6's
 * engine, loot_deep in the deep (taking the place of a territory), and
 * loot_older_share and loot_older_net on the older Net's areas and in the
 * deep where the catalogue's ROM is read; true where the layer's battles take the older net's
 * records so */
bool loot_layer_nets(int biome, int tiles);
/* When BN6's virus family `family` first meets MegaMan on the net: 0 the
 * surface areas, 1 the Undernet, 2 the Graveyard and the Underground (3
 * never); and the highest a battle at `depth` may hold (BN6's rule:
 * the comps and homepages keep to the families the run has reached) */
int loot_family_stage(int family);
int loot_stage_allowed(int depth);
enum { FAMILY_STARFISH = 15, FAMILY_SCARCROW = 17, FAMILY_DARKMECH = 25 };
/* The battle against BN6's Navi `navi`, at the act's version of him (a super boss in his form), on
 * the field BN6's own battle against him has (boss_field.h) */
Encounter make_boss(int depth, int biome, int navi);
/* ... at version `version`, whose field can be another */
Encounter make_boss_at(int depth, int biome, int navi, int version);
/* The element that hits an act's guardian twice as hard (of either wheel),
 * else its area's viruses (ELEM_*, 0 for none): the Net Dealers stock a
 * chip of it. */
int counter_element(int depth, int biome, int navi);
/* Random chip for rewards/shops; code chosen from the chip's own codes. */
int roll_chip(int depth, int bonus_tier, char *code);
/* A chip of `tier` (chip_pool.h) from BN6's pool, or the older net's its
 * share of the time (loot_older_share); -1 without a ROM */
int loot_pool_pick(int tier);
/* What a layer's Mystery Data of quality `param` (NetObj's: 0 green, 1
 * and 2 blue) holds at `depth`, by the run's threat and folder codes: a
 * chip (its id in `value`, its code), zenny or BugFrags (how many), or an
 * HPMemory (blue, from the second act on). layer_objs.c writes it in the
 * game's form; the economy report (docs/game/economy/) tallies it. */
enum { LOOT_FIND_CHIP, LOOT_FIND_ZENNY, LOOT_FIND_BUGFRAGS, LOOT_FIND_HP_MEMORY };
typedef struct { int kind, value; char code; } LootFind;
LootFind loot_mystery_roll(int param, int depth);
/* What a rich Mystery Data holds in an HPMemory's place while MegaMan's
 * HPMemory is at BN6's cap (issue 967): its other find, a chip three tiers
 * up, rolled aside, the layer's other rolls left as they were */
LootFind loot_rich_chip(int depth);
/* The zenny a green Mystery Data holds where it is zenny: what every one
 * of a layer's holds with Millions on the board (docs/game/navicust.md, 12) */
int loot_green_zenny(int depth);
/* An in-battle Mystery Data's four rewards. RESULT reads a reward_chip
 * (including its wide form), never a folder entry (docs/rom/battle.md,
 * The second reward). Three chips a tier above a blue Mystery Data's,
 * in the folder's codes where possible, and twice its full Zenny before the opening curve. From
 * threat 6 the fourth is a chip too. */
void loot_gem_rewards(int depth, uint16_t out[4]);
/* A Mystery Data on the enemies' side of `e`'s field, where it has none
 * and a panel is free (a test's, --dev gem). */
void loot_add_gem(Encounter *e);
int chip_price(int id);
/* The zenny a guardian's own battle pays where its reward row names his
 * Navi chip (his chip comes with his Guardian Data), by the plan's
 * dealer prices and opening curve (economy.h). */
int loot_guardian_zenny(int depth);
/* A reward chip's code, leaned to the folder's (docs/game/meta/): where it
 * rolled a letter and has one of the codes the folder holds most, that one,
 * always or half the time; a * stays a *. */
char loot_fit_code(int id, char code, bool always);
/* A code the folder can play chip `id` in: the first of the folder's codes
 * the chip comes in, else (with `star`) its * if it has one, else 0. */
char loot_folder_code(int id, bool star);
/* The codes a folder holds most, three chips or more each, as run.codes
 * keeps them (code + 1, most held first, 0 for none). */
void loot_folder_codes(const uint16_t *folder, int n, uint8_t out[3]);
/* The folder's copies of each chip, as the layer is made (NULL: none), and
 * whether chip `id` has as many as BN6 lets a folder hold (by its memory:
 * 5 under 20 MB, 4, 3, 2, 1 from 50): a dealer's pick of it is of no use. */
void loot_folder_counts(const uint16_t *folder, int n);
bool loot_folder_full(int id);
/* How many of chip `id` the folder holds, as loot_folder_counts was given it. */
int loot_folder_copies(int id);
/* What the random battles remember of the last one (none of its virus
 * families next), kept beside the run's save: a CONTINUE had forgotten it
 * and brought the last session's pair back first thing. */
typedef struct { int32_t biome, pick; FamilyMask families; uint32_t viruses; FamilyMask families_before; } LootMemory;
#define LOOT_MEMORY_NONE ((LootMemory){ -1, -1, FAMILY_MASK_NONE, 0, FAMILY_MASK_NONE })
void loot_memory(LootMemory *out);
/* The battle MegaMan fights: the next random battle keeps clear of it. */
void loot_battle_fought(const Encounter *e);
void loot_memory_set(const LootMemory *m);
/* ... the last one's area and battle (Encounter.from_biome, from_pick) */
void loot_last_fought(int *biome, int *pick);
/* A battle a random roll may pick, as the repeats are weighed: its own
 * weight (0: none it may pick), its virus families (a bit each) and its
 * viruses (a hash of their ids, whatever their panels) */
typedef struct { int weight; FamilyMask families; uint32_t viruses; } LootCand;
/* The weights of `n` such battles of area `biome` against the last two
 * fought: none of either one's virus families where another fits, then
 * none of the last one's, then not its very viruses again, then anything;
 * a family the last battle brought a third as likely. Into weight[], their
 * sum (0: none at all). No random numbers drawn. */
int loot_repeat_weights(const LootCand *c, int n, int biome, int *weight);
/* One of `n` by those weights (their sum `total`, over 0): its index */
int loot_weighted_pick(const int *weight, int n, int total);

#endif

/* State of the current run and the permanent profile. */
#ifndef RUN_H
#define RUN_H

#include <stdbool.h>
#include <stdint.h>

#include "jobs.h"
#include "season.h"

/* The areas a run visits (RomLayout.net_area has one per area). Areas added
 * later come after the Cybeast Nest; saves keep their numbers. */
enum {
	BIOME_CENTRAL, BIOME_SEASIDE, BIOME_SKY, BIOME_GREEN, BIOME_GRAVEYARD, BIOME_UNDERNET, BIOME_SECRET, BIOME_NEST,
	BIOME_COMP, BIOME_HOMEPAGE, BIOME_COMP_B,
	/* the story's comps and the other homepages */
	BIOME_ROBOT_COMP, BIOME_AQUARIUM_COMP, BIOME_JUDGE_COMP, BIOME_WEATHER_COMP, BIOME_COPYBOT_COMP,
	BIOME_ACDC_HP, BIOME_GREEN_HP, BIOME_SKY_HP,
	BIOME_COUNT
};
#define MAX_BIOMES 32   /* room in the run save */

/* What the engine decides about a run. MegaMan himself (HP, folder, pack,
 * zenny, BugFrags, key items) lives in the game's memory and its state. */
typedef struct {
	bool active;
	uint32_t seed;
	int depth;               /* 1-based layer */
	int biome;
	int side_kind;           /* LAYER_* while in an Undernet or Secret layer */
	uint32_t layer_seed;
	uint8_t biome_order[6];  /* act -> biome for this run */
	uint8_t boss_order[MAX_BIOMES];   /* biome -> navi for this run */
	int bosses_beaten;
	int viruses_deleted;
	int fragments;           /* ScrtData held (the game's key item), for generation */
	bool secret_cleared;
	/* what the player brought (docs/game/meta/): the net's length, the
	 * starting folder, the threat rung, the helpers switched on */
	uint8_t mode;            /* RUN_ENDLESS (0, as runs were), RUN_SHORT */
	uint8_t folder;          /* FOLDER_* (folders.h) */
	uint8_t threat;          /* 0-THREAT_MAX */
	uint8_t helpers;         /* HELP_* bits */
	/* (new since the "CWE5" save, which reads them as 0) */
	uint8_t cross;           /* the Cross brought from the start: its navi (1-10, powers.c), 0 none */
	uint8_t codes[3];        /* the folder's codes as the layer was made, most held first: code + 1 (loot_fit_code) */
	/* (new since the "CWE6" save) */
	uint8_t programs[8];     /* the NaviCust programs on MegaMan's board as the layer was made (variant: program * 4 + v), 0 ends */
	/* (new since the "CWE7" save) the Net's clock (docs/world/home/going-back.md, going
	 * back): the trips back taken, each a notch on the guardians ahead */
	uint8_t clock;
	uint8_t back_spent;      /* the older portals taken on this visit home, a bit each (pacing_older_acts) */
	uint16_t home_depth;     /* on a trip back, the run's own layer it comes home to (depth then the older act's), else 0 */
	/* (new since the "CWE8" save) the request taken at home (docs/world/home/jobs.md,
	 * piece 5: jobs.h), JOB_NONE for none */
	Job job;
	/* (new since the "CWE9" save) a dark layer's special route
	 * (docs/game/liberation/special-routes.md): the act whose board's route was
	 * found, 1-based in its cycle, 0 none, kept until the fork it turns
	 * (run_route_turns) is passed; the act that came by the route's way,
	 * the same, for its card */
	uint8_t route_found;
	uint8_t route_way;
	/* (new since the "CWEA" save, which reads it as 0, every extra on) the
	 * extras the setup switched off (docs/game/meta/extras.md), a bit each
	 * (1 << EXTRA_*): set as the run begins, never changed after; its top
	 * four bits the run's season (RUN_SEASON_SHIFT, docs/game/seasons/), 0
	 * none, as every run saved before seasons reads */
	uint16_t extras_off;
	/* (new since the "CWED" save, which reads them as 0: the mix, as runs
	 * were) MegaMan's form for the run (issue #774): RUN_FORM_*, chosen at
	 * setup and never changed after; the Soul it brought from the start;
	 * the Crosses CROSSSELECT lists; the extra turn a unison takes */
	uint8_t form;
	uint8_t soul_start;      /* Power slot for UNITE: 1-12 a Soul of this game's form, 13-15 a DS Cross in any form, 0 none */
	uint16_t cross_active;   /* the Crosses CROSSSELECT lists, bit navi - 1 (powers.c's 1-10), RUN_CROSS_ROWS at most; 0 BN6's own rule, the first five held in BN6's order */
	uint16_t cross_held;     /* in CROSS, the Crosses the run holds, bit navi - 1, the brought one's among them (the mix's are its earlier acts' guardians', powers.c) */
	uint16_t cross_layer;    /* ... as the layer about to be made was made, what its guardian's data is told by (souls_layer_bn5's twin) */
	uint8_t soul_turns;      /* in a Soul form, the turns more a unison lasts (BN5's SoulT+1, the Cybeast's or the BeastOut helper's): 0 or 1 */
	/* (new since the "CWEE" save, in the byte its end left spare) the act's
	 * dark layer chosen at its first layer's exit pad (docs/game/ways-on.md):
	 * 1 from that choice until the dark layer, the act's second, is left */
	uint8_t dark_taken;   /* (RUN_DARK_TAKEN, RUN_ROUTE_MISSED) */
} Run;

#define CYCLE_LAYERS 19      /* 6 acts of 3 layers, then the Cybeast Nest */
/* The short net: three acts, then the Nest on layer 10, whose fall wins
 * the run; the endless net repeats CYCLE_LAYERS, harder each time. */
enum { RUN_ENDLESS, RUN_SHORT };
#define SHORT_LAYERS 10
#define THREAT_MAX 10
/* The helpers (docs/game/meta/), a bit each in run.helpers: two more
 * HPMemory, a heal on every layer, gentler battles, every chip in *, and
 * BeastOut from the first battle (the one a profile earns: the endless
 * net's own Nest cleared, meta_beast_open; issue #99) */
enum { HELP_HEAD_START = 1, HELP_HEALS = 2, HELP_GENTLE = 4, HELP_ALL_STAR = 8, HELP_BEAST = 16 };
#define HELPERS 5
#define HELPER_BEAST 4   /* (its index: the last, shown once open) */

/* The extras (docs/game/meta/extras.md): what the run adds to BN6 that a
 * player may leave out, a bit each in run.extras_off, all on by default:
 * BN5's Liberation Missions (the dark layer), the tournament (a bracket
 * of three Navis in an act's arena), the Glitch layer, the Virus Battler,
 * the DarkChips' flames of darkness, the older nets (BN5's and BN4's
 * areas, Navis and viruses in BN6's), the seasons (a run begun in
 * December dressed for it, docs/game/seasons/) and the areas' games (what
 * BN6 plays in an area, docs/game/field-games.md). A run's are chosen in
 * the setup's EXTRAS and kept. */
enum { EXTRA_LIBERATION, EXTRA_TOURNEY, EXTRA_GLITCH, EXTRA_BATTLER, EXTRA_DARKCHIPS, EXTRA_OLDER, EXTRA_SEASONAL, EXTRA_GAMES, EXTRAS };
/* The run's season (SEASON_*, season.h) in run.extras_off's top four bits,
 * apart from the extras' own: taken as the run begins (run_take_season),
 * kept to its end */
#define RUN_SEASON_SHIFT 12
_Static_assert(EXTRAS <= RUN_SEASON_SHIFT, "the extras' bits reach the season's");

/* MegaMan's form for a run (issue #774): one system a run, no mix. CROSS,
 * BN6's Crosses and BeastOut; SOUL BN5, BN5's twelve Souls and Chaos
 * Unison; SOUL BN4, BN4's twelve Souls. The mix is every system at once, as
 * a run saved before forms plays to its end. */
enum { RUN_FORM_MIX, RUN_FORM_CROSS, RUN_FORM_SOUL_BN5, RUN_FORM_SOUL_BN4, RUN_FORMS };
#define RUN_CROSS_NAVIS 10   /* the Crosses, powers.c's navis 1-10: Gregar's five, Falzar's five */
#define RUN_CROSS_ROWS 5     /* CROSSSELECT's rows, BN6's budget */

extern Run run;

/* Whether the run's form gives Crosses and BeastOut (CROSS, the mix),
 * BN5's Souls (SOUL BN5, the mix) or BN4's (SOUL BN4 alone) */
static inline bool run_form_crosses(void) { return run.form == RUN_FORM_MIX || run.form == RUN_FORM_CROSS; }
static inline bool run_form_bn5_souls(void) { return run.form == RUN_FORM_MIX || run.form == RUN_FORM_SOUL_BN5; }
static inline bool run_form_bn4_souls(void) { return run.form == RUN_FORM_SOUL_BN4; }
/* Whether Cross `navi` (1-10) is marked for CROSSSELECT (run.cross_active;
 * with none marked, BN6's rule decides: the caller's), and the marks set:
 * a bit each, navi - 1, the first RUN_CROSS_ROWS of the mask kept */
static inline bool run_cross_active(int navi) { return navi >= 1 && navi <= RUN_CROSS_NAVIS && (run.cross_active >> (navi - 1) & 1); }
static inline void run_cross_active_set(unsigned mask) {
	unsigned keep = 0;
	for (int k = 0, n = 0; k < RUN_CROSS_NAVIS && n < RUN_CROSS_ROWS; ++k)
		if (mask >> k & 1) { keep |= 1u << k; ++n; }
	run.cross_active = (uint16_t)keep;
}
/* Whether a CROSS run holds Cross `navi` (run.cross_held; the mix's are
 * powers_cross_held's) */
static inline bool run_cross_in_hand(int navi) { return navi >= 1 && navi <= RUN_CROSS_NAVIS && (run.cross_held >> (navi - 1) & 1); }
/* (dev: --dev form=N, a new run's form where no setup chose one: CROSS
 * where 0) */
extern int run_debug_form;
/* (dev: --dev season=N, a new run's season whatever the date, -1 none,
 * 0 the date's: season.c) */
extern int run_debug_season;

/* Whether the run has extra `e` (EXTRA_*): on unless its setup switched
 * it off */
static inline bool run_extra(int e) { return !(run.extras_off >> e & 1); }
/* The run's season (SEASON_*): SEASON_NONE where it began out of every
 * season, or with the Seasonal extra off */
static inline int run_season(void) { return run.extras_off >> RUN_SEASON_SHIFT & 15; }

/* Whether every chip of the run comes in * alone (the All * helper): in
 * the game, whose chip records then hold * alone, and in chip_info. */
static inline bool run_all_star(void) { return (run.helpers & HELP_ALL_STAR) != 0; }
/* Whether the run brought BeastOut (the BeastOut helper): BN6's own,
 * in the Custom screen from the first battle (powers_bring). */
static inline bool run_beast_start(void) { return (run.helpers & HELP_BEAST) != 0; }

void run_new(uint32_t seed);
/* The net area that draws BN6 area `biome` in this run: its own, or
 * another game's like it (docs/multirom/), where that game's ROM is
 * there and the run's seed picks it, in half the runs. */
int run_dress(int biome);
/* The guardian of the run's act in area `biome` (a normal layer's): one of
 * another game's Navis where his game dresses the area and guards it in
 * this run (run_xguardian_at), else the run's own pick, run.boss_order.
 * The navi numbers guardians.h names. */
int run_guardian(int biome);
/* ... and the guardian of the layer MegaMan stands on: a side layer's
 * (an Undernet detour, the Secret Area) is run.boss_order's, a trip back's
 * none (its guardian deleted, docs/world/home/) */
int run_layer_guardian(void);
/* The older Net's legend taken at a deep act's fork in Lan's HP (docs/game/bosses/legends.md): kept in boss_order's room past
 * the areas (MAX_BIOMES), so no save grows and a save from before reads none: the act, 1-based in its cycle, and his navi.
 * Set as the legend's way is taken (director_home.c), cleared as every fork is worked out, so it holds for its act alone */
#define RUN_LEGEND_ACT  30
#define RUN_LEGEND_NAVI 31
_Static_assert(BIOME_COUNT <= RUN_LEGEND_ACT && RUN_LEGEND_NAVI < MAX_BIOMES, "the legend's slots lie past the areas");
/* ... the legend waiting at the end of act `act` (0-based in its cycle), 0 none */
static inline int run_legend_at(int act) { return act >= 0 && run.boss_order[RUN_LEGEND_ACT] == act + 1 ? run.boss_order[RUN_LEGEND_NAVI] : 0; }
/* ... whether `navi` is the legend the run took: staged as a super boss where he waits (super_boss.h super_grand) */
static inline bool run_legend_is(int navi) { return navi > 0 && run.boss_order[RUN_LEGEND_ACT] && run.boss_order[RUN_LEGEND_NAVI] == navi; }
/* ... taken for act `act` (navi 0: none, the act's own guardian) */
static inline void run_legend_take(int act, int navi) {
	run.boss_order[RUN_LEGEND_ACT] = (uint8_t)(navi > 0 ? act + 1 : 0);
	run.boss_order[RUN_LEGEND_NAVI] = (uint8_t)(navi > 0 ? navi : 0);
}
/* Another game's Navi guarding act `act` (0-based) in area `biome`, 0 for
 * none (docs/game/bosses/bn5-navis.md), fought in BN6's engine where his
 * Navi is moved in: on a surface act where an area of his game dresses it
 * and names him (NetAreaDef.xguard), in half the runs; in the deep's acts
 * (the Undernet's, the Graveyard's) where his HP fits the act's band, by a
 * coin weighed by how many of each net's Navis fit it. From the seed and
 * the ROMs present: nothing is saved. */
int run_xguardian_at(int act, int biome);
/* (dev: --guardian N with one of another game's Navis, who then guards
 * every area his game dresses; --net-biome xN's area, which draws its BN6
 * area whatever the seed says) */
extern int run_debug_xguardian, run_debug_area;
/* (dev: --guardian N, navi N guarding every area, or one of another
 * game's Navis every area his game dresses) */
void run_debug_guardian(int navi);
/* The setup chosen for the run just made: in the short net its Nest's
 * guardian is picked as a fourth act's. */
void run_setup(int mode, int folder, int threat, int helpers, int cross);
/* ... and the extras it switched off (1 << EXTRA_* each) */
void run_setup_extras(int off);
/* ... and its season, today's (season_today, season.h), none where its
 * Seasonal extra is off: after run_setup_extras, as the run begins */
void run_take_season(void);
/* ... and its form (RUN_FORM_*, CROSS where none is given) and the
 * power it brought for UNITE (run.soul_start, 0 none) */
void run_setup_form(int form, int soul);
/* The week's net's form (issue #774): from the week's seed alone, the same
 * for every diver, whatever each has opened; CROSS, SOUL BN5 and SOUL BN4
 * in turn as the seeds fall */
static inline int run_week_form(uint32_t seed) {
	uint32_t h = seed * 2654435761u;
	h ^= h >> 15;
	return RUN_FORM_CROSS + (int)(h % (uint32_t)(RUN_FORMS - RUN_FORM_CROSS));
}
/* The other way act `act` (0-based) may take, offered where the act before
 * it ends (docs/game/meta/phase-two.md, routes): an area of its tier the run has not
 * taken, and `navi` its guardian, fit for the act and no other act's; -1
 * for none (the first act, the short net's Nest, the Undernet and on). */
int run_route_alt(int act, int *navi);
/* The dark way the short net's last act before the Nest (act 2, 0-based)
 * may take once it is open (docs/game/meta/, branches): the Undernet, `navi`
 * its guardian, fit for the act, no other act's and not `avoid` (the other
 * way's); -1 for none. */
int run_route_dark(int act, int avoid, int *navi);
/* The area whose way at act `act`'s fork (0-based, from the second act:
 * the act's own area or the other way, run_route_alt) holds the act's dark
 * layer, its second (docs/game/liberation/): two acts in three that have a
 * fork, either way by a coin of the seed; -1 none. The fork as it was
 * offered, whichever way was taken since. (Until issue #922 the dark layer
 * stood behind that way; a run saved then is read by it, save.c.) */
int run_dark_area(int act);
/* Whether act `act` (0-based) offers a dark layer in its second layer's
 * place, chosen at its first layer's exit pad (docs/game/ways-on.md): the
 * acts run_dark_area gave one, whichever area the act took */
bool run_dark_act(int act);
/* Whether the run's layer at `depth` holds the warp to its Glitch layer
 * (docs/game/glitch-layer.md): one run in three, from its seed, holds one,
 * on an act's first layer from the second act (the short net's 2 and 3,
 * the endless net's 2 to 5), in the first cycle; never two. The Glitch
 * layer is that depth's side layer of kind LAYER_GLITCH. (dev: every act's
 * first layer from the second holds one, run_debug_glitch) */
bool run_glitch_at(int depth);
extern bool run_debug_glitch;
/* The one eligible first layer in a cycle, before checking Wi-Fi. */
bool run_crosstalk_at(int depth);
/* Whether ChargeMan's train stops at the exit of the run's layer at `depth`
 * (docs/game/field-games.md, The train), a way on beside the act's others:
 * once a cycle, at an act's first layer from the second act, by the seed;
 * never where the Glitch layer's way or a stray signal's is. (dev:
 * run_debug_train, 1 at every such exit, -1 at none). Due there with the
 * areas' games off too, whose switch it goes by */
bool run_train_at(int depth);
bool run_train_due(int depth);
extern int run_debug_train;
/* ... and how hard a course it runs from there: 0, 1, and 2 from the
 * second cycle on */
int run_train_tier(int depth);
/* Whether the run's layer at `depth` (a normal layer's) holds a
 * tournament (docs/game/tournament.md): an event off the way, entered at
 * its Mr.Prog or left alone, as the rival's duel is. Rare: an act's first
 * layer from the second act on, one act in four by the seed; never the
 * Nest, the layer whose exit pad leads to the run's Glitch layer, nor a run whose extras leave
 * the tournament out. */
bool run_tourney_at(int depth);
/* (dev: --dev tourney, one on every such layer; --dev tourneyyes, entered
 * unasked once MegaMan stands free on its layer, for a run the autopilot
 * plays; --dev tourneyrank=N, its rank whatever the run has won, -1 none) */
extern bool run_debug_bracket, run_debug_bracket_yes;
extern int run_debug_tourney_rank;
/* Whether the run's layer at `depth` (a normal layer's) holds Dad's SciLab
 * Link Relay (docs/game/real-op.md): an optional Operation Battle event off
 * the way on an act's first layer from Act 2 onward (~1 in 3 acts, guaranteed
 * at least once per endless cycle where an act is free), never on a Glitch,
 * Tournament or Virus Battler layer. */
bool run_relay_at(int depth);
/* The Virus Battler (1-5, BN6's five in order; 0 none) the run's normal
 * layer at `depth` holds (docs/world/level-design/virus-battler.md): an
 * act's first layer, about one act in two from the second, at least one a
 * run; whatever the run's extras (net.h's layer_battler places him, the
 * generator takes him away where they leave him out). */
int run_battler_at(int depth);
extern bool run_debug_relay, run_debug_relay_yes;
extern int run_debug_relay_rank;
/* A tournament's bracket (docs/game/tournament.md, The entrants): its
 * three Navis in their rounds' order, each at the version and HP he is
 * fought at, and four more to fill BN4's eight places, who lose their
 * matches. Drawn from the seed and the act from `pool` at rank `rank` (0
 * The Den Battle Tournament to 3 the Free Tournament: the tournaments the
 * run has won, whose rounds' bands rise with it, pacing_round_band), each
 * Navi whose HP at his version fits his round's band as likely as
 * another, none twice, none of the run's guardians so far nor this act's
 * wherever another fits (else the nearest by HP). `rematch`, where the
 * pool holds him, is the Navi the run's last tournament ended on: he
 * stands in the second round (0 none). The pool is the moved Navis of the
 * games present, which the caller reads from the ROMs (layer/bracket.c). */
#define BRACKET_POOL 48   /* (every Navi a pool can hold: BN6's 16, BN5's six, BN4's 25 seats, layer/bracket.c holds it so;
                             32 dropped BN4's proved past the tenth, SparkMan and BurnerMan, without a word) */
#define BRACKET_OTHERS 4
typedef struct {
	int n;
	uint8_t navi[BRACKET_POOL];
	bool older[BRACKET_POOL];      /* another game's: his versions V1-V3, held to a round's top */
	int16_t hp[BRACKET_POOL][4];   /* his HP at each version, -1 none */
} BracketPool;
typedef struct {
	int navi[3], version[3], hp[3];
	int rank;
	int others[BRACKET_OTHERS];
	bool dark[3];   /* whether MegaMan used dark power in each won round */
} RunBracket;
void run_bracket_draw(int depth, int rank, int rematch, const BracketPool *pool, RunBracket *b);
/* The copy's forms at the Glitch layer of `depth` (docs/game/glitch-layer.md):
 * the guardians the run has beaten, the last first, then the one that
 * last deleted MegaMan in any run (rivals.sav), then guardians the run set
 * elsewhere, from its seed; BN6's own Navis alone, never a super boss, nor
 * the act's own guardian ahead. How many (GLITCH_FORMS at most). */
#define GLITCH_FORMS 3
int run_glitch_forms(int depth, int forms[GLITCH_FORMS]);
/* The Darkloid of act `act`'s dark layer in area `biome`: one of BN5's own
 * Darkloids where its ROM brought them into BN6's engine, the act's of
 * BN5's missions' order the likeliest (guardians.h, navis 30-33;
 * docs/game/liberation/ stage 4); else a Navi of BN6's whose HP fits the act's
 * band, the area's own first, no act's guardian. */
int run_darkloid(int act, int biome);
/* run.dark_taken's bits: the act's dark layer chosen at its first layer's
 * exit pad, until that layer is left; and, from then until the next fork
 * at home is passed, that its board's special route stayed unfound
 * (docs/game/ways-on.md, The teases: the ROUTE panel's faded row) */
#define RUN_DARK_TAKEN 1
#define RUN_ROUTE_MISSED 2

/* The ways act `act` (0-based) may take once the act before it ends
 * (docs/world/home/: the town's ports): its own area, the other way's and the
 * dark way's where the act has them, each with the guardian the run will
 * set there (`navi`, run.boss_order's) and the one MegaMan meets (`meets`:
 * an older net's own where its game guards the area); how many are open,
 * the dark way only when `dark_open` (else `*sealed` where it would be).
 * The act after the net's last is the Nest's: the Nest its one way. A
 * special route found turns its fork (run_route_turns): a third way, the
 * sealed dark way's where the fork has one, else another area's of the
 * act's tier and its guardian; at the Nest, a second way to it, its
 * second guardian (run_nest_second). */
typedef struct { int biome, navi, meets; bool route, legend; } RunWay;   /* (route: the special route's way; legend: the older Net's legend's, docs/game/bosses/legends.md) */
int run_ways(int act, bool dark_open, RunWay way[3], bool *sealed);
/* The act (0-based) whose fork the special route found turns: the next
 * one after the board's act with a fork that has room for a third way
 * (not the short net's act 2, 0-based, with its dark way open), else the
 * Nest's; -1 none found. */
int run_route_turns(bool dark_open);
/* The route found on the dark layer of the act MegaMan leaves (`depth`'s):
 * kept for the run (run.route_found). */
void run_route_keep(int depth);
/* The endless net's Nest rebuilt past its guardian: the Cybeast's den
 * again, whoever a special route brought there. */
void run_nest_rebuilt(void);
/* The HP a Navi guarding the endless net's Nest at `depth` is fought at,
 * `hp` his own: a special route's last boss there at the Cybeast's HP at
 * least, as the Cybeast would have been (a different last boss, never an
 * easier one); the Cybeast's and the short net's own as they are. */
int run_nest_hp(int depth, int navi, int hp);
/* A guardian's HP more, in percent, each notch of the Net's clock
 * (pacing_clock_hp, docs/world/home/). */
#define RUN_CLOCK_PERCENT 10
/* The seed of the run's layer at `depth` of kind `side` (LAYER_*): a trip
 * back's mixes in the Net's clock too (director_layer.c) */
static inline uint32_t run_layer_seed(int depth, int side) {
	return run.seed ^ (uint32_t)(depth * 2654435761u) ^ (uint32_t)(side * 40503u);
}
/* The run's own depth: on a trip back, the layer it comes home to. */
static inline int run_reached(void) { return run.home_depth ? run.home_depth : run.depth; }
/* Whether depth is the short net's Nest, the run's last layer (on threat
 * 10 its last two: the first guardian leads down to a second). */
static inline bool run_short_nest(int depth) { return run.mode == RUN_SHORT && depth >= SHORT_LAYERS; }
static inline bool run_short_last(int depth) { return run_short_nest(depth) && depth >= SHORT_LAYERS + (run.threat >= 10); }
/* The short net's second Nest guardian (threat 10): drawn from the run's
 * seed as the first is, none of the acts' guardians nor the first. */
int run_nest_second(void);
int biome_bg(int b);
/* A navi's HP at a version (0 V1, 1 EX, 2 SP) from the ROM; -1 unknown. */
int navi_hp(int navi, int version);
/* ... and the HP he is fought at as layer `depth`'s guardian (pacing_guardian_hp: act 2 holds three of them) */
int navi_hp_fought(int navi, int version, int depth);
/* One of the area's two battle backgrounds (`which` 0 or 1), without a roll (the title's backdrop, the Battle Lab's). */
int biome_backdrop(int b, int which);

#endif

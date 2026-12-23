/* The economy report (docs/game/economy/, docs/devtools/, issue #154): what
 * a run hands out, layer by layer and act by act, over many runs' seeds,
 * from the ROM without the game, under the flat plan (the rolls before
 * the issue) and the opening one in play (economy.h). Two kinds of
 * number, said apart:
 *
 * - the engine's, simulated with its own code: each layer as
 *   layer_generate makes it (its Mystery Data, dealers, Servers, traders,
 *   gates), each Mystery Data's roll (loot_mystery_roll), each dealer's
 *   stock (shop_dealer_stock), the vendor's, the guardians' Guardian
 *   Data, the requests' pay (jobs_offers);
 * - the game's, read from the ROM: each random battle (loot_random_battle)
 *   pays as BN6 picks a reward, from its enemies' reward rows by its
 *   busting table (bn6f sub_80AA910, sub_80AAA98; docs/rom/battle.md,
 *   Battle rewards), at an assumed mix of busting levels and battles a
 *   layer (econ_bust_weight, econ_battles_roll), leaned to the folder's
 *   codes as encounter.c's hook leans them.
 *
 * The run: the endless net's first cycle (the short net's are its first
 * nine layers), BN6's areas alone (where BN5's dress them, half its chips
 * would be BN5's of the same tiers), threat 0, the standard folder, no
 * helpers, every Mystery Data opened and every battle won. Each act's
 * numbers against its plan's bands (econ_band), flagged where they leave
 * them; the plan in play's count is the report's verdict. */
#include "economy_report.h"


#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "chip_pool.h"
#include "chips.h"
#include "data.h"
#include "economy.h"
#include "emu.h"
#include "game.h"
#include "guardians.h"
#include "jobs.h"
#include "layer_objs.h"
#include "liberation_board.h"
#include "loot.h"
#include "loot_souls.h"
#include "net.h"
#include "navicust.h"
#include "netmap.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "xguardian.h"

#define RUNS_MAX ECON_RUNS_MAX
#define LAYERS CYCLE_LAYERS
#define START_FOLDER 0x0213ACu   /* BN6's starting folder (docs/rom/game-state.md, Starting state) */
#define BUSTING_TABLE 0x020B9Cu  /* BN6's busting table, 12 rows of 16 pairs' offsets (docs/rom/battle.md, Battle rewards) */
#define LOW_HP_SHARE 10          /* % of battles won at 3/8 of MegaMan's HP or less: the rows' second half (assumed) */
#define GEM_KEPT 50              /* % of a battle's Mystery Data still there at its end (assumed) */
#define CODES 27                 /* A-Z and * */
#define PLANS 2
#define SOULS_TEAM 6             /* Team Colonel's Souls (souls.h), each held alone in the Souls' table */
#define SOUL_ROWS 12             /* ... and Team ProtoMan's after them, the six's kinds and theirs (loot_soul_kind_of) */

/* What a run gains or is offered on one layer (summed over the runs) */
typedef struct {
	double red, traps, red_mega, red_fit;
	double md[4], md_chip, md_zenny, md_frags, md_hpmem, md_keys, md_programs;
	double battles, bt_chip, bt_zenny, bt_hp, bt_frags;
	double gem, gem_chip, gem_zenny;
	double g_chip, g_zenny, g_hpmem;
	double dealers, dealer_chips, dealer_cost, hpmem_cost, vendors, vendor_cost;
	double vendor_programs, vendor_chips, vendor_chip_cost, skip_frags;   /* the vendor's list in BugFrags; a guardian's draft skipped */
	double servers, server_good, traders, bugtraders, vaults, officials, gates;
	double job_zenny, job_frags, job_chips, job_hpmem;
	double cash, capped_cash, answer, extra;
	double tier[CHIP_TIERS], cls[3], chips, good, strong, fit;
	double kind[SOUL_ROWS], kind_offer[SOUL_ROWS];   /* chips of each Soul's kind gained, and on the dealers' lists */
	double older;        /* 1 a run where the layer's finds have an older half */
	double own[2];       /* chips gained that are no chip of BN6's: the registry's own of BN5's, of BN4's */
	double md_id[CHIPS_IDS];   /* the layers' Mystery Data's chips by id: how widely the finds spread */
} LayerTally;

/* Where a reward lands in the tally */
enum { FROM_BATTLE, FROM_GEM, FROM_GUARDIAN };

/* One plan's measure: each layer's tally; per run and layer the codes
 * held (the most of one letter and the *s together), the zenny earned so
 * far and what the act's dealer asks for its answer and HPMemory so far */
typedef struct {
	LayerTally t[LAYERS];
	int together[RUNS_MAX][LAYERS], stars[RUNS_MAX][LAYERS], earned[RUNS_MAX][LAYERS], wanted[RUNS_MAX][LAYERS];
} Measure;

/* the endless net's, the short net's, and one the tables' probes share in
 * turn (measure clears what it fills): taken from the heap by
 * economy_report_run, 3 MB no game that never runs the report holds */
static Measure *M, *S, *probe;
static const EconPlan *const plans[PLANS] = { &econ_flat, &econ_opening };
static int runs;
static int codes_held[CODES];
static int zenny_run, wanted_run;
static int bust_fixed;   /* a busting level for every battle (the skill table), 0: the mix */
static int net_layers = LAYERS;   /* the net measured: the endless net's first cycle, or the short net (SHORT_LAYERS) */
#define GROUND_BY_SEED CHIP_NETS   /* ... each layer's as the run's seed dresses its area (run_dress) */
static int ground_net;             /* the older Net's catalogue every measured layer's half draws on (chip_pool.h's CHIP_NET_*), 0: BN6's areas alone */
static unsigned souls_held;        /* the Souls a measured run holds from its first layer (souls.h's bits) */
static unsigned kinds_more;        /* ... and the kinds of Team ProtoMan's it holds (loot_soul_kinds) */

static int cmp_int(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

static int median_at(int (*rows)[LAYERS], int col) {
	static int v[RUNS_MAX];
	for (int r = 0; r < runs; ++r) v[r] = rows[r][col];
	qsort(v, (size_t)runs, sizeof *v, cmp_int);
	return v[runs / 2];
}

/* A chip gained: its tier, class, a good one's share, its code */
static void gain_chip(LayerTally *t, int id, char code) {
	int tier = chip_pool_tier(id), cls = chip_pool_class(id);
	if (tier < 0) tier = 0;
	t->chips += 1;
	t->tier[tier] += 1;
	if (cls >= 0) t->cls[cls] += 1;
	t->good += econ_chip_good(tier);
	t->own[0] += chips_bn5(id);
	t->own[1] += chips_bn4(id);
	ChipInfo ci;
	chip_info(id, &ci);
	t->strong += chip_direct(id) && ci.power >= ECON_STRONG_POWER;
	int c = code == '*' ? 26 : code >= 'A' && code <= 'Z' ? code - 'A' : -1;
	if (c >= 0) ++codes_held[c];
	bool fits = code == '*';
	for (int k = 0; k < 3 && run.codes[k]; ++k) fits |= code == 'A' + run.codes[k] - 1;
	t->fit += fits;
	for (int k = 0; k < SOUL_ROWS; ++k) t->kind[k] += loot_soul_chip(id, k);
}

/* BN6's reward pick as a battle ends (bn6f sub_80AA910, sub_80AAA98): one
 * of its enemies at random, then an entry of its row: one of the 16 pairs'
 * offsets of the busting level's row of the table, a coin within the pair,
 * the row's second half with MegaMan at 3/8 of his HP or less; the second
 * entry of a pair in the folder's codes by the plan's lean, and in a
 * guardian's own battle his Navi chip's entries zenny (encounter.c,
 * lean_row) */
static uint16_t reward_pick(const Encounter *e, int bust, bool guardian, int depth) {
	int ids[MAX_FOES], n = 0;
	/* (a guardian's by his family and version, as emu_encounter_set
	 * names him) */
	for (int i = 0; i < e->nfoes; ++i) {
		const Foe *f = &e->foes[i];
		if (f->kind != FOE_ROCK) ids[n++] = f->id >= 0 ? f->id : enemy_id(f->kind == FOE_NAVI ? 1 : 0, f->family, f->version);
	}
	if (!n) return 0xFFFF;
	/* (an act's beat pays from its signature's row: loot_paying_id, as encounter.c hands the pick; the draw made all the same) */
	int id = ids[rng_range(0, n - 1)], paying = guardian ? 0 : loot_paying_id(e);
	if (paying) id = paying;
	int pair = R.data[BUSTING_TABLE + (uint32_t)bust * 16u + (uint32_t)rng_range(0, 15)] / 4;
	int k = pair * 2 + rng_range(0, 1) + (rng_range(0, 99) < LOW_HP_SHARE ? 10 : 0);
	uint16_t v = enemy_drop(id, k);
	if (!reward_is_chip(v)) return v;
	int chip = (int)reward_chip_id(v), code = (int)reward_chip_code(v);
	if (guardian && (chip_family(chip) == CHIP_FAMILY_NAVI || xguardian_navi_chip(chip))) return (uint16_t)(1 << 14 | loot_guardian_zenny(depth));
	char c = code >= 26 ? '*' : (char)('A' + code);
	if ((k & 1) && econ_keep_by(ECON_LEVER_LEAN, depth, run.layer_seed ^ (uint32_t)id * 2654435761u ^ (uint32_t)k * 40503u))
		c = loot_fit_code(chip, c, true);
	return reward_chip((unsigned)chip, (unsigned)(c == '*' ? 26 : c - 'A'));
}

/* A busting level by the assumed mix (econ_bust_weight), or the fixed one */
static int bust_roll(void) {
	if (bust_fixed) return bust_fixed;
	int total = 0;
	for (int b = 1; b <= ECON_BUST_S; ++b) total += econ_bust_weight(b);
	int roll = rng_range(0, total - 1);
	for (int b = 1; b <= ECON_BUST_S; ++b) {
		if (roll < econ_bust_weight(b)) return b;
		roll -= econ_bust_weight(b);
	}
	return ECON_BUST_S;
}

/* A reward of BN6's encoding into the layer's tally */
static void gain_reward(LayerTally *t, uint16_t v, int from) {
	if (v == 0xFFFF) return;
	int kind = (int)reward_kind(v), amount = (int)reward_amount(v);
	double *chips = from == FROM_GEM ? &t->gem_chip : from == FROM_GUARDIAN ? &t->g_chip : &t->bt_chip;
	double *zenny = from == FROM_GEM ? &t->gem_zenny : from == FROM_GUARDIAN ? &t->g_zenny : &t->bt_zenny;
	if (kind == 0) {
		gain_chip(t, (int)reward_chip_id(v), reward_chip_code(v) >= 26 ? '*' : (char)('A' + reward_chip_code(v)));
		*chips += 1;
	} else if (kind == 1) {
		*zenny += amount;
		zenny_run += amount;
	} else if (kind == 2) t->bt_hp += 1;
	else t->bt_frags += amount;
}

/* A battle won, with any Mystery Data that survives on the field. */
static void gain_battle(LayerTally *t, const Encounter *e, int depth) {
	t->battles += 1;
	gain_reward(t, reward_pick(e, bust_roll(), false, depth), FROM_BATTLE);
	for (int i = 0; i < e->nobj; ++i)
		if (e->obj[i].kind >> 4 == FIELD_GEM && rng_range(0, 99) < GEM_KEPT) {
			uint16_t r[4];
			loot_gem_rewards(depth, r);
			t->gem += 1;
			gain_reward(t, r[rng_range(0, 3)], FROM_GEM);
		}
}

/* The layer's random battles, each won: their rewards, and a Mystery Data
 * on the field where one is kept to the end */
static void layer_battles(LayerTally *t, int depth, int biome) {
	int n = econ_battles_roll();
	for (int k = 0; k < n; ++k) {
		bool opening = layer_in_act(depth) == 0 && (depth == 1 ? k < 2 : true);
		int kind = depth == 1 && k == 0 ? ENC_FIRST : opening ? ENC_EASY : ENC_NORMAL;
		Encounter e = loot_random_battle(depth, biome, kind, run.layer_seed, k);
		loot_battle_fought(&e);
		gain_battle(t, &e, depth);
	}
}

/* The guardian's battle and his Guardian Data: the game's reward (his Navi
 * chip's entries zenny), his chip and five HPMemory (docs/game/progression/structure.md,
 * Growth) */
static void layer_guardian(LayerTally *t, int depth, int biome) {
	int navi = run_guardian(biome);
	if (navi <= 0 || guardian_moved(navi)) return;
	Encounter e = make_boss(depth, biome, navi);
	gain_reward(t, reward_pick(&e, bust_roll(), true, depth), FROM_GUARDIAN);
	int chip = e.nfoes ? navi_chip(navi, e.foes[0].version) : 0;
	if (chip > 0) {
		ChipInfo ci;
		chip_info(chip, &ci);
		gain_chip(t, chip, ci.ncodes ? ci.codes[0] : '*');
		t->g_chip += 1;
	}
	t->g_hpmem += 5;
	/* (a tournament on the act's first layer, entered and won: its
	 * champion's prize, counted with the act's guardian's; its rounds pay
	 * nothing) */
	int chips[3], codes[3], n = economy_tourney_prize(depth - 2, chips, codes);
	for (int r = 0; r < n; ++r) {
		gain_chip(t, chips[r], codes[r] >= 26 ? '*' : (char)('A' + codes[r]));
		t->g_chip += 1;
	}
	/* (his draft skipped, but the net's last: docs/game/navicust.md, 2) */
	if (depth < net_layers) t->skip_frags += navicust_skip_frags(depth);
}

/* A purple data's chip, as layer_objs.c's purple_content rolls it (no
 * dealer's stock to leave out here) */
static void purple_find(LayerTally *t, int depth) {
	char code = '*';
	int id = roll_chip(depth, 4, &code);
	for (int k = 0; k < 16 && (code == '*' || chip_pool_tier(id) < 2); ++k) id = roll_chip(depth, 4, &code);
	gain_chip(t, id, code);
	t->md_chip += 1;
}

/* The first of the layer's data a RegUp may take, -1 none */
static int first_blue(void) {
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_MYSTERY && layer.obj[i].param >= 1 && layer.obj[i].param != MD_PURPLE) return i;
	return -1;
}

/* The layer's Mystery Data, every one opened: what each holds, but the
 * ones a RegUp, a NaviCust program or a ScrtData takes (layer_objs.c,
 * fill_mystery) */
static bool layer_mystery(LayerTally *t, int depth, int *fragments) {
	LootFind finds[MAX_OBJS];
	int n = 0;
	RedData red = loot_red_data();
	const int taken[LAYER_FINDS] = { layer_regup(depth, LAYER_NORMAL) > 0 ? first_blue() : -1, -1, -1 };
	bool frag = *fragments < 3 && depth >= 4 && rng_range(0, 99) < 35;
	int program = layer_hides_program(LAYER_NORMAL, run.biome) ? layer_program_md(taken, frag) : -1;
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		if (o->type != OBJ_MYSTERY) continue;
		t->md[o->param == MD_PURPLE ? 3 : o->param] += 1;
		if (o->param == MD_PURPLE) { purple_find(t, depth); continue; }
		if (i == taken[0]) { t->md_keys += 1; continue; }
		if (i == program) { t->md_programs += 1; continue; }
		if (frag) { frag = false; ++*fragments; t->md_keys += 1; continue; }
		finds[n] = loot_mystery_roll(o->param, depth);
		red_data_consider(&red, o, n, finds[n].kind == LOOT_FIND_CHIP);
		++n;
	}
	for (int k = 0; k < n; ++k) {
		LootFind f = finds[k];
		if (k == red.slot) {
			t->red += 1;
			t->red_mega += chip_pool_class(red.chip) == 1;
			t->red_fit += red.code == loot_folder_code(red.chip, true);
			t->md[0] -= 1;
			if (red.trapped) { t->traps += 1; continue; }
			f = (LootFind){ LOOT_FIND_CHIP, red.chip, red.code };
		}
		if (f.kind == LOOT_FIND_CHIP) { gain_chip(t, f.value, f.code); t->md_chip += 1; t->md_id[(unsigned)f.value & CHIP_ID_MASK] += 1; }
		else if (f.kind == LOOT_FIND_ZENNY) { t->md_zenny += f.value; zenny_run += f.value; }
		else if (f.kind == LOOT_FIND_BUGFRAGS) t->md_frags += f.value;
		else t->md_hpmem += 1;
	}
	return red.slot >= 0 && red.trapped;
}

/* The Net Dealer's stock, as layer_objs.c's install_begin asks for it;
 * the act's middle layer's answer (his first chip, all he has of it) and
 * HPMemory are what a run wants of him */
static int dealers_empty;   /* (dealers with nothing to sell, every plan's runs: none, issue #929) */

static void layer_dealer(LayerTally *t, int depth, int biome) {
	int navi = run_guardian(biome);
	int counter = counter_element(depth, biome, navi);
	bool weakless = navi > 0 && guardian_weakness(navi) <= 0;
	ShopItem stock[SHOP_MAX_ITEMS];
	int n = shop_dealer_stock(depth, weakless ? -1 : counter, weakless ? counter : 0, stock);
	t->dealers += 1;
	int rows = 0;
	for (int i = 0; i < n; ++i) rows += stock[i].stock > 0;
	if (!rows) ++dealers_empty;
	for (int i = 0; i < n; ++i) {
		int cost = stock[i].price * 100 * (stock[i].kind == 2 ? stock[i].stock : 1);
		bool wanted = layer_in_act(depth) == 1 && (i == 0 || (stock[i].kind == 1 && stock[i].id == 0x70));
		if (stock[i].kind == 2) { t->dealer_chips += stock[i].stock; t->dealer_cost += cost; }
		else if (stock[i].kind == 1 && stock[i].id == 0x70) t->hpmem_cost += cost;
		if (wanted) wanted_run += cost;
		if (i == 0 && stock[i].kind == 2) t->answer += cost;
		if (i && stock[i].kind == 2 && cost > t->extra) t->extra = cost;
		for (int k = 0; k < SOUL_ROWS && stock[i].kind == 2; ++k) t->kind_offer[k] += loot_soul_chip(stock[i].id, k) * stock[i].stock;
	}
}

/* A Server's prize: a pick of three, each the hardest hitting of four two
 * layers deeper (layer_objs.c, install_server, without its folder and
 * stock checks); good where one of the three is */
static void layer_server(LayerTally *t, int depth) {
	bool good = false;
	for (int k = 0; k < 3; ++k) {
		int best = -1, power = -1;
		for (int r = 0; r < 4; ++r) {
			char code;
			int id = roll_chip(depth + 2, 4, &code);
			ChipInfo ci;
			chip_info(id, &ci);
			int p = chip_direct(id) ? ci.power : 0;
			if (p > power) { power = p; best = id; }
		}
		good |= best > 0 && econ_chip_good(chip_pool_tier(best));
	}
	t->servers += 1;
	t->server_good += good;
}

/* What stands on the layer besides its data: dealers, vendors, Servers,
 * traders, gates */
static void layer_services(LayerTally *t, int depth, int biome) {
	for (int i = 0; i < layer.nobj; ++i) {
		switch (layer.obj[i].type) {
		case OBJ_SHOP: layer_dealer(t, depth, biome); break;
		case OBJ_PROGRAMS: {
			ShopItem p[SHOP_MAX_ITEMS];
			int n = shop_program_stock(depth, p);
			t->vendors += 1;
			for (int k = 0; k < n; ++k) {
				if (p[k].kind == 3) { t->vendor_programs += 1; t->vendor_cost += p[k].price; }
				else { t->vendor_chips += 1; t->vendor_chip_cost += p[k].price; }
			}
			break;
		}
		case OBJ_CHALLENGE: layer_server(t, depth); break;
		case OBJ_TRADER: t->traders += 1; break;
		case OBJ_BUGTRADER: t->bugtraders += 1; break;
		case OBJ_VAULT: t->vaults += 1; break;
		case OBJ_OFFICIAL: t->officials += 1; break;
		case OBJ_NAVI_GATE: t->gates += 1; break;
		default: break;
		}
	}
}

/* The requests home offers before an act (each of three, as offered) */
static void act_jobs(LayerTally *t, int depth) {
	if (run_short_nest(depth)) return;
	Job j[JOB_ASKERS];
	int cash = 0, capped = 0;
	jobs_offers(run.seed, depth, j);
	for (int k = 0; k < JOB_ASKERS; ++k) {
		if (j[k].pay_kind == PAY_ZENNY) t->job_zenny += j[k].pay;
		else if (j[k].pay_kind == PAY_BUGFRAGS) t->job_frags += j[k].pay;
		else if (j[k].pay_kind == PAY_CHIP) t->job_chips += 1;
		else t->job_hpmem += j[k].pay;
		if (j[k].pay_kind == PAY_ZENNY && j[k].pay > cash) cash = j[k].pay;
		jobs_at_hp_cap(&j[k]);
		if (j[k].pay_kind == PAY_ZENNY && j[k].pay > capped) capped = j[k].pay;
	}
	t->cash += cash;
	t->capped_cash += capped;
}

/* The run's folder: BN6's starting one, its codes as each layer reads them */
static void start_folder(void) {
	uint16_t folder[30];
	for (int i = 0; i < 30; ++i) folder[i] = rom_u16(START_FOLDER + 2u * (uint32_t)i);
	loot_folder_codes(folder, 30, run.codes);
	loot_folder_counts(folder, 30);
	loot_soul_souls(souls_held);
	loot_soul_kinds(kinds_more);
}

/* Shared by the first-cycle tables and the longer spending runs. */
static void roll_layer(LayerTally *t, int depth, int *fragments) {
	int biome = biome_for_depth(depth);
	run.depth = depth;
	run.biome = biome;
	run.side_kind = LAYER_NORMAL;
	run.layer_seed = run.seed ^ (uint32_t)(depth * 2654435761u);
	loot_layer_nets(-1, -1);
	/* (the older Net's ground: the layer's half of the finds from its catalogue, as loot_layer_nets sets it there) */
	if (ground_net == GROUND_BY_SEED) {
		/* (as the run's seed dresses the layer's area, run_dress: its share and catalogue alone, the battles the report's own) */
		loot_layer_nets(biome, run_dress(biome));
		int share = loot_older_share, net = loot_older_net;
		loot_layer_nets(-1, -1);
		loot_older_share = share;
		loot_older_net = net;
	} else if (ground_net > CHIP_NET_BN6 && chip_pool_net_read(ground_net)) {
		loot_older_share = LOOT_OLDER_SHARE;
		loot_older_net = ground_net;
	}
	t->older += loot_older_share > 0;
	LayerKit kit;
	netmap_kit(biome, &kit);
	layer_generate(run.layer_seed, depth, biome, LAYER_NORMAL, &kit);
	rng_seed(run.layer_seed ^ 0xEC0A0001u);
	if (layer_in_act(depth) == 0) act_jobs(t, depth);
	layer_services(t, depth, biome);
	bool trap = layer_mystery(t, depth, fragments);
	layer_battles(t, depth, biome);
	/* Roll the extra battle last. A trap must not reroll later finds
	 * or change the number of random encounters in the comparison. */
	if (trap) {
		Encounter e = make_encounter(depth, biome, ENC_RED_DATA);
		gain_battle(t, &e, depth);
	}
	if (is_boss_depth(depth)) layer_guardian(t, depth, biome);
}

EconLayer economy_layer(int depth, int *fragments) {
	LayerTally *t = probe->t;
	memset(t, 0, sizeof *t);
	roll_layer(t, depth, fragments);
	return (EconLayer){
		.field = (int)t->md_zenny, .battles = (int)(t->bt_zenny + t->gem_zenny),
		.guardian = (int)t->g_zenny, .memories = (int)(t->md_hpmem + t->g_hpmem),
		.cash = (int)t->cash, .capped_cash = (int)t->capped_cash,
		.stock = (int)t->dealer_cost, .answer = (int)t->answer, .extra = (int)t->extra, .memory = (int)t->hpmem_cost,
	};
}

static void one_layer(Measure *m, int r, int depth, int *fragments) {
	roll_layer(&m->t[depth - 1], depth, fragments);
	int top = 0;
	for (int c = 0; c < 26; ++c) if (codes_held[c] > top) top = codes_held[c];
	m->together[r][depth - 1] = top + codes_held[26];
	m->stars[r][depth - 1] = codes_held[26];
	m->earned[r][depth - 1] = zenny_run;
	m->wanted[r][depth - 1] = wanted_run;
}

void economy_start_run(int r, int threat) {
	run_new(0xEC0A0000u + (uint32_t)r * 7919u);
	run.mode = net_layers == SHORT_LAYERS ? RUN_SHORT : RUN_ENDLESS;
	run.threat = (uint8_t)threat;
	start_folder();
	memset(codes_held, 0, sizeof codes_held);
	zenny_run = wanted_run = 0;
}

static void one_run(Measure *m, int r) {
	economy_start_run(r, 0);
	int fragments = 0;
	for (int depth = 1; depth <= net_layers; ++depth) one_layer(m, r, depth, &fragments);
}

/* Every run of a net of `layers` under `plan` */
static void measure(Measure *m, const EconPlan *plan, int layers) {
	const EconPlan *was = econ_plan;
	econ_plan = plan;
	net_layers = layers;
	memset(m->t, 0, sizeof m->t);
	for (int r = 0; r < runs; ++r) one_run(m, r);
	econ_plan = was;
	net_layers = LAYERS;
}

/* (the Nest the net's last layer) */
static void act_range(int act, int *first, int *last) {
	*first = act == ECON_ACTS - 1 ? net_layers : act * 3 + 1;
	*last = act == ECON_ACTS - 1 ? net_layers : *first + 2;
}

/* An act's layers summed, per run */
static LayerTally act_sum(const Measure *m, int act) {
	int first, last;
	act_range(act, &first, &last);
	LayerTally s;
	memset(&s, 0, sizeof s);
	double *o = (double *)&s;
	for (int d = first; d <= last; ++d) {
		const double *v = (const double *)&m->t[d - 1];
		for (size_t k = 0; k < sizeof s / sizeof *o; ++k) o[k] += v[k] / runs;
	}
	return s;
}

static const char *const act_names[ECON_ACTS] = { "1", "2", "3", "4", "5", "6", "Nest" };

/* An act's five measured numbers, the bands' (econ_band) */
static void act_metrics(Measure *m, int act, double v[ECON_METRICS]) {
	int first, last;
	act_range(act, &first, &last);
	LayerTally s = act_sum(m, act);
	v[ECON_CHIPS] = s.chips;
	v[ECON_GOOD] = s.chips ? 100 * s.good / s.chips : 0;
	v[ECON_MD] = s.md[0] + s.md[1] + s.md[2] + s.md[3] + s.red;
	v[ECON_ZENNY] = s.bt_zenny + s.md_zenny + s.gem_zenny + s.g_zenny;
	v[ECON_CODES] = median_at(m->together, last - 1);
}

/* The before-and-after table of a net (the endless net's six acts and
 * its Nest, `ms` its two plans' measures, or the short net's three and
 * its Nest): each act's numbers under both plans, each against its own
 * plan's bands (! outside); how many of the plan in play's are outside */
static int compare_table(FILE *out, Measure *ms, bool short_net) {
	static const char *const names[ECON_METRICS] = { "chips", "good%", "MD", "zenny", "codes" };
	static const int endless[] = { 0, 1, 2, 3, 4, 5, ECON_ACTS - 1 }, brief[] = { 0, 1, 2, ECON_ACTS - 1 };
	const int *acts = short_net ? brief : endless;
	int nacts = short_net ? 4 : 7, flagged = 0;
	net_layers = short_net ? SHORT_LAYERS : LAYERS;
	if (short_net) fprintf(out, "\nThe short net (a new run's: layers 1-%d, its Nest the last), before (flat) -> now (opening), as above:\nact  ", SHORT_LAYERS);
	else fprintf(out, "\nBy act, before (flat) -> now (opening) (per run, the act's layers together; codes: the most chips gained in one letter\n"
		"with the *s at the act's end, median run; ! outside its plan's band, economy.h):\nact  ");
	for (int k = 0; k < ECON_METRICS; ++k) fprintf(out, " %17s", names[k]);
	fprintf(out, "   earned/wanted so far (median)\n");
	for (int i = 0; i < nacts; ++i) {
		int first, last;
		act_range(acts[i], &first, &last);
		double v[PLANS][ECON_METRICS];
		for (int p = 0; p < PLANS; ++p) act_metrics(&ms[p], acts[i], v[p]);
		fprintf(out, "%-4s ", act_names[acts[i]]);
		for (int k = 0; k < ECON_METRICS; ++k) {
			bool out_of[PLANS];
			for (int p = 0; p < PLANS; ++p) {
				EconBand band = econ_band(plans[p], short_net, k, acts[i]);
				out_of[p] = v[p][k] < band.lo || v[p][k] > band.hi;
			}
			flagged += plans[0] == econ_plan ? out_of[0] : out_of[1];
			fprintf(out, " %7.1f%s->%7.1f%s", v[0][k], out_of[0] ? "!" : " ", v[1][k], out_of[1] ? "!" : " ");
		}
		fprintf(out, "   %6d/%-6d -> %6d/%d\n", median_at(ms[0].earned, last - 1), median_at(ms[0].wanted, last - 1),
			median_at(ms[1].earned, last - 1), median_at(ms[1].wanted, last - 1));
	}
	net_layers = LAYERS;
	return flagged;
}

/* Where the chips and zenny come from, by act */
static void sources_table(FILE *out, const Measure *m, const char *name) {
	fprintf(out, "\nWhere an act's chips and zenny come from, %s (per run): its battles (BN6's rows), the field's Mystery\n"
		"Data in them, the layers' Mystery Data, the guardian; and what is offered: dealers' chips, Servers' prizes (good%% of\n"
		"them), the requests' pay (all three offered), traders and gates\n"
		"act  battles chip/zenny/hp   gem chip/zenny   MD chip/zenny/frags/hpmem   guardian chip/zenny/hpmem   dealers chips $"
		"      servers good%%  requests zenny/frags/chips/hpmem   traders bug  vault official gate\n", name);
	for (int a = 0; a < ECON_ACTS; ++a) {
		LayerTally s = act_sum(m, a);
		fprintf(out, "%-4s %5.1f %4.1f/%5.0f/%4.2f  %4.2f/%5.0f   %4.1f/%5.0f/%4.1f/%4.2f    %4.2f/%5.0f/%4.1f       %4.2f %5.1f %6.0f  "
			"%4.2f %5.0f   %5.0f/%4.1f/%4.1f/%4.1f       %4.2f %4.2f  %4.2f %4.2f %4.2f\n",
			act_names[a], s.battles, s.bt_chip, s.bt_zenny, s.bt_hp, s.gem_chip, s.gem_zenny, s.md_chip, s.md_zenny, s.md_frags, s.md_hpmem,
			s.g_chip, s.g_zenny, s.g_hpmem, s.dealers, s.dealer_chips, s.dealer_cost + s.hpmem_cost, s.servers,
			s.servers ? 100 * s.server_good / s.servers : 0, s.job_zenny, s.job_frags, s.job_chips, s.job_hpmem, s.traders, s.bugtraders,
			s.vaults, s.officials, s.gates);
	}
}

/* BugFrags by act (docs/game/navicust.md, 3 and 4): what comes in, and the
 * NaviCust vendor's prices */
static void bugfrag_table(FILE *out, const Measure *m) {
	fprintf(out, "\nBugFrags by act, now (per run): the layers' Mystery Data, the requests' (all three offered), BN6's battle\n"
		"rewards, the guardian's draft skipped, battles won with one bug level (a BugFrag each); the vendor's lists:\n"
		"programs and the BugFrag Trader's chip, their mean price; the programs for none: the Undernet's blue data's, and\n"
		"one beside each Server's chips\n"
		"act     MD  requests  battles   skip  bugged1   vendors  programs  price   chips  price   hidden  Servers'\n");
	for (int a = 0; a < ECON_ACTS; ++a) {
		LayerTally s = act_sum(m, a);
		fprintf(out, "%-4s %5.1f %8.1f %8.1f %6.1f %8.1f %9.2f %9.2f %6.1f %7.2f %6.1f %8.2f %9.2f\n", act_names[a], s.md_frags, s.job_frags,
			s.bt_frags, s.skip_frags, s.battles, s.vendors, s.vendor_programs, s.vendor_programs ? s.vendor_cost / s.vendor_programs : 0,
			s.vendor_chips, s.vendor_chips ? s.vendor_chip_cost / s.vendor_chips : 0, s.md_programs, s.servers);
	}
}

/* The variety of the Mystery Data's chips: e to their entropy over every
 * run, the number of chips found equally often that would spread as far
 * (docs/game/economy/measuring.md, Variety) */
static double md_kinds(const LayerTally *s) {
	double n = 0, h = 0;
	for (int i = 0; i < CHIPS_IDS; ++i) n += s->md_id[i];
	for (int i = 0; i < CHIPS_IDS; ++i) if (s->md_id[i] > 0) h -= s->md_id[i] / n * log(s->md_id[i] / n);
	return n > 0 ? exp(h) : 0;
}

/* Rarity: the chips gained by tier, how many fit the folder's codes, and
 * how widely the Mystery Data's spread */
static void rarity_table(FILE *out) {
	fprintf(out, "\nThe chips gained by tier (chip_pool.h: 0 common, 1 uncommon, 2 rare standard, 3 rarer or Mega, 4 Mega 5-star\n"
		"or Giga), %% of the act's, before (flat) -> now (opening); good = tier %d or more; strong = a straight hit of %d or more; fit = in\n"
		"one of the folder's codes or *; kinds = the layers' Mystery Data's chips, e to their entropy over every run\n"
		"act   tier0      tier1      tier2      tier3      tier4      strong%%    fit%%       mega        giga          kinds\n", ECON_GOOD_TIER,
		ECON_STRONG_POWER);
	for (int a = 0; a < ECON_ACTS; ++a) {
		LayerTally s[PLANS];
		for (int p = 0; p < PLANS; ++p) s[p] = act_sum(&M[p], a);
		fprintf(out, "%-4s ", act_names[a]);
		for (int k = 0; k < CHIP_TIERS; ++k)
			fprintf(out, " %3.0f -> %3.0f", 100 * s[0].tier[k] / (s[0].chips ? s[0].chips : 1), 100 * s[1].tier[k] / (s[1].chips ? s[1].chips : 1));
		fprintf(out, " %3.0f -> %3.0f %3.0f -> %3.0f %4.2f -> %4.2f %4.2f -> %4.2f %5.1f -> %5.1f\n", 100 * s[0].strong / (s[0].chips ? s[0].chips : 1),
			100 * s[1].strong / (s[1].chips ? s[1].chips : 1), 100 * s[0].fit / (s[0].chips ? s[0].chips : 1),
			100 * s[1].fit / (s[1].chips ? s[1].chips : 1), s[0].cls[1], s[1].cls[1], s[0].cls[2], s[1].cls[2], md_kinds(&s[0]), md_kinds(&s[1]));
	}
}

/* By layer: the Mystery Data laid (the rich among the blue), the chips
 * gained, the codes held and the *s among them, the zenny earned so far
 * (median run), both plans */
static void layers_table(FILE *out) {
	fprintf(out, "\nBy layer (per run), before (flat) -> now (opening): Mystery Data laid (green / blue, rich of them / purple), chips gained, the\n"
		"codes held (the most in one letter with the *s) and the *s, the zenny earned so far (median run)\n"
		"layer   green          blue           rich           purple      chips           codes      *s         zenny so far\n");
	for (int d = 1; d <= LAYERS; ++d) {
		const LayerTally *t = &M[0].t[d - 1], *u = &M[1].t[d - 1];
		fprintf(out, "%5d   %4.2f -> %4.2f   %4.2f -> %4.2f   %4.2f -> %4.2f   %4.2f -> %4.2f  %5.2f -> %5.2f   %2d -> %2d   %2d -> %2d   %6d -> %6d\n",
			d, t->md[0] / runs, u->md[0] / runs, (t->md[1] + t->md[2]) / runs, (u->md[1] + u->md[2]) / runs, t->md[2] / runs, u->md[2] / runs,
			t->md[3] / runs, u->md[3] / runs, t->chips / runs, u->chips / runs, median_at(M[0].together, d - 1), median_at(M[1].together, d - 1),
			median_at(M[0].stars, d - 1), median_at(M[1].stars, d - 1), median_at(M[0].earned, d - 1), median_at(M[1].earned, d - 1));
	}
}

/* The same seeds show the maximum extra prizes a stack of Untraps
 * could secure. The bands above measure taking the risk each time. */
static void red_table(FILE *out) {
	fprintf(out, "\nRed Data per run, opening plan. A trap pays only battle drops. With Untrap every crystal pays its chip.\n"
		"act    chips on Open      traps     with Untrap     of those Mega    in folder codes or *\n");
	for (int a = 0; a < ECON_ACTS - 1; ++a) {
		LayerTally s = act_sum(&M[1], a);
		fprintf(out, "%-4s %15.2f %10.2f %15.2f %17.2f %23.2f\n", act_names[a], s.red - s.traps, s.traps, s.red, s.red_mega, s.red_fit);
	}
}

/* The opening plan's curves: each lever's share by act, on the endless net
 * and the short one */
static void curves_table(FILE *out) {
	static const char *const levers[ECON_LEVERS] = { "green MD", "MD chips", "good weight", "zenny", "lean" };
	fprintf(out, "\nThe opening plan's curves, in play (economy.c: floor + (1 - floor) ln(1 + bend x) / ln(1 + bend), x the act over the net's\n"
		"last before its Nest): each lever's share of the flat plan's by act, the endless net | the short net\nlever        floor bend ");
	for (int a = 0; a < 6; ++a) fprintf(out, "  act %d", a + 1);
	fprintf(out, " |");
	for (int a = 0; a < 3; ++a) fprintf(out, "  act %d", a + 1);
	fprintf(out, "\n");
	for (int l = 0; l < ECON_LEVERS; ++l) {
		EconCurve c = econ_opening.lever[l];
		fprintf(out, "%-12s %4.2f %4.1f ", levers[l], c.floor, c.bend);
		for (int a = 0; a < 6; ++a) fprintf(out, "  %5.2f", econ_curve(c, a / 5.0));
		fprintf(out, " |");
		for (int a = 0; a < 3; ++a) fprintf(out, "  %5.2f", econ_curve(c, a / 2.0));
		fprintf(out, "\n");
	}
}

/* BN6's own skill table: a battle's reward at each busting level, the
 * plan in play, acts 1 and 4 (the rows' chip share and zenny a battle) */
static void skill_table(FILE *out) {
	static const int levels[] = { 4, 6, 8, 10, ECON_BUST_S };
	fprintf(out, "\nBusting level pays (BN6's table, the plan in play): a battle's chip %% and zenny, every battle at one level\nact ");
	for (unsigned k = 0; k < sizeof levels / sizeof *levels; ++k) fprintf(out, "   level %-2s     ", levels[k] == ECON_BUST_S ? "S" : "");
	fprintf(out, "\n");
	int keep = runs;
	runs = runs < 100 ? runs : 100;
	for (int a = 0; a < 6; a += 3) {
		fprintf(out, "%-4d", a + 1);
		for (unsigned k = 0; k < sizeof levels / sizeof *levels; ++k) {
			bust_fixed = levels[k];
			measure(probe, econ_plan, LAYERS);
			LayerTally s = act_sum(probe, a);
			fprintf(out, "  %3d: %3.0f%% %4.0f", levels[k], s.battles ? 100 * s.bt_chip / s.battles : 0, s.battles ? s.bt_zenny / s.battles : 0);
		}
		fprintf(out, "\n");
	}
	bust_fixed = 0;
	runs = keep;
}

/* A dark layer's par prize (docs/game/liberation/, lib_prizes.c), act by act
 * at its middle layer, where the dark way stands: its two chips (their good
 * share and their price at a dealer's, chip_price) and the zenny over par,
 * both plans. Not in the acts' sums or bands: a run takes the dark way by
 * its choice at a fork, in place of a layer's finds. Counted outside where
 * over par would pay as much as the chip at par is worth. */
static int dark_table(FILE *out) {
	fprintf(out, "\nA dark layer's par prize (BN5's tiers: a chip two under par, a chip at par, zenny over par), before (flat) -> now\n"
		"(opening), per board: each chip's good %%, mean tier and price at a dealer's (chip_price), the zenny over par (!: as much\n"
		"as the chip at par is worth, or more)\n"
		"act   two under: good%%  tier  price      at par: good%%  tier  price      over par zenny\n");
	int flagged = 0;
	for (int a = 1; a < 6; ++a) {
		int depth = 3 * a + 2;
		double good[PLANS][2] = { { 0 } }, tier[PLANS][2] = { { 0 } }, price[PLANS][2] = { { 0 } };
		int zenny[PLANS];
		for (int p = 0; p < PLANS; ++p) {
			const EconPlan *was = econ_plan;
			econ_plan = plans[p];
			for (int r = 0; r < runs; ++r) {
				run_new(0xEC0A0000u + (uint32_t)r * 7919u);
				run.mode = RUN_ENDLESS;
				start_folder();
				run.depth = depth;
				run.layer_seed = run.seed ^ (uint32_t)(depth * 2654435761u);
				for (int k = 0; k < 2; ++k) {
					int code, chip = lib_prize_chip(k, depth, &code), t = chip_pool_tier(chip);
					good[p][k] += econ_chip_good(t);
					tier[p][k] += t;
					price[p][k] += chip_price(chip);
				}
			}
			zenny[p] = lib_par_zenny(depth);
			econ_plan = was;
		}
		/* (the guard: over par pays less than the chip at par is worth) */
		int now = plans[0] == econ_plan ? 0 : 1;
		bool over = zenny[now] >= price[now][1] / runs;
		flagged += over;
		fprintf(out, "%-4d ", a + 1);
		for (int k = 0; k < 2; ++k)
			fprintf(out, "  %3.0f -> %3.0f  %3.1f -> %3.1f  %4.0f -> %4.0f", 100 * good[0][k] / runs, 100 * good[1][k] / runs, tier[0][k] / runs,
				tier[1][k] / runs, price[0][k] / runs, price[1][k] / runs);
		fprintf(out, "   %4d -> %4d%s\n", zenny[0], zenny[1], over ? "!" : "");
	}
	/* (BN5's Darkloids' own chips, the prize where the act's Darkloid is one
	 * of theirs: the runs above meet BN6's Navis, the Darkloids being met only
	 * once the core has installed them; each act's over par against his V1) */
	for (int ai = BN5_NAVI_SHADEMAN; ai <= BN5_NAVI_COSMOMAN; ++ai) {
		int sp = lib_darkloid_prize(ai, 0), v1 = lib_darkloid_prize(ai, 1);
		if (!sp || !v1) continue;
		int over = 0;
		for (int a = 1; a < 6; ++a) over += lib_par_zenny(3 * a + 2) >= chip_price(v1);
		flagged += over;
		fprintf(out, "BN5's Darkloid %d's own: two under par his SP (%d), tier %d, %d; at par his V1 (%d), tier %d, %d; over par as much or more in %d act(s)%s\n",
			ai, sp, chip_pool_tier(sp), chip_price(sp), v1, chip_pool_tier(v1), chip_price(v1), over, over ? "!" : "");
	}
	return flagged;
}

/* A held Soul's kind (loot_souls.h): each Soul held alone from the first
 * layer, under the plan in play: its kind's chips gained by act (the finds,
 * the battles' rows, the field's data, the Guardian Data), before (none
 * held, nothing leaned) -> now, and on the dealers' lists now; and every
 * chip gained over the net, which the lean leaves as it was */
static void souls_table(FILE *out) {
	static const char *const names[SOUL_ROWS] = { "Colonel", "ShadowMan", "NumberMan", "TomahawkMan", "KnightMan", "ToadMan", "ProtoMan",
		"GyroMan", "SearchMan", "NapalmMan", "MagnetMan", "Meddy" };
	static const char *const kinds[] = { "Fire", "Aqua", "Elec", "Wood", "Recov", "Plus", "Sword", "Invis", "Cursor", "Obst", "Wind", "Break" };
	if (loot_soul_kind_of(0) < 0) {
		fprintf(out, "\nA held Soul's kind: none measured, BN5's ROM not read (a run holds no Soul without it)\n");
		return;
	}
	fprintf(out, "\nA held Soul's kind (loot_souls.h: %d%% of the Mystery Data's chips, of the tier rolled; a dealer's last chip), the plan in\n"
		"play, each Soul held alone from the first layer (a run wins one from a BN5 guardian, at an act's end): the chips of its kind\n"
		"gained per run by act (the finds, the battles' rows, the field's data, the Guardian Data), before (none held) -> now; on the\n"
		"dealers' lists by act, now; every chip gained over the net, before -> now\n"
		"soul         kind  ", LOOT_SOUL_LEAN);
	for (int a = 0; a < ECON_ACTS; ++a) fprintf(out, " %-12s", act_names[a]);
	fprintf(out, "  dealers' lists                     all chips\n");
	const Measure *before = &M[econ_plan == plans[0] ? 0 : 1];
	for (int k = 0; k < SOUL_ROWS; ++k) {
		int kind = loot_soul_kind_of(k);
		/* (Team Colonel's held as souls.h's bits; Team ProtoMan's by their kinds, as souls_lean leans to them) */
		if (k < SOULS_TEAM) souls_held = 1u << k;
		else kinds_more = kind >= 0 ? 1u << kind : 0;
		measure(probe, econ_plan, LAYERS);
		souls_held = kinds_more = 0;
		fprintf(out, "%-12s %-5s", names[k], kind >= 0 && kind < (int)(sizeof kinds / sizeof *kinds) ? kinds[kind] : "-");
		double all[2] = { 0, 0 };
		for (int a = 0; a < ECON_ACTS; ++a) {
			LayerTally b = act_sum(before, a), n = act_sum(probe, a);
			fprintf(out, " %4.2f->%4.2f ", b.kind[k], n.kind[k]);
			all[0] += b.chips;
			all[1] += n.chips;
		}
		fprintf(out, " ");
		for (int a = 0; a < ECON_ACTS; ++a) fprintf(out, " %4.2f", act_sum(probe, a).kind_offer[k]);
		fprintf(out, "   %5.1f->%5.1f\n", all[0], all[1]);
	}
	/* (the chips a run can hold of each kind, BN6's and the older Net's own, by
	 * tier: where a find's tier has none, it stays as it rolled) */
	fprintf(out, "Chips of each kind a run can hold (chip_pool.h), by tier 0-4: BN6's + the older Net's own (BN5's and BN4's)\n");
	for (int k = 0; k < SOUL_ROWS; ++k) {
		int by[2][CHIP_TIERS] = { { 0 } };
		for (int id = 1; id < CHIPS_IDS; ++id) {
			int t = chip_pool_tier(id);
			if (t >= 0 && loot_soul_chip(id, k)) ++by[chips_bn5(id) || chips_bn4(id)][t];
		}
		fprintf(out, "%-12s", names[k]);
		for (int t = 0; t < CHIP_TIERS; ++t) fprintf(out, "  %2d+%-2d", by[0][t], by[1][t]);
		fprintf(out, "\n");
	}
}

/* The older Net's half (docs/multirom/one-net.md; docs/multirom/bn4-chips.md,
 * unit 7): each catalogue's chips by tier, and a run made wholly on its
 * ground (every layer's finds and stock half its catalogue's, more than
 * any run has: a run's areas are BN6's and the older Net's by turns) under
 * the plan in play, against the same bands; how many are outside */
static int nets_table(FILE *out) {
	static const char *const names[CHIP_NETS] = { "BN6's areas", "BN5's ground", "BN4's ground", "the deep" };
	static const char *const metrics[ECON_METRICS] = { "chips", "good%", "MD", "zenny", "codes" };
	static const int acts[] = { 0, 1, 2, 3, 4, 5, ECON_ACTS - 1 };
	static short all[CHIPS_IDS];
	int flagged = 0;
	fprintf(out, "\nThe older Net's half (%d%% of a layer's finds and stock on another game's ground and in the deep, of the tier rolled, BN6's\n"
		"where the catalogue has none of it; chip_pool.h): each catalogue's chips by tier 0-4, of them the registry's own (BN5's + BN4's)\n",
		LOOT_OLDER_SHARE);
	for (int net = 0; net < CHIP_NETS; ++net) {
		int by[CHIP_TIERS] = { 0 }, own[2][CHIP_TIERS] = { { 0 } }, n = chip_pool_list(net, all, CHIPS_IDS);
		for (int i = 0; i < n; ++i) {
			int t = chip_pool_tier(all[i]);
			if (t < 0) continue;
			++by[t];
			own[0][t] += chips_bn5(all[i]);
			own[1][t] += chips_bn4(all[i]);
		}
		fprintf(out, "%-13s", names[net]);
		for (int t = 0; t < CHIP_TIERS; ++t) fprintf(out, "  %3d (%2d+%-2d)", by[t], own[0][t], own[1][t]);
		fprintf(out, "  %s\n", chip_pool_net_read(net) ? "" : "its ROM not read");
	}
	fprintf(out, "A run as its seed dresses it (run_dress: the older Net's areas of the ROMs read, each in its runs; the deep's acts where\n"
		"BN5's ROM is read), then a run wholly on each ground (more than any run has), the plan in play, by act (! outside the plan's\n"
		"band; the seed's run's counted); older%% = the layers with an older half; own = the registry's own chips gained, BN5's + BN4's\n"
		"ground        act  ");
	for (int k = 0; k < ECON_METRICS; ++k) fprintf(out, " %8s", metrics[k]);
	fprintf(out, "   fit%%  kinds  older%%   own\n");
	for (int g = 0; g <= CHIP_NETS; ++g) {
		int net = g ? g - 1 : GROUND_BY_SEED;
		if (net == CHIP_NET_BN6 || (net < CHIP_NETS && !chip_pool_net_read(net))) continue;
		ground_net = net;
		measure(probe, econ_plan, LAYERS);
		ground_net = 0;
		for (unsigned i = 0; i < sizeof acts / sizeof *acts; ++i) {
			double v[ECON_METRICS];
			act_metrics(probe, acts[i], v);
			LayerTally sum = act_sum(probe, acts[i]);
			int first, last;
			act_range(acts[i], &first, &last);
			fprintf(out, "%-13s %-4s ", net == GROUND_BY_SEED ? "by the seed" : names[net], act_names[acts[i]]);
			for (int k = 0; k < ECON_METRICS; ++k) {
				EconBand band = econ_band(econ_plan, false, k, acts[i]);
				bool outside = v[k] < band.lo || v[k] > band.hi;
				flagged += outside && net == GROUND_BY_SEED;
				fprintf(out, " %7.1f%s", v[k], outside ? "!" : " ");
			}
			fprintf(out, "   %3.0f  %5.1f   %4.0f   %4.2f+%4.2f\n", sum.chips ? 100 * sum.fit / sum.chips : 0, md_kinds(&sum),
				100 * sum.older / (last - first + 1), sum.own[0], sum.own[1]);
		}
	}
	return flagged;
}

int economy_report_run(const char *spec) {
	char path[256] = "economy.txt";
	runs = 300;
	sscanf(spec, "%255[^:]:%d", path, &runs);
	/* (":noarc" after the runs: the acts' arcs off, every battle the area's own, to hold the arcs' drops against) */
	loot_arc = !strstr(spec, ":noarc");
	if (runs < 1) runs = 1;
	if (runs > RUNS_MAX) runs = RUNS_MAX;
	if (!emu_init(R.data, ROM_SIZE)) return 1;
	M = calloc(PLANS, sizeof *M);
	S = calloc(PLANS, sizeof *S);
	probe = calloc(1, sizeof *probe);
	FILE *out = M && S && probe ? fopen(path, "w") : NULL;
	if (!out) {
		free(M);
		free(S);
		free(probe);
		return 1;
	}
	for (int p = 0; p < PLANS; ++p) {
		measure(&M[p], plans[p], LAYERS);
		measure(&S[p], plans[p], SHORT_LAYERS);
	}
	start_folder();
	fprintf(out, "Economy report (docs/game/economy/): %d runs of the endless net's first cycle, BN6's areas, threat 0, BN6's starting\n"
		"folder (codes %c %c %c: the finds lean to them), every Mystery Data opened, %d-%d random battles a layer won at busting\n"
		"levels by an assumed mix (econ_bust_weight), %d%% of them at low HP, a battle's Mystery Data kept %d%% of the time.\n"
		"The plan in play: %s.\n", runs, run.codes[0] ? 'A' + run.codes[0] - 1 : '-', run.codes[1] ? 'A' + run.codes[1] - 1 : '-',
		run.codes[2] ? 'A' + run.codes[2] - 1 : '-', ECON_BATTLES_LEAST, ECON_BATTLES_MOST, LOW_HP_SHARE, GEM_KEPT, econ_plan->name);
	int flagged = compare_table(out, M, false) + compare_table(out, S, true);
	sources_table(out, &M[0], "before (flat)");
	sources_table(out, &M[1], "now (opening)");
	bugfrag_table(out, &M[1]);
	rarity_table(out);
	layers_table(out);
	red_table(out);
	curves_table(out);
	skill_table(out);
	flagged += dark_table(out);
	souls_table(out);
	flagged += nets_table(out);
	flagged += economy_spending(out, runs);
	/* (a dealer's list never empty: issue #929's check, its screen opened on none) */
	fprintf(out, "\nNet Dealers with nothing to sell, every layer of every plan's runs: %d (none may be)\n", dealers_empty);
	flagged += dealers_empty;
	fclose(out);
	free(M);
	free(S);
	free(probe);
	printf("economy report in %s: %d numbers of the plan in play (%s) outside their band\n", path, flagged, econ_plan->name);
	return flagged && runs >= 300 ? 1 : 0;
}

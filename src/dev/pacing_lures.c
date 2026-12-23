/* pacing_report.h: the battles OilBody, Fish, Battery and Jungle bring
 * (docs/game/navicust.md, 12; loot.h's loot_lure). */
#include "pacing_report.h"

#include "data.h"
#include "game.h"
#include "guardians.h"
#include "loot.h"
#include "net.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"

#define RUNS 12        /* runs an area's layers are rolled in */
#define ELEMS (ELEM_WOOD + 1)

/* An act's area's battles under a lure: the area's own records' and the
 * act's beats', how many hold each element, and the records' past the
 * act's band */
typedef struct { int of[2], held[2][ELEMS], over; } Lured;

/* A battle of the area's records past its act's band, as the area table
 * judges them (the beats' own limits are pacing_groups.c's to check) */
static bool past_band(const Encounter *e, int depth) {
	PacingBand band = pacing_band(depth, false, false);
	int hp = 0, hit = 0;
	for (int i = 0; i < e->nfoes; ++i) {
		int h, d;
		if (e->foes[i].kind != FOE_VIRUS || !enemy_stats(e->foes[i].id, &h, &d)) continue;
		hp += h;
		if (d > hit) hit = d;
	}
	return hp > band.hi || hit > band.cap;
}

static Lured lured(int first, int last, int biome, int lure) {
	Lured r = { { 0 }, { { 0 } }, 0 };
	loot_lure = lure;
	for (int depth = first; depth <= last; ++depth)
		for (int k = 0; k < RUNS; ++k) {
			run.seed = 0x10ABu + (uint32_t)k * 2654435761u;
			run.depth = depth;
			run.layer_seed = run_layer_seed(depth, LAYER_NORMAL);
			rng_seed(run.layer_seed);
			for (int i = 0; i < 2; ++i) {
				/* (each roll as a battle fought, for the repeat rule) */
				Encounter e = loot_random_battle(depth, biome, ENC_NORMAL, run.layer_seed, i);
				loot_battle_fought(&e);
				bool beat = e.arc_beat != 0;
				++r.of[beat];
				for (int el = ELEM_FIRE; el <= ELEM_WOOD; ++el) r.held[beat][el] += loot_holds(&e, el);
				r.over += !beat && past_band(&e, depth);
			}
		}
	loot_lure = 0;
	return r;
}

static int share(int part, int of) { return of ? part * 100 / of : 0; }

/* One area in one act, its elements' shares without the program and with
 * it; how many more battles past the band the programs bring */
static int area(FILE *out, int act, int biome, const char *name) {
	int first = act * 3 + 1, last = act == 6 ? first : first + 2, over = 0;
	Lured own = lured(first, last, biome, 0);
	fprintf(out, "  act %d %-16s", act + 1, name);
	for (int e = ELEM_FIRE; e <= ELEM_WOOD; ++e) {
		Lured with = lured(first, last, biome, e);
		fprintf(out, "  %-4s %3d > %3d, %3d > %3d", elem_name(e), share(own.held[0][e], own.of[0]), share(with.held[0][e], with.of[0]),
			share(own.held[1][e], own.of[1]), share(with.held[1][e], with.of[1]));
		over += with.over > own.over ? with.over - own.over : 0;
	}
	fprintf(out, "%s\n", over ? "  OVER" : "");
	return over;
}

int pacing_lures_report(FILE *out) {
	Run saved = run;
	uint32_t state = rng_state();
	int flagged = 0;
	fprintf(out, "\nThe elements' programs (docs/game/navicust.md, 12): of %d runs' battles in each act's area, the percentage that holds a\n"
		"virus of the element without its program > with it (OilBody Fire, Fish Aqua, Battery Elec, Jungle Wood): first the area's own\n"
		"records', then the act's beats'. OVER where the program brings battles past the band.\n", RUNS);
	for (int act = 0; act < PACING_ACTS; ++act) {
		uint8_t areas[PACING_AREA_POOL] = { act == 4 ? BIOME_UNDERNET : act == 5 ? BIOME_GRAVEYARD : BIOME_NEST };
		int na = act < 4 ? pacing_area_pool(act, areas) : 1;
		for (int i = 0; i < na; ++i) {
			flagged += area(out, act, areas[i], guardian_area_original_name(areas[i]));
			for (int k = 0; k < XAREAS_MAX; ++k) {
				const NetAreaDef *x = net_area_def(NET_AREAS + k);
				if (!x || x->held || x->like != areas[i] || x->xrom <= 0) continue;
				if (loot_layer_nets(areas[i], NET_AREAS + k) && loot_territory >= 0) flagged += area(out, act, areas[i], x->name);
				loot_layer_nets(-1, -1);
			}
		}
	}
	run = saved;
	rng_restore(state);
	return flagged;
}

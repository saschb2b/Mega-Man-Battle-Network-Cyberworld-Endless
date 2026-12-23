/* director_home.h's trip home and the ways (the home's frame:
 * director_town.c). Home after an act (docs/world/home/): the exit pad of an
 * act's last layer takes MegaMan to Lan's HP, BN6's own homepage
 * (lanhp.c), where the next act's ways are portals; the next act's first
 * layer is built for the first way as he leaves, and again for another
 * way when he takes that one, each under its warp's black
 * (director_leave.c). The older portals beside them go back
 * to the areas the run has won, a trip of one layer each, once a visit,
 * each a notch on the Net's clock; its exit leads home again. From Lan's
 * HP he jacks out to Lan's room, as BN6 does, and the PC's jack-in takes
 * him back there. */
#include "director_home.h"

#include <stdint.h>
#include <stdio.h>

#include "bn6.h"
#include "boss.h"
#include "debug.h"
#include "director.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
#include "hp_map.h"
#include "lanhp.h"
#include "legend.h"
#include "mapslot.h"
#include "meta.h"
#include "net.h"
#include "pacing.h"
#include "home_places.h"
#include "lan_house.h"
#include "town.h"

#define HOME_WAYS 3   /* run_ways's most: the act's own, the other way, the dark way or a special route's; the older portals after them */
#define ARRIVE_FACE 1   /* +x: up the boardwalk to the pink pad, the way on (issue #110) */

/* The next act's ways (run_ways), worked out from the run's seed at home
 * and again on a CONTINUE there; the one whose first layer is built; and
 * the older acts a trip back may go to (pacing_older_acts), newest first */
static RunWay ways[HOME_WAYS];
static int nways = 1, taken;
static bool sealed;
static int older[PACING_OLDER], nolder;

/* the act the ways lead to, 0-based: the next layer's */
static int next_act(void) { return (run.depth - 1) % CYCLE_LAYERS / 3; }

static void work_out_ways(void) {
	nways = run_ways(next_act(), meta_dark_way_open(), ways, &sealed);
	taken = 0;
	/* (the older Net's legend's way beside the act's own, where the act offers one: the same area, the legend in its guardian's
	 * place, chosen or passed by here and nowhere else; the last choice's forgotten, docs/game/bosses/legends.md) */
	run_legend_take(0, 0);
	int legend = legend_offered(next_act());
	if (legend && nways < HOME_WAYS) ways[nways++] = (RunWay){ ways[0].biome, legend, legend, false, true };
	nolder = pacing_older_acts(run.depth, older);
	if (!emu_debug_on()) return;
	for (int k = 0; k < nways; ++k) {
		int px, py;
		lanhp_portal_spot(k, &px, &py);
		fprintf(stderr, "home: way %d area %d guardian %d (meets %d), portal at %d,%d%s%s%s\n", k, ways[k].biome, ways[k].navi,
			ways[k].meets, px, py, "", ways[k].route ? ", the special route's" : "",
			sealed && k == nways - 1 ? ", the dark way sealed after it" : "");
	}
	for (int j = 0; j < nolder; ++j) fprintf(stderr, "home: back %d to depth %d area %d%s\n", j, older[j], biome_for_depth(older[j]),
		run.back_spent >> j & 1 ? ", taken this visit" : "");
}

unsigned home_lit_back(void) {
	unsigned back = 0;
	for (int j = 0; j < nolder; ++j) if (!(run.back_spent >> j & 1)) back |= 1u << (HOME_WAYS + j);
	return back;
}

/* (the pink pad's own warp where it is the one way; where the run forks,
 * or a way back waits, it opens the panel instead: home_fork.c) */
unsigned home_lit(void) { return nways > 1 || home_lit_back() ? 0u : 1u; }

int home_older(int k) {
	int j = k - HOME_WAYS;
	return j < 0 || j >= nolder || run.back_spent >> j & 1 ? -1 : biome_for_depth(older[j]);
}

int director_older_portal(void) {
	for (int k = 0; k < LANHP_PORTALS; ++k) if (home_older(k) >= 0) return k;
	return -1;
}

int director_route_portal(void) {
	for (int k = 0; k < nways; ++k) if (ways[k].route) return k;
	return -1;
}

int home_next_clock(void) { return run.clock < 250 ? run.clock + 1 : run.clock; }

uint32_t home_back_seed(int depth, int clock) {
	return run_layer_seed(depth, LAYER_BACK) ^ (uint32_t)clock * 0x9E3779B9u;
}

unsigned home_back_holds(int k) {
	int biome = home_older(k);
	if (biome < 0) return 0;
	int depth = older[k - HOME_WAYS];
	return layer_holds(home_back_seed(depth, home_next_clock()), depth, biome, LAYER_BACK);
}

bool home_go_back(int k) {
	if (home_older(k) < 0) return false;
	int j = k - HOME_WAYS;
	uint8_t was_spent = run.back_spent, was_clock = run.clock;
	run.back_spent |= (uint8_t)(1u << j);
	run.home_depth = (uint16_t)run.depth;
	run.depth = older[j];
	run.side_kind = LAYER_BACK;
	run.clock = (uint8_t)home_next_clock();
	if (emu_debug_on()) fprintf(stderr, "home: back to depth %d area %d, the Net's clock at %d\n", run.depth, biome_for_depth(run.depth), run.clock);
	if (!new_layer()) {
		/* (none made: the portal goes on leading home) */
		run.depth = run.home_depth;
		run.home_depth = 0;
		run.side_kind = LAYER_NORMAL;
		run.back_spent = was_spent;
		run.clock = was_clock;
		return false;
	}
	lanhp_portal(k, D.group, D.number, D.start_x, D.start_y, D.start_face);
	return true;
}

int director_home_ways(DirectorWay *out, int most) {
	int n = 0;
	for (int k = 0; k < nways && n < most; ++k, ++n) {
		out[n].biome = ways[k].biome;
		out[n].navi = ways[k].navi;
		out[n].back = false;
	}
	/* (by their portals, HOME_WAYS on: the list asked for portals 0 to
	 * nolder - 1, the ways', and left every way back out) */
	for (int k = HOME_WAYS; k < HOME_WAYS + nolder && n < most; ++k)
		if (home_older(k) >= 0) { out[n].biome = home_older(k); out[n].navi = 0; out[n++].back = true; }
	return n;
}

const RunWay *home_ways(int *n, bool *dark_sealed) {
	*n = nways;
	*dark_sealed = sealed;
	return ways;
}

/* Lan's HP installed, each open way's portal to the layer built (the
 * first way's) */
static bool hp_ready(void) {
	if (!home_hp_install(next_act())) return false;
	for (int k = 0; k < nways; ++k) lanhp_portal(k, D.group, D.number, D.start_x, D.start_y, D.start_face);
	return true;
}

bool home_take_way(int k) {
	if (k < 0 || k >= nways) return false;
	run.back_spent = 0;   /* (the next visit's older portals open again) */
	if (k == taken) return true;
	int act = next_act();
	/* (the Nest's act is past the run's order: a special route's second
	 * way changes its guardian alone) */
	if (ways[k].biome != BIOME_NEST) run.biome_order[act] = (uint8_t)ways[k].biome;
	/* (a legend's way leaves the area's own guardian his place for the next Net: the legend waits in it for this act alone) */
	run_legend_take(act, ways[k].legend ? ways[k].navi : 0);
	if (!ways[k].legend) run.boss_order[ways[k].biome] = (uint8_t)ways[k].navi;
	/* (a special route's way: its layer's words and card say so) */
	run.route_way = (uint8_t)(ways[k].route ? act + 1 : 0);
	taken = k;
	if (emu_debug_on()) fprintf(stderr, "home: way %d taken, area %d\n", k, ways[k].biome);
	if (!new_layer()) return false;
	lanhp_portal(k, D.group, D.number, D.start_x, D.start_y, D.start_face);
	return true;
}

void home_route_passed(void) {
	bool offered = false;
	for (int k = 0; k < nways; ++k) offered |= ways[k].route;
	run.route_way = (uint8_t)(offered && ways[taken].route ? next_act() + 1 : 0);
	if (offered) run.route_found = 0;
	/* (a route left unfound: said at this fork, on its faded row, and no more) */
	run.dark_taken = (uint8_t)(run.dark_taken & ~RUN_ROUTE_MISSED);
	if (offered && emu_debug_on()) fprintf(stderr, "home: the special route %s\n", run.route_way ? "taken" : "passed by");
}

bool home_due(void) {
	return boss_beaten() && guardian_leads_home();
}

/* Where BN6's jack-out from Lan's HP sets Lan down: where he jacked in,
 * his room's PC (a run begun in the net never stood there) */
static void set_down_place(void) {
	uint32_t room = LAN_HOUSE_GROUP | LAN_ROOM << 8;
	if ((emu_read32(BN6_SAVED_MAP) & 0xFFFF) == room) return;
	int x, y;
	if (!lan_house_goal(LAN_ROOM, &x, &y)) return;
	emu_write32(BN6_SAVED_X, (uint32_t)x << 16);
	emu_write32(BN6_SAVED_Y, (uint32_t)y << 16);
	emu_write32(BN6_SAVED_Z, 0);
	emu_write32(BN6_SAVED_FACING, 7);
	emu_write32(BN6_SAVED_MAP, room);
}

/* the town, Lan's house and room, and Lan's HP with its portals */
static bool home_install(bool fresh) {
	home_friends_begin(fresh);
	int x, y;
	lanhp_arrival(&x, &y);
	/* (what the askers say at this visit, before their scripts are made,
	 * and their flags as the run's job has them after) */
	home_jobs_visit();
	home_mom_visit();
	bool ok = town_plan(town_seed(run.seed)) && town_install(LANHP_GROUP, LANHP_NUMBER, x, y) &&
		home_places_install(LANHP_GROUP, LANHP_NUMBER, x, y) && hp_ready();
	if (ok) {
		home_jobs_flags();
		home_courier_visit();
		home_gate_visit();
		home_lab_visit();
		home_spar_visit();
		home_den_visit();
		home_archive_visit();
		home_other_visit();
	}
	return ok;
}

bool home_order_open(void) { return !flag_get(HOME_ORDER_FLAG) && emu_read32(BN6_ZENNY) >= ORDER_LEAST; }

void home_order_watch(void) {
	static bool counted;
	bool made = flag_get(HOME_ORDER_FLAG);
	if (made && !counted) runlog_choice(CHOICE_ORDER);
	counted = made;   /* (the flag cleared as a visit begins: the next order counted) */
}

void home_to_room(void) {
	int x, y, face;
	lan_room_start(&x, &y, &face);
	emu_warp(LAN_HOUSE_GROUP, LAN_ROOM, x, y, face);
	D.free_x = x;
	D.free_y = y;
}

/* MegaMan sent to Lan's HP at once as he comes home: a scene at the base camp was told first */
static void home_to_hp(void) {
	int x, y;
	lanhp_arrival(&x, &y);
	emu_warp(LANHP_GROUP, LANHP_NUMBER, x, y, ARRIVE_FACE);
}

bool home_run_start(bool abandoned) {
	town_after_abandon = abandoned;
	town_call = camp_story_call();
	D.home_hp_capped = false;   /* (a run begins at 100) */
	D.other_comes = false;
	work_out_ways();
	town_ways(1);   /* (the town's ports are no ways: docs/world/home/) */
	if (!home_install(true)) return false;
	shop_home_new_act();
	flag_clear(HOME_ORDER_FLAG);
	/* R jacks in at his PC; the PET's own Save stays off */
	flag_clear(BN6_FLAG_NO_JACK);
	flag_set(BN6_FLAG_NO_PET_SAVE);
	flag_set(BN6_FLAG_NAVICUST);
	if (!camp_story_start()) home_to_room();
	D.town = true;
	D.home = false;
	D.hp_said = false;
	D.portal_taken = false;
	D.town_seen = false;
	D.town_frames = 0;
	D.intro_said = false;
	D.port_told = false;
	D.errands_told = false;
	return true;
}

/* home after an act or a trip back: Lan's HP and the town installed, the
 * ways worked out, the exit's warp to Lan's HP */
static bool home_arrive(const char *beaten, bool back) {
	D.home_hp_capped = emu_read16(BN6_NAVI_BASE_MAX_HP) >= BN6_HP_MEMORY_LIMIT;
	town_call = TOWN_CALL_NONE;
	if (back) D.other_comes = false;
	work_out_ways();
	if (!home_install(true)) return false;
	if (!back) shop_home_new_act();
	flag_clear(HOME_ORDER_FLAG);   /* (a visit's order: a new visit, a new one; a CONTINUE's rebuild keeps it) */
	set_down_place();
	/* the exit's warp (BN6's link departure, as every exit pad plays it)
	 * to Lan's HP's arrival */
	int x, y;
	lanhp_arrival(&x, &y);
	mapslot_exit_to(LANHP_GROUP, LANHP_NUMBER, x, y, ARRIVE_FACE);
	D.town = true;
	D.home = true;
	D.town_seen = false;
	D.town_frames = 0;
	D.intro_said = false;
	D.errands_told = false;
	partner_home();
	if (beaten) den_pond_home();
	D.home_beaten = beaten;
	D.home_back = back;
	D.home_saved = false;
	D.home_told = 0;
	D.hp_said = true;
	D.portal_taken = false;
	return true;
}

bool home_begin(const char *beaten) { return home_arrive(beaten, false); }

bool home_return(void) { return home_arrive(NULL, true); }

bool home_rebuild(void) {
	work_out_ways();
	return home_install(false);
}

void home_resume(void) {
	/* (the shops' lists in RAM are the state's: set again to match the ROM
	 * copy's, as a layer's are after its CONTINUE) */
	home_places_shops();
	/* (the game reloads the map's people and tiles from its tables, which a
	 * state does not hold: Lan's HP, or the town where Lan stood) */
	int g = emu_read8(BN6_MAP_GROUP), n = emu_read8(BN6_MAP_NUMBER), face = emu_read8(BN6_PLAYER_FACING);
	int x = (int)emu_read32(BN6_PLAYER_X) >> 16, y = (int)emu_read32(BN6_PLAYER_Y) >> 16, z = 0;
	if (g == LANHP_GROUP && n == LANHP_NUMBER) {
		/* A save from the previous room may be over sky or in a desk. */
		if (hp_cafe_pad(x, y, false)) {
			x = HP_CAFE_STEP;
			y = HP_CAFE_RETURN_Y;
			face = 5;
		} else if (hp_den_pad(x, y, false)) {
			x = HP_DEN_X;
			y = HP_DEN_STEP;
			face = 7;
		} else if (!hp_standable(x, y, !flag_get(LANHP_COURIER_GONE_FLAG))) {
			lanhp_arrival(&x, &y);
			/* CONTINUE skips the jack-in's walk off the blue trigger. */
			x += 20;
			face = ARRIVE_FACE;
		}
		z = hp_height(x, y);
	}
	/* The room's slot can move with the waiting layer. Rebuild the
	 * washroom before CONTINUE asks BN6 to load its map. */
	bool wash = lanhp_wash_save(n);
	if (g == LANHP_GROUP && (wash || n == 3 || n == 6)) {
		n = lanhp_cafe_number();
		if (n < 0) {
			/* A checkpoint from the cafe stays playable without it. */
			n = LANHP_NUMBER;
			/* Changing maps makes BN6 walk off the pad itself. */
			lanhp_arrival(&x, &y);
			face = ARRIVE_FACE;
		} else if (wash && hp_map_cafe(true)) {
			n = lanhp_wash_number();
			if (!cafe_wash_floor(x >> 3, y >> 3)) { x = WASH_START_X; y = WASH_START_Y; face = 7; }
		} else if (wash || !friends_safe(x, y)) { x = CAFE_STEP; y = CAFE_EXIT_Y; face = 1; }
	} else if (g == LANHP_GROUP && n != LANHP_NUMBER && lanhp_den_number() >= 0) {
		n = lanhp_den_number();
		/* A checkpoint from the original full meadow may be inside
		 * the tree line of a young garden. Keep the player on grass. */
		if (!den_floor(x >> 3, y >> 3) || hp_den_pad(x, y, true)) {
			x = DEN_STEP_X;
			y = DEN_EXIT_Y;
			face = 1;
		}
		z = 0;
	}
	emu_warp_at(g, n, x, y, z, face);
	/* (R jacks out there, or in, which the run's lock had stopped) */
	flag_clear(BN6_FLAG_NO_JACK);
	D.town = true;
	D.home = true;
	D.town_seen = false;
	D.town_frames = 0;
	D.intro_said = true;
	D.home_saved = true;
	D.home_told = 0;
	D.hp_said = true;
	D.portal_taken = false;
}

void director_dev_hush_home(void) { D.intro_said = D.hp_said = true; }

bool director_dev_go_home(void) {
	/* (as an act's last exit sends the run home: the next layer made, Lan's HP set up, the warp out; a test's step) */
	if (!director_on_map() || D.town) return false;
	home_jobs_layer_left();
	if (run.home_depth) run.depth = run.home_depth - 1;
	run.home_depth = 0;
	run.depth++;
	run.side_kind = LAYER_NORMAL;
	if (!new_layer()) return false;
	director_dev_home();
	return true;
}

void director_dev_home(void) {
	if (home_begin(NULL)) home_to_hp();
}

/* director_home.h's home frame (the trip home and the ways:
 * director_home.c). Lan's HP after each act and at every jack-in, and the
 * town at a run's start and whenever Lan jacks out (docs/world/home/): Lan's
 * and MegaMan's words, the act's card held over Lan's HP, the run saved
 * there, MegaMan at each portal, the portal taken, and the next layer's
 * arrival. */
#include "director_home.h"

#include <stdio.h>
#include <stdlib.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "cafe_wash.h"
#include "cinema.h"
#include "director_keys.h"
#include "director_layer.h"
#include "director_save.h"
#include "director_state.h"
#include "director_way.h"
#include "emu.h"
#include "flags.h"
#include "home_words.h"
#include "home_places.h"
#include "lesson_words.h"
#include "lanhp.h"
#include "mapslot.h"
#include "save.h"
#include "talk.h"
#include "town.h"

static bool map_is(int group, int number) { return emu_read8(BN6_MAP_GROUP) == group && emu_read8(BN6_MAP_NUMBER) == number; }

bool home_in_washroom(void) { return D.town && map_is(LANHP_GROUP, lanhp_wash_number()); }

bool home_in_cafe(void) { return home_in_washroom() || (D.town && map_is(LANHP_GROUP, lanhp_cafe_number())); }

bool home_in_den(void) { return D.town && map_is(LANHP_GROUP, lanhp_den_number()); }

bool home_in_hp(void) { return D.town && map_is(LANHP_GROUP, LANHP_NUMBER); }

/* the map Lan or MegaMan stands on as home_places sees it */
static int place_here(void) { return home_places_at(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER)); }

const char *home_place_name(void) {
	if (home_in_washroom()) return "Washroom";
	if (home_in_cafe()) return "NetCafe";
	if (home_in_den()) return "Virus Den";
	if (home_in_hp()) return "Lan's HP";
	const char *name = home_places_name(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER));
	if (name) return name;
	return town_info()->name ? town_info()->name : "Town";
}

bool home_map(int group, int number) {
	return (group == town_info()->group && number == town_info()->number) || home_places_at(group, number) != HOME_PLACE_NONE ||
		(group == LANHP_GROUP && (number == LANHP_NUMBER || number == lanhp_den_number() || number == lanhp_cafe_number() || number == lanhp_wash_number()));
}

bool home_indoors(void) { return D.town && place_here() != HOME_PLACE_NONE; }

const char *home_check(void) {
	return D.town ? home_mom_reads(home_places_check(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER), bn6_player_x(), bn6_player_y(),
		emu_read8(BN6_PLAYER_FACING) & 7, house_tv_playing())) : NULL;
}

bool home_counter(uint32_t *archive, int *script) {
	return D.town && home_places_counter(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER), bn6_player_x(), bn6_player_y(),
		emu_read8(BN6_PLAYER_FACING) & 7, archive, script);
}

/* In Lan's HP: its open portals on, every frame (BN6's own homepage sets
 * the warp-off flags of the links its story has not opened, after the
 * game enters it), and R asks BN6's "jack out?" (the run's lock had
 * stopped it) */
void home_entered(void) {
	if (!home_in_hp()) return;
	lanhp_lit(home_lit());
	if (on_map()) lanhp_link_frame();
	flag_clear(BN6_FLAG_NO_JACK);
}

#define ASTER_NEAR 80        /* L names AsterLand's door from farther than this (world units, x and y summed) */

static const char *hp_way(int *far) {
	int x, y, px = bn6_player_x(), py = bn6_player_y(), f;
	lanhp_portal_spot(0, &x, &y);
	const char *way = way_to(x, y, far);
	if (hp_turn(px, py, &x, &y)) way = way_to(x, y, &f);
	return way;
}

const char *home_way(int *far) {
	int x, y;
	if (home_in_washroom()) return way_to(WASH_START_X, WASH_EXIT_Y, far);
	if (home_in_cafe()) return way_to(CAFE_EXIT_X, CAFE_EXIT_Y, far);
	if (home_in_den()) return way_to(DEN_EXIT_X, DEN_EXIT_Y, far);
	if (home_in_hp()) return hp_way(far);
	if (home_places_way(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER), &x, &y)) return way_to(x, y, far);
	return town_way(far);
}

const char *home_status(void) {
	int far, at = place_here();
	const char *way = home_way(&far);
	if (home_in_hp()) {
		const char *words = home_hp_status(way, run.clock);
		D.port_told = true;
		return home_jobs_status(words);
	}
	int dx, dy;
	if (at == HOME_PLACE_HOUSE && home_places_door(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER), &dx, &dy))
		return home_jobs_status(home_door_words(port_words(PORT_HOUSE, way), lies_at(dx, dy)));
	if (at == HOME_PLACE_ROOM || at == HOME_PLACE_HOUSE) return home_jobs_status(port_words(at == HOME_PLACE_ROOM ? PORT_ROOM : PORT_HOUSE, way));
	const char *words = port_words(at == HOME_PLACE_NONE ? PORT_HOME : PORT_OUT, way);
	if (at == HOME_PLACE_ASTER) words = home_aster_words(words);
	/* (in the town, once a visit: the requests posted, AsterLand's order) */
	if (at == HOME_PLACE_NONE && !D.errands_told) {
		D.errands_told = true;
		/* (AsterLand's door unnamed where Lan stands at it: a playtester
		 * heard which way it was, just out of it, session 73) */
		int ax, ay;
		bool aster = home_places_aster_front(&ax, &ay) && abs(ax - bn6_player_x()) + abs(ay - bn6_player_y()) > ASTER_NEAR;
		words = home_errands_words(words, run.job.kind == JOB_NONE && !run_short_nest(run.depth), home_order_open(), aster ? lies_at(ax, ay) : NULL);
	}
	return home_jobs_status(words);
}

/* home: Lan held while the act's card shows, A ending it early, as on a
 * layer, and while the other MegaMan comes in behind him */
static void home_hold(void) {
	bool hold = D.home && D.town_seen && (cinema_busy() || home_other_lands());
	if (hold && cinema_input_mode() == CINEMA_FREE) cinema_input(CINEMA_HOLD);
	else if (!hold && D.arrival_hold && cinema_input_mode() == CINEMA_HOLD) cinema_input(CINEMA_FREE);
	D.arrival_hold = hold;
}

/* MegaMan coming home: the act done, and how many ways are open; or a trip back */
static const char *arrival_words(void) {
	if (D.home_back) return home_back_words(run.clock);
	int open = 1;
	bool sealed = false;
	const RunWay *w = home_ways(&open, &sealed);
	bool route = false;
	for (int k = 0; k < open; ++k) route |= w[k].route;
	return home_words(D.home_beaten, open, sealed, route);
}

/* the map settled: Lan or MegaMan out, the warp done, the card gone */
static bool settled(void) {
	return D.town_seen && on_map() && emu_read8(BN6_WARP_PENDING) == 0 && D.town_frames > 40 && !cinema_busy();
}

static void hp_greeting(void) {
	if (D.home ? D.intro_said : D.hp_said) return;
	bool introduce = !D.home && !save_slot_weekly() && !(profile.heard & HEARD_ARCHIVE);
	bool teach = !D.home && !profile.hp_taught;
	if (introduce) {
		if (!home_archive_greet(profile.hp_taught)) return;
	} else if (D.other_comes) {
		if (!home_other_greets()) return;
	} else if (!talk_start(D.home ? arrival_words() : home_hp_words(profile.hp_taught), FACE_MEGAMAN)) return;
	if (D.home) D.intro_said = true;
	else D.hp_said = true;
	if (D.home && !D.home_back) home_words_said();
	if (introduce) profile.heard |= HEARD_ARCHIVE;
	if (teach) profile.hp_taught = 1;
	if (introduce || teach) profile_save();
}

/* Their words (in the town at the run's start, Dad's call the first time;
 * in Lan's HP the act just done, or what it is the run's first time
 * there), once a place */
static void home_talk(void) {
	if (!settled()) return;
	home_snow_talk();
	if (home_in_hp()) { hp_greeting(); return; }
	if (D.home || D.intro_said || !talk_script(town_info()->talk_archive, town_info()->intro)) return;
	D.intro_said = true;
	if (!profile.seen_intro) { profile.seen_intro = true; profile_save(); }
	camp_story_called(town_call);
	/* (Dad's word on the CybeastButton, all of it once: town_intro) */
	if (run_beast_start() && !(profile.beast & BEAST_TAUGHT)) { profile.beast |= BEAST_TAUGHT; profile_save(); }
}

/* Lan's HP's pink pad (docs/game/ways-on.md): where it is the one way it
 * warps as BN6's does, and A facing it has MegaMan read it; where the run
 * forks, or a way back waits, it opens the ROUTE panel, once each time he
 * steps on it, and the row taken is the way on or the trip back
 * (home_fork.c). No link square takes him anywhere. */
bool home_hp_check(void) {
	if (!home_in_hp() || home_forks()) return false;
	int n = 1;
	bool sealed = false;
	const RunWay *w = home_ways(&n, &sealed);
	if (lanhp_portal_ahead(bn6_player_x(), bn6_player_y(), emu_read8(BN6_PLAYER_FACING) & 7) != 0) return false;
	return talk_start(home_port_words(w[0].biome, w[0].meets, false, false, w[0].route, fork_holds_in(run.depth, LAYER_NORMAL, w[0].biome)),
		FACE_MEGAMAN);
}

static void link_portal(void) {
	if (!home_in_hp()) return;
	bool idle = !talk_busy() && !emu_read8(BN6_CHATBOX);
	/* (the pink pad, portal 0, is BN6's own warp; on its art in front of
	 * BN6's trigger, the same warp: lanhp_pad_take) */
	int x = bn6_player_x(), y = bn6_player_y(), k = lanhp_portal_near(x, y, 0);
	if (home_forks() && !D.portal_taken) {
		int f = home_fork_frame(k == 0, idle && settled() && !emu_read8(BN6_WARP_PENDING));
		if (f == HOME_FORK_TOOK) { D.portal_taken = true; lock_run(); }
		return;
	}
	if (k == 0 && idle && settled()) lanhp_pad_take(x, y);
}

/* MegaMan on the pink pad where it is the one way: the layer built at the
 * act's exit is its, and the run is locked again */
static void portal_taken(void) {
	if (!home_in_hp() || D.portal_taken || emu_read8(BN6_WARP_PENDING) != 1) return;
	int k = lanhp_portal_of(emu_read8(BN6_WARP_INDEX));
	if (k < 0) return;
	D.portal_taken = true;
	home_take_way(k);
	lock_run();
}

/* At home: nothing to watch but the portals and the jack-out, whose
 * arrival on the layer's map starts the act as a layer's warp does. */
/* The day goes on as the run does: morning as it begins, afternoon after
 * act 1, evening after act 2, night before the Nest (the short net's 3
 * acts; the endless net's 6 two acts an hour, and a new morning as its
 * next cycle begins) */
int home_hour(void) {
	int acts = (run.depth - 1) % CYCLE_LAYERS / 3, last = run.mode == RUN_SHORT ? 3 : 6;
	return acts >= last ? 3 : acts * 3 / last;
}

/* the town's tint as Lan stands on its map, BN6's own indoors lit as ever
 * (but his house on the story's first morning, camp.h): through a door's
 * fade too, where the game is off the map (a flash of daylight as Lan
 * stepped into AsterLand, issue #92), but not over the PET's menu */
static void town_tint(void) {
	bool world = main_mode() == BN6_MODE_GAME && emu_read8(BN6_GAMESTATE) != BN6_SUB_PET;
	bool town = world && map_is(town_info()->group, town_info()->number), house = world && (place_here() == HOME_PLACE_ROOM || place_here() == HOME_PLACE_HOUSE);
	int dawn = camp_morning();
	D.tint = dawn ? (town || house ? dawn : 0) : town ? home_hour() : 0;
	D.tint_box = emu_read8(BN6_CHATBOX) != 0;
}

/* Lan free in the real world has MegaMan in his PET: nothing in a run takes
 * him out of it but a jack-in, which BN6's own jack-out undoes. BN6 asks its
 * flag at a jack-in and answers "MegaMan isn't in the PET..." where it is
 * clear, and a new run has stood so (issue #682; an unexplained visit to the
 * Net Square too, docs/online/shown.md): how is not known, so the flag is
 * held to what is true wherever Lan stands free, never while a chat, a warp
 * or BN6's jack-in has him. */
static void megaman_in_pet(void) {
	if (!on_map() || home_in_hp() || home_in_den() || !home_map(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER))) return;
	if (emu_read8(BN6_WARP_PENDING) || emu_read8(BN6_CHATBOX) || !flag_get(BN6_FLAG_PLAYER_CAN_MOVE)) return;
	if (flag_get(BN6_FLAG_NAVI_IN_PET)) return;
	flag_set(BN6_FLAG_NAVI_IN_PET);
	fprintf(stderr, "home: MegaMan was not in the PET with Lan free in the real world; put back (issue #682)\n");
}

/* Home after an act, its words said and the run saved there: what Dad's
 * base camp sees of it (camp_story.c), before the player is free to go on */
static bool camp_tonight(void) {
	return home_in_hp() && D.home && D.home_saved && !D.home_back && settled() && talk_due_now() && camp_story_home();
}

void home_update(void) {
	static bool was_hp;
	home_snow_update();
	map_label();
	home_friends_frame();
	if (home_in_den() || home_in_cafe()) {
		/* The Den borrows a homepage that rolls battles as MegaMan walks.
		 * EnterMap clears this flag again on the way out. */
		flag_set(BN6_FLAG_NO_ENCOUNTERS);
		if (on_map() && !emu_read8(BN6_WARP_PENDING)) { D.town_seen = true; ++D.town_frames; }
		talk_update();
		home_saves();
		return;
	}
	arrow_update();
	/* (and the way-on arrow after pushing a while where the pad goes
	 * nowhere, as on a layer: at the HP's corridor lip, session 69) */
	if (on_map()) { unwedge(); push_arrow(); }
	bool hp = home_in_hp();
	if (hp != was_hp) { D.town_frames = 0; D.home_told = 0; }
	if (hp) home_entered();
	megaman_in_pet();
	/* (a Bring request's Pack chips refreshed before the courier's archive,
	 * and after BN6's Chip Trader's screen chose a chip) */
	home_jobs_bring();
	home_courier_frame();
	home_gate_frame();
	home_lab_frame();
	home_spar_frame();
	home_archive_frame();
	home_order_watch();
	if (on_map()) looks_due_frame();
	home_places_frame(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER));
	home_mom_frame();
	town_tint();
	was_hp = hp;
	if (on_map() && home_map(emu_read8(BN6_MAP_GROUP), emu_read8(BN6_MAP_NUMBER))) { D.town_seen = true; ++D.town_frames; }
	talk_update();
	home_other_frame();
	home_hold();
	home_talk();
	home_saves();
	if (camp_tonight() || home_bed_frame()) return;
	home_calls_frame();
	link_portal();
	portal_taken();
	leave_home_frame();
	bool arrived = D.town_seen && on_map() && emu_read8(BN6_WARP_PENDING) == 0 &&
		emu_read8(BN6_MAP_GROUP) == D.group && emu_read8(BN6_MAP_NUMBER) == D.number;
	if (!arrived) return;
	/* (the act's fork passed: a special route it offered spent, taken or
	 * not; not by a trip back) */
	if (run.side_kind == LAYER_NORMAL) home_route_passed();
	D.town = false;
	D.home = false;
	D.portal_taken = false;
	D.frame = 0;
	D.checkpoint = true;
	lock_run();
	mapslot_music_forget_town();
}

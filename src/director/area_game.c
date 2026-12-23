/* The layer's game in the director's hands (area_game.h): which of them it
 * is, and what they share. */
#include "area_game.h"

#include "area_game_words.h"
#include "area_parts.h"
#include "bn6.h"
#include "cinema.h"
#include "cross_tricks.h"
#include "director.h"
#include "director_hold.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "firestorm.h"
#include "kitchen.h"
#include "lookouts.h"
#include "map_bodies.h"
#include "net.h"

#define GRACE 120   /* frames nothing of a game's is on MegaMan as he comes onto the map, from a battle or a CONTINUE, wherever he stands */

static const char *fight;   /* the battle the game has started, as the run log names it */
static int grace;

bool area_game_install(int group, int number) {
	/* (a cube is a wall: nothing meets it) */
	bool met = layer.game.kind == GAME_LOOKOUTS || layer.game.kind == GAME_KITCHEN;
	map_bodies_near_only(met ? group : -1, number);
	return lookouts_install(group, number) && kitchen_install(group, number) && firestorm_install(group, number);
}

void area_game_begin(void) {
	fight = NULL;
	grace = GRACE;
	lookouts_begin();
	kitchen_begin();
	area_storm_begin();
}

const char *area_game_arrival(bool act) { return layer.game.kind == GAME_LOOKOUTS ? lookout_arrival(act, cross_trick(GAME_LOOKOUTS)) : NULL; }

bool area_free(void) { return !grace && hold_save_ok() && cinema_input_mode() == CINEMA_FREE && !director_pick_shown(); }

void area_battle(const Encounter *e, const char *name) {
	fight = name;
	set_encounter(e, true);
}

void area_game_update(void) {
	if (D.warping || D.in_battle || emu_battle_forcing()) return;
	if (grace > 0) --grace;
	if (layer.game.kind == GAME_LOOKOUTS) area_lookouts_update();
	if (layer.game.kind == GAME_KITCHEN) kitchen_update();
	if (layer.game.kind == GAME_FIRESTORM) area_storm_update();
}

void area_game_battle_over(void) {
	fight = NULL;
	grace = GRACE;
}

const char *area_game_battle(void) { return fight; }

int area_game_talk(int i, int *x, int *y) { return layer.game.kind == GAME_KITCHEN ? kitchen_talk(i, x, y) : 0; }

bool area_game_scene(void) { return layer.game.kind == GAME_KITCHEN && emu_read32(BN6_CUTSCENE_POS) != 0; }

int area_game_asks(void) { return layer.game.kind == GAME_KITCHEN ? kitchen_asks() : -1; }

void area_game_describe(FILE *f) {
	const char *cross = cross_trick(layer.game.kind);
	fprintf(f, "areagame %s\ntrick %s\n", layer_game_name(layer.game.kind), cross ? cross : "none");
	if (layer.game.kind == GAME_LOOKOUTS) lookouts_describe(f);
	if (layer.game.kind == GAME_KITCHEN) kitchen_describe(f);
	if (layer.game.kind == GAME_FIRESTORM) firestorm_describe(f);
}

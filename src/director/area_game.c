/* The layer's game in the director's hands (area_game.h): which of them it
 * is, and what they share. */
#include "area_game.h"

#include "area_game_words.h"
#include "area_parts.h"
#include "blackout.h"
#include "bn6.h"
#include "bn6_fields.h"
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
#include "spirits.h"
#include "train.h"

#define GRACE 120   /* frames nothing of a game's is on MegaMan as he comes onto the map, from a battle or a CONTINUE, wherever he stands */

static const char *fight;   /* the battle the game has started, as the run log names it */
static int grace;
static bool reads;          /* MegaMan stands, the map open before him */

bool area_game_install(int group, int number, int backdrop) {
	/* (a cube is a wall: nothing meets it) */
	bool met = layer.game.kind == GAME_LOOKOUTS || layer.game.kind == GAME_KITCHEN;
	map_bodies_near_only(met ? group : -1, number);
	bool ok = lookouts_install(group, number) && kitchen_install(group, number) && firestorm_install(group, number) && blackout_install(group, number) && spirits_install(group, number);
	/* (last: the way on that a layer can do without) */
	if (ok) train_install(group, number, backdrop);
	return ok;
}

void area_game_begin(void) {
	fight = NULL;
	grace = GRACE;
	lookouts_begin();
	kitchen_begin();
	area_storm_begin();
	blackout_begin();
	area_dark_begin();
	area_spirits_begin();
}

const char *area_game_arrival(bool act) {
	if (layer.game.kind == GAME_LOOKOUTS) return lookout_arrival(act, cross_trick(GAME_LOOKOUTS));
	return layer.game.kind == GAME_BLACKOUT ? patrol_arrival() : NULL;
}

static void see_reading(void) {
	static int x, y;
	reads = D.map_shown && bn6_player_x() == x && bn6_player_y() == y;
	x = bn6_player_x();
	y = bn6_player_y();
}

bool area_free(void) { return !grace && !reads && hold_save_ok() && cinema_input_mode() == CINEMA_FREE && !director_pick_shown(); }

void area_battle(const Encounter *e, const char *name) {
	fight = name;
	set_encounter(e, true);
}

void area_game_update(void) {
	if (D.warping || D.in_battle || emu_battle_forcing()) return;
	if (grace > 0) --grace;
	see_reading();
	if (layer.game.kind == GAME_LOOKOUTS) area_lookouts_update();
	if (layer.game.kind == GAME_KITCHEN) kitchen_update();
	if (layer.game.kind == GAME_FIRESTORM) area_storm_update();
	if (layer.game.kind == GAME_BLACKOUT) area_blackout_update();
	if (layer.game.kind == GAME_SPIRITS) area_spirits_update();
}

void area_game_battle_over(void) {
	fight = NULL;
	grace = GRACE;
}

const char *area_game_battle(void) { return fight; }

int area_game_talk(int i, int *x, int *y) { return layer.game.kind == GAME_KITCHEN ? kitchen_talk(i, x, y) : 0; }

int area_game_ahead(void) { return layer.game.kind == GAME_SPIRITS ? spirits_ahead() : 0; }

bool area_game_scene(void) {
	return (layer.game.kind == GAME_KITCHEN || layer.game.kind == GAME_SPIRITS) && emu_read32(BN6_CUTSCENE_POS) != 0;
}

int area_game_asks(void) { return layer.game.kind == GAME_KITCHEN ? kitchen_asks() : -1; }

void area_game_describe(FILE *f) {
	const char *cross = cross_trick(layer.game.kind);
	fprintf(f, "areagame %s\ntrick %s\n", layer_game_name(layer.game.kind), cross ? cross : "none");
	if (layer.game.kind == GAME_LOOKOUTS) lookouts_describe(f);
	if (layer.game.kind == GAME_KITCHEN) kitchen_describe(f);
	if (layer.game.kind == GAME_FIRESTORM) firestorm_describe(f);
	if (layer.game.kind == GAME_BLACKOUT) blackout_describe(f);
	if (layer.game.kind == GAME_SPIRITS) area_spirits_describe(f);
	train_describe(f);
}

void director_area_picture(uint8_t *hud) {
	if (layer.game.kind == GAME_FIRESTORM) area_embers_draw(hud);
	if (layer.game.kind == GAME_BLACKOUT) area_dark_draw(hud);
}

int area_game_sight(void) { return blackout_dark() ? blackout_reach() : 0; }

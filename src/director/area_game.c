/* The layer's game in the director's hands (area_game.h). */
#include "area_game.h"

#include "area_game_words.h"
#include "bn6.h"
#include "bn6_panels.h"
#include "bn6_pet.h"
#include "cinema.h"
#include "director.h"
#include "director_hold.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "flags.h"
#include "kitchen.h"
#include "liberation_field.h"
#include "lookouts.h"
#include "map_bodies.h"
#include "net.h"
#include "talk.h"

#define GRACE 120   /* frames nobody notices MegaMan as he comes onto the map, from a battle or a CONTINUE, wherever he stands */

static const char *fight;   /* the battle the game has started, as the run log names it */
static int grace;

bool area_game_install(int group, int number) {
	map_bodies_near_only(layer.game.n ? group : -1, number);
	return lookouts_install(group, number) && kitchen_install(group, number);
}

void area_game_begin(void) {
	fight = NULL;
	grace = GRACE;
	lookouts_begin();
	kitchen_begin();
}

const char *area_game_arrival(bool act) { return layer.game.kind == GAME_LOOKOUTS ? lookout_arrival(act) : NULL; }

/* The layer's own next battle, begun by a lookout: on even ground where he
 * saw MegaMan first, with a column of theirs where MegaMan got to him
 * unseen (BN5's fields, liberation_field.h) */
static void lookout_fight(bool jumped) {
	Encounter e = D.rolled[emu_encounter_slot()];
	if (jumped) lib_field_apply(&e, BN6_SIDES_WIDE);
	fight = jumped ? "ambush" : "lookout";
	lookouts_over();
	set_encounter(&e, true);
}

static bool sneaking(void) { return emu_read32(emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_STEPS) + BN6_STEPS_SNEAK) != 0; }

/* Whether MegaMan can walk off: nobody sees him while a box, a choice, a
 * lane or a scene holds him in a line */
static bool may_walk(void) { return hold_save_ok() && cinema_input_mode() == CINEMA_FREE && !director_pick_shown(); }

static void lookouts_update(void) {
	bool touched;
	if (grace > 0) --grace;
	if (grace || sneaking() || !may_walk()) lookouts_blind();
	if (!lookouts_call(&touched) || !hold_save_ok()) return;
	/* (the first on a layer has something to say; after him the mark over
	 * a lookout says it) */
	if (!touched && !flag_get(LOOKOUT_SHOUT_FLAG) && talk_start(lookout_shout(run.layer_seed), FACE_HEEL)) {
		flag_set(LOOKOUT_SHOUT_FLAG);
		return;
	}
	lookout_fight(touched);
}

void area_game_update(void) {
	if (D.warping || D.in_battle || emu_battle_forcing()) return;
	if (layer.game.kind == GAME_LOOKOUTS) lookouts_update();
	if (layer.game.kind == GAME_KITCHEN) kitchen_update();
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
	fprintf(f, "areagame %s\n", layer_game_name(layer.game.kind));
	if (layer.game.kind == GAME_LOOKOUTS) lookouts_describe(f);
	if (layer.game.kind == GAME_KITCHEN) kitchen_describe(f);
}

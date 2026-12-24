/* The haunted net in the director's hands (area_parts.h, spirits.h): its
 * song is the layer's for as long as they hover there, so the PET's own
 * may take its place too (run_music.h). MegaMan has a word on them as he
 * first comes near: the red floor and the song are what he arrives to. */
#include "area_game_words.h"
#include "area_parts.h"
#include "bn6.h"
#include "bn6_field_games.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "net.h"
#include "song_table.h"
#include "spirits.h"
#include "talk.h"

static int own;   /* the layer's song without them */

void area_spirits_begin(void) {
	own = D.song;
	spirits_begin();
}

void area_spirits_update(void) {
	bool free = area_free();
	spirits_update(free);
	D.song = spirits_out() ? BN6_SPIRITS_SONG : own;
	if (!free || !spirits_met()) return;
	/* (an act's second layer has something to say of the strong alone) */
	bool strong = false;
	for (int i = 0; i < layer.game.n; ++i) strong |= layer.game.spot[i].what > 1;
	if ((layer.game.level && !strong) || talk_start(spirits_near_words(run.layer_seed, strong), FACE_MEGAMAN)) flag_set(SPIRITS_SAID_FLAG);
}

void area_spirits_describe(FILE *f) {
	spirits_describe(f);
	bool plays = emu_read32(BN6_MUSIC_PLAYER) == emu_read32(song_entry_bus(BN6_SPIRITS_SONG));
	fprintf(f, "hauntsong %s\nencounters %s\n", plays ? "on" : "off", flag_get(BN6_FLAG_NO_ENCOUNTERS) ? "off" : "on");
}

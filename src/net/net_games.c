/* Which layers play their area's game (net_games.h), and its pieces' own
 * numbers. */
#include "net_games.h"

#include "game.h"
#include "net.h"
#include "net_lookouts.h"
#include "run.h"
#include "save.h"

int layer_game_forced;

const char *layer_game_name(int game) {
	static const char *const names[GAME_KINDS] = { "none", "lookouts" };
	return game >= 0 && game < GAME_KINDS ? names[game] : "?";
}

/* The game BN6 plays in an area's maps, where the engine has it. */
static int area_game(int biome) {
	return biome == BIOME_UNDERNET ? GAME_LOOKOUTS : GAME_NONE;
}

/* (none on the week's dive, whose battles a crew shares through BN6's
 * random roll: docs/online/shared-dive.md) */
int layer_game(int depth, int biome, int kind) {
	if (layer_game_forced < 0 || !run_extra(EXTRA_GAMES) || save_slot_weekly()) return GAME_NONE;
	if (kind == LAYER_SECRET || kind == LAYER_GLITCH || kind == LAYER_CROSSTALK) return GAME_NONE;
	if (kind == LAYER_NORMAL && is_boss_depth(depth)) return GAME_NONE;
	if (layer_game_forced > 0) return layer_game_forced;
	return area_game(biome);
}

/* How far the game goes on this layer: gentle on an act's first layer, in
 * full on its second, on a risked one in its place and on a trip back. */
static int game_level(int depth, int kind) {
	return kind != LAYER_NORMAL || layer_in_act(depth) > 0;
}

void ng_place_game(uint32_t seed, int depth, int biome, int kind) {
	layer.game.kind = GAME_NONE;
	layer.game.n = 0;
	int game = layer.dark ? GAME_NONE : layer_game(depth, biome, kind);
	if (!game) return;
	uint32_t before = rng_state();
	rng_seed(seed ^ 0x6A3E5C1Du);
	if (game == GAME_LOOKOUTS) ng_place_lookouts(4 + game_level(depth, kind));
	if (layer.game.n) layer.game.kind = game;
	rng_restore(before);
}

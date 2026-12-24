/* Which layers play their area's game (net_games.h), and its pieces' own
 * numbers. */
#include "net_games.h"

#include "game.h"
#include "net.h"
#include "net_blackout.h"
#include "net_firestorm.h"
#include "net_gen.h"
#include "net_kitchen.h"
#include "net_lookouts.h"
#include "net_shapes.h"
#include "net_spirits.h"
#include "run.h"
#include "save.h"

int layer_game_forced;

const char *layer_game_name(int game) {
	static const char *const names[GAME_KINDS] = { "none", "lookouts", "kitchen", "firestorm", "blackout", "spirits" };
	return game >= 0 && game < GAME_KINDS ? names[game] : "?";
}

/* The game BN6 plays in an area's maps, where the engine has it: Green
 * Area's in Green Town's homepage too. */
static int area_game(int biome) {
	switch (biome) {
	case BIOME_UNDERNET: return GAME_LOOKOUTS;
	case BIOME_GREEN: case BIOME_GREEN_HP: return GAME_KITCHEN;
	case BIOME_ROBOT_COMP: return GAME_FIRESTORM;
	case BIOME_SKY: return GAME_BLACKOUT;
	default: return GAME_NONE;
	}
}

/* Whether a Nest lies under the act: what came up with its Cybeast hovers
 * there */
static bool above_nest(int depth) { return biome_for_depth(depth - layer_in_act(depth) + 3) == BIOME_NEST; }

/* Whether the run leaves the game its place: the vegetables stand in for a
 * patch, not where the Heals helper gives one as often as asked, nor under
 * a request's vow to take none. */
static bool held_back(int game, int depth) {
	return game == GAME_KITCHEN && ((run.helpers & HELP_HEALS) || jobs_vow_holds(&run.job, depth));
}

/* (none on the week's dive, whose battles a crew shares through BN6's
 * random roll: docs/online/shared-dive.md) */
int layer_game(int depth, int biome, int kind) {
	if (layer_game_forced < 0 || !run_extra(EXTRA_GAMES) || save_slot_weekly()) return GAME_NONE;
	if (kind == LAYER_SECRET || kind == LAYER_GLITCH || kind == LAYER_CROSSTALK) return GAME_NONE;
	if (kind == LAYER_NORMAL && is_boss_depth(depth)) return GAME_NONE;
	int game = layer_game_forced > 0 ? layer_game_forced : area_game(biome);
	if (!game && above_nest(depth)) game = GAME_SPIRITS;   /* (an area's own comes first) */
	if (game == GAME_FIRESTORM && biome != BIOME_ROBOT_COMP) return GAME_NONE;   /* (forced: BN6's tables hold the first three maps of a group) */
	return held_back(game, depth) ? GAME_NONE : game;
}

int layer_game_level(int depth, int kind) { return kind != LAYER_NORMAL || layer_in_act(depth) > 0; }

void ng_place_game(uint32_t seed, int depth, int biome, int kind) {
	layer.game.kind = GAME_NONE;
	layer.game.n = 0;
	layer.game.level = layer_game_level(depth, kind);
	int game = layer.dark ? GAME_NONE : layer_game(depth, biome, kind);
	if (!game) return;
	uint32_t before = rng_state();
	rng_seed(seed ^ 0x6A3E5C1Du);
	if (game == GAME_LOOKOUTS) ng_place_lookouts(4 + layer.game.level);
	if (game == GAME_KITCHEN) ng_place_kitchen();
	if (game == GAME_FIRESTORM) ng_place_firestorm(layer.game.level ? 3 : 1);
	if (game == GAME_BLACKOUT) ng_place_blackout(3 + layer.game.level, layer.game.level > 0);
	if (game == GAME_SPIRITS) ng_place_spirits(layer.game.level > 0);
	if (layer.game.n) layer.game.kind = game;
	rng_restore(before);
}

/* A piece with the floor round it, for a walk past, and the line a lookout
 * keeps, where he turns to may lose its floor, or a round's panels, or those
 * the spirits are struck from */
void layer_keep_game(uint8_t keep[MAP_H][MAP_W]) {
	const SoulStrike *way;
	for (int i = layer_soul_way(&way); i-- > 0;) keep[way[i].y][way[i].x] = 1;
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		uint8_t at[ROUND_PANELS][2];
		int n = layer.game.kind == GAME_BLACKOUT && p->what == SKY_ROUND ? layer_round_panels(p, at) : 0;
		for (int k = 0; k < n; ++k) keep[at[k][1]][at[k][0]] = 1;
		for (int y = p->y - 1; y <= p->y + 1; ++y)
			for (int x = p->x - 1; x <= p->x + 1; ++x) keep[y][x] = 1;
		for (int k = 1; layer.game.kind == GAME_LOOKOUTS && k <= p->reach[p->dir]; ++k) keep[p->y + dir_dy[p->dir] * k][p->x + dir_dx[p->dir] * k] = 1;
	}
}

void layer_settle_game(void) {
	for (int i = 0; layer.game.kind == GAME_LOOKOUTS && i < layer.game.n; ++i) {
		GameSpot *p = &layer.game.spot[i];
		for (int d = 0; d < 4; ++d) {
			if (p->reach[d] == GAME_BLIND) continue;
			int n = 0;
			while (n < p->reach[d]) {
				int x = p->x + dir_dx[d] * (n + 1), y = p->y + dir_dy[d] * (n + 1);
				if (!ng_floor_cell(x, y) || layer.level[y][x] != layer.level[p->y][p->x]) break;
				++n;
			}
			p->reach[d] = (uint8_t)n;
		}
	}
}

/* The game a layer's floor plays (docs/game/field-games.md): BN6 gives each
 * of its areas one, for a class or a chapter, and an area of the run plays
 * the one BN6 plays there whenever a run comes through it. Which layer
 * plays it comes from the run's seed and the depth, so a fork can say it
 * before the layer is built. Where its pieces stand comes from the layer's
 * seed, placed once all else stands and on numbers of their own, so that
 * nothing else on a layer moves for them. */
#ifndef CW_NET_GAMES_H
#define CW_NET_GAMES_H

#include <stdbool.h>
#include <stdint.h>

enum {
	GAME_NONE,
	GAME_LOOKOUTS,   /* the Undernet's: Navis on watch in place of random battles */
	GAME_KITCHEN,    /* Green's: vegetables to cut in place of the Recovery Mr. Prog's patch */
	GAME_FIRESTORM,  /* Robot Control's: fire over the floor and steel cubes to get behind */
	GAME_BLACKOUT,   /* Sky's: Navis on their rounds in place of random battles, and then the power out */
	GAME_SPIRITS,    /* the act's above a Nest: EvilSpirits, cleared with a handful of strikes */
	GAME_KINDS
};

#define GAME_SPOTS 10
#define GAME_BLIND 0xFF   /* a way a lookout never turns */

/* A piece of the game, on panel (x, y). A lookout's: the way he keeps
 * (DIR_*) and the panels he sees each way, 0 where he turns away from the
 * floor, GAME_BLIND where he never turns. A vegetable's: the side MegaMan
 * cuts it from. A cube's: the side behind it as its fire flies. A round's
 * (net_blackout.h): the way he sets out from there, the panels he goes and,
 * round a box, those of its other side and the way of it (0 panels: there
 * and back). A spirit's (net_spirits.h): the way it looks, `what` its level. */
typedef struct { uint8_t x, y, dir, reach[4], what; } GameSpot;
/* `what` one of Sky's is: a Navi on his round, a cyberbattery, a floor switch */
enum { SKY_ROUND, SKY_BATTERY, SKY_SWITCH };
/* `level`: how far it goes (layer_game_level); `strikes`: what MegaMan has
 * for the spirits, by weapon */
typedef struct { int kind, n, level; GameSpot spot[GAME_SPOTS]; uint8_t strikes[4]; } LayerGame;

/* The game of a layer of kind `kind` (LAYER_*) in area `biome`, GAME_NONE
 * most often: nothing on an act's guardian's layer. */
int layer_game(int depth, int biome, int kind);
/* ... and how far it goes there: gentle (0) on an act's first layer, in
 * full (1) on its second, on a risked one in its place and on a trip back */
int layer_game_level(int depth, int kind);
/* ... as the state's words and the atlas name it */
const char *layer_game_name(int game);
/* (dev: --dev game=K) game K on every layer that can hold it, -1 none anywhere, 0 the run's own */
extern int layer_game_forced;
/* Its pieces placed (net_gen.c, once the layer is whole): the game left
 * out where the floor has no room for it */
void ng_place_game(uint32_t seed, int depth, int biome, int kind);
/* The map's build changes floor its area's tiles cannot draw
 * (netmap_build_layer), all but what the pieces need (layer_keep_game,
 * net.h). Once it is done, what they see is cut to the floor there is. */
void layer_settle_game(void);

#endif

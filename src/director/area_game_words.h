/* What is said round the layers' games (net_games.h, area_game.c), in
 * BN6's chat box (docs/voice/rules.md). */
#ifndef CW_AREA_GAME_WORDS_H
#define CW_AREA_GAME_WORDS_H

#include <stdint.h>

/* The first lookout to see MegaMan on a layer, by the layer's seed */
const char *lookout_shout(uint32_t seed);
/* MegaMan and Lan on arriving where lookouts stand: the Undernet's act
 * (`act`), or its copy at a fork */
const char *lookout_arrival(int act);
/* ... and as the first firestorm of an act comes, by the layer's seed */
const char *firestorm_words(uint32_t seed);

#endif

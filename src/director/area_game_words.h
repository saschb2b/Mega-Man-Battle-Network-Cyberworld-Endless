/* What is said round the layers' games (net_games.h, area_game.c), in
 * BN6's chat box (docs/voice/rules.md). */
#ifndef CW_AREA_GAME_WORDS_H
#define CW_AREA_GAME_WORDS_H

#include <stdbool.h>
#include <stdint.h>

/* The first lookout to see MegaMan on a layer, by the layer's seed */
const char *lookout_shout(uint32_t seed);
/* MegaMan and Lan on arriving where lookouts stand: the Undernet's act
 * (`act`), or its copy at a fork; `cross` the Cross that has a trick for
 * them (cross_tricks.h), NULL none */
const char *lookout_arrival(int act, const char *cross);
/* ... and as the first firestorm of an act comes, by the layer's seed */
const char *firestorm_words(uint32_t seed, const char *cross);
/* ... on arriving where Sky's Navis walk their rounds; as the power goes
 * out on a layer, and as it is back, by its seed */
const char *patrol_arrival(void);
const char *power_out_words(uint32_t seed, const char *cross);
const char *power_back_words(uint32_t seed);
/* ... as MegaMan first comes near a layer's EvilSpirits, by its seed: that
 * they are here too, or that some of them are `strong` */
const char *spirits_near_words(uint32_t seed, bool strong);

#endif

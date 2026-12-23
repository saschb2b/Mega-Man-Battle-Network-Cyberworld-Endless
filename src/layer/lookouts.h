/* The Undernet's lookouts on a layer (net_games.h's GAME_LOOKOUTS;
 * docs/game/field-games.md): BN6's own, EraseMan's class's, on our places.
 * One sweeps a bracket over the panels he sees. Twenty frames in it and he
 * has MegaMan; walk into him from where he does not look and MegaMan has
 * him. Either sets a flag, which stands until the director has begun the
 * layer's next battle for it (area_game.c). */
#ifndef CW_LOOKOUTS_H
#define CW_LOOKOUTS_H

#include <stdbool.h>
#include <stdio.h>

#include "npc.h"

/* A lookout has seen MegaMan, or MegaMan has walked into one: set by the
 * scenes, past the gone flags of the most a layer has (BN6_FLAG_GAZE_GONE,
 * GAME_SPOTS), in the class's own sixteen. */
#define LOOKOUT_SEEN_FLAG    0x0D10
#define LOOKOUT_TOUCHED_FLAG 0x0D11
/* The first who saw MegaMan on this layer has shouted */
#define LOOKOUT_SHOUT_FLAG   0x0D12
/* The one MegaMan touched is deleted, no battle: an A did it, with the
 * Cross for that (cross_tricks.h), and not a walk into him */
#define LOOKOUT_STRUCK_FLAG  0x0D13

/* Stands the layer's lookouts on map (group, number), after
 * mapslot_install: nothing where the layer has none. False where the map
 * has no room for them. */
bool lookouts_install(int group, int number);
/* ... the sprites they need loaded with the map's own `npcs`, before that */
void lookouts_sprites(NpcList *npcs);
/* As a layer begins: every one of them stands */
void lookouts_begin(void);
/* Whether a lookout has MegaMan (*touched: MegaMan has him), his scene
 * over: he is gone from the next time the map is entered. True until
 * lookouts_over. */
bool lookouts_call(bool *touched);
/* ... his battle is on */
void lookouts_over(void);
/* None of them notices MegaMan this frame (a SneakRun's walk left) */
void lookouts_blind(void);
/* In the state's words: each with his panel, the way he looks and whether
 * he is gone, then how many a layer has and how many are gone */
void lookouts_describe(FILE *f);

#endif

/* Sky's game on a layer (net_games.h's GAME_BLACKOUT;
 * docs/game/field-games.md, Lights out): BN6's own, ElecMan's class's, on
 * our places. HeelNavis walk their rounds with a lantern in hand, and
 * whoever meets MegaMan is the layer's next battle. On an act's second
 * layer the power goes out as MegaMan comes in: he has a circle of light, a
 * meeting costs him some of it, a cyberbattery gives it all back and the
 * last one the power, and a floor switch lights the whole floor for as
 * long as he stands on it. */
#ifndef CW_BLACKOUT_H
#define CW_BLACKOUT_H

#include <stdbool.h>
#include <stdio.h>

#include "npc.h"

/* What the scenes tell the director, in the class's second map's sixteen
 * patrol flags, a map no layer stands on: a patrol has MegaMan, */
#define BLACKOUT_MET_FLAG    0x0B28
/* ... or MegaMan has him, walked into from behind */
#define BLACKOUT_BEHIND_FLAG 0x0B29
/* The power has gone out on this layer, */
#define BLACKOUT_OUT_FLAG    0x0B2A
/* ... and it is back for good */
#define BLACKOUT_BACK_FLAG   0x0B2B
/* What was said on this layer: by the first of them, of the dark, of the
 * power as it came back */
#define BLACKOUT_SHOUT_FLAG  0x0B2C
#define BLACKOUT_SAID_FLAG   0x0B2D
#define BLACKOUT_THANKS_FLAG 0x0B2E
/* + a battery's place in its list: it has given its light */
#define BLACKOUT_USED_FLAG   0x0B30
#define BLACKOUT_BATTERIES   8

/* The light's sizes: 1 to BLACKOUT_WHOLE, on arriving BLACKOUT_FIRST */
#define BLACKOUT_FIRST 3
#define BLACKOUT_WHOLE 5

/* The sprites the layer's pieces need loaded with the map's own `npcs`,
 * before mapslot_install */
void blackout_sprites(NpcList *npcs);
/* Stands them on map (group, number), after it: true where the layer has
 * none, false where the map has no room for them. */
bool blackout_install(int group, int number);
/* As a layer begins: every patrol at the start of his round, the power on */
void blackout_begin(void);
/* A frame on the map: whom MegaMan has met, and the batteries he took,
 * each his whole light, the last the power */
void blackout_update(void);
/* Every patrol stands where he is and meets nobody, or walks on */
void blackout_hold(bool on);
/* Whether a patrol has met MegaMan (*behind: MegaMan has him), his scene
 * over; true until blackout_over */
bool blackout_met(bool *behind);
/* ... his battle is on */
void blackout_over(void);

/* The layer's power: never gone, out, and back for good; whether it is
 * still to go out, and it does */
enum { BLACKOUT_ON, BLACKOUT_OUT, BLACKOUT_BACK };
int blackout_power(void);
bool blackout_due(void);
void blackout_out(void);
/* Whether MegaMan has his own light alone: the power is out and he stands
 * on no switch */
bool blackout_dark(void);
/* How wide that is, 1 to BLACKOUT_WHOLE, and how far it reaches on the
 * screen, in pixels (BN6's own five reach 28 to 66); and a size less of it,
 * never the last. With the Cross for it (cross_tricks.h) it is whole from
 * the first and stays so. */
int blackout_light(void);
int blackout_reach(void);
void blackout_dim(void);

/* What shines in the dark but MegaMan, up to BLACKOUT_LAMPS: a patrol's
 * lantern, a battery, a switch, a pad, whoever sells or heals. Its place in
 * the world, its middle on the screen from there and its reach, in pixels. */
#define BLACKOUT_LAMPS 24
typedef struct { int x, y, z, aside, up, reach; } Lamp;
int blackout_lamps(Lamp out[BLACKOUT_LAMPS]);

/* The panel patrol i is on and the way he looks (DIR_*); false once beaten */
bool blackout_patrol(int i, int *x, int *y, int *way);

/* In the state's words: each piece with its panel and what has become of
 * it, then the power and the light */
void blackout_describe(FILE *f);

#endif

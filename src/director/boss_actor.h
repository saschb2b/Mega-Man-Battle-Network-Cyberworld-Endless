/* GroundMan, the legends and Gregar in their moving battle bodies (boss_actor.c). */
#ifndef CW_BOSS_ACTOR_H
#define CW_BOSS_ACTOR_H

#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>

/* From the beam to the wind-up, its 18 frames to the strike. After his
 * last word he draws back again before he sinks into his flame. */
enum {
	GREY_RISE = 20, GREY_WIND = 50, GREY_STRIKE = GREY_WIND + 18,
	GREY_LEAVE = 46, DUO_LAND = 36, GIANT_WHITE = 24,
	GIANT_RECOIL = 18, GREGAR_ROAR = 64,
};

void boss_actor_frame(int navi, int version, int phase, int t);
bool boss_actor_giant(void);
bool boss_actor_ready(void);
bool boss_actor_visible(void);
void boss_actor_describe(FILE *f, bool left);
void boss_actor_draw(SDL_Point p, bool left, int top, int bottom);

#endif

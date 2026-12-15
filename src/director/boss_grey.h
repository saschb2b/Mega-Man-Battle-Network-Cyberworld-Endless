/* Nebula Grey on the net, from the player's BN5 (boss_grey.c). */
#ifndef CW_BOSS_GREY_H
#define CW_BOSS_GREY_H

#include <SDL.h>
#include <stdbool.h>

/* From the beam to the wind-up, its 18 frames to the strike. After his
 * last word he draws back again before he sinks into his flame. */
enum {
	GREY_RISE = 20, GREY_WIND = 50, GREY_STRIKE = GREY_WIND + 18,
	GREY_RECOIL = 18, GREY_LEAVE = 46,
};

void boss_grey_frame(int phase, int t);
bool boss_grey_visible(void);
void boss_grey_draw(SDL_Point p, bool left, int top, int bottom);

#endif

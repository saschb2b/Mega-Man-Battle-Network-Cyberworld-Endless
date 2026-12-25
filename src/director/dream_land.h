/* Dream Land (docs/game/dream-land.md): where Lan is once he has lain down
 * for a nap, and every scene of the story he has been told can be seen
 * again. A night sky, and in it a figure of stars for each of them; on the
 * meadow under it he counts Mettaurs, one to a dream: the one on the fence
 * before the moon is the one he is at. It fills the picture while
 * camp_stage.h's SHOT_DREAMS does (camp.c). */
#ifndef CW_DREAM_LAND_H
#define CW_DREAM_LAND_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* It begins, on the dream he had last, its name in the sky once for each
 * time he falls asleep (dream_land_asleep). A frame of it, true once he has
 * chosen. */
void dream_land_asleep(void);
void dream_land_open(void);
bool dream_land_frame(void);
/* The dream he has then, a scene's number, CAMP_NONE where he wakes; and
 * whether he is still at it: the pad is its own till then */
int dream_land_picked(void);
bool dream_land_up(void);
/* The one he had last this time, CAMP_NONE for none: what he mumbles of */
int dream_land_last(void);

/* The night and its ground, in the picture's own pixels; and over them who
 * hops there, the light, and the dream's name */
void dream_land_picture(uint32_t *px);
void dream_land_draw(void);

/* For a headless run's state */
void dream_land_describe(FILE *f);

#endif

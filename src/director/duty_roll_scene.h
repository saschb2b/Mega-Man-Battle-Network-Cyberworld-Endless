/* What the two halves of the call's picture share: duty_roll_draw.c the
 * night, the islands and the people, duty_roll_line.c the voice between
 * them. All of it is measured on the 240x160 picture. */
#ifndef CW_DUTY_ROLL_SCENE_H
#define CW_DUTY_ROLL_SCENE_H

#include "duty_roll.h"

enum { ROLL_W = 240, ROLL_H = 160 };
/* Where they stand, and the ends of the line: Roll's ear, the heart, the
 * caller's mouth */
enum { ROLL_X = 38, ROLL_Y = 128, MEGA_X = 17, MEGA_Y = 119, FAR_X = 208, FAR_Y = 113 };
enum { EAR_X = 46, EAR_Y = 103, HEART_X = 82, MOUTH_X = 202, MOUTH_Y = 91 };
/* The caller's light, where it is round, and the frame of the last verse's
 * end the heart reaches them on */
enum { LIGHT_Y = 95, ARRIVES = 46 };

/* 0 to 256 over `span` frames, quick at first */
static inline int roll_ease(int t, int span) { return t <= 0 ? 0 : t >= span ? 256 : 256 * t / span * (2 * span - t) / span; }
static inline int roll_between(int a, int b, int k, int all) { return a + (b - a) * k / all; }
/* The song is whole and they are in the light */
static inline bool roll_is_home(const RollCall *c) { return c->part == ROLL_HOME || c->part == ROLL_RESTS; }
/* A small skip `t` frames after it began, 4 pixels at the most */
static inline int roll_skip(int t) { return t >= 0 && t < 10 ? t * (10 - t) / 6 : 0; }

void roll_line_draw(const RollCall *c, int x, int y);
/* The notes that go up from whoever sings */
void roll_notes_draw(const RollCall *c, int x, int y);
/* The box somebody is saying, on its speaker's side between the islands,
 * and that speaker (R, M, Y or N for the caller, 0 nobody) and how long
 * they have been at it */
void roll_said_draw(const RollCall *c, int x, int y);
char roll_speaker(const RollCall *c, int *since);

#endif

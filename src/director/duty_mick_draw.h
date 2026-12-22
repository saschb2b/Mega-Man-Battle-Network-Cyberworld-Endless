/* The picture's parts: the corner (duty_mick_draw.c), what stands in it
 * (duty_mick_props.c) and what is said (duty_mick_words.c). */
#ifndef CW_DUTY_MICK_DRAW_H
#define CW_DUTY_MICK_DRAW_H

#include "duty_mick.h"

void mick_draw(int x, int y);
void mick_draw_shut(void);
int mick_pool(const MickRoom *m);

/* Something to hide behind, its foot at (x, y), and its height over it */
void mick_thing(int thing, int x, int y, int tick);
int mick_thing_top(int thing);

int mick_colour(const MickShy *s);
void mick_navi(int face, int pal, int pose, int frame, int x, int y);

/* What they say just now, NULL nothing */
const char *mick_line(const MickRoom *m);
void mick_words_draw(const MickRoom *m, int x, int y);

#endif

/* The bold capitals the title's CYBERWORLD ENDLESS is set in, leaning like
 * the logo (scene_title.c). The endless net's name comes in them where the
 * short net ends (src/director/camp_fall.c), and so does the place Lan is
 * in once he is asleep (src/director/dream_land.c). */
#ifndef CW_CAPITALS_H
#define CW_CAPITALS_H

#include <stdint.h>

enum { CAPITALS_H = 9 };

/* How wide `s` is, the lean of its last letter with it. */
int capitals_width(const char *s);
/* `s` from the top left of `m`, `w` pixels a row: 1 where a letter is. */
void capitals_lay(const char *s, uint8_t *m, int w);

#endif

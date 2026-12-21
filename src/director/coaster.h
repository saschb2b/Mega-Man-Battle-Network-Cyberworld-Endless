/* A short round of Slide it! in the NetCafe. */
#ifndef CW_COASTER_H
#define CW_COASTER_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { SLIDE_PLAYING, SLIDE_LEFT, SLIDE_WIN, SLIDE_MISS, SLIDE_BUMP, SLIDE_CUP };
void coaster_start(bool team, int round);
void coaster_end(void);
bool coaster_playing(void);
void coaster_keys(uint32_t keys);
int coaster_result(void);
void coaster_describe(FILE *f);

#endif

/* The personal stamp book, opened from the title, Records or the PET. */
#ifndef CW_STAMPS_H
#define CW_STAMPS_H

#include <stdbool.h>
#include <stdio.h>

void stamps_open(int navigator);
bool stamps_shown(void);
void stamps_close(void);
void stamps_update(void);
void stamps_tap(int x, int y);
void stamps_draw(void);
void stamps_describe(FILE *f);

#endif

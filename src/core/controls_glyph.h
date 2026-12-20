/* Kenney's input prompts, fitted to the PET's 12 and 7 pixel lines. */
#ifndef CW_CONTROLS_GLYPH_H
#define CW_CONTROLS_GLYPH_H

#include <stdbool.h>

enum { GLYPH_KEYBOARD = -1, GLYPH_WIDTH = 13, GLYPH_SMALL = 9 };
/* The style is a PAD_STYLE_* or GLYPH_KEYBOARD. Zero leaves the name
 * in words (including a raw joystick's numbered buttons). */
int controls_glyph(int style, const char *name);
void controls_glyph_draw(int x, int y, int glyph, const char *name, bool small, bool lit);

#endif

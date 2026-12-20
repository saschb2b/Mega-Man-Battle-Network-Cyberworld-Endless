/* The compact masks and the detailed cuts share the binding lookup. */
#ifndef CW_CONTROLS_GLYPH_DETAIL_H
#define CW_CONTROLS_GLYPH_DETAIL_H

#include <stdbool.h>

enum {
	PLAIN, KEY, BUTTON, CROSS, CIRCLE, SQUARE, TRIANGLE, MENU, VIEW, PLUS, MINUS,
	ENTER, SPACE, TAB, BACKSPACE, LEFT_LIP, RIGHT_LIP
};

bool controls_glyph_detail(int x, int y, int glyph, const char *name, bool small, bool lit);

#endif

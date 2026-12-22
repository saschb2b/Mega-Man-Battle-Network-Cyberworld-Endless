/* The title's marks (docs/game/meta/title-marks.md): BN6's own sprites for
 * what a profile has done, those it has earned side by side in one row
 * along the top of the picture, clear of the logo under it. */
#ifndef CW_TITLE_MARKS_H
#define CW_TITLE_MARKS_H

#include <stdio.h>

#define TITLE_MARKS_RISE 32   /* pixels up that take the row out of the picture */

typedef struct {
	int earned;   /* the profile's (MARK_* bits, meta.h) */
	int fresh;    /* ... those the run just over earned, which blink in */
	int frame;    /* the title's, from the summary's end */
	int rise;     /* how far the row has slid up, 0 to TITLE_MARKS_RISE */
} TitleMarks;

void title_marks_draw(int x0, int y0, const TitleMarks *m);
/* How much deeper the picture's row `y` sinks into the title's midnight blue
 * behind the marks, of 256, so that their dark outlines and Gregar's green
 * read on any backdrop: most at the top, none by the name, less as they go. */
int title_marks_shade(const TitleMarks *m, int y);
/* The row in the state's words: each mark's name and where its pixels stand
 * in the picture (x, y, w, h), or none. Reads only. */
void title_marks_describe(FILE *f, const TitleMarks *m);

#endif

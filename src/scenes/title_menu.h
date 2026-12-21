/* The title's menu (docs/GUIDE.md, The title): NEW GAME, CONTINUE where
 * a run is saved, RUNS and OPTIONS, each a row of the title's own lettering
 * (BN6's two its own tiles, RUNS and OPTIONS from their letters and PRESS
 * START's); the cursor's arrow, CONTINUE's compact PET pill on where the
 * run goes on, and OPTIONS' NEW badge when an update is out. */
#ifndef CW_TITLE_MENU_H
#define CW_TITLE_MENU_H

#include <stdbool.h>

typedef struct {
	bool has_save;     /* CONTINUE's row */
	int saved_depth;   /* the saved run's layer, 0 unknown */
	bool saved_home;   /* ... saved at home, between acts */
	int cursor;        /* the row the arrow is on */
	int frame;         /* negative during the lift, 0 when input opens */
	bool dive;         /* CONTINUE's run an unfinished dive (issue #759) */
	int count;         /* personal checkpoints, including unavailable slots */
	int slot;          /* CONTINUE's number on RUNS, 0 for a dive */
} TitleMenu;

/* A saved game adds two rows. CONTINUE goes straight in, RUNS chooses. */
enum { TITLE_NEW_ROW, TITLE_CONTINUE_ROW, TITLE_RUNS_ROW };
int title_menu_rows(bool has_save);
#define TITLE_LIFT_FRAMES 16
void title_menu_draw(int x0, int y0, const TitleMenu *m);
/* The title's start prompt: BN6's own PRESS START on a controller/touch,
 * or PRESS ANY KEY in BN6's bold battle font on keyboard-only. */
void title_prompt_draw(int x0, int y0, int frame, bool pressed);
/* One line clear of the emblem, even with the menu open. */
void title_note_draw(int x0, int y0, const char *s, int alpha);

#endif

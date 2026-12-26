/* What the launcher's parts share (launcher.c the screen's course,
 * launcher_draw.c its layout and picture): its state, and where each of
 * its pieces stands on the canvas. */
#ifndef CW_LAUNCHER_STATE_H
#define CW_LAUNCHER_STATE_H

#include <SDL.h>
#include <stdbool.h>

#include "launcher_text.h"

/* What the cursor can be on: a cartridge (its SLOT_*), the copy from
 * another device, PLAY, the second button; in an upright screen's order */
enum { FOCUS_COPY = SLOTS, FOCUS_PLAY, FOCUS_ALT, FOCUSES };

typedef struct {
	bool copy_failed;         /* tell even a returning player about a copy that failed */
	bool from_title;          /* opened from the title: the game runs, DONE goes back */
	void (*begin)(void);      /* (from the start) the game begun, once PLAY is chosen */
	char rom_dir[600];        /* where copies are kept and a phone's picks land */
	int t;                    /* frames since it opened */
	int focus;                /* FOCUS_* */
	unsigned kinds;           /* the pickers there are (pick.h) */
	int busy_slot;            /* a picker open for this cartridge, -1 none */
	char note[1100];          /* what the note says (a result), "" for the cursor's own */
	int note_kind;            /* NOTE_* */
	int note_focus;           /* the cursor's place when the note was set: moving on clears it */
	bool note_asks;           /* ... it asks for BN5's GBA version: A again opens the chooser */
	char near_miss[NEARS][400];   /* what the last look refused, told on its own slot's spot alone */
	int filled_at[SLOTS];     /* the frame a cartridge goes in (its drop), -1 */
	bool had[SLOTS];          /* in at the last look */
	int looked_at;            /* the frame of the last look for a ROM put in by hand */
	char saves[200];          /* the saves' line */
	char folder[256];         /* the folder kept (a phone's), "" none */
	int pointed;              /* what the mouse or a finger is over, -1 nothing */
	bool touched;             /* the player moved or pressed: the cursor is theirs */
	bool offered;             /* a copy from another device was offered already */
	unsigned copy_before;     /* the ROMs in as the copy began */
} Launcher;

extern Launcher L;

/* Where the pieces stand: computed for the canvas each frame, the same
 * for the frame's input and its picture */
typedef struct {
	bool check;              /* show the verified set without picker actions */
	bool upright;            /* stacked, a phone held upright */
	bool rows;               /* short portrait: captions beside the cartridges */
	int size;                /* the cartridges' size (launcher_cart.h's CART_*) */
	bool brief;              /* their lines the brief ones: three side by side */
	SDL_Rect head, body;
	SDL_Rect cart[SLOTS];    /* each cartridge or its open spot (w 0: not shown) */
	SDL_Rect caption[SLOTS]; /* the line under it */
	SDL_Rect note;
	int note_lines;
	SDL_Rect saves;          /* the saves' line (h 0: no room for it) */
	SDL_Rect copy, alt, play; /* the buttons (copy, alt w 0: none) */
} LauncherLayout;

/* Next missing required slot, or FOCUS_PLAY once ready. */
int launcher_target(void);
void launcher_layout(LauncherLayout *lay);
/* The picture (launcher_draw.c) */
void launcher_draw_all(const LauncherLayout *lay);
/* The note for what the cursor is on (launcher.c), into `out` */
void launcher_cursor_note(char *out, size_t n, int *kind);

#endif

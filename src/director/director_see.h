/* What the drawing reads of the game each frame (director_see.c), for the director's other parts. */
#ifndef CW_DIRECTOR_SEE_H
#define CW_DIRECTOR_SEE_H

#include <stdbool.h>
#include <stdint.h>

#include "mapslot.h"

/* What the drawing reads of the game, taken after each frame as the update
 * runs: on a 3DS the next frame runs on another core while this one is
 * drawn, and a read of the game then waits for it (the bottom screen's map
 * took 14 ms so, a frame lost six times a second; the duel's clock every
 * frame of its battle). */
typedef struct {
	int px, py;
	int face;                       /* MegaMan's facing (BN6_PLAYER_FACING, 0-7): his beacon's pip on the map */
	bool on_map, battle, custom;
	bool heal;                      /* the way leads to the Recovery Mr. Prog first (heal_first), at (heal_x, heal_y): the map's way, drawn on the second screen */
	int heal_x, heal_y;
	bool fade, chat;                /* BN6's fade or a warp under way; its chat box open (director_cover, asked as the divers' names and the dive's band are drawn) */
	uint32_t timer;
	int duel_still;  /* hide the race clock while DeleteTime holds */
	int tent_x, tent_y;
	int md_taken[MD_COLOURS], md_known[MD_COLOURS];   /* the layer's Mystery Data MegaMan knows of, by colour (green, blue, purple, red): taken, known */
	int counts_a;                   /* L's overlay of them: its alpha, 0 hidden */
	uint16_t md_marked;             /* the ones the map marks, a bit each: untaken, on a panel it shows, purple with an Unlocker held, or marked by Yai */
	bool md_named;                  /* ... and says what is in them (Yai's marks, duty_glide.h) */
	uint8_t locks;                  /* the layer's locks still shut (layer.block[k], a bit each): the map marks them */
	bool vault_taken, official_taken, vault_locked;
	bool flame;                     /* ... and the flame of darkness while it burns (flame_here) */
	char bug_note[160];             /* the NaviCust's bug as its RUN leaves it, over the PET a few seconds */
	int bug_note_t;
} Seen;
extern Seen seen;
void house_tv_see(void);
void home_archive_see(void);
void area_dark_see(void);   /* Sky's dark (blackout_draw.c) */

bool md_on_map(int k);
bool md_known(int k, bool taken);
/* No secret of the layer's: what Yai can mark (duty_glide.h) */
bool md_plain(int k);
bool lock_shut(int k);
void l_taken(void);

/* The NaviCust's RUN with a bug, the PET still open: a note over it naming
 * the bug's cause for five seconds. BN6's RUN lists errors only, and says
 * "RUN complete!" whatever the colours: a playtester read it as clean, and
 * MegaMan named the bug only once the PET had closed (sessions 60 and 61).
 * The game counts the bugs as it runs the board, in passes over frames:
 * counts changed in the PET and calm BUG_CALM frames are its RUN's. */
#define PET_MODE 0x28   /* the main mode of the PET's pages */

#endif

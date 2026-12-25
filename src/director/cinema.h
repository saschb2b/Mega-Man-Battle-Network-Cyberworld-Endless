/* Staging over the running game (docs/game/bosses/): letterbox bars, title
 * and area cards, flashes and shakes drawn over the game's frame, and how
 * much of the player's input reaches MegaMan. */
#ifndef CW_CINEMA_H
#define CW_CINEMA_H

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum {
	CINEMA_FREE,   /* the player plays */
	CINEMA_TALK,   /* a locked conversation, including the pad for questions */
	CINEMA_HOLD,   /* MegaMan holds still */
	CINEMA_WALK,   /* MegaMan walks where the staging leads him (cinema_walk_to) */
	CINEMA_LINES,  /* A and B alone, for scripted lines without a question */
};

void cinema_reset(void);
void cinema_update(void);
/* Draws over the game's frame; (*dx, *dy) is where the frame itself goes
 * this frame, shaken. */
void cinema_offset(int *dx, int *dy);
void cinema_draw(void);
/* The spot (x,y,z) on the field in the current picture, including shake. */
SDL_Point cinema_point(int x, int y, int z);
/* The GBA keys that reach the game. */
uint32_t cinema_keys(uint32_t keys);
/* Off the map (a battle, a menu) the player always plays. */
void cinema_on_map(bool on_map);

void cinema_input(int mode);
int cinema_input_mode(void);
/* MegaMan's steps in CINEMA_WALK: this frame's towards world (x, y), in
 * straight legs as BN6's cutscenes walk him, true once he is within `near`
 * units; and none. */
bool cinema_walk_to(int x, int y, int near);
void cinema_walk_stop(void);
void cinema_letterbox(bool on);
/* ... on, or still on their way out, or MegaMan held still without them for
 * something to be seen: no news of the PET's comes into it */
bool cinema_staged(void);
void cinema_shake(int frames, int amplitude);
/* An arrow pointing the way on for `frames` (screen direction 0 right,
 * then clockwise in eighths). */
void cinema_arrow(int dir, int frames);
/* The arrow shown on for at least `frames` more (none shown: nothing). */
void cinema_arrow_extend(int frames);
/* Whether the arrow shows, and a new way for it as it shows. */
bool cinema_arrow_on(void);
void cinema_arrow_turn(int dir);
/* The way the arrow shows (screen eighths). */
int cinema_arrow_dir(void);
/* Whether the arrow leads to the heal (drawn green), else the way on. */
void cinema_arrow_heal(bool heal);
/* How long the arrow has shown, in frames. */
int cinema_arrow_age(void);
/* The arrow waits unseen while `quiet` (a chat not its own words, a
 * cutscene, a guardian's staging), its time running on; it rings MegaMan
 * where BN6's camera draws him, clear of him and of an open chat box. */
void cinema_arrow_quiet(bool quiet);
/* A guardian's title card: `top` over its name, large, and `epithet`. */
void cinema_title(const char *top, const char *name, const char *epithet, SDL_Color accent, int frames, bool arena);
/* Frames left on the guardian's title, for the pan back to MegaMan. */
int cinema_title_left(void);
/* A legend or super boss keeps his name over two lines in turn, the
 * meeting (`sub`) and his epithet. See docs/game/bosses/super-bosses.md. */
void cinema_title_grand(const char *top, const char *name, const char *sub, const char *epithet, SDL_Color accent, int frames);
/* The picture fading to white over `in` frames, held white `hold`, and
 * back over `out` (a super boss's reveal, as BN6's own scenes fade): no
 * flashing, one slow fade. */
void cinema_whiteout(int in, int hold, int out);
/* The bytes a card keeps of each of its lines (the act's with a foe's name of a Japanese cartridge, ROM_NAME) */
#define CINEMA_LINE 72
/* A card between areas: `small` over `big`, then up to two lines.
 * An unidentified guardian carries ROUTE's moving signal on the last line. */
void cinema_card(const char *small, const char *big, const char *line1, const char *line2, SDL_Color accent, int frames, bool signal);
/* The card that shows, in the state's words: its kind (title, area,
 * grand) and what it says, its lines in one. */
void cinema_describe(FILE *f);
/* The run saved as a guardian's staging begins: told in the lower bar for
 * `frames`, unseen without the bars. Every other save is the capsule's to
 * tell (capsule.h). */
void cinema_saved(int frames);
/* A title or card is showing. */
bool cinema_busy(void);
/* An area's card fades out at once, where a chat has opened under it (an A
 * at the gift Prog beside the arrival drew its box under the card). */
void cinema_card_yield(void);
/* Frames an area's card has shown, -1 with none. */
int cinema_card_age(void);

#endif

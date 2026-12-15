/* The guardian's arena, carved onto a boss layer after its layout. */
#ifndef NET_ARENA_H
#define NET_ARENA_H

#include "net.h"

typedef struct {
	int room;             /* the arena's room */
	int ante;             /* the room its bridge leaves from */
	int dir;              /* DIR_*: from the antechamber into the arena */
	int exit_x, exit_y;   /* the exit pad's cell, on the arena's far side */
} ArenaInfo;

#define ARENA_SIZE 5    /* the guardian's arena, panels a side */

/* Attaches an n x n arena by one bridge, as far from room 0 as there is
 * room for; its room index, or -1 (nothing carved) when none fits.
 * lined_first: a bridge the walk meets on its line first, wherever one
 * fits (its side's end or straight on, the layer still fitting the map
 * with its rise: ng_fits), else from a side's middle. With gate, leave
 * room for the narrow way out behind the guardian. */
int arena_attach(int n, ArenaInfo *out, bool lined_first, int rise, bool gate);

/* A guardian's arena, `arena_n` panels a side, on the layout just built (a
 * guardian's size instead where `fallback` and his finds no room): whether it
 * fits and is attached, the layout kept if so, else left as it was. */
bool arena_fits(int arena_n, bool fallback, int rise, ArenaInfo *arena);

/* Whether panel (x, y) is on the layer's way into its arena: in the
 * antechamber's box, or on the bridge from it (the arena's own panels
 * not); false on a layer without an arena. */
bool arena_approach(int x, int y);

#endif

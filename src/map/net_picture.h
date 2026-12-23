/* A Net map as a picture to look down on from any height: a whole area of
 * the Net far below, coming up, going by. Read from the player's own ROMs,
 * or as it is installed in the core's ROM copy (a run's layer, Lan's HP).
 * Nothing here is the game's to play: only looked at (the way into the Net,
 * docs/world/home/jack-in.md). */
#ifndef CW_NET_PICTURE_H
#define CW_NET_PICTURE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct NetPicture NetPicture;

/* Whose map: BN6's 0, 1 + XRomId another game's, or this for the map as the
 * core's ROM copy has it now */
#define NET_PICTURE_INSTALLED (-1)
typedef struct { int rom, group, number; uint32_t recolour; } NetPictureOf;   /* (recolour: NetAreaDef's) */

/* The map's tiles read, NULL where they cannot be had: its picture is made
 * by the steps that follow, a few milliseconds each, true once it is whole. */
NetPicture *net_picture_begin(const NetPictureOf *of);
bool net_picture_step(NetPicture *p);
void net_picture_free(NetPicture *p);
/* The widest opening near its middle, where one who falls goes through (its
 * own pixels; past its edge where it has none), and the pixel of world
 * (x, y) */
void net_picture_gap(const NetPicture *p, int *u, int *v);
void net_picture_at(const NetPicture *p, int x, int y, int *u, int *v);

/* A map looked down on: its pixel (u, v) at the look's middle, `size` its
 * pixels' (65536 for a pixel of the screen each), how far it lies in the
 * dark and how far it has gone past the eye (0-256 each) */
typedef struct { const NetPicture *map; int u, v, size, dark, past; } NetFloor;
/* `n` floors, the nearest first, about (x, y) of a 240 x 160 picture (red
 * in the low byte, as the core's): what no floor covers is left as it is.
 * Only the first of them may be going past. */
void net_picture_draw(uint32_t *px, const NetFloor *floor, int n, int x, int y);

#endif

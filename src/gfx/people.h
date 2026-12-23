/* BN6's people as pictures of ours: a face as its chat box shows it, and
 * the head of whoever walks its map, each in their own colours. Drawn from
 * the player's ROM as the game runs. */
#ifndef CW_PEOPLE_H
#define CW_PEOPLE_H

#include "bn6_faces.h"

/* BN6 draws several Navis with one sprite. The palette that is this one's,
 * on the map and in a portrait (sprite_draw_frame's `pal`) */
int people_field_palette(int face);
int people_face_palette(int face);

/* The portrait, 40 x 48 round (x, y) */
void people_portrait(int face, int x, int y);
/* The head, looking out of the 16 x 16 from (x, y) */
void people_head(int face, int x, int y);

#endif

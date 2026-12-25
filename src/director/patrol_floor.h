/* Where the patrol's people stand on a layer's floor, beside MegaMan.
 * They live over BN6's frame with no object in its save, so what BN6
 * gives its own Navis is done here: their spot on the picture, nobody
 * walks through them, whoever is nearer covers who is behind, and a fade
 * is everybody's. */
#ifndef CW_PATROL_FLOOR_H
#define CW_PATROL_FLOOR_H

#include <SDL.h>
#include <stdbool.h>

/* This frame's camera and MegaMan, once a frame while he is on the map.
 * `away` of 256: how much of them has yet to materialize. */
void patrol_floor_frame(int away);
/* A world spot at height `z` on the picture, and MegaMan's own feet */
SDL_Point patrol_floor_at(SDL_Point world, int z);
SDL_Point patrol_floor_megaman(void);
/* `n` people stand at `world`: he goes round them where they are `solid` */
void patrol_floor_stand(const SDL_Point *world, int n, int z, bool solid);
/* `n` people there leave MegaMan, coming in at `from`, every way he had */
bool patrol_floor_ways(const SDL_Point *world, int n, SDL_Point from, int level);
/* A draw from the back of the picture to the front: opened, the row of
 * each figure's feet before it is drawn (ascending), closed. BN6's own
 * fade and mosaic take them along with the floor they stand on. */
void patrol_floor_open(void);
void patrol_floor_row(int feet);
void patrol_floor_close(void);
/* What lies on the floor under somebody, before they are drawn: `s`'s frame,
 * its feet at (x, y) and itself `hop` rows over them. The light's shadow of
 * them where depth lighting has the floor they stand on (between open and
 * close), anywhere else a faint blob. */
struct Sprite;
void patrol_floor_under(struct Sprite *s, int anim, int frame, bool flip, int fx, SDL_Point feet, int hop);

#endif

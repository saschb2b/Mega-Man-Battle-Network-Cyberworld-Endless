/* A map's two screen maps, the rings BN6 streams its tile map into as the
 * camera moves (bn6_map.h). What the engine writes into the tile map shows
 * only where the camera goes next: what the picture holds already is made
 * again here. */
#ifndef CW_SCREEN_MAPS_H
#define CW_SCREEN_MAPS_H

/* The tile map's layers `first` to `last` (0 BG1's, 1 BG2's) written again
 * where the picture shows them. After the game's frame, never in a draw. */
void screen_maps_refresh(int first, int last);

/* The tiles the picture shows, both layers, that are not the tile map's (the
 * state's staletiles): none, but for a change not made again yet */
int screen_maps_stale(void);

#endif

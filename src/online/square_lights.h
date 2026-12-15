/* Lights on the Square's floor, anchored to the map and its people.
 * The view is prepared once per frame. Drawing it never moves the show. */
#ifndef CW_SQUARE_LIGHTS_H
#define CW_SQUARE_LIGHTS_H

#include <SDL.h>

#include "square_life.h"

SDL_Color square_route_colour(int to);
void square_lights_update(const SquareGuide *guides, int n, const int camera[3], const OnlineSnapshot *shown);
void square_lights_draw(void);

#endif

/* The stars over Dream Land (dream_land.h): a figure of them for each scene
 * of the story, and the lines from star to star. Whoever has been shown what
 * the small light draws (docs/game/unknown.md) sees that these are its own;
 * before that they're straight and faint, as anyone's are. */
#ifndef CW_DREAM_STARS_H
#define CW_DREAM_STARS_H

#include <SDL.h>
#include <stdint.h>

enum { DREAM_FIGURE_W = 104, DREAM_FIGURE_H = 52 };

/* `scene`'s figure into a picture of the game's size, its box's corner at
 * (x, y), `lit` of 256, its lines `steps` of dream_stars_steps along; and
 * where the pen is then, in that box */
void dream_stars_draw(uint32_t *px, int scene, int x, int y, int steps, int lit, int t);
int dream_stars_steps(int scene);
SDL_Point dream_stars_pen(int scene, int steps);

#endif

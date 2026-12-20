#ifndef CW_FORK_LINK_H
#define CW_FORK_LINK_H

#include <SDL.h>

/* ROUTE's animated Net link, centred under the bracket. Returns
 * the screen y coordinate where the selected trace meets the link. */
int fork_link(SDL_Rect s, int kind, int t, int tear);

#endif

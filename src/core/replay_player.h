#ifndef CW_REPLAY_PLAYER_H
#define CW_REPLAY_PLAYER_H
#include <stdbool.h>
#include <SDL.h>
#include "replay_movie.h"

/* One movie at a time. A NULL thumbnail leaves the file action available. */
SDL_Texture *replay_thumbnail(ReplayMovie *movie, SDL_Texture *image);
bool replay_play(const char *path);
void replay_stop(void);
void replay_pause(void);
bool replay_paused(void);
bool replay_playing(void);
bool replay_advance(void);
void replay_draw(int x, int y);
#endif

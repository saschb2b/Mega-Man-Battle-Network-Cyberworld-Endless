/* The small games' own music (docs/game/netcafe.md, Music and wipes). */
#ifndef CW_CAFE_MUSIC_H
#define CW_CAFE_MUSIC_H

#include <stdio.h>

/* The song of the game `who` brings, from its top. Roll's request waits. */
void cafe_music_start(int who);
/* ... or song `song` of cartridge `game` (0 BN6's, JUKE_BN5 or JUKE_BN4),
 * for a friend's scene on a dive (duty_stage.c) */
void cafe_music_song(int game, int song);
/* The outcome (cafe_game.h's MISSED, DRAWN or WON): that cartridge's
 * Fanfare for a win, else its cue as the song dies away */
void cafe_music_result(int result);
/* The way out is wiping in: whatever plays gone by the time the cafe shows */
void cafe_music_close(void);
/* Back in the room, with its own song or Roll's request */
void cafe_music_stop(void);
void cafe_music_describe(FILE *f);

#endif

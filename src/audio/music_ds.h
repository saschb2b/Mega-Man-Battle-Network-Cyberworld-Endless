/* Double Team DS's songs in the game (audio.h, music_ds_frame), for those
 * who read it. docs/multirom/music.md, The DS's own sound */
#ifndef CW_MUSIC_DS_H
#define CW_MUSIC_DS_H

#include <stdint.h>
#include <stdio.h>

/* The DS's song the copy with this header is of, 0 none: nor where the
 * PET's song sounds in its place, after which it begins again where the
 * game's player has come to */
int music_ds_of(uint32_t header);

/* The state dump's `dsmusic` line */
void music_ds_describe(FILE *f);

#endif

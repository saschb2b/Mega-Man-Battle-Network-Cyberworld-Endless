/* Songs found on the Net. The stable address in a profile is the
 * cartridge and song number, independent of the order on the screen. */
#ifndef CW_ALBUM_H
#define CW_ALBUM_H

#include "jukebox_text.h"

enum { ALBUM_SIDE = 64, ALBUM_SLOTS = JUKE_GAMES * ALBUM_SIDE };

int album_slot(const JukeSong *song);
int album_fan(const JukeSong *song);
const JukeSong *album_saved(unsigned id);
const JukeSong *album_favourite(int family);
const JukeSong *album_find(uint32_t *songs, unsigned games, uint32_t seed, int first);
int album_count(const uint32_t *songs, unsigned games);
#endif

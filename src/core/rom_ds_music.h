#ifndef CW_ROM_DS_MUSIC_H
#define CW_ROM_DS_MUSIC_H

#include <stdbool.h>
#include <stdint.h>

/* US Double Team DS only, after the full cartridge digest matches. */
bool rom_ds_music(uint8_t *view, const uint8_t *sdat);

#endif

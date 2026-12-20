/* --rom-content checks the mix of each song and each assigned DS effect. */
#ifndef CW_ROM_CONTENT_AUDIO_H
#define CW_ROM_CONTENT_AUDIO_H

#include <stdbool.h>
#include <stdio.h>

bool rom_content_audio(FILE *out, int slot, const char *name);

#endif

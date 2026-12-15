#ifndef CW_RADIO_MUSIC_H
#define CW_RADIO_MUSIC_H
#include <stdint.h>
void radio_music(int mask);
void radio_mix(int16_t *out, int frames, int level);
#endif

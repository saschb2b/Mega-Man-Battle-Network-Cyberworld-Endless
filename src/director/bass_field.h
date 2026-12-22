/* The real Bass's Secret Area and the voice heard through its gate. */
#ifndef CW_BASS_FIELD_H
#define CW_BASS_FIELD_H

#include <stdbool.h>
#include <stdio.h>

#include "glitch_field.h"

bool bass_layer(void);
void bass_field_begin(int *wx, int *wy, int *wz);
/* True when the stone or the speaking gate needs the shared field mask. */
bool bass_field_update(bool map);
void bass_field_note(void);
/* ... his line is up: no news beside it */
bool bass_field_calls(void);
bool bass_voice(void);
void bass_field_describe(FILE *f);
void bass_field_draw(const GlitchField *field, const GbaWindow *win, const uint8_t *mask, const uint32_t *lut);

#endif

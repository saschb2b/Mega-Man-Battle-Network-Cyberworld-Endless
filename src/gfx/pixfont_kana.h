/* The pixel font's katakana (pixfont.h), for the names a Japanese cartridge
 * gives the engine's small labels. */
#ifndef CW_PIXFONT_KANA_H
#define CW_PIXFONT_KANA_H

#include <stdbool.h>

#include "pixfont.h"

/* Character `ch`, past ASCII, into `out`: false for one it lacks. A voice
 * mark stands beside its letter, as on a cartridge's narrowest lines. */
bool pixfont_kana(int ch, PixLetter *out);

#endif

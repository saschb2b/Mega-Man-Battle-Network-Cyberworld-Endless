/* A Japanese cartridge's letters in the PET's lines (pet_look.h, chatbox.h),
 * read from the ROM's fonts as they are met. */
#ifndef CW_WIDE_LETTER_H
#define CW_WIDE_LETTER_H

#include <stdbool.h>
#include <stdint.h>

#define WIDE_LETTER_W 8    /* each moves on this far */
#define WIDE_LETTER_H 15
#define WIDE_LETTER_UP 2   /* the rows a voiced kana or a kanji stands above a line's capitals */
/* a letter's rows, a bit a column from the left: its strokes and their shade */
typedef struct { uint16_t ink[WIDE_LETTER_H], shade[WIDE_LETTER_H]; } WideLetter;

/* Character `ch` (past ASCII), its first row WIDE_LETTER_UP above the line's.
 * A name's kana are the battle font's, bold, as BN6 sets its own lists; those
 * of running text (`thin`, text_running) its menus' thin ones, with the
 * kanji. */
const WideLetter *wide_letter(int ch, bool thin);

#endif

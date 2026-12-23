/* What is printed on a cartridge's label (launcher_label.c): its game's
 * own title picture, read from the player's ROM as the screen is drawn
 * (never kept in a file) and scaled down to the label. */
#ifndef CW_LAUNCHER_LABEL_H
#define CW_LAUNCHER_LABEL_H

#include <stdbool.h>
#include <stdint.h>

/* The title of the game in `slot` (launcher_text.h's SLOT_*) as a label
 * `w` x `h` into `px` (ARGB, `pitch` pixels a row); false, nothing
 * written, where its ROM is not in or gives none */
bool label_print(int slot, uint32_t *px, int pitch, int w, int h);

#endif

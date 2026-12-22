/* BN6's letters beside the chips' own font (bn6_chips.h's BN6_CHIP_FONT): its
 * menus' and its chat box's, drawn from by the engine too (src/core/rom_text.c).
 * docs/rom/graphics.md and docs/rom/japan.md. */
#ifndef CW_BN6_LETTERS_H
#define CW_BN6_LETTERS_H

#define BN6_MENU_FONT         0x086A3CACu /* its menus' thin font (the PET's PLACE, a chip's card, the SELECT box): 8x16 4bpp glyphs as BN6_CHIP_FONT's, the codes both have */
#define BN6_CHAT_FONT         0x086AACACu /* the chat box's font: 16x12 4bpp glyphs, BN6_CHAT_GLYPH bytes a character code */
#define BN6_CHAT_GLYPH        0x60
#define BN6_CHAT_FONT_WIDTHS  0x08043C74u /* ... its widths in pixels, a byte per code */
#define BN6_CHAT_LETTER_ROWS  0x081D74D0u /* the letter routine (0x081D7488, run from IWRAM): movs r6,#11, its twelve rows. The Japanese build has a nop there and draws as many rows as the letter is wide, and one more */

#endif

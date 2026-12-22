/* The games' text: each cartridge's codes, the engine's strings, and the
 * archives' entries read from one into the other.
 *
 * An engine string is ASCII, with BN6's version marks [RV] [BX] [EX] [SP]
 * [FZ] as the bytes 1 to 5 and the Virus Pet's as 6. A Japanese cartridge's
 * letters join it in UTF-8, three bytes each, so what is written in English
 * stays the bytes it was. */
#ifndef CW_ROM_TEXT_H
#define CW_ROM_TEXT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* A name's buffer: the longest are nine kana, a mark and the end; and a
 * chip's with its code after it ("Cannon A") */
#define ROM_NAME 32
#define ROM_NAME_CODE (ROM_NAME + 2)
#define TEXT_MARK_VP 6

/* ---- a string's characters ---- */

/* The character at `*s`, which moves past it; 0 at the end. Bytes that are
 * no whole character (a name cut to its buffer) are passed over. */
int text_next(const char **s);
/* `ch` written at `out` where `room` holds it and an end: its bytes, else 0 */
size_t text_put(char *out, size_t room, int ch);
/* How many characters `s` holds */
int text_count(const char *s);
/* Whether it holds a Japanese letter (each past ASCII) */
bool text_wide(const char *s);
/* ... and one no name of a chip or a foe has, a hiragana or a kanji: running text */
bool text_running(const char *s);

/* ---- BN6's codes and letters ---- */

/* The code of `ch` in the running BN6, whose battle and chat fonts share
 * their codes; -1 where its fonts have none */
int rom_glyph(int ch);
/* `s` in those codes, at most `max` bytes; how many. A mark is one code. A
 * character without one is a space, '\n' the command that ends a line. */
int rom_codes(const char *s, uint8_t *out, int max);
/* ... one code: its bytes at `out` (two of them), how many */
int rom_code_put(int code, uint8_t *out);
/* The bytes the character at `s` takes (`n` left, one at least) */
static inline size_t rom_code_len(const uint8_t *s, size_t n) { return s[0] == 0xE4 && n > 1 ? 2 : 1; }
/* A letter's picture in the ROM the engine draws from: the battle font's and
 * the menus' thin one's, 8 x 16 of 4 bits (index 1 the letter, 2 its shade),
 * NULL where it has none; and the chat font's, 16 x 12 (1, and 3 the shade),
 * `*width` its advance */
const uint8_t *rom_chip_letter(int ch);
const uint8_t *rom_menu_letter(int ch);
const uint8_t *rom_chat_letter(int ch, int *width);
/* A Japanese BN6's fonts made to serve the engine's English too, in the
 * ROM's copy in memory (docs/rom/japan.md, The letters): the chat font's
 * Latin letters, each eleven pixels wide there, its menus' at the widths
 * they need, and the small letters its battle font leaves empty. */
void rom_letters(uint8_t *bn6);

/* ---- the archives ---- */

/* Entry `index` of a text archive of BN6's as a string */
void rom_text(uint32_t archive, int index, char *out, size_t outlen);
/* ... `n` bytes of the game's text, to the first command (0xE5 on): a
 * script read from the core's memory (an archive the run rebuilt) */
void rom_text_bytes(const uint8_t *s, size_t n, char *out, size_t outlen);
/* ... an entry of extra ROM `xrom` (rom.h, XR), "" where it is not there */
void xrom_text(int xrom, uint32_t archive, int index, char *out, size_t outlen);
/* Text of extra ROM `xrom` in BN6's codes (docs/rom/bn5-world.md, BN5's text):
 * BN5 spells letters and digits as BN6 does but numbers the rest
 * otherwise, BN6 having put its five version marks at 0x40-0x44. `n`
 * bytes of `src`, to its first command (0xE5 on), into `dst` (`max` at
 * most), each as BN6's code of the same glyph: BN5's DS mark, which BN6
 * has none of, as the letters D and S; a glyph BN6's font lacks left out;
 * BN4's dash, plus and dot as BN6's. How many were written. Every BN5
 * string read as text or copied into BN6's archives goes through it.
 * Between two regions' cartridges each goes by the character it is. */
size_t xrom_text_bn6(int xrom, const uint8_t *src, size_t n, uint8_t *dst, size_t max);
/* ... a script of extra ROM `xrom`'s (a chip's description) in BN6's
 * codes: its text as xrom_text_bn6's, its commands kept with their
 * arguments (E8 three, F1 two, E7 one; E9, the next line; others left
 * out), up to its end (E6), which is written; how many bytes were. */
size_t xrom_script_bn6(int xrom, const uint8_t *src, size_t n, uint8_t *dst, size_t max);
/* A description's text (a chip's): the script at `s` (`n` bytes at most)
 * past its box commands, its lines joined by spaces. */
void rom_desc_bytes(const uint8_t *s, size_t n, char *out, size_t outlen);
/* ... its lines kept as the game breaks them, `line` between them (a chip's card in the Library) */
void rom_desc_lines(const uint8_t *s, size_t n, char *out, size_t outlen, char line);

#endif

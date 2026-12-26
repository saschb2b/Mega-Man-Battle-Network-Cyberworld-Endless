/* LZ77 data for the game's own decompressor. */
#ifndef CW_LZ_H
#define CW_LZ_H

#include <stddef.h>
#include <stdint.h>

/* GBA LZ77 (type 0x10) of `n` bytes made of literal blocks only, padded to
 * 4 bytes; `out` needs LZ_LITERAL_MAX(n) bytes. Returns the size written. */
size_t lz_literal(const uint8_t *src, size_t n, uint8_t *out);
/* ... its size for `n` bytes at most: the header, a flag byte for every
 * 8 bytes and the padding (a region's bound, docs/engine/emulation/free-space.md) */
#define LZ_LITERAL_MAX(n) (4 + (n) + ((n) + 7) / 8 + 3)

/* ... with what repeats left out: a room's tiles take half the space. For
 * 64 KB at most, and never longer than lz_literal's. */
size_t lz_pack(const uint8_t *src, size_t n, uint8_t *out);

#endif

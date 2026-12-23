/* cel.h. A cel is three files of the cartridge's: 8 x 8 tiles of a byte a
 * pixel, a palette, and a map of the tiles by the row. */
#include "cel.h"

#include "bn5_ds.h"
#include "bytes.h"
#include "rom.h"

/* Where each file's bytes begin, past its headers */
enum { TILES = 0x30, COLOURS = 0x28, MAP = BN5_DS_CEL_MAP + 0x24, ACROSS = CEL_W / 8 };

bool cel_read(CelId id, uint8_t *px, uint16_t colour[256]) {
	static const uint32_t at[CELS] = { BN5_DS_CEL_BOARD, BN5_DS_CEL_BURSTS_IN, BN5_DS_CEL_ARM_PAST, BN5_DS_CEL_AIMS, BN5_DS_CEL_FIRES };
	if (!xrom_loaded(XROM_BN5_DS_US)) return false;
	const uint8_t *rom = XR[XROM_BN5_DS_US].data, *tiles = rom + at[id] + TILES, *small = rom + BN5_DS_CEL_SMALL + id * BN5_DS_CEL_STEP;
	for (int i = 0; i < 256; ++i) colour[i] = get16(small + COLOURS + 2 * i) & 0x7FFF;
	int rows = (id == CEL_BOARD ? CEL_BOARD_H : CEL_H) / 8;
	for (int k = 0; k < rows * ACROSS; ++k) {
		unsigned cell = get16(small + MAP + 2 * k), turn = (cell & 0x400 ? 7 : 0) ^ (cell & 0x800 ? 56 : 0);
		const uint8_t *tile = tiles + (cell & 1023) * 64;
		uint8_t *to = px + (k / ACROSS * CEL_W + k % ACROSS) * 8;
		for (unsigned i = 0; i < 64; ++i) to[(i >> 3) * CEL_W + (i & 7)] = tile[i ^ turn];
	}
	return true;
}

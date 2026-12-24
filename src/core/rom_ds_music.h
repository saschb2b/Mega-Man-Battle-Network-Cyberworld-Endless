#ifndef CW_ROM_DS_MUSIC_H
#define CW_ROM_DS_MUSIC_H

#include <stdbool.h>
#include <stdint.h>

#include "rom_ds.h"

/* After the full cartridge digest matches. */
bool rom_ds_music(uint8_t *view, const uint8_t *sdat, const RomDs *ds);
/* Where they end in the view. From here to BN5_DS_SEQ_END nothing of the
 * cartridge is kept (src/audio/bn5_gba.c lays the GBA's songs there) */
uint32_t rom_ds_music_end(void);

/* Only the index survives cartridge preparation. Each gate is a wait
 * in DS sequence ticks, zero plays a one-shot wave through its end. */
typedef struct {
	uint32_t offset;
	uint16_t bytes, rate, gate;
} DsNote;

typedef struct {
	DsNote notes[3];
	uint16_t row;
	uint8_t count, volume;
} DsCall;

typedef struct {
	uint32_t start, end;
} DsSpan;

typedef struct {
	DsSpan voices, stream;
	const DsCall *calls;
	int count;
} DsRecordings;

const DsRecordings *rom_ds_recordings(void);
/* One IMA nibble, shared by MP2K preparation, direct playback and the
 * DS's sound hardware (src/audio/ds_spu.c), which reads up to 700,000 a
 * second: hence its table, a step's difference for each of eight nibbles. */
extern const uint16_t rom_ds_steps[89][8];
static inline int rom_ds_adpcm(int sample, int *index, unsigned code) {
	static const int8_t moves[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };
	int diff = rom_ds_steps[*index][code & 7], at = *index + moves[code & 7];
	*index = at < 0 ? 0 : at > 88 ? 88 : at;
	sample += code & 8 ? -diff : diff;
	return sample < -32767 ? -32767 : sample > 32767 ? 32767 : sample;
}

#endif

#ifndef CW_ROM_DS_MUSIC_H
#define CW_ROM_DS_MUSIC_H

#include <stdbool.h>
#include <stdint.h>

#include "rom_ds.h"

/* After the full cartridge digest matches. */
bool rom_ds_music(uint8_t *view, const uint8_t *sdat, const RomDs *ds);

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
/* One IMA nibble, shared by MP2K preparation and direct playback. */
int rom_ds_adpcm(int sample, int *index, unsigned code);

#endif

/* The engine's DS player (src/audio/ds_song.h) alone, a song from its top:
 * what it gives the hardware each tick, and the DS's own mix of it, for
 * tools/dslab/check.py.
 *
 *   trace ROM SONG TICKS REGISTERS MIX [ANSWERS]
 *
 * ANSWERS: what the original's driver was told each tick of each channel's
 * wave, from its first note on, a byte each: 0 ended, 1 sounds, 2 not asked.
 * The player takes them for its own. Printed: how many were unlike its own
 * where a wave ends in that tick, and how many elsewhere */
#include <stdio.h>
#include <stdlib.h>

#include "ds_state.h"

#define TICK_CYCLES (64 * 2728 / 2)   /* of the sound unit's 16.76 MHz */

typedef struct {
	uint8_t on, start, pan, spare;
	uint16_t volume, timer;
} Row;

static int ends, others;

static void answer(DsVoice *v, bool sounds) {
	if (v->on == sounds) return;
	bool ending = v->on && v->loop >= v->end && v->due + (int64_t)(v->end - v->at + (uint32_t)v->lead) * v->period <= TICK_CYCLES;
	++*(ending ? &ends : &others);
	v->on = sounds;
}

int main(int argc, char **argv) {
	static uint8_t rom[BN5_DS_SIZE], told[1 << 16][DS_CHANNELS];
	if (argc < 6) return 2;
	FILE *f = fopen(argv[1], "rb"), *registers = fopen(argv[4], "wb"), *mix = fopen(argv[5], "wb"), *answers = argc > 6 ? fopen(argv[6], "rb") : NULL;
	if (!f || !registers || !mix || fread(rom, 1, sizeof rom, f) != sizeof rom) return 2;
	if (!rom_ds_songs_keep(rom + BN5_DS_SDAT, BN5_DS_SOUND_BYTES)) return 3;
	int ticks = atoi(argv[3]), first = -1, known = answers ? (int)fread(told, DS_CHANNELS, 1 << 16, answers) : 0;
	static DsSong s;
	ds_channels_init();
	for (int i = 0; i < DS_CHANNELS; ++i) s.channel[i] = (DsChannel){ .id = (uint8_t)i, .track = DS_NONE, .next = DS_NONE };
	for (int i = 0; i < DS_TRACKS; ++i) s.track[i].head = DS_NONE;
	ds_seq_start(&s, atoi(argv[2]), rom_ds_songs());
	s.heard = DS_AS_IT_IS;
	for (int n = 0; n < ticks; ++n) {
		Row row[DS_CHANNELS];
		for (int i = 0; i < DS_CHANNELS; ++i) {
			row[i] = (Row){ .start = s.channel[i].set && s.channel[i].start };
			if (row[i].start && first < 0) first = n;
		}
		ds_channels_apply(&s);
		for (int i = 0; i < DS_CHANNELS; ++i) {
			const DsChannel *c = &s.channel[i];
			row[i].on = c->voice.on;
			row[i].pan = c->side;
			row[i].volume = c->volume;
			row[i].timer = c->timer;
		}
		fwrite(row, sizeof row, 1, registers);
		ds_seq_tick(&s);
		for (int i = 0; first >= 0 && n - first < known && i < DS_CHANNELS; ++i)
			if (told[n - first][i] < 2 && s.channel[i].active && !s.channel[i].start) answer(&s.channel[i].voice, told[n - first][i]);
		ds_channels_tick(&s);
		int16_t out[DS_BLOCK][2];
		int samples = n % 2 ? DS_BLOCK - 1 : DS_BLOCK;
		ds_spu_mix(&s, out, samples);
		fwrite(out, sizeof *out, (size_t)samples, mix);
	}
	printf("%d %d\n", ends, others);
	return fclose(registers) || fclose(mix);
}

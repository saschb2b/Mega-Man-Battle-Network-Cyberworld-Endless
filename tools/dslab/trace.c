/* The engine's DS player (src/audio/ds_song.h, ds_effects.h) alone, a song
 * from its top or effects as they begin: what it gives the hardware each
 * tick, and the DS's own mix of it, for tools/dslab/check.py.
 *
 *   trace ROM PATCH WHAT TICKS REGISTERS MIX [MOMENTS [ANSWERS]]
 *
 * PATCH: dshost.cpp's. WHAT: a song's number, or "fx" and each effect's with
 * the tick it begins in: fx103@0,104@20.
 * MOMENTS: how many samples into each tick, from the first note's on, the
 * original told the hardware of each channel's rate, volume and pan, a byte
 * each: the mix follows it, where a run has them all at the tick's first.
 * ANSWERS: what its driver was told each tick of each channel's wave, a byte
 * each: 0 ended, 1 sounds, 2 not asked. The player takes them for its own.
 * Printed: how many were unlike its own where a wave ends in that tick, and
 * how many elsewhere */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ds_state.h"

#define TICK_CYCLES (64 * 2728 / 2)   /* of the sound unit's 16.76 MHz */

typedef struct {
	uint8_t on, start, pan, sound;   /* sound: its control's last byte as it starts: format, loop, duty */
	uint16_t volume, timer;
} Row;

static uint8_t sound_of(const DsChannel *c) {
	if (c->kind == DS_PULSE || c->kind == DS_NOISE) return 0x60 | (c->kind == DS_PULSE ? c->duty : 0);
	return 0x40 | (c->wave && c->wave[1] ? 0x08 : 0x10);
}

static int ends, others;

static void answer(DsVoice *v, bool sounds) {
	if (v->on == sounds) return;
	bool ending = v->on && v->kind == DS_WAVE && v->loop >= v->end && v->due + (int64_t)(v->end - v->at + (uint32_t)v->lead) * v->period <= TICK_CYCLES;
	++*(ending ? &ends : &others);
	v->on = sounds;
}

/* ---- what is played ---- */

static DsSong song;
static DsEffects effects;
static struct { int id, tick; } begun[DS_EFFECTS_MOST];
static int count;

static DsDriver *load(const char *what) {
	ds_out_init();
	if (what[0] != 'f') {
		ds_song_load(&song, atoi(what));
		return &song.driver;
	}
	ds_effects_clear_all(&effects);
	for (const char *at = what + 1; count < DS_EFFECTS_MOST && (at = strpbrk(at, "x,")); ++count)
		if (sscanf(++at, "%d@%d", &begun[count].id, &begun[count].tick) != 2) return NULL;
	return &effects.driver;
}

static void begin(int tick) {
	for (int i = 0; i < count; ++i)
		if (begun[i].tick == tick && ds_effect_has(begun[i].id)) ds_effect_load(&effects, begun[i].id);
}

/* ---- the mix with the original's moments ---- */

/* (of a sound that begins or is silenced the first is when it is, the second when the one before it ends) */
enum { RATE, LEVEL, SIDE, TOLD };
typedef uint8_t Moments[DS_CHANNELS][TOLD];

/* A channel before it was told of a tick, whether another sound is on it after, and what it was told then and now */
typedef struct {
	DsVoice was;
	bool anew;
	Row then, now;
} Told;

static void mix_tick(DsDriver *d, const Told *told, const Moments moments, int16_t (*out)[2], int n) {
	DsVoice after[DS_CHANNELS];
	int last = 0;
	for (int i = 0; i < DS_CHANNELS; ++i) {
		after[i] = d->channel[i].voice;
		d->channel[i].voice = told[i].was;
		for (int k = 0; k < TOLD; ++k) if (moments[i][k] > last) last = moments[i][k];
	}
	for (int at = 0; at <= last; ++at) {
		for (int i = 0; i < DS_CHANNELS; ++i) {
			DsVoice *v = &d->channel[i].voice;
			const uint8_t *moment = moments[i];
			const Row *rate = moment[RATE] <= at ? &told[i].now : &told[i].then, *level = moment[LEVEL] <= at ? &told[i].now : &told[i].then,
				*side = moment[SIDE] <= at ? &told[i].now : &told[i].then;
			if (told[i].anew) {
				if (moment[RATE] == at) *v = after[i];
				else if (moment[LEVEL] <= at && moment[RATE] > at) v->on = false;
				continue;
			}
			ds_voice_set(v, level->volume, rate->timer, side->pan);
		}
		ds_spu_mix(d, out + at, at < last ? 1 : n - at);
	}
}

#define MOST (1 << 16)       /* ticks */
static uint8_t answers[MOST][DS_CHANNELS];
static Moments moments[MOST];

static int given(const char *path, void *to, size_t each) {
	FILE *f = path ? fopen(path, "rb") : NULL;
	int n = f ? (int)fread(to, each, MOST, f) : 0;
	if (f) fclose(f);
	return n;
}

static uint8_t rom[BN5_DS_SIZE];

static bool cartridge(const char *path, const char *patch) {
	FILE *f = fopen(path, "rb"), *p = fopen(patch, "r");
	if (!f || !p || fread(rom, 1, sizeof rom, f) != sizeof rom) return false;
	unsigned at, byte;
	static char hex[4096];
	while (fscanf(p, "%x %4095s", &at, hex) == 2)
		for (const char *h = hex; h[0] && h[1] && at < sizeof rom && sscanf(h, "%2x", &byte) == 1; h += 2) rom[at++] = (uint8_t)byte;
	return !fclose(f) && !fclose(p) && rom_ds_songs_keep(rom + BN5_DS_SDAT, BN5_DS_SOUND_BYTES);
}

int main(int argc, char **argv) {
	if (argc < 7 || !cartridge(argv[1], argv[2])) return 2;
	FILE *registers = fopen(argv[5], "wb"), *mix = fopen(argv[6], "wb");
	if (!registers || !mix) return 2;
	int ticks = atoi(argv[4]), first = -1, timed = given(argc > 7 ? argv[7] : NULL, moments, sizeof *moments),
		known = given(argc > 8 ? argv[8] : NULL, answers, sizeof *answers);
	DsDriver *d = load(argv[3]);
	if (!d) return 2;
	static Told told[DS_CHANNELS];
	for (int n = 0; n < ticks; ++n) {
		Row row[DS_CHANNELS];
		for (int i = 0; i < DS_CHANNELS; ++i) {
			const DsChannel *c = &d->channel[i];
			row[i] = (Row){ .start = c->set && c->start, .sound = sound_of(c) };
			told[i] = (Told){ .was = c->voice, .anew = c->stop || row[i].start, .then = told[i].now };
			if (row[i].start && first < 0) first = n;
		}
		ds_channels_apply(d);
		for (int i = 0; i < DS_CHANNELS; ++i) {
			const DsChannel *c = &d->channel[i];
			row[i].on = c->voice.on;
			row[i].pan = c->side;
			row[i].volume = c->volume;
			row[i].timer = c->timer;
			told[i].now = row[i];
		}
		fwrite(row, sizeof row, 1, registers);
		begin(n);
		for (int i = 0; i < d->sequences; ++i) ds_seq_tick(d, &d->sequence[i]);
		int since = first >= 0 ? n - first : MOST;
		/* (the driver takes the original's word for the wave's end, the hardware plays it on to its own) */
		for (int i = 0; since < known && i < DS_CHANNELS; ++i)
			if (answers[since][i] < 2 && d->channel[i].active && !d->channel[i].start) answer(&d->channel[i].voice, answers[since][i]);
		ds_channels_tick(d);
		for (int i = 0; i < DS_CHANNELS; ++i) d->channel[i].voice.on = row[i].on;
		int16_t out[DS_BLOCK][2];
		int samples = n % 2 ? DS_BLOCK - 1 : DS_BLOCK;
		if (since < timed) mix_tick(d, told, moments[since], out, samples);
		else ds_spu_mix(d, out, samples);
		fwrite(out, sizeof *out, (size_t)samples, mix);
	}
	printf("%d %d\n", ends, others);
	return fclose(registers) || fclose(mix);
}

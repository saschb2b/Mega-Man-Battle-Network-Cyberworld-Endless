/* Double Team DS music for the two MP2K players. Only the two banks and
 * the SSEQ commands in A5TE, after SHA-1 verification. See docs/rom/bn5-ds.md. */
#include "rom_ds_music.h"

#include <stdlib.h>
#include <string.h>

#include "bn5_ds.h"
#include "bytes.h"

#define BUS 0x08000000u
#define TRACKS 8
#define SEQ_SIZE 11000
#define BRANCHES 512
#define PROGRAMS 128
#define VOICE 12

typedef struct {
	uint8_t *d;
	uint32_t next, sample;
	uint32_t pos[SEQ_SIZE], at[BRANCHES], target[BRANCHES];
	int branches;
	unsigned repeat, count;
} Music;

/* The SDAT's FAT, indexed by file number. */
static const uint8_t *sound_file(const uint8_t *sdat, unsigned id) {
	const uint8_t *fat = sdat + get32(sdat + 0x20);
	return sdat + get32(fat + 12 + 16 * id);
}

/* IMA ADPCM, low nibble first. */
static int decode(int sample, int *index, unsigned code) {
	static const int steps[] = {
		7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,
		143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,
		1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,
		7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767
	};
	static const int delta[] = { -1,-1,-1,-1,2,4,6,8 };
	int step = steps[*index], diff = step >> 3;
	if (code & 1) diff += step >> 2;
	if (code & 2) diff += step >> 1;
	if (code & 4) diff += step;
	*index += delta[code & 7];
	if (*index < 0) *index = 0;
	if (*index > 88) *index = 88;
	sample += code & 8 ? -diff : diff;
	return sample < -32767 ? -32767 : sample > 32767 ? 32767 : sample;
}

/* Signed 8-bit PCM. Average adjacent samples to fit the shared music
 * region, keeping loop points and tuning in the same units. */
static uint32_t wave(Music *m, const uint8_t *sw, int root) {
	unsigned rate = get16(sw + 2), loop = get16(sw + 6), words = loop + get32(sw + 8);
	unsigned stride = (rate + 2000) / 4000;
	if (sw[0] != 2 || !stride || words < 2 || sw[14] > 88) return 0;
	unsigned len = (words - 1) * 8 / stride;
	if (m->sample + len + 20 > BN5_DS_SAMPLES_END) return 0;
	uint32_t off = m->sample;
	m->sample += (len + 20) & ~3u;
	uint8_t *out = m->d + off;
	int index = sw[14], sample = (int16_t)get16(sw + 12);
	for (unsigned j = 0, k = 0; j < len; ++j) {
		int sum = 0;
		for (unsigned i = 0; i < stride; ++i, ++k) {
			sample = decode(sample, &index, (unsigned)sw[16 + k / 2] >> ((k & 1) * 4));
			sum += sample;
		}
		out[16 + j] = (uint8_t)(sum / (256 * (int)stride));
	}
	uint32_t pitch = rate * 1024 / stride;
	/* One semitone in Q16, with MP2K's middle C as the reference. */
	for (int k = root; k < 60; ++k) pitch = (uint32_t)(((uint64_t)pitch * 69433) >> 16);
	for (int k = root; k > 60; --k) pitch = (uint32_t)(((uint64_t)pitch * 61858) >> 16);
	put32(out + 4, pitch);
	put32(out + 12, len);
	if (sw[1] && loop) {
		unsigned start = (loop - 1) * 8 / stride;
		out[3] = 0x40;
		put32(out + 8, start);
		out[16 + len] = out[16 + start];
	}
	return BUS + off;
}

static bool instrument(Music *m, const uint8_t *waves, uint32_t *cache, const uint8_t *spec, uint8_t *voice, bool drum) {
	unsigned id = get16(spec);
	if (id >= get32(waves + 56) || id >= PROGRAMS) return false;
	if (!cache[id]) cache[id] = wave(m, waves + get32(waves + 60 + id * 4), spec[4]);
	if (!cache[id]) return false;
	voice[1] = spec[4];
	if (drum) voice[3] = (uint8_t)(128 + spec[9]);
	put32(voice + 4, cache[id]);
	voice[8] = (uint8_t)(1 + 2 * spec[5]);
	voice[9] = (uint8_t)(255 - spec[6] / 8);
	voice[10] = (uint8_t)(2 * spec[7]);
	voice[11] = (uint8_t)(254 - spec[8]);
	return true;
}

static uint32_t voices(Music *m, const uint8_t *bank, const uint8_t *waves) {
	uint32_t cache[PROGRAMS] = { 0 }, group = m->next;
	m->next += PROGRAMS * VOICE;
	for (unsigned i = 0; i < get32(bank + 56); ++i) {
		uint8_t *v = m->d + group + VOICE * i;
		const uint8_t *row = bank + 60 + 4 * i, *s = bank + get16(row + 1);
		if (row[0] == 1) {
			if (!instrument(m, waves, cache, s, v, false)) return 0;
		} else if (row[0] == 16) {
			v[0] = 0x80;
			put32(v + 4, BUS + m->next);
			/* Mark absent keys as silent sub-kits, including the initial key 0. */
			for (unsigned key = 0; key < PROGRAMS; ++key)
				if (key < s[0] || key > s[1]) m->d[m->next + key * VOICE] = 0x80;
			for (unsigned key = s[0]; key <= s[1]; ++key) {
				const uint8_t *spec = s + 4 + 12 * (key - s[0]);
				if (!instrument(m, waves, cache, spec, m->d + m->next + key * VOICE, true)) return 0;
			}
			m->next += PROGRAMS * VOICE;
		}
	}
	return BUS + group;
}

static unsigned variable(const uint8_t *s, unsigned *p) {
	unsigned n = 0, c;
	do {
		c = s[(*p)++];
		n = n * 128 + (c & 127);
	} while (c & 128);
	return n;
}

static void emit(Music *m, unsigned value) { m->d[m->next++] = (uint8_t)value; }

/* MP2K's waits and gates share the same 49 durations. */
static const unsigned ticks[] = { 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,
	28,30,32,36,40,42,44,48,52,54,56,60,64,66,68,72,76,78,80,84,88,90,92,96 };

static unsigned duration(unsigned n) {
	unsigned k = 48;
	while (ticks[k] > n) --k;
	return k;
}

static void event(Music *m, unsigned cmd, const uint8_t *s, unsigned *p) {
	unsigned velocity = cmd < 128 ? s[(*p)++] : 0;
	unsigned value = variable(s, p);
	if (cmd == 0x81) {
		emit(m, 0xbd);
		emit(m, value);
	} else if (cmd == 0x80) {
		for (unsigned n = (value + 1) / 2; n;) {
			unsigned k = duration(n);
			emit(m, 0x80 + k);
			n -= ticks[k];
		}
	} else {
		unsigned gate = value ? (value + 1) / 2 : 1, k = duration(gate);
		emit(m, 0xcf + k);
		emit(m, cmd);
		emit(m, velocity);
		if (gate > ticks[k]) emit(m, gate - ticks[k] > 127 ? 127 : gate - ticks[k]);
	}
}

static bool branch(Music *m, unsigned cmd, unsigned target) {
	if (m->branches == BRANCHES || target >= SEQ_SIZE) return false;
	emit(m, cmd);
	if (cmd == 0xb5) emit(m, m->count);
	m->at[m->branches] = m->next;
	m->target[m->branches++] = target;
	m->next += 4;
	return true;
}

static bool control(Music *m, unsigned cmd, const uint8_t *s, unsigned *p) {
	if (cmd == 0xff || cmd == 0xfd) {
		emit(m, cmd == 0xff ? 0xb1 : 0xb4);
		return true;
	}
	if (cmd == 0xfc) return branch(m, m->count ? 0xb5 : 0xb2, m->repeat);
	if (cmd == 0x94 || cmd == 0x95) {
		unsigned target = get32(s + *p) & 0xffffffu;
		*p += 3;
		return branch(m, cmd == 0x94 ? 0xb2 : 0xb3, target);
	}
	unsigned v = s[(*p)++];
	if (cmd >= 0xe0) v += 256u * s[(*p)++];
	switch (cmd) {
	case 0xc0: emit(m, 0xbf); emit(m, v); break;
	case 0xc1: emit(m, 0xbe); emit(m, v * 3 / 4); break;
	case 0xc4: emit(m, 0xc0); emit(m, (unsigned)(64 + (int8_t)v / 2)); break;
	case 0xc5: emit(m, 0xc1); emit(m, v); break;
	case 0xd4: m->repeat = *p; m->count = v; break;
	case 0xe1: emit(m, 0xbb); emit(m, v / 2); break;
	default: break;   /* DS controller changes with no MP2K equivalent */
	}
	return true;
}

static bool sequence(Music *m, const uint8_t *file, unsigned id, uint32_t group) {
	unsigned n = get32(file + 8) - 28, p = 3, starts[TRACKS], tracks = 1;
	const uint8_t *s = file + 28;
	if (n > SEQ_SIZE || s[0] != 0xfe) return false;
	while (s[p] == 0x93) {
		if (tracks < TRACKS) starts[tracks++] = get32(s + p + 1) >> 8;
		p += 5;
	}
	starts[0] = p;
	m->branches = 0;
	while (p < n) {
		if (m->next + 256 >= BN5_DS_SEQ_END) return false;
		m->pos[p] = BUS + m->next;
		unsigned cmd = s[p++];
		if (cmd < 128 && p + 2 > n) break;   /* word padding */
		if (cmd <= 0x81) event(m, cmd, s, &p);
		else if (!control(m, cmd, s, &p)) return false;
	}
	for (int i = 0; i < m->branches; ++i) put32(m->d + m->at[i], m->pos[m->target[i]]);
	m->next = (m->next + 3) & ~3u;
	uint8_t *header = m->d + m->next;
	header[0] = (uint8_t)tracks;
	put32(header + 4, group);
	for (unsigned i = 0; i < tracks; ++i) put32(header + 8 + 4 * i, m->pos[starts[i]]);
	put32(m->d + BN5_DS_SONGS + 8 * id, BUS + m->next);
	put32(m->d + BN5_DS_SONGS + 8 * id + 4, 31u * 0x10001u);
	m->next += 8 + 4 * tracks;
	return true;
}

bool rom_ds_music(uint8_t *view, const uint8_t *sdat) {
	Music *m = calloc(1, sizeof *m);
	if (!m) return false;
	m->d = view;
	m->next = BN5_DS_SONGS + 4096;
	m->sample = BN5_DS_SAMPLES;
	uint32_t band = voices(m, sound_file(sdat, 123), sound_file(sdat, 206));
	uint32_t credits = voices(m, sound_file(sdat, 124), sound_file(sdat, 207));
	bool ok = band && credits;
	for (unsigned i = 1; ok && i <= BN5_DS_LAST_MUSIC; ++i) {
		unsigned file = i == 10 ? 1 : i > 10 ? i - 1 : i;
		ok = sequence(m, sound_file(sdat, file), i, i == 29 ? credits : band);
	}
	free(m);
	return ok;
}

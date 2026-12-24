/* Double Team DS music and effects for both MP2K players, after SHA-1
 * verification. See docs/rom/bn5-ds.md. */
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

/* The SDAT's FAT, indexed by file number. The banks, then their wave
 * archives in the same order, then the stream. The last two are the music's. */
static const uint8_t *sound_file(const uint8_t *sdat, unsigned id) {
	const uint8_t *fat = sdat + get32(sdat + 0x20);
	return sdat + get32(fat + 12 + 16 * id);
}

/* IMA ADPCM's steps, each as the differences its nibbles 0 to 7 make: an
 * eighth of it, and a quarter, a half and all of it for a nibble's bits. */
#define N(s, bits) (((s) >> 3) + ((bits) & 1 ? (s) >> 2 : 0) + ((bits) & 2 ? (s) >> 1 : 0) + ((bits) & 4 ? (s) : 0))
#define S(s) { N(s, 0), N(s, 1), N(s, 2), N(s, 3), N(s, 4), N(s, 5), N(s, 6), N(s, 7) }
const uint16_t rom_ds_steps[89][8] = {
	S(7), S(8), S(9), S(10), S(11), S(12), S(13), S(14), S(16), S(17), S(19), S(21), S(23), S(25), S(28),
	S(31), S(34), S(37), S(41), S(45), S(50), S(55), S(60), S(66), S(73), S(80), S(88), S(97), S(107),
	S(118), S(130), S(143), S(157), S(173), S(190), S(209), S(230), S(253), S(279), S(307), S(337),
	S(371), S(408), S(449), S(494), S(544), S(598), S(658), S(724), S(796), S(876), S(963), S(1060),
	S(1166), S(1282), S(1411), S(1552), S(1707), S(1878), S(2066), S(2272), S(2499), S(2749), S(3024),
	S(3327), S(3660), S(4026), S(4428), S(4871), S(5358), S(5894), S(6484), S(7132), S(7845), S(8630),
	S(9493), S(10442), S(11487), S(12635), S(13899), S(15289), S(16818), S(18500), S(20350), S(22385),
	S(24623), S(27086), S(29794), S(32767)
};
#undef S
#undef N

typedef enum { MELODY, DRUM, EFFECT } WaveKind;

/* MP2K adds voices in signed bytes. An overflowing sum flips a peak
 * to the other sign. Keep unit gain up to the knee, then approach
 * the ceiling smoothly. See docs/multirom/music.md. */
static int music_peak(int sample) {
	enum { KNEE = 60, CEILING = 74, ROOM = CEILING - KNEE };
	int excess = abs(sample) - KNEE;
	if (excess <= 0) return sample;
	int span = ROOM + excess;
	int level = KNEE + (ROOM * excess + span / 2) / span;
	return sample < 0 ? -level : level;
}

/* Averaging and then interpolating the PCM rolls off the top of the
 * music twice. Compensate with a three-tap high shelf, once on import.
 * Keep both neighbours unfiltered, including the wrap at a loop. */
static void brighten(uint8_t *pcm, unsigned len, unsigned loop) {
	int prev = (int8_t)pcm[0], end = (int8_t)pcm[loop];
	for (unsigned i = 0; i < len; ++i) {
		int sample = (int8_t)pcm[i], next = i + 1 < len ? (int8_t)pcm[i + 1] : end;
		int out = sample + (2 * sample - prev - next) * 3 / 8;
		pcm[i] = (uint8_t)music_peak(out);
		prev = sample;
	}
}

/* Signed 8-bit PCM. Average adjacent samples to fit the shared music
 * region, keeping loop points and tuning in the same units. */
static uint32_t wave(Music *m, const uint8_t *sw, int root, WaveKind kind) {
	unsigned rate = get16(sw + 2), loop = get16(sw + 6), words = loop + get32(sw + 8);
	if (sw[0] != 2 || words < 2 || sw[14] > 88) return 0;
	/* Spend the spare space on attacks: up to 300 ms of percussion
	 * at about 10.5 kHz. Longer waves and effects keep the 4 kHz budget. */
	unsigned samples = (words - 1) * 8;
	unsigned hz = kind == DRUM && samples * 10 <= rate * 3 ? 10512 : 4000;
	unsigned stride = (rate + hz / 2) / hz;
	if (!stride) return 0;
	unsigned len = samples / stride;
	if (!len || m->sample + len + 20 > BN5_DS_SAMPLES_END) return 0;
	uint32_t off = m->sample;
	m->sample += (len + 20) & ~3u;
	uint8_t *out = m->d + off;
	int index = sw[14], sample = (int16_t)get16(sw + 12);
	for (unsigned j = 0, k = 0; j < len; ++j) {
		int sum = 0;
		for (unsigned i = 0; i < stride; ++i, ++k) {
			sample = rom_ds_adpcm(sample, &index, (unsigned)sw[16 + k / 2] >> ((k & 1) * 4));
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
	unsigned start = sw[1] && loop ? (loop - 1) * 8 / stride : len - 1;
	if (start >= len) return 0;
	if (kind != EFFECT) brighten(out + 16, len, start);
	if (sw[1] && loop) {
		out[3] = 0x40;
		put32(out + 8, start);
		out[16 + len] = out[16 + start];
	}
	return BUS + off;
}

static bool instrument(Music *m, const uint8_t *waves, uint32_t *cache, const uint8_t *spec, uint8_t *voice, WaveKind kind) {
	unsigned id = get16(spec);
	if (id >= get32(waves + 56) || id >= PROGRAMS) return false;
	if (!cache[id]) cache[id] = wave(m, waves + get32(waves + 60 + id * 4), spec[4], kind);
	if (!cache[id]) return false;
	voice[1] = spec[4];
	if (kind == DRUM) voice[3] = (uint8_t)(128 + spec[9]);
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
			if (!instrument(m, waves, cache, s, v, MELODY)) return 0;
		} else if (row[0] == 16) {
			v[0] = 0x80;
			put32(v + 4, BUS + m->next);
			/* Mark absent keys as silent sub-kits, including the initial key 0. */
			for (unsigned key = 0; key < PROGRAMS; ++key)
				if (key < s[0] || key > s[1]) m->d[m->next + key * VOICE] = 0x80;
			for (unsigned key = s[0]; key <= s[1]; ++key) {
				const uint8_t *spec = s + 4 + 12 * (key - s[0]);
				if (!instrument(m, waves, cache, spec, m->d + m->next + key * VOICE, DRUM)) return 0;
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

static void wait_ticks(Music *m, unsigned n) {
	while (n) {
		unsigned k = duration(n);
		emit(m, 0x80 + k);
		n -= ticks[k];
	}
}

static void note(Music *m, unsigned key, unsigned velocity, unsigned gate) {
	unsigned k = duration(gate);
	emit(m, 0xcf + k);
	emit(m, key);
	emit(m, velocity);
	if (gate > ticks[k]) emit(m, gate - ticks[k] > 127 ? 127 : gate - ticks[k]);
}

static void event(Music *m, unsigned cmd, const uint8_t *s, unsigned *p) {
	unsigned velocity = cmd < 128 ? s[(*p)++] : 0;
	unsigned value = variable(s, p);
	if (cmd == 0x81) {
		emit(m, 0xbd);
		emit(m, value);
	} else if (cmd == 0x80) wait_ticks(m, (value + 1) / 2);
	else note(m, cmd, velocity, value ? (value + 1) / 2 : 1);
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
	case 0xc1: emit(m, 0xbe); emit(m, v * 15 / 16); break;
	case 0xc4: emit(m, 0xc0); emit(m, (unsigned)(64 + (int8_t)v / 2)); break;
	case 0xc5: emit(m, 0xc1); emit(m, v); break;
	case 0xd4: m->repeat = *p; m->count = v; break;
	case 0xe1: emit(m, 0xbb); emit(m, v / 2); break;
	default: break;   /* DS controller changes with no MP2K equivalent */
	}
	return true;
}

static bool finish(Music *m, const unsigned *starts, unsigned tracks, unsigned id, uint32_t group, unsigned player, unsigned priority) {
	for (int i = 0; i < m->branches; ++i) put32(m->d + m->at[i], m->pos[m->target[i]]);
	m->next = (m->next + 3) & ~3u;
	uint8_t *header = m->d + m->next;
	header[0] = (uint8_t)tracks;
	header[2] = (uint8_t)priority;
	put32(header + 4, group);
	for (unsigned i = 0; i < tracks; ++i) put32(header + 8 + 4 * i, m->pos[starts[i]]);
	put32(m->d + BN5_DS_SONGS + 8 * id, BUS + m->next);
	put32(m->d + BN5_DS_SONGS + 8 * id + 4, player * 0x10001u);
	m->next += 8 + 4 * tracks;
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
	return finish(m, starts, tracks, id, group, 31, 0);
}

/* SSAR offsets are relative to the whole archive's command stream.
 * It numbers programs up to 418, with gaps. Assign compact MP2K numbers
 * to the 88 present in BANK_SE. Keep the primary music banks untouched. */
typedef struct {
	uint32_t group;
	uint8_t number[BN5_DS_SFX_LAST + 1];
} Effects;

/* The three-track jingle uses the same pulse program on all three
 * channels. MP2K assigns a PSG channel by voice type. Supply a separate
 * square voice per track, using wave RAM for the third. */
static void pulse(Music *m, uint8_t *voice, unsigned duty) {
	for (unsigned track = 0; track < 3; ++track, voice += VOICE) {
		voice[0] = (uint8_t)(track + 1);
		voice[1] = 60;
		voice[10] = 15;
		if (track < 2) voice[4] = duty < 2 ? (uint8_t)duty : duty == 3 ? 2 : 3;
		else {
			put32(voice + 4, BUS + m->next);
			for (unsigned i = 0; i < 16; ++i) emit(m, i < 2 * (duty + 1) ? 0xff : 0);
		}
	}
}

static bool effect_bank(Music *m, Effects *e, const uint8_t *bank, const uint8_t *waves) {
	uint32_t cache[PROGRAMS] = { 0 };
	unsigned count = get32(bank + 56), n = 0;
	if (count > sizeof e->number || m->next + PROGRAMS * VOICE + 7 * 16 > BN5_DS_SEQ_END) return false;
	e->group = BUS + m->next;
	uint8_t *group = m->d + m->next;
	m->next += PROGRAMS * VOICE;
	memset(e->number, 0xff, sizeof e->number);
	for (unsigned i = 0; i < count; ++i) {
		const uint8_t *row = bank + 60 + 4 * i, *s = bank + get16(row + 1);
		if (!row[0]) continue;
		unsigned add = row[0] == 2 ? 3 : 1;
		if (n + add > PROGRAMS) return false;
		e->number[i] = (uint8_t)n;
		uint8_t *v = group + VOICE * n;
		if (row[0] == 1) {
			if (!instrument(m, waves, cache, s, v, EFFECT)) return false;
		} else if (row[0] == 2) pulse(m, v, get16(s));
		else if (row[0] == 3) {
			v[0] = 4;
			v[1] = s[4];
			v[10] = 15;
		} else return false;
		n += add;
	}
	return true;
}

typedef struct {
	unsigned base, track, level, volume, expression, tempo;
	uint32_t selection;
	unsigned changes;
	const uint8_t *voice;
	bool wait;
} EffectTrack;

static void level(Music *m, const EffectTrack *t) {
	emit(m, 0xbe);
	emit(m, t->level * t->volume * t->expression / (127 * 127));
}

/* With note-wait set, the next event follows the gate implicitly.
 * Zero-length notes in these effects are samples. They play to the end
 * of the wave, or until explicitly stopped for the looping helicopter. */
static bool effect_note(Music *m, EffectTrack *t, unsigned key, const uint8_t *s, unsigned *p) {
	unsigned velocity = s[(*p)++], gate = (variable(s, p) + 1) / 2;
	if (!gate) {
		if (!t->voice || t->voice[0]) return false;
		const uint8_t *w = m->d + (get32(t->voice + 4) - BUS);
		if (w[3] & 0x40) {
			note(m, key, velocity, 0);
			uint32_t loop = BUS + m->next;
			wait_ticks(m, 96);
			emit(m, 0xb2);
			put32(m->d + m->next, loop);
			m->next += 4;
			return true;
		}
		uint32_t pitch = get32(w + 4);
		for (unsigned k = key; k < 60; ++k) pitch = (uint32_t)(((uint64_t)pitch * 61858) >> 16);
		for (unsigned k = key; k > 60; --k) pitch = (uint32_t)(((uint64_t)pitch * 69433) >> 16);
		gate = 1 + (unsigned)((uint64_t)get32(w + 12) * 1024 * t->tempo * 24 / (60 * pitch));
	}
	note(m, key, velocity, gate);
	if (t->wait) wait_ticks(m, gate);
	return true;
}

/* XCMD replaces one byte of the current tone's envelope. A PSG
 * attack, decay or release counts frames, with zero instantaneous. */
static void effect_envelope(Music *m, const EffectTrack *t, unsigned cmd, unsigned v) {
	unsigned value = cmd == 0xd2 ? v >> 3 : (127 - v) >> 4;
	if (cmd == 0xd1 && !value) value = 1;
	if (t->voice && !t->voice[0]) {
		/* DirectSound uses a gain increment for attack, multipliers for
		 * decay and release and an absolute sustain level. */
		unsigned pcm[] = { 1 + 2 * v, 255 - v / 8, 2 * v, 254 - v };
		value = pcm[cmd - 0xd0];
	}
	emit(m, 0xcd);
	emit(m, 4 + cmd - 0xd0);
	emit(m, value);
}

static bool effect_control(Music *m, EffectTrack *t, unsigned cmd, const uint8_t *s, unsigned *p) {
	unsigned v = s[*p];
	switch (cmd) {
	case 0x95: {
		unsigned target = get32(s + *p) & 0xffffffu;
		*p += 3;
		return branch(m, 0xb3, target - t->base);
	}
	case 0xc1: t->volume = v; level(m, t); break;
	case 0xc7: t->wait = v != 0; break;
	case 0xca: emit(m, 0xc4); emit(m, v); break;
	case 0xcb: emit(m, 0xc2); emit(m, v); break;
	case 0xd0: case 0xd1: case 0xd2: case 0xd3: effect_envelope(m, t, cmd, v); break;
	case 0xd5: t->expression = v; level(m, t); break;
	case 0xe0: emit(m, 0xc3); emit(m, v); ++*p; break;
	case 0xe1: t->tempo = get16(s + *p); return control(m, cmd, s, p);
	default: return control(m, cmd, s, p);
	}
	++*p;
	return true;
}

static bool effect_track(Music *m, const Effects *e, EffectTrack *t, const uint8_t *s, unsigned start, unsigned end) {
	t->volume = t->expression = 127;
	t->wait = true;
	level(m, t);
	if (!t->track) { emit(m, 0xbb); emit(m, t->tempo / 2); }
	unsigned p = start;
	while (p < end) {
		if (m->next + 256 >= BN5_DS_SEQ_END) return false;
		m->pos[p] = BUS + m->next;
		unsigned cmd = s[p++];
		if (cmd < 128) {
			if (!effect_note(m, t, cmd, s, &p)) return false;
		} else if (cmd == 0x81) {
			unsigned v = variable(s, &p);
			if (v >= sizeof e->number || e->number[v] >= PROGRAMS) return false;
			unsigned id = e->number[v];
			t->voice = m->d + (e->group - BUS) + VOICE * id;
			emit(m, 0xbd);
			t->selection = m->next;
			++t->changes;
			emit(m, id + (t->voice[0] == 1 ? t->track : 0));
		} else if (cmd == 0x80) event(m, cmd, s, &p);
		else if (!effect_control(m, t, cmd, s, &p)) return false;
	}
	return p == end;
}

static bool effect(Music *m, const Effects *e, const uint8_t *ssar, unsigned id, unsigned end) {
	const uint8_t *row = ssar + 32 + 12 * id;
	EffectTrack t = { .base = get32(row), .level = row[6], .tempo = 120 };
	const uint8_t *s = ssar + get32(ssar + 24) + t.base;
	unsigned p = s[0] == 0xfe ? 3 : 0, tracks = 1, starts[TRACKS + 1];
	if (end - t.base > SEQ_SIZE || get16(row + 4)) return false;
	while (s[p] == 0x93) {
		if (tracks == 3) return false;
		starts[tracks++] = (get32(s + p + 1) >> 8) - t.base;
		p += 5;
	}
	starts[0] = p;
	starts[tracks] = end - t.base;
	m->branches = 0;
	for (; t.track < tracks; ++t.track) {
		unsigned start = starts[t.track], limit = starts[t.track + 1];
		if (start >= limit || limit > end - t.base) return false;
		uint32_t at = BUS + m->next;
		if (!effect_track(m, e, &t, s, start, limit)) return false;
		m->pos[start] = at;
	}
	/* xsong copies the table through the highest selected program. Let
	 * a single voice be its own table so each copy costs just 12 bytes. */
	uint32_t group = e->group;
	if (t.changes == 1) {
		group += VOICE * m->d[t.selection];
		m->d[t.selection] = 0;
	}
	/* DS player 26's stereo sample needs two tracks. MP2K gives it one. */
	return finish(m, starts, tracks, id, group, tracks == 1 ? row[9] : 0, 2u * row[7]);
}

static bool effects(Music *m, const uint8_t *sdat, const RomDs *ds) {
	Effects e;
	const uint8_t *ssar = sound_file(sdat, BN5_DS_SFX_ARCHIVE);
	if (!effect_bank(m, &e, sound_file(sdat, BN5_DS_SFX_BANK), sound_file(sdat, BN5_DS_SFX_BANK + ds->banks))) return false;
	/* The next occupied row bounds this sequence, including any code
	 * called after its final track. Voice calls start at the next bank. */
	unsigned count = 0, prev = 0;
	for (unsigned i = BN5_DS_SFX_FIRST; i < get32(ssar + 28); ++i) {
		const uint8_t *row = ssar + 32 + 12 * i;
		if (get32(row) == UINT32_MAX) continue;
		if (prev && !effect(m, &e, ssar, prev, get32(row))) return false;
		if (get16(row + 4)) break;
		if (i > BN5_DS_SFX_LAST) return false;
		prev = i;
		++count;
	}
	return count == BN5_DS_SFX_COUNT;
}

/* DS-only recordings. The archive is still in the boot staging area.
 * Keep just the ranges and sequence timing. The Jukebox opens the
 * selected recording on demand. See docs/rom/bn5-ds.md. */
static DsCall calls[BN5_DS_JP_VOICE_COUNT];   /* the larger of the two editions */
static DsRecordings recordings;

const DsRecordings *rom_ds_recordings(void) { return &recordings; }

static bool call_note(DsNote *note, const uint8_t *sdat, const RomDs *ds, unsigned bank, unsigned program) {
	const uint8_t *b = sound_file(sdat, BN5_DS_SFX_BANK + bank);
	if (program >= get32(b + 56) || b[60 + 4 * program] != 1) return false;
	const uint8_t *p = b + get16(b + 61 + 4 * program);
	const uint8_t *waves = sound_file(sdat, BN5_DS_SFX_BANK + ds->banks + bank);
	if (get16(p + 2) || p[4] != 60 || get16(p) >= get32(waves + 56)) return false;
	const uint8_t *sw = waves + get32(waves + 60 + 4 * get16(p));
	unsigned bytes = 4 * (1 + get32(sw + 8));
	if (sw[0] != 2 || sw[1] || !get16(sw + 2) || get16(sw + 6) != 1 || bytes <= 4 || bytes > UINT16_MAX) return false;
	note->offset = ds->sdat + (uint32_t)(sw + 12 - sdat);
	note->bytes = (uint16_t)bytes;
	note->rate = get16(sw + 2);
	if (note->offset < recordings.voices.start) recordings.voices.start = note->offset;
	if (note->offset + bytes > recordings.voices.end) recordings.voices.end = note->offset + bytes;
	return true;
}

static bool index_calls(const uint8_t *sdat, const RomDs *ds) {
	const uint8_t *ssar = sound_file(sdat, BN5_DS_SFX_ARCHIVE);
	const uint8_t *stream = sdat + get32(sdat + 32) + 12 + 16 * (BN5_DS_SFX_BANK + 2 * ds->banks);
	recordings = (DsRecordings){ .voices.start = BN5_DS_SIZE };
	recordings.stream.start = ds->sdat + get32(stream);
	recordings.stream.end = recordings.stream.start + get32(stream + 4);
	unsigned count = 0;
	for (unsigned i = 0; i < get32(ssar + 28); ++i) {
		const uint8_t *row = ssar + 32 + 12 * i;
		unsigned bank = get16(row + 4);
		if (!bank || get32(row) == UINT32_MAX) continue;
		if (count >= BN5_DS_JP_VOICE_COUNT) return false;
		DsCall *call = &calls[count++];
		*call = (DsCall){ .row = (uint16_t)i, .volume = row[6] };
		const uint8_t *s = ssar + get32(ssar + 24) + get32(row);
		unsigned pos = 0;
		while (s[pos] != 0xff) {
			if (s[pos++] != 0x81 || call->count >= sizeof call->notes / sizeof *call->notes) return false;
			unsigned program = variable(s, &pos);
			DsNote *note = &call->notes[call->count++];
			if (s[pos++] != 60 || s[pos++] != 127 || !call_note(note, sdat, ds, bank, program)) return false;
			note->gate = (uint16_t)variable(s, &pos);
		}
		if (!call->count || call->notes[call->count - 1].gate) return false;
	}
	if (count != ds->calls) return false;
	recordings.calls = calls;
	recordings.count = (int)count;
	return true;
}

static uint32_t music_end = BN5_DS_SEQ_END;

uint32_t rom_ds_music_end(void) { return music_end; }

bool rom_ds_music(uint8_t *view, const uint8_t *sdat, const RomDs *ds) {
	Music *m = calloc(1, sizeof *m);
	if (!m) return false;
	m->d = view;
	m->next = BN5_DS_SONGS + 4096;
	m->sample = BN5_DS_SAMPLES;
	unsigned music = BN5_DS_SFX_BANK + ds->banks - 2, end = BN5_DS_SFX_BANK + 2 * ds->banks - 2;
	uint32_t band = voices(m, sound_file(sdat, music), sound_file(sdat, end));
	uint32_t credits = voices(m, sound_file(sdat, music + 1), sound_file(sdat, end + 1));
	bool ok = band && credits;
	for (unsigned i = 1; ok && i <= BN5_DS_LAST_MUSIC; ++i) {
		unsigned file = i == 10 ? 1 : i > 10 ? i - 1 : i;
		ok = sequence(m, sound_file(sdat, file), i, i == 29 ? credits : band);
	}
	if (ok) ok = effects(m, sdat, ds) && index_calls(sdat, ds);
	if (ok) music_end = (m->next + 15) & ~15u;
	free(m);
	return ok;
}

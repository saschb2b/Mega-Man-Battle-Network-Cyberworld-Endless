/* Double Team DS voice calls and stereo stream, played directly from
 * the cartridge. See docs/rom/bn5-ds.md, The DS sound test. */
#include "ds_clips.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bytes.h"
#include "rom.h"
#include "rom_ds_music.h"
#include "rom_file.h"

#define OUTPUT_HZ 48000u
#define TICK_FRAMES (OUTPUT_HZ / 96u)  /* default 120 bpm, 48 ticks per beat */

/* The selected compressed recording. In a ZIP seeking to another
 * recording requires inflating from the beginning. Keep the range of
 * voices together there while the player browses them. */
static struct {
	uint8_t *data;
	DsSpan span;
} window;

static void receive(void *ctx, const uint8_t *data, size_t n) {
	uint32_t *offset = ctx, end = *offset + (uint32_t)n;
	uint32_t lo = *offset > window.span.start ? *offset : window.span.start;
	uint32_t hi = end < window.span.end ? end : window.span.end;
	if (lo < hi) memcpy(window.data + (lo - window.span.start), data + (lo - *offset), hi - lo);
	*offset = end;
}

static DsSpan call_span(const DsCall *call) {
	DsSpan span = { BN5_DS_SIZE, 0 };
	for (int k = 0; k < call->count; ++k) {
		const DsNote *note = &call->notes[k];
		if (note->offset < span.start) span.start = note->offset;
		if (note->offset + note->bytes > span.end) span.end = note->offset + note->bytes;
	}
	return span;
}

static bool load(const DsRecordings *index, const DsCall *call) {
	const char *path = XR[XROM_BN5_DS_US].path;
	bool zip = rom_file_zipped(path);
	DsSpan span = !call ? index->stream : zip ? index->voices : call_span(call);
	if (span.start >= span.end || span.end > BN5_DS_SIZE) return false;
	if (window.data && window.span.start <= span.start && window.span.end >= span.end) return true;
	free(window.data);
	size_t n = span.end - span.start;
	window.span = span;
	window.data = malloc(n);
	if (!window.data) return false;
	if (zip) {
		uint32_t offset = 0;
		return rom_file_chunks(path, BN5_DS_SIZE, receive, &offset);
	}
	FILE *file = fopen(path, "rb");
	if (!file) return false;
	bool ok = !fseek(file, (long)span.start, SEEK_SET) && fread(window.data, 1, n, file) == n;
	fclose(file);
	return ok;
}

/* Each block has a fresh predictor and step index per channel. The
 * stereo stream alternates blocks of left and right channel data. */
typedef struct {
	const uint8_t *data;
	int index, sample;
} Channel;

typedef struct {
	const uint8_t *block;
	unsigned rate, blocks, bytes, samples, last_bytes, last_samples;
	unsigned nibble, phase;
	bool stereo;
	Channel side[2];
	int previous[2];
} Wave;

static struct {
	Wave wave;
	const DsCall *call;
	unsigned note, wait;
	int volume;
	bool playing;
	uint8_t peak[2];
} clip;

static bool stream(Wave *w) {
	const uint8_t *s = window.data;
	unsigned n = window.span.end - window.span.start;
	if (n < 104 || memcmp(s, "STRM", 4) || get32(s + 8) != n || memcmp(s + 16, "HEAD", 4) ||
		s[24] != 2 || s[25] || s[26] != 2 || get32(s + 40) != 104 || memcmp(s + 96, "DATA", 4)) return false;
	*w = (Wave){ .block = s + 104, .stereo = true, .rate = get16(s + 28),
		.blocks = get32(s + 44), .bytes = get32(s + 48), .samples = get32(s + 52),
		.last_bytes = get32(s + 56), .last_samples = get32(s + 60) };
	if (!w->rate || w->rate > OUTPUT_HZ || !w->blocks || w->bytes < 5 || w->bytes > n ||
		w->last_bytes < 5 || w->last_bytes > w->bytes || !w->last_samples) return false;
	uint64_t blocks = w->blocks - 1;
	return (blocks * w->bytes + w->last_bytes) * 2 <= n - 104 &&
		w->samples == (w->bytes - 4) * 2 && w->last_samples <= (w->last_bytes - 4) * 2 &&
		blocks * w->samples + w->last_samples == get32(s + 36);
}

static void next_note(void) {
	const DsNote *note = &clip.call->notes[clip.note++];
	clip.wait = note->gate * TICK_FRAMES;
	clip.wave = (Wave){ .block = window.data + (note->offset - window.span.start),
		.rate = note->rate, .blocks = 1,
		.last_bytes = note->bytes, .last_samples = (note->bytes - 4u) * 2 };
}

static unsigned channels(const Wave *w) { return w->stereo ? 2u : 1u; }

static void block_start(Wave *w) {
	if (w->blocks == 1) {
		w->bytes = w->last_bytes;
		w->samples = w->last_samples;
	}
	w->nibble = 0;
	for (unsigned k = 0; k < channels(w); ++k) {
		const uint8_t *p = w->block + k * w->bytes;
		w->side[k] = (Channel){ p + 4, p[2], (int16_t)get16(p) };
		if (p[2] > 88) { clip.playing = false; return; }
	}
}

/* Interpolate on the device clock. Preserve the fractional position at
 * STRM block boundaries, including the shorter, odd-length last pair. */
static void step(Wave *w) {
	for (unsigned k = 0; k < channels(w); ++k) {
		Channel *c = &w->side[k];
		unsigned code = c->data[w->nibble / 2] >> ((w->nibble & 1) * 4);
		w->previous[k] = c->sample;
		c->sample = rom_ds_adpcm(c->sample, &c->index, code);
	}
	++w->nibble;
}

static void pcm(Wave *w, int frame[2]) {
	if (!w->nibble) {
		block_start(w);
		if (!clip.playing) return;
		step(w);
	}
	for (unsigned k = 0; k < channels(w); ++k)
		frame[k] = (w->previous[k] * (int)(OUTPUT_HZ - w->phase) + w->side[k].sample * (int)w->phase) / (int)OUTPUT_HZ;
	if (!w->stereo) frame[1] = frame[0];
	w->phase += w->rate;
	if (w->phase < OUTPUT_HZ) return;
	w->phase -= OUTPUT_HZ;
	if (w->nibble < w->samples) step(w);
	else if (--w->blocks) {
		w->block += w->bytes * channels(w);
		w->nibble = 0;
	}
}

void ds_clip_stop(void) {
	memset(&clip, 0, sizeof clip);
	free(window.data);
	window.data = NULL;
}

bool ds_clip_start(int id) {
	const DsRecordings *index = rom_ds_recordings();
	memset(&clip, 0, sizeof clip);
	if ((unsigned)id > DS_CLIP_CALLS || !index->calls) return false;
	clip.call = id ? &index->calls[id - 1] : NULL;
	if (!load(index, clip.call) || (!id && !stream(&clip.wave))) {
		ds_clip_stop();
		return false;
	}
	if (id) next_note();
	clip.volume = id ? clip.call->volume : 127;
	clip.playing = true;
	return true;
}

bool ds_clip_playing(uint8_t levels[2]) {
	if (levels) {
		memcpy(levels, clip.peak, sizeof clip.peak);
		memset(clip.peak, 0, sizeof clip.peak);
	}
	return clip.playing;
}

void ds_clip_mix(int16_t *out, int frames, int level) {
	int gain = clip.volume * level / 127;
	for (int i = 0; i < frames && clip.playing; ++i) {
		int frame[2] = { 0 };
		if (clip.wave.blocks) pcm(&clip.wave, frame);
		for (int k = 0; k < 2; ++k) {
			int amp = abs(frame[k]) / 128;
			if (amp > clip.peak[k]) clip.peak[k] = (uint8_t)(amp > 255 ? 255 : amp);
			int v = out[i * 2 + k] + frame[k] * gain / 256;
			out[i * 2 + k] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
		}
		if (clip.wait) {
			if (!--clip.wait && clip.note < clip.call->count) next_note();
		} else if (!clip.wave.blocks) clip.playing = false;
	}
}

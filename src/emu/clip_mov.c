#include "clip_mov.h"

#include "battle_tape.h"
#if CW_BATTLE_CLIPS
#include <stdlib.h>
#include <string.h>

#include "clip_aac.h"
#include "emu.h"

typedef struct {
	uint32_t offset, size, samples;
	bool key;
} Chunk;

struct ClipMov {
	FILE *file;
	ClipAac *aac;
	bool error;
	uint32_t mdat, duration, count, keys, room;
	Chunk pending, *chunks;
	uint8_t sps[256], pps[256];
	unsigned nsps, npps;
};

static void bytes(ClipMov *m, const void *p, size_t n) {
	if (!m->error && fwrite(p, 1, n, m->file) != n) m->error = true;
}

static void zeros(ClipMov *m, unsigned n) {
	static const uint8_t pad[32] = {0};
	bytes(m, pad, n);
}

static void put16(ClipMov *m, unsigned v) {
	uint8_t b[2] = { v >> 8, v };
	bytes(m, b, sizeof b);
}

static void put32(ClipMov *m, uint32_t v) {
	uint8_t b[4] = { v >> 24, v >> 16, v >> 8, v };
	bytes(m, b, sizeof b);
}

static uint32_t position(ClipMov *m) {
	long p = ftell(m->file);
	if (p < 0 || (uint64_t)p > UINT32_MAX) m->error = true;
	return (uint32_t)p;
}

static uint32_t atom(ClipMov *m, const char *name) {
	uint32_t start = position(m);
	put32(m, 0);
	bytes(m, name, 4);
	return start;
}

static void done(ClipMov *m, uint32_t start) {
	uint32_t end = position(m);
	if (m->error || fseek(m->file, start, SEEK_SET)) { m->error = true; return; }
	put32(m, end - start);
	if (fseek(m->file, end, SEEK_SET)) m->error = true;
}

ClipMov *clip_mov_open(FILE *file, bool compress) {
	ClipMov *m = calloc(1, sizeof *m);
	if (!m) return NULL;
	m->file = file;
	if (compress) m->aac = clip_aac_open(file);
	put32(m, 20);
	bytes(m, "ftypqt  ", 8);
	put32(m, 0x200);
	bytes(m, "qt  ", 4);
	m->mdat = atom(m, "mdat");
	m->pending.offset = position(m);
	return m;
}

/* The encoder supplies escaped NALs without start codes. avc1 stores
 * the parameter sets once in avcC, and length-prefixes the slices. */
void clip_mov_nal(const unsigned char *data, int n, void *token) {
	ClipMov *m = token;
	if (n < 1) { m->error = true; return; }
	unsigned type = data[0] & 31;
	if (type == 7 || type == 8) {
		if ((unsigned)n > sizeof m->sps) { m->error = true; return; }
		if (type == 7) { memcpy(m->sps, data, n); m->nsps = n; }
		else { memcpy(m->pps, data, n); m->npps = n; }
		return;
	}
	if (type == 5) m->pending.key = true;
	put32(m, n);
	bytes(m, data, n);
}

bool clip_mov_audio(ClipMov *m, const int16_t *audio, unsigned samples) {
	if (m->error || !samples || m->nsps < 4 || !m->npps) return false;
	if (m->count == m->room) {
		unsigned room = m->room ? 2 * m->room : 1024;
		Chunk *p = realloc(m->chunks, room * sizeof *p);
		if (!p) return false;
		m->chunks = p;
		m->room = room;
	}
	m->pending.size = position(m) - m->pending.offset;
	if (!m->pending.size) return false;
	m->pending.samples = samples;
	m->keys += m->pending.key;
	m->chunks[m->count++] = m->pending;
	m->duration += samples;
	if (m->aac) {
		if (!clip_aac_write(m->aac, audio, samples)) return false;
	} else bytes(m, audio, samples * 2 * sizeof *audio);
	m->pending = (Chunk){ .offset = position(m) };
	return !m->error && !ferror(m->file);
}

/* MPEG-4 Elementary Stream descriptor for AAC-LC. All lengths fit in
 * one byte, including the codec's short AudioSpecificConfig (tag 5). */
static void aac_description(ClipMov *m) {
	unsigned n = m->aac->config_size;
	uint32_t esds = atom(m, "esds");
	put32(m, 0);
	const uint8_t head[] = {
		3, 23 + n, 0, 2, 0,                /* stream 2 */
		4, 15 + n, 0x40, 0x15, 0, 8, 0,    /* MPEG-4 audio */
	};
	bytes(m, head, sizeof head);
	put32(m, CLIP_AAC_RATE);
	put32(m, CLIP_AAC_RATE);
	put16(m, 0x500 | n);
	bytes(m, m->aac->config, n);
	bytes(m, "\6\1\2", 3);
	done(m, esds);
}

static void description(ClipMov *m, bool sound) {
	uint32_t stsd = atom(m, "stsd");
	put32(m, 0);
	put32(m, 1);
	uint32_t entry = atom(m, !sound ? "avc1" : m->aac ? "mp4a" : "sowt");
	zeros(m, 6);
	put16(m, 1);
	if (sound) {
		zeros(m, 8);
		put16(m, 2);
		put16(m, 16);
		put32(m, 0);
		put32(m, CLIP_RATE << 16);
		if (m->aac) aac_description(m);
	} else {
		zeros(m, 16);
		put16(m, EMU_W);
		put16(m, EMU_H);
		put32(m, 72 << 16);
		put32(m, 72 << 16);
		put32(m, 0);
		put16(m, 1);
		zeros(m, 32);
		put16(m, 24);
		put16(m, 0xffff);
		uint32_t avcc = atom(m, "avcC");
		bytes(m, "\1", 1);
		bytes(m, m->sps + 1, 3);
		put16(m, 0xffe1);
		put16(m, m->nsps);
		bytes(m, m->sps, m->nsps);
		bytes(m, "\1", 1);
		put16(m, m->npps);
		bytes(m, m->pps, m->npps);
		done(m, avcc);
	}
	done(m, entry);
	done(m, stsd);
}

static uint32_t table(ClipMov *m, const char *name, uint32_t count) {
	uint32_t start = atom(m, name);
	put32(m, 0);
	put32(m, count);
	return start;
}

/* PCM shares picture boundaries. AVC and AAC each use a single
 * compressed sample per chunk, indexed separately in the file. */
static void chunks(ClipMov *m, bool sound) {
	const ClipAac *a = sound ? m->aac : NULL;
	bool pcm = sound && !a;
	unsigned count = a ? a->count : m->count;
	uint32_t t = table(m, "stsc", pcm ? count : 1);
	for (unsigned i = 0; i < (pcm ? count : 1); ++i) {
		put32(m, i + 1);
		put32(m, pcm ? m->chunks[i].samples : 1);
		put32(m, 1);
	}
	done(m, t);
	t = table(m, "stsz", pcm ? 4 : 0);
	put32(m, pcm ? m->duration : count);
	if (!pcm)
		for (unsigned i = 0; i < count; ++i) put32(m, a ? a->packets[i].size : m->chunks[i].size);
	done(m, t);
	t = table(m, "stco", count);
	for (unsigned i = 0; i < count; ++i) {
		if (a) put32(m, a->packets[i].offset);
		else put32(m, m->chunks[i].offset + (pcm ? m->chunks[i].size : 0));
	}
	done(m, t);
}

/* Picture durations always count the original stereo samples. */
static void samples(ClipMov *m, bool sound) {
	uint32_t stbl = atom(m, "stbl");
	description(m, sound);
	uint32_t t = table(m, "stts", sound ? 1 : m->count);
	if (sound) {
		put32(m, m->aac ? m->aac->count : m->duration);
		put32(m, m->aac ? CLIP_AAC_FRAME : 1);
	} else for (unsigned i = 0; i < m->count; ++i) {
		put32(m, 1);
		put32(m, m->chunks[i].samples);
	}
	done(m, t);
	if (!sound) {
		t = table(m, "stss", m->keys);
		for (unsigned i = 0; i < m->count; ++i)
			if (m->chunks[i].key) put32(m, i + 1);
		done(m, t);
	}
	chunks(m, sound);
	done(m, stbl);
}

static void matrix(ClipMov *m) {
	for (unsigned i = 0; i < 9; ++i)
		put32(m, i == 8 ? 0x40000000 : i % 4 == 0 ? 0x10000 : 0);
}

static void track(ClipMov *m, bool sound) {
	uint32_t trak = atom(m, "trak");
	uint32_t tkhd = atom(m, "tkhd");
	put32(m, 7);
	zeros(m, 8);
	put32(m, sound ? 2 : 1);
	put32(m, 0);
	put32(m, m->duration);
	zeros(m, 12);
	put16(m, sound ? 256 : 0);
	put16(m, 0);
	matrix(m);
	put32(m, sound ? 0 : EMU_W << 16);
	put32(m, sound ? 0 : EMU_H << 16);
	done(m, tkhd);
	const ClipAac *a = sound ? m->aac : NULL;
	if (a) {
		/* Present exactly the original PCM interval, omitting priming
		 * and the padding in the final AAC packet. */
		uint32_t edts = atom(m, "edts");
		uint32_t elst = table(m, "elst", 1);
		put32(m, m->duration);
		put32(m, a->delay);
		put32(m, 65536);
		done(m, elst);
		done(m, edts);
	}
	uint32_t mdia = atom(m, "mdia");
	uint32_t mdhd = atom(m, "mdhd");
	zeros(m, 12);
	put32(m, CLIP_RATE);
	put32(m, a ? a->count * CLIP_AAC_FRAME : m->duration);
	put32(m, 0);
	done(m, mdhd);
	uint32_t hdlr = atom(m, "hdlr");
	put32(m, 0);
	bytes(m, sound ? "mhlrsoun" : "mhlrvide", 8);
	zeros(m, 13);
	done(m, hdlr);
	uint32_t minf = atom(m, "minf");
	uint32_t header = atom(m, sound ? "smhd" : "vmhd");
	put32(m, sound ? 0 : 1);
	zeros(m, sound ? 4 : 8);
	done(m, header);
	uint32_t dinf = atom(m, "dinf");
	uint32_t dref = table(m, "dref", 1);
	uint32_t url = atom(m, "url ");
	put32(m, 1);
	done(m, url);
	done(m, dref);
	done(m, dinf);
	samples(m, sound);
	done(m, minf);
	done(m, mdia);
	done(m, trak);
}

bool clip_mov_end(ClipMov *m, bool keep) {
	if (keep && m->aac && !clip_aac_finish(m->aac)) keep = false;
	if (keep && m->count && !m->error) {
		done(m, m->mdat);
		uint32_t moov = atom(m, "moov");
		uint32_t mvhd = atom(m, "mvhd");
		zeros(m, 12);
		put32(m, CLIP_RATE);
		put32(m, m->duration);
		put32(m, 65536);
		put16(m, 256);
		zeros(m, 10);
		matrix(m);
		zeros(m, 24);
		put32(m, 3);
		done(m, mvhd);
		track(m, false);
		track(m, true);
		done(m, moov);
	}
	bool ok = keep && m->count && !m->error && !ferror(m->file);
	clip_aac_free(m->aac);
	free(m->chunks);
	free(m);
	return ok;
}
#endif

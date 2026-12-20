#include "clip_aac.h"

#ifdef __ANDROID__
#include <media/NdkMediaCodec.h>
#include <stdlib.h>
#include <string.h>

#include "clip_mov.h"

typedef struct {
	ClipAac index;
	AMediaCodec *codec;
	FILE *file;
	unsigned room, sent, filled;
	int16_t pcm[CLIP_AAC_FRAME * 2];
	bool ended;
} Encoder;

void clip_aac_free(ClipAac *a) {
	if (!a) return;
	Encoder *e = (Encoder *)a;
	AMediaCodec_stop(e->codec);
	AMediaCodec_delete(e->codec);
	free(a->packets);
	free(e);
}

ClipAac *clip_aac_open(FILE *file) {
	const char *mime = "audio/mp4a-latm";
	Encoder *e = calloc(1, sizeof *e);
	if (!e) return NULL;
	e->file = file;
	/* Android's software AAC-LC encoder primes two packets but can
	 * omit encoder-delay. Prefer the codec's value when available. */
	e->index.delay = 2 * CLIP_AAC_FRAME;
	e->codec = AMediaCodec_createEncoderByType(mime);
	if (!e->codec) { free(e); return NULL; }
	AMediaFormat *f = AMediaFormat_new();
	if (!f) { clip_aac_free(&e->index); return NULL; }
	AMediaFormat_setString(f, AMEDIAFORMAT_KEY_MIME, mime);
	AMediaFormat_setInt32(f, AMEDIAFORMAT_KEY_AAC_PROFILE, 2);  /* AAC-LC */
	AMediaFormat_setInt32(f, AMEDIAFORMAT_KEY_SAMPLE_RATE, CLIP_RATE);
	AMediaFormat_setInt32(f, AMEDIAFORMAT_KEY_CHANNEL_COUNT, 2);
	AMediaFormat_setInt32(f, AMEDIAFORMAT_KEY_BIT_RATE, CLIP_AAC_RATE);
	media_status_t status = AMediaCodec_configure(e->codec, f, NULL, NULL, AMEDIACODEC_CONFIGURE_FLAG_ENCODE);
	AMediaFormat_delete(f);
	if (status != AMEDIA_OK || AMediaCodec_start(e->codec) != AMEDIA_OK) {
		clip_aac_free(&e->index);
		return NULL;
	}
	return &e->index;
}

static bool packet(Encoder *e, const uint8_t *data, unsigned size) {
	ClipAac *a = &e->index;
	if (a->count == e->room) {
		unsigned room = e->room ? e->room * 2 : 256;
		ClipPacket *p = realloc(a->packets, room * sizeof *p);
		if (!p) return false;
		e->room = room;
		a->packets = p;
	}
	long pos = ftell(e->file);
	if (pos < 0 || (uint64_t)pos > UINT32_MAX || fwrite(data, 1, size, e->file) != size) return false;
	a->packets[a->count++] = (ClipPacket){ (uint32_t)pos, size };
	return true;
}

static bool config(ClipAac *a, const void *data, size_t size) {
	if (!size || size > sizeof a->config) return false;
	memcpy(a->config, data, size);
	a->config_size = (unsigned)size;
	return true;
}

static bool output_format(Encoder *e) {
	AMediaFormat *f = AMediaCodec_getOutputFormat(e->codec);
	if (!f) return false;
	void *data;
	size_t size;
	int32_t delay;
	bool ok = !AMediaFormat_getBuffer(f, "csd-0", &data, &size) || config(&e->index, data, size);
	if (AMediaFormat_getInt32(f, "encoder-delay", &delay) && delay > 0) e->index.delay = (unsigned)delay;
	AMediaFormat_delete(f);
	return ok && e->index.delay <= 4 * CLIP_AAC_FRAME;
}

/* NDK output starts at the returned pointer. BufferInfo.offset is
 * unreliable through API 35. Only BufferInfo.size counts the payload. */
static bool output(Encoder *e, size_t i, const AMediaCodecBufferInfo *info) {
	if (info->size <= 0) return info->size == 0;
	size_t capacity;
	uint8_t *p = AMediaCodec_getOutputBuffer(e->codec, i, &capacity);
	if (!p || (size_t)info->size > capacity) return false;
	if (info->flags & AMEDIACODEC_BUFFER_FLAG_CODEC_CONFIG)
		return config(&e->index, p, (size_t)info->size);
	return packet(e, p, (unsigned)info->size);
}

/* Return each output buffer before asking for more input. Bound the
 * wait at shutdown so an encoder failure cannot trap the player here. */
static bool drain(Encoder *e, bool finish) {
	while (!e->ended) {
		AMediaCodecBufferInfo info;
		ssize_t i = AMediaCodec_dequeueOutputBuffer(e->codec, &info, finish ? 500000 : 0);
		if (i == AMEDIACODEC_INFO_TRY_AGAIN_LATER) return !finish;
		if (i == AMEDIACODEC_INFO_OUTPUT_BUFFERS_CHANGED) continue;
		if (i == AMEDIACODEC_INFO_OUTPUT_FORMAT_CHANGED) {
			if (!output_format(e)) return false;
			continue;
		}
		if (i < 0) return false;
		bool ok = output(e, (size_t)i, &info);
		if (AMediaCodec_releaseOutputBuffer(e->codec, (size_t)i, false) != AMEDIA_OK || !ok) return false;
		e->ended = (info.flags & AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM) != 0;
	}
	return finish;
}

static bool feed(Encoder *e, bool finish) {
	for (int attempt = 0; attempt < 50; ++attempt) {
		if (!drain(e, false)) return false;
		ssize_t i = AMediaCodec_dequeueInputBuffer(e->codec, 10000);
		if (i == AMEDIACODEC_INFO_TRY_AGAIN_LATER) continue;
		if (i < 0) return false;
		size_t room;
		uint8_t *p = AMediaCodec_getInputBuffer(e->codec, (size_t)i, &room);
		size_t bytes = finish ? 0 : sizeof e->pcm;
		if (!p || room < bytes) return false;
		if (bytes) memcpy(p, e->pcm, bytes);
		uint64_t stamp = (uint64_t)e->sent * 1000000 / CLIP_RATE;
		unsigned flags = finish ? AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM : 0;
		if (AMediaCodec_queueInputBuffer(e->codec, (size_t)i, 0, bytes, stamp, flags) != AMEDIA_OK) return false;
		if (!finish) e->sent += CLIP_AAC_FRAME;
		e->filled = 0;
		return true;
	}
	return false;
}

/* Two GBA frames rarely make exactly one AAC packet. Queue whole
 * packets so small fragments cannot get lost at input boundaries. */
bool clip_aac_write(ClipAac *a, const int16_t *pcm, unsigned samples) {
	Encoder *e = (Encoder *)a;
	while (samples) {
		unsigned n = CLIP_AAC_FRAME - e->filled;
		if (n > samples) n = samples;
		memcpy(e->pcm + 2 * e->filled, pcm, 2 * n * sizeof *pcm);
		e->filled += n;
		if (e->filled == CLIP_AAC_FRAME && !feed(e, false)) return false;
		samples -= n;
		pcm += 2 * n;
	}
	return true;
}

bool clip_aac_finish(ClipAac *a) {
	Encoder *e = (Encoder *)a;
	/* Some encoders drop a partial packet at EOS. Pad through the
	 * last audible sample and let the movie trim both ends. */
	unsigned samples = e->sent + e->filled;
	while (e->sent < samples + a->delay) {
		memset(e->pcm + 2 * e->filled, 0, 2 * (CLIP_AAC_FRAME - e->filled) * sizeof *e->pcm);
		if (!feed(e, false)) return false;
	}
	if (!feed(e, true) || !drain(e, true) || !a->config_size) return false;
	unsigned needed = (samples + a->delay + CLIP_AAC_FRAME - 1) / CLIP_AAC_FRAME;
	if (a->count < needed) return false;
	a->count = needed;
	return true;
}

#else
ClipAac *clip_aac_open(FILE *file) { return NULL; }
bool clip_aac_write(ClipAac *a, const int16_t *pcm, unsigned samples) { return false; }
bool clip_aac_finish(ClipAac *a) { return false; }
void clip_aac_free(ClipAac *a) {}
#endif

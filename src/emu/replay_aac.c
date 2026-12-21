#include "replay_aac.h"
#ifdef __ANDROID__
#include <media/NdkMediaCodec.h>
#include <stdlib.h>
#include <string.h>
#include "clip_aac.h"
#include "clip_mov.h"

struct ReplayAac {
	AMediaCodec *codec;
	unsigned sent, skip;
	bool ended;
};

void replay_aac_close(ReplayAac *a) {
	if (!a) return;
	if (a->codec) {
		AMediaCodec_stop(a->codec);
		AMediaCodec_delete(a->codec);
	}
	free(a);
}

ReplayAac *replay_aac_open(const uint8_t *config, unsigned n, unsigned delay) {
	if (n < 2 || n > 32 || delay > 4 * CLIP_AAC_FRAME) return NULL;
	const char *mime = "audio/mp4a-latm";
	ReplayAac *a = calloc(1, sizeof *a);
	if (!a) return NULL;
	a->skip = delay;
	a->codec = AMediaCodec_createDecoderByType(mime);
	AMediaFormat *f = AMediaFormat_new();
	if (!f) { replay_aac_close(a); return NULL; }
	AMediaFormat_setString(f, AMEDIAFORMAT_KEY_MIME, mime);
	AMediaFormat_setInt32(f, AMEDIAFORMAT_KEY_SAMPLE_RATE, CLIP_RATE);
	AMediaFormat_setInt32(f, AMEDIAFORMAT_KEY_CHANNEL_COUNT, 2);
	AMediaFormat_setBuffer(f, "csd-0", config, n);
	bool ok = a->codec && AMediaCodec_configure(a->codec, f, NULL, NULL, 0) == AMEDIA_OK;
	AMediaFormat_delete(f);
	if (ok && AMediaCodec_start(a->codec) == AMEDIA_OK) return a;
	replay_aac_close(a);
	return NULL;
}

static bool feed(ReplayAac *a, ReplayPacket packet, void *context) {
	ssize_t i = AMediaCodec_dequeueInputBuffer(a->codec, 0);
	if (i == AMEDIACODEC_INFO_TRY_AGAIN_LATER) return true;
	if (i < 0) return false;
	size_t room;
	uint8_t *p = AMediaCodec_getInputBuffer(a->codec, (size_t)i, &room);
	if (!p) return false;
	int n = packet(context, p, room);
	if (n < 0) return false;
	a->ended = n == 0;
	uint64_t stamp = (uint64_t)a->sent * 1000000 / CLIP_RATE;
	a->sent += CLIP_AAC_FRAME;
	unsigned flags = n ? 0 : AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM;
	return AMediaCodec_queueInputBuffer(a->codec, (size_t)i, 0, (size_t)n, stamp, flags) == AMEDIA_OK;
}

/* The edit list gives the encoder delay. Feed ahead while the decoder
 * primes and bound the wait if a device stops returning output. */
int replay_aac_read(ReplayAac *a, ReplayPacket packet, void *context, int16_t *pcm) {
	for (int attempt = 0; attempt < 100; ++attempt) {
		if (!a->ended && !feed(a, packet, context)) return -1;
		AMediaCodecBufferInfo info;
		ssize_t i = AMediaCodec_dequeueOutputBuffer(a->codec, &info, 3000);
		if (i == AMEDIACODEC_INFO_TRY_AGAIN_LATER || i == AMEDIACODEC_INFO_OUTPUT_BUFFERS_CHANGED ||
			i == AMEDIACODEC_INFO_OUTPUT_FORMAT_CHANGED) continue;
		if (i < 0) return -1;
		size_t room;
		uint8_t *p = AMediaCodec_getOutputBuffer(a->codec, (size_t)i, &room);
		if (info.size < 0 || info.size % 4 || info.size > 2048 * 4 ||
			(info.size && (!p || (size_t)info.size > room))) return -1;
		unsigned frames = (unsigned)info.size / 4;
		unsigned skip = a->skip < frames ? a->skip : frames;
		a->skip -= skip;
		if (frames > skip) memcpy(pcm, p + 4 * skip, 4 * (frames - skip));
		if (AMediaCodec_releaseOutputBuffer(a->codec, (size_t)i, false) != AMEDIA_OK) return -1;
		if (frames > skip || (info.flags & AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM)) return (int)(frames - skip);
	}
	return -1;
}
#endif

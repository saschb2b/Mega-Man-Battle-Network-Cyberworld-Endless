#include "replay_movie.h"

#include "battle_tape.h"
#if CW_BATTLE_CLIPS
#include <stdlib.h>
#include <string.h>
#include <h264bsd_decoder.h>
#include "clip_mov.h"
#include "clip_video.h"
#include "emu.h"
#include "replay_aac.h"

/* The same license text ships in the single-file handheld builds. */
#ifdef __ANDROID__
__attribute__((retain))
#endif
const unsigned char cw_replay_notices[] __attribute__((used)) = {
#include "replay_notices.inc"
	0
};

typedef struct { uint8_t *p; unsigned n; } Box;
typedef struct { Box sizes, offsets; unsigned count; } Track;
struct ReplayMovie {
	FILE *file;
	uint8_t *index, *slice;
	unsigned end, room, frame, packet, time, length;
	unsigned early, late, stop;
	Box durations;
	Track video, sound;
	ReplayAac *aac;
	storage_t decoder;
	uint32_t pixels[EMU_W * EMU_H];
};

static unsigned be(const uint8_t *p) {
	return (unsigned)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}

static Box child(Box parent, const char *name, unsigned skip) {
	while (parent.n >= 8) {
		uint8_t *p = parent.p;
		unsigned size = be(p);
		if (size < 8 || size > parent.n) break;
		if (!memcmp(p + 4, name, 4)) {
			if (!skip) return (Box){ p + 8, size - 8 };
			--skip;
		}
		parent.p += size;
		parent.n -= size;
	}
	return (Box){0};
}

static Box tables(Box track) {
	Box media = child(track, "mdia", 0);
	return child(child(media, "minf", 0), "stbl", 0);
}

/* Only the game's QuickTime layout: one mdat followed by its index.
 * Never size a buffer from a sample count, or read outside mdat. */
static Box index_box(ReplayMovie *m) {
	uint8_t b[28];
	FILE *f = m->file;
	if (fread(b, 1, sizeof b, f) != sizeof b || be(b) != 20 ||
		memcmp(b + 4, "ftypqt  ", 8) || memcmp(b + 24, "mdat", 4)) return (Box){0};
	m->end = 20 + be(b + 20);
	if (m->end < sizeof b || fseek(f, 0, SEEK_END)) return (Box){0};
	long end = ftell(f);
	if (end < 0 || (uint64_t)end < m->end + 8ull || (uint64_t)end - m->end > 32 * 1024 * 1024) return (Box){0};
	unsigned size = (unsigned)(end - m->end);
	m->index = malloc(size);
	if (!m->index || fseek(f, m->end, SEEK_SET) || fread(m->index, 1, size, f) != size) return (Box){0};
	return child((Box){ m->index, size }, "moov", 0);
}

static bool track_index(Track *t, Box table) {
	t->sizes = child(table, "stsz", 0);
	t->offsets = child(table, "stco", 0);
	if (t->sizes.n < 12 || t->offsets.n < 8 || be(t->sizes.p + 4)) return false;
	t->count = be(t->sizes.p + 8);
	return t->count && t->count == be(t->offsets.p + 4) &&
		t->count == (t->sizes.n - 12) / 4 && t->count == (t->offsets.n - 8) / 4;
}

static unsigned duration(const ReplayMovie *m, unsigned frame) {
	return be(m->durations.p + 12 + 8 * frame);
}

static bool header(ReplayMovie *m, uint8_t *p, unsigned size) {
	u32 used;
	return h264bsdDecode(&m->decoder, p, size, 0, &used) == H264BSD_RDY && used == size;
}

/* Two short passages, one near each end of the fight. Each starts on an
 * independently decodable picture, so browsing never decodes the gap. */
static bool preview_points(ReplayMovie *m, Box keys) {
	if (keys.n < 12 || be(keys.p + 4) != (keys.n - 8) / 4 || m->video.count <= CLIP_CARDS) return false;
	m->stop = m->video.count - CLIP_OUTRO;
	for (unsigned i = 8; i + 4 <= keys.n; i += 4) {
		unsigned at = be(keys.p + i) - 1;
		if (at >= m->stop) break;
		if (m->early < CLIP_INTRO) m->early = at;
		if (at + CLIP_GOP / 2 <= m->stop) m->late = at;
	}
	if (m->late < m->early) m->late = m->early;
	m->frame = m->early;
	return m->early >= CLIP_INTRO / CLIP_GOP * CLIP_GOP;
}

static bool video_track(ReplayMovie *m, Box video, bool thumbnail) {
	Box desc = child(video, "stsd", 0);
	if (desc.n < 94 || memcmp(desc.p + 12, "avc1", 4)) return false;
	Box avc = child((Box){ desc.p + 94, desc.n - 94 }, "avcC", 0);
	/* minih264's fixed 240x160 baseline SPS and PPS. Don't accept
	 * arbitrary stream configurations or in-band replacements. */
	static const uint8_t config[] = { 1, 0x42, 0xc0, 11, 255, 225, 0, 8,
		0x67, 0x42, 0xc0, 11, 0xa6, 0x83, 0xc5, 0x64, 1, 0, 5, 0x68, 0xce, 2, 0x3c, 0x80 };
	if (avc.n != sizeof config || memcmp(avc.p, config, sizeof config) ||
		!header(m, avc.p + 8, 8) || !header(m, avc.p + 19, 5)) return false;
	if (!track_index(&m->video, video)) return false;
	m->durations = child(video, "stts", 0);
	if (m->durations.n != 8 + 8 * m->video.count || be(m->durations.p + 4) != m->video.count) return false;
	for (unsigned i = 0; i < m->video.count; ++i) {
		unsigned n = duration(m, i);
		if (!n || n > 2048 || be(m->durations.p + 8 + i * 8) != 1) return false;
		m->length += n;
	}
	return !thumbnail || preview_points(m, child(video, "stss", 0));
}

static bool read_bytes(ReplayMovie *m, unsigned pos, void *out, unsigned size) {
	return pos >= 28 && pos <= m->end && size && size <= m->end - pos &&
		!fseek(m->file, pos, SEEK_SET) && fread(out, 1, size, m->file) == size;
}

static unsigned offset(const Track *t, unsigned i) { return be(t->offsets.p + 8 + 4 * i); }
static unsigned bytes(const Track *t, unsigned i) { return be(t->sizes.p + 12 + 4 * i); }

static int packet(void *context, uint8_t *out, size_t room) {
	ReplayMovie *m = context;
	if (m->packet == m->sound.count) return 0;
	unsigned i = m->packet++, size = bytes(&m->sound, i);
	if (size > room || !read_bytes(m, offset(&m->sound, i), out, size)) return -1;
	return (int)size;
}

static bool sound_track(ReplayMovie *m, Box track) {
	Box table = tables(track), desc = child(table, "stsd", 0);
	if (desc.n < 44) return false;
	if (!memcmp(desc.p + 12, "sowt", 4)) {
		m->sound.offsets = child(table, "stco", 0);
		return m->sound.offsets.n == 8 + 4 * m->video.count;
	}
	if (memcmp(desc.p + 12, "mp4a", 4) || !track_index(&m->sound, table)) return false;
	Box edit = child(child(track, "edts", 0), "elst", 0);
	Box esds = child((Box){ desc.p + 44, desc.n - 44 }, "esds", 0);
	if (edit.n < 16 || esds.n < 27 || esds.p[24] != 5 || esds.p[25] > esds.n - 26) return false;
	m->aac = replay_aac_open(esds.p + 26, esds.p[25], be(edit.p + 12));
	return m->aac != NULL;
}

ReplayMovie *replay_open(const char *path, bool thumbnail) {
	ReplayMovie *m = calloc(1, sizeof *m);
	if (!m) return NULL;
	if (h264bsdInit(&m->decoder, 1)) { free(m); return NULL; }
	m->file = fopen(path, "rb");
	if (m->file) {
		Box movie = index_box(m);
		if (video_track(m, tables(child(movie, "trak", 0)), thumbnail) &&
			(thumbnail || sound_track(m, child(movie, "trak", 1)))) return m;
	}
	replay_close(m);
	return NULL;
}

void replay_close(ReplayMovie *m) {
	if (!m) return;
	replay_aac_close(m->aac);
	h264bsdShutdown(&m->decoder);
	if (m->file) fclose(m->file);
	free(m->index);
	free(m->slice);
	free(m);
}

unsigned replay_length(const ReplayMovie *m) { return m->length; }

const uint32_t *replay_picture(ReplayMovie *m, unsigned *until) {
	if (m->frame >= m->video.count) return NULL;
	unsigned i = m->frame++, size = bytes(&m->video, i);
	if (size < 5 || size > EMU_W * EMU_H * 4) return NULL;
	if (size > m->room) {
		uint8_t *p = realloc(m->slice, size + 8);
		if (!p) return NULL;
		m->slice = p;
		m->room = size;
	}
	uint8_t *p = m->slice;
	if (!read_bytes(m, offset(&m->video, i), p, size) || be(p) != size - 4) return NULL;
	unsigned type = p[4] & 31;
	if (type != 5 && type != 1) return NULL;
	u32 used, id, key, errors;
	u32 result = h264bsdDecode(&m->decoder, p + 4, size - 4, i, &used);
	if (result == H264BSD_HDRS_RDY && !used && h264bsdPicWidth(&m->decoder) == EMU_W / 16 &&
		h264bsdPicHeight(&m->decoder) == EMU_H / 16)
		result = h264bsdDecode(&m->decoder, p + 4, size - 4, i, &used);
	if (result != H264BSD_PIC_RDY || used != size - 4) return NULL;
	*until = m->time += duration(m, i);
	uint8_t *yuv = h264bsdNextOutputPicture(&m->decoder, &id, &key, &errors);
	if (!yuv || errors) return NULL;
	h264bsdConvertToBGRA(EMU_W, EMU_H, yuv, m->pixels);
	return m->pixels;
}

const uint32_t *replay_sample(ReplayMovie *m) {
	if (!m->stop) return NULL;
	if (m->frame >= m->stop || m->frame >= m->late + CLIP_GOP) m->frame = m->early;
	else if (m->frame == m->early + CLIP_GOP) m->frame = m->late;
	/* In very short clips the nearest key is six frames before the fight. */
	unsigned until;
	while (m->frame < CLIP_INTRO)
		if (!replay_picture(m, &until)) return NULL;
	return replay_picture(m, &until);
}

int replay_sound(ReplayMovie *m, int16_t *out) {
	if (m->aac) return replay_aac_read(m->aac, packet, m, out);
	if (m->packet >= m->video.count) return 0;
	unsigned i = m->packet++, n = duration(m, i);
	if (!read_bytes(m, offset(&m->sound, i), out, n * 4)) return -1;
	return (int)n;
}
#endif

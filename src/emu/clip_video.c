#include "clip_video.h"

#include "battle_tape.h"
#if CW_BATTLE_CLIPS
#include <stdlib.h>

#include <mgba/core/blip_buf.h>
#include <mgba/core/core.h>
#include <minih264e.h>

#include "clip_mov.h"
#include "emu.h"

#define AREA (EMU_W * EMU_H)
#define AUDIO_ROOM 2048   /* two frames, each core channel holds 1024 */

struct ClipVideo {
	ClipMov *movie;
	H264E_persist_t *encoder;
	H264E_scratch_t *scratch;
	H264E_io_yuv_t image;
	blip_t *left, *right;
	int samples;
	int16_t audio[AUDIO_ROOM * 2];
	uint8_t storage[];
};

static uint8_t *aligned_plane(uint8_t *p) {
	return (uint8_t *)(((uintptr_t)p + 31) & ~(uintptr_t)31);
}

ClipVideo *clip_video_open(FILE *file, struct mCore *player, bool compress) {
	H264E_create_param_t params = {
		.width = EMU_W, .height = EMU_H, .gop = 60, .num_layers = 1,
		.enableNEON = 1, .const_input_flag = 1,
	};
	int persist, scratch;
	if (H264E_sizeof(&params, &persist, &scratch)) return NULL;
	ClipVideo *v = calloc(1, sizeof *v + persist + scratch + AREA * 3 / 2 + 3 * 32);
	if (!v) return NULL;
	uint8_t *y = aligned_plane(v->storage);
	uint8_t *enc = aligned_plane(y + AREA * 3 / 2);
	v->image = (H264E_io_yuv_t){
		.yuv = { y, y + AREA, y + AREA + AREA / 4 },
		.stride = { EMU_W, EMU_W / 2, EMU_W / 2 },
	};
	v->encoder = (void *)enc;
	v->scratch = (void *)aligned_plane(enc + persist);
	if (H264E_init(v->encoder, &params)) { free(v); return NULL; }
	v->movie = clip_mov_open(file, compress);
	if (!v->movie) { free(v); return NULL; }
	v->left = player->getAudioChannel(player, 0);
	v->right = player->getAudioChannel(player, 1);
	blip_set_rates(v->left, player->frequency(player), CLIP_RATE);
	blip_set_rates(v->right, player->frequency(player), CLIP_RATE);
	return v;
}

/* Drain every GBA frame even though only every second picture is shown.
 * These samples never enter the live audio ring or its speed correction. */
bool clip_video_audio(ClipVideo *v) {
	int n = blip_samples_avail(v->left);
	if (n < 0 || n > AUDIO_ROOM - v->samples || n != blip_samples_avail(v->right)) return false;
	int16_t *p = v->audio + 2 * v->samples;
	if (blip_read_samples(v->left, p, n, 1) != n || blip_read_samples(v->right, p + 1, n, 1) != n) return false;
	v->samples += n;
	return true;
}

/* mGBA's red-low pixels to limited-range BT.601, averaging each 2x2
 * block for the two half-resolution chroma planes. */
static void convert(H264E_io_yuv_t *image, const uint32_t *pixels) {
	unsigned uv = 0;
	for (unsigned y = 0; y < EMU_H; y += 2)
		for (unsigned x = 0; x < EMU_W; x += 2) {
			int red = 0, green = 0, blue = 0;
			for (unsigned k = 0; k < 4; ++k) {
				unsigned i = (y + k / 2) * EMU_W + x + k % 2;
				uint32_t p = pixels[i];
				int r = p & 255, g = (p >> 8) & 255, b = (p >> 16) & 255;
				image->yuv[0][i] = (uint8_t)(16 + ((66*r + 129*g + 25*b + 128) >> 8));
				red += r;
				green += g;
				blue += b;
			}
			image->yuv[1][uv] = (uint8_t)((131584 - 38*red - 74*green + 112*blue) >> 10);
			image->yuv[2][uv] = (uint8_t)((131584 + 112*red - 94*green - 18*blue) >> 10);
			++uv;
		}
}

static bool write_frame(ClipVideo *v, const uint32_t *pixels) {
	int samples = v->samples;
	v->samples = 0;
	if (!pixels) return true;   /* skip the sound along with a blank lead-in */
	convert(&v->image, pixels);
	H264E_run_param_t run = {
		.encode_speed = H264E_SPEED_FASTEST, .qp_min = 18, .qp_max = 18,
		.nalu_callback = clip_mov_nal, .nalu_callback_token = v->movie,
	};
	unsigned char *out;
	int n;
	if (H264E_encode(v->encoder, v->scratch, &run, &v->image, &out, &n)) return false;
	return clip_mov_audio(v->movie, v->audio, samples);
}

bool clip_video_picture(ClipVideo *v, const uint32_t *pixels, bool first, bool last) {
	/* Ramp the cut into and out of the battle over four milliseconds.
	 * Every original sample still takes its place on the movie clock. */
	int n = v->samples < 128 ? v->samples : 128;
	if (pixels && (first || last)) {
		for (int i = 0; i < 2 * n; ++i) {
			int j = 2 * v->samples - 1 - i;
			if (first) v->audio[i] = (int16_t)(v->audio[i] * (i / 2) / n);
			if (last) v->audio[j] = (int16_t)(v->audio[j] * (i / 2) / n);
		}
	}
	return write_frame(v, pixels);
}

/* The card's 16 kHz stereo mix at 30 pictures/s. Take differences of
 * absolute sample positions so the thirds of a sample never add up. */
bool clip_video_card(ClipVideo *v, const uint32_t *pixels, const int8_t *music, unsigned frame, int gain) {
	unsigned at = frame * CLIP_RATE / 30, end = (frame + 1) * CLIP_RATE / 30;
	_Static_assert(CLIP_RATE == 32000 && (CLIP_RATE + 29) / 30 <= AUDIO_ROOM, "card sample rate");
	for (unsigned i = at; i < end; ++i) {
		for (unsigned side = 0; side < 2; ++side) {
			unsigned k = (i / 2) * 2 + side;
			int s = music[k];
			if (i % 2) s = (s + music[k + 2]) * gain / 2;
			else s *= gain;
			v->audio[2 * (i - at) + side] = (int16_t)s;
		}
	}
	v->samples = (int)(end - at);
	return write_frame(v, pixels);
}

bool clip_video_end(ClipVideo *v, bool keep) {
	bool ok = clip_mov_end(v->movie, keep);
	free(v);
	return ok;
}
#endif

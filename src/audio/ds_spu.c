/* The DS's sound hardware as its driver uses it (ds_state.h): sixteen
 * channels of IMA ADPCM read at a rate of their own, each sample held to
 * the next, mixed at 32,728 Hz, a sample every 512 of 16.76 MHz.
 * docs/rom/ds-sound.md */
#include "ds_state.h"

#include <string.h>

#include "bytes.h"

#define SAMPLE_CYCLES 512
#define LEAD 10              /* the hardware starts a wave this many of its samples late */

void ds_voice_start(DsVoice *v, const uint8_t *wave) {
	uint32_t loop = get16(wave + 6), words = loop + get32(wave + 8);
	v->on = true;
	v->data = wave + 16;
	v->at = 0;
	v->end = words ? (words - 1) * 8 : 0;
	v->loop = wave[1] && loop ? (loop - 1) * 8 : v->end;
	v->lead = LEAD;
	v->due = v->period;
	v->sample = (int16_t)get16(wave + 12);
	v->index = wave[14] > 88 ? 88 : wave[14];
	v->loop_sample = v->sample;
	v->loop_index = v->index;
	v->out = 0;
}

/* (a volume and a pan of 127 are the hardware's 128) */
void ds_voice_set(DsVoice *v, unsigned volume, unsigned timer, unsigned pan) {
	int level = (int)(volume & 0xFF), side = (int)pan;
	if (level == 127) level = 128;
	if (side == 127) side = 128;
	v->left = level * (128 - side);
	v->right = level * side;
	v->shift = 6 + ds_shift(volume);
	v->period = (int32_t)timer;
}

/* The wave's next sample: back at the loop's start with the decoder as it
 * was there, or the end */
static void next_sample(DsVoice *v) {
	if (v->lead) {
		--v->lead;
		return;
	}
	if (v->at >= v->end) {
		if (v->loop >= v->end) {
			v->on = false;
			return;
		}
		v->at = v->loop + 1;
		v->sample = v->loop_sample;
		v->index = v->loop_index;
	} else {
		v->sample = rom_ds_adpcm(v->sample, &v->index, (unsigned)v->data[v->at / 2] >> ((v->at & 1) * 4));
		if (v->at++ == v->loop) {
			v->loop_sample = v->sample;
			v->loop_index = v->index;
		}
	}
	v->out = v->sample;
}

/* `n` samples of it over `sum` */
static void voice_mix(DsVoice *voice, int32_t (*sum)[2], int n) {
	DsVoice v = *voice;   /* (its own copy: kept in registers) */
	int left = v.out * v.left >> v.shift, right = v.out * v.right >> v.shift;
	for (int i = 0; i < n; ++i) {
		v.due -= SAMPLE_CYCLES;
		if (v.due <= 0) {
			do {
				v.due += v.period;
				next_sample(&v);
			} while (v.due <= 0 && v.on);
			if (!v.on) break;
			left = v.out * v.left >> v.shift;
			right = v.out * v.right >> v.shift;
		}
		sum[i][0] += left;
		sum[i][1] += right;
	}
	*voice = v;
}

void ds_spu_mix(DsSong *s, int16_t (*out)[2], int n) {
	int32_t sum[DS_BLOCK][2];
	memset(sum, 0, sizeof sum);
	for (int i = 0; i < DS_CHANNELS; ++i)
		if (s->channel[i].voice.on) voice_mix(&s->channel[i].voice, sum, n);
	for (int i = 0; i < n; ++i)
		for (int k = 0; k < 2; ++k) {
			int v = sum[i][k] >> 8;
			out[i][k] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
		}
}

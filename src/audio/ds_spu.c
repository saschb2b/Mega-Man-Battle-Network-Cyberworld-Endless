/* The DS's sound hardware as its driver uses it (ds_state.h): sixteen
 * channels of IMA ADPCM, pulses or noise stepped at a rate of their own,
 * each sample held to the next, mixed at 32,728 Hz, a sample every 512 of
 * 16.76 MHz. docs/rom/ds-sound.md */
#include "ds_state.h"

#include <string.h>

#include "bytes.h"

#define SAMPLE_CYCLES 512
#define LEAD 10              /* the hardware starts a wave this many of its samples late */
#define STEPS 8              /* a pulse's */
#define HIGH 0x7FFF          /* a pulse's level and noise's, up or down */
#define NOISE_START 0x7FFF
#define NOISE_TAPS 0x6000

void ds_voice_start(DsVoice *v, const DsChannel *c) {
	v->on = true;
	v->kind = c->kind;
	v->duty = c->duty;
	v->at = 0;
	v->due = v->period;
	v->sample = NOISE_START;
	v->out = 0;
	if (c->kind != DS_WAVE) return;
	const uint8_t *wave = c->wave;
	uint32_t loop = get16(wave + 6), words = loop + get32(wave + 8);
	v->data = wave + 16;
	v->end = words ? (words - 1) * 8 : 0;
	v->loop = wave[1] && loop ? (loop - 1) * 8 : v->end;
	v->lead = LEAD;
	v->sample = (int16_t)get16(wave + 12);
	v->index = wave[14] > 88 ? 88 : wave[14];
	v->loop_sample = v->sample;
	v->loop_index = v->index;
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

/* A pulse's next step or noise's */
static void next_step(DsVoice *v) {
	if (v->kind == DS_PULSE) {
		unsigned step = v->at++ % STEPS;
		v->out = v->duty < STEPS - 1 && step >= STEPS - 1u - v->duty ? HIGH : -HIGH;
		return;
	}
	bool low = v->sample & 1;
	v->sample = v->sample >> 1 ^ (low ? NOISE_TAPS : 0);
	v->out = low ? -HIGH : HIGH;
}

#define WINDOW 64            /* the samples a wave's loudness is told by */

int ds_voice_loudness(const DsVoice *voice) {
	if (voice->kind != DS_WAVE) return 255;
	DsVoice v = *voice;
	int sum = 0;
	for (int i = 0; i < WINDOW && v.on; ++i) {
		next_sample(&v);
		sum += v.out < 0 ? -v.out : v.out;
	}
	int loud = sum / WINDOW * 2 >> 8;   /* (their mean size, twice it: a wave's full one is about half its peak) */
	return loud > 255 ? 255 : loud;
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
				if (v.kind == DS_WAVE) next_sample(&v);
				else next_step(&v);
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

void ds_spu_mix(DsDriver *d, int16_t (*out)[2], int n) {
	int32_t sum[DS_BLOCK][2];
	memset(sum, 0, sizeof sum);
	for (int i = 0; i < DS_CHANNELS; ++i)
		if (d->channel[i].voice.on) voice_mix(&d->channel[i].voice, sum, n);
	for (int i = 0; i < n; ++i)
		for (int k = 0; k < 2; ++k) {
			int v = sum[i][k] >> 8;
			out[i][k] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
		}
}

/* A DS driver heard (ds_state.h): its ticks run as they are due, their
 * samples taken from the DS's 32,728 Hz to the device's 48,000 and a
 * video's 32,000. */
#include "ds_state.h"

#include <math.h>
#include <string.h>

/* 44 samples of the device's to 30 of the DS's, 32,727 Hz for its 32,728,
 * and of a video's to 45 (DS_TO_DEVICE, DS_TO_CLIP) */
#define OUT_PHASES 44
#define OUT_CUT 0.945        /* the filter's edge, of the DS's half rate */
#define OUT_SHAPE 6.0        /* a Kaiser window's */
#define FILTER_ONE 14        /* its coefficients' point */
#define OUT_TERMS 20         /* the window's sum has at most */
#define RAMP (DS_FULL / 480) /* a sample's step of the gain at most: 10 ms from none to all */
#define SILENT_TICKS 3       /* in a row: the last of a wave is out, and through the filter */

static int16_t filter[OUT_PHASES][DS_TAPS];

/* I0, for the window: a sum over (x / 2)^2k / k!^2, up to a term that adds
 * nothing. `over` keeps 1 / k^2: a PSP divides a double in software. */
static double bessel(double x) {
	static double over[OUT_TERMS + 1];
	double sum = 1, term = 1, quarter = x * x / 4;
	for (int k = 1; k <= OUT_TERMS; ++k) {
		if (!over[k]) over[k] = 1.0 / (k * k);
		term *= quarter * over[k];
		if (sum + term == sum) break;
		sum += term;
	}
	return sum;
}

/* What `x` samples from a sample's place takes of it */
static double tap_at(double x) {
	const double pi = 3.14159265358979323846, at = x / (DS_TAPS / 2);
	if (at * at >= 1) return 0;
	double wave = x == 0 ? OUT_CUT : sin(pi * OUT_CUT * x) / (pi * x);
	return wave * bessel(OUT_SHAPE * sqrt(1 - at * at));
}

void ds_out_init(void) {
	if (filter[0][DS_TAPS / 2]) return;
	ds_channels_init();
	for (int p = 0; p <= OUT_PHASES / 2; ++p) {
		double tap[DS_TAPS], sum = 0;
		for (int k = 0; k < DS_TAPS; ++k) sum += tap[k] = tap_at(k - DS_TAPS / 2 + p / (double)OUT_PHASES);
		/* (the newest sample's first: the line has the oldest first. The
		 * phases past the half are the ones before it, from the other end) */
		sum = (1 << FILTER_ONE) / sum;
		for (int k = 0; k < DS_TAPS; ++k) {
			filter[p][DS_TAPS - 1 - k] = (int16_t)lround(tap[k] * sum);
			if (p) filter[OUT_PHASES - p][k] = filter[p][DS_TAPS - 1 - k];
		}
	}
}

void ds_driver_clear(DsDriver *d, DsSequence *sequence, int sequences) {
	memset(d, 0, sizeof *d);
	d->sequence = sequence;
	d->sequences = sequences;
	d->gain = -1;
	d->end = DS_TAPS;
	for (int i = 0; i < DS_CHANNELS; ++i) d->channel[i] = (DsChannel){ .id = (uint8_t)i, .next = DS_NONE };
}

/* A tick of the driver's and its samples after the last DS_TAPS - 1;
 * false once nothing sounds and nothing will */
static bool tick(DsDriver *d) {
	int kept = d->end - d->at;
	bool any = false;
	ds_channels_apply(d);
	for (int i = 0; i < d->sequences; ++i) {
		ds_seq_tick(d, &d->sequence[i]);
		any |= d->sequence[i].commands != NULL;
	}
	ds_channels_tick(d);
	d->odd = !d->odd;
	memmove(d->line, d->line + d->at, (size_t)kept * sizeof *d->line);
	d->at = 0;
	d->end = kept + (d->odd ? DS_BLOCK : DS_BLOCK - 1);
	ds_spu_mix(d, d->line + kept, d->end - kept);
	for (int i = 0; i < DS_CHANNELS; ++i) any |= d->channel[i].active || d->channel[i].voice.on;
	d->silent = any ? 0 : (uint8_t)(d->silent + 1);
	return d->silent < SILENT_TICKS;
}

/* The filter's sample now, at `gain`, over `out`'s left and right */
static void sample(const DsDriver *d, int phase, int32_t gain, int16_t *out) {
	const int16_t *h = filter[phase], (*x)[2] = (const int16_t (*)[2])&d->line[d->at];
	int32_t sum[2] = { 0 };
	for (int k = 0; k < DS_TAPS; ++k) {
		sum[0] += x[k][0] * h[k];
		sum[1] += x[k][1] * h[k];
	}
	for (int k = 0; k < 2; ++k) {
		int v = out[k] + (int)((int64_t)sum[k] * gain >> (FILTER_ONE + 16));
		out[k] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
	}
}

bool ds_out_mix(DsDriver *d, int16_t *out, int n, int32_t to, int step) {
	/* (the first note at once at its level, any change after it eased) */
	int32_t gain = d->gain < 0 ? to : d->gain;
	int phase = d->phase;
	for (int i = 0; i < n; ++i) {
		int32_t way = to - gain;
		gain += way > RAMP ? RAMP : way < -RAMP ? -RAMP : way;
		if (gain && out) sample(d, phase, gain, out + 2 * i);
		for (phase += step; phase >= OUT_PHASES; phase -= OUT_PHASES)
			if (++d->at + DS_TAPS > d->end && !tick(d)) return false;
	}
	d->gain = gain;
	d->phase = phase;
	return true;
}

/* The DS driver's sixteen channels (ds_state.h): which one a note takes,
 * its envelope, slide and vibrato a tick at a time, and the volume, rate
 * and pan the hardware is given for them. docs/rom/ds-sound.md */
#include "ds_state.h"

#include <math.h>
#include <stddef.h>

#include "bytes.h"

#define OCTAVE 768           /* 64ths of a semitone */
#define CENTRE 64
#define ENVELOPE_START (-92544)
#define PULSE_RATE 8006      /* a pulse's and noise's timer at their own pitch */

static int16_t decibels[128];          /* a volume's square, as tenths of a decibel */
static uint8_t volumes[-DS_SILENCE + 1];   /* the hardware's volume for a level, before its shift */
static uint16_t pitches[OCTAVE];       /* 2 to the power of 1/768ths, over 1, in 65536ths */
static int8_t sine[33];                /* a quarter wave */

/* the hardware's divider for a level (ds_shift) */
static unsigned divider(int level) { return (level < -240 ? 3u : level < -120 ? 2u : level < -60 ? 1u : 0u) << 8; }

/* The driver's tables and the console's (its BIOS's pitch and volume
 * tables), by the formulas they come from: every entry the cartridge's
 * and the console's (docs/rom/ds-sound.md). A volume of 127 is the
 * hardware's 128, so what rounds to 127 is written 126 */
void ds_channels_init(void) {
	if (decibels[0]) return;
	const double turn = acos(-1.0) / 64;
	for (int i = 2; i < 128; ++i) decibels[i] = (int16_t)lround(400 * log10(i / 127.0));
	decibels[1] = DS_SILENCE + 1;
	for (int i = 0; i <= -DS_SILENCE; ++i) {
		int level = i + DS_SILENCE;
		long v = lround(ldexp(128 * pow(10, level / 200.0), ds_shift(divider(level))));
		volumes[i] = (uint8_t)(v >= 127 ? v - 1 : v);
	}
	for (int i = 0; i < OCTAVE; ++i) pitches[i] = (uint16_t)lround((exp2(i / (double)OCTAVE) - 1) * 65536);
	for (int i = 0; i < 33; ++i) sine[i] = (int8_t)lround(127 * sin(i * turn));
	decibels[0] = DS_SILENCE;
}

int ds_decibels(int volume) { return decibels[volume & 127]; }

int ds_song_decibels(int volume) { return volume ? (int)lround(200 * log10(volume / 127.0)) : DS_SILENCE; }

/* The timer of a wave `pitch` 64ths of a semitone above its own */
static unsigned timer_at(unsigned rate, int pitch) {
	int octaves = 0, up = -pitch;
	while (up < 0) { up += OCTAVE; ++octaves; }
	while (up >= OCTAVE) { up -= OCTAVE; --octaves; }
	int shift = 16 + octaves;
	if (shift <= 0) return 0xFFFF;
	uint64_t t = shift > 40 ? 0 : (uint64_t)(pitches[up] + 0x10000u) * rate >> shift;
	return t < 0x10 ? 0x10 : t > 0xFFFF ? 0xFFFF : (unsigned)t;
}

/* The hardware's volume for a level, its shift over it */
static unsigned volume_at(int level) {
	level = level < DS_SILENCE ? DS_SILENCE : level > 0 ? 0 : level;
	return volumes[level - DS_SILENCE] | divider(level);
}

/* ---- a note's channel ---- */

/* The envelope's attack is what is left of the way each tick, in 256ths.
 * Its shortest nineteen come from a table */
static uint8_t attack_step(int attack) {
	static const uint8_t quick[] = { 0, 1, 5, 14, 26, 38, 51, 63, 73, 84, 92, 100, 109, 116, 123, 127, 132, 137, 143 };
	return (uint8_t)(attack < 109 ? 255 - attack : quick[127 - attack]);
}

static uint16_t fall_step(int rate) {
	if (rate == 127) return 0xFFFF;
	if (rate == 126) return 0x3C00;
	return (uint16_t)(rate < 50 ? rate * 2 + 1 : 0x1E00 / (126 - rate));
}

void ds_channel_envelope(DsChannel *c, int attack, int decay, int sustain, int release) {
	if (attack != DS_OWN) c->attack = attack_step(attack & 127);
	if (decay != DS_OWN) c->decay = fall_step(decay & 127);
	if (sustain != DS_OWN) c->sustain = (uint8_t)(sustain & 127);
	if (release != DS_OWN) c->release = fall_step(release & 127);
}

/* off its track's list */
static void unlink_channel(DsDriver *d, DsChannel *c) {
	if (!c->track) return;
	uint8_t *at = &c->track->head;
	while (*at != DS_NONE && *at != c->id) at = &d->channel[*at].next;
	if (*at == c->id) *at = c->next;
	c->track = NULL;
	c->next = DS_NONE;
}

DsChannel *ds_channel_take(DsDriver *d, int kind, int priority, DsTrack *t) {
	static const uint8_t order[DS_CHANNELS] = { 4, 5, 6, 7, 2, 0, 3, 1, 8, 9, 10, 11, 14, 12, 15, 13 };
	/* (the hardware's: pulses on 8 to 13 alone, noise on 14 and 15) */
	unsigned may = kind == DS_PULSE ? 0x3F00 : kind == DS_NOISE ? 0xC000 : 0xFFFF;
	DsChannel *best = NULL;
	for (int i = 0; i < DS_CHANNELS; ++i) {
		DsChannel *c = &d->channel[order[i]];
		if (!(may >> c->id & 1)) continue;
		if (!best || c->priority < best->priority ||
			(c->priority == best->priority && ds_channel_loudness(c) < ds_channel_loudness(best)))
			best = c;
	}
	if (priority < best->priority) return NULL;
	unlink_channel(d, best);
	DsVoice voice = best->voice;
	*best = (DsChannel){ .id = best->id, .track = t, .next = t->head, .stop = true,
		.priority = (uint8_t)priority, .volume = 127, .voice = voice };
	t->head = best->id;
	return best;
}

void ds_channel_begin(DsChannel *c, int kind, const uint8_t *tone, const uint8_t *wave, int32_t length) {
	bool whole = tone[8] == DS_OWN;   /* it plays to its wave's end, whatever the note's length */
	c->kind = (uint8_t)kind;
	c->duty = tone[0] & 7;
	c->wave = wave;
	c->rate = kind == DS_WAVE ? get16(wave + 4) : PULSE_RATE;
	c->length = whole ? -1 : length;
	c->root = tone[4];
	c->wave_pan = (int8_t)(tone[9] - CENTRE);
	ds_channel_envelope(c, tone[5] & 127, tone[6] & 127, tone[7] & 127, whole ? 0 : tone[8]);
	c->envelope = ENVELOPE_START;
	c->phase = DS_ATTACK;
	c->start = c->active = true;
}

void ds_channels_release(DsDriver *d, DsTrack *t, int release) {
	while (t->head != DS_NONE) {
		DsChannel *c = &d->channel[t->head];
		if (c->active) {
			if (release >= 0) c->release = fall_step(release);
			c->priority = 1;
			c->phase = DS_RELEASE;
		}
		t->head = c->next;
		c->track = NULL;
		c->next = DS_NONE;
	}
}

/* ---- a tick ---- */

/* The envelope's level now, stepped */
static int envelope(DsChannel *c) {
	if (c->phase == DS_ATTACK) {
		c->envelope = -((-c->envelope * c->attack) >> 8);
		if (!c->envelope) c->phase = DS_DECAY;
	} else if (c->phase == DS_DECAY) {
		int floor = decibels[c->sustain] * 128;
		c->envelope -= c->decay;
		if (c->envelope <= floor) {
			c->envelope = floor;
			c->phase = DS_SUSTAIN;
		}
	} else if (c->phase == DS_RELEASE) c->envelope -= c->release;
	return c->envelope >> 7;
}

/* What is left of the note's slide */
static int sweep(DsChannel *c) {
	if (!c->sweep || c->sweep_at >= c->sweep_length) return 0;
	int now = (int)((int64_t)c->sweep * (c->sweep_length - c->sweep_at) / c->sweep_length);
	if (c->own_sweep) ++c->sweep_at;
	return now;
}

/* a wave of 128 steps */
static int wave_at(unsigned i) {
	int v = sine[i & 32 ? 64 - (i & 63) : i & 63];
	return i & 64 ? -v : v;
}

static int lfo(DsChannel *c) {
	const DsLfo *l = &c->lfo;
	bool waits = c->lfo_wait < l->delay;
	int64_t v = waits || !l->depth ? 0 : wave_at(c->lfo_at >> 8) * l->depth * l->range;
	v = (l->target == DS_LFO_LEVEL ? v * 60 : v * 64) >> 14;
	if (waits) ++c->lfo_wait;
	else c->lfo_at = (uint16_t)((c->lfo_at + l->speed * 64u) & 0x7FFF);
	return (int)v;
}

static void ended(DsDriver *d, DsChannel *c) {
	unlink_channel(d, c);
	c->priority = 0;
	c->volume = 0;
	c->active = false;
}

static void channel_tick(DsDriver *d, DsChannel *c) {
	if (!c->start && !c->voice.on) { ended(d, c); return; }
	int level = decibels[c->velocity] + envelope(c), pitch = (c->key - c->root) * 64 + sweep(c), pan = 0, move = lfo(c);
	level += c->level;
	pitch += c->pitch;
	if (c->lfo.target == DS_LFO_LEVEL) level += move;
	else if (c->lfo.target == DS_LFO_PAN) pan += move;
	else pitch += move;
	if (c->phase == DS_RELEASE && level <= DS_SILENCE) {
		c->stop = true;
		c->start = false;
		ended(d, c);
		return;
	}
	pan += c->wave_pan + c->pan + CENTRE;
	c->volume = (uint16_t)volume_at(level);
	c->timer = (uint16_t)(timer_at(c->rate, pitch) & (c->kind == DS_PULSE ? 0xFFFCu : 0xFFFFu));
	c->side = (uint8_t)(pan < 0 ? 0 : pan > 127 ? 127 : pan);
	c->set = true;
}

void ds_channels_tick(DsDriver *d) {
	for (int i = 0; i < DS_CHANNELS; ++i)
		if (d->channel[i].active) channel_tick(d, &d->channel[i]);
}

void ds_channels_apply(DsDriver *d) {
	for (int i = 0; i < DS_CHANNELS; ++i) {
		DsChannel *c = &d->channel[i];
		if (c->stop) c->voice.on = false;
		if (c->set) {
			ds_voice_set(&c->voice, c->volume, c->timer, c->side);
			if (c->start) ds_voice_start(&c->voice, c);
			c->start = false;
		}
		c->stop = c->set = false;
	}
}

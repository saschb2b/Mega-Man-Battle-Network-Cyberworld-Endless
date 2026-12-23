/* The DS driver's sequences (ds_state.h): a song's or an effect's tracks,
 * their commands and notes, as the cartridge writes them (SSEQ, SSAR), and
 * the instruments they name (SBNK). docs/rom/ds-sound.md */
#include "ds_state.h"

#include <stdlib.h>
#include <string.h>

#include "bn5_ds.h"
#include "bytes.h"

#define TEMPO_STEP 240       /* a tick of the sequence each time its tempo has added up to this */
#define TEMPO 120
#define PRIORITY 64

/* ---- instruments ---- */

/* The bank's entry for `program` at `key`: what it sounds, its root key and
 * envelope (SBNK: a wave, a pulse or noise alone, a drum kit's key or a key
 * split's range), and which of them in *kind; NULL where it has none */
static const uint8_t *instrument(const uint8_t *bank, unsigned program, int key, int *kind) {
	if (program >= get32(bank + 56)) return NULL;
	const uint8_t *row = bank + 60 + 4 * program, *p = bank + (get32(row) >> 8);
	*kind = row[0];
	if (row[0] == 16) {
		if (key < p[0] || key > p[1]) return NULL;
		p += 2 + 12 * (key - p[0]);
	} else if (row[0] == 17) {
		int part = 0;
		while (key > p[part]) if (++part == 8) return NULL;
		p += 8 + 12 * part;
	}
	if (row[0] >= 16) {
		*kind = p[0];
		p += 2;
	}
	return *kind >= DS_WAVE && *kind <= DS_NOISE ? p : NULL;
}

/* The wave a tone names; the driver's own are IMA ADPCM alone (kind 2) */
static const uint8_t *wave_of(const uint8_t *waves, const uint8_t *tone) {
	unsigned n = get16(tone);
	if (n >= get32(waves + 56)) return NULL;
	const uint8_t *wave = waves + get32(waves + 60 + 4 * n);
	return wave[0] == 2 ? wave : NULL;
}

/* ---- notes ---- */

/* The note's slide: the track's sweep and, with the slide on, from the
 * key before it; over the note, or over the time the track sets */
static void slide(const DsTrack *t, DsChannel *c, int key, int32_t length) {
	c->sweep = t->sweep;
	if (t->slide) c->sweep = (int16_t)(c->sweep + (t->slide_key - key) * DS_SEMITONE);
	c->own_sweep = t->slide_time != 0;
	c->sweep_length = c->own_sweep ? t->slide_time * t->slide_time * abs(c->sweep) >> 11 : length;
	c->sweep_at = 0;
}

/* A channel for the track's instrument at `key`; NULL where it has none or no channel is to be had */
static DsChannel *begin(DsDriver *d, const DsSequence *q, DsTrack *t, int key, int32_t length) {
	int kind = 0;
	const uint8_t *tone = instrument(q->bank, t->program, key, &kind);
	const uint8_t *wave = tone && kind == DS_WAVE ? wave_of(q->waves, tone) : NULL;
	if (!tone || (kind == DS_WAVE && !wave)) return NULL;
	DsChannel *c = ds_channel_take(d, kind, q->priority + t->priority, t);
	if (c) ds_channel_begin(c, kind, tone, wave, length);
	return c;
}

static void play(DsDriver *d, const DsSequence *q, DsTrack *t, int key, int velocity, int32_t length) {
	/* (tied notes are one: the next only moves the channel that sounds) */
	bool tied = t->tie && t->head != DS_NONE;
	DsChannel *c = tied ? &d->channel[t->head] : begin(d, q, t, key, t->tie ? -1 : length);
	if (!c) return;
	c->key = (uint8_t)key;
	c->velocity = (uint8_t)velocity;
	ds_channel_envelope(c, t->attack, t->decay, t->sustain, t->release);
	slide(t, c, key, length);
}

/* What the track's own volume, pitch and pan add to its channels, and the
 * notes whose time is up let go */
static void update(DsDriver *d, const DsSequence *q, const DsTrack *t) {
	int level = ds_decibels(t->volume) + ds_decibels(t->expression) + q->fader;
	int pitch = (t->bend * (t->bend_range * DS_SEMITONE) >> 7) + q->heard.pitch;
	for (unsigned i = t->head; i != DS_NONE; i = d->channel[i].next) {
		DsChannel *c = &d->channel[i];
		if (c->phase == DS_RELEASE) continue;
		c->level = (int16_t)level;
		c->pitch = (int16_t)pitch;
		c->pan = t->pan;
		c->lfo = t->lfo;
		if (c->length) continue;
		c->priority = 1;
		c->phase = DS_RELEASE;
	}
}

static void track_end(DsDriver *d, const DsSequence *q, DsTrack *t) {
	update(d, q, t);
	ds_channels_release(d, t, -1);
}

/* ---- commands ---- */

static unsigned byte(DsTrack *t) { return *t->at++; }

static uint32_t place(DsTrack *t) {
	uint32_t v = byte(t);
	v |= byte(t) << 8;
	return v | byte(t) << 16;
}

static int32_t variable(DsTrack *t) {
	uint32_t v = 0, c;
	do {
		c = byte(t);
		v = v << 7 | (c & 127);
	} while (c & 128);
	return (int32_t)v;
}

static void track_reset(DsTrack *t) {
	*t = (DsTrack){ .on = true, .note_wait = true, .priority = PRIORITY, .volume = 127, .expression = 127,
		.attack = DS_OWN, .decay = DS_OWN, .sustain = DS_OWN, .release = DS_OWN, .bend_range = 2, .slide_key = 60,
		.lfo = { .range = 1, .speed = 16 }, .head = DS_NONE };
}

/* A call or a loop's start: the way back kept, where there is room */
static void enter(DsTrack *t, const uint8_t *back, unsigned rounds) {
	t->back[t->depth] = back;
	t->rounds[t->depth++] = (uint8_t)rounds;
}

/* A loop's end: round again, for ever where its count is 0 */
static void again(DsTrack *t) {
	if (!t->depth) return;
	uint8_t *rounds = &t->rounds[t->depth - 1];
	if (*rounds && !--*rounds) --t->depth;
	else {
		if (!*rounds) ++t->loops;
		t->at = t->back[t->depth - 1];
	}
}

/* 0x93 opens another track, 0x94 goes on elsewhere, 0x95 comes back */
static void jump(DsDriver *d, DsSequence *q, DsTrack *t, unsigned cmd) {
	unsigned other = cmd == 0x93 ? byte(t) : 0;
	const uint8_t *at = q->commands + place(t);
	if (cmd == 0x93) {
		if ((int)other >= q->tracks || &q->track[other] == t || !q->track[other].on) return;
		track_end(d, q, &q->track[other]);
		q->track[other].at = at;
		return;
	}
	if (cmd == 0x95) {
		if (t->depth == DS_CALLS) return;
		enter(t, t->at, 0);
	} else if (at < t->at) ++t->loops;
	t->at = at;
}

/* 0xC0 to 0xD5, each with a byte */
static void control(DsTrack *t, unsigned cmd, uint8_t v) {
	switch (cmd) {
	case 0xc0: t->pan = (int8_t)(v - 64); break;
	case 0xc1: t->volume = v; break;
	case 0xc3: t->transpose = (int8_t)v; break;
	case 0xc4: t->bend = (int8_t)v; break;
	case 0xc5: t->bend_range = v; break;
	case 0xc6: t->priority = v; break;
	case 0xc7: t->note_wait = v & 1; break;
	case 0xc9: t->slide_key = (uint8_t)(v + t->transpose); t->slide = true; break;
	case 0xca: t->lfo.depth = v; break;
	case 0xcb: t->lfo.speed = v; break;
	case 0xcc: t->lfo.target = v; break;
	case 0xcd: t->lfo.range = v; break;
	case 0xce: t->slide = v & 1; break;
	case 0xcf: t->slide_time = v; break;
	case 0xd0: t->attack = v; break;
	case 0xd1: t->decay = v; break;
	case 0xd2: t->sustain = v; break;
	case 0xd3: t->release = v; break;
	case 0xd4: if (t->depth < DS_CALLS) enter(t, t->at, v); break;
	case 0xd5: t->expression = v; break;
	default: break;
	}
}

/* A command from 0x80; false where it ends the track */
static bool command(DsDriver *d, DsSequence *q, DsTrack *t, unsigned cmd) {
	if (cmd == 0x80) t->wait = variable(t);
	else if (cmd == 0x81) t->program = (uint16_t)variable(t);
	else if (cmd >= 0x93 && cmd <= 0x95) jump(d, q, t, cmd);
	else if (cmd == 0xc8) {   /* its notes tied into one from here on, or no longer */
		t->tie = byte(t);
		ds_channels_release(d, t, -1);
	} else if (cmd >= 0xc0 && cmd < 0xe0) control(t, cmd, (uint8_t)byte(t));
	else if (cmd >= 0xe0 && cmd < 0xf0) {
		unsigned v = byte(t);
		v |= byte(t) << 8;
		if (cmd == 0xe0) t->lfo.delay = (uint16_t)v;
		else if (cmd == 0xe1) q->tempo = (int)v;
		else if (cmd == 0xe3) t->sweep = (int16_t)v;
	} else if (cmd == 0xfc) again(t);
	else if (cmd == 0xfd) {
		if (t->depth) t->at = t->back[--t->depth];
	} else return false;
	return true;
}

static void note(DsDriver *d, const DsSequence *q, DsTrack *t, unsigned key, bool sound) {
	int velocity = (int)byte(t), k = (int)key + t->transpose;
	int32_t length = variable(t);
	k = k < 0 ? 0 : k > 127 ? 127 : k;
	if (sound) play(d, q, t, k, velocity, length > 0 ? length : -1);
	t->slide_key = (uint8_t)k;
	if (!t->note_wait) return;
	t->wait = length;
	t->cmp_wait = !length;
}

/* A tick of the sequence on one track; false where it has ended */
static bool track_tick(DsDriver *d, DsSequence *q, DsTrack *t, bool sound) {
	for (unsigned i = t->head; i != DS_NONE; i = d->channel[i].next) {
		DsChannel *c = &d->channel[i];
		if (c->length > 0) --c->length;
		if (!c->own_sweep && c->sweep_at < c->sweep_length) ++c->sweep_at;
	}
	if (t->cmp_wait) {
		if (t->head != DS_NONE) return true;
		t->cmp_wait = false;
	}
	if (t->wait > 0 && --t->wait > 0) return true;
	while (!t->wait && !t->cmp_wait) {
		unsigned cmd = byte(t);
		if (cmd < 0x80) note(d, q, t, cmd, sound);
		else if (!command(d, q, t, cmd)) return false;
	}
	return true;
}

/* ---- the sequence ---- */

/* A tick of its own on every track; it ends with its last */
static void sequence_tick(DsDriver *d, DsSequence *q, bool sound) {
	bool any = false;
	++q->ticks;
	for (DsTrack *t = q->track; t < q->track + q->tracks; ++t) {
		if (!t->on || !t->at) continue;
		if (track_tick(d, q, t, sound)) any = true;
		else {
			track_end(d, q, t);
			t->on = false;
		}
	}
	if (!any) q->commands = NULL;
}

void ds_seq_start(DsSequence *q, const uint8_t *base, uint32_t at) {
	const uint8_t *first = base + at;
	q->commands = base;
	q->tempo = TEMPO;
	q->count = TEMPO_STEP;
	q->heard = DS_AS_IT_IS;
	q->ticks = 0;
	unsigned mask = 1;
	if (first[0] == 0xfe) {   /* the tracks it is written for */
		mask = get16(first + 1) | 1u;
		first += 3;
	}
	for (int i = 0; i < q->tracks; ++i) {
		track_reset(&q->track[i]);
		q->track[i].on = mask >> i & 1;
	}
	q->track[0].at = first;
}

void ds_seq_skip(DsDriver *d, DsSequence *q, uint32_t ticks) {
	while (ticks-- && q->commands) sequence_tick(d, q, false);
}

void ds_seq_tick(DsDriver *d, DsSequence *q) {
	if (!q->commands) return;
	while (q->commands && q->count >= TEMPO_STEP) {
		q->count -= TEMPO_STEP;
		sequence_tick(d, q, true);
	}
	q->count += q->tempo * q->heard.tempo >> 8;
	for (DsTrack *t = q->track; t < q->track + q->tracks; ++t)
		if (t->on) update(d, q, t);
}

void ds_seq_cut(DsDriver *d, DsSequence *q) {
	for (DsTrack *t = q->track; t < q->track + q->tracks; ++t) {
		for (unsigned i = t->head; i != DS_NONE; i = d->channel[i].next) d->channel[i].level = DS_SILENCE;
		ds_channels_release(d, t, -1);
		t->on = false;
	}
	q->commands = NULL;
}

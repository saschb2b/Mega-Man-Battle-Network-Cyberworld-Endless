/* The DS driver's sequences (ds_state.h): a song's tracks, their commands
 * and notes, as the cartridge writes them (SSEQ), and the instruments they
 * name (SBNK). docs/rom/ds-sound.md */
#include "ds_state.h"

#include <stdlib.h>
#include <string.h>

#include "bn5_ds.h"
#include "bytes.h"

#define TEMPO_STEP 240       /* a tick of the song each time its tempo has added up to this */
#define TEMPO 120
#define PRIORITY 64
#define FILE_HEAD 28         /* an SSEQ's, before its commands */

/* ---- instruments ---- */

/* The bank's entry for `program` at `key`: its wave, its root key and
 * envelope (SBNK: a sample, a drum kit's key or a key split's range);
 * NULL where it has none */
static const uint8_t *instrument(const uint8_t *bank, unsigned program, int key) {
	if (program >= get32(bank + 56)) return NULL;
	const uint8_t *row = bank + 60 + 4 * program, *p = bank + (get32(row) >> 8);
	if (row[0] == 1) return p;
	if (row[0] == 16) {
		if (key < p[0] || key > p[1]) return NULL;
		p += 2 + 12 * (key - p[0]);
	} else if (row[0] == 17) {
		int part = 0;
		while (key > p[part]) if (++part == 8) return NULL;
		p += 8 + 12 * part;
	} else return NULL;
	return p[0] == 1 ? p + 2 : NULL;
}

static const uint8_t *wave_of(const uint8_t *waves, const uint8_t *tone) {
	unsigned n = get16(tone);
	return n < get32(waves + 56) ? waves + get32(waves + 60 + 4 * n) : NULL;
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

static void play(DsSong *s, int track, int key, int velocity, int32_t length) {
	DsTrack *t = &s->track[track];
	const uint8_t *tone = instrument(s->bank, t->program, key);
	const uint8_t *wave = tone ? wave_of(s->waves, tone) : NULL;
	if (!wave || wave[0] != 2) return;
	DsChannel *c = ds_channel_take(s, t->priority, track);
	if (!c) return;
	int release = tone[8];
	bool whole = release == DS_OWN;   /* its wave plays to its end, whatever the note's length */
	ds_channel_begin(c, wave, whole ? -1 : length);
	c->key = (uint8_t)key;
	c->root = tone[4];
	c->velocity = (uint8_t)velocity;
	c->wave_pan = (int8_t)(tone[9] - 64);
	ds_channel_envelope(c, t->attack != DS_OWN ? t->attack : tone[5], t->decay != DS_OWN ? t->decay : tone[6],
		t->sustain != DS_OWN ? t->sustain : tone[7], t->release != DS_OWN ? t->release : whole ? 0 : release);
	slide(t, c, key, length);
}

/* What the track's own volume, pitch and pan add to its channels, and the
 * notes whose time is up let go */
static void update(DsSong *s, int track) {
	const DsTrack *t = &s->track[track];
	int level = ds_decibels(t->volume) + ds_decibels(t->expression) + s->fader;
	int pitch = (t->bend * (t->bend_range * DS_SEMITONE) >> 7) + s->heard.pitch;
	for (unsigned i = t->head; i != DS_NONE; i = s->channel[i].next) {
		DsChannel *c = &s->channel[i];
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

static void track_end(DsSong *s, int track) {
	update(s, track);
	ds_channels_release(s, track, -1);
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
static void jump(DsSong *s, int track, unsigned cmd) {
	DsTrack *t = &s->track[track], *to = t;
	unsigned other = cmd == 0x93 ? byte(t) : 0;
	const uint8_t *at = s->sequence + place(t);
	if (cmd == 0x93) {
		if (other >= DS_TRACKS || (int)other == track || !s->track[other].on) return;
		track_end(s, (int)other);
		to = &s->track[other];
	} else if (cmd == 0x95) {
		if (t->depth == DS_CALLS) return;
		enter(t, t->at, 0);
	} else if (at < t->at) ++t->loops;
	to->at = at;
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
static bool command(DsSong *s, int track, unsigned cmd) {
	DsTrack *t = &s->track[track];
	if (cmd == 0x80) t->wait = variable(t);
	else if (cmd == 0x81) t->program = (uint16_t)variable(t);
	else if (cmd >= 0x93 && cmd <= 0x95) jump(s, track, cmd);
	else if (cmd >= 0xc0 && cmd < 0xe0) control(t, cmd, (uint8_t)byte(t));
	else if (cmd >= 0xe0 && cmd < 0xf0) {
		unsigned v = byte(t);
		v |= byte(t) << 8;
		if (cmd == 0xe0) t->lfo.delay = (uint16_t)v;
		else if (cmd == 0xe1) s->tempo = (int)v;
		else if (cmd == 0xe3) t->sweep = (int16_t)v;
	} else if (cmd == 0xfc) again(t);
	else if (cmd == 0xfd) {
		if (t->depth) t->at = t->back[--t->depth];
	} else return false;
	return true;
}

static void note(DsSong *s, int track, unsigned key, bool sound) {
	DsTrack *t = &s->track[track];
	int velocity = (int)byte(t), k = (int)key + t->transpose;
	int32_t length = variable(t);
	k = k < 0 ? 0 : k > 127 ? 127 : k;
	if (sound) play(s, track, k, velocity, length > 0 ? length : -1);
	t->slide_key = (uint8_t)k;
	if (!t->note_wait) return;
	t->wait = length;
	t->cmp_wait = !length;
}

/* A tick of the song on one track; false where it has ended */
static bool track_tick(DsSong *s, int track, bool sound) {
	DsTrack *t = &s->track[track];
	for (unsigned i = t->head; i != DS_NONE; i = s->channel[i].next) {
		DsChannel *c = &s->channel[i];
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
		if (cmd < 0x80) note(s, track, cmd, sound);
		else if (!command(s, track, cmd)) return false;
	}
	return true;
}

/* ---- the song ---- */

/* A tick of the song on every track; the song ends with its last */
static void song_tick(DsSong *s, bool sound) {
	bool any = false;
	++s->ticks;
	for (int i = 0; i < DS_TRACKS; ++i) {
		DsTrack *t = &s->track[i];
		if (!t->on || !t->at) continue;
		if (track_tick(s, i, sound)) any = true;
		else {
			track_end(s, i);
			t->on = false;
		}
	}
	if (!any) s->sequence = NULL;
}

void ds_seq_start(DsSong *s, int song, const DsMusic *music) {
	const uint8_t *at = music->song[song].sequence + FILE_HEAD;
	s->song = song;
	s->sequence = at;
	s->bank = music->bank[music->song[song].bank].instruments;
	s->waves = music->bank[music->song[song].bank].waves;
	s->fader = ds_song_decibels(music->song[song].volume);
	s->tempo = TEMPO;
	s->count = TEMPO_STEP;
	s->ticks = 0;
	unsigned mask = 1;
	if (at[0] == 0xfe) {   /* the tracks it is written for */
		mask = get16(at + 1) | 1u;
		at += 3;
	}
	for (int i = 0; i < DS_TRACKS; ++i) {
		track_reset(&s->track[i]);
		s->track[i].on = mask >> i & 1;
	}
	s->track[0].at = at;
}

void ds_seq_skip(DsSong *s, uint32_t ticks) {
	while (ticks-- && s->sequence) song_tick(s, false);
}

void ds_seq_tick(DsSong *s) {
	if (!s->sequence) return;
	while (s->sequence && s->count >= TEMPO_STEP) {
		s->count -= TEMPO_STEP;
		song_tick(s, true);
	}
	s->count += s->tempo * s->heard.tempo >> 8;
	for (int i = 0; i < DS_TRACKS; ++i)
		if (s->track[i].on) update(s, i);
}

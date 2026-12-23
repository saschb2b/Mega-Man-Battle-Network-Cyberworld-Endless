/* ds_song.h: the players, each with its song on a DS driver of its own
 * (ds_state.h). */
#include "ds_song.h"

#include <stddef.h>
#include <string.h>

#include "bytes.h"
#include "ds_state.h"

#define FILE_HEAD 28         /* an SSEQ's, before its commands */
#define SPAN 16              /* the samples between two looks at what the gain is to be */
#define FADE_BITS 14         /* a fade's gain has these more */
#define CUT ((DS_FULL << FADE_BITS) / 480)   /* a stop's: gone in 10 ms */

static DsSong players[DS_PLAYERS];

static void silence(DsSong *s) {
	memset(s, 0, sizeof *s);
	ds_driver_clear(&s->driver, &s->sequence, 1);
}

void ds_songs_init(void) { ds_out_init(); }

bool ds_song_has(int song) { return rom_ds_songs() && song > 0 && song <= BN5_DS_LAST_MUSIC; }

void ds_song_load(DsSong *s, int song) {
	const DsMusic *music = rom_ds_songs();
	silence(s);
	s->song = song;
	s->sequence = (DsSequence){ .track = s->track, .tracks = DS_SONG_TRACKS,
		.bank = music->bank[music->song[song].bank].instruments, .waves = music->bank[music->song[song].bank].waves,
		.fader = ds_song_decibels(music->song[song].volume) };
	ds_seq_start(&s->sequence, music->song[song].sequence + FILE_HEAD, 0);
}

void ds_song_start(DsPlayer p, int song, uint32_t ticks) {
	if (!ds_song_has(song)) return;
	ds_songs_init();
	DsSong *s = &players[p];
	ds_song_load(s, song);
	if (ticks) ds_seq_skip(&s->driver, &s->sequence, ticks);
	s->on = true;
	s->fade = DS_FULL << FADE_BITS;
}

void ds_song_stop(DsPlayer p) {
	players[p].song = -1;
	players[p].fade_step = CUT;
}

void ds_song_hold(DsPlayer p, bool held) { players[p].held = held; }

void ds_song_fade(DsPlayer p, int speed) {
	DsSong *s = &players[p];
	if (s->on && speed > 0) s->fade_step = (DS_FULL << FADE_BITS) / (speed * 16 * 800);
}

void ds_song_follow(DsPlayer p, DsHeard heard) { players[p].sequence.heard = heard; }

int ds_song_on(DsPlayer p) { return players[p].on && players[p].sequence.commands ? players[p].song : -1; }

int ds_song_state(DsPlayer p, uint8_t *levels, int max, int *tracks) {
	const DsSong *s = &players[p];
	uint32_t loops = UINT32_MAX;
	int n = 0;
	*tracks = 0;
	if (ds_song_on(p) < 0 || s->held) return -1;
	memset(levels, 0, (size_t)max);
	for (const DsTrack *t = s->track; t < s->track + DS_SONG_TRACKS; ++t) {
		if (!t->on || !t->at) continue;
		if (t->loops < loops) loops = t->loops;
		int at = n++ % max;
		for (unsigned c = t->head; c != DS_NONE; c = s->driver.channel[c].next) {
			int loud = ds_channel_loudness(&s->driver.channel[c]) >> 3;
			if (loud > levels[at]) levels[at] = (uint8_t)loud;
		}
	}
	*tracks = n < max ? n : max;
	return loops == UINT32_MAX ? 0 : (int)loops;
}

void ds_song_mix(DsPlayer p, int16_t *out, int frames, int share) {
	DsSong *s = &players[p];
	for (int n; frames && s->on && share; frames -= n, out += 2 * n) {
		if (s->held && !s->driver.gain) return;
		n = frames < SPAN ? frames : SPAN;
		int32_t to = s->held ? 0 : (int32_t)((int64_t)(s->fade >> FADE_BITS) * share * s->sequence.heard.level * DS_LOUDNESS >> 24);
		if (!ds_out_mix(&s->driver, out, n, to, p == DS_OF_CLIP ? DS_TO_CLIP : DS_TO_DEVICE)) { silence(s); return; }
		s->fade -= s->fade_step * n;
		if (s->fade <= 0) silence(s);
	}
}

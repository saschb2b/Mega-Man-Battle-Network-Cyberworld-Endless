/* The state of the DS's sound driver as the engine runs it, for Double Team
 * DS's songs (ds_song.h) and effects (ds_effects.h), shared by its parts:
 * the sequences (ds_seq.c), the notes' channels (ds_channel.c), the DS's
 * sound hardware (ds_spu.c) and the way to the device's rate (ds_out.c).
 * The driver is Nintendo's for the DS's second processor, which all of them
 * are written for: 16 channels, levels in tenths of a decibel, pitches in
 * 64ths of a semitone, a tick 191.95 times a second. docs/rom/ds-sound.md */
#ifndef CW_DS_STATE_H
#define CW_DS_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "ds_effects.h"
#include "ds_song.h"
#include "rom_ds_music.h"
#include "rom_ds_songs.h"

#define DS_CHANNELS  16
#define DS_NONE      0xFF
#define DS_CALLS     3        /* a track's calls and loops inside each other */
#define DS_SILENCE   (-723)   /* tenths of a decibel */
#define DS_OWN       0xFF     /* a track's envelope: the instrument's own */

/* What a track's low-frequency oscillator moves */
enum { DS_LFO_PITCH, DS_LFO_LEVEL, DS_LFO_PAN };
typedef struct {
	uint8_t target, depth, speed, range;
	uint16_t delay;
} DsLfo;

typedef struct {
	bool on;                 /* the sequence has it, and it has not ended */
	const uint8_t *at;       /* its next command, NULL until another track opens it */
	const uint8_t *back[DS_CALLS];
	uint8_t rounds[DS_CALLS], depth;
	bool cmp_wait;           /* waiting for its notes to end, not for a time */
	bool note_wait, slide, tie;
	int32_t wait;
	uint16_t program;
	uint8_t priority, volume, expression, bend_range, slide_key, slide_time;
	int8_t pan, bend, transpose;
	uint8_t attack, decay, sustain, release;
	int16_t sweep;
	DsLfo lfo;
	uint8_t head;            /* its newest channel, DS_NONE none */
	uint32_t loops;          /* how often it has gone back to its loop */
} DsTrack;

/* One of the cartridge's sequences being played: a song, an effect */
typedef struct {
	const uint8_t *commands; /* what its jumps count from, NULL none: only notes ringing out */
	const uint8_t *bank, *waves;
	DsTrack *track;
	int tracks;
	int fader;               /* its volume in the cartridge's list */
	int priority;            /* over its tracks' own */
	int tempo, count;
	DsHeard heard;           /* a song's share of the music's volume, its tempo's factor and pitch */
	uint32_t ticks;          /* of its own, 48 a beat */
} DsSequence;

enum { DS_ATTACK, DS_DECAY, DS_SUSTAIN, DS_RELEASE };
/* What a channel sounds, as an instrument bank numbers it */
enum { DS_WAVE = 1, DS_PULSE, DS_NOISE };

/* The hardware's half of a channel: a wave, a pulse or noise stepped at the
 * rate its timer gives, held between its steps as the DS holds them */
typedef struct {
	bool on;
	uint8_t kind, duty;      /* a pulse's: its last (duty + 1) of eight steps are the high ones, none at 7 */
	const uint8_t *data;     /* the wave's IMA ADPCM, after its header */
	uint32_t at, loop, end;  /* in samples; loop == end: it plays once. A pulse's step */
	int lead;                /* the timer's periods before its first sample */
	int32_t due, period;     /* of 16.76 MHz, till the next sample and between two */
	int sample, index;       /* the decoder's; the noise's register, */
	int loop_sample, loop_index;   /* ... the decoder's as it was at the loop's start */
	int out;                 /* the sample heard */
	int left, right, shift;  /* its volume to each side */
} DsVoice;

typedef struct {
	uint8_t id, next;        /* its track's next older channel */
	DsTrack *track;          /* its track, NULL none */
	bool active, start;      /* start: it begins at the next tick */
	bool set, stop;          /* the hardware is to be told, or silenced */
	uint8_t kind, duty;      /* DS_WAVE ..., a pulse's duty */
	uint8_t phase;           /* DS_ATTACK ... */
	uint8_t key, root, velocity, priority;
	uint8_t attack, sustain;
	uint16_t decay, release;
	int32_t envelope;        /* 128ths of a tenth of a decibel */
	int32_t length;          /* ticks of the sequence to go, -1 until its wave ends */
	int16_t level, pitch, sweep;
	int8_t wave_pan, pan;
	bool own_sweep;          /* its slide keeps time itself, not by the sequence */
	int32_t sweep_at, sweep_length;
	DsLfo lfo;
	uint16_t lfo_wait, lfo_at;
	const uint8_t *wave;     /* the SWAV it plays */
	uint16_t rate;           /* ... its timer at its own pitch */
	uint16_t volume, timer;  /* what the hardware is given */
	uint8_t side;
	DsVoice voice;
} DsChannel;

#define DS_BLOCK 171         /* a tick's samples, 170.5 of the DS's */
#define DS_TAPS  24          /* the samples each of the output's is made from (ds_out.c) */

/* The driver with the sequences it plays, and what it has mixed */
typedef struct {
	DsSequence *sequence;    /* gone through in their order each tick */
	int sequences;
	DsChannel channel[DS_CHANNELS];
	bool odd;                /* the tick is 171 samples long, not 170 */
	uint8_t silent;          /* ticks in a row in which nothing sounded */
	int32_t gain;            /* what it is heard at now, in 65536ths, -1 before its first sample */
	int16_t line[DS_TAPS + DS_BLOCK][2];   /* a tick's samples after the last DS_TAPS - 1 before them, */
	int at, end, phase;      /* ... where the filter stands in them, how many there are, its 44ths of a sample */
} DsDriver;

#define DS_SONG_TRACKS 16
typedef struct {
	DsDriver driver;
	DsSequence sequence;
	DsTrack track[DS_SONG_TRACKS];
	int song;
	bool on, held;
	int32_t fade, fade_step; /* its fade out of its gain and a sample's step of it, both finer (ds_song.c) */
} DsSong;

#define DS_EFFECT_TRACKS 3   /* no effect has more */
/* An effect that sounds: its number, 0 none, and its place in the DS's rule
 * for which gives way */
typedef struct {
	int id;
	uint8_t player, priority;
} DsEffect;
/* (as many at once, DS_EFFECTS_MOST, as a DS's driver has players) */
typedef struct {
	DsDriver driver;
	DsSequence sequence[DS_EFFECTS_MOST];
	DsTrack track[DS_EFFECTS_MOST][DS_EFFECT_TRACKS];
	DsEffect effect[DS_EFFECTS_MOST];
} DsEffects;

/* A hardware volume's divider, its two bits over the volume's own eight: 1, 2, 4 or 16 */
static inline int ds_shift(unsigned volume) {
	static const uint8_t shifts[4] = { 0, 1, 2, 4 };
	return shifts[volume >> 8 & 3];
}

/* ---- the sequences (ds_seq.c) ---- */

/* Begun from its top on tracks of its own: `base` what its jumps count
 * from, its first command `at` bytes on. Its bank, waves, tracks, fader and
 * priority are set already */
void ds_seq_start(DsSequence *q, const uint8_t *base, uint32_t at);
/* A tick of the driver's */
void ds_seq_tick(DsDriver *d, DsSequence *q);
/* `ticks` of its own gone through without a note sounded */
void ds_seq_skip(DsDriver *d, DsSequence *q, uint32_t ticks);
/* Over at once, its notes with it */
void ds_seq_cut(DsDriver *d, DsSequence *q);

/* ---- the channels (ds_channel.c) ---- */

/* Their tables, once */
void ds_channels_init(void);
/* A volume of 0 to 127 in tenths of a decibel: a note's and a track's, by
 * its square, and a sequence's own, which the game sets by its first power */
int ds_decibels(int volume);
int ds_song_decibels(int volume);
/* What the last tick worked out given to the hardware; each channel's
 * level, pitch and pan worked out for the next */
void ds_channels_apply(DsDriver *d);
void ds_channels_tick(DsDriver *d);
/* A channel for a note of `t`, the quietest of the lowest priority of those
 * its kind may have; NULL where all are of a higher one */
DsChannel *ds_channel_take(DsDriver *d, int kind, int priority, DsTrack *t);
/* The bank's `tone` begun on it, `wave` its wave where it has one */
void ds_channel_begin(DsChannel *c, int kind, const uint8_t *tone, const uint8_t *wave, int32_t length);
/* Its envelope, each part as it was where it is DS_OWN */
void ds_channel_envelope(DsChannel *c, int attack, int decay, int sustain, int release);
/* `t`'s channels let go of, at `release` where it is not negative, and no
 * longer the track's */
void ds_channels_release(DsDriver *d, DsTrack *t, int release);

/* how loud a channel is, 0 to 2032 */
static inline int ds_channel_loudness(const DsChannel *c) { return (c->volume & 0xFF) << 4 >> ds_shift(c->volume); }

/* ---- the hardware (ds_spu.c) ---- */

/* A sound begun, its level and rate set, `n` samples of the sixteen mixed */
void ds_voice_start(DsVoice *v, const DsChannel *c);
void ds_voice_set(DsVoice *v, unsigned volume, unsigned timer, unsigned pan);
/* How loud it is of itself where it plays, 0 to 255: a wave by its next
 * samples */
int ds_voice_loudness(const DsVoice *v);
void ds_spu_mix(DsDriver *d, int16_t (*out)[2], int n);

/* ---- a driver heard (ds_out.c) ---- */

#define DS_FULL 65536        /* a gain of 1 */
#define DS_LOUDNESS 210      /* 256ths of the DS's own: its songs' median, -14.6 LUFS, to BN6's -16.3 */
/* 44ths of a sample of the DS's for each of the device's 48,000 a second, and of a video's 32,000 */
enum { DS_TO_DEVICE = 30, DS_TO_CLIP = 45 };

/* The filter and the driver's tables, once */
void ds_out_init(void);
/* Nothing sounds on it, and its sequences are none of its */
void ds_driver_clear(DsDriver *d, DsSequence *sequence, int sequences);
/* `n` frames of it over `out` (NULL: gone by unheard), its gain on its way
 * to `to`; false once nothing sounds on it and nothing will */
bool ds_out_mix(DsDriver *d, int16_t *out, int n, int32_t to, int step);

/* ---- its two players ---- */

/* A song from its top, on a player that holds nothing (ds_song.c); an
 * effect, with the DS's rule for its place: its slot, -1 where that refuses
 * it or the cartridge has none by that number (ds_effects.c) */
void ds_song_load(DsSong *s, int song);
int ds_effect_load(DsEffects *e, int id);
void ds_effects_clear_all(DsEffects *e);

#endif

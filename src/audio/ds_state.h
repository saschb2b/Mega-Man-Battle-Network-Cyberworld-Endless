/* The state of the DS's sound driver as the engine runs it (ds_song.h),
 * shared by its parts: the sequence (ds_seq.c), the notes' channels
 * (ds_channel.c) and the DS's sound hardware (ds_spu.c). The driver is
 * Nintendo's for the DS's second processor, which every song of Double
 * Team DS is written for: 16 tracks, 16 channels, levels in tenths of a
 * decibel, pitches in 64ths of a semitone, a tick 191.95 times a second.
 * docs/rom/ds-sound.md */
#ifndef CW_DS_STATE_H
#define CW_DS_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "ds_song.h"
#include "rom_ds_music.h"
#include "rom_ds_songs.h"

#define DS_TRACKS    16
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
	bool on;                 /* the song has it, and it has not ended */
	const uint8_t *at;       /* its next command, NULL until another track opens it */
	const uint8_t *back[DS_CALLS];
	uint8_t rounds[DS_CALLS], depth;
	bool cmp_wait;           /* waiting for its notes to end, not for a time */
	bool note_wait, slide;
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

enum { DS_ATTACK, DS_DECAY, DS_SUSTAIN, DS_RELEASE };

/* The hardware's half of a channel: a wave read at the rate its timer
 * gives, held between its samples as the DS holds them */
typedef struct {
	bool on;
	const uint8_t *data;     /* the wave's IMA ADPCM, after its header */
	uint32_t at, loop, end;  /* in samples; loop == end: it plays once */
	int lead;                /* the timer's periods before its first sample */
	int32_t due, period;     /* of 16.76 MHz, till the next sample and between two */
	int sample, index;       /* the decoder's, */
	int loop_sample, loop_index;   /* ... as it was at the loop's start */
	int out;                 /* the sample heard */
	int left, right, shift;  /* its volume to each side */
} DsVoice;

typedef struct {
	uint8_t id, track, next; /* its track and that track's next older channel */
	bool active, start;      /* start: it begins at the next tick */
	bool set, stop;          /* the hardware is to be told, or silenced */
	uint8_t phase;           /* DS_ATTACK ... */
	uint8_t key, root, velocity, priority;
	uint8_t attack, sustain;
	uint16_t decay, release;
	int32_t envelope;        /* 128ths of a tenth of a decibel */
	int32_t length;          /* ticks of the song to go, -1 until its wave ends */
	int16_t level, pitch, sweep;
	int8_t wave_pan, pan;
	bool own_sweep;          /* its slide keeps time itself, not by the song */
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
#define DS_TAPS  24          /* the samples each of the output's is made from (ds_song.c) */

typedef struct {
	const uint8_t *sequence; /* its commands, NULL none: only notes ringing out */
	const uint8_t *bank, *waves;
	int song;
	int fader;               /* its volume in the cartridge's list */
	int tempo, count;
	DsHeard heard;           /* its own share of the music's volume, its tempo's factor and pitch */
	uint32_t ticks;          /* of the song, 48 a beat */
	DsTrack track[DS_TRACKS];
	DsChannel channel[DS_CHANNELS];
	bool odd;                /* the tick is 171 samples long, not 170 */
	/* the output (ds_song.c) */
	bool on, held;
	int32_t gain;            /* what it is heard at now, in 65536ths, -1 before its first sample, */
	int32_t fade, fade_step; /* ... its fade out of that and a sample's step of it, both finer (ds_song.c) */
	int16_t line[DS_TAPS + DS_BLOCK][2];   /* a tick's samples after the last DS_TAPS - 1 before them, */
	int at, end, phase;      /* ... where the filter stands in them, how many there are, its 44ths of a sample */
} DsSong;

/* A hardware volume's divider, its two bits over the volume's own eight: 1, 2, 4 or 16 */
static inline int ds_shift(unsigned volume) {
	static const uint8_t shifts[4] = { 0, 1, 2, 4 };
	return shifts[volume >> 8 & 3];
}

/* The song from its top on a player that holds none, a tick of the driver's */
void ds_seq_start(DsSong *s, int song, const DsMusic *music);
void ds_seq_tick(DsSong *s);
/* `ticks` of the song gone through without a note sounded */
void ds_seq_skip(DsSong *s, uint32_t ticks);

/* The channels' tables, once */
void ds_channels_init(void);
/* A volume of 0 to 127 in tenths of a decibel: a note's and a track's, by
 * its square, and the song's own, which the game sets by its first power */
int ds_decibels(int volume);
int ds_song_decibels(int volume);
/* What the last tick worked out given to the hardware; each channel's
 * level, pitch and pan worked out for the next */
void ds_channels_apply(DsSong *s);
void ds_channels_tick(DsSong *s);
/* A channel for a note of `track`, the quietest of the lowest priority;
 * NULL where all are of a higher one */
DsChannel *ds_channel_take(DsSong *s, int priority, int track);
void ds_channel_begin(DsChannel *c, const uint8_t *wave, int32_t length);
void ds_channel_envelope(DsChannel *c, int attack, int decay, int sustain, int release);
/* `track`'s channels let go of, at `release` where it is not negative,
 * and no longer the track's */
void ds_channels_release(DsSong *s, int track, int release);

/* how loud a channel is, 0 to 2032 */
static inline int ds_channel_loudness(const DsChannel *c) { return (c->volume & 0xFF) << 4 >> ds_shift(c->volume); }

/* The hardware: a wave begun, its level and rate set, `n` samples of the
 * sixteen mixed */
void ds_voice_start(DsVoice *v, const uint8_t *wave);
void ds_voice_set(DsVoice *v, unsigned volume, unsigned timer, unsigned pan);
void ds_spu_mix(DsSong *s, int16_t (*out)[2], int n);

#endif

/* The DS's sound driver (src/audio/ds_song.h, ds_effects.h) on a sound
 * archive made up here: songs that begin, end, go round, fade and are held,
 * their pitch and level by the DS's own arithmetic, BN6's music player
 * followed (ds_follow.h); effects of a pulse, of noise, of notes tied into
 * one, and which of them gives way. What it plays of Double Team DS's is held against the
 * original driver by tools/ds_verify.py, which needs the cartridge. */
#include "test_ds_song.h"

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "bn6.h"
#include "bytes.h"
#include "ds_effects.h"
#include "ds_follow.h"
#include "ds_song.h"
#include "mp2k_layout.h"
#include "rom_ds_music.h"
#include "rom_ds_songs.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

void audio_lock(void) {}
void audio_unlock(void) {}

/* ---- the archive: songs of one sequence each, effects, four instruments ---- */

enum { INFO = 0x40, FAT = 0x800, FILES = 0x1000, EFFECTS_FILE = 43, LEVEL = 8000, WAVE = 512, PERIOD = 64, TIMER = 512 };
enum { STEADY, SINE, PULSE, NOISE, INSTRUMENTS };   /* a level held, for the volumes; a sine, for the pitch; a pulse high for a quarter of its time */
enum { JINGLE = 1, ROUND, HIGHER, CROWD, HALF };   /* its songs */
enum { LEVEL_FX = BN5_DS_SFX_FIRST, PULSE_FX, NOISE_FX, TIED_FX, LONG_FX, LOW_FX, HIGH_FX, SINGLE_FX, VOICE_FX, NO_FX };   /* ... and effects */
static uint8_t sdat[0x6000];
static uint32_t end;

static uint32_t file(int id, const uint8_t *data, uint32_t n) {
	uint32_t at = end;
	memcpy(sdat + at, data, n);
	put32(sdat + FAT + 12 + 16 * id, at);
	put32(sdat + FAT + 12 + 16 * id + 4, n);
	end += (n + 31) & ~31u;
	return at;
}

/* A looping wave encoded with the decoder itself: the code that comes
 * nearest at every sample. The first word of it leads in to the loop */
static uint32_t wave(uint8_t *to, int kind) {
	memset(to, 0, 16);
	to[0] = 2;
	to[1] = 1;
	put16(to + 4, TIMER);
	put16(to + 6, 2);
	put32(to + 8, WAVE / 8);
	int sample = kind == STEADY ? LEVEL : 0, index = 0;
	put16(to + 12, (uint16_t)sample);
	for (int i = 0; i < WAVE + 8; ++i) {
		int want = kind == STEADY ? LEVEL : (int)lround(12000 * sin(2 * acos(-1.0) * i / PERIOD)), best = 0, off = 1 << 20;
		for (int code = 0; code < 16; ++code) {
			int at = index, by = rom_ds_adpcm(sample, &at, (unsigned)code) - want;
			if (abs(by) < off) { off = abs(by); best = code; }
		}
		sample = rom_ds_adpcm(sample, &index, (unsigned)best);
		to[16 + i / 2] |= (uint8_t)(best << (i & 1) * 4);
	}
	return 16 + (WAVE + 8) / 2;
}

/* The effects' own archive: a row each (where its commands start, its bank,
 * its volume, its channels' priority and its own, the player it plays on),
 * then the commands of all of them. A tick of theirs is one of the driver's */
static uint32_t effects(uint8_t *to) {
	enum { ROWS = 32, ROW = 12, COMMANDS = ROWS + ROW * (BN5_DS_SFX_LAST + 1) };
	static const struct { uint8_t bank, priority, player, n, commands[24]; } made[] = {
		[LEVEL_FX - BN5_DS_SFX_FIRST] = { 0, 64, 1, 9, { 0xE1, 240, 0, 0x81, STEADY, 60, 127, 48, 0xFF } },
		[PULSE_FX - BN5_DS_SFX_FIRST] = { 0, 64, 1, 9, { 0xE1, 240, 0, 0x81, PULSE, 60, 127, 48, 0xFF } },
		[NOISE_FX - BN5_DS_SFX_FIRST] = { 0, 64, 1, 9, { 0xE1, 240, 0, 0x81, NOISE, 60, 127, 48, 0xFF } },
		/* (0xC8 ties: its three notes are one that moves up an octave and two, till it is untied) */
		[TIED_FX - BN5_DS_SFX_FIRST] = { 0, 64, 1, 19, { 0xE1, 240, 0, 0x81, SINE, 0xC8, 1, 48, 127, 48, 60, 127, 48, 72, 127, 48, 0xC8, 0, 0xFF } },
		[LONG_FX - BN5_DS_SFX_FIRST] = { 0, 64, 1, 10, { 0xE1, 240, 0, 0x81, STEADY, 60, 32, 0x87, 0x68, 0xFF } },
		[LOW_FX - BN5_DS_SFX_FIRST] = { 0, 63, 1, 10, { 0xE1, 240, 0, 0x81, STEADY, 60, 32, 0x87, 0x68, 0xFF } },
		[HIGH_FX - BN5_DS_SFX_FIRST] = { 0, 65, 1, 10, { 0xE1, 240, 0, 0x81, STEADY, 60, 32, 0x87, 0x68, 0xFF } },
		[SINGLE_FX - BN5_DS_SFX_FIRST] = { 0, 64, 2, 10, { 0xE1, 240, 0, 0x81, STEADY, 60, 32, 0x87, 0x68, 0xFF } },
		[VOICE_FX - BN5_DS_SFX_FIRST] = { 1, 64, 1, 1, { 0xFF } },
	};
	uint32_t at = 0;
	memset(to, 0, ROWS);
	put32(to + 24, COMMANDS);
	memset(to + ROWS, 0xFF, COMMANDS - ROWS);
	for (size_t i = 0; i < sizeof made / sizeof *made; ++i) {
		uint8_t *row = to + ROWS + ROW * (BN5_DS_SFX_FIRST + i);
		put32(row, at);
		memcpy(row + 4, (const uint8_t[]){ made[i].bank, 0, 127, 64, made[i].priority, made[i].player }, 6);
		memcpy(to + COMMANDS + at, made[i].commands, made[i].n);
		at += made[i].n;
	}
	return COMMANDS + at;
}

static void archive(void) {
	memset(sdat, 0, sizeof sdat);
	end = FILES;
	put32(sdat + 24, INFO);
	put32(sdat + 32, FAT);
	uint8_t *info = sdat + INFO;
	/* (its lists, a row of offsets each: the songs, the effects, one bank, its waves, the players) */
	enum { SONGS = 0x40, BANKS = 0x100, WAVES = 0x110, SONG = 0x120, EFFECTS = 0x280, PLAYERS = 0x290, EFFECT = 0x3F0, BANK = 0x400, ARC = 0x410, PLAYER = 0x420 };
	put32(info + 8, SONGS);
	put32(info + 8 + 4 * 1, EFFECTS);
	put32(info + 8 + 4 * 2, BANKS);
	put32(info + 8 + 4 * 3, WAVES);
	put32(info + 8 + 4 * 4, PLAYERS);
	put32(info + EFFECTS + 4, EFFECT);
	put32(info + BANKS + 4, BANK);
	put32(info + WAVES + 4, ARC);
	put16(info + EFFECT, EFFECTS_FILE);
	put16(info + BANK, 0);
	put16(info + ARC, 1);
	/* (player 1 takes three effects at once, player 2 one, for want of a record) */
	put32(info + PLAYERS + 4 + 4 * 1, PLAYER);
	info[PLAYER] = 3;

	uint8_t bank[160] = { 0 };
	put32(bank + 56, INSTRUMENTS);
	for (uint32_t i = 0; i < INSTRUMENTS; ++i) {
		uint8_t *tone = bank + 80 + 16 * i;
		put32(bank + 60 + 4 * i, (i == PULSE ? 2 : i == NOISE ? 3 : 1) | (80 + 16 * i) << 8);
		put16(tone, i == PULSE ? 1 : (uint16_t)i);   /* (its wave, or its duty) */
		memcpy(tone + 4, (const uint8_t[]){ 60, 127, 127, 127, 127, 64 }, 6);   /* at once at its level, held, gone at once */
	}
	file(0, bank, sizeof bank);
	uint8_t waves[1024] = { 0 };
	uint32_t at = 128;
	put32(waves + 56, 2);
	for (int i = 0; i < 2; ++i) {
		put32(waves + 60 + 4 * i, at);
		at += wave(waves + at, i);
	}
	file(1, waves, at);

	/* (0xE1 its tempo, a tick of the song to one of the driver's; 0x81 an instrument; a note: key, velocity, ticks) */
	static const uint8_t jingle[] = { 0xE1, 240, 0, 0x81, STEADY, 60, 127, 96, 0xFF };
	static const uint8_t round[] = { 0xE1, 240, 0, 0x81, SINE, 60, 127, 48, 0x94, 5, 0, 0, 0xFF };
	static const uint8_t higher[] = { 0xE1, 240, 0, 0x81, SINE, 72, 127, 48, 0x94, 5, 0, 0, 0xFF };
	static uint8_t crowd[12 + 17 * 3];
	memcpy(crowd, (const uint8_t[]){ 0xE1, 240, 0, 0x81, STEADY, 0xC7, 0 }, 7);
	for (int i = 0; i < 17; ++i) memcpy(crowd + 7 + 3 * i, (const uint8_t[]){ (uint8_t)(40 + i), 32, 96 }, 3);
	memcpy(crowd + 7 + 17 * 3, (const uint8_t[]){ 0x80, 100, 0xFF }, 3);
	static const uint8_t *const songs[] = { NULL, jingle, round, higher, crowd, jingle };
	static const uint32_t sizes[] = { 0, sizeof jingle, sizeof round, sizeof higher, sizeof crowd, sizeof jingle };
	for (uint32_t i = 1; i <= BN5_DS_LAST_MUSIC; ++i) {
		uint32_t k = i <= HALF ? i : JINGLE;
		uint8_t sequence[28 + sizeof crowd] = { 0 };
		memcpy(sequence + 28, songs[k], sizes[k]);
		put32(info + SONGS + 4 + 4 * i, SONG + 8 * i);
		put16(info + SONG + 8 * i, (uint16_t)(1 + i));
		info[SONG + 8 * i + 6] = i == HALF ? 64 : 127;
		file((int)(1 + i), sequence, 28 + sizes[k]);
	}
	static uint8_t rows[0x1800];
	file(EFFECTS_FILE, rows, effects(rows));
}

/* ---- the songs ---- */

static int16_t out[48000][2];

/* `frames` of the game's player alone */
static void hear(DsPlayer p, int frames, int share) {
	memset(out, 0, sizeof out);
	ds_song_mix(p, &out[0][0], frames, share);
}

static bool about(int x, int y, int by) { return x >= y - by && x <= y + by; }

/* a sound's times up through nothing in `n` of the last frames heard, from `at` on */
static int rises(int at, int n) {
	int up = 0;
	for (int i = at + 1; i < at + n; ++i) up += out[i - 1][0] < 0 && out[i][0] >= 0;
	return up;
}

static int peak(int at, int n) {
	int most = 0;
	for (int i = at; i < at + n; ++i) most = abs(out[i][0]) > most ? abs(out[i][0]) : most;
	return most;
}

static void test_archive(void) {
	CHECK(!rom_ds_songs() && !ds_song_has(JINGLE), "no cartridge, no songs");
	CHECK(!rom_ds_songs_keep(sdat, end - 32) && !ds_song_has(JINGLE), "an archive cut short is refused");
	CHECK(rom_ds_songs_keep(sdat, end) && ds_song_has(JINGLE) && ds_song_has(BN5_DS_LAST_MUSIC), "an archive kept");
	CHECK(!ds_song_has(0) && !ds_song_has(BN5_DS_LAST_MUSIC + 1), "its songs from 1 to 41");
	memset(sdat + FILES, 0xAA, sizeof sdat - FILES);   /* (the songs are copies) */
}

/* A steady wave tells a volume: full, to both sides alike, half of it to
 * each. The song's own volume counts by its first power */
static void test_level(void) {
	ds_song_start(DS_OF_GAME, JINGLE, 0);
	CHECK(ds_song_on(DS_OF_GAME) == JINGLE, "a song on");
	hear(DS_OF_GAME, 9600, 256);
	int full = out[9599][0];
	CHECK(full > 1000 && about(out[9599][1], full, 1), "a full level: %d and %d", full, out[9599][1]);
	hear(DS_OF_GAME, 4800, 128);
	CHECK(about(out[4799][0], full / 2, 2), "half the music's volume: %d of %d", out[4799][0], full);
	ds_song_follow(DS_OF_GAME, (DsHeard){ .level = 64, .tempo = 256 });
	hear(DS_OF_GAME, 4800, 256);
	CHECK(about(out[4799][0], full / 4, 2), "a quarter of its own: %d of %d", out[4799][0], full);
	ds_song_start(DS_OF_PET, HALF, 0);
	hear(DS_OF_PET, 9600, 256);
	CHECK(about(out[9599][0], full * 64 / 127, full / 50), "a song at 64 of 127: %d of %d", out[9599][0], full);
	ds_song_hold(DS_OF_PET, true);
	/* (sixteen channels: the seventeenth note takes one's place) */
	ds_song_start(DS_OF_ENGINE, CROWD, 0);
	hear(DS_OF_ENGINE, 9600, 256);
	int sixteen = out[9599][0];
	CHECK(about(sixteen, 16 * full * 32 * 32 / (127 * 127), full / 20), "sixteen notes of seventeen: %d, one at full %d", sixteen, full);
	uint8_t levels[4];
	int tracks;
	CHECK(ds_song_state(DS_OF_ENGINE, levels, 4, &tracks) == 0 && tracks == 1 && levels[0] > 0, "its one track sounds");
	ds_song_hold(DS_OF_ENGINE, true);
}

/* 96 ticks of the song at a tick each of the driver's 191.95 a second: half a second, then nothing */
static void test_end(void) {
	ds_song_start(DS_OF_GAME, JINGLE, 0);
	hear(DS_OF_GAME, 48000, 256);
	CHECK(out[20000][0] > 1000 && !out[26000][0], "a jingle of half a second: %d, then %d", out[20000][0], out[26000][0]);
	CHECK(ds_song_on(DS_OF_GAME) == -1, "it has ended");
	ds_song_start(DS_OF_GAME, JINGLE, 48);
	hear(DS_OF_GAME, 48000, 256);
	CHECK(!out[1000][0] && ds_song_on(DS_OF_GAME) == -1, "begun past its note: nothing to hear");
	ds_song_start(DS_OF_GAME, JINGLE, 0);
	ds_song_follow(DS_OF_GAME, (DsHeard){ .level = 256 });
	hear(DS_OF_GAME, 48000, 256);
	CHECK(out[47999][0] > 1000 && ds_song_on(DS_OF_GAME) == JINGLE, "its tempo stalled: the note goes on");
	ds_song_follow(DS_OF_GAME, (DsHeard){ .level = 256, .tempo = 128 });
	hear(DS_OF_GAME, 40000, 256);
	CHECK(ds_song_on(DS_OF_GAME) == JINGLE, "at half its tempo not yet at its end");
	hear(DS_OF_GAME, 16000, 256);
	CHECK(ds_song_on(DS_OF_GAME) == -1, "... and then at it");
}

/* A wave of 64 samples to the round at a timer of 512: 16,756,991 / 512 / 64 = 511.4 Hz, an octave up twice that.
 * Its notes are a quarter of a second */
static void test_pitch(void) {
	uint8_t levels[1];
	int tracks;
	ds_song_start(DS_OF_GAME, ROUND, 0);
	hear(DS_OF_GAME, 48000, 256);
	CHECK(about(rises(1000, 9600), 102, 1), "its pitch: %d rounds in a fifth of a second", rises(1000, 9600));
	int loops = ds_song_state(DS_OF_GAME, levels, 1, &tracks);
	CHECK(about(loops, 3, 1), "round %d times in a second, 48 ticks each", loops);
	ds_song_follow(DS_OF_GAME, (DsHeard){ .level = 256, .tempo = 256, .pitch = 12 * DS_SEMITONE });
	hear(DS_OF_GAME, 48000, 256);
	CHECK(about(rises(1000, 9600), 205, 1), "turned up an octave: %d rounds in a fifth of a second", rises(1000, 9600));
	ds_song_start(DS_OF_CLIP, HIGHER, 0);
	hear(DS_OF_CLIP, 32000, 256);
	CHECK(about(rises(1000, 6400), 205, 1), "an octave up, at a video's rate: %d rounds in a fifth of a second", rises(1000, 6400));
	ds_song_hold(DS_OF_CLIP, true);
}

static void test_hold(void) {
	ds_song_start(DS_OF_GAME, ROUND, 0);
	hear(DS_OF_GAME, 4800, 256);
	ds_song_hold(DS_OF_GAME, true);
	hear(DS_OF_GAME, 4800, 256);
	CHECK(peak(0, 100) > 1000 && !peak(600, 4200), "held: silent in ten milliseconds");
	ds_song_hold(DS_OF_GAME, false);
	hear(DS_OF_GAME, 4800, 256);
	CHECK(about(rises(0, 4800), 51, 2), "... and on again: %d", rises(0, 4800));
	hear(DS_OF_GAME, 48000, 256);
	int full = peak(0, 48000);
	/* (32 sixtieths: 25,600 samples) */
	ds_song_fade(DS_OF_GAME, 2);
	hear(DS_OF_GAME, 48000, 256);
	CHECK(about(peak(11800, 2000), full / 2, full / 12) && peak(24000, 1000) > 0 && !peak(25700, 20000),
		"faded: %d halfway of %d, %d near its end, %d after it", peak(11800, 2000), full, peak(24000, 1000), peak(25700, 20000));
	CHECK(ds_song_on(DS_OF_GAME) == -1, "a faded song is over");
	ds_song_start(DS_OF_GAME, JINGLE, 0);
	hear(DS_OF_GAME, 2000, 256);
	int first = 0;
	while (first < 1900 && !out[first][0]) ++first;
	CHECK(first < 1000 && out[first + 60][0] > 1000, "a song after it at its level at once: %d", out[first + 60][0]);
	ds_song_stop(DS_OF_GAME);
	CHECK(ds_song_on(DS_OF_GAME) == -1, "a song stopped is over");
	hear(DS_OF_GAME, 4800, 256);
	CHECK(peak(0, 100) > 1000 && !peak(600, 4200), "... cut in ten milliseconds");
}

/* ---- the effects ---- */

static void effects_hear(int frames, int share) {
	memset(out, 0, sizeof out);
	ds_effects_mix(DS_EFFECTS_OF_GAME, &out[0][0], frames, share);
}

/* whether these are the effects that sound, 0 none, in any order */
static bool sounding(int a, int b, int c) {
	DsEffectHeard h[DS_EFFECTS_MOST];
	int n = ds_effects_heard(DS_EFFECTS_OF_GAME, h), want[3] = { a, b, c }, wanted = 0;
	for (int i = 0; i < 3; ++i) {
		int at = 0;
		if (!want[i]) continue;
		++wanted;
		while (at < n && h[at].id != want[i]) ++at;
		if (at == n) return false;
		h[at].id = 0;
	}
	return n == wanted;
}

static void test_effect_sounds(void) {
	CHECK(ds_effect_has(LEVEL_FX) && !ds_effect_has(VOICE_FX) && !ds_effect_has(NO_FX) && !ds_effect_has(ROUND), "the effects of bank 0 alone");
	/* (48 ticks, a quarter of a second) */
	ds_effect_start(DS_EFFECTS_OF_GAME, LEVEL_FX);
	effects_hear(48000, 256);
	int full = out[9600][0];
	CHECK(full > 1000 && about(out[9600][1], full, 1) && !out[14000][0] && sounding(0, 0, 0), "a level for a quarter of a second: %d, then %d", full, out[14000][0]);
	ds_effect_start(DS_EFFECTS_OF_GAME, LEVEL_FX);
	effects_hear(9600, 64);
	CHECK(about(out[9599][0], full / 4, 2), "at a quarter of the volume: %d of %d", out[9599][0], full);
	ds_effects_mix(DS_EFFECTS_OF_GAME, NULL, 9600, 64);
	CHECK(sounding(0, 0, 0), "gone by unheard, it ends as it would have");

	/* 16,756,991 / 8006 / 8 = 261.6 Hz, two of its eight steps up */
	ds_effect_start(DS_EFFECTS_OF_GAME, PULSE_FX);
	effects_hear(12000, 256);
	int up = 0;
	for (int i = 1000; i < 10600; ++i) up += out[i][0] > 0;
	CHECK(about(rises(1000, 9600), 52, 1) && about(up, 2400, 100), "a pulse: %d rounds in a fifth of a second, %d of 9600 samples up", rises(1000, 9600), up);
	/* (a bit of its register's a step, 419 of them in a fifth of a second) */
	effects_hear(48000, 256);
	ds_effect_start(DS_EFFECTS_OF_GAME, NOISE_FX);
	effects_hear(12000, 256);
	up = 0;
	for (int i = 1000; i < 10600; ++i) up += out[i][0] > 0;
	CHECK(about(rises(1000, 9600), 105, 35) && about(up, 4800, 1600), "noise: %d rises in a fifth of a second, %d of 9600 samples up", rises(1000, 9600), up);
	effects_hear(48000, 256);

	/* a sine an octave under its own pitch, at it and above it, 48 ticks each, without a gap */
	ds_effect_start(DS_EFFECTS_OF_GAME, TIED_FX);
	effects_hear(40000, 256);
	int least = 1 << 15;
	for (int i = 1000; i < 35000; i += 200) least = peak(i, 200) < least ? peak(i, 200) : least;
	CHECK(about(rises(1000, 9600), 51, 1) && about(rises(13000, 9600), 102, 1) && about(rises(25200, 9600), 205, 2) && least > 1000,
		"notes tied: %d, %d and %d rounds in a fifth of a second, no quieter than %d", rises(1000, 9600), rises(13000, 9600), rises(25200, 9600), least);
	CHECK(!peak(37500, 2000) && sounding(0, 0, 0), "... until it is untied");
}

/* Player 1 takes three. The fourth takes the lowest's place, the first
 * begun of equals; where all are higher than itself it is refused */
static void test_effect_places(void) {
	ds_effect_start(DS_EFFECTS_OF_GAME, LONG_FX);
	ds_effect_start(DS_EFFECTS_OF_GAME, LOW_FX);
	ds_effect_start(DS_EFFECTS_OF_GAME, HIGH_FX);
	effects_hear(4800, 256);
	int three = out[4799][0];
	CHECK(sounding(LONG_FX, LOW_FX, HIGH_FX), "three at once");
	ds_effect_start(DS_EFFECTS_OF_GAME, HIGH_FX);
	CHECK(sounding(LONG_FX, HIGH_FX, HIGH_FX), "the lowest gives way");
	ds_effect_start(DS_EFFECTS_OF_GAME, LOW_FX);
	CHECK(sounding(LONG_FX, HIGH_FX, HIGH_FX), "a lower one is refused");
	ds_effect_start(DS_EFFECTS_OF_GAME, SINGLE_FX);
	ds_effect_start(DS_EFFECTS_OF_GAME, SINGLE_FX);
	effects_hear(4800, 256);
	DsEffectHeard h[DS_EFFECTS_MOST];
	CHECK(ds_effects_heard(DS_EFFECTS_OF_GAME, h) == 4 && about(out[4799][0], three * 4 / 3, three / 50), "another player's one beside them: %d, three were %d", out[4799][0], three);
	CHECK(h[0].wave > 0 && !h[0].pulse && !h[0].noise, "how loud it is told: %d", h[0].wave);
	/* (a tick of the driver's, 250 samples, and the filter) */
	ds_effects_cut(DS_EFFECTS_OF_GAME);
	CHECK(sounding(0, 0, 0), "all cut");
	effects_hear(4800, 256);
	CHECK(peak(0, 100) > three && !peak(600, 4200), "... at once: %d, then %d", peak(0, 100), peak(600, 4200));
	ds_effect_start(DS_EFFECTS_OF_GAME, LONG_FX);
	effects_hear(4800, 256);
	ds_effects_drop(DS_EFFECTS_OF_GAME);
	effects_hear(4800, 256);
	CHECK(!peak(0, 4800) && sounding(0, 0, 0), "all gone");
}

/* ---- BN6's player followed ---- */

/* its RAM: the player and two tracks, the first of them ended */
static uint8_t player[MP2K_PLAYER_BYTES], tracks[2 * BN6_TRACK_SIZE];
#define TRACKS 0x02001000u

static void ram_read(uint32_t addr, uint8_t *to, uint32_t size) {
	if (addr == BN6_MUSIC_PLAYER) memcpy(to, player, size);
	else memcpy(to, tracks + (addr - TRACKS), size);
}

static void player_is(uint32_t header, uint32_t status, uint32_t clock) {
	memset(player, 0, sizeof player);
	memset(tracks, 0, sizeof tracks);
	put32(player + BN6_MPLAY_SONG, header);
	put32(player + 4, status);
	put32(player + BN6_MPLAY_CLOCK, clock);
	put16(player + BN6_MPLAY_TEMPO_U, 256);
	put32(player + BN6_MPLAY_TRACK_LIST, TRACKS);
	tracks[BN6_TRACK_SIZE + BN6_TRACK_VOL_X] = 0x40;
}

/* m4aMPlayFadeOut's, a step every four frames, `left` of them to the next */
static void fade_is(int level, int left) {
	put16(player + BN6_MPLAY_FADE_OI, 4);
	put16(player + BN6_MPLAY_FADE_OC, (uint16_t)left);
	put16(player + BN6_MPLAY_FADE_OV, (uint16_t)level);
}

static DsHeard heard(void) {
	DsCopy c;
	ds_copy_read(&c, ram_read);
	return c.heard;
}

static void test_copy(void) {
	player_is(0x09000000, 2, 1);
	DsHeard h = heard();
	CHECK(h.level == 256 && h.tempo == 256 && !h.pitch, "as it is: level %d tempo %d pitch %d", h.level, h.tempo, h.pitch);
	put16(player + BN6_MPLAY_TEMPO_U, 0x11A);
	tracks[BN6_TRACK_SIZE + BN6_TRACK_VOL_X] = 0x20;
	tracks[BN6_TRACK_SIZE + BN6_TRACK_KEY_X] = 1;
	h = heard();
	CHECK(h.level == 128 && h.tempo == 0x11A && h.pitch == DS_SEMITONE, "half as loud, faster, a semitone up: %d %d %d", h.level, h.tempo, h.pitch);
	tracks[BN6_TRACK_SIZE + BN6_TRACK_KEY_X] = 0xFE;
	tracks[BN6_TRACK_SIZE + BN6_TRACK_PITCH_X] = 0x80;
	h = heard();
	CHECK(h.pitch == -DS_SEMITONE * 3 / 2, "a semitone and a half down: %d", h.pitch);
	fade_is(128, 4);
	CHECK(heard().level == 128, "a fade: %d", heard().level);
	fade_is(128, 1);
	CHECK(heard().level == 116, "... between two steps: %d", heard().level);
	fade_is(128 | 2, 1);
	CHECK(heard().level == 140, "... and one that comes in: %d", heard().level);
}

/* a frame of the game's, its player holding a copy of `song` */
static void frame(DsFollow *f, int song) {
	DsCopy c;
	ds_copy_read(&c, ram_read);
	ds_follow(f, DS_OF_GAME, &c, song);
}

static void test_follow(void) {
	DsFollow f = { 0 };
	const uint32_t stopped = BN6_MUSIC_STOPPED;
	ds_follow_reset(&f, DS_OF_GAME);
	player_is(0x09000000, 2, 1);
	frame(&f, 0);
	CHECK(!f.song && ds_song_on(DS_OF_GAME) != ROUND, "a song of BN6's is none of ours");
	frame(&f, ROUND);
	CHECK(f.song == ROUND && ds_song_on(DS_OF_GAME) == ROUND, "one of the DS's begins with it");
	hear(DS_OF_GAME, 24000, 256);
	CHECK(peak(1000, 9000) > 1000, "... and sounds");
	int full = peak(1000, 9000);
	player_is(0x09000000, 2, 20);
	fade_is(128, 4);
	frame(&f, ROUND);
	hear(DS_OF_GAME, 24000, 256);
	CHECK(about(peak(1000, 9000), full / 2, full / 50), "its fade followed: %d of %d", peak(1000, 9000), full);
	player_is(0x09000000, stopped, 30);
	frame(&f, ROUND);
	CHECK(f.held && !f.over, "a fade's end holds it");
	player_is(0x09000000, 2, 1);
	frame(&f, ROUND);
	hear(DS_OF_GAME, 24000, 256);
	CHECK(!f.held && about(peak(1000, 9000), full, full / 50), "begun again after it: %d of %d", peak(1000, 9000), full);
	player_is(0x09000000, stopped | 2, 40);
	frame(&f, ROUND);
	CHECK(f.held, "stopped with its tracks kept: held");
	player_is(0x09000000, 2, 41);
	frame(&f, ROUND);
	CHECK(!f.held && f.copy.clock == 41, "... and it goes on");
	player_is(0x09000040, 2, 1);
	frame(&f, JINGLE);
	CHECK(f.song == JINGLE && ds_song_on(DS_OF_GAME) == JINGLE, "another song in its place");
	player_is(0x09000040, stopped, 48);
	frame(&f, JINGLE);
	CHECK(f.over && !f.held && ds_song_on(DS_OF_GAME) == JINGLE, "the copy at its end: ours comes to its own");
	ds_follow_hold(&f, DS_OF_GAME);
	CHECK(f.held, "held under a screen with music of its own");
	/* (a state loaded: a quarter of the note left of 96 ticks, two to a clock of BN6's) */
	ds_follow_reset(&f, DS_OF_GAME);
	player_is(0x09000040, 2, 47);
	frame(&f, JINGLE);
	hear(DS_OF_GAME, 4800, 256);
	CHECK(ds_song_on(DS_OF_GAME) == -1, "a state loaded late in a song: on from there");
	frame(&f, 0);
	CHECK(!f.song, "BN6's own again");
}

int test_ds_song(void) {
	archive();
	test_archive();
	if (failures) return failures;
	test_level();
	test_end();
	test_pitch();
	test_hold();
	test_effect_sounds();
	test_effect_places();
	test_copy();
	test_follow();
	return failures;
}

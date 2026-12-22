/* The DS's sound driver (src/audio/ds_song.h) on a sound archive made up
 * here: songs that begin, end, go round, fade and are held, their pitch and
 * level by the DS's own arithmetic, and BN6's music player followed
 * (ds_follow.h). What it plays of Double Team DS's is held against the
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
#include "ds_follow.h"
#include "ds_song.h"
#include "mp2k_layout.h"
#include "rom_ds_music.h"
#include "rom_ds_songs.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

void audio_lock(void) {}
void audio_unlock(void) {}

/* ---- the archive: songs of one sequence each, two instruments ---- */

enum { INFO = 0x40, FAT = 0x800, FILES = 0x1000, LEVEL = 8000, WAVE = 512, PERIOD = 64, TIMER = 512 };
enum { STEADY, SINE };   /* its instruments: a level held, for the volumes; a sine, for the pitch */
enum { JINGLE = 1, ROUND, HIGHER, CROWD, HALF };   /* its songs */
static uint8_t sdat[0x4000];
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

static void archive(void) {
	memset(sdat, 0, sizeof sdat);
	end = FILES;
	put32(sdat + 24, INFO);
	put32(sdat + 32, FAT);
	uint8_t *info = sdat + INFO;
	/* (its lists, a row of offsets each: the songs, one bank, its waves) */
	enum { SONGS = 0x40, BANKS = 0x100, WAVES = 0x110, SONG = 0x120, BANK = 0x400, ARC = 0x410 };
	put32(info + 8, SONGS);
	put32(info + 8 + 4 * 2, BANKS);
	put32(info + 8 + 4 * 3, WAVES);
	put32(info + BANKS + 4, BANK);
	put32(info + WAVES + 4, ARC);
	put16(info + BANK, 0);
	put16(info + ARC, 1);

	uint8_t bank[128] = { 0 };
	put32(bank + 56, 2);
	for (uint32_t i = 0; i < 2; ++i) {
		uint8_t *tone = bank + 80 + 16 * i;
		put32(bank + 60 + 4 * i, 1 | (80 + 16 * i) << 8);
		put16(tone, (uint16_t)i);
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
	test_copy();
	test_follow();
	return failures;
}

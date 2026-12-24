/* The game's music under the engine's screens (audio.h, music_carry_held):
 * its RAM read and written back, its registers, the course of a hold. */
#include "audio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "emu.h"
#include "emu_sound.h"
#include "mp2k.h"
#include "mp2k_carry.h"
#include "music_game.h"
#include "platform.h"

#define IO 0x04000000u

static enum { CARRY_NONE, CARRY_GAME, CARRY_OWN } carry;
static Mp2kGameMusic taken;   /* the game's music as the engine took it */
static bool in_place;         /* ... and its sound's place with it (music_carry_still) */

/* the game's music as its RAM holds it */
void music_game_read(Mp2kGameMusic *g) {
	emu_read_bytes(BN6_MUSIC_PLAYER, g->player, sizeof g->player);
	for (int i = 0; i < MP2K_CARRY_TRACKS; ++i) emu_read_bytes(mp2k_carry_track_at(i), g->track[i], sizeof g->track[i]);
	emu_read_bytes(BN6_SOUND_CHANS, g->ds[0], sizeof g->ds);
	emu_read_bytes(BN6_SOUND_CGB_CHANS, g->cgb[0], sizeof g->cgb);
	g->reverb = emu_read8(BN6_SOUND_REVERB);
	g->c15 = emu_read8(BN6_SOUND_C15);
}

void music_game_write(const Mp2kGameMusic *g, const Mp2kWrite *writes, int n) {
	emu_write(BN6_MUSIC_PLAYER, g->player, sizeof g->player);
	for (int i = 0; i < MP2K_CARRY_TRACKS; ++i) emu_write(mp2k_carry_track_at(i), g->track[i], sizeof g->track[i]);
	emu_write(BN6_SOUND_CHANS, g->ds[0], sizeof g->ds);
	emu_write(BN6_SOUND_CGB_CHANS, g->cgb[0], sizeof g->cgb);
	for (int i = 0; i < n; ++i) emu_write32(writes[i].at, writes[i].value);
}

/* the game's own PSG registers */
static uint8_t game_read8(int reg) { return emu_read8(IO + (uint32_t)reg); }
static void game_write8(int reg, uint8_t v) { emu_io_write8(IO + (uint32_t)reg, v); }
static void game_write32(int reg, uint32_t v) { emu_io_write32(IO + (uint32_t)reg, v); }
const Mp2kRegs music_game_regs = { game_read8, game_write8, game_write32 };

void music_game_begin(uint32_t header) {
	Mp2kGameMusic g;
	Mp2kWrite writes[MP2K_CARRY_WRITES];
	music_game_read(&g);
	audio_lock();
	mp2k_game_rom(emu_rom_byte);
	int n = mp2k_carry_begin(&g, header) ? mp2k_carry_out(&g, &music_game_regs, writes) : -1;
	mp2k_game_rom(NULL);
	audio_unlock();
	if (n < 0) return;
	music_game_write(&g, writes, n);
	emu_write8(BN6_SOUND_REVERB, g.reverb);
}

/* ---- the check (CYBERWORLD_CARRY_CHECK=N:M:HOW@FRAME): at the engine's
 * frame FRAME the game's music handed to the engine for N frames and given
 * back (HOW 1), or left to the game those N (HOW 0), then M frames of the
 * game; the music's state and the PSG's registers on stderr, and the game
 * ends. Two runs' lines are the same where the hand-over is exact
 * (docs/engine/emulation/engine-sound.md, The game's music under the
 * engine's screens). ---- */

static void check_line(const char *what, const uint8_t *x, int n) {
	fprintf(stderr, "carrycheck %s:", what);
	for (int i = 0; i < n; ++i) fprintf(stderr, " %02X", x[i]);
	fprintf(stderr, "\n");
}

static void check(void) {
	static int at = -2, frames, then, how;
	if (at == -2) {
		const char *spec = getenv("CYBERWORLD_CARRY_CHECK");
		at = -1;
		if (spec && sscanf(spec, "%d:%d:%d@%d", &frames, &then, &how, &at) != 4) at = -1;
	}
	if (at < 0 || P.frame != (uint64_t)at || !mp2k_carry_track_at(0)) return;
	music_game_read(&taken);
	if (how) {
		Mp2kWrite w[MP2K_CARRY_WRITES];
		audio_lock();
		mp2k_game_rom(emu_rom_byte);
		mp2k_carry_in(&taken);
		for (int f = 0; f < frames; ++f) mp2k_frame();
		int n = mp2k_carry_out(&taken, &music_game_regs, w);
		mp2k_game_rom(NULL);
		audio_unlock();
		music_game_write(&taken, w, n);
	} else
		for (int f = 0; f < frames; ++f) emu_frame(0);
	for (int f = 0; f < then; ++f) emu_frame(0);
	Mp2kGameMusic g;
	music_game_read(&g);
	check_line("player", g.player, MP2K_PLAYER_BYTES);
	for (int i = 0; i < MP2K_CARRY_TRACKS; ++i) check_line("track", g.track[i], MP2K_TRACK_BYTES);
	for (int c = 0; c < MP2K_DS_MAX + MP2K_CGB; ++c) check_line("channel", c < MP2K_DS_MAX ? g.ds[c] : g.cgb[c - MP2K_DS_MAX], MP2K_CHAN_BYTES);
	uint8_t io[0x40];
	for (uint32_t i = 0; i < sizeof io; ++i) io[i] = emu_read8(IO + 0x60 + i);
	check_line("psg", io, sizeof io);
	exit(0);
}

/* ---- a hold ---- */

static bool can_take(void) {
	/* (one of Double Team DS's goes on by itself: music_ds_frame) */
	return carry == CARRY_NONE && emu_ready() && audio_on() && mp2k_carry_track_at(0) && !music_ds_plays();
}

/* the game's ring of its last mixes (BN6_SOUND_RING) */
static void ring_read(int8_t ring[2][MP2K_RING]) {
	emu_read_bytes(BN6_SOUND_RING, (uint8_t *)ring[0], MP2K_RING);
	emu_read_bytes(BN6_SOUND_RING_LEFT, (uint8_t *)ring[1], MP2K_RING);
}

/* the song taken where the game plays one; `still`: heard in the place of
 * the game's own sound to the sample, no screen's sounds over the seam */
static bool take(bool still) {
	int8_t ring[2][MP2K_RING];
	music_game_read(&taken);
	if (!mp2k_carry_plays(&taken)) return false;
	ring_read(ring);
	int count = emu_read8(BN6_SOUND_DMA_COUNT);
	audio_lock();
	mp2k_game_rom(emu_rom_byte);
	in_place = still && mp2k_ring_in((const int8_t (*)[MP2K_RING])ring, count);
	if (in_place) audio_in_place(true);
	bool ok = mp2k_carry_in(&taken);
	audio_unlock();
	if (ok) carry = CARRY_GAME;
	return ok;
}

void music_carry_still(void) {
	if (can_take()) take(true);
}

void music_carry_held(void) {
	if (!can_take() || take(false)) return;
	/* (none the game plays: the NaviCust's theme, the song of BN6's own
	 * screen of the PET's, faded out as the game runs again) */
	audio_play_song(BN6_SONG_NAVI_CUSTOMIZER, true);
	carry = CARRY_OWN;
}

void music_carry_resume(void) {
	check();
	if (carry == CARRY_OWN) audio_music_id(0);
	if (carry != CARRY_GAME) {
		carry = CARRY_NONE;
		return;
	}
	carry = CARRY_NONE;
	/* (given back only to the game as it was taken: one loaded meanwhile,
	 * a test battle's snapshot, keeps its own) */
	Mp2kGameMusic now;
	music_game_read(&now);
	bool same = !memcmp(&now, &taken, sizeof now);
	Mp2kWrite writes[MP2K_CARRY_WRITES];
	int n = -1;
	int8_t ring[2][MP2K_RING];
	int count = emu_read8(BN6_SOUND_DMA_COUNT);
	audio_lock();
	if (in_place && same) {
		/* (what the engine has not played of its last frame first; the
		 * game's own after it, joined, as its FIFOs still hold what came
		 * next when it was taken, 2.5 ms of it) */
		int16_t rest[EMU_SOUND_JOIN * 2];
		for (int got; (got = audio_rest(rest, EMU_SOUND_JOIN)) > 0;) emu_sound_put(rest, got);
		emu_sound_join(rest, audio_next(rest, EMU_SOUND_JOIN));
		mp2k_ring_out(ring, count);
	}
	if (same) n = mp2k_carry_out(&taken, &music_game_regs, writes);
	else mp2k_carry_drop();
	mp2k_game_rom(NULL);
	if (in_place) audio_in_place(false);
	audio_unlock();
	if (n >= 0) music_game_write(&taken, writes, n);
	if (in_place && same) {
		emu_write(BN6_SOUND_RING, ring[0], MP2K_RING);
		emu_write(BN6_SOUND_RING_LEFT, ring[1], MP2K_RING);
	}
	in_place = false;
}

void music_carry_drop(void) {
	if (carry == CARRY_GAME) {
		audio_lock();
		if (in_place) audio_in_place(false);
		in_place = false;
		mp2k_carry_drop();
		mp2k_game_rom(NULL);
		audio_unlock();
	} else if (carry == CARRY_OWN) audio_music_id(0);
	carry = CARRY_NONE;
}

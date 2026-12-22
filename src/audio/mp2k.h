/* MP2K, BN6's sound engine, run by the engine for the screens before and
 * beside the game (the title, the run's setup, Options, SAVES, the PET's
 * screens over the held game): the library's own logic read from BN6's
 * code (bn6f's disassembly of it, Nintendo's "m4a"; docs/rom/sound.md,
 * BN6's sound engine), its data the player's ROM's, so a song plays as BN6
 * plays it. mp2k_frame is one GBA frame of it: what the library's VCOUNT
 * interrupt runs (m4aSoundVSync, then SoundMain: every music player, the
 * PSG's driver, the mixer), its mix and the PSG's registers handed to the
 * GBA's sound (gba_sound.h). Its state is mp2k_state.h's. */
#ifndef CW_MP2K_H
#define CW_MP2K_H

#include <stdbool.h>
#include <stdint.h>

/* The engine as BN6's start leaves it (m4aSoundInit, MPlayExtender,
 * m4aSoundMode): false without BN6's ROM. */
bool mp2k_init(void);
/* A song of BN6's song table on the player the table names (m4aSongNumStart) */
void mp2k_song_start(int song);
/* The player that plays `song` faded out over 16 x `speed` frames
 * (m4aMPlayFadeOut), a fade under way going on at that speed */
void mp2k_song_fade(int song, int speed);
/* Whether `song`'s player plays a song; whether anything sounds at all
 * (a player playing, a channel still on) */
bool mp2k_song_playing(int song);
bool mp2k_busy(void);
/* ... the same for a song of ROM `rom`: 0 BN6's, 1 + XRomId another
 * game's (rom.h, XR), its own song table's, its own data, on BN6's code
 * (BN5's library is BN6's: docs/rom/bn5-world.md, Another game's songs);
 * nothing where that ROM is not there */
void mp2k_song_start_in(int rom, int song);
void mp2k_song_fade_in(int rom, int song, int speed);
void mp2k_song_stop_in(int rom, int song);
/* While song `song` of ROM `rom` plays: the times its first track has gone
 * back to its loop since it began (-1 where it does not play), and its
 * tracks' loudness now (0-255 each, at most `max`, its channels'
 * envelopes): how many tracks it has (0 where it does not play) */
int mp2k_song_loops(int rom, int song);
int mp2k_song_levels(int rom, int song, uint8_t *out, int max);
/* The game's own ROM copy as its core holds it (patched, other games'
 * songs copied in: xsong.h), a byte at a bus address read by `read8`
 * (emu_rom_byte), on the sound's thread: what the game's music carried to
 * the engine reads (mp2k_carry.h), as ROM MP2K_ROM_GAME; NULL none (BN6's
 * is read then) */
#define MP2K_ROM_GAME 0xFF
void mp2k_game_rom(uint8_t (*read8)(uint32_t addr));
/* One GBA frame */
void mp2k_frame(void);
/* The music's player's share of the volume BN6 works out, and every
 * other's, in 256ths (SOUND_SHARE_ALL all of it, 0 none: sound_heard.h),
 * from their next frame, as the core's hook gives them (sound_quiet.h),
 * their notes played on, quieter or silent */
#define MP2K_MUSIC 31
void mp2k_shares_set(int music, int effects);
/* What it mixed this frame: per_frame samples of the right and left
 * channels (DMA A and B), and their count */
const int8_t *mp2k_mix_right(void);
const int8_t *mp2k_mix_left(void);
int mp2k_per_frame(void);

#endif

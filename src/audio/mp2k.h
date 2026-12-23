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
/* The music's player (MP2K_MUSIC) stopped, whatever it plays */
void mp2k_music_stop(void);
/* While song `song` of ROM `rom` plays: the times its first track has gone
 * back to its loop since it began (-1 where it does not play), and its
 * tracks' loudness now (0-255 each, at most `max`, its channels'
 * envelopes): how many tracks it has (0 where it does not play) */
int mp2k_song_loops(int rom, int song);
int mp2k_song_levels(int rom, int song, uint8_t *out, int max);
/* ... that song taken apart while it plays: track `track` at `level` 256ths
 * of its own loudness, its tempo at `factor` 256ths of its own (0 holds it
 * on the notes it is on), both until its player begins another song. It goes
 * on from its tick `tick`, further on than it is, at once. How far it has come, as mp2k_tune.h counts a song (from -TUNE_TICK, before
 * its first tick), MP2K_NO_PLACE where it does not play */
#define MP2K_NO_PLACE (-0x7FFFFFFF)
void mp2k_song_part(int rom, int song, int track, int level);
void mp2k_song_pace(int rom, int song, int factor);
void mp2k_song_from(int rom, int song, int tick);
int mp2k_song_place(int rom, int song);
/* The PET's song (audio.h, audio_pet_start), on a player of its own past
 * BN6's, whichever its song table names (mp2k_pet.c): begun, faded as
 * mp2k_song_fade, held where it is and on again from there. `level` its
 * share of the music's volume, in 256ths, and `tempo` the factor of its
 * tempo (0x100 its own), as the game's own song's stand. How often it has
 * gone round, -1 once it has ended (or is held), and its tracks' loudness
 * as mp2k_song_levels gives a song's, how many in *tracks */
void mp2k_pet_start(int rom, int song);
void mp2k_pet_fade(int speed);
void mp2k_pet_hold(bool held);
void mp2k_pet_follow(int level, int tempo);
int mp2k_pet_state(uint8_t *levels, int max, int *tracks);
/* The game's own ROM copy as its core holds it (patched, other games'
 * songs copied in: xsong.h), a byte at a bus address read by `read8`
 * (emu_rom_byte), on the sound's thread: what the game's music carried to
 * the engine reads (mp2k_carry.h), as ROM MP2K_ROM_GAME; NULL none (BN6's
 * is read then) */
#define MP2K_ROM_GAME 0xFF
void mp2k_game_rom(uint8_t (*read8)(uint32_t addr));
/* One GBA frame */
void mp2k_frame(void);
/* The music's players' share of the volume BN6 works out (MP2K_MUSIC,
 * BN6's, and the PET's), and every other's, in 256ths (SOUND_SHARE_ALL all of it, 0 none: sound_heard.h),
 * from their next frame, as the core's hook gives them (sound_quiet.h),
 * their notes played on, quieter or silent */
#define MP2K_MUSIC 31
void mp2k_shares_set(int music, int effects);
/* What it mixed this frame: per_frame samples of the right and left
 * channels (DMA A and B), and their count */
const int8_t *mp2k_mix_right(void);
const int8_t *mp2k_mix_left(void);
int mp2k_per_frame(void);
/* ... and what it mixed `back` frames before that (`side` 0 right, 1 left) */
const int8_t *mp2k_mix_before(int side, int back);
/* The ring of its last mixes in the place of the game's (BN6_SOUND_RING's
 * bytes, right then left, `count` its DMA's, BN6_SOUND_DMA_COUNT), so its
 * reverb and what is still to be heard are the game's (false: no such
 * count); and the game's made what the engine has mixed since, each part
 * where the game's DMA, stood still at `count`, comes to it */
#define MP2K_RING 1584
bool mp2k_ring_in(const int8_t ring[2][MP2K_RING], int count);
void mp2k_ring_out(int8_t ring[2][MP2K_RING], int count);

#endif

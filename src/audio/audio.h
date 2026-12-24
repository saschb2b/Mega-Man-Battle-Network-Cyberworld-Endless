/* Sound: music and effects played from the ROM's own sound engine data. */
#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
	SFX_CURSOR, SFX_SELECT, SFX_CONFIRM, SFX_CANCEL, SFX_ERROR,
	SFX_BUSTER, SFX_CHARGED, SFX_CHARGE_SHOT, SFX_CANNON, SFX_SWORD, SFX_THROW,
	SFX_EXPLODE, SFX_HIT, SFX_HURT, SFX_GUARD, SFX_RECOVER, SFX_WAVE, SFX_FLAME,
	SFX_THUNDER, SFX_WIND, SFX_GRAB, SFX_WARP, SFX_DASH, SFX_CUSTOM_OPEN,
	SFX_ITEM, SFX_JACK_IN, SFX_STEP,
	/* battle flow, as recorded from the original */
	SFX_ENCOUNTER, SFX_MATERIALIZE, SFX_CHIP_CURSOR, SFX_CHIP_SELECT, SFX_CHIP_OK,
	SFX_DESC_OPEN, SFX_DESC_CLOSE, SFX_GAUGE_FULL, SFX_DELETE, SFX_REVEAL, SFX_GOT, SFX_CHARGE_START,
	SFX_SHOCKWAVE, SFX_PICKAXE, SFX_LOW_HP, SFX_PAUSE, SFX_BOMB, SFX_GLEAM, SFX_COMPRESS,
	SFX_COUNT
} Sfx;

typedef enum { MUS_NONE, MUS_TITLE, MUS_NET, MUS_BATTLE, MUS_BOSS, MUS_WIN, MUS_UNDERNET, MUS_SHOP, MUS_GAMEOVER, MUS_CREDITS, MUS_SORROW, MUS_COUNT } Music;

bool audio_init(void);
/* The frame CYBERWORLD_SFX_LOG's lines name, set by the main loop. */
extern uint64_t audio_log_frame;
/* Replaces the engine's own sound with another source (48 kHz stereo frames);
 * NULL returns to it. */
typedef int (*AudioSource)(int16_t *out, int frames);
void audio_external(AudioSource src);
/* Temporarily play a finished movie over a held screen. */
void audio_movie(AudioSource src);
/* Without a device but with CYBERWORLD_AUDIO_DUMP, renders one frame of sound. */
void audio_frame(void);
bool audio_offline(void);
/* Whether there is sound to play on: a device, or the offline dump */
bool audio_on(void);
/* The engine's sound runs on the device's thread: a change of its state
 * from the frame's thread is made between these (music_carry.c) */
void audio_lock(void);
void audio_unlock(void);
void audio_sfx(Sfx s);
/* The start's chime (intro_chime.h), once, beside the songs at the
 * effects' volume. */
void audio_chime(void);
void audio_music(Music m);
void audio_set_volume(int music, int sfx); /* 0-10 */
#ifdef __EMSCRIPTEN__
/* The device held silent (true) or playing again: the browser page's menu. */
void audio_pause(bool on);
#endif
/* Play a song-table entry directly (music replaces, effects mix). */
void audio_play_song(int id, bool music);
void audio_music_id(int id);
/* The garden's songs (den_music.c): song `song` of ROM `rom` (0 BN6's, 1 +
 * XRomId another's: mp2k.h) begun on the player its table names and
 * stopped; while it plays, how often it has gone round (-1 where it does
 * not play; 0 where there is no sound to play it on, as if it played
 * quiet) and its tracks' loudness, 0-255, into `levels` (`max` at most,
 * how many in *tracks) */
void audio_song_start(int rom, int song);
void audio_song_stop(int rom, int song);
int audio_song_state(int rom, int song, uint8_t *levels, int max, int *tracks);
/* (bn5_gba.h: BN5's songs play from its other cartridge now. One begun
 * above stops, which its scene takes for its end) */
void audio_bn5_moved(void);
/* The PET's song (src/jukebox/pet_player.h), on a player of its own beside
 * BN6's (mp2k.h, mp2k_pet_start), which the game's music carried under a
 * screen or fast forward leaves alone: begun, faded over 16 x `speed`
 * frames, held where it is (true) and on again; `level` its share of the
 * music's volume and `tempo` its tempo's factor, both in 256ths;
 * audio_pet_state as audio_song_state (-1 held too). audio_pet_asked: the
 * Jukebox is up (true), its song heard even with the music off. */
void audio_pet_start(int rom, int song);
void audio_pet_fade(int speed);
void audio_pet_hold(bool held);
void audio_pet_follow(int level, int tempo);
int audio_pet_state(uint8_t *levels, int max, int *tracks);
void audio_pet_asked(bool on);
/* A sound of ROM `rom`'s own, by its number there, at the effects' volume */
void audio_sfx_from(int rom, int id);
/* A small game's own music (src/director/cafe_music.c): a song begun from
 * its top at the music's volume, unlike the Jukebox's, and at `share`
 * 256ths of it, for a cartridge that mixes louder than BN6 (rom.h's
 * numbers as above), and faded over 16 x `speed` frames. Its GBA frame is
 * the loop's sixtieth of a second, not 1/59.73, so a game's own count and
 * the song keep step: audio_theme_frame is how many it has played, -1
 * where none sounds. Call music_fast_held first, which gives the pace back
 * to the game's song. */
void audio_theme_start(int rom, int song, int share);
void audio_theme_fade(int speed);
void audio_theme_stop(void);
int audio_theme_frame(void);
/* ... taken apart, for a scene that plays with it (src/director/duty_roll.c;
 * docs/engine/emulation/engine-sound.md, A song taken apart): track `track`
 * brought to `level` 256ths of its own loudness over `frames`, so nothing
 * clicks, and its tempo to `factor` 256ths of its own, 0 to hold it on the
 * notes it is on. It goes on from tick `tick`, further on than it is, at once.
 * Another start has all of it back as the song has it.
 * audio_theme_place: how far the song has come, as mp2k_tune.h counts it,
 * AUDIO_NO_PLACE where none sounds or it has ended. One of Double Team
 * DS's, which the DS's driver plays, stays whole and has no place */
#define AUDIO_NO_PLACE (-0x7FFFFFFF)   /* mp2k.h, MP2K_NO_PLACE */
void audio_theme_part(int track, int level, int frames);
void audio_theme_pace(int factor);
void audio_theme_from(int tick);
int audio_theme_place(void);
/* A song rendered into a WAV file */
bool audio_render_wav(int rom, int song, int seconds, const char *path);

/* The game's music under the engine's own screens over a run (Options, the
 * touch controls' menu, the Library, a reward pick, the Battle Lab's
 * builder, the dev menu; music_carry.c): where one holds the game's core
 * still, BN6's song plays on on the engine's MP2K from where the game was
 * held, and goes back into the game, where the engine has brought it, as
 * the core runs again (mp2k_carry.h); where the game plays none, BN6's
 * NaviCust theme, the PET's own screen's song
 * (docs/engine/emulation/engine-sound.md, The game's music under the
 * engine's screens). Nothing where there is no sound to play on.
 * music_carry_held: a frame the core is held under such a screen, the song
 * taken at the first; music_carry_still: the core about to be held through
 * one long step with no screen over it (a layer's making,
 * director_leave.c), the game's song taken alone, none played where it
 * plays none; music_carry_resume: the core about to run again, the song
 * given back; music_carry_drop: the game left (its scene, a soft reset),
 * the engine's song stopped, nothing given back. */
void music_carry_held(void);
void music_carry_still(void);
void music_carry_resume(void);
void music_carry_drop(void);
/* (theirs, under audio_lock: the engine's sound put in the place of the
 * game's, `on`, the game's ring taken in with its song (mp2k_ring_in): heard
 * from where the core's sound is played out, the two mixes the game has not
 * finished playing first, and each as late in its frame as the core's. At
 * its end, what the engine has made and not played, and after that what it
 * would play next, how many frames of either given) */
void audio_in_place(bool on);
int audio_rest(int16_t *out, int frames);
int audio_next(int16_t *out, int frames);

/* Fast forward's music (music_fast.c; docs/engine/emulation/fast-forward.md,
 * The music): while the game runs fast, its song plays on at the GBA's pace on the
 * engine's MP2K, from where the game had it, and the game's own music
 * player runs on unheard (sound_quiet.h's music away), its effects heard
 * as fast forward hears them. The engine follows what the game's player
 * does meanwhile (a song begun, a fade, a stop: mp2k_carry_follow), and
 * gives the song back where it has brought it as the game runs at its
 * pace again (mp2k_carry.h, the same hand-over as under the engine's
 * screens). Its sound goes through the core's ring, a frame of the
 * engine's to each frame of the game's heard (emu_sound_mixer), so the
 * two hand over on a frame's edge. Nothing of the game's own changes but
 * its music's place.
 * Where settings.ini's `fast_music` is off (fast_forward.h), fast
 * forward's music plays faster, as its grains (emu.h). */
/* Before an update's frames of the game: whether they run fast (the song
 * taken, followed) or at the GBA's pace (given back) */
void music_fast_update(bool fast);
/* The game held under a screen of the engine's, or left to the title or
 * a quit: the song given back where the engine has it, its sound beside
 * the core's again */
void music_fast_held(void);
/* The game left (its scene, a soft reset): nothing given back */
void music_fast_drop(void);

/* Double Team DS's songs in the game (music_ds.c; docs/multirom/music.md,
 * The DS's own sound). BN6's music player plays a copy of each, written
 * for its own sound engine (xsong.h). Where the cartridge's are kept as
 * they are (rom_ds_songs.h) that copy runs on unheard and keeps the game's
 * time alone, and the DS's own driver (ds_song.h) plays the song: begun,
 * stopped, faded and slowed as the game's player is, at its own pace under
 * fast forward and on under a screen that holds the game.
 * music_ds_install: as the core starts, its hooks in; music_ds_frame:
 * after a frame of the game, or a frame it is held; music_ds_hold: the
 * game held in silence, the song where it is till the next frame;
 * music_ds_drop: the game left. music_ds_song: whether the game's player
 * holds one of these; music_ds_plays: whether one sounds */
void music_ds_install(void);
void music_ds_frame(void);
void music_ds_hold(void);
void music_ds_drop(void);
bool music_ds_song(void);
bool music_ds_plays(void);

/* ... and its sound effects (effects_ds.c), whose copies never begin: the
 * DS's driver plays each where BN6's engine is asked for it, in the core's
 * own sound, under fast forward and on the core's thread as that is.
 * effects_ds_install: as the core starts, its hooks in; effects_ds_drop:
 * the game left */
void effects_ds_install(void);
void effects_ds_drop(void);

/* The engine's sound heard through the core's ring rather than beside it
 * (true): audio_engine_add's alone, a frame of the core's at a time, in
 * step with the game's own sound (fast forward's music, music_fast_update) */
void audio_engine_in_ring(bool on);
/* ... its next `frames` added to a frame of the core's `out` (48 kHz
 * stereo, 1024 at most), as late in the frame as the core's own sound */
void audio_engine_add(int16_t *out, int frames);
/* ... its first frame the game's mix of the frame before (`n` samples of
 * each side, BN6's ring's), but for what the core plays of it itself */
void audio_engine_prime(const int8_t *right, const int8_t *left, int n);

#endif

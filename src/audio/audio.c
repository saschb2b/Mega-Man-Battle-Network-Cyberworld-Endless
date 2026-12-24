/* The engine's own sound: BN6's songs and effects on BN6's own engine
 * (MP2K, mp2k.h) and the GBA's sound after it (gba_sound.h), as mGBA plays
 * the game, for the screens before and beside it; the embedded game's own
 * sound while it plays (audio_external), the engine's effects over it;
 * Double Team DS's songs on the DS's own driver over either (ds_song.h). */
#include "audio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "applause.h"
#include "bn5_gba.h"
#include "bn6_sound.h"
#include "ds_song.h"
#include "gba_sound.h"
#include "intro_chime.h"
#include "low_note.h"
#include "mp2k.h"
#include "mp2k_tune.h"
#include "platform.h"
#include "rom.h"
#include "sound_filter.h"
#include "sound_heard.h"
#include "radio_music.h"
#include "touch.h"

#define OUT_RATE 48000

static SDL_AudioDeviceID dev;
static int music_volume = 8, sfx_volume = 8;
static int current_music = -1;

/* ---- the engine's frames ---- */

/* the ring's part the engine mixed the frame before, which the GBA plays
 * this frame */
static int8_t prev_right[704], prev_left[704];

/* (a song asked for, the garden's or the Jukebox's: heard with the music off) */
static volatile bool asked, pet_asked;

/* the music's level as the engine plays it: a song asked for heard with
 * the music off, at the game's own */
static int music_level(void) {
	int m = sound_heard_music();
	return !m && (asked || pet_asked) ? SOUND_LEVELS : m;
}

/* the louder of the music's and the effects' levels: the device's gain (sound_heard.h) */
static int louder_level(void) {
	int m = music_level(), e = sound_heard_effects();
	return m > e ? m : e;
}

/* (the engine's sound heard through the core's ring, audio_engine_add)
 * The core's DirectSound plays a mix from the line of the GBA's 228 where
 * BN6's sound interrupt starts its DMA again, about 175: 616 of a frame's
 * 803 samples after the frame's edge, measured against the engine's, which
 * starts it at the edge. Through the ring the engine's mix is played as
 * late, its first part the last mix's end (ds_late); its PSG keeps the
 * frame's edge, where the two hand its notes over (music_fast.c). */
static bool in_ring;
static bool in_place;   /* (as late too, in the place of the game's own sound: audio_in_place) */
#define CORE_SOUND_LINE 175
#define GBA_LINES 228
static int8_t ds_late[2][704];

/* A small game's song (audio_theme_start) and the frames it has played,
 * counted where they are mixed, for the frame's thread to keep time by.
 * `ds`: on the DS's driver, `samples` of the device's */
enum { THEME_PARTS = 8 };
static struct {
	bool on, ds;
	int rom, song, share;
	uint32_t samples;
	int now[THEME_PARTS], to[THEME_PARTS], step[THEME_PARTS];   /* each of its tracks' loudness, and on its way where */
} theme;
static SDL_atomic_t theme_frames, theme_place;

/* The song's tracks a frame further on their way to their loudness */
static void theme_parts(void) {
	for (int i = 0; i < THEME_PARTS; ++i) {
		int left = theme.to[i] - theme.now[i], step = theme.step[i];
		if (!left) continue;
		theme.now[i] = left > step ? theme.now[i] + step : left < -step ? theme.now[i] - step : theme.to[i];
		mp2k_song_part(theme.rom, theme.song, i, theme.now[i]);
	}
}

/* The row of its cartridge's table a song is played from: BN5's as the
 * player has them (bn5_gba.h), any other's its own number */
static int row_of(int rom, int song) { return rom == 1 + XROM_BN5_DS_US ? bn5_gba_row(song) : song; }

/* Whether song `song` of ROM `rom` (0 BN6's, 1 + XRomId) is one of Double
 * Team DS's its cartridge is there to play, rather than its copy for MP2K */
static bool on_ds(int rom, int song) { return rom == 1 + XROM_BN5_DS_US && ds_song_has(song); }

/* A frame of the mixes made played out: in the core's ring or in its place
 * each as late in it as the core's */
static void mixes_play(int n) {
	if (!in_ring && !in_place) { gba_sound_frame(prev_right, prev_left, n); return; }
	int late = n * CORE_SOUND_LINE / GBA_LINES;
	int8_t right[704], left[704];
	memcpy(right, ds_late[0], (size_t)late);
	memcpy(left, ds_late[1], (size_t)late);
	memcpy(right + late, prev_right, (size_t)(n - late));
	memcpy(left + late, prev_left, (size_t)(n - late));
	gba_sound_frame(right, left, n);
	memcpy(ds_late[0], prev_right + n - late, (size_t)late);
	memcpy(ds_late[1], prev_left + n - late, (size_t)late);
}

static void engine_frame(void) {
	int louder = louder_level(), music = sound_heard_share(music_level(), louder);
	if (theme.on && !theme.ds) {
		music = music * theme.share / SOUND_SHARE_ALL;
		SDL_AtomicAdd(&theme_frames, 1);
		theme_parts();
	}
	mp2k_shares_set(music, sound_heard_share(sound_heard_effects(), louder));
	mp2k_frame();
	if (theme.on && !theme.ds) SDL_AtomicSet(&theme_place, mp2k_song_place(theme.rom, theme.song));
	int n = mp2k_per_frame();
	mixes_play(n);
	memcpy(prev_right, mp2k_mix_right(), (size_t)n);
	memcpy(prev_left, mp2k_mix_left(), (size_t)n);
}

/* `frames` of the engine's sound as the GBA plays it */
static void render_plain(int16_t *o, int frames) {
	int done = 0;
	while (done < frames) {
		while (gba_sound_avail() < frames - done) engine_frame();
		done += gba_sound_read(o + done * 2, frames - done);
	}
}

/* ... at the music's volume (8, the default, the game's own level) */
static void render(int16_t *o, int frames) {
	render_plain(o, frames);
	if (music_volume == 8) return;
	for (int i = 0; i < frames * 2; ++i) {
		int v = o[i] * music_volume / 8;
		o[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
	}
}

/* The start's chime (intro_chime.c, a sound of Pixabay's), played once
 * beside the songs at the effects' volume */
static long chime_at = -1;   /* the sample next, -1 silent */

static void chime_mix(int16_t *out, int frames) {
	/* (sfx_volume / 10 x 0.75, in 40ths; the effects' share of the louder level) */
	int g = sfx_volume * 3, share = sound_heard_share(sound_heard_effects(), louder_level());
	for (int f = 0; f < frames && chime_at >= 0; ++f) {
		int s = intro_chime[chime_at] * g / 40 * share / SOUND_SHARE_ALL;
		for (int k = 0; k < 2; ++k) {
			int v = out[f * 2 + k] + s;
			out[f * 2 + k] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
		}
		if (++chime_at >= INTRO_CHIME_LEN) chime_at = -1;
	}
}

/* Double Team DS's songs over the rest: the game's at the core's level, the
 * engine's own at theirs */
static void ds_mix(int16_t *out, int frames) {
	int share = sound_heard_share(music_level(), louder_level()), own = share * music_volume / 8;
	ds_song_mix(DS_OF_GAME, out, frames, share);
	ds_song_mix(DS_OF_PET, out, frames, own);
	ds_song_mix(DS_OF_ENGINE, out, frames, own);
	if (theme.on && theme.ds) SDL_AtomicSet(&theme_frames, (int)((theme.samples += (uint32_t)frames) / (OUT_RATE / 60)));
}

static FILE *dump; /* CYBERWORLD_AUDIO_DUMP: raw 48 kHz s16 stereo of everything played */
static bool offline; /* no device: audio_frame() renders the dump a frame at a time */

static AudioSource movie;
static AudioSource external; /* the embedded game, when it plays */

/* set under the device's lock: the audio thread reads it in mix_sources (TSan, issue #925) */
void audio_external(AudioSource src) {
	if (dev) SDL_LockAudioDevice(dev);
	external = src;
	if (dev) SDL_UnlockAudioDevice(dev);
}

void audio_movie(AudioSource src) {
	audio_lock();
	movie = src;
	audio_unlock();
}

/* The engine's sound in the place of the game's (audio_in_place): it waits
 * till what the game's ring held is played out */
static bool after_game;

void audio_in_place(bool on) {
	in_place = after_game = on;
	if (!on) return;
	int n = mp2k_per_frame(), late = n * CORE_SOUND_LINE / GBA_LINES;
	int8_t was[2][704];   /* the frame the game played last */
	for (int side = 0; side < 2; ++side) {
		const int8_t *one = mp2k_mix_before(side, 1), *two = mp2k_mix_before(side, 2);
		memcpy(was[side], two + n - late, (size_t)late);
		memcpy(was[side] + late, one, (size_t)(n - late));
		memcpy(ds_late[side], one + n - late, (size_t)late);
	}
	/* (played over unheard, with whatever the engine played last: its
	 * output then stands where the game's does) */
	gba_sound_frame(was[0], was[1], n);
	int16_t old[256 * 2];
	while (audio_rest(old, 256) > 0) {}
	memcpy(prev_right, mp2k_mix_right(), (size_t)n);
	memcpy(prev_left, mp2k_mix_left(), (size_t)n);
}

int audio_rest(int16_t *out, int frames) { return gba_sound_read(out, frames); }

int audio_next(int16_t *out, int frames) {
	mixes_play(mp2k_per_frame());
	return audio_rest(out, frames);
}

static void mix_sources(int16_t *out, int frames) {
	if (!external) {
		render(out, frames);
		if (chime_at >= 0) chime_mix(out, frames);
		return;
	}
	int had = external(out, frames);
	/* (a PET screen's sounds over the held game: the Arena's way in and its card, Trade Central;
	 * the engine's music while a screen of its own holds the game: the game's song carried on, music_carry.h) */
	if (in_ring || !mp2k_busy()) return;
	static int16_t fx[4096 * 2];
	int from = after_game ? had : 0;
	if (had < frames) after_game = false;
	for (int done = from; done < frames;) {
		int n = frames - done < 4096 ? frames - done : 4096;
		render(fx, n);
		for (int i = 0; i < n * 2; ++i) {
			int v = out[done * 2 + i] + fx[i];
			out[done * 2 + i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
		}
		done += n;
	}
}

/* (everything heard, shaped and laid out as settings.ini's sound and
 * output say, at the louder of the music's and the effects' levels;
 * nothing where both are off, the Arena's cores' too, which play on as
 * both players' systems play them: sound_quiet.h) */
static void mix_out(int16_t *out, int frames) {
	if (movie) movie(out, frames);
	else {
		mix_sources(out, frames);
		radio_mix(out, frames, sound_heard_share(music_level(), louder_level()));
		ds_mix(out, frames);
		int own = sound_heard_share(sound_heard_effects(), louder_level()) * sfx_volume / 8;   /* (sounds made as they are heard) */
		applause_mix(out, frames, own);
		low_note_mix(out, frames, own);
	}
	sound_filter_run(out, frames, louder_level());
}

static void callback(void *ud, Uint8 *stream, int len) {
	(void)ud;
	mix_out((int16_t *)stream, len / 4);
	if (dump) fwrite(stream, 1, (size_t)len, dump);
}

/* ------------------------------------------------------------------ */
/* Public API */

static const int sfx_ids[SFX_COUNT] = {
	[SFX_CURSOR] = 0x66, [SFX_SELECT] = 0x67, [SFX_CONFIRM] = 0x81, [SFX_CANCEL] = 0x68, [SFX_ERROR] = 0x69,
	[SFX_BUSTER] = 0x6A, [SFX_CHARGED] = 0x72, [SFX_CHARGE_SHOT] = 0x6A, [SFX_CANNON] = 0xAE, [SFX_SWORD] = 0xB0,
	[SFX_THROW] = 0xB2, [SFX_EXPLODE] = 0x6C, [SFX_HIT] = 0x6D, [SFX_HURT] = 0x6B, [SFX_GUARD] = 0xBA,
	[SFX_RECOVER] = 0xC7, [SFX_WAVE] = 0x97, [SFX_FLAME] = 0xE5, [SFX_THUNDER] = 0xF8, [SFX_WIND] = 0xFC,
	[SFX_GRAB] = 0x10E, [SFX_WARP] = 0x76, [SFX_DASH] = 0xE6, [SFX_CUSTOM_OPEN] = 0x79,
	[SFX_ITEM] = 0x73, [SFX_JACK_IN] = 0x77, [SFX_STEP] = 0x98,
	[SFX_ENCOUNTER] = 0x78, [SFX_MATERIALIZE] = 0x94, [SFX_CHIP_CURSOR] = 0x7F, [SFX_CHIP_SELECT] = 0x81,
	[SFX_CHIP_OK] = 0x82, [SFX_DESC_OPEN] = 0x9C, [SFX_DESC_CLOSE] = 0x9E, [SFX_GAUGE_FULL] = 0x8F,
	[SFX_DELETE] = 0x6F, [SFX_REVEAL] = 0x7E, [SFX_GOT] = 0x95, [SFX_CHARGE_START] = 0x71,
	[SFX_SHOCKWAVE] = 0xA6, [SFX_PICKAXE] = 0x183, [SFX_LOW_HP] = 0x84, [SFX_PAUSE] = 0x9F, [SFX_BOMB] = 0x70, [SFX_GLEAM] = 0x8E,
	[SFX_COMPRESS] = 0x8B,   /* (the NaviCust's compression code taken: 0x0813E16E, bn6f sub_813C334) */
};

static const int music_ids[MUS_COUNT] = {
	[MUS_NONE] = 0, [MUS_TITLE] = 0x01, [MUS_NET] = 0x13, [MUS_BATTLE] = 0x15, [MUS_BOSS] = 0x16,
	[MUS_WIN] = 0x19, [MUS_UNDERNET] = 0x14, [MUS_SHOP] = 0x1E, [MUS_GAMEOVER] = 0x1B,
	[MUS_CREDITS] = 0x1D,   /* (bn6f SONG_CREDITS, the staff roll's) */
	[MUS_SORROW] = BN6_SONG_SORROW,   /* (a lost run's summary: BN6's sad scenes' theme, docs/multirom/bn6-gaps.md, Music) */
};

bool audio_init(void) {
	if (!R.data || !mp2k_init()) return false;
	if (SDL_WasInit(SDL_INIT_AUDIO) == 0 && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return false;
	SDL_AudioSpec want = { 0 }, have;
	want.freq = OUT_RATE;
	want.format = AUDIO_S16SYS;
	want.channels = 2;
	/* (a desktop's half as long: sound a frame and a half sooner after
	 * what makes it; a handheld and a phone keep the longer, safer one. A
	 * browser played by keys takes the half too, its menus' sounds heard
	 * late; the core's ring stays at 32 ms there (emu.c), as two of these
	 * reads can come between two frames on the page's one thread; a phone's
	 * page keeps the longer.) */
#if defined(CW_DESKTOP)
	want.samples = 512;
#elif defined(__EMSCRIPTEN__)
	want.samples = touch_shown() ? 1024 : 512;
#else
	want.samples = 1024;
#endif
	want.callback = callback;
	const char *dp = getenv("CYBERWORLD_AUDIO_DUMP");
	if (dp) dump = fopen(dp, "wb");
	/* frame-exact dumps for comparisons: no device, one frame of sound per frame */
	if (dump && getenv("CYBERWORLD_AUDIO_OFFLINE")) { offline = true; return true; }
	dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
	if (!dev) {
		fprintf(stderr, "audio: %s\n", SDL_GetError());
		offline = dump != NULL;
		return offline;
	}
	SDL_PauseAudioDevice(dev, 0);
	printf("audio %d Hz, %d channels, %d-sample buffer\n", have.freq, have.channels, have.samples);
	return true;
}

bool audio_offline(void) { return offline; }

void audio_frame(void) {
	if (!offline) return;
	static int16_t buf[OUT_RATE / 60 * 2];
	mix_out(buf, OUT_RATE / 60);
	fwrite(buf, sizeof buf, 1, dump);
}

static void lock(void) { if (dev) SDL_LockAudioDevice(dev); }
static void unlock(void) { if (dev) SDL_UnlockAudioDevice(dev); }
void audio_lock(void) { lock(); }
void audio_unlock(void) { unlock(); }
bool audio_on(void) { return dev || offline; }

void audio_engine_in_ring(bool on) {
	lock();
	in_ring = on;
	memset(ds_late, 0, sizeof ds_late);
	if (!on) gba_sound_pace(0);
	unlock();
}

void audio_engine_prime(const int8_t *right, const int8_t *left, int n) {
	lock();
	/* (its first part, which the core plays itself in the frame the
	 * engine's takes over, silent) */
	int heard = n - n * CORE_SOUND_LINE / GBA_LINES;
	for (int i = 0; i < n && i < (int)sizeof prev_right; ++i) {
		prev_right[i] = i < heard ? 0 : right[i];
		prev_left[i] = i < heard ? 0 : left[i];
	}
	unlock();
}

void audio_engine_add(int16_t *out, int frames) {
	static int16_t own[1024 * 2];
	if (frames > 1024) frames = 1024;
	lock();
	/* (a GBA frame of the engine's to each of the core's, as many samples:
	 * the core's are paced to the loop's frames, not the GBA's 59.73 a
	 * second, emu_sound.c) */
	gba_sound_pace(frames);
	render_plain(own, frames);
	for (int i = 0; i < frames * 2; ++i) {
		int v = out[i] + own[i];
		out[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
	}
	unlock();
}

/* (each song on the player BN6's song table names, as m4aSongNumStart
 * plays it: an effect over another on its player as its priority lets it) */
void audio_play_song(int id, bool music) {
	lock();
	if (music) {
		printf("music: song %#x\n", id);
		current_music = id;
		asked = false;
		ds_song_hold(DS_OF_ENGINE, true);
	}
	mp2k_song_start(id);
	unlock();
}

void audio_sfx(Sfx s) {
	if (s < SFX_COUNT && getenv("CYBERWORLD_SFX_LOG")) {
		fprintf(stderr, "sfx %llu %#x\n", (unsigned long long)audio_log_frame, sfx_ids[s]);
	}
	if ((!dev && !offline) || s >= SFX_COUNT || !sfx_ids[s]) return;
	audio_play_song(sfx_ids[s], false);
}

uint64_t audio_log_frame;

void audio_chime(void) {
	if ((!dev && !offline) || !sound_heard_effects()) return;
	lock();
	chime_at = 0;
	unlock();
}

void audio_music_id(int id) {
	if (getenv("CYBERWORLD_SFX_LOG")) fprintf(stderr, "music %llu %#x\n", (unsigned long long)audio_log_frame, id);
	if (!dev && !offline) return;
	if (id == current_music && mp2k_song_playing(id)) return;
	if (id == 0) {
		lock();
		/* (m4aMPlayFadeOut, 16 steps of two frames) */
		if (current_music > 0) mp2k_song_fade(current_music, 2);
		current_music = 0;
		asked = false;
		unlock();
		return;
	}
	audio_play_song(id, true);
}

/* (the last song below, and the row it began from) */
static struct { int rom, song, row; } begun;

/* A cartridge's song on the engine's music player: MP2K's or the DS's
 * driver, whichever plays it, the other's stopped */
static void song_start(int rom, int song) {
	const int row = row_of(rom, song);
	printf("music: song %#x of rom %d\n", row, rom);
	begun = (__typeof__(begun)){ rom, song, row };
	if (on_ds(rom, row)) {
		mp2k_music_stop();
		ds_song_start(DS_OF_ENGINE, row, 0);
	} else {
		ds_song_stop(DS_OF_ENGINE);
		mp2k_song_start_in(rom, row);
	}
	asked = false;
}

static void row_stop(int rom, int row) {
	if (!on_ds(rom, row)) mp2k_song_stop_in(rom, row);
	else if (ds_song_on(DS_OF_ENGINE) == row) ds_song_hold(DS_OF_ENGINE, true);
}

static void song_stop(int rom, int song) { row_stop(rom, row_of(rom, song)); }

void audio_bn5_moved(void) {
	if (!audio_on() || theme.on || begun.row == row_of(begun.rom, begun.song)) return;
	lock();
	row_stop(begun.rom, begun.row);
	begun.row = row_of(begun.rom, begun.song);
	unlock();
}

void audio_song_start(int rom, int song) {
	if (!dev && !offline) return;
	lock();
	song_start(rom, song);
	asked = true;
	unlock();
}

void audio_song_stop(int rom, int song) {
	if (!dev && !offline) return;
	lock();
	song_stop(rom, song);
	asked = false;
	unlock();
}

/* (the PET's song is on the DS's driver) */
static bool pet_ds;

void audio_pet_start(int rom, int song) {
	if (!audio_on()) return;
	lock();
	song = row_of(rom, song);
	printf("music: song %#x of rom %d on the PET\n", song, rom);
	pet_ds = on_ds(rom, song);
	if (pet_ds) {
		mp2k_pet_hold(true);
		ds_song_start(DS_OF_PET, song, 0);
	} else {
		ds_song_stop(DS_OF_PET);
		mp2k_pet_start(rom, song);
	}
	unlock();
}

void audio_pet_fade(int speed) {
	if (!audio_on()) return;
	lock();
	if (pet_ds) ds_song_fade(DS_OF_PET, speed);
	else mp2k_pet_fade(speed);
	unlock();
}

void audio_pet_hold(bool held) {
	if (!audio_on()) return;
	lock();
	if (pet_ds) ds_song_hold(DS_OF_PET, held);
	else mp2k_pet_hold(held);
	unlock();
}

void audio_pet_follow(int level, int tempo) {
	if (!audio_on()) return;
	lock();
	if (pet_ds) ds_song_follow(DS_OF_PET, (DsHeard){ .level = level, .tempo = tempo });
	else mp2k_pet_follow(level, tempo);
	unlock();
}

int audio_pet_state(uint8_t *levels, int max, int *tracks) {
	*tracks = 0;
	if (!audio_on()) return 0;
	lock();
	int loops = pet_ds ? ds_song_state(DS_OF_PET, levels, max, tracks) : mp2k_pet_state(levels, max, tracks);
	unlock();
	return loops;
}

void audio_pet_asked(bool on) { pet_asked = on; }

/* (a cartridge's song or sound, for the captures: the frame it begins on) */
static void log_start(const char *what, int rom, int id) {
	if (getenv("CYBERWORLD_SFX_LOG"))
		fprintf(stderr, "%s %llu %#x rom %d\n", what, (unsigned long long)audio_log_frame, id, rom);
}

void audio_sfx_from(int rom, int id) {
	log_start("sfx", rom, id);
	if (!dev && !offline) return;
	lock();
	mp2k_song_start_in(rom, id);
	unlock();
}

void audio_theme_start(int rom, int song, int share) {
	log_start("theme", rom, song);
	if (!dev && !offline) return;
	lock();
	song_start(rom, song);
	gba_sound_pace(OUT_RATE / 60);
	theme = (__typeof__(theme)){ .on = true, .ds = on_ds(rom, begun.row), .rom = rom, .song = begun.row, .share = share };
	for (int i = 0; i < THEME_PARTS; ++i) theme.now[i] = theme.to[i] = SOUND_SHARE_ALL;
	if (theme.ds) ds_song_follow(DS_OF_ENGINE, (DsHeard){ .level = share, .tempo = SOUND_SHARE_ALL });
	SDL_AtomicSet(&theme_frames, 0);
	SDL_AtomicSet(&theme_place, theme.ds ? AUDIO_NO_PLACE : -TUNE_TICK);
	unlock();
}

void audio_theme_fade(int speed) {
	if (!theme.on) return;
	lock();
	if (theme.ds) ds_song_fade(DS_OF_ENGINE, speed);
	else mp2k_song_fade_in(theme.rom, theme.song, speed);
	unlock();
}

void audio_theme_stop(void) {
	if (!theme.on) return;
	log_start("theme end", theme.rom, theme.song);
	lock();
	row_stop(theme.rom, theme.song);
	gba_sound_pace(0);
	theme.on = false;
	unlock();
}

/* (a headless run is not held to the clock its device keeps) */
static bool theme_sounds(void) { return theme.on && (offline || !P.headless); }

int audio_theme_frame(void) { return theme_sounds() ? SDL_AtomicGet(&theme_frames) : -1; }

int audio_theme_place(void) { return theme_sounds() ? SDL_AtomicGet(&theme_place) : AUDIO_NO_PLACE; }

/* (one on the DS's driver stays whole) */
static bool theme_apart(void) { return theme.on && !theme.ds; }

void audio_theme_part(int track, int level, int frames) {
	if (!theme_apart() || track < 0 || track >= THEME_PARTS) return;
	lock();
	theme.to[track] = level;
	theme.step[track] = frames > 0 ? (abs(level - theme.now[track]) + frames - 1) / frames : SOUND_SHARE_ALL;
	unlock();
}

void audio_theme_pace(int factor) {
	if (!theme_apart()) return;
	lock();
	mp2k_song_pace(theme.rom, theme.song, factor);
	unlock();
}

void audio_theme_from(int tick) {
	if (!theme_apart()) return;
	lock();
	mp2k_song_from(theme.rom, theme.song, tick);
	SDL_AtomicSet(&theme_place, mp2k_song_place(theme.rom, theme.song));
	unlock();
}

int audio_song_state(int rom, int song, uint8_t *levels, int max, int *tracks) {
	*tracks = 0;
	/* (no sound to play it on: as if it played, quiet, and never went round) */
	if (!dev && !offline) return 0;
	lock();
	song = row_of(rom, song);
	int loops = -1;
	if (!on_ds(rom, song)) {
		loops = mp2k_song_loops(rom, song);
		*tracks = mp2k_song_levels(rom, song, levels, max);
	} else if (ds_song_on(DS_OF_ENGINE) == song) loops = ds_song_state(DS_OF_ENGINE, levels, max, tracks);
	unlock();
	return loops;
}

void audio_music(Music m) {
	if (m >= MUS_COUNT) return;
	audio_music_id(music_ids[m]);
}

#ifdef __EMSCRIPTEN__
void audio_pause(bool on) {
	if (dev) SDL_PauseAudioDevice(dev, on ? 1 : 0);
}
#endif

void audio_set_volume(int music, int sfx) {
	music_volume = music;
	sfx_volume = sfx;
}

/* Offline render for tests: writes a 16-bit stereo WAV, as the device
 * would hear the song (its sound, output and levels: the game's own as
 * they stand by default). */
bool audio_render_wav(int rom, int song, int seconds, const char *path) {
	if (!mp2k_init()) return false;
	song_start(rom, song);
	FILE *f = fopen(path, "wb");
	if (!f) return false;
	uint32_t frames = (uint32_t)(OUT_RATE * seconds), bytes = frames * 4;
	uint8_t hdr[44] = { 'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 2, 0 };
	uint32_t v;
	v = 36 + bytes; memcpy(hdr + 4, &v, 4);
	v = OUT_RATE; memcpy(hdr + 24, &v, 4);
	v = OUT_RATE * 4; memcpy(hdr + 28, &v, 4);
	hdr[32] = 4; hdr[34] = 16;
	memcpy(hdr + 36, "data", 4);
	memcpy(hdr + 40, &bytes, 4);
	fwrite(hdr, 1, 44, f);
	int16_t buf[2048 * 2];
	for (uint32_t done = 0; done < frames;) {
		int n = frames - done > 2048 ? 2048 : (int)(frames - done);
		render(buf, n);
		ds_mix(buf, n);
		sound_filter_run(buf, n, louder_level());
		fwrite(buf, 4, (size_t)n, f);
		done += (uint32_t)n;
	}
	fclose(f);
	return true;
}

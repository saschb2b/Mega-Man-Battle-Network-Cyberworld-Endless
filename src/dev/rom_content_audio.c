/* Compare the voices and sequences in the prepared view with the ones
 * the installers copied to Gregar. No audio leaves the process. */
#include "rom_content_audio.h"

#ifndef __PSP__

#include <stdint.h>
#include <string.h>

#include "bn4_music.h"
#include "bn4_tournament.h"
#include "bn5_ds.h"
#include "bn5_gba.h"
#include "bytes.h"
#include "ds_clips.h"
#include "emu.h"
#include "gba_sound.h"
#include "jukebox_text.h"
#include "mp2k.h"
#include "mp2k_state.h"
#include "rom.h"
#include "song_table.h"
#include "xsong.h"

enum { FRAMES = 300 };

static int mix_frame(int16_t *samples) {
	mp2k_frame();
	gba_sound_frame(mp2k_mix_right(), mp2k_mix_left(), mp2k_per_frame());
	return gba_sound_read(samples, 1024);
}

/* Each frame contributes its length and every signed stereo sample.
 * The short check ends as soon as the song is audible. */
static bool mix(uint32_t *frames) {
	bool heard = false;
	for (int frame = 0; frame < FRAMES; ++frame) {
		int16_t samples[2048];
		int n = mix_frame(samples);
		uint32_t hash = (uint32_t)n;
		for (int i = 0; i < 2 * n; ++i) {
			if (samples[i] > 4 || samples[i] < -4) heard = true;
			hash = (hash ^ (uint16_t)samples[i]) * 16777619u;
		}
		if (frames) frames[frame] = hash;
		else if (heard) return true;
	}
	return heard;
}

/* Start from silence for every header. A previous mix, a held voice or
 * a higher-priority effect must not affect another test. */
static bool audible(int slot, int id) {
	if (!mp2k_init()) return false;
	mp2k_song_start_in(slot, id);
	return mix(NULL);
}

static bool copied(int game, int id, int slot, bool music) {
	int game_id = -1;
	if (slot < 0) return false;
	if (xsong_sound_slot(game - 1, id) == slot && xsong_install_at(game - 1, id, slot) != slot) return false;
	if (xsong_copy_of(slot, &game_id) != id || game_id != game - 1) return false;
	uint32_t row = song_entry_bus(slot), at = emu_read32(row);
	unsigned player = emu_read8(row + BN6_SONG_PLAYER);
	if (music ? player != MP2K_MUSIC : player >= MP2K_MUSIC) return false;
	/* Virus recipes can also pack their effects in the family's own room. */
	if (game == SLOT_BN4 && !music) {
		if (at < EMU_FREE || at >= FREE_END) return false;
	} else if (at < FREE_SONGS || at >= FREE_SONGS_END) return false;
	uint32_t source[FRAMES], installed[FRAMES];
	if (!mp2k_init()) return false;
	mp2k_song_start_in(game, game == SLOT_BN5 ? bn5_gba_row(id) : id);
	if (!mix(source) || !mp2k_init()) return false;
	mp2k_game_rom(emu_rom_byte);
	mp2k_read(MP2K_ROM_GAME);
	mp2k_player_start(&M.players[player], MP2K_ROM_GAME, at);
	mp2k_read(0);
	bool same = mix(installed) && !memcmp(source, installed, sizeof source);
	mp2k_game_rom(NULL);
	return same;
}

/* An audible song can still be quiet and muffled. Measure five seconds
 * of ACDC Area at the mixer, before user volume and speaker settings.
 * The RMS of successive differences per channel checks the top end
 * relative to the signal, so increasing gain alone cannot pass. */
static bool ds_music_level(FILE *out) {
	if (!mp2k_init()) return false;
	mp2k_song_start_in(SLOT_BN5, 0x13);
	int prev[2] = { 0 };
	uint64_t power = 0, change = 0, count = 0;
	for (int frame = 0; frame < FRAMES; ++frame) {
		int16_t samples[2048];
		int n = mix_frame(samples);
		for (int i = 0; i < 2 * n; ++i) {
			int64_t x = samples[i], delta = x - prev[i & 1];
			prev[i & 1] = samples[i];
			power += (uint64_t)(x * x);
			change += (uint64_t)(delta * delta);
			++count;
		}
	}
	if (!power || !count) return false;
	/* Before the fix the RMS was 3181 and the difference ratio 7.1%.
	 * Require at least 3800 and 10% respectively. */
	bool ok = power >= count * 3800 * 3800 && change * 100 >= power;
	fprintf(out, "BN5 ACDC mean square %lu, difference power %lu per thousand (%s)\n",
		(unsigned long)(power / count), (unsigned long)(change * 1000 / power), ok ? "ok" : "too quiet or muffled");
	return ok;
}

/* A sum that wraps in MP2K's signed byte can jump almost a full scale
 * in a single sample. Flag steps over 70% of the 255-unit range before
 * filtering, including frame boundaries. 0.29.0 had 880 in this pass. */
static bool ds_music_peaks(FILE *out) {
	int jumps = 0, songs = 0;
	for (int i = 0; i < jukebox_song_count; ++i) {
		const JukeSong *song = &jukebox_songs[i];
		if (song->game != SLOT_BN5) continue;
		if (!mp2k_init()) return false;
		mp2k_song_start_in(SLOT_BN5, song->song);
		int prev[2] = { 0 }, before = jumps;
		for (int frame = 0; frame < 60 * 70; ++frame) {
			mp2k_frame();
			const int8_t *side[] = { mp2k_mix_right(), mp2k_mix_left() };
			int n = mp2k_per_frame();
			for (int ch = 0; ch < 2; ++ch) for (int j = 0; j < n; ++j) {
				int delta = side[ch][j] - prev[ch];
				if (delta > 180 || delta < -180) ++jumps;
				prev[ch] = side[ch][j];
			}
		}
		if (jumps != before) fprintf(out, "BN5 song %d: %d large sample jumps\n", song->song, jumps - before);
		++songs;
	}
	fprintf(out, "BN5 music: %d large sample jumps across %d songs\n", jumps, songs);
	return songs > 0 && !jumps;
}

/* Let every recording finish. An empty result, a stuck loop and
 * collapsed stereo all fail independently of the music probes. */
static bool recording(int id) {
	int16_t samples[2 * 800];
	if (!ds_clip_start(id)) return false;
	bool audible_sample = false, stereo = false;
	for (int tick = 0; tick < 60 * 60 && ds_clip_playing(); ++tick) {
		memset(samples, 0, sizeof samples);
		ds_clip_mix(samples, 800, 256);
		for (int i = 0; i < 1600; i += 2) {
			audible_sample |= samples[i] != 0 || samples[i + 1] != 0;
			stereo |= samples[i] != samples[i + 1];
		}
	}
	bool ok = audible_sample && (id || stereo) && !ds_clip_playing();
	ds_clip_stop();
	return ok;
}

static bool ds_recordings(FILE *out) {
	bool stream = recording(0);
	int voices = 0, calls = ds_clip_calls();
	for (int i = 1; i <= calls; ++i) {
		if (recording(i)) ++voices;
		else fprintf(out, "BN5 voice %d failed playback\n", i);
	}
	fprintf(out, "BN5 sound test %d/%d calls audible, %d/1 stereo stream complete\n", voices, calls, stream);
	return stream && voices == calls;
}

/* Check the entries the game installs first, then exercise the other
 * assignments with the same installer. Keep both counts visible. */
static bool ds_effects(FILE *out) {
	const XRom *x = &XR[XROM_BN5_DS_US];
	int count = 0, heard = 0, assigned = 0, active = 0, matches = 0;
	for (int id = BN5_DS_SFX_FIRST; id <= BN5_DS_SFX_LAST; ++id) {
		uint32_t source = get32(x->data + x->layout->song_table + 8u * (uint32_t)id);
		if (!source) continue;
		++count;
		if (audible(SLOT_BN5, id)) ++heard;
		else fprintf(out, "BN5 silent effect %d\n", id);
		int slot = xsong_sound_slot(XROM_BN5_DS_US, id);
		if (slot < 0) continue;
		++assigned;
		if (xsong_copy_of(slot, NULL) == id) ++active;
		if (copied(SLOT_BN5, id, slot, false)) ++matches;
		else fprintf(out, "BN5 effect %d differs at slot %d\n", id, slot);
	}
	fprintf(out, "BN5 effects %d/%d audible, %d/%d assigned mixes match (%d installed in play)\n", heard, count, matches, assigned, active);
	return count == BN5_DS_SFX_COUNT && heard == count && assigned > 0 && matches == assigned;
}

/* Every theme the run can choose has a slot in Gregar. Compare each
 * source with that slot, including fixed cues loaded only for a win or
 * a particular opponent. The bracket is checked separately below. */
static bool guest_themes(FILE *out, int game, const char *name) {
	int count = 0, matches = 0;
	for (int i = 0; i < jukebox_song_count; ++i) {
		const JukeSong *song = &jukebox_songs[i];
		if (song->game != game || (game == SLOT_BN4 && song->song == BN4_SONG_BRACKET)) continue;
		int slot = xsong_sound_slot(game - 1, song->song);
		if (slot < 0) slot = xsong_install(game - 1, song->song, -1);
		if (slot < 0) continue;
		++count;
		if (copied(game, song->song, slot, true)) ++matches;
		else fprintf(out, "%s theme %d differs at slot %d\n", name, song->song, slot);
	}
	fprintf(out, "%s themes %d/%d assigned mixes match\n", name, matches, count);
	return count > 0 && matches == count;
}

static bool cartridge_effects(FILE *out, int slot, const char *name) {
	bool own = slot == SLOT_BN6;
	const uint8_t *rom = own ? R.data : XR[slot - 1].data;
	uint32_t table = own ? R.layout->song_table : XR[slot - 1].layout->song_table;
	int count = own ? BN6_SONG_COUNT : BN4_SONG_COUNT;
	int effects = 0, heard = 0, assigned = 0, matches = 0;
	/* Slot zero is silence in Gregar (test_jukebox_songs). BN4 uses
	 * that number for its title. */
	for (int id = own ? 1 : 0; id < count; ++id) {
		const uint8_t *row = rom + table + 8u * (uint32_t)id;
		uint32_t header = get32(row);
		if (row[4] == 31 || !rom_is_ptr(header) || !rom[rom_off(header)]) continue;
		++effects;
		if (audible(slot, id)) ++heard;
		else fprintf(out, "%s silent effect %d\n", name, id);
		int fixed = own ? -1 : xsong_sound_slot(slot - 1, id);
		if (fixed < 0) continue;
		++assigned;
		if (copied(slot, id, fixed, false)) ++matches;
		else fprintf(out, "%s effect %d differs at slot %d\n", name, id, fixed);
	}
	fprintf(out, "%s effects %d/%d audible\n", name, heard, effects);
	if (!own) fprintf(out, "%s effects %d/%d assigned mixes match\n", name, matches, assigned);
	return effects > 0 && heard == effects && matches == assigned;
}

bool rom_content_audio(FILE *out, int slot, const char *name) {
	int tracks = 0, played = 0;
	for (int i = 0; i < jukebox_song_count; ++i) {
		const JukeSong *s = &jukebox_songs[i];
		if (s->game != slot) continue;
		++tracks;
		if (audible(slot, s->song)) ++played;
		else fprintf(out, "%s silent music %d\n", name, s->song);
	}
	fprintf(out, "%s Jukebox %d/%d audible\n", name, played, tracks);
	if (slot != SLOT_BN6 && !guest_themes(out, slot, name)) return false;
	if (slot == SLOT_BN5)
		return ds_music_level(out) && ds_music_peaks(out) && ds_effects(out) && ds_recordings(out) && tracks > 0 && played == tracks;
	if (slot == SLOT_BN4) {
		int theme = xsong_sound_slot(XROM_BN4_RED_SUN_US, BN4_SONG_BRACKET);
		if (theme < 0 || xsong_copy_of(theme, NULL) != BN4_SONG_BRACKET || !copied(slot, BN4_SONG_BRACKET, theme, true)) {
			fprintf(out, "BN4 tournament music missing or different at slot %d\n", theme);
			return false;
		}
		fprintf(out, "BN4 tournament music matches at slot %d\n", theme);
	}
	return cartridge_effects(out, slot, name) && tracks > 0 && played == tracks;
}

#endif

/* Compare the voices and sequences in the prepared view with the ones
 * the installers copied to Gregar. No audio leaves the process. */
#include "rom_content_audio.h"

#ifndef __PSP__

#include <stdint.h>
#include <string.h>

#include "bn4_music.h"
#include "bn4_tournament.h"
#include "bn5_ds.h"
#include "bytes.h"
#include "emu.h"
#include "gba_sound.h"
#include "jukebox_text.h"
#include "mp2k.h"
#include "mp2k_state.h"
#include "rom.h"
#include "song_table.h"
#include "xsong.h"

enum { FRAMES = 300 };

/* Each frame contributes its length and every signed stereo sample.
 * The short check ends as soon as the song is audible. */
static bool mix(uint32_t *frames) {
	bool heard = false;
	for (int frame = 0; frame < FRAMES; ++frame) {
		mp2k_frame();
		gba_sound_frame(mp2k_mix_right(), mp2k_mix_left(), mp2k_per_frame());
		int16_t samples[2048];
		int n = gba_sound_read(samples, 1024);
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

static bool copied(int game, int id, int slot) {
	int game_id = -1;
	if (xsong_install_at(game - 1, id, slot) != slot ||
	    xsong_copy_of(slot, &game_id) != id || game_id != game - 1) return false;
	uint32_t row = song_entry_bus(slot), at = emu_read32(row);
	unsigned player = emu_read8(row + BN6_SONG_PLAYER);
	if (at < FREE_SONGS || at >= FREE_SONGS_END || (game == SLOT_BN4 ? player != MP2K_MUSIC : player >= MP2K_MUSIC)) return false;
	uint32_t source[FRAMES], installed[FRAMES];
	if (!mp2k_init()) return false;
	mp2k_song_start_in(game, id);
	if (!mix(source) || !mp2k_init()) return false;
	mp2k_game_rom(emu_rom_byte);
	mp2k_read(MP2K_ROM_GAME);
	mp2k_player_start(&M.players[player], MP2K_ROM_GAME, at);
	mp2k_read(0);
	bool same = mix(installed) && !memcmp(source, installed, sizeof source);
	mp2k_game_rom(NULL);
	return same;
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
		if (copied(SLOT_BN5, id, slot)) ++matches;
		else fprintf(out, "BN5 effect %d differs at slot %d\n", id, slot);
	}
	fprintf(out, "BN5 effects %d/%d audible, %d/%d assigned mixes match (%d installed in play)\n", heard, count, matches, assigned, active);
	return count == BN5_DS_SFX_COUNT && heard == count && assigned > 0 && matches == assigned;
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
	if (slot == SLOT_BN5) return ds_effects(out) && tracks > 0 && played == tracks;
	if (slot == SLOT_BN4) {
		int theme = xsong_sound_slot(XROM_BN4_RED_SUN_US, BN4_SONG_BRACKET);
		if (theme < 0 || xsong_copy_of(theme, NULL) != BN4_SONG_BRACKET || !copied(slot, BN4_SONG_BRACKET, theme)) {
			fprintf(out, "BN4 tournament music missing or different at slot %d\n", theme);
			return false;
		}
		fprintf(out, "BN4 tournament music matches at slot %d\n", theme);
	}
	bool own = slot == SLOT_BN6;
	const uint8_t *rom = own ? R.data : XR[slot - 1].data;
	uint32_t table = own ? R.layout->song_table : XR[slot - 1].layout->song_table;
	int count = own ? BN6_SONG_COUNT : BN4_SONG_COUNT;
	int effects = 0, heard = 0;
	/* Slot zero is silence in Gregar (test_jukebox_songs). BN4 uses
	 * that number for its title. */
	for (int id = own ? 1 : 0; id < count; ++id) {
		const uint8_t *row = rom + table + 8u * (uint32_t)id;
		uint32_t header = get32(row);
		if (row[4] == 31 || !rom_is_ptr(header) || !rom[rom_off(header)]) continue;
		++effects;
		if (audible(slot, id)) ++heard;
		else fprintf(out, "%s silent effect %d\n", name, id);
	}
	fprintf(out, "%s effects %d/%d audible\n", name, heard, effects);
	return tracks > 0 && played == tracks && effects > 0 && heard == effects;
}

#endif

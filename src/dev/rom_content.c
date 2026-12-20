/* Exercise the same readers and installs as play. Report numbers only.
 * A registered source, an installed actor and a reward are different
 * things. See docs/multirom/status.md. */
#include "rom_content.h"

#ifndef __PSP__

#include <stdio.h>
#include <string.h>

#include "bn4_music.h"
#include "bn6_sound.h"
#include "bytes.h"
#include "chips.h"
#include "emu.h"
#include "gba_sound.h"
#include "jukebox_text.h"
#include "mp2k.h"
#include "netmap.h"
#include "rom.h"
#include "xbackdrop.h"
#include "xchips_code.h"
#include "xinstall.h"
#include "xnavi_bn4.h"
#include "xnavi_bn5.h"
#include "xvirus_bn4.h"
#include "xvirus_bn5.h"

static const char *const game[] = { "BN6", "BN5", "BN4" };

static bool registry(FILE *out, int slot) {
	bool ds = slot == SLOT_BN5;
	int rows = ds ? xreg_count : xreg4_count;
	int shared = 0, pending = 0, special = 0, active = 0, missing = 0;
	fprintf(out, "%s pending source IDs", game[slot]);
	for (int i = 0; i < rows; ++i) {
		int id = ds ? xreg_rows[i].bn6 : xreg4_rows[i].bn6;
		int how = ds ? xreg_rows[i].how : xreg4_rows[i].how;
		if (ds && !xreg_own(&xreg_rows[i])) { ++shared; continue; }
		if (!chips_record(id)) ++missing;
		if (how == XREG_PENDING) {
			fprintf(out, " %d", ds ? xreg_rows[i].bn5 : xreg4_rows[i].bn4);
			++pending;
		} else if (how == XREG_PA || how == XREG_DARK || how == XREG_CAPSULE || how == XREG_EXCLUDED || how == XREG_OP) ++special;
		else if (!chips_sits_out(id)) ++active;
		else ++missing;
	}
	fprintf(out, "\n%s registry %d, shared rows %d, active record/code %d, special %d, pending %d, missing %d\n",
		game[slot], rows, shared, active, special, pending, missing);
	return !missing && !pending;
}

static bool enemies(FILE *out, int slot) {
	bool ds = slot == SLOT_BN5;
	int nv = ds ? xvirus_bn5_count : xvirus_bn4_count;
	int nn = ds ? xnavi_bn5_count + 1 : xnavi_bn4_count;
	int viruses = 0, navis = 0, summons = 0;
	for (int i = 0; i < nv; ++i) {
		const XVirusFamily *v = ds ? xvirus_bn5[i] : xvirus_bn4[i];
		if (xvirus_installed(slot - 1, v->src_ai) != v) continue;
		++viruses;
		summons += v->summoned;
	}
	for (int i = 0; i < nn; ++i) {
		const XNavi *n = ds ? (i < xnavi_bn5_count ? xnavi_bn5[i] : xnavi_player_moved) : xnavi_bn4[i];
		int src = n->code.names[0];
		if ((ds ? xnavi_bn6_id(src) : xnavi_bn4_id(src)) == n->code.first_id) ++navis;
		else fprintf(out, "%s missing Navi AI %d\n", game[slot], n->code.src_ai);
	}
	fprintf(out, "%s virus families %d/%d (%d summon-only), Navis %d/%d\n", game[slot], viruses, nv, summons, navis, nn);
	return viruses == nv && navis == nn;
}

/* Start from silence for every header. A previous mix, a held voice or
 * a higher-priority effect must not make the next test pass or fail. */
static bool audible(int slot, int id) {
	if (!mp2k_init()) return false;
	mp2k_song_start_in(slot, id);
	for (int frame = 0; frame < 300; ++frame) {
		mp2k_frame();
		gba_sound_frame(mp2k_mix_right(), mp2k_mix_left(), mp2k_per_frame());
		int16_t samples[2048];
		int n = gba_sound_read(samples, 1024);
		for (int i = 0; i < 2 * n; ++i)
			if (samples[i] > 4 || samples[i] < -4) return true;
	}
	return false;
}

static bool audio_check(FILE *out, int slot) {
	int tracks = 0, played = 0;
	for (int i = 0; i < jukebox_song_count; ++i) {
		const JukeSong *s = &jukebox_songs[i];
		if (s->game != slot) continue;
		++tracks;
		if (audible(slot, s->song)) ++played;
		else fprintf(out, "%s silent music %d\n", game[slot], s->song);
	}
	fprintf(out, "%s Jukebox %d/%d audible\n", game[slot], played, tracks);
	if (slot == SLOT_BN5) {
		fprintf(out, "BN5 effects use Gregar's sound table\n");
		return tracks > 0 && played == tracks;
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
		else fprintf(out, "%s silent effect %d\n", game[slot], id);
	}
	fprintf(out, "%s effects %d/%d audible\n", game[slot], heard, effects);
	return tracks > 0 && played == tracks && effects > 0 && heard == effects;
}

static bool areas(FILE *out) {
	int learned[ROM_SLOTS] = { 0 }, maps[ROM_SLOTS] = { 0 }, held = 0, battles = 0;
	bool seen[256] = { false }, ok = true;
	for (int id = 0; id < NET_AREAS + XAREAS_MAX; ++id) {
		const NetAreaDef *a = net_area_def(id);
		if (!a) continue;
		LayerKit kit;
		if (netmap_kit(id, &kit)) ++learned[a->xrom];
		else {
			fprintf(out, "area %d failed to learn tiles\n", id);
			ok = false;
		}
		if (!a->xrom) continue;
		held += a->held;
		xbackdrop_map(id);
		uint32_t record = xbackdrop_area_record(id);
		if (record && record == xbackdrop_map_record(a->over[0], a->over[1])) ++maps[a->xrom];
		else {
			fprintf(out, "area %d missing map backdrop or animations\n", id);
			ok = false;
		}
		if (!a->xbg) continue;
		int bg = xbackdrop_install(id);
		if (bg < 0 || bg >= 255) {
			fprintf(out, "area %d missing battle background %d\n", id, a->xbg);
			ok = false;
		} else if (!seen[bg]) {
			seen[bg] = true;
			++battles;
		}
	}
	fprintf(out, "tile sets BN6 %d, BN5 %d, BN4 %d (%d held)\n", learned[SLOT_BN6], learned[SLOT_BN5], learned[SLOT_BN4], held);
	fprintf(out, "imported map backdrops and animations BN5 %d, BN4 %d, distinct battle backgrounds %d\n",
		maps[SLOT_BN5], maps[SLOT_BN4], battles);
	return ok;
}

int rom_content_run(const char *path) {
	if (roms_missing() || !emu_init(R.data, ROM_SIZE) || !xinstall_bn5() || !xchips_code_ready()) return 1;
	FILE *out = !strcmp(path, "-") ? stdout : fopen(path, "w");
	if (!out) return 1;
	bool ok = true;
	for (int slot = 0; slot < ROM_SLOTS; ++slot) {
		if (slot != SLOT_BN6) {
			ok &= registry(out, slot);
			ok &= enemies(out, slot);
		}
		ok &= audio_check(out, slot);
	}
	ok &= areas(out);
	if (ferror(out)) ok = false;
	if (out != stdout && fclose(out)) ok = false;
	return ok ? 0 : 1;
}

#endif

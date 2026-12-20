/* Exercise the same readers and installs as play. Report numbers only.
 * A registered source, an installed actor and a reward are different
 * things. See docs/multirom/status.md. */
#include "rom_content.h"

#ifndef __PSP__

#include <stdio.h>
#include <string.h>

#include "bn4_tournament.h"
#include "bn6_chips.h"
#include "chip_pool.h"
#include "chips.h"
#include "xchips.h"
#include "xchips_pas.h"
#include "emu.h"
#include "netmap.h"
#include "rom.h"
#include "rom_content_audio.h"
#include "rom_routes.h"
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

/* A registered row can still be lost to a same-name alias or a pool
 * filter. Check the actual catalogue and recipes after installation. */
static bool ds_catalogue(FILE *out) {
	short pool[XREG_IDS];
	bool listed[XREG_IDS] = { false };
	int n = chip_pool_list(CHIP_NET_BN5, pool, XREG_IDS);
	for (int i = 0; i < n; ++i) listed[pool[i]] = true;
	int missing = 0;
	for (int i = 0; i < xreg_count; ++i) {
		const XChipReg *r = &xreg_rows[i];
		const uint8_t *record = chips_record(r->bn6);
		bool pay = record && record[BN6_CHIP_LIBRARY_TYPE] <= XCHIPS_GIGA && !xchips_kept_out(r->bn6) &&
			r->how != XREG_DARK && r->how != XREG_PA && r->how != XREG_CAPSULE && (r->bn5 < 187 || r->bn5 > 198);
		if (!record || listed[r->bn6] != pay || (pay && xchips_run_chip(r->bn5) != r->bn6)) {
			fprintf(out, "BN5 catalogue source %d, chip %d, expected %d, found %d\n", r->bn5, r->bn6, pay, listed[r->bn6]);
			++missing;
		}
	}
	fprintf(out, "BN5 catalogue %d ordinary IDs, %d mismatches\n", n, missing);
	return !missing;
}

static bool four_catalogue(FILE *out) {
	short pool[XREG_IDS];
	bool listed[XREG_IDS] = { false }, formed[XREG_IDS] = { false };
	int n = chip_pool_list(CHIP_NET_BN4, pool, XREG_IDS);
	for (int i = 0; i < n; ++i) listed[pool[i]] = true;
	for (int i = 0; i < xchips_pas4_count; ++i) formed[xchips_pas4[i].pa] = true;
	int normal = 0, dark = 0, pa = 0, orders = 0, loans = 0, controls = 0;
	bool ok = true;
	for (int i = 0; i < xreg4_count; ++i) {
		const XChipReg4 *r = &xreg4_rows[i];
		bool pay = false;
		if (r->how == XREG_PA) pa += formed[r->bn6] && r->sub != 0xFF;
		else if (r->how == XREG_OP) ++orders;
		else if (r->how == XREG_EXCLUDED) ++controls;
		else if (r->bn6 == XREG_BUGCHAIN) ++loans;
		else if (xreg4_dark(r->bn6)) ++dark;
		else { pay = true; ++normal; }
		if (listed[r->bn6] != pay) {
			fprintf(out, "BN4 catalogue source %d, chip %d, expected %d, found %d\n", r->bn4, r->bn6, pay, listed[r->bn6]);
			ok = false;
		}
	}
	fprintf(out, "BN4 own rows, catalogue %d, dark %d, NetBattle %d, Real-Op %d, source-only %d, advances %d\n",
		normal, dark, loans, orders, controls, pa);
	return ok && normal + dark + loans + orders + controls + pa == xreg4_count;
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

static bool special_backgrounds(FILE *out) {
	static const int ids[] = { BN4_BG_DUO, BN4_BG_DEN, BN4_BG_EAGLE, BN4_BG_RED_SUN };
	for (size_t i = 0; i < sizeof ids / sizeof *ids; ++i) {
		int bg = xbackdrop_bn4(ids[i]);
		if (bg < 0 || bg >= 255) {
			fprintf(out, "BN4 special battle background %d failed\n", ids[i]);
			return false;
		}
	}
	fprintf(out, "BN4 Duo and tournament backgrounds 4/4 installed\n");
	return true;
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
		if (a->held) continue;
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
		ok &= rom_content_audio(out, slot, game[slot]);
	}
	ok &= ds_catalogue(out);
	ok &= four_catalogue(out);
	ok &= areas(out);
	ok &= special_backgrounds(out);
	if (ok) ok = rom_routes(out);
	if (ferror(out)) ok = false;
	if (out != stdout && fclose(out)) ok = false;
	return ok ? 0 : 1;
}

#endif

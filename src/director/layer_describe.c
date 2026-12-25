/* What stands on the layer, in the state's words (layer_describe,
 * director_layer.h): the exit pad, the guardian heard of, the Mystery Data
 * taken, the locks, a Navi gate, what MegaMan stands on, and HPMemory at
 * BN6's cap (its flag, and what the rich data holds at it). Read by
 * tests/scenarios (docs/devtools/scenarios.md); nothing here changes the game. */
#include <stdio.h>

#include "blockers.h"
#include "bn6_fields.h"
#include "bn6_map.h"
#include "director_layer.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "guardians.h"
#include "layer_objs.h"
#include "mapslot.h"
#include "meta.h"
#include "navicust.h"
#include "net_shapes.h"
#include "netmap.h"
#include "rivals.h"
#include "screen_maps.h"
#include "scripts.h"
#include "xbackdrop.h"

/* whether panel (px, py) is one of the `len` panels that lead from (x, y) along `dir` */
static bool on_run(int px, int py, int x, int y, int dir, int len) {
	for (int j = 1; j <= len; ++j)
		if (px == x + dir_dx[dir] * j && py == y + dir_dy[dir] * j) return true;
	return false;
}

/* HPMemory at BN6's cap (director_hp_cap.c, issue 967): the flag a Guardian
 * Data reads, and what the layer's first rich Mystery Data holds now, read
 * from its content in the ROM copy (hpmemory, chip ID, taken; none where
 * the layer holds no HPMemory) */
static void hp_cap_describe(FILE *f) {
	fprintf(f, "hpcap %s\n", flag_get(LAYER_HP_CAPPED_FLAG) ? "on" : "off");
	for (int k = 0; k < D.objs.nmd && k < 16; ++k) {
		uint32_t at = mapslot_md_content(k);
		if (!D.objs.md_rich[k][0] || !at) continue;
		if (flag_get(MAPSLOT_MD_FLAG + k)) fprintf(f, "richdata taken\n");
		else if (emu_read8(at) == 4 && emu_read8(at + 4) == SCRIPTS_HP_MEMORY) fprintf(f, "richdata hpmemory\n");
		else fprintf(f, "richdata kind %d %d\n", emu_read8(at), emu_read8(at + 4) | emu_read8(at + 5) << 8);
		return;
	}
	fprintf(f, "richdata none\n");
}

/* The NaviCust program a Mystery Data of the layer holds (layer_programs.c):
 * its number and colour, and whether it is taken; none where none does */
static void program_describe(FILE *f) {
	for (int k = 0; k < D.objs.nmd && k < 16; ++k)
		if (D.objs.md_find[k] >> 16 == MD_KIND_PROGRAM) {
			uint32_t at = mapslot_md_content(k);
			fprintf(f, "dataprogram %u %s %s\n", ((D.objs.md_find[k] & 0xFFFFu) - BN6_PROGRAM_ITEMS) / 4, at ? navicust_color_name(emu_read8(at + 3)) : "?",
				flag_get(MAPSLOT_MD_FLAG + k) ? "taken" : "there");
			return;
		}
	fprintf(f, "dataprogram none\n");
}

static const char *standing_on(void) {
	/* (the teleport pad MegaMan stands on) */
	int px = -1, py = -1;
	const char *on = "floor";
	if (!netmap_panel(bn6_player_x(), bn6_player_y(), &px, &py)) on = "none";
	for (int k = 0; k < 2 && layer.nteleports; ++k)
		if (px == layer.teleport_x[k] && py == layer.teleport_y[k]) on = k ? "teleport2" : "teleport1";
	/* (... or the set piece's panels: Rush's gap, an arrow lane, an invisible path) */
	for (int k = 0; k < layer.ngaps; ++k) if (on_run(px, py, layer.gap[k].x, layer.gap[k].y, layer.gap[k].dir, layer.gap[k].len)) on = "gap";
	for (int k = 0; k < layer.nlanes; ++k) if (on_run(px, py, layer.lane[k].x, layer.lane[k].y, layer.lane[k].dir, layer.lane[k].len)) on = "lane";
	for (int k = 0; k < layer.npaths; ++k) if (on_run(px, py, layer.path[k].x, layer.path[k].y, layer.path[k].dir, layer.path[k].len)) on = "path";
	return on;
}

void layer_describe(FILE *f) {
	int taken[MD_COLOURS] = { 0 };
	for (int k = 0; k < D.objs.nmd; ++k)
		taken[mystery_index(D.objs.md_colour[k])] += flag_get(MAPSLOT_MD_FLAG + k);
	fprintf(f, "exitpad %s\nheard %s\ngreentaken %d\nbluetaken %d\npurpletaken %d\n", D.exit_shut ? "shut" : "open", guardian_heard() ? "yes" : "no",
		taken[MD_GREEN_COUNT], taken[MD_BLUE_COUNT], taken[MD_PURPLE_COUNT]);
	fprintf(f, "redtaken %d\nuntrap %s\nredtrap %s\n", taken[MD_RED_COUNT], flag_get(BN6_FLAG_UNTRAP) ? "active" : "off",
		!D.objs.red_trap_flag ? "none" : flag_get(D.objs.red_trap_flag) ? "sprung" : "clear");
	fprintf(f, "exitlink %s\n", D.objs.exit_link == LINK_HOME ? "home" : D.objs.exit_link == LINK_NET ? "net" : "original");
	/* (the locks still standing, and a Security Cube's P-Code told) */
	int locks = 0;
	for (int k = 0; k < layer.nblocks; ++k) locks += flag_get(BLOCK_PRESENT_FLAG + k);
	fprintf(f, "locks %d\npcode %s\n", locks, flag_get(LAYER_PCODE_FLAG) ? "told" : "untold");
	/* (MegaMan's word on the way into a guardian's arena, briefing_words.c's last_stop, issue #1123) */
	fprintf(f, "laststop %s\n", D.last_stop_told ? "told" : "untold");
	/* (the starting folder the layer's whisper tells how to open, issue #864) */
	fprintf(f, "whisperfolder %s\n", D.objs.folder_told ? meta_folder(D.objs.folder_told)->name : "none");
	/* (a Navi gate's Navi, and whether his code is earned) */
	if (D.objs.gate_navi)
		fprintf(f, "gate %s %s\n", guardian(D.objs.gate_navi)->name, rival(D.objs.gate_navi)->megaman_won >= GATE_CODE ? "earned" : "sealed");
	fprintf(f, "on %s\n", standing_on());
	/* (the floor's picture against its tile map, screen_maps.h) */
	if (on_map()) fprintf(f, "staletiles %d\n", screen_maps_stale());
	/* (the backdrop its area's own map has, or another's: the matching
	 * map's a seed may bring, or a room of home's left behind, issue #1439) */
	fprintf(f, "backdrop %s\n", xbackdrop_map_record(D.group, D.number) == xbackdrop_area_record(D.layer_tiles) ? "own" : "other");
	hp_cap_describe(f);
	program_describe(f);
}

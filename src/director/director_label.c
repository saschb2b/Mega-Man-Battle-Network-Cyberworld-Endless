/* Where MegaMan is, in the words that last (director_layer.h): the map's
 * label at the bottom right, the PET's PLACE and the second screen's line.
 * A layer of the week's dive is one of the Deep Net's and never "Layer 4",
 * the run's own: the card says so once, this all along (docs/online/weekly-net.md). */
#include "director_layer.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "director.h"
#include "director_home.h"
#include "director_state.h"
#include "emu.h"
#include "guardians.h"
#include "text.h"
#include "weekly.h"

/* The label the game keeps at the map's bottom right: its own name for the
 * original map ("AquarumComp3") gave way to where the run is. The game's
 * label routine is pointed at an archive of ours whose every name is it. */
#define LABEL_AT    FREE_LABEL
#define LABEL_SIZE  0x1000
#define PET_LABEL_AT FREE_PET_LABEL          /* the PET's PLACE: the area and the layer (docs/engine/emulation/) */

#define LABEL_LETTERS 12

static char last[16], last_place[16];   /* the label and the PLACE as last written */

/* The archive holds more than names: the PET prints its HP, zenny and
 * BugFrags by scripts 0xF0-0xF2, and others are placeholders. A copy of the
 * player's own archive is written with only its twelve-letter names pointed
 * at the label. */
static int label_archive(const char *label, uint8_t *out, int max) {
	uint32_t src = rom_u32(BN6_MAP_NAMES_PTR - 0x08000000u) - 0x08000000u;
	if (src + 2 > ROM_SIZE) return 0;
	int n = rom_u16(src) / 2, end = 0;
	if (n <= 0 || n > 512) return 0;
	for (int k = 0; k < n; ++k) {
		int o = rom_u16(src + 2 * (uint32_t)k), j = o;
		while (src + (uint32_t)j < ROM_SIZE && R.data[src + (uint32_t)j] != 0xE6) ++j;
		if (j + 1 > end) end = j + 1;
	}
	if (end + 2 * LABEL_LETTERS + 1 > max) return 0;
	memcpy(out, R.data + src, (size_t)end);
	char padded[20];
	snprintf(padded, sizeof padded, "%*.*s", LABEL_LETTERS, LABEL_LETTERS, label);
	int len = end + ta_encode(padded, out + end, 2 * LABEL_LETTERS);
	out[len++] = 0xE6;
	for (int k = 0; k < n; ++k) {
		const uint8_t *s = R.data + src + rom_u16(src + 2 * (uint32_t)k);
		int letters = 0;
		while (*s < 0xE5 && letters <= LABEL_LETTERS) { s += rom_code_len(s, 2); ++letters; }
		if (*s != 0xE6 || letters != LABEL_LETTERS) continue;
		out[2 * k] = (uint8_t)end;
		out[2 * k + 1] = (uint8_t)(end >> 8);
	}
	return len;
}

const char *director_layer_label(int depth) {
	static char s[16];
	snprintf(s, sizeof s, weekly_on() ? "Deep Net %d" : "Layer %d", depth);
	return s;
}

void map_label(void) {
	char name[16];
	const char *here = director_layer_label(run.depth);
	if (D.town) snprintf(name, sizeof name, "%s", home_place_name());
	else if (run.side_kind == LAYER_UNDERNET) snprintf(name, sizeof name, "Undernet");
	else if (run.side_kind == LAYER_SECRET) snprintf(name, sizeof name, "Secret Area");
	else if (run.side_kind == LAYER_CROSSTALK) snprintf(name, sizeof name, "Crosstalk");
	else if (run.side_kind == LAYER_GLITCH) snprintf(name, sizeof name, "%.14s?", here);
	else if (run.side_kind == LAYER_BACK) snprintf(name, sizeof name, "%s", guardian_area_short(run.biome));
	else if (run.biome == BIOME_NEST) snprintf(name, sizeof name, "Cybeast Nest");
	else snprintf(name, sizeof name, "%s", here);
	/* the PET's PLACE says where, beside the layer ("ACDC HP 8"): a
	 * label of its own, the map's entry keeping "Layer 8"; a dive's says
	 * whose net it is, as the map's */
	char place[16];
	if (D.town || run.side_kind != LAYER_NORMAL || run.biome == BIOME_NEST || weekly_on()) snprintf(place, sizeof place, "%s", name);
	else snprintf(place, sizeof place, "%s %d", guardian_area_short(run.biome), run.depth);
	director_map_label(home_in_hp() || home_in_den() || home_in_cafe() ? home_hp_label() : name, place);
}

void director_map_label(const char *name, const char *place) {
	if (!strcmp(name, last) && !strcmp(place, last_place) && emu_read32(BN6_MAP_NAMES_PTR) == LABEL_AT &&
		emu_read32(BN6_PET_MAP_NAMES_PTR) == PET_LABEL_AT) return;
	snprintf(last, sizeof last, "%s", name);
	snprintf(last_place, sizeof last_place, "%s", place);
	/* (right-aligned with spaces: the game pads its own with underscores,
	 * which show) */
	static uint8_t a[LABEL_SIZE];
	int len = label_archive(name, a, sizeof a);
	if (!len) return;
	emu_write(LABEL_AT, a, (size_t)len);
	emu_write32(BN6_MAP_NAMES_PTR, LABEL_AT);
	int plen = label_archive(place, a, sizeof a);
	if (plen) {
		emu_write(PET_LABEL_AT, a, (size_t)plen);
		emu_write32(BN6_PET_MAP_NAMES_PTR, PET_LABEL_AT);
	} else emu_write32(BN6_PET_MAP_NAMES_PTR, LABEL_AT);
}

void label_describe(FILE *f) {
	if (last[0]) fprintf(f, "label %s\npetplace %s\n", last, last_place);
}

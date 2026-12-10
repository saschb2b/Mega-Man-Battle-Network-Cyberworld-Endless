/* The Battle Lab's builder's words (lab_text.h). */
#include "lab_text.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_panels.h"
#include "xpanels.h"

const char lab_title[] = "BATTLE LAB";
const char lab_go[] = "BATTLE!";
const char *const lab_tabs[4] = { "FOES", "FIELD", "STAGE", "SETS" };
const char lab_row_preset[] = "Preset";
const char lab_row_area[] = "Background";
const char lab_row_song[] = "Song";
const char lab_row_folder[] = "Folder";
const char lab_row_realop[] = "Real-Op";
const char lab_own_song[] = "Battle's own";
const char lab_plain_field[] = "Plain";
const char lab_ask_leave[] = "Leave the Lab?";
const char lab_yes[] = "Yes";
const char lab_no[] = "No";

void lab_info_value(char *out, size_t n, const char *name) {
	size_t k = strlen(name);
	bool ended = k && strchr(".!?", name[k - 1]);
	snprintf(out, n, ended ? "%s" : "%s.", name);
}

const char *lab_panel_name(int type) {
	static const char *const names[XPANEL_TYPES] = {
		[BN6_PANEL_HOLE] = "Hole", [BN6_PANEL_PLAIN] = "Plain", [BN6_PANEL_CRACKED] = "Cracked", [BN6_PANEL_POISON] = "Poison",
		[BN6_PANEL_HOLY] = "Holy", [BN6_PANEL_GRASS] = "Grass", [BN6_PANEL_ICE] = "Ice", [BN6_PANEL_VOLCANO] = "Volcano",
		[BN6_PANEL_CONVEYOR_UP] = "Conveyor up", [BN6_PANEL_CONVEYOR_DOWN] = "Conveyor down",
		[BN6_PANEL_CONVEYOR_LEFT] = "Conveyor left", [BN6_PANEL_CONVEYOR_RIGHT] = "Conveyor right",
		/* (the other games', after their game as STAGE names theirs) */
		[XPANEL_LAVA] = "BN5 Lava", [XPANEL_SEA] = "BN5 Sea", [XPANEL_MAGNET] = "BN5 Magnet", [XPANEL_HOLE] = "BN4 Hole",
	};
	return type >= 0 && type < XPANEL_TYPES && names[type] ? names[type] : "";
}

const char *lab_version_word(int version) {
	static const char *const words[6] = { "V1", "V2", "V3", "SP", "Rare", "Rare2" };
	return version >= 0 && version < 6 ? words[version] : "";
}

void lab_count_words(char *out, size_t n, int foes, int most) { snprintf(out, n, "%d/%d", foes, most); }

void lab_preset_words(char *out, size_t n, int field) { snprintf(out, n, "Field %d", field); }

void lab_info_family(char *out, size_t n, int hp, int deleted) { snprintf(out, n, "HP %d. Deleted %d.", hp, deleted); }

void lab_info_gauge(char *out, size_t n, int deleted, int complete) { snprintf(out, n, "Battle data %d of %d.", deleted, complete); }

void lab_info_lifted(char *out, size_t n, const char *name, int foes, int most) {
	(void)name;
	if (foes >= most) snprintf(out, n, "Take one off first.");
	else snprintf(out, n, "Set it on a panel.");
}

void lab_info_panel(char *out, size_t n, const char *panel, const char *foe) { snprintf(out, n, "%s.", foe && foe[0] ? foe : panel); }

void lab_info_empty(char *out, size_t n) { snprintf(out, n, "No foes are set."); }

/* a win's two lines for the information box, 13 letters each at most (its 105 pixels): the time and the busting level,
 * then the HP lost; '|' the line's break, which a box of one line reads as a space (lab_draw.c) */
static void win_words(char *out, size_t n, int frames, int bust, int hp_lost) {
	int cs = frames * 100 / 60, m = cs / 6000, sec = cs / 100 % 60;
	char level[12] = "S", hp[16] = "No HP lost.";
	cs %= 100;
	if (bust < 11) snprintf(level, sizeof level, "%d", bust);
	if (hp_lost > 0) snprintf(hp, sizeof hp, "HP -%d.", hp_lost);
	snprintf(out, n, "%d:%02d:%02d Lv %s|%s", m, sec, cs, level, hp);
}

void lab_info_result(char *out, size_t n, const LabResult *r) {
	int cs = r->frames * 100 / 60, m = cs / 6000, sec = cs / 100 % 60;
	cs %= 100;
	if (r->end == LAB_WON) win_words(out, n, r->frames, r->bust, r->hp_lost);
	else if (r->end == LAB_DELETED) snprintf(out, n, "Deleted at|%d:%02d:%02d.", m, sec, cs);
	else snprintf(out, n, "Left at|%d:%02d:%02d.", m, sec, cs);
}

void lab_set_words(char *out, size_t n, int slot) { snprintf(out, n, "%d", slot + 1); }

void lab_set_value(char *out, size_t n, int foes) {
	if (!foes) snprintf(out, n, "Empty");
	else if (foes == 1) snprintf(out, n, "1 foe");
	else snprintf(out, n, "%d foes", foes);
}

void lab_stage_words(char *out, size_t n, const char *tag, const char *name, bool second) {
	if (tag && tag[0]) snprintf(out, n, "%s %s", tag, name);
	else if (second) snprintf(out, n, "%s 2", name);
	else snprintf(out, n, "%s", name);
}

void lab_info_folder(char *out, size_t n, bool labs) { snprintf(out, n, labs ? "The Lab's. A edits it." : "MegaMan's own."); }

void lab_info_realop(char *out, size_t n, bool on) {
	snprintf(out, n, on ? "On. MegaMan|fights alone." : "Off. Normal|controls.");
}

void lab_info_set(char *out, size_t n, int foes, int bust, int frames, int hp_lost) {
	if (!foes) snprintf(out, n, "Nothing set here.");
	else if (!bust) snprintf(out, n, "No win yet.");
	else win_words(out, n, frames, bust, hp_lost);
}

const char *lab_navi_word(int kind, int version) {
	static const char *const words[3][6] = { { "V1", "EX", "SP" }, { "V1", "V2", "V3", "SP" }, { "1", "2", "3", "4", "5", "6" } };
	const char *w = kind >= 0 && kind < 3 && version >= 0 && version < 6 ? words[kind][version] : NULL;
	return w ? w : "";
}

void lab_info_navi(char *out, size_t n, int hp, int wins) { snprintf(out, n, "HP %d. Beaten %d.", hp, wins); }

void lab_info_alone(char *out, size_t n) { snprintf(out, n, "A Navi fights alone."); }


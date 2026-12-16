/* launcher_text.h. Menu words: short, plain, the ROMs named as a player
 * finds them on the cartridge (BN6 Cybeast Gregar (USA)), the same names
 * Android's and iOS's ROM looks and the browser's page give. */
#include "launcher_text.h"

#include <stdio.h>
#include <string.h>

#include "pick.h"
#include "rom.h"

/* In LauncherWord order. */
static const char *const words[] = {
	"ROMS",   /* W_TITLE */
	"NEEDED",   /* W_NEEDED */
	"OPTIONAL",   /* W_OPTIONAL */
	"READY",   /* W_READY */
	"CHOOSE FILES",   /* W_CHOOSE_FILES */
	"ADD FOLDER",   /* W_FOLDER */
	"ADD FILES",   /* W_FILES */
	"SCAN AGAIN",   /* W_LOOK_AGAIN */
	"WAITING",   /* W_WAITING */
	"PLAY",   /* W_PLAY */
	"DONE",   /* W_DONE */
	"ADD",   /* W_ADD */
	"BACK",   /* W_BACK */
	"SCAN",   /* W_SCAN */
	"No new ROMs found. Check the USA versions above.",   /* W_NO_MATCH */
	"No matching ROMs. Check the USA versions and use .gba, .nds or .zip files.",   /* W_NO_FILES */
	"No new ROMs. Put .gba, .nds or .zip files in Downloads and scan again.",   /* W_RESCAN */
	"Nothing selected. Your ROMs are unchanged.",   /* W_CANCELLED */
	"Could not open that selection. Try again.",   /* W_FAILED */
	"Extract the ROM file first",   /* W_UNPACK */
	"No .gba file or .nds file in this zip",   /* W_NO_MEMBER */
	"Cannot open this zip. Extract the ROM first",   /* W_BAD_ZIP */
	"Cannot read this file or folder",   /* W_UNREADABLE */
	"Choose a .gba or .nds ROM",   /* W_NOT_ROM */
};
_Static_assert(sizeof words / sizeof *words == W_COUNT, "a word for each LauncherWord");

const char *launcher_word(LauncherWord w) { return (unsigned)w < W_COUNT ? words[w] : ""; }

/* The edition on each cartridge and what it adds to a run. */
static const struct { const char *shortname, *caption, *brief, *label[3], *tag, *named, *adds; } slots[SLOTS] = {
	[SLOT_BN6] = { "BN6", "Cybeast Gregar (USA)", "Gregar (USA)", { "GREGAR", "CYBEAST", "GREGAR" }, "BN6 Cybeast Gregar (USA)",
		"BN6 Gregar", "" },
	[SLOT_BN5] = { "BN5", "Team Colonel (USA)", "Colonel (USA)", { "COLONEL", "TEAM", "COLONEL" }, "BN5 Team Colonel (USA)",
		"BN5 Team Colonel or Double Team DS", "Adds areas, viruses, Navis and chips." },
	[SLOT_BN4] = { "BN4", "Red Sun (USA)", "Red Sun (USA)", { "RED SUN", "RED", "SUN" }, "BN4 Red Sun (USA)",
		"BN4 Red Sun or Blue Moon", "Adds areas, viruses, Navis and chips." },
};

static int clamp_slot(int slot) { return slot >= 0 && slot < SLOTS ? slot : SLOT_BN6; }

const char *slot_short(int slot) { return slots[clamp_slot(slot)].shortname; }
const char *slot_caption(int slot, bool brief) {
	if (slot == SLOT_BN5) {
		if (!XR[XROM_BN5_COLONEL_US].data) return brief ? "GBA or DS" : "Team Colonel or DS";
		if (xrom_double_team()) return brief ? "Double Team DS" : "Double Team DS (USA)";
	}
	if (slot == SLOT_BN4) {
		if (!XR[XROM_BN4_RED_SUN_US].data) return brief ? "Red or Blue" : "Red Sun or Blue Moon";
		if (xrom_blue_moon()) return brief ? "Blue Moon" : "Blue Moon (USA)";
	}
	return brief ? slots[clamp_slot(slot)].brief : slots[clamp_slot(slot)].caption;
}
const char *slot_label(int slot, int line, bool large) {
	if (slot == SLOT_BN5 && xrom_double_team()) return large ? (line ? "TEAM DS" : "DOUBLE") : "DS";
	if (slot == SLOT_BN4 && xrom_blue_moon()) return large ? (line ? "MOON" : "BLUE") : "BLUE";
	return slots[clamp_slot(slot)].label[large ? 1 + (line ? 1 : 0) : 0];
}

/* The cartridges in a set, in screen order. */
static void list_of(unsigned bits, char *out, size_t n) {
	int count = 0, done = 0;
	for (int s = 0; s < SLOTS; ++s) count += (bits >> s) & 1;
	if (n) out[0] = 0;
	for (int s = 0; s < SLOTS; ++s) {
		if (!((bits >> s) & 1)) continue;
		size_t m = strlen(out);
		const char *sep = !done ? "" : done == count - 1 ? " and " : ", ";
		snprintf(out + m, n - m, "%s%s", sep, slots[s].shortname);
		++done;
	}
}

void note_slot_empty(int slot, unsigned kind, char *out, size_t n) {
	const char *tag = slot == SLOT_BN5 ? "BN5 Team Colonel or Double Team DS (USA)" : slot == SLOT_BN4 ? "BN4 Red Sun or Blue Moon (USA)" : slots[clamp_slot(slot)].tag;
	if (!(ROMS_REQUIRED & (1u << slot)))
		snprintf(out, n, "%s. %s", tag, slots[clamp_slot(slot)].adds);
	else if (kind & PICK_FILES)
		snprintf(out, n, "Add %s to play. Choose a folder or select ROMs.", tag);
	else if (kind & PICK_FILE)
		snprintf(out, n, "Add %s to play. Drop files or a folder here (.gba, .nds or .zip).", tag);
	else
		snprintf(out, n, "Put %s in Downloads (.gba, .nds or .zip). Scanning automatically.", tag);
}

void note_slot_ready(int slot, char *out, size_t n) {
	int s = clamp_slot(slot);
	if (s == SLOT_BN5 && xrom_double_team()) {
		snprintf(out, n, "BN5 Double Team DS verified. DS music, BN6 sound effects.");
		return;
	}
	snprintf(out, n, "%s verified. %s", s == SLOT_BN4 && xrom_blue_moon() ? "BN4 Blue Moon (USA)" : slots[s].tag, s == SLOT_BN6 ? "Ready to play." : slots[s].adds);
}

void note_play(unsigned in, unsigned missing, bool from_title, char *out, size_t n) {
	char with[64], later[64];
	list_of(in, with, sizeof with);
	list_of(missing, later, sizeof later);
	if (from_title) snprintf(out, n, "Return to the title with %s.", with);
	else if (!missing) snprintf(out, n, "All ROMs ready. Play with %s.", with);
	else snprintf(out, n, "Play with %s. Add %s later from the title under Options > Game > ROMs.", with, later);
}

void note_alt(unsigned kind, char *out, size_t n) {
	if (kind & PICK_FILES) snprintf(out, n, "Select .gba, .nds or .zip files, including files in Downloads.");
	else if (kind & PICK_FOLDER) snprintf(out, n, "Check this folder and one level inside it. Only matching ROMs are copied.");
	else snprintf(out, n, "Check Downloads, your ROM library and the game's ROM folder again.");
}

void note_added(unsigned added, unsigned already, unsigned in, char *out, size_t n) {
	char games[64];
	list_of(added ? added : already, games, sizeof games);
	unsigned need = ROMS_REQUIRED & ~in;
	for (int s = 0; s < SLOTS; ++s) {
		if (!(need & (1u << s))) continue;
		snprintf(out, n, "%s ready. Add %s to play.", games, slots[s].tag);
		return;
	}
	snprintf(out, n, "%s %s. Ready to play.", games, added ? "added" : "already here");
}

void note_not_kept(unsigned lost, char *out, size_t n) {
	char games[64];
	list_of(lost, games, sizeof games);
	snprintf(out, n, "Could not save a copy of %s. Keep the original for next time.", games);
}

void note_refused(const char *file, const char *why, char *out, size_t n) {
	/* The reason must fit even when the file has a long name. */
	snprintf(out, n, "%s. %s", why, file);
	if (n && *out >= 'a' && *out <= 'z') *out -= 'a' - 'A';
}

void note_problem(const char *why, int rejected, unsigned added, char *out, size_t n) {
	char games[64];
	list_of(added, games, sizeof games);
	if (rejected > 1) snprintf(out, n, "%d skipped. %s", rejected, why);
	else if (added) snprintf(out, n, "%s added. %s", games, why);
	else snprintf(out, n, "%s", why);
}

void note_gone(unsigned gone, char *out, size_t n) {
	char games[64];
	list_of(gone, games, sizeof games);
	snprintf(out, n, "Missing %s. Add %s again or play without %s.", games, gone & (gone - 1) ? "them" : "it", gone & (gone - 1) ? "them" : "it");
}

/* The other versions of the games on the cartridges, by their header's
 * game code (android/.../RomLook.java's and src/core/ios.m's), each named
 * where its cartridge is shown */
static const struct { int slot; const char *code, *why; } others[] = {
	{ SLOT_BN6, "BR6E", "BN6 Cybeast Falzar, not Gregar" },
	{ SLOT_BN6, "BR6P", "BN6 Cybeast Falzar (Europe), not Gregar (USA)" },
	{ SLOT_BN6, "BR6J", "Rockman EXE 6 Falzar (Japan), not BN6 Gregar (USA)" },
	{ SLOT_BN6, "BR5P", "BN6 Cybeast Gregar (Europe), not the USA version" },
	{ SLOT_BN6, "BR5J", "Rockman EXE 6 Gregar (Japan), not the USA version" },
	{ SLOT_BN5, "BRBE", "BN5 Team ProtoMan, not Team Colonel" },
	{ SLOT_BN5, "BRBP", "BN5 Team ProtoMan (Europe), not Team Colonel (USA)" },
	{ SLOT_BN5, "BRBJ", "Rockman EXE 5 Team of Blues (Japan), not BN5 Team Colonel (USA)" },
	{ SLOT_BN5, "BRKP", "BN5 Team Colonel (Europe), not the USA version" },
	{ SLOT_BN5, "BRKJ", "Rockman EXE 5 Team of Colonel (Japan), not the USA version" },
	{ SLOT_BN4, "B4BJ", "Rockman EXE 4 Blue Moon (Japan), not the USA version" },
	{ SLOT_BN4, "B4WJ", "Rockman EXE 4 Red Sun (Japan), not the USA version" },
};

int refuse_slot(const char code[4], unsigned shown) {
	for (size_t i = 0; i < sizeof others / sizeof *others; ++i)
		if ((shown >> others[i].slot & 1) && !memcmp(code, others[i].code, 4)) return others[i].slot;
	return -1;
}

const char *refuse_why(const char code[4], int slot_of_code, bool changed, unsigned shown) {
	static char s[128];
	if (changed && slot_of_code >= 0) {
		snprintf(s, sizeof s, "Use an unmodified copy of %s",
			slot_of_code == SLOT_BN5 && !memcmp(code, "A5TE", 4) ? "BN5 Double Team DS (USA)" :
			slot_of_code == SLOT_BN4 && !memcmp(code, "B4BE", 4) ? "BN4 Blue Moon (USA)" : slots[clamp_slot(slot_of_code)].tag);
		return s;
	}
	for (size_t i = 0; i < sizeof others / sizeof *others; ++i)
		if ((shown >> others[i].slot & 1) && !memcmp(code, others[i].code, 4)) return others[i].why;
	/* ("not BN6 Gregar or BN5 Team Colonel") */
	int count = 0, done = 0;
	for (int k = 0; k < SLOTS; ++k) count += (shown >> k) & 1;
	snprintf(s, sizeof s, "not ");
	for (int k = 0; k < SLOTS; ++k) {
		if (!((shown >> k) & 1)) continue;
		size_t m = strlen(s);
		const char *sep = !done ? "" : done == count - 1 ? " or " : ", ";
		snprintf(s + m, sizeof s - m, "%s%s", sep, slots[k].named);
		++done;
	}
	return s;
}

void saves_line_desktop(const char *where, char *out, size_t n) { snprintf(out, n, "Saves: %s", where); }

void saves_line_phone(const char *folder, bool automatic, bool refused, char *out, size_t n) {
	char f[20];
	/* (a long name cut, so that the line stays one) */
	if (folder && strlen(folder) > 14) snprintf(f, sizeof f, "%.12s...", folder);
	else snprintf(f, sizeof f, "%s", folder ? folder : "");
	if (!automatic) snprintf(out, n, "Saves: on this device\nNo copy: turned off in SAVES");
	else if (!f[0]) snprintf(out, n, "Saves: on this device only\nChoose a folder in SAVES for a copy");
	else if (refused) snprintf(out, n, "Saves: on this device only\nNo copy in %s: choose it again", f);
	else snprintf(out, n, "Saves: on this device\nA copy in %s, for a reinstall", f);
}

const char *quit_words(bool pad) {
#ifdef __ANDROID__
	return pad ? "Hold SELECT+START again to quit" : "Press Back again to quit";
#else
	return pad ? "Hold SELECT+START again to quit" : "Press Esc again to quit";
#endif
}

/* launcher_text.h. Menu words: short, plain, the ROMs named as a player
 * finds them on the cartridge (BN6 Cybeast Gregar (USA)), a Japanese one
 * by its game's name here and its region (BN6 Gregar (Japan)), the same
 * names Android's and iOS's ROM looks and the browser's page give. */
#include "launcher_text.h"

#include <stdio.h>
#include <string.h>

#include "pick.h"
#include "rom.h"

/* In LauncherWord order. */
static const char *const words[] = {
	"USA/JPN ROMS",   /* W_TITLE */
	"NEEDED",   /* W_NEEDED */
	"READY",   /* W_READY */
	"USA/JPN ROM CHECK",   /* W_CHECK */
	"QUIT",   /* W_QUIT */
	"Add the missing ROMs, then restart.",   /* W_RESTART */
	"Use USA or Japan ROMs.",   /* W_REPLACE */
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
	"No new ROMs found. Check the versions above.",   /* W_NO_MATCH */
	"No matching ROMs. Check the versions above and use .gba, .nds or .zip files.",   /* W_NO_FILES */
	"No new ROMs. Put .gba, .nds or .zip files in Downloads and scan again.",   /* W_RESCAN */
	"Nothing selected. Your ROMs are unchanged.",   /* W_CANCELLED */
	"Could not open that selection. Try again.",   /* W_FAILED */
	"COPYING",   /* W_COPYING */
	"COPY",   /* W_COPY */
	"CANCEL",   /* W_CANCEL */
	"SHARE ROMS",   /* W_SHARE */
	"STOP SHARING",   /* W_STOP_SHARING */
	"Extract the ROM file first",   /* W_UNPACK */
	"No .gba file or .nds file in this zip",   /* W_NO_MEMBER */
	"Cannot open this zip. Extract the ROM first",   /* W_BAD_ZIP */
	"Cannot read this file or folder",   /* W_UNREADABLE */
	"Choose a .gba or .nds ROM",   /* W_NOT_ROM */
	"Prefer BN5's GBA music? Press again to add Team Colonel or ProtoMan.",   /* W_GBA_ASK */
	"BN5's GBA version is in. Choose BN5 music in Options' Audio.",   /* W_GBA_HERE */
	"BN5 now plays its GBA music. Options' Audio changes it.",   /* W_GBA_ON */
	"BN5 now plays its GBA music.",   /* W_GBA_TOO */
	"Could not save a copy: keep the original for next time.",   /* W_GBA_LOST */
	"No BN5 music to read in this file",   /* W_GBA_SILENT */
};
_Static_assert(sizeof words / sizeof *words == W_COUNT, "a word for each LauncherWord");

const char *launcher_word(LauncherWord w) { return (unsigned)w < W_COUNT ? words[w] : ""; }

/* Each slot whichever edition fills it: its open spot's captions, what to
 * look for, its game's name, and what it adds to a run. */
static const struct { const char *shortname, *caption[CAPTIONS], *needed, *named, *adds; } slots[SLOTS] = {
	[SLOT_BN6] = { "BN6", { "Cybeast Gregar", "Gregar", "Gregar" }, "BN6 Cybeast Gregar (USA or Japan)", "BN6 Gregar", "Runs the game." },
	[SLOT_BN5] = { "BN5", { "Double Team DS or Twin Leaders", "Double Team DS", "DS" }, "BN5 Double Team DS (USA) or Twin Leaders DS (Japan)",
		"BN5 Double Team DS", "Adds both teams, areas, viruses and chips." },
	[SLOT_BN4] = { "BN4", { "Red Sun or Blue Moon", "Red or Blue", "Red or Blue" }, "BN4 Red Sun or Blue Moon (USA or Japan)",
		"BN4 Red Sun or Blue Moon", "Adds areas, viruses, Navis and chips." },
};

/* The edition on a cartridge, by its game code: its captions, its two
 * lines on the read-only check and its name in a note. */
typedef struct { const char *code, *caption[CAPTIONS], *check[2], *tag; } Edition;
static const Edition editions[] = {
	{ "BR5E", { "Cybeast Gregar (USA)", "Gregar (USA)", "Gregar (USA)" }, { "CYBEAST", "GREGAR" }, "BN6 Cybeast Gregar (USA)" },
	{ "BR5J", { "Gregar (Japan)", "Gregar (JPN)", "Gregar (JPN)" }, { "GREGAR", "JAPAN" }, "BN6 Gregar (Japan)" },
	{ "A5TE", { "Double Team DS (USA)", "Double Team DS", "DS (USA)" }, { "DOUBLE", "TEAM DS" }, "BN5 Double Team DS (USA)" },
	{ "A5TJ", { "Twin Leaders DS (Japan)", "Twin Leaders DS", "DS (JPN)" }, { "TWIN", "LEADERS" }, "BN5 Twin Leaders DS (Japan)" },
	{ "B4WE", { "Red Sun (USA)", "Red Sun (USA)", "Red Sun" }, { "RED", "SUN" }, "BN4 Red Sun (USA)" },
	{ "B4WJ", { "Red Sun (Japan)", "Red Sun (JPN)", "Red Sun" }, { "RED", "SUN" }, "BN4 Red Sun (Japan)" },
	{ "B4BE", { "Blue Moon (USA)", "Blue Moon", "Blue Moon" }, { "BLUE", "MOON" }, "BN4 Blue Moon (USA)" },
	{ "B4BJ", { "Blue Moon (Japan)", "Blue Moon", "Blue Moon" }, { "BLUE", "MOON" }, "BN4 Blue Moon (Japan)" },
};

static int clamp_slot(int slot) { return slot >= 0 && slot < SLOTS ? slot : SLOT_BN6; }

static const Edition *edition_of(const char *code) {
	for (size_t i = 0; code && i < sizeof editions / sizeof *editions; ++i)
		if (!memcmp(code, editions[i].code, 4)) return &editions[i];
	return NULL;
}

/* The one in `slot`, NULL for an open spot */
static const Edition *edition_in(int slot) {
	if (slot == SLOT_BN6) return R.data && R.layout ? edition_of(R.layout->code) : NULL;
	const XRom *x = slot > 0 && slot < SLOTS ? &XR[slot - 1] : NULL;
	return x && x->data && x->layout ? edition_of(x->layout->code) : NULL;
}

const char *slot_short(int slot) { return slots[clamp_slot(slot)].shortname; }
const char *slot_caption(int slot, CaptionSize size) {
	const Edition *e = edition_in(slot);
	return e ? e->caption[size] : slots[clamp_slot(slot)].caption[size];
}

/* The read-only check has room to spell out both editions of a slot. */
const char *slot_check_line(int slot, int line) {
	static const char *const open[SLOTS][2] = {
		[SLOT_BN6] = { "CYBEAST", "GREGAR" }, [SLOT_BN5] = { "DOUBLE TEAM/", "TWIN LEADERS" }, [SLOT_BN4] = { "RED SUN OR", "BLUE MOON" },
	};
	if (line == 2) return slot == SLOT_BN5 ? ".nds" : ".gba";
	const Edition *e = edition_in(slot);
	return e ? e->check[line ? 1 : 0] : open[clamp_slot(slot)][line ? 1 : 0];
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

void note_slot_empty(int slot, unsigned kind, bool gba, char *out, size_t n) {
	const char *tag = slots[clamp_slot(slot)].needed;
	if (gba)
		snprintf(out, n, kind ? "Add %s to play. Your GBA version only adds music." :
			"Put %s in Downloads. Your GBA version only adds music.", tag);
	else if (kind & PICK_FILES)
		snprintf(out, n, "Add %s to play. Choose a folder or select ROMs.", tag);
	else if (kind & PICK_FILE)
		snprintf(out, n, "Add %s to play. Drop files or a folder here (.gba, .nds or .zip).", tag);
	else
		snprintf(out, n, "Put %s in Downloads (.gba, .nds or .zip). Scanning automatically.", tag);
}

void note_slot_ready(int slot, char *out, size_t n) {
	int s = clamp_slot(slot);
	const Edition *e = edition_in(s);
	snprintf(out, n, "%s verified. %s", e ? e->tag : slots[s].named, slots[s].adds);
}

void note_play(bool from_title, char *out, size_t n) {
	snprintf(out, n, "%s", from_title ? "Return to the title." : "All ROMs ready. Play with BN6, BN5 and BN4.");
}

void note_alt(unsigned kind, char *out, size_t n) {
	if (kind & PICK_FILES) snprintf(out, n, "Select .gba, .nds or .zip files, including files in Downloads.");
	else if (kind & PICK_FOLDER) snprintf(out, n, "Check this folder and one level inside it. Only matching ROMs are copied.");
	else snprintf(out, n, "Check Downloads, your ROM library and the game's ROM folder again.");
}

void note_gba_put(const char *folder, char *out, size_t n) {
	snprintf(out, n, "Prefer BN5's GBA music? Put Team Colonel or ProtoMan in %s.", folder);
}

void note_added(unsigned added, unsigned already, unsigned in, char *out, size_t n) {
	char games[64];
	list_of(added ? added : already, games, sizeof games);
	unsigned need = ROMS_REQUIRED & ~in;
	for (int s = 0; s < SLOTS; ++s) {
		if (!(need & (1u << s))) continue;
		snprintf(out, n, "%s %s. Add %s to play.", games, added ? "ready" : "already here", slots[s].needed);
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

int refuse_slot(const char code[4]) {
	const RomRefusal *r = rom_other(code);
	return r ? r->slot : -1;
}

const char *refuse_why(const char code[4], int slot_of_code) {
	static char s[128];
	if (slot_of_code >= 0) {
		const Edition *e = edition_of(code);
		snprintf(s, sizeof s, "Use an unmodified copy of %s", e ? e->tag : slots[clamp_slot(slot_of_code)].needed);
		return s;
	}
	const RomRefusal *other = rom_other(code);
	if (other) return other->why;
	snprintf(s, sizeof s, "not %s, %s or %s", slots[SLOT_BN6].named, slots[SLOT_BN5].named, slots[SLOT_BN4].named);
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

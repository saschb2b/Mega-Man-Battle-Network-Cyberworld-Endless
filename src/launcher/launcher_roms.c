/* launcher_roms.h. A file is told by its header's game code before it is
 * read whole (rom.c checks BN6's SHA-1, xrom_load an extra one's); a ROM
 * read once is never read again while the game holds pointers into it.
 * Cartridge 1 + i is extra ROM i (rom.h's XRomId), shown where it is
 * offered: one read for research alone is neither shown nor taken. */
#include "launcher_roms.h"

#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "bn5_gba.h"
#include "compat.h"
#include "desktop.h"
#include "game.h"
#include "launcher_text.h"
#include "options.h"
#include "platform.h"
#include "rom.h"
#include "bn5_ds.h"
#include "rom_file.h"
#include "startup.h"

#define HEAD 0xB0   /* a ROM's header as far as rom_code reads it */

_Static_assert(SLOTS == 1 + XROM_COUNT && SLOT_BN5 == 1 + XROM_BN5_DS_US && SLOT_BN4 == 1 + XROM_BN4_RED_SUN_US,
	"a cartridge an extra ROM, in XRomId's order");

bool roms_have(int slot) { return slot == SLOT_BN6 ? R.data != NULL : slot > 0 && xrom_loaded(slot - 1); }

static const char *base_name(const char *path) {
	const char *a = strrchr(path, '/'), *b = strrchr(path, '\\');
	if (b && (!a || b > a)) a = b;
	return a ? a + 1 : path;
}

size_t roms_file_size(int slot) { return slot == SLOT_BN5 ? BN5_DS_SIZE : ROM_SIZE; }

#if defined(CW_DESKTOP) || CW_SHARE
/* Write the bytes we checked, even if a removable drive has gone away.
 * Two players' dumps are often both called game.gba. Never replace a
 * file (even a bad copy), or reuse a name without checking what is in it.
 * It takes its name once it is whole, so a look at the folder meanwhile
 * finds no half of one. */
static bool write_copy(const char *name, const char *dir, const uint8_t *data, size_t size) {
	char to[1200], part[1210];
	struct stat st;
	int i = 0;
	for (; i < 100; ++i) {
		if (i) snprintf(to, sizeof to, "%s/%d-%s", dir, i, name);
		else snprintf(to, sizeof to, "%s/%s", dir, name);
		if (stat(to, &st)) break;
	}
	if (i == 100) return false;
	snprintf(part, sizeof part, "%s.part", to);
	FILE *out = fopen(part, "wb");
	if (!out) return false;
	bool ok = fwrite(data, 1, size, out) == size && cw_fsync_file(out);
	ok = fclose(out) == 0 && ok;
	ok = ok && cw_rename(part, to);
	if (!ok) remove(part);
	return ok;
}
#endif

/* A second valid edition fills the same slot. Compare with the identity
 * on disk, never with a buffer laid out anew (rebased). */
static bool verified(const uint8_t *data, size_t size, int slot) {
	const char *code = rom_code(data), *sha1 = NULL;
	if (slot != SLOT_BN6) sha1 = xrom_of_code(code) == slot - 1 ? xrom_edition(code)->sha1 : NULL;
	else if (rom_edition(code)) sha1 = rom_edition(code)->sha1;
	char hex[41];
	if (!sha1) return false;
	sha1_hex(data, size, hex);
	return !strcmp(hex, sha1);
}

#if defined(CW_DESKTOP) || CW_SHARE
/* `file`, a verified cartridge's */
static bool write_edition(int slot, const char *dir, const uint8_t *file) {
	const char *name = slot == SLOT_BN6 ? "bn6g.gba" : xrom_edition(rom_code(file))->file;
	return write_copy(name, dir, file, roms_file_size(slot));
}
#endif

#if CW_SHARE
ShareKept roms_keep_sent(int slot, const uint8_t *data, size_t n, const char *dir) {
	if (n != roms_file_size(slot) || !verified(data, n, slot)) return SHARE_WRONG;
	cw_mkdir(dir);
	return write_edition(slot, dir, data) ? SHARE_KEPT : SHARE_UNWRITTEN;
}
#else
ShareKept roms_keep_sent(int slot, const uint8_t *data, size_t n, const char *dir) {
	(void)slot;
	(void)data;
	(void)n;
	(void)dir;
	return SHARE_UNWRITTEN;
}
#endif

#ifdef CW_DESKTOP
/* Its buffer no longer holds the file's own bytes: the DS cartridge's, Blue
 * Moon's and a Japanese one's are laid out for the readers (docs/rom/). */
static bool rebased(int slot) {
	if (slot == SLOT_BN6) return R.layout->jp != NULL;
	return slot == SLOT_BN5 || XR[slot - 1].layout->jp || xrom_blue_moon();
}

static bool keep_copy(int slot, const char *dir) {
	if (!rebased(slot)) return write_edition(slot, dir, slot == SLOT_BN6 ? R.data : XR[slot - 1].data);
	size_t size = roms_file_size(slot);
	uint8_t *raw = malloc(size);
	bool ok = raw && rom_file_read(slot == SLOT_BN6 ? R.path : XR[slot - 1].path, raw, size) &&
		verified(raw, size, slot) && write_edition(slot, dir, raw);
	free(raw);
	return ok;
}
#endif

static bool same_rom(const char *path, int slot, size_t size) {
	uint8_t *data = malloc(size);
	bool same = data && rom_file_read(path, data, size) && verified(data, size, slot);
	free(data);
	return same;
}

/* Explicit picks get an answer even for an unrelated file. In a library
 * only report a close match for a slot that is still empty. */
static void refused(RomScan *scan, int slot, const char *file, const char *why, bool picked) {
	if (picked) {
		if (!scan->rejected++) note_refused(file, why, scan->problem, sizeof scan->problem);
	} else if (slot >= 0 && !scan->near_miss[slot][0]) note_refused(file, why, scan->near_miss[slot], sizeof scan->near_miss[slot]);
}

static int read_one(const char *path, RomScan *scan, bool picked) {
	const char *file = base_name(path);
	uint8_t head[HEAD];
	size_t n = strlen(file);
	bool packed = (n > 3 && !strcasecmp(file + n - 3, ".7z")) || (n > 4 && !strcasecmp(file + n - 4, ".rar"));
	long size = packed ? 0 : rom_file_head(path, head, sizeof head);
	if (size < HEAD) {
		LauncherWord why = packed ? W_UNPACK : size == ROM_FILE_NONE ? W_NO_MEMBER :
			rom_file_zipped(file) ? W_BAD_ZIP : size == ROM_FILE_BAD ? W_UNREADABLE : W_NOT_ROM;
		refused(scan, -1, file, launcher_word(why), picked);
		return -1;
	}
	const char *code = rom_code(head);
	int x = xrom_of_code(code);
	int slot = rom_edition(code) ? SLOT_BN6 : x >= 0 ? 1 + x : -1;
	if (slot < 0) {
		/* (taken or refused once the whole drop is in: gba_in) */
		if (picked && rom_bn5_gba(head, size)) { snprintf(scan->gba, sizeof scan->gba, "%s", path); return -1; }
		int other = refuse_slot(code);
		if (picked || other >= 0) refused(scan, other == SLOT_BN5 ? NEAR_GBA : other, file, refuse_why(code, -1), picked);
		return -1;
	}
	bool have = roms_have(slot);
	if (have && !picked) return slot;
	char msg[512];
	bool ok = (size_t)size == roms_file_size(slot) && (have ? same_rom(path, slot, (size_t)size) :
		slot == SLOT_BN6 ? rom_load_file(path, msg, sizeof msg) : xrom_load(path));
	if (!ok) {
		refused(scan, slot, file, refuse_why(code, slot), picked);
		return -1;
	}
	if (have) scan->already |= 1u << slot;
	return slot;
}

/* A folder deliberately picked or dropped includes its immediate children.
 * Never follow a tree on a background search or on a single file pick. */
static bool scan_folder(const char *dir, RomScan *scan, bool children) {
	DIR *d = opendir(dir);
	if (!d) return false;
	struct dirent *e;
	while (roms_missing() && (e = readdir(d))) {
		if (e->d_name[0] == '.') continue;
		bool candidate = rom_file_ours(e->d_name);
		if (!candidate && !children) continue;
		char path[1024];
		if (snprintf(path, sizeof path, "%s/%s", dir, e->d_name) >= (int)sizeof path) continue;
		struct stat st;
		if (stat(path, &st)) continue;
		if (candidate && S_ISREG(st.st_mode)) read_one(path, scan, false);
		else if (children && S_ISDIR(st.st_mode)) scan_folder(path, scan, false);
	}
	closedir(d);
	return true;
}

void roms_take(const char *path, RomScan *scan) {
	struct stat st;
	if (!stat(path, &st) && S_ISDIR(st.st_mode)) {
		if (!scan_folder(path, scan, true)) refused(scan, -1, base_name(path), launcher_word(W_UNREADABLE), true);
		return;
	}
	int slot = read_one(path, scan, true);
	if (slot < 0 || !roms_missing()) return;
	/* rom_load_file has already looked beside a newly loaded Gregar. */
	if (slot == SLOT_BN6 && !(scan->before & (1u << SLOT_BN6))) return;
	char dir[1024];
	size_t len = (size_t)(base_name(path) - path);
	if (len > 1 && path[len - 2] != ':') --len;
	snprintf(dir, sizeof dir, "%.*s", (int)len, path);
	if (!len) snprintf(dir, sizeof dir, ".");
	if (!strcmp(dir, scan->beside)) return;
	snprintf(scan->beside, sizeof scan->beside, "%s", dir);
	scan_folder(dir, scan, false);
}

#ifdef CW_DESKTOP
static bool visit(const char *dir, void *ctx) {
	scan_folder(dir, ctx, false);
	return !roms_missing();
}
#endif

void roms_reload(const char *rom_dir, bool defaults, RomScan *scan) {
	if (rom_dir) scan_folder(rom_dir, scan, false);
	scan->local = roms_loaded();
#ifdef CW_DESKTOP
	if (!defaults || !roms_missing()) return;
	char dirs[4][600];
	int n = desktop_rom_dirs(dirs);
	for (int i = 1; i < n; ++i)
		if (visit(dirs[i], scan)) return;
	desktop_rom_folders(visit, scan);
#else
	(void)defaults;
#ifdef CW_IOS
	scan_folder(g_data_dir, scan, false);
#endif
#endif
}

/* ---- BN5's GBA version, for its music alone (bn5_gba.h) ---- */

/* its copy, as Android's and iOS's looks and the browser's page name it too */
#define GBA_COPY "bn5c.gba"

bool roms_picked_gba(RomScan *scan) {
	if (bn5_gba_there()) return false;
	bn5_gba_look();
	if (!bn5_gba_there()) return false;
	scan->music = options_bn5_keep(true);
	if (!scan->music) refused(scan, SLOT_BN5, GBA_COPY, launcher_word(W_GBA_SILENT), true);
	return true;
}

#ifdef CW_DESKTOP
static bool keep_gba(const char *path, const char *dir) {
	if (bn5_gba_in(dir)) return true;
	uint8_t *raw = malloc(ROM_SIZE);
	bool ok = raw && rom_file_read(path, raw, ROM_SIZE) && write_copy(GBA_COPY, dir, raw, ROM_SIZE);
	free(raw);
	return ok;
}
#endif

/* The one handed over: BN5's songs play from it, and a copy is kept beside
 * the others'. Without the DS ROM it is told as it always was, a game that
 * fills no slot */
static void gba_in(RomScan *scan, const char *rom_dir) {
	uint8_t head[HEAD];
	const char *file = base_name(scan->gba);
	if (!scan->gba[0]) return;
	if (!roms_have(SLOT_BN5)) {
		if (rom_file_head(scan->gba, head, sizeof head) >= HEAD) refused(scan, SLOT_BN5, file, refuse_why(rom_code(head), -1), true);
	} else if (!bn5_gba_take(scan->gba)) refused(scan, SLOT_BN5, file, launcher_word(W_GBA_SILENT), true);
	else scan->music = options_bn5_keep(true);
#ifdef CW_DESKTOP
	if (scan->music && !keep_gba(scan->gba, rom_dir) && !scan->problem[0])
		snprintf(scan->problem, sizeof scan->problem, "%s", launcher_word(W_GBA_LOST));
#else
	(void)rom_dir;
#endif
}

/* The set changed only after every file in the drop has had its turn.
 * One bad pick cannot hide the good ones, or vice versa. */
int roms_result(RomScan *scan, const char *rom_dir, char *out, size_t n) {
	unsigned in = roms_loaded(), added = in & ~scan->before, lost = 0;
#ifdef CW_DESKTOP
	for (int i = 0; i < SLOTS; ++i)
		if ((added & ~scan->local) & (1u << i))
			if (!keep_copy(i, rom_dir)) lost |= 1u << i;
#endif
	gba_in(scan, rom_dir);
	const char *why = scan->problem;
	for (int s = 0; !*why && s < SLOTS; ++s)
		if (!roms_have(s) && scan->near_miss[s][0]) why = scan->near_miss[s];
	/* (BN5's GBA version beside a ROM that came in is no fault of that one's) */
	if (!*why && !added && !scan->already && !roms_have(SLOT_BN5)) why = scan->near_miss[NEAR_GBA];
	scan->copy_failed = lost != 0;
	char games[600] = "";
	if (lost) note_not_kept(lost, games, sizeof games);
	else if (*why) note_problem(why, scan->rejected, added, games, sizeof games);
	else if (added || scan->already) note_added(added, scan->already, in, games, sizeof games);
	if (scan->music && games[0]) snprintf(out, n, "%s %s", launcher_word(W_GBA_TOO), games);
	else snprintf(out, n, "%s", scan->music ? launcher_word(W_GBA_ON) : games);
	return lost || *why ? NOTE_BAD : added || scan->music ? NOTE_GOOD : NOTE_INFO;
}

/* ---- first visit ---- */

static void record_path(char *out, size_t n) { snprintf(out, n, "%s/launcher.ini", g_data_dir); }

bool roms_visited(void) {
	char path[600];
	record_path(path, sizeof path);
	struct stat st;
	return stat(path, &st) == 0;
}

void roms_record_write(void) {
	if (roms_visited()) return;
	char path[600];
	record_path(path, sizeof path);
	FILE *f = fopen(path, "w");
	if (!f) return;
	fputs("# Delete this file to see the ROMs screen at the next start.\n", f);
	fclose(f);
	platform_persist();
}

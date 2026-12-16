/* launcher_roms.h. A file is told by its header's game code before it is
 * read whole (rom.c checks BN6's SHA-1, xrom_load an extra one's); a ROM
 * read once is never read again while the game holds pointers into it.
 * Cartridge 1 + i is extra ROM i (rom.h's XRomId), shown where it is
 * offered: one read for research alone is neither shown nor taken. */
#include "launcher_roms.h"

#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#ifdef CW_DESKTOP
#include <fcntl.h>
#include <unistd.h>
#endif

#include "desktop.h"
#include "game.h"
#include "launcher_text.h"
#include "platform.h"
#include "rom.h"
#include "bn5_ds.h"
#include "rom_file.h"
#include "startup.h"

#define HEAD 0xB0         /* a GBA ROM's header, its game code at 0xAC */
#define BN6_CODE "BR5E"   /* (rom.c's layout's) */

_Static_assert(SLOTS == 1 + XROM_COUNT && SLOT_BN5 == 1 + XROM_BN5_COLONEL_US && SLOT_BN4 == 1 + XROM_BN4_RED_SUN_US,
	"a cartridge an extra ROM, in XRomId's order");

bool roms_have(int slot) { return slot == SLOT_BN6 ? R.data != NULL : slot > 0 && slot < SLOTS && XR[slot - 1].data != NULL; }

bool roms_shown(int slot) { return slot == SLOT_BN6 || (slot > 0 && slot < SLOTS && xrom_offered(slot - 1)); }

unsigned roms_shown_set(bool read) {
	unsigned bits = 0;
	for (int s = 0; s < SLOTS; ++s)
		if (roms_shown(s) && (!read || roms_have(s))) bits |= 1u << s;
	return bits;
}

static const char *base_name(const char *path) {
	const char *a = strrchr(path, '/'), *b = strrchr(path, '\\');
	if (b && (!a || b > a)) a = b;
	return a ? a + 1 : path;
}

static const uint8_t *bytes(int slot) { return slot == SLOT_BN6 ? R.data : XR[slot - 1].data; }

#ifdef CW_DESKTOP
/* Write the bytes we checked, even if a removable drive has gone away.
 * Two players' dumps are often both called game.gba. Never replace a
 * file (even a bad copy), or reuse a name without checking what is in it. */
static bool write_copy(int slot, const char *dir, const uint8_t *data, size_t size) {
	const char *name = slot == SLOT_BN6 ? "bn6g.gba" : XR[slot - 1].layout->file;
	char to[1200];
	for (int i = 0; i < 100; ++i) {
		if (i) snprintf(to, sizeof to, "%s/%d-%s", dir, i, name);
		else snprintf(to, sizeof to, "%s/%s", dir, name);
		int flags = O_CREAT | O_EXCL | O_WRONLY;
#ifdef _WIN32
		flags |= O_BINARY;
#endif
		int fd = open(to, flags, 0600);
		if (fd < 0) {
			if (errno == EEXIST) continue;
			return false;
		}
		FILE *out = fdopen(fd, "wb");
		if (!out) { close(fd); remove(to); return false; }
		bool ok = fwrite(data, 1, size, out) == size;
		ok = fclose(out) == 0 && ok;
		if (!ok) remove(to);
		return ok;
	}
	return false;
}
#endif

/* A second valid edition fills the same slot. Compare with the identity
 * on disk, never with the rebased contents of Blue Moon's buffer. */
static bool verified_extra(const uint8_t *data, size_t size, int slot) {
	const char *code = (const char *)data + (size == BN5_DS_SIZE ? BN5_DS_CODE : 0xAC);
	if (xrom_of_code(code) != slot - 1) return false;
	char hex[41];
	sha1_hex(data, size, hex);
	return !strcmp(hex, xrom_edition(code)->sha1);
}

#ifdef CW_DESKTOP
static bool keep_copy(int slot, const char *dir) {
	bool ds = slot == SLOT_BN5 && xrom_double_team();
	if (!ds && (slot != SLOT_BN4 || !xrom_blue_moon())) return write_copy(slot, dir, bytes(slot), ROM_SIZE);
	const XRom *x = &XR[slot - 1];
	size_t size = ds ? BN5_DS_SIZE : ROM_SIZE;
	uint8_t *raw = malloc(size);
	bool ok = raw && rom_file_read(x->path, raw, size) && !memcmp(raw + (ds ? BN5_DS_CODE : 0xAC), x->layout->code, 4) &&
		verified_extra(raw, size, slot) && write_copy(slot, dir, raw, size);
	free(raw);
	return ok;
}
#endif

static bool same_rom(const char *path, int slot, size_t size) {
	uint8_t *data = malloc(size);
	bool same = data && rom_file_read(path, data, size) &&
		(slot == SLOT_BN6 ? !memcmp(data, bytes(slot), ROM_SIZE) : verified_extra(data, size, slot));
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
	const char *code = (const char *)head + (size == BN5_DS_SIZE ? BN5_DS_CODE : 0xAC);
	int x = xrom_of_code(code);
	int slot = !memcmp(code, BN6_CODE, 4) ? SLOT_BN6 : xrom_offered(x) ? 1 + x : -1;
	if (slot < 0) {
		unsigned shown = roms_shown_set(false);
		int other = refuse_slot(code, shown);
		if (picked || other >= 0) refused(scan, other, file, refuse_why(code, -1, false, shown), picked);
		return -1;
	}
	bool have = roms_have(slot);
	if (have && !picked) return slot;
	char msg[512];
	bool ok = (size == ROM_SIZE || (size == BN5_DS_SIZE && slot == SLOT_BN5)) && (have ? same_rom(path, slot, (size_t)size) :
		slot == SLOT_BN6 ? rom_load_file(path, msg, sizeof msg) : xrom_load(path));
	if (!ok) {
		refused(scan, slot, file, refuse_why(code, slot, true, roms_shown_set(false)), picked);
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
	while ((!R.data || xrom_missing()) && (e = readdir(d))) {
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
	if (slot < 0 || (R.data && !xrom_missing())) return;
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
	return R.data && !xrom_missing();
}
#endif

void roms_reload(const char *rom_dir, bool defaults, RomScan *scan) {
	if (rom_dir) scan_folder(rom_dir, scan, false);
	scan->local = roms_shown_set(true);
#ifdef CW_DESKTOP
	if (!defaults || (R.data && !xrom_missing())) return;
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

/* The set changed only after every file in the drop has had its turn.
 * One bad pick cannot hide the good ones, or vice versa. */
int roms_result(RomScan *scan, const char *rom_dir, char *out, size_t n) {
	unsigned in = roms_shown_set(true), added = in & ~scan->before, lost = 0;
#ifdef CW_DESKTOP
	for (int i = 0; i < SLOTS; ++i)
		if ((added & ~scan->local) & (1u << i))
			if (!keep_copy(i, rom_dir)) lost |= 1u << i;
#else
	(void)rom_dir;
#endif
	const char *why = scan->problem;
	for (int s = 0; !*why && s < SLOTS; ++s)
		if (!roms_have(s) && scan->near_miss[s][0]) why = scan->near_miss[s];
	scan->copy_failed = lost != 0;
	if (lost) note_not_kept(lost, out, n);
	else if (*why) note_problem(why, scan->rejected, added, out, n);
	else if (added || scan->already) note_added(added, scan->already, in, out, n);
	else out[0] = 0;
	return lost || *why ? NOTE_BAD : added ? NOTE_GOOD : NOTE_INFO;
}

/* ---- the last start ---- */

static void record_path(char *out, size_t n) { snprintf(out, n, "%s/launcher.ini", g_data_dir); }

/* (a cartridge's key in the file: its short name, lower case: "bn5") */
static void record_key(int slot, char *out, size_t n) {
	snprintf(out, n, "%s", slot_short(slot));
	for (char *c = out; *c; ++c)
		if (*c >= 'A' && *c <= 'Z') *c = (char)(*c - 'A' + 'a');
}

RomRecord roms_record_read(void) {
	RomRecord r = { 0 };
	char path[600], line[128];
	record_path(path, sizeof path);
	FILE *f = fopen(path, "r");
	if (!f) return r;
	r.known = true;
	while (fgets(line, sizeof line, f)) {
		char key[16], val[16], want[16];
		if (line[0] == '#' || sscanf(line, " %15[a-z0-9] = %15s", key, val) != 2) continue;
		/* (a cartridge not shown now, as BN4's after a --dev showbn4 start, is not missed) */
		for (int s = 0; s < SLOTS; ++s) {
			record_key(s, want, sizeof want);
			if (!strcmp(key, want) && roms_shown(s)) r.have[s] = !strcmp(val, "yes");
		}
	}
	fclose(f);
	return r;
}

RomRecord roms_record_now(void) {
	RomRecord r = { .known = true };
	for (int s = 0; s < SLOTS; ++s) r.have[s] = roms_have(s);
	return r;
}

void roms_record_write(void) {
	char path[600];
	record_path(path, sizeof path);
	FILE *f = fopen(path, "w");
	if (!f) return;
	fprintf(f, "# Cyberworld Endless: the ROMs the last start played with. The ROMs\n"
		"# screen shows again at a start where one of them is gone; delete this\n"
		"# file to see it at the next start.\n\n");
	/* (the cartridges shown alone: one read for research is no player's) */
	for (int s = 0; s < SLOTS; ++s) {
		char key[16];
		record_key(s, key, sizeof key);
		if (roms_shown(s)) fprintf(f, "%s = %s\n", key, roms_have(s) ? "yes" : "no");
	}
	fclose(f);
	platform_persist();
}

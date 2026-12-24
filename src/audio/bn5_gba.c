/* bn5_gba.h. The GBA's songs are laid out in the room the prepared view of
 * the DS cartridge leaves after its own (docs/rom/bn5-ds.md), with rows of
 * its song table past the effects'. So everything that plays a song of
 * BN5's plays them too: the copies in the core (xsong.h) and the engine's
 * own MP2K. Of the file only the 576 KB round its song table are read. */
#include "bn5_gba.h"

#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "bn5_ds.h"
#include "bn6.h"
#include "bytes.h"
#include "emu.h"
#include "music_game.h"
#include "rom.h"
#include "rom_ds_music.h"
#include "rom_file.h"
#include "rom_undo.h"
#include "song_table.h"
#include "xsong.h"

#define BUS        0x08000000u
#define ROWS       0x1B0       /* the first of the view's rows, less 1: the DS's effects end at 0x1A2 */
#define SONGS      0x24        /* the GBA's last song */
#define NO_SONG    0x0A        /* ... the one of those numbers it has none at */
#define MUSIC      0x001F001Fu /* a song's players where it is music */
#define PART       0x90000u    /* what is read of the file, */
#define PART_FIRST 0x140000u   /* ... from here, where Team Colonel (USA) has them, */
#define PART_LEAD  0x10000u    /* ... or this far before the table where it is elsewhere */
#define FEW        16          /* the ROMs a folder of the game's own holds at most */

static struct {
	bool wanted, looked, read, on;
	char path[1024];           /* the cartridge's file, "" none */
} G;

/* ---- its song table ---- */

/* The table told by its own shape, which stands once in the cartridge:
 * rows of 8 bytes, each its song's players at +4. None, nine songs, none,
 * 26 songs, none. Every aligned word is tried as the players of a row, the
 * rows before it a bit each in `row`. */
#define SHAPE      (0x1FFull << 28 | 0x3FFFFFFull << 1)
#define SHAPE_ROWS 38
typedef struct {
	uint64_t row[2];
	uint32_t off, table;       /* where it is in the file, its table there, 0 not seen */
} Look;

static void look_on(void *ctx, const uint8_t *data, size_t n) {
	Look *l = ctx;
	for (size_t i = 0; i + 4 <= n && !l->table; i += 4, l->off += 4) {
		uint64_t *row = &l->row[l->off >> 2 & 1];
		*row = *row << 1 | (get32(data + i) == MUSIC);
		if (l->off >= 8 * SHAPE_ROWS && (*row & ((1ull << SHAPE_ROWS) - 1)) == SHAPE) l->table = l->off - 4 - 8 * (SHAPE_ROWS - 1);
	}
}

/* ---- its songs into the view ---- */

typedef struct {
	uint8_t *out;
	uint32_t from, off;
} Part;

static void part_take(void *ctx, const uint8_t *data, size_t n) {
	Part *p = ctx;
	if (data && p->off >= p->from && p->off + n <= p->from + PART) memcpy(p->out + (p->off - p->from), data, n);
	p->off += (uint32_t)n;
}

/* The cartridge's bytes from `from` on, a chunk's start */
static bool part_read(const char *path, uint32_t from, uint8_t *out) {
	uint8_t wanted[ROM_SIZE / ROM_FILE_CHUNK] = { 0 };
	Part p = { out, from, 0 };
	if (from > ROM_SIZE - PART) return false;
	memset(wanted + from / ROM_FILE_CHUNK, 1, PART / ROM_FILE_CHUNK);
	return rom_file_chunks(path, ROM_SIZE, wanted, part_take, &p);
}

/* The songs of the part read, their table at `table`, laid out in the
 * view and named by its rows */
static bool songs_lay(const uint8_t *part, uint32_t from, uint32_t table) {
	uint8_t *view = XR[XROM_BN5_DS_US].data;
	uint32_t end = rom_ds_music_end(), headers[SONGS];
	uint16_t songs[SONGS];
	int n = 0;
	for (int i = 1; i <= SONGS; ++i)
		if (i != NO_SONG) songs[n++] = (uint16_t)i;
	const XsongPart gba = { .data = part, .at = BUS + from, .size = PART, .table = BUS + table, .id = XROM_COUNT };
	XsongRoom room = { .out = view + end, .at = BUS + end, .size = BN5_DS_SEQ_END - end };
	if (!xsong_pack_all(&gba, songs, n, &room, 1, headers)) return false;
	for (int i = 0; i < n; ++i) {
		uint8_t *row = view + BN5_DS_SONGS + 8 * (ROWS + songs[i]);
		put32(row, headers[i]);
		put32(row + 4, MUSIC);
	}
	return true;
}

static bool songs_read(const char *path) {
	uint8_t *part = xrom_loaded(XROM_BN5_DS_US) ? malloc(PART) : NULL;
	if (!part) return false;
	uint32_t from = PART_FIRST;
	Look l = { .off = from };
	bool ok = part_read(path, from, part);
	if (ok) look_on(&l, part, PART);
	if (ok && !l.table) {
		l = (Look){ 0 };
		ok = rom_file_chunks(path, ROM_SIZE, NULL, look_on, &l) && l.table >= PART_LEAD;
		from = ok ? (l.table - PART_LEAD) / ROM_FILE_CHUNK * ROM_FILE_CHUNK : 0;
		ok = ok && part_read(path, from, part);
	}
	ok = ok && songs_lay(part, from, l.table);
	free(part);
	if (!ok) fprintf(stderr, "bn5_gba: no songs to read in %s\n", path);
	return ok;
}

/* ---- its file ---- */

/* A name such a file goes by */
static bool named(const char *name) {
	static const char *const words[] = { "battle network 5", "bn5", "exe 5", "exe5", "colonel", "protoman", "proto man", "blues" };
	char low[256];
	size_t n = 0;
	for (; name[n] && n < sizeof low - 1; ++n) low[n] = (char)tolower((unsigned char)name[n]);
	low[n] = 0;
	for (size_t i = 0; i < sizeof words / sizeof *words; ++i)
		if (strstr(low, words[i])) return true;
	return false;
}

/* The one a folder holds, its path into `path`. Every ROM is looked into
 * where there are the few of the game's own. In a collection, which would
 * keep Options waiting, only those named for it */
static bool look_in(const char *dir, char *path, size_t size) {
	int roms = 0;
	bool found = false;
	for (int pass = 0; pass < 2; ++pass) {
		DIR *d = opendir(dir);
		if (!d) return false;
		for (struct dirent *e; !found && (e = readdir(d));) {
			if (!rom_file_ours(e->d_name)) continue;
			if (!pass) { ++roms; continue; }
			if (roms > FEW && !named(e->d_name)) continue;
			uint8_t head[0xB0] = { 0 };
			snprintf(path, size, "%s/%s", dir, e->d_name);
			found = rom_bn5_gba(head, rom_file_head(path, head, sizeof head));
		}
		closedir(d);
	}
	return found;
}

bool bn5_gba_in(const char *dir) {
	char path[sizeof G.path];
	return look_in(dir, path, sizeof path);
}

bool bn5_gba_there(void) {
	const char *dir;
	bool found = false;
	for (int i = 0; !G.looked && !found && (dir = rom_place(i)); ++i) found = look_in(dir, G.path, sizeof G.path);
	if (!G.looked && !found) G.path[0] = 0;
	G.looked = true;
	return G.path[0] != 0;
}

void bn5_gba_look(void) { G.looked = G.read; }

bool bn5_gba_take(const char *path) {
	bool on = G.on;
	/* (nothing plays from the room they are laid out in) */
	bn5_gba_use(false);
	bool ok = songs_read(path);
	/* (not one: the room is empty now, the one before looked for and read again) */
	G.looked = G.read = ok;
	snprintf(G.path, sizeof G.path, "%s", ok ? path : "");
	bn5_gba_use(on);
	return ok;
}

/* ---- which plays ---- */

void bn5_gba_want(bool on) { G.wanted = on; }

void bn5_gba_start(void) { bn5_gba_use(G.wanted); }

bool bn5_gba_on(void) { return G.on; }

int bn5_gba_row(int song) { return G.on && song > 0 && song <= SONGS && song != NO_SONG ? ROWS + song : song; }

static int core_row(int song) {
	int row = bn5_gba_row(song);
	return row == song ? 0 : row;
}

bool bn5_gba_use(bool on) {
	/* (a visit's end takes back what was written meanwhile, and puts back
	 * the song it was begun over: rom_undo.h) */
	if (rom_undo_on()) return on == G.on;
	G.wanted = on;
	if (on && !G.read && !(bn5_gba_there() && (G.read = songs_read(G.path)))) return false;
	if (on == G.on) return true;
	/* (a song the engine carries goes back to the game first) */
	music_carry_resume();
	uint32_t was = emu_ready() ? emu_read32(BN6_MUSIC_PLAYER) : 0;
	int slot = was ? xsong_slot_holding(was) : -1;
	G.on = on;
	xsong_bn5_rows(on ? core_row : NULL);
	uint32_t now = slot >= 0 ? emu_read32(song_entry_bus(slot)) : was;
	if (now != was) music_game_begin(now);
	audio_bn5_moved();
	return true;
}

void bn5_gba_describe(FILE *f) {
	uint32_t header = emu_read32(BN6_MUSIC_PLAYER);
	int rom = -1, slot = header ? xsong_slot_holding(header) : -1, song = slot >= 0 ? xsong_copy_of(slot, &rom) : -1;
	fprintf(f, "bn5music %s", G.on ? "gba" : "ds");
	if (rom == XROM_BN5_DS_US) fprintf(f, " %02X", (unsigned)song);
	fputc('\n', f);
}

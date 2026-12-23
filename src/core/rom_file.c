/* A ROM's file, zipped or not. The zip's central directory names the
 * members; the first that ends in .gba or .nds is the ROM (a Mac's __MACOSX/ and ._
 * files passed over), stored (method 0) or deflated (8), unpacked by
 * inflate.c straight from the file. */
#include "rom_file.h"

#include "inflate.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

static bool ends_with(const char *name, size_t n, const char *ext) {
	size_t e = strlen(ext);
	return n >= e && !strncasecmp(name + n - e, ext, e);
}

bool rom_file_zipped(const char *name) { return name && ends_with(name, strlen(name), ".zip"); }

bool rom_file_ours(const char *name) { return name && (ends_with(name, strlen(name), ".gba") || ends_with(name, strlen(name), ".nds") || rom_file_zipped(name)); }

static uint32_t le16(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8); }
static uint32_t le32(const uint8_t *p) { return le16(p) | le16(p + 2) << 16; }

/* The ROM in a zip: where its packed bytes begin, how many, its size
 * unpacked and how it is packed. */
typedef struct {
	long at;
	uint32_t packed, size, method;
} Member;

/* The end of the central directory, from the file's last 64 KB: where the
 * directory starts and how long it is. */
static bool zip_end(FILE *f, uint32_t *dir_at, uint32_t *dir_len) {
	if (fseek(f, 0, SEEK_END)) return false;
	long size = ftell(f);
	if (size < 22) return false;
	long tail = size < 65557 ? size : 65557;
	uint8_t *buf = malloc((size_t)tail);
	bool ok = buf && !fseek(f, size - tail, SEEK_SET) && fread(buf, 1, (size_t)tail, f) == (size_t)tail;
	long i = tail - 22;
	for (; ok && i >= 0; --i)
		if (le32(buf + i) == 0x06054B50u) break;
	ok = ok && i >= 0;
	if (ok) {
		/* (zip64 marks its counts 0xFFFF and offsets 0xFFFFFFFF: a ROM never needs it) */
		*dir_len = le32(buf + i + 12);
		*dir_at = le32(buf + i + 16);
		ok = le16(buf + i + 10) != 0xFFFFu && *dir_at != 0xFFFFFFFFu && *dir_len <= 1u << 20;
	}
	free(buf);
	return ok;
}

static bool is_rom_name(const char *name, size_t n) {
	if (!ends_with(name, n, ".gba") && !ends_with(name, n, ".nds")) return false;
	if (n >= 9 && !memcmp(name, "__MACOSX/", 9)) return false;
	size_t base = n;
	while (base && name[base - 1] != '/') --base;
	return n - base < 2 || memcmp(name + base, "._", 2);
}

/* The first .gba or .nds among the directory's entries: its local header's offset
 * and the entry's fields; 0 found, ROM_FILE_* not. */
static int zip_entry(const uint8_t *dir, uint32_t len, Member *m, uint32_t *local) {
	int why = ROM_FILE_NONE;
	for (uint32_t p = 0; p + 46 <= len && le32(dir + p) == 0x02014B50u;) {
		uint32_t flags = le16(dir + p + 8), name = le16(dir + p + 28);
		uint32_t next = p + 46 + name + le16(dir + p + 30) + le16(dir + p + 32);
		if (p + 46 + name > len) break;
		/* (a name that ends in .gba or .nds, NUL-free as a C string's end needs) */
		char nm[260];
		size_t n = name < sizeof nm - 1 ? name : sizeof nm - 1;
		memcpy(nm, dir + p + 46, n);
		nm[n] = 0;
		if (is_rom_name(nm, strlen(nm))) {
			m->method = le16(dir + p + 10);
			m->packed = le32(dir + p + 20);
			m->size = le32(dir + p + 24);
			*local = le32(dir + p + 42);
			if (!(flags & 1) && (m->method == 0 || m->method == 8) && m->size != 0xFFFFFFFFu && *local != 0xFFFFFFFFu) return 0;
			why = ROM_FILE_BAD;
		}
		p = next;
	}
	return why;
}

static int zip_member(FILE *f, Member *m) {
	uint32_t dir_at = 0, dir_len = 0, local = 0;
	if (!zip_end(f, &dir_at, &dir_len)) return ROM_FILE_BAD;
	uint8_t *dir = malloc(dir_len ? dir_len : 1);
	int found = dir && !fseek(f, (long)dir_at, SEEK_SET) && fread(dir, 1, dir_len, f) == dir_len
		? zip_entry(dir, dir_len, m, &local) : ROM_FILE_BAD;
	free(dir);
	if (found) return found;
	uint8_t head[30];
	if (fseek(f, (long)local, SEEK_SET) || fread(head, 1, sizeof head, f) != sizeof head || le32(head) != 0x04034B50u)
		return ROM_FILE_BAD;
	m->at = (long)local + 30 + (long)le16(head + 26) + (long)le16(head + 28);
	return fseek(f, m->at, SEEK_SET) ? ROM_FILE_BAD : 0;
}

typedef struct {
	FILE *f;
	uint32_t left;
} Packed;

static size_t packed_read(void *ctx, uint8_t *buf, size_t n) {
	Packed *p = ctx;
	if (n > p->left) n = p->left;
	size_t got = fread(buf, 1, n, p->f);
	p->left -= (uint32_t)got;
	return got;
}

/* The member's first n bytes into out, the file at its packed bytes. */
static bool member_read(FILE *f, const Member *m, uint8_t *out, size_t n) {
	if (n > m->size) return false;
	if (m->method == 0) return n <= m->packed && fread(out, 1, n, f) == n;
	Packed p = { f, m->packed };
	size_t got = 0;
	return inflate_stream(packed_read, &p, out, n, &got) && got == n;
}

long rom_file_head(const char *path, uint8_t *head, size_t n) {
	FILE *f = fopen(path, "rb");
	if (!f) return ROM_FILE_BAD;
	long size = ROM_FILE_BAD;
	if (rom_file_zipped(path)) {
		Member m;
		size = zip_member(f, &m);
		if (!size) {
			size = (long)m.size;
			if (!member_read(f, &m, head, n < m.size ? n : m.size)) size = ROM_FILE_BAD;
		}
	} else if (!fseek(f, 0, SEEK_END) && (size = ftell(f)) >= 0) {
		size_t want = n < (size_t)size ? n : (size_t)size;
		if (fseek(f, 0, SEEK_SET) || fread(head, 1, want, f) != want) size = ROM_FILE_BAD;
	}
	fclose(f);
	return size;
}

bool rom_file_read(const char *path, uint8_t *out, size_t n) {
	FILE *f = fopen(path, "rb");
	if (!f) return false;
	bool ok;
	if (rom_file_zipped(path)) {
		Member m;
		ok = !zip_member(f, &m) && member_read(f, &m, out, n);
	} else ok = fread(out, 1, n, f) == n;
	fclose(f);
	return ok;
}

/* (a deflated member is unpacked whole, its receiver given what it wants) */
typedef struct {
	const uint8_t *wanted;
	RomChunk receive;
	void *ctx;
} Chosen;

static void chosen(void *ctx, const uint8_t *data, size_t n) {
	Chosen *c = ctx;
	c->receive(c->ctx, !c->wanted || *c->wanted++ ? data : NULL, n);
}

bool rom_file_chunks(const char *path, size_t n, const uint8_t *wanted, RomChunk receive, void *ctx) {
	_Static_assert(ROM_FILE_CHUNK == INFLATE_WINDOW, "a chunk is the unpacker's window");
	FILE *f = fopen(path, "rb");
	if (!f) return false;
	Member m = { 0 };
	bool zip = rom_file_zipped(path);
	bool ok = !zip || (!zip_member(f, &m) && m.size == n && (m.method || m.packed >= n));
	uint8_t *buf = ok ? malloc(INFLATE_WINDOW) : NULL;
	if (!buf) ok = false;
	if (ok && m.method) {
		Packed p = { f, m.packed };
		Chosen c = { wanted, receive, ctx };
		ok = inflate_chunks(packed_read, &p, buf, n, chosen, &c);
	} else while (ok && n) {
		size_t len = n < INFLATE_WINDOW ? n : INFLATE_WINDOW;
		bool reads = !wanted || *wanted++;
		ok = reads ? fread(buf, 1, len, f) == len : !fseek(f, (long)len, SEEK_CUR);
		if (ok) receive(ctx, reads ? buf : NULL, len);
		n -= len;
	}
	free(buf);
	fclose(f);
	return ok;
}

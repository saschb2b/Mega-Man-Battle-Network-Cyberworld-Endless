/* Double Team DS assets and Thumb overlays in the address space the
 * existing BN5 installers check. docs/rom/bn5-ds.md */
#include "rom_ds.h"
#include "rom_ds_music.h"

#include <stdlib.h>
#include <string.h>

#include "bn5.h"
#include "bn6_chips.h"
#include "bn5_ds.h"
#include "bytes.h"
#include "rom.h"
#include "thumb_reloc.h"

#include "rom_ds_spans.inc"
#include "rom_ds_links.inc"
#include "rom_ds_fields.inc"

#define ROWS(a) (sizeof (a) / sizeof (a)[0])
#define EACH(table) for (size_t i = 0; i < ROWS(table); ++i) for (const uint32_t *r = table[i]; r; r = NULL)
#define HALF(value) put16(d + r[0], (uint16_t)(value))

/* ARM9 calls through a register with BLX and calls a division routine.
 * The ARM7 core sets LR explicitly, branches with BX and uses BIOS Div.
 * A leaf can return through LR without saving it. */
static void calls(uint8_t *d) {
	EACH(ds_bx) {
		HALF(0x46fe);
		put16(d + r[0] + 2, (uint16_t)(0x4700 + 8 * r[1]));
	}
	EACH(ds_div) HALF(0xdf06);
	EACH(ds_return) HALF(0x46f7);
	EACH(ds_push) HALF(0xb500);
	EACH(ds_save) HALF(0xb500 | r[1]);
	EACH(ds_restore) HALF(0xbd00 | r[1]);
	EACH(ds_kit) HALF(0x4650 + r[1]);
	EACH(ds_tool) {
		HALF(0x4650 + r[1]);   /* r10 is the toolkit */
		put16(d + r[0] + 2, (uint16_t)(0x6980 + 9 * r[1]));
	}
}

static void operands(uint8_t *d) {
	EACH(ds_ldr) HALF((get16(d + r[0]) & 0xff00u) | ((r[1] - ((r[0] + 4) & ~3u)) >> 2));
	EACH(ds_jump) {
		uint32_t h = get16(d + r[0]), mask = h >> 11 == 28 ? 2047 : 255;
		HALF((h & ~mask) | (((r[1] - r[0] - 4) >> 1) & mask));
	}
	EACH(ds_branch) {
		uint32_t delta = (r[1] - r[0] - 4) >> 1;
		HALF(r[2] == 14 ? 0xe000 | (delta & 2047) : 0xd000 | (r[2] << 8) | (delta & 255));
	}
	EACH(ds_imm) HALF((get16(d + r[0]) & 0xff00u) | r[1]);
	EACH(ds_song) {
		HALF(0x2000 + (r[1] << 8) + r[2] - 255);
		put16(d + r[0] + 2, (uint16_t)(0x30ff + (r[1] << 8)));
	}
	EACH(ds_load) HALF(0x4800 | (r[1] << 8) | ((r[2] - ((r[0] + 4) & ~3u)) >> 2));
	EACH(ds_field) HALF((r[1] << 11) | r[2] | (r[3] << 3) | (r[4] << 6));
	EACH(ds_byte) HALF(0x5c00 | r[1] | (r[2] << 3) | (r[3] << 6));
	EACH(ds_index) HALF(0x5800 | r[1] | (r[2] << 3) | (r[3] << 6));
	EACH(ds_add) HALF(0x1800 | r[1] | (r[2] << 3) | (r[3] << 6));
	EACH(ds_mov) HALF(0x2000 | (r[1] << 8) | r[2]);
	EACH(ds_sub) HALF(0x3800 | (r[1] << 8) | r[2]);
	EACH(ds_test) HALF(0x4200 | (r[1] * 9));
	EACH(ds_compare) HALF(0x2800 | r[1]);
}

/* The DS stores a card number in place of its two GBA picture pointers.
 * The art is read from the DS banks by the spans above. */
static void records(uint8_t *d, const uint8_t *chips) {
	for (int i = 0; i < BN5_CHIPS; ++i) {
		const uint8_t *from = chips + i * BN5_DS_CHIP_SIZE;
		uint8_t *to = d + BN5_CHIP_RECORDS + i * BN5_DS_VIEW_CHIP_SIZE;
		memcpy(to, from, 32);
		to[23] = from[15];
		to[15] = 0;
		to[30] = 1;
	}
	EACH(ds_chip) d[r[0]] = (uint8_t)r[1];
	EACH(ds_pointer) put32(d + r[0], r[1]);
	/* Records 315-317 share a different picture in the DS bank. */
	for (int id = 315; id <= 317; ++id)
		put32(d + BN5_CHIP_RECORDS + id * BN5_DS_VIEW_CHIP_SIZE + BN6_CHIP_IMAGE_PTR, 0x08000000u + BN5_DS_VIEW_PICTURE);
	EACH(ds_size) put32(d + r[0], r[1]);
	EACH(ds_count) HALF(r[1]);
	EACH(ds_damage) HALF(r[1]);
	EACH(ds_condition) d[r[0]] = (uint8_t)r[1];
	EACH(ds_record) d[r[0]] = (uint8_t)r[1];
	EACH(ds_end) put32(d + r[0], UINT32_MAX);
	EACH(ds_end2) put32(d + r[0], UINT32_MAX - 253);
	EACH(ds_entityEnd) put32(d + r[0], 0xf0);
	EACH(ds_step) HALF(0xec04);
	EACH(ds_params) HALF(r[1] | r[2] << 8);
	EACH(ds_offset) HALF(r[1]);
	EACH(ds_length) HALF(r[1]);
	EACH(ds_frame) put32(d + r[0], r[1]);
	EACH(ds_sprite) put32(d + r[0], r[1] | 1u << 16 | r[2] << 24);
	EACH(ds_timing) put32(d + r[0], r[1] | r[2] << 16);
	EACH(ds_anim) put32(d + r[0], r[1] | r[2] << 8 | r[3] << 16 | r[4] << 24);
}

/* Keep only the two source ranges that need a decoder. Spans are
 * sorted on source. No data-dependent reads until the digest matches. */
struct DsSource {
	size_t first;
	uint8_t chips[BN5_CHIPS * BN5_DS_CHIP_SIZE];
	uint8_t sound[BN5_DS_SOUND_BYTES];
};

DsSource *rom_ds_source(void) { return calloc(1, sizeof(DsSource)); }

static void part(uint8_t *dst, uint32_t start, uint32_t len, const uint8_t *data, uint32_t off, uint32_t end) {
	uint32_t lo = start > off ? start : off;
	uint32_t hi = start + len < end ? start + len : end;
	if (lo < hi) memcpy(dst + (lo - start), data + (lo - off), hi - lo);
}

void rom_ds_feed(DsSource *src, uint8_t *view, const uint8_t *data, uint32_t off, uint32_t size) {
	uint32_t end = off + size;
	part(view + BN5_DS_VIEW_PICTURE, BN5_DS_CARD_PIX + 157 * 0x540, 0x540, data, off, end);
	part(src->chips, BN5_DS_CHIPS, sizeof src->chips, data, off, end);
	part(src->sound, BN5_DS_SDAT, sizeof src->sound, data, off, end);
	for (size_t i = src->first; i < ROWS(ds_span) && ds_span[i][0] < end; ++i) {
		const uint32_t *r = ds_span[i];
		if (r[1] < ROM_SIZE && r[2] <= ROM_SIZE - r[1]) part(view + r[1], r[0], r[2], data, off, end);
		if (i == src->first && r[0] + r[2] <= end) ++src->first;
	}
}

/* Double Team DS stores a portrait's resting, blinking and speaking
 * sequences as three animations. Gregar's text engine selects three
 * sub-animations of ONE frame, sharing one set of tiles. Build it from
 * the verified file while the DS view is still private. See docs/rom/bn5-ds.md. */
enum { FACE_TILES = 64, FACE_FRAMES = 32, FACE_PARTS = 10, FACE_SEQS = 3 };
typedef struct {
	uint8_t tiles[FACE_TILES * 32], size[FACE_TILES];
	uint8_t list[FACE_FRAMES][(FACE_PARTS + 1) * 5], length[FACE_FRAMES];
	uint8_t seq[3 * (FACE_FRAMES + FACE_SEQS)];
	unsigned nt, nf, ns;
} DsFace;

/* Each object references a contiguous group of tiles. Reuse an identical
 * group across frames (most of the head remains still). */
static int face_tile(DsFace *f, const uint8_t *tiles, unsigned n, const uint8_t *obj) {
	static const uint8_t counts[3][4] = { { 1, 4, 16, 64 }, { 2, 4, 8, 32 }, { 2, 4, 8, 32 } };
	unsigned shape = obj[4] & 3;
	if (shape == 3) return -1;
	unsigned count = counts[shape][obj[3] & 3];
	if (obj[0] + count > n) return -1;
	const uint8_t *p = tiles + 32 * obj[0];
	for (unsigned i = 0; i < f->nt; i += f->size[i])
		if (f->size[i] == count && !memcmp(f->tiles + 32 * i, p, count * 32)) return (int)i;
	unsigned start = f->nt;
	if (start + count > FACE_TILES) return -1;
	memcpy(f->tiles + 32 * start, p, count * 32);
	f->size[start] = (uint8_t)count;
	f->nt += count;
	return (int)start;
}

static bool face_frame(DsFace *f, const uint8_t *b, uint32_t len, const uint8_t *frame) {
	uint32_t tile = get32(frame), table = get32(frame + 12);
	if (tile > len - 4 || table > len - 4 || get32(b + table) != 4 || f->nf >= FACE_FRAMES) return false;
	uint32_t bytes = get32(b + tile);
	if (bytes > len - tile - 4) return false;
	uint8_t *list = f->list[f->nf];
	for (unsigned k = 0; k <= FACE_PARTS; ++k) {
		uint32_t off = table + 4 + k * 5;
		if (off > len - 5) return false;
		const uint8_t *o = b + off;
		if (get16(o) == 0xffff) {
			memset(list + 5 * k, 0xff, 5);
			f->length[f->nf] = (uint8_t)(5 * k + 5);
			f->seq[f->ns++] = (uint8_t)f->nf++;
			f->seq[f->ns++] = frame[16];
			f->seq[f->ns++] = frame[18];
			return true;
		}
		int first = face_tile(f, b + tile + 4, bytes / 32, o);
		if (first < 0) return false;
		list[5 * k] = (uint8_t)first;
		memcpy(list + 5 * k + 1, o + 1, 4);
	}
	return false;
}

static bool face_pack(uint8_t *file, uint32_t bytes, DsFace *f) {
	if (bytes < 36 || get32(file + 4) != 4 * FACE_SEQS) return false;
	uint8_t *b = file + 4;
	uint32_t len = bytes - 4, palette = get32(b + 16), starts[FACE_SEQS];
	if (palette > len - 4 || get32(b + palette) != 32 || palette + 36 > len) return false;
	memset(f, 0, sizeof *f);
	for (int i = 0; i < FACE_SEQS; ++i) {
		starts[i] = 4 * FACE_SEQS + f->ns;
		for (uint32_t at = get32(b + 4 * i); ; at += 20) {
			if (at > len - 20 || get32(b + at + 4) != palette || !face_frame(f, b, len, b + at)) return false;
			if (b[at + 18] & 0x80) break;
		}
		memset(f->seq + f->ns, 0xff, 3);
		f->ns += 3;
	}
	uint32_t pal = 28 + f->nt * 32, seq = pal + 36, table = (seq + 4 * FACE_SEQS + f->ns + 3) & ~3u;
	uint32_t next = 4 * f->nf, end = table + next;
	for (unsigned j = 0; j < f->nf; ++j) end += f->length[j];
	if (end > len) return false;
	memmove(b + pal, b + palette, 36);
	put16(file, (uint16_t)f->nt);
	file[3] = 1;
	put32(b, 4);
	put32(b + 4, 24);
	put32(b + 8, pal);
	put32(b + 12, seq);
	put32(b + 16, table);
	put32(b + 20, 1 | (0x80u << 16));
	put32(b + 24, 32 * f->nt);
	memcpy(b + 28, f->tiles, 32 * f->nt);
	for (int i = 0; i < FACE_SEQS; ++i) put32(b + seq + 4 * i, starts[i]);
	memcpy(b + seq + 4 * FACE_SEQS, f->seq, f->ns);
	for (unsigned j = 0; j < f->nf; ++j) {
		put32(b + table + 4 * j, next);
		memcpy(b + table + next, f->list[j], f->length[j]);
		next += f->length[j];
	}
	return true;
}

static bool portraits(uint8_t *view) {
	uint32_t list = get32(view + BN5_DS_VIEW_LISTS + 8 * 4) - 0x08000000u;
	if (list > ROM_SIZE - 78 * 4) return false;
	DsFace *f = malloc(sizeof *f);
	if (!f) return false;
	bool ok = true;
	for (int face = 60; ok && face <= 77; ++face) {
		if (face == 61 || face == 63) continue;
		uint32_t pos = get32(view + list + 4 * face) - 0x08000000u;
		ok = false;
		EACH(ds_span) if (r[1] == pos && pos < ROM_SIZE && r[2] <= ROM_SIZE - pos) {
			ok = face_pack(view + pos, r[2], f);
			break;
		}
	}
	free(f);
	return ok;
}

bool rom_ds_prepare(uint8_t *view, const DsSource *src) {
	if (src->first != ROWS(ds_span)) return false;
	calls(view);
	operands(view);
	records(view, src->chips);
	EACH(ds_call) if (!thumb_bl_write(view, r[0], 0, r[1])) return false;
	put16(view + BN5_CHIP_ICON_PAL + 18, 8 * 0x421);   /* grey outline in the BN6 palette */
	return portraits(view) && rom_ds_music(view, src->sound);
}

#ifdef __PSP__
/* The prepared DS view is sparse. A gpSP page can start between two
 * page boundaries, so track space in smaller blocks. Reserve every
 * source span, even zero-filled ones, plus records and converted music. */
#define DS_BLOCK 4096u
static uint8_t reserved[ROM_SIZE / DS_BLOCK];

static void reserve_view(uint32_t start, uint32_t end) {
	for (uint32_t i = start / DS_BLOCK; i < sizeof reserved && i * DS_BLOCK < end; ++i) reserved[i] = 1;
}

static void reserve_data(void) {
	reserve_view(BN5_DS_SONGS, BN5_DS_SEQ_END);
	reserve_view(BN5_DS_SAMPLES, BN5_DS_SAMPLES_END);
	reserve_view(BN5_CHIP_RECORDS, BN5_CHIP_RECORDS + BN5_CHIPS * BN5_DS_VIEW_CHIP_SIZE);
	EACH(ds_span) reserve_view(r[1], r[1] + r[2]);
}

uint8_t *rom_ds_spare_page(void) {
	static uint32_t next;
	if (!xrom_loaded(XROM_BN5_DS_US)) return NULL;
	if (!next) reserve_data();
	uint8_t *view = XR[XROM_BN5_DS_US].data;
	uint32_t gap = 0;
	while (next < ROM_SIZE) {
		uint32_t start = next;
		next += DS_BLOCK;
		/* The view has passed its digest. Skip fixups outside the spans too. */
		uint32_t i = start;
		if (!reserved[start / DS_BLOCK]) while (i < next && !view[i]) ++i;
		gap = i == next ? gap + DS_BLOCK : 0;
		if (gap == DS_PAGE_SIZE) return view + next - DS_PAGE_SIZE;
	}
	return NULL;
}
#endif

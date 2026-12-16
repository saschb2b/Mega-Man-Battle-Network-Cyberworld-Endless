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
	EACH(ds_branch) HALF(0xe000 | (((r[1] - r[0] - 4) >> 1) & 2047));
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

bool rom_ds_prepare(uint8_t *view, const DsSource *src) {
	if (src->first != ROWS(ds_span)) return false;
	calls(view);
	operands(view);
	records(view, src->chips);
	EACH(ds_call) if (!thumb_bl_write(view, r[0], 0, r[1])) return false;
	put16(view + BN5_CHIP_ICON_PAL + 18, 8 * 0x421);   /* grey outline in the BN6 palette */
	return rom_ds_music(view, src->sound);
}

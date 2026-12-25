/* Another game's backgrounds: BN5 keeps them as BN6 does (bn6f
 * sub_8080DA0, docs/rom/), a BGAnimData record (tiles, their VRAM,
 * map, its offset, palette, its RAM, its size; BN4's with a buffer after
 * its tiles and after its map, docs/rom/bn4.md), a list of GFXAnim scripts
 * and an entry of scroll callbacks per number. Tiles and map are LZ77,
 * kept compressed; a palette is a size word,
 * then colours; a tile animation's frames are lists of tile numbers (flips
 * in bits 10-11) in a sheet of tiles, a palette animation's frames
 * colours. Callbacks are code: an entry is BN6's own whose callbacks do
 * the same. Its battle backgrounds go after BN6's 22; its net maps'
 * backdrops and animations, the same three things a map, into the map its
 * area's layers take over (Net maps, below). */
#include "xbackdrop.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "bn6_map.h"
#include "bytes.h"
#include "debug.h"
#include "emu.h"
#include "rom.h"

#define XBG_AT   FREE_BACKDROPS          /* (docs/engine/emulation/) */
#define XBG_END  FREE_BACKDROPS_END
#define XMAP_AT  FREE_MAP_BACKDROPS      /* the net maps' (docs/engine/emulation/) */
#define XMAP_END FREE_MAP_BACKDROPS_END
#define BUS      0x08000000u
#define BN6_BGS  22                      /* BN6's own, 0x00-0x15 */
#define SPECIAL_BGS 4                    /* Duo and the three tournament venues */
#define EXTRA_BGS (XAREAS_MAX + SPECIAL_BGS)
#define SCRIPTS_MAX 12
#define FRAMES_MAX  64
#define SHAPE_MAX   64
/* The staging buffer a tile animation names (bn6f off_8001AB8, the same
 * address in Gregar): BN6's backgrounds stage theirs at 0x0200DF40, buffer
 * 0, 50 tiles at most; buffer 3, 0x0200E640, holds 72. Another game's
 * numbers name other buffers there. */
#define STAGE_SMALL 0
#define STAGE_BIG   3
#define STAGE_SMALL_TILES 50
#define STAGE_BIG_TILES   72

typedef struct { uint32_t next, end; } Space;   /* a range of the free space, filled from `next` */

static struct {
	bool ready;
	Space sp;
	uint32_t tables[3];   /* the copies: BGAnimData pointers, animation lists, scroll entries */
	int n;
	struct { int rom, bg, id; } bg[EXTRA_BGS];
} X;

static const uint8_t *xr;   /* the ROM a background comes from */
static int xwords;          /* ... its records' words (XRomLayout.bg_words) */

static void from_rom(int xi) {
	xr = XR[xi].data;
	xwords = XR[xi].layout->bg_words;
}
static Space *space;        /* the range being filled: the battle backgrounds' or the net maps' */

/* `len` bytes into the free space, at a word; 0 where it is full. */
static uint32_t put(const void *src, uint32_t len) {
	if (!len || space->next + len > space->end) return 0;
	uint32_t at = space->next;
	emu_write(at, src, len);
	space->next = (at + len + 3) & ~3u;
	return at;
}

static bool xptr(uint32_t v, uint32_t len) { return v >= BUS && v - BUS <= ROM_SIZE - len; }

/* The other game's BGAnimData record at `rec` as BN6's seven words: BN4's
 * nine (tiles, their buffer, VRAM; map, its buffer, its place; palette, its
 * RAM, its size) without the two buffers, which BN6's loader decodes
 * without; false where it is not in the ROM. */
static bool record_as_bn6(uint32_t rec, uint8_t out[28]) {
	if (xwords != 9) {
		if (!xptr(rec, 28)) return false;
		memcpy(out, xr + (rec - BUS), 28);
		return true;
	}
	static const uint8_t from[7] = { 0, 2, 3, 5, 6, 7, 8 };
	if (!xptr(rec, 36)) return false;
	for (int i = 0; i < 7; ++i) put32(out + 4 * i, get32(xr + (rec - BUS) + 4u * from[i]));
	return true;
}
/* Keep the original LZ77 stream after the relocated header. Expanding
 * every block to literals would exhaust both background regions. */
static uint32_t copy_lz(uint32_t lz, const uint8_t *head, uint32_t nhead) {
	if (!xptr(lz, 4)) return 0;
	const uint8_t *src = xr + (lz - BUS);
	size_t n = lz77_span(src, ROM_SIZE - (lz - BUS));
	if (!n || nhead + n > space->end - space->next) return 0;
	uint32_t at = put(head, nhead);
	return at && put(src, (uint32_t)n) ? at : 0;
}

/* A script's frames: how many come before its end, which it returns (0
 * ends, 1 loops, 2 jumps; 3 where it cannot be read), and how many tiles
 * of its sheet a tile copy's lists reach. */
static uint32_t script_frames(uint32_t s, uint8_t cmd, uint8_t count, uint32_t *nf, uint32_t *tiles) {
	const uint8_t *h = xr + (s - BUS);
	*nf = *tiles = 0;
	for (; *nf < FRAMES_MAX && xptr(s + 12 + 8 * *nf, 8); ++*nf) {
		uint32_t v = get32(h + 12 + 8 * *nf);
		if (v <= 2) return v;
		if (cmd == 0) continue;
		if (!xptr(v, 2u * count)) return 3;
		for (int k = 0; k < count; ++k) {
			uint32_t t = (get16(xr + (v - BUS) + 2 * k) & 0x3FFu) + 1;
			if (t > *tiles) *tiles = t;
		}
	}
	return 3;
}

/* A script's frames (`len` bytes each) copied, each once (most scripts
 * repeat theirs), their pointers in `out` moved to the copies. */
static bool copy_frames(uint8_t *out, const uint8_t *h, uint32_t nf, uint32_t len) {
	static uint32_t seen[FRAMES_MAX][2];
	int nseen = 0;
	for (uint32_t i = 0; i < nf; ++i) {
		uint32_t from = get32(h + 12 + 8 * i), to = 0;
		for (int k = 0; k < nseen && !to; ++k)
			if (seen[k][0] == from) to = seen[k][1];
		if (!to) {
			to = xptr(from, len) ? put(xr + (from - BUS), len) : 0;
			if (!to) return false;
			seen[nseen][0] = from;
			seen[nseen++][1] = to;
		}
		put32(out + 12 + 8 * i, to);
	}
	return true;
}

/* An animation script (header; (parameter, delay) pairs ending 0, 1 or 2
 * and an address) copied with what its frames point at: a tile copy's
 * lists and the tiles they number, staged where BN6 has room for them, a
 * palette copy's colours, its palette RAM moved by `pal_move`; 0 for
 * another command or what cannot be read. */
/* The net maps' copies made, by what they copy: the Liberation Missions'
 * nine maps share their scripts and five backdrops, which the range has
 * room for once (each map's its own filled it by the fifth) */
static struct { uint32_t from, move, to; } made[4 * SCRIPTS_MAX];
static int nmade;
static const Space *made_in;   /* (the net maps' range) */

static uint32_t made_of(uint32_t from, uint32_t move) {
	for (int i = 0; space == made_in && i < nmade; ++i)
		if (made[i].from == from && made[i].move == move) return made[i].to;
	return 0;
}

static uint32_t made_now(uint32_t from, uint32_t move, uint32_t to) {
	if (to && space == made_in && nmade < (int)(sizeof made / sizeof *made)) made[nmade++] = (__typeof__(made[0])){ from, move, to };
	return to;
}

/* BN4's second Panel Comp battle uses a manual palette transform. The
 * first frame jumps into a shared loop elsewhere in the script table.
 * Inline that loop, whose parameters are colours, then relocate its jump
 * to its own first frame. The target is the working BG palette, one
 * bank of 16 colours. See docs/rom/bn4.md. */
static uint32_t copy_tint(uint32_t s, uint32_t pal_move) {
	const uint8_t *h = xr + (s - BUS);
	if (xwords != 9 || !xptr(s, 28) || get32(h) != 4 || get32(h + 4) != BN4_BG_WORK_PALETTE
		|| h[10] != 1 || !(get32(h + 12) & 0x80000000u) || get32(h + 20) != 2) return 0;
	uint32_t loop = get32(h + 24);
	uint8_t out[20 + 8 * FRAMES_MAX];
	memcpy(out, h, 20);
	put32(out + 4, get32(h + 4) + pal_move);
	for (uint32_t i = 0; i < FRAMES_MAX && xptr(loop + i * 8, 8); ++i) {
		const uint8_t *frame = xr + (loop - BUS) + i * 8;
		uint32_t at = 20 + i * 8;
		memcpy(out + at, frame, 8);
		if (i && get32(frame) == 2 && get32(frame + 4) == loop) {
			put32(out + at + 4, space->next + 20);
			return put(out, at + 8);
		}
		if (!(get32(frame) & 0x80000000u)) return 0;
	}
	return 0;
}

static uint32_t copy_script_new(uint32_t s, uint32_t pal_move);
static uint32_t copy_script(uint32_t s, uint32_t pal_move) {
	uint32_t was = made_of(s, pal_move);
	return was ? was : made_now(s, pal_move, copy_script_new(s, pal_move));
}

static uint32_t copy_script_new(uint32_t s, uint32_t pal_move) {
	if (!xptr(s, 12)) return 0;
	const uint8_t *h = xr + (s - BUS);
	uint8_t cmd = h[8], count = h[10];
	if (cmd == 0x0C) return copy_tint(s, pal_move);
	if ((cmd != 0 && cmd != 4 && cmd != 0x18) || (cmd != 0 && (!count || count > STAGE_BIG_TILES))) return 0;
	uint32_t nf, tiles, term = script_frames(s, cmd, count, &nf, &tiles), unit = cmd == 0x18 ? 64 : 32;
	if (!nf || term > 2) return 0;
	uint32_t len = 12 + 8 * nf + (term == 2 ? 8 : 4);
	static uint8_t out[12 + 8 * FRAMES_MAX + 8];
	memcpy(out, h, len);
	if (cmd == 0) put32(out, get32(h) + pal_move);
	else {
		uint32_t sheet = xptr(get32(h), tiles * unit) ? put(xr + (get32(h) - BUS), tiles * unit) : 0;
		if (!sheet) return 0;
		put32(out, sheet);
		out[11] = count > STAGE_SMALL_TILES ? STAGE_BIG : STAGE_SMALL;
	}
	if (!copy_frames(out, h, nf, cmd == 0 ? get32(h + 4) : 2u * count)) return 0;
	/* (a jump stays inside its script, which lands at the free space's end) */
	if (term == 2) {
		uint32_t jump = get32(h + 16 + 8 * nf);
		if (jump < s + 12 || jump >= s + 12 + 8 * nf) return 0;
		put32(out + 16 + 8 * nf, space->next + (jump - s));
	}
	return put(out, len);
}

/* Only publish a complete list. Its end marker follows the last script. */
static uint32_t copy_anims(uint32_t list, uint32_t pal_move) {
	uint8_t out[4 * (SCRIPTS_MAX + 1)];
	int n = 0;
	while (xptr(list, 4) && get32(xr + (list - BUS)) != 0xFFFFFFFFu) {
		if (n == SCRIPTS_MAX) return 0;
		uint32_t s = copy_script(get32(xr + (list - BUS)), pal_move);
		if (!s) return 0;
		put32(out + 4 * n++, s);
		list += 4;
	}
	if (!xptr(list, 4)) return 0;
	put32(out + 4 * n++, 0xFFFFFFFFu);
	return put(out, 4u * (uint32_t)n);
}

/* A background's BGAnimData record copied with its tiles, map and
 * palette, the map's offset and the palette's RAM as BN6's own records
 * (`own`) name them; 0 where it cannot be. */
static uint32_t copy_record_new(uint32_t rec, const uint8_t *own);
static uint32_t copy_record(uint32_t rec, const uint8_t *own) {
	uint32_t move = get32(own + 12) ^ get32(own + 20), was = made_of(rec, move);
	return was ? was : made_now(rec, move, copy_record_new(rec, own));
}

static uint32_t copy_record_new(uint32_t rec, const uint8_t *own) {
	uint8_t out[28];
	if (!record_as_bn6(rec, out)) return 0;
	memcpy(out + 12, own + 12, 4);
	memcpy(out + 20, own + 20, 4);
	uint32_t gfx = get32(out), map = get32(out + 8), pal = get32(out + 16), size = get32(out + 24);
	if (gfx) {
		/* (tiles: a word count and the offset of their LZ77; the map: its
		 * width and height, LZ77 at +12) */
		if (!xptr(gfx, 8) || !xptr(map, 12)) return 0;
		uint8_t head[8];
		put32(head, get32(xr + (gfx - BUS)));
		put32(head + 4, sizeof head);
		uint32_t g = copy_lz(gfx + get32(xr + (gfx - BUS) + 4), head, sizeof head), m = g ? copy_lz(map + 12, xr + (map - BUS), 12) : 0;
		if (!m) return 0;
		put32(out, g);
		put32(out + 8, m);
	}
	if (pal) {
		uint32_t p = size <= 0x200 && xptr(pal, 4 + size) ? put(xr + (pal - BUS), 4 + size) : 0;
		if (!p) return 0;
		put32(out + 16, p);
	}
	return put(out, sizeof out);
}

/* Thumb code from `addr` in `rom` to its first return, its BL targets and
 * PC-relative loads' offsets left out: what two games' copies of a routine
 * share. Its length in halfwords, 0 where it is not code in the ROM. */
static int code_shape(const uint8_t *rom, uint32_t addr, uint16_t *out) {
	if (!(addr & 1) || !xptr(addr & ~1u, 2)) return 0;
	uint32_t o = (addr & ~1u) - BUS;
	for (int n = 0; n < SHAPE_MAX && o + 2 * (uint32_t)n + 2 <= ROM_SIZE; ++n) {
		uint16_t hw = get16(rom + o + 2 * n);
		if ((hw & 0xF800) == 0x4800) hw &= 0xFF00;            /* ldr rN, [pc, #...] */
		else if ((hw & 0xF000) == 0xF000) hw &= 0xF800;       /* a BL's halves */
		out[n] = hw;
		if (hw == 0x4770 || hw == 0x46F7 || (hw & 0xFF00) == 0xBD00) return n + 1;   /* bx lr, mov pc lr, pop {..pc} */
	}
	return 0;
}

static bool same_code(const uint8_t *a_rom, uint32_t a, const uint8_t *b_rom, uint32_t b) {
	uint16_t sa[SHAPE_MAX], sb[SHAPE_MAX];
	int na = code_shape(a_rom, a, sa), nb = code_shape(b_rom, b, sb);
	return na && na == nb && !memcmp(sa, sb, (size_t)na * 2);
}

/* BN6's scroll entry whose map and BG callbacks do what the other game's
 * entry `e` does (its hblank callback is IWRAM code, BN6's own nothing for
 * every background); BN6's still one, background 2's, where none does. */
static int scroll_like(const uint8_t *e) {
	for (int i = 0; i < BN6_BGS; ++i) {
		const uint8_t *own = R.data + R.layout->battle_bg_scroll + 16 * (uint32_t)i;
		if (same_code(xr, get32(e), R.data, get32(own)) && same_code(xr, get32(e + 4), R.data, get32(own + 4)) && get32(e + 12) == get32(own + 12)) return i;
	}
	return 2;
}

/* Area backgrounds first, keeping their existing indices stable. Duo
 * and the three tournament venues have their own records independent of
 * the map. All are installed together so a saved battle keeps its index. */
static void copy_all(void) {
	static uint8_t bgs[4 * (BN6_BGS + EXTRA_BGS)], anims[4 * (BN6_BGS + EXTRA_BGS)], scroll[16 * (BN6_BGS + EXTRA_BGS)];
	memcpy(bgs, R.data + R.layout->battle_bgs, 4 * BN6_BGS);
	memcpy(anims, R.data + R.layout->battle_bg_anims, 4 * BN6_BGS);
	memcpy(scroll, R.data + R.layout->battle_bg_scroll, 16 * BN6_BGS);
	const uint8_t *own = R.data + (get32(bgs) - BUS);   /* (BN6's first record: the map offset and palette RAM its records name) */
	static const int special[SPECIAL_BGS] = { BN4_BG_DUO, BN4_BG_DEN, BN4_BG_EAGLE, BN4_BG_RED_SUN };
	for (int k = 0; k < EXTRA_BGS; ++k) {
		const NetAreaDef *a = k < XAREAS_MAX ? net_area_def(NET_AREAS + k) : NULL;
		if (k < XAREAS_MAX && (!a || a->held)) continue;
		int xi = a ? a->xrom - 1 : XROM_BN4_RED_SUN_US;
		if (!XR[xi].data) continue;
		uint32_t bg = a ? a->xbg : (uint32_t)special[k - XAREAS_MAX];
		bool have = false;
		for (int i = 0; i < X.n; ++i) have |= X.bg[i].rom == xi && X.bg[i].bg == (int)bg;
		if (have) continue;
		from_rom(xi);
		const XRomLayout *l = XR[xi].layout;
		uint32_t rec = get32(xr + l->battle_bgs + 4u * bg), list = get32(xr + l->battle_bg_anims + 4u * bg);
		uint8_t theirs[28];
		uint32_t to = copy_record(rec, own), an = to && record_as_bn6(rec, theirs) ? copy_anims(list, get32(own + 20) - get32(theirs + 20)) : 0;
		if (!an) {
			fprintf(stderr, "xbackdrop: background %u of %s not copied (FREE_BACKDROPS full, or not as BN6's): its battles take BN6's\n", bg, l->name);
			continue;
		}
		int id = BN6_BGS + X.n;
		put32(bgs + 4 * id, to);
		put32(anims + 4 * id, an);
		memcpy(scroll + 16 * id, R.data + R.layout->battle_bg_scroll + 16 * (uint32_t)scroll_like(xr + l->battle_bg_scroll + 16u * bg), 16);
		X.bg[X.n++] = (__typeof__(X.bg[0])){ xi, (int)bg, id };
		if (emu_debug_on()) fprintf(stderr, "xbackdrop: background %u of %s as %#x, %u bytes so far\n", bg, l->name, id, X.sp.next - XBG_AT);
	}
	uint32_t n = BN6_BGS + (uint32_t)X.n;
	X.tables[0] = put(bgs, 4 * n);
	X.tables[1] = put(anims, 4 * n);
	X.tables[2] = put(scroll, 16 * n);
	if (!X.tables[0] || !X.tables[1] || !X.tables[2]) {
		fprintf(stderr, "xbackdrop: no room in FREE_BACKDROPS for the grown background tables: every battle takes BN6's\n");
		X.n = 0;
		return;
	}
	for (int t = 0; t < 3; ++t) emu_write32(BUS + R.layout->battle_bg_refs[t], X.tables[t]);
}

static int installed(int rom, int bg) {
	/* (the core's ROM copy made anew: the backgrounds went with the old) */
	if (X.n && emu_read32(BUS + R.layout->battle_bg_refs[0]) != X.tables[0]) memset(&X, 0, sizeof X);
	if (!X.ready) {
		X.ready = true;
		X.sp = (Space){ XBG_AT, XBG_END };
		space = &X.sp;
		copy_all();
	}
	for (int i = 0; i < X.n; ++i)
		if (X.bg[i].rom == rom && X.bg[i].bg == bg) return X.bg[i].id;
	return -1;
}

int xbackdrop_install(int area) {
	const NetAreaDef *a = net_area_def(area);
	return a && a->xrom && !a->held ? installed(a->xrom - 1, a->xbg) : -1;
}

int xbackdrop_bn4(int bg) { return installed(XROM_BN4_RED_SUN_US, bg); }

/* ---- Net maps ----
 * A net map's look past its tile set and colours is what its group's
 * routines take from three tables, an entry a map, as it is entered (bn6f
 * EnterMap): the GFXAnim scripts its LoadGFXAnims starts (a list), and the
 * backdrop its EnterMapGroup loads first, through its LoadBGAnim (a
 * BGAnimData record; 16 bytes of two scroll callbacks, the HBlank's and
 * the display bits). BN5's groups keep them so, and its maps move by them:
 * palette banks cycling, the backdrop's tiles turning (docs/rom/).
 * A layer in another game's tiles has its learned map's three, copied, in
 * the BN6 map it takes over. A native variant borrows its matching map's
 * record and list. All such pairs share their scroll entry. */

typedef struct { uint32_t lists, scroll, records; } MapTables;   /* bus addresses */
typedef struct { uint16_t v, mask; } Op;                         /* an instruction: its halfword & mask is v */

static struct {
	bool ready, bpp8;
	Space sp;
	uint32_t native_record, native_list;   /* native variant to undo before the next map */
	uint32_t check;   /* the first copy's first word, gone where the core's ROM copy was made anew */
	struct {
		bool ok;
		uint32_t list_at, record_at, scroll_at;   /* the taken-over map's three entries (BN6 ROM offsets) */
		uint32_t list, record;                    /* the copies they point at for the other game's map */
		uint8_t scroll[16];
	} area[XAREAS_MAX];
} M;

/* a group's LoadGFXAnims: push {lr}; lsls r1, r1, #2; ldr r0, [pc, #n] (its lists); ldr r0, [r0, r1] */
static const Op group_anims[] = { { 0xB500, 0xFFFF }, { 0x0089, 0xFFFF }, { 0x4800, 0xFF00 }, { 0x5840, 0xFFFF } };
/* ... BN5's Liberation maps' (group 0x86): push {r4-r7, lr}; adds r7, r1, #0; ldr r4, [pc, #n] (the lists out of
 * a mission); bl (BN5_LIB_ON_MAP); beq; ldr r4, [pc, #n] (a mission's, which a board takes) */
static const Op group_anims_board[] = { { 0xB5F0, 0xFFFF }, { 0x1C0F, 0xFFFF }, { 0x4C00, 0xFF00 }, { 0xF000, 0xF800 }, { 0xF800, 0xF800 }, { 0xD000, 0xFF00 }, { 0x4C00, 0xFF00 } };
/* its LoadBGAnim: push {r4-r7, lr}; mov r5, r10; ldr r5, [r5, #0x3C] (the game state); ldrb r1, [r5, #5] (the
 * map's number); lsls r1, r1, #4; ldr r7, [pc, #n] (its scroll entries) */
static const Op group_bg[] = { { 0xB5F0, 0xFFFF }, { 0x4655, 0xFFFF }, { 0x6BED, 0xFFFF }, { 0x7969, 0xFFFF }, { 0x0109, 0xFFFF }, { 0x4F00, 0xFF00 } };
/* ... BN4's: its game state at +0x40, ldr r5, [r5, #0x40] (BN4_TOOLKIT_GAMESTATE) */
static const Op group_bg_bn4[] = { { 0xB5F0, 0xFFFF }, { 0x4655, 0xFFFF }, { 0x6C2D, 0xFFFF }, { 0x7969, 0xFFFF }, { 0x0109, 0xFFFF }, { 0x4F00, 0xFF00 } };
/* ... and further on: ldr r0, [pc, #n] (its BGAnimData records); ldrb r1, [r5, #5]; lsls r1, r1, #2; ldr r0, [r0, r1] */
static const Op group_records[] = { { 0x4800, 0xFF00 }, { 0x7969, 0xFFFF }, { 0x0089, 0xFFFF }, { 0x5840, 0xFFFF } };
/* ... BN5's Liberation maps': ldr r6, [pc, #n] (the records out of a mission); bl (BN5_LIB_ON_MAP); beq; ldr r6,
 * [pc, #n] (a mission's: its backdrop in purple, BN5_LIB_BACKDROP); ldrb r1, [r5, #5]; lsls r1, r1, #2; ldr r0, [r6, r1] */
static const Op group_records_board[] = { { 0x4E00, 0xFF00 }, { 0xF000, 0xF800 }, { 0xF800, 0xF800 }, { 0xD000, 0xFF00 }, { 0x4E00, 0xFF00 }, { 0x7969, 0xFFFF }, { 0x0089, 0xFFFF }, { 0x5870, 0xFFFF } };

static bool code_is(const uint8_t *rom, uint32_t at, const Op *op, int n) {
	if (at > ROM_SIZE - 2u * (uint32_t)n) return false;
	for (int i = 0; i < n; ++i)
		if ((get16(rom + at + 2u * (uint32_t)i) & op[i].mask) != op[i].v) return false;
	return true;
}

/* The word the Thumb `ldr rN, [pc, #imm]` at ROM offset `at` loads. */
static uint32_t pc_load(const uint8_t *rom, uint32_t at) {
	uint32_t lit = ((at + 4) & ~3u) + (get16(rom + at) & 0xFFu) * 4;
	return lit <= ROM_SIZE - 4 ? get32(rom + lit) : 0;
}

/* Where the Thumb BL at ROM offset `at` calls (a ROM offset); 0 where none is. */
static uint32_t bl_dest(const uint8_t *rom, uint32_t at) {
	uint16_t hi = get16(rom + at), lo = get16(rom + at + 2);
	if ((hi & 0xF800) != 0xF000 || (lo & 0xF800) != 0xF800) return 0;
	int32_t off = (int32_t)((uint32_t)(hi & 0x7FF) << 12 | (uint32_t)(lo & 0x7FF) << 1);
	if (off & 0x400000) off -= 0x800000;
	int64_t to = (int64_t)at + 4 + off;
	return to > 0 && to < ROM_SIZE ? (uint32_t)to : 0;
}

/* The `i`th word of the table at bus address `t`; 0 past the ROM. */
static uint32_t entry_at(const uint8_t *rom, uint32_t t, uint32_t i) {
	return xptr(t, 4 * i + 4) ? get32(rom + (t - BUS) + 4 * i) : 0;
}

/* A map group's three tables, through its routines in the game's two
 * lists of them (EnterMapGroup's and LoadGFXAnims', a group from 0x80);
 * false where the routines are not shaped as above. */
static bool map_tables(const uint8_t *rom, uint32_t enters, uint32_t anims, int group, MapTables *t) {
	if (group < 0x80 || !enters || !anims) return false;
	uint32_t g = (uint32_t)(group - 0x80), la = entry_at(rom, BUS + anims, g), en = entry_at(rom, BUS + enters, g), lb = 0;
	if (!xptr(la & ~1u, 8) || !xptr(en & ~1u, 64)) return false;
	la = (la & ~1u) - BUS;
	en = (en & ~1u) - BUS;
	/* (its EnterMapGroup's first call is its LoadBGAnim; BN4's its fifth,
	 * after the map's loaders, docs/rom/bn4.md) */
	for (uint32_t k = 0, calls = 0; k < 64 && !lb && calls < 5; k += 2) {
		uint32_t to = bl_dest(rom, en + k);
		if (!to) continue;
		if ((calls == 0 && code_is(rom, to, group_bg, 6)) || (calls == 4 && code_is(rom, to, group_bg_bn4, 6))) lb = to;
		++calls;
		k += 2;
	}
	bool board = code_is(rom, la, group_anims_board, 7);
	if ((!board && !code_is(rom, la, group_anims, 4)) || !lb) return false;
	t->lists = pc_load(rom, la + (board ? 12 : 4));
	t->scroll = pc_load(rom, lb + 10);
	t->records = 0;
	for (uint32_t k = 12; k < 64 && !t->records; k += 2)
		if (code_is(rom, lb + k, group_records, 4)) t->records = pc_load(rom, lb + k);
		else if (code_is(rom, lb + k, group_records_board, 8)) t->records = pc_load(rom, lb + k + 8);
	return xptr(t->lists, 4) && xptr(t->scroll, 16) && xptr(t->records, 4);
}

/* The map whose descriptor lies at ROM offset `desc`, in its game's own
 * numbers: in the group whose list of descriptors starts nearest before
 * it (BN5's internet groups' lists follow each other, and the engine's
 * numbers 0x90:n run on into the next groups': docs/rom/). */
static bool own_map(const XRomLayout *l, uint32_t desc, int *group, int *number) {
	uint32_t best = UINT32_MAX;
	for (int g = 0; g < l->net_groups; ++g) {
		uint32_t start = get32(xr + l->map_table + 4u * (uint32_t)g);
		if (!xptr(start, 12) || start - BUS > desc || (desc - (start - BUS)) % 12 || desc - (start - BUS) >= best) continue;
		best = desc - (start - BUS);
		*group = 0x80 + g;
		*number = (int)(best / 12);
	}
	return best != UINT32_MAX;
}

/* The scroll entry the taken-over map's (`host`, BN6's) becomes for the
 * other game's (`theirs`): each callback the host's one that does the
 * same (the backdrop still, or scrolled alike), else the host's own; the
 * HBlank's the host's (IWRAM code); the display bits theirs. */
static void scroll_entry(const uint8_t *theirs, const uint8_t *host, uint8_t out[16]) {
	memcpy(out, host, 16);
	for (uint32_t c = 0; c < 2; ++c)
		for (uint32_t o = 0; o < 2; ++o)
			if (same_code(xr, get32(theirs + 4 * c), R.data, get32(host + 4 * o))) put32(out + 4 * c, get32(host + 4 * o));
	/* BN4's tower and meteor records leave BG3 disabled at entry.
	 * Their story scripts do not run on a generated layer. */
	uint32_t display = get32(theirs + 12);
	if (xwords == 9) display |= BN6_DISPCNT_BG3;
	put32(out + 12, display);
}

/* Central's two callbacks cover still and diagonal motion. The first
 * maps in Gregar's first two internet groups also have Lime's vertical
 * drift and Aqua's horizontal one. Use the native routine only when
 * its instructions match the page's (docs/rom/bn4.md). */
static void homepage_scroll(const uint8_t *theirs, uint8_t out[16]) {
	uint32_t want = get32(theirs + 4);
	if (same_code(xr, want, R.data, get32(out + 4))) return;
	for (int i = 0; i < 2; ++i) {
		int g = BN6_GROUP_INTERNET + i;
		MapTables t;
		if (!map_tables(R.data, R.layout->map_enters, R.layout->map_anims, g, &t)) continue;
		uint32_t fn = entry_at(R.data, t.scroll, 1);
		if (same_code(xr, want, R.data, fn)) { put32(out + 4, fn); return; }
	}
}

/* Area `k`'s map look copied: the backdrop record, animation list and
 * scroll entry of the map it learns from, for the map it takes over. */
static void copy_map(int k, const NetAreaDef *a) {
	const XRomLayout *l = XR[a->xrom - 1].layout;
	from_rom(a->xrom - 1);
	MapTables theirs, own;
	int group = 0, number = 0;
	uint32_t descs = a->group >= 0x80 ? entry_at(xr, BUS + l->map_table, (uint32_t)(a->group - 0x80)) : 0;
	if (!xptr(descs, 12) || !own_map(l, descs - BUS + 12u * a->number, &group, &number)
		|| !map_tables(xr, l->map_enters, l->map_anims, group, &theirs)
		|| !map_tables(R.data, R.layout->map_enters, R.layout->map_anims, a->over[0], &own)) return;
	uint32_t m = (uint32_t)number, h = a->over[1];
	uint32_t rec = entry_at(xr, theirs.records, m), host_rec = entry_at(R.data, own.records, h);
	uint8_t tr[28];
	if (!record_as_bn6(rec, tr) || !xptr(host_rec, 28) || !xptr(theirs.scroll, 16 * m + 16) || !xptr(own.scroll, 16 * h + 16)) return;
	const uint8_t *hr = R.data + (host_rec - BUS);
	/* (their scripts' palette RAM moved to BN6's as the two records name
	 * theirs: BN5's 0x03003960, BN4's 0x03002A50, BN6's 0x03001960) */
	if (!get32(hr + 16) || !get32(tr + 16)) return;
	uint32_t to = copy_record(rec, hr), list = to ? copy_anims(entry_at(xr, theirs.lists, m), get32(hr + 20) - get32(tr + 20)) : 0;
	/* (said whatever the log: its layers keep BN6's backdrop, which draws
	 * over a 256-colour tile set, docs/rom/bn4.md) */
	if (!list) {
		fprintf(stderr, "xbackdrop: %s map %#x:%d's backdrop not copied for %#x:%d, %u of %u bytes taken\n", l->name, (unsigned)group, number,
			(unsigned)a->over[0], a->over[1], M.sp.next - XMAP_AT, XMAP_END - XMAP_AT);
		return;
	}
	__typeof__(M.area[0]) *e = &M.area[k];
	e->list_at = own.lists - BUS + 4 * h;
	e->record_at = own.records - BUS + 4 * h;
	e->scroll_at = own.scroll - BUS + 16 * h;
	e->list = list;
	e->record = to;
	const uint8_t *motion = xr + (theirs.scroll - BUS) + 16 * m;
	scroll_entry(motion, R.data + e->scroll_at, e->scroll);
	if (a->xrom == SLOT_BN4 && group == BN4_GROUP_HP) homepage_scroll(motion, e->scroll);
	e->ok = true;
	if (emu_debug_on())
		fprintf(stderr, "xbackdrop: %s map %#x:%d's backdrop and animations for %#x:%d, %u bytes so far\n", l->name, (unsigned)group, number,
			(unsigned)a->over[0], a->over[1], M.sp.next - XMAP_AT);
}

/* Area `k`'s taken-over map's three entries: pointed at its copies
 * (`theirs`), or BN6's own again. */
static void map_point(int k, bool theirs) {
	const __typeof__(M.area[0]) *e = &M.area[k];
	emu_write32(BUS + e->list_at, theirs ? e->list : rom_u32(e->list_at));
	emu_write32(BUS + e->record_at, theirs ? e->record : rom_u32(e->record_at));
	for (uint32_t i = 0; i < 16; i += 4) emu_write32(BUS + e->scroll_at + i, theirs ? get32(e->scroll + i) : rom_u32(e->scroll_at + i));
}

void xbackdrop_map(int area) {
	if (!R.data || !R.layout || !R.layout->map_anims) return;
	/* (the core's ROM copy made anew: the copies went with the old) */
	if (M.ready && M.sp.next > XMAP_AT && emu_read32(XMAP_AT) != M.check) memset(&M, 0, sizeof M);
	if (!M.ready) {
		M.ready = true;
		M.sp = (Space){ XMAP_AT, XMAP_END };
		space = &M.sp;
		made_in = &M.sp;
		nmade = 0;
		for (int k = 0; k < XAREAS_MAX; ++k) {
			const NetAreaDef *a = net_area_def(NET_AREAS + k);
			if (a) copy_map(k, a);
		}
		M.check = emu_read32(XMAP_AT);
	}
	if (M.native_record) {
		emu_write32(M.native_record, rom_u32(M.native_record - BUS));
		emu_write32(M.native_list, rom_u32(M.native_list - BUS));
		M.native_record = 0;
	}
	for (int k = 0; k < XAREAS_MAX; ++k)
		if (M.area[k].ok) map_point(k, false);
	int k = area - NET_AREAS;
	M.bpp8 = false;
	if (k >= 0 && k < XAREAS_MAX && M.area[k].ok) {
		map_point(k, true);
		uint32_t tm = emu_read32(M.area[k].record + 8);
		M.bpp8 = tm && emu_read8(tm + BN6_TILEMAP_COLOURS) == 1;
	}
}

/* Map `n` of a native group at BN6's own backdrop, animations and scroll:
 * a room of home's that borrowed the homepage (lanhp.c) left its own. */
static void home_leaves(const MapTables *t, uint32_t n) {
	emu_write32(t->records + 4 * n, entry_at(R.data, t->records, n));
	emu_write32(t->lists + 4 * n, entry_at(R.data, t->lists, n));
	emu_write(t->scroll + 16 * n, R.data + (t->scroll - BUS) + 16 * n, 16);
}

/* Native layers can use the backdrop and palette cycles of another map
 * of the same kind. The Pavilion floors share their Comp's tiles and
 * palette. Sky 3 has its own moving colours. Read both pointers from the
 * pristine ROM, even when Lan's HP currently hosts the garden. */
void xbackdrop_layer(int area, uint32_t seed) {
	xbackdrop_map(area);
	const NetAreaDef *a = net_area_def(area);
	MapTables host, donor;
	if (!R.data || !a || a->xrom || !map_tables(R.data, R.layout->map_enters, R.layout->map_anims, a->group, &host)) return;
	uint32_t h = a->host ? a->host - 1u : a->number, n = a->alt_bg[1];
	home_leaves(&host, h);
	if (!a->alt_bg[0] || !(seed & (1u << 16))
		|| !map_tables(R.data, R.layout->map_enters, R.layout->map_anims, a->alt_bg[0], &donor)) return;
	M.native_record = host.records + 4 * h;
	M.native_list = host.lists + 4 * h;
	emu_write32(M.native_record, entry_at(R.data, donor.records, n));
	emu_write32(M.native_list, entry_at(R.data, donor.lists, n));
	if (emu_debug_on()) fprintf(stderr, "xbackdrop: native map %#x:%u borrows %#x:%u\n", (unsigned)a->group, h, (unsigned)a->alt_bg[0], n);
}

bool xbackdrop_map_256(void) { return M.bpp8; }

void xbackdrop_home(int group, int number, int other) {
	MapTables t;
	if (!map_tables(R.data, R.layout->map_enters, R.layout->map_anims, group, &t)) return;
	uint32_t n = (uint32_t)number, k = (uint32_t)other;
	emu_write32(t.records + 4 * n, entry_at(R.data, t.records, k));
	emu_write(t.scroll + 16 * n, R.data + (t.scroll - BUS) + 16 * k, 16);
}

bool xbackdrop_cafe(int group, int number, uint8_t *record, uint8_t *list, uint8_t *script) {
	MapTables t;
	if (!map_tables(R.data, R.layout->map_enters, R.layout->map_anims, group, &t)) return false;
	uint32_t n = (uint32_t)number, rec = entry_at(R.data, t.records, 0), pads = entry_at(R.data, t.lists, 0);
	if (!xptr(rec, 28) || !xptr(pads, 12) || entry_at(R.data, pads, 2) != 0xFFFFFFFFu) return false;
	const uint8_t *home = R.data + (rec - BUS);
	memcpy(record + 4, home + 4, 4);
	memcpy(record + 12, home + 12, 4);
	memcpy(record + 20, home + 20, 8);
	memcpy(script, home + 20, 4);
	memcpy(list, R.data + (pads - BUS), 8);
	emu_write32(t.records + 4 * n, FREE_CAFE_SKY);
	emu_write32(t.lists + 4 * n, FREE_CAFE_SKY + (uint32_t)(list - record));
	emu_write(t.scroll + 16 * n, R.data + (t.scroll - BUS), 16);
	return true;
}

/* The core's map pointers can also refer to the installed copies past
 * the cartridge. Keep source reads restricted to the cartridge itself. */
static bool map_ptr(uint32_t ptr, uint32_t len) {
	return xptr(ptr, len) || (ptr >= FREE_CAFE_SKY && ptr < FREE_CAFE_SKY_END && len <= FREE_CAFE_SKY_END - ptr) ||
		(ptr >= XMAP_AT && ptr <= M.sp.next && len <= M.sp.next - ptr);
}

bool xbackdrop_map_vram(int group, int number, uint32_t *lo, uint32_t *hi) {
	MapTables own;
	if (!R.data || !R.layout || !R.layout->map_anims || number < 0
		|| !map_tables(R.data, R.layout->map_enters, R.layout->map_anims, group, &own)) return false;
	/* (the record as the core's ROM copy has it: another game's copy or
	 * BN6's own; its tiles a word count, then their LZ77's offset) */
	uint32_t rec = emu_read32(own.records + 4u * (uint32_t)number), gfx = map_ptr(rec, 28) ? emu_read32(rec) : 0;
	if (!map_ptr(gfx, 8)) return false;
	*lo = 0x06000000u | emu_read32(rec + 4);
	*hi = *lo + 4 * emu_read32(gfx);
	return true;
}

uint32_t xbackdrop_map_record(int group, int number) {
	MapTables own;
	if (!R.data || !R.layout || !R.layout->map_anims || number < 0
		|| !map_tables(R.data, R.layout->map_enters, R.layout->map_anims, group, &own)) return 0;
	uint32_t rec = emu_read32(own.records + 4u * (uint32_t)number);
	return map_ptr(rec, 28) ? rec : 0;
}

uint32_t xbackdrop_area_record(int area) {
	const NetAreaDef *a = net_area_def(area);
	if (!a || !R.data || !R.layout || !R.layout->map_anims) return 0;
	int k = area - NET_AREAS;
	if (k >= 0) return k < XAREAS_MAX && M.area[k].ok ? M.area[k].record : 0;
	/* (BN6's own, as its ROM has it: the map may be one another game's
	 * area takes over now) */
	MapTables own;
	if (!map_tables(R.data, R.layout->map_enters, R.layout->map_anims, a->group, &own)) return 0;
	uint32_t rec = entry_at(R.data, own.records, (uint32_t)a->number);
	return map_ptr(rec, 28) ? rec : 0;
}

int xbackdrop_palette_first(int area, uint8_t *pal, size_t npal) {
	const NetAreaDef *a = net_area_def(area);
	if (!a || !a->xrom || a->group < 0x80) return 0;
	const XRomLayout *l = XR[a->xrom - 1].layout;
	from_rom(a->xrom - 1);
	MapTables theirs;
	int group = 0, number = 0;
	uint32_t descs = entry_at(xr, BUS + l->map_table, (uint32_t)(a->group - 0x80));
	if (!xptr(descs, 12) || !own_map(l, descs - BUS + 12u * a->number, &group, &number)
		|| !map_tables(xr, l->map_enters, l->map_anims, group, &theirs)) return 0;
	uint8_t tr[28];
	uint32_t m = (uint32_t)number, base;
	if (!record_as_bn6(entry_at(xr, theirs.records, m), tr) || !(base = get32(tr + 20))) return 0;
	/* (a palette script, command 0: the RAM it writes, its size, then its
	 * frames, a pointer and how long each stays; its first is the bank as
	 * the map shows it from its entry) */
	int n = 0;
	for (uint32_t at = entry_at(xr, theirs.lists, m), k = 0; xptr(at, 4) && k < SCRIPTS_MAX; at += 4, ++k) {
		uint32_t s = get32(xr + (at - BUS));
		if (s == 0xFFFFFFFFu) break;
		if (!xptr(s, 16) || xr[s - BUS + 8] != 0) continue;
		uint32_t to = get32(xr + (s - BUS)), size = get32(xr + (s - BUS) + 4), frame = get32(xr + (s - BUS) + 12);
		if (to < base || size > npal || to - base > npal - size || !xptr(frame, size)) continue;
		memcpy(pal + (to - base), xr + (frame - BUS), size);
		++n;
	}
	return n;
}

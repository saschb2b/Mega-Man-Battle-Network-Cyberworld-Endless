/* Another game's Navis: a sprite is a 4-byte header, then a table of
 * animations, each a run of 20-byte frames (the last's +18 bit 7 set)
 * whose offsets from the table name its tiles and palettes (a length
 * first), its sub-animation and its object table, whose offsets name the
 * object lists (5 bytes an object, 0xFF 0xFF ends one). Offsets only: a
 * sprite copied whole reads the same anywhere, as a mugshot does, which is
 * a sprite of sprite list 8. */
#include "xnavi.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn5_liberation.h"
#include "bn6.h"
#include "bytes.h"
#include "debug.h"
#include "emu.h"
#include "rom.h"

#define XNAVI_AT   FREE_XNAVIS             /* (docs/engine/emulation/) */
#define XNAVI_END  FREE_XNAVIS_END
#define XNAVI_GUARD_AT (XNAVI_END - 0x12000)   /* (a guardian of another game's, one at a time: KnightMan's, the largest, 68033 bytes) */
#define BUS        0x08000000u
#define LIST_NAVIS 6                       /* sprite lists: the Navis and Mr. Progs */
#define LIST_FACES 8                       /* the mugshots */
/* (Gregar's list-6 numbers for Falzar's Navis: a placeholder sprite and
 * the black mugshot, docs/rom/; no guardian takes them) */
static const uint8_t free_slots[] = { 72, 74, 76, 77, 78 };
#define GUARD_SLOT 78                      /* (the last of them: a guardian's, no area's Navi) */
#define EMPTY_SPRITE 48                    /* one of them, to compare with */
#define EMPTY_FACE   0x07

uint32_t xnavi_sprite_len(const uint8_t *hdr, uint32_t n) {
	if (n < 8) return 0;
	const uint8_t *b = hdr + 4;
	uint32_t m = n - 4, anims = get32(b) / 4, end = 4 * anims;
	if (!anims || anims > 256 || end > m) return 0;
	for (uint32_t a = 0; a < anims; ++a) {
		uint32_t f = get32(b + 4 * a);
		for (int k = 0; k < 256; ++k, f += 20) {
			if (f + 20 > m) return 0;
			if (f + 20 > end) end = f + 20;
			for (int part = 0; part < 2; ++part) {   /* tiles, palettes: a length, then it */
				uint32_t at = get32(b + f + 4 * (uint32_t)part);
				if (at + 4 > m || get32(b + at) > m - at - 4) return 0;
				if (at + 4 + get32(b + at) > end) end = at + 4 + get32(b + at);
			}
			/* the object table: its first offset says how many lists */
			uint32_t tab = get32(b + f + 12);
			if (tab + 4 > m || get32(b + tab) > m - tab) return 0;
			for (uint32_t j = 0; j < get32(b + tab) / 4; ++j) {
				uint32_t o = tab + get32(b + tab + 4 * j);
				while (o + 2 <= m && !(b[o] == 0xFF && b[o + 1] == 0xFF)) o += 5;
				if (o + 2 > m) return 0;
				if (o + 2 > end) end = o + 2;
			}
			if (get32(b + f + 8) + 8 > end) end = get32(b + f + 8) + 8;   /* (the sub-animation: its offset, then its first entry) */
			if (b[f + 18] & 0x80) break;
		}
	}
	return end + 4;
}

static struct {
	bool ready;
	uint32_t next;
	int n;
	struct { int rom, navi, slot; uint32_t sprite; } navi[sizeof free_slots];
} X;

static uint32_t list_entry(uint32_t lists, int list, int i) { return get32(R.data + lists + (uint32_t)list * 4) - BUS + (uint32_t)i * 4; }

/* A sprite of the other ROM's list `list`, copied to *next (moved past it),
 * before `end`: its address, 0 where it cannot be (a compressed one, which
 * a Navi's never is, among them). */
static uint32_t copy_sprite_at(const uint8_t *xr, uint32_t lists, int list, int i, uint32_t *next, uint32_t end) {
	uint32_t at = get32(xr + lists + (uint32_t)list * 4) - BUS + (uint32_t)i * 4;
	if (at + 4 > ROM_SIZE) return 0;
	uint32_t p = get32(xr + at);
	if (p < BUS || p - BUS >= ROM_SIZE) return 0;
	uint32_t len = xnavi_sprite_len(xr + (p - BUS), ROM_SIZE - (p - BUS));
	if (len && *next + len > end) fprintf(stderr, "xnavi: sprite %d of list %d, %u bytes, past its room at %08x: not copied\n", i, list, (unsigned)len, (unsigned)*next);
	if (!len || *next + len > end) return 0;
	uint32_t to = *next;
	emu_write(to, xr + (p - BUS), len);
	*next = (to + len + 3) & ~3u;
	return to;
}

/* ... after the Navis and objects copied so far */
static uint32_t copy_sprite(const uint8_t *xr, uint32_t lists, int list, int i) { return copy_sprite_at(xr, lists, list, i, &X.next, XNAVI_GUARD_AT); }

/* Navi `navi` of ROM `xrom` copied in and listed at the next free slot */
static void copy_in(int xrom, int navi) {
	const uint8_t *xr = XR[xrom].data;
	uint32_t lists = XR[xrom].layout->sprite_lists, own = R.layout->sprite_lists;
	uint32_t empty = get32(R.data + list_entry(own, LIST_NAVIS, EMPTY_SPRITE)), black = get32(R.data + list_entry(own, LIST_FACES, EMPTY_FACE));
	for (unsigned k = 0; k < sizeof free_slots; ++k) {
		int s = free_slots[k];
		bool taken = s == GUARD_SLOT;
		for (int i = 0; i < X.n; ++i) taken |= X.navi[i].slot == s;
		/* (not taken, and still a placeholder in the player's ROM) */
		if (taken || get32(R.data + list_entry(own, LIST_NAVIS, s)) != empty || get32(R.data + list_entry(own, LIST_FACES, s)) != black) continue;
		uint32_t sprite = copy_sprite(xr, lists, LIST_NAVIS, navi), face = sprite ? copy_sprite(xr, lists, LIST_FACES, navi) : 0;
		if (!face) return;
		emu_write32(BUS + list_entry(own, LIST_NAVIS, s), sprite);
		emu_write32(BUS + list_entry(own, LIST_FACES, s), face);
		X.navi[X.n++] = (__typeof__(X.navi[0])){ xrom, navi, s, sprite };
		if (emu_debug_on()) fprintf(stderr, "xnavi: navi %d of %s at %d, %u bytes so far\n", navi, XR[xrom].layout->name, s, X.next - XNAVI_AT);
		return;
	}
}

/* ---- Another game's map objects: sprites of its list 7 ---- */

#define LIST_OBJECTS 7                     /* sprite lists: the overworld's objects */
#define OBJECT_PLACEHOLDER 0x084DC040u     /* (Gregar's list-7 numbers that point at it are free: no layer lists them, docs/rom/) */

/* Each: its game, its list-7 number there (bit 31 of the pointer: LZ77,
 * copied decompressed), the free Gregar number it is listed at, whether
 * its palette is turned purple, and its list there where not 7 */
static const struct { int xrom; uint8_t index, slot; bool purple; uint8_t list; bool one_bank; } objects[XOBJ_COUNT] = {
	[XOBJ_DARK_FLAME] = { XROM_BN5_COLONEL_US, 0x68, 0xA0, true },   /* Nebula Area 6's flames of darkness (compressed) */
	[XOBJ_CUBE] = { XROM_BN5_COLONEL_US, 0x01, 0x92, false },        /* ACDC Area's Security Cubes */
	[XOBJ_DARK_WALL] = { XROM_BN5_COLONEL_US, 0x5D, 0x8A, false },   /* Nebula Area 6's and End Area 5's walls of dark flames (compressed) */
	[XOBJ_DARK_HOLE] = { XROM_BN5_COLONEL_US, 0x69, 0x87, false, 0, true },   /* the dark holes of Nebula Areas 1, 3, 4 and 6 and Undernet 2 */
	[XOBJ_BRUTE] = { XROM_BN5_COLONEL_US, BN5_LIB_GUARD_SPRITE, 0x21, false, 6 },       /* a mission's guardians as its board shows them (list 6) */
	[XOBJ_HAWK] = { XROM_BN5_COLONEL_US, BN5_LIB_GUARD_SPRITE + 1, 0x3F, false, 6 },
	[XOBJ_BLADIA] = { XROM_BN5_COLONEL_US, BN5_LIB_GUARD_SPRITE + 2, 0x50, false, 6 },
};

static struct { bool ready; uint32_t sprite[XOBJ_COUNT]; } O;

/* a palette colour (BGR555) turned purple: blue lends red, green fades
 * but in the whites (the flame was blue, the owner's "dark purple ghost
 * flame") */
static uint16_t purple(uint16_t c) {
	int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31, m = r < g ? (r < b ? r : b) : (g < b ? g : b);
	int r2 = (b * 7 + r * 3) / 10;
	r = r2 > r ? r2 : r;
	g = m + (g - m) * 35 / 100;
	return (uint16_t)(r | g << 5 | b << 10 | (c & 0x8000));
}

/* every palette its frames name, turned purple in place, each once (frames
 * share them; `b` the sprite past its 4-byte header, `m` its bytes) */
static void tint(uint8_t *b, uint32_t m) {
	uint32_t anims = get32(b) / 4, done[32];
	int ndone = 0;
	for (uint32_t a = 0; a < anims && 4 * a + 4 <= m; ++a)
		for (uint32_t f = get32(b + 4 * a), k = 0; k < 256 && f + 20 <= m; ++k, f += 20) {
			uint32_t at = get32(b + f + 4), len = at + 4 <= m ? get32(b + at) : 0;
			bool again = false;
			for (int j = 0; j < ndone; ++j) again |= done[j] == at;
			if (!again && ndone < 32) done[ndone++] = at;
			for (uint32_t i = 0; !again && at + 4 + len <= m && i + 2 <= len && i < 512; i += 2) {
				uint32_t o = at + 4 + i;
				uint16_t c = (uint16_t)(b[o] | b[o + 1] << 8);
				c = purple(c);
				b[o] = (uint8_t)c; b[o + 1] = (uint8_t)(c >> 8);
			}
			if (b[f + 18] & 0x80) break;
		}
}

/* (the walk only to check a compressed one) */
uint8_t *xnavi_sprite_bytes(const uint8_t *rom, uint32_t lists, int list, int index, uint32_t *len) {
	*len = 0;
	uint32_t base = lists + (uint32_t)list * 4u + 4 <= ROM_SIZE ? get32(rom + lists + (uint32_t)list * 4u) : 0, at = base - BUS + (uint32_t)index * 4u;
	if (base < BUS || at + 4 > ROM_SIZE) return NULL;
	uint32_t p = get32(rom + at), off = (p & 0x7FFFFFFFu) - BUS;
	if ((p & 0x7FFFFFFFu) < BUS || off >= ROM_SIZE) return NULL;
	if (!(p & 0x80000000u)) {
		uint32_t n = xnavi_sprite_len(rom + off, ROM_SIZE - off);
		uint8_t *d = n ? malloc(n) : NULL;
		if (d) { memcpy(d, rom + off, n); *len = n; }
		return d;
	}
	size_t n = 0;
	uint8_t *d = lz77_decompress(rom + off, ROM_SIZE - off, &n);
	if (!d || n <= 8 || !xnavi_sprite_len(d + 4, (uint32_t)n - 4)) { free(d); return NULL; }
	memmove(d, d + 4, n - 4);
	*len = (uint32_t)n - 4;
	return d;
}

/* A sprite whose frames carry one palette block (one 16-colour bank): each
 * object's palette bank (bits 4-7 of its fifth byte) folded to bank 0, the
 * bank it has. Banks 1 and 2 read OBJ palette RAM past that palette, which
 * holds whatever the net loaded there: one frame of the dark hole drew flat
 * purple (issue #807). Bits 0-3 kept. `b` past the sprite's header, `m` its bytes. */
void xnavi_fold_banks(uint8_t *b, uint32_t m) {
	uint32_t anims = get32(b) / 4;
	for (uint32_t a = 0; a < anims && 4 * a + 4 <= m; ++a)
		for (uint32_t f = get32(b + 4 * a), k = 0; k < 256 && f + 20 <= m; ++k, f += 20) {
			uint32_t tab = get32(b + f + 12);
			for (uint32_t j = 0; tab + 4 <= m && j < get32(b + tab) / 4; ++j) {
				uint32_t o = tab + get32(b + tab + 4 * j);
				for (; o + 5 <= m && !(b[o] == 0xFF && b[o + 1] == 0xFF); o += 5) b[o + 4] &= 0x0F;
			}
			if (b[f + 18] & 0x80) break;
		}
}

/* Object k's sprite as it is copied (xnavi_sprite_bytes) */
static uint8_t *object_bytes(int k, uint32_t *len) {
	return xnavi_sprite_bytes(XR[objects[k].xrom].data, XR[objects[k].xrom].layout->sprite_lists, objects[k].list ? objects[k].list : LIST_OBJECTS,
		objects[k].index, len);
}

/* Object k copied in after what is there and listed at its number (one
 * that still points at the placeholder in the player's ROM) */
static void object_in(int k, uint32_t own) {
	int s = objects[k].slot;
	uint32_t len;
	if (get32(R.data + list_entry(own, LIST_OBJECTS, s)) != OBJECT_PLACEHOLDER) return;
	uint8_t *d = object_bytes(k, &len);
	if (d && X.next + len <= XNAVI_GUARD_AT) {
		if (objects[k].purple) tint(d + 4, len - 4);
		if (objects[k].one_bank) xnavi_fold_banks(d + 4, len - 4);
		O.sprite[k] = X.next;
		emu_write(O.sprite[k], d, len);
		X.next = (O.sprite[k] + len + 3) & ~3u;
		emu_write32(BUS + list_entry(own, LIST_OBJECTS, s), O.sprite[k]);
		if (emu_debug_on())
			fprintf(stderr, "xnavi: list %d %#x of %s at list 7 %d, %u bytes\n", objects[k].list ? objects[k].list : LIST_OBJECTS, objects[k].index,
				XR[objects[k].xrom].layout->name, s, len);
	}
	free(d);
}

int xnavi_object(int which) {
	if (which < 0 || which >= XOBJ_COUNT || !R.data || !R.layout || !R.layout->sprite_lists) return -1;
	uint32_t own = R.layout->sprite_lists;
	/* (the core's ROM copy made anew: copied again) */
	for (int k = 0; k < XOBJ_COUNT; ++k)
		if (O.sprite[k] && emu_read32(BUS + list_entry(own, LIST_OBJECTS, objects[k].slot)) != O.sprite[k]) { memset(&O, 0, sizeof O); break; }
	if (!O.ready) {
		O.ready = true;
		xnavi_slot(XROM_BN5_COLONEL_US, 0, 0);   /* (the Navis first: their place stays the same in every session) */
		for (int k = 0; k < XOBJ_COUNT; ++k)
			if (XR[objects[k].xrom].data && XR[objects[k].xrom].layout->sprite_lists) object_in(k, own);
	}
	return O.sprite[which] ? objects[which].slot : -1;
}

/* ---- BN6's own flame of darkness (docs/game/meta/bn6-darkchips.md) ---- */

#define FLAME_AT  FREE_FLAME              /* (docs/engine/emulation/: its own place, the same with or without another game's ROM) */
#define FLAME_END FREE_FLAME_END

int xnavi_bn6_flame(void) {
	if (!R.data || !R.layout || !R.layout->sprite_lists) return -1;
	uint32_t own = R.layout->sprite_lists, entry = BUS + list_entry(own, LIST_OBJECTS, BN6_FLAME_SLOT);
	/* (copied once a core's ROM copy, which a state does not hold) */
	if (emu_read32(entry) == FLAME_AT) return BN6_FLAME_SLOT;
	if (get32(R.data + list_entry(own, LIST_OBJECTS, BN6_FLAME_SLOT)) != OBJECT_PLACEHOLDER) return -1;
	uint32_t p = get32(R.data + list_entry(own, LIST_OBJECTS, BN6_FLAME_SPRITE));
	if (p < BUS || p - BUS >= ROM_SIZE) return -1;   /* (a plain sprite: bit 31 of a compressed one's pointer is set) */
	uint32_t len = xnavi_sprite_len(R.data + (p - BUS), ROM_SIZE - (p - BUS));
	uint8_t *d = len && FLAME_AT + len <= FLAME_END ? malloc(len) : NULL;
	if (!d) return -1;
	memcpy(d, R.data + (p - BUS), len);
	tint(d + 4, len - 4);
	emu_write(FLAME_AT, d, len);
	free(d);
	emu_write32(entry, FLAME_AT);
	if (emu_debug_on()) fprintf(stderr, "xnavi: BN6's list 7 %#x, purple, at list 7 %#x, %u bytes\n", BN6_FLAME_SPRITE, BN6_FLAME_SLOT, len);
	return BN6_FLAME_SLOT;
}

static int slot_of(int xrom, int navi) {
	for (int i = 0; i < X.n; ++i)
		if (X.navi[i].rom == xrom && X.navi[i].navi == navi) return X.navi[i].slot;
	return -1;
}

int xnavi_slot(int xrom, int navi, int fallback) {
	if (!R.data || !R.layout || !R.layout->sprite_lists) return fallback;
	/* (the core's ROM copy made anew: the Navis went with the old) */
	if (X.n && emu_read32(BUS + list_entry(R.layout->sprite_lists, LIST_NAVIS, X.navi[0].slot)) != X.navi[0].sprite) memset(&X, 0, sizeof X);
	if (!X.ready) {
		X.ready = true;
		X.next = XNAVI_AT;
		for (int k = 0; k < XAREAS_MAX; ++k) {
			const NetAreaDef *x = net_area_def(NET_AREAS + k);
			int xi = x ? x->xrom - 1 : -1;
			if (xi < 0 || xi >= XROM_COUNT || !XR[xi].data || !XR[xi].layout->sprite_lists) continue;
			if (x->xnavi && slot_of(xi, x->xnavi) < 0) copy_in(xi, x->xnavi);
			if (x->xnavi2 && slot_of(xi, x->xnavi2) < 0) copy_in(xi, x->xnavi2);
		}
	}
	int slot = slot_of(xrom, navi);
	return slot < 0 ? fallback : slot;
}

/* (Gregar's list-6 numbers on a white dot, and their mugshots black, in
 * both versions: bn6f's npcSpritePtrs and mugshotSpritePtrs, docs/rom/;
 * EMPTY_SPRITE, one of them, kept as the reference) */
static const uint8_t mate_slots[XNAVI_MATES] = { 0x07, 0x28, 0x29, 0x31, 0x35 };
#define MATE_ROOM 0x12000u   /* (a teammate's place: KnightMan's sprite and mugshot, the largest, 68033 bytes) */
_Static_assert(XNAVI_MATES * MATE_ROOM <= FREE_LIB_TEAM_END - FREE_LIB_TEAM, "the teammates past their room (free_space.h)");

int xnavi_mate(int k, int navi) {
	const int xrom = XROM_BN5_COLONEL_US;
	if (k < 0 || k >= XNAVI_MATES || !XR[xrom].data || !XR[xrom].layout->sprite_lists || !R.data || !R.layout || !R.layout->sprite_lists) return -1;
	uint32_t own = R.layout->sprite_lists, lists = XR[xrom].layout->sprite_lists;
	uint32_t empty = get32(R.data + list_entry(own, LIST_NAVIS, EMPTY_SPRITE)), black = get32(R.data + list_entry(own, LIST_FACES, EMPTY_FACE));
	int s = mate_slots[k];
	/* (still a placeholder in the player's ROM) */
	if (get32(R.data + list_entry(own, LIST_NAVIS, s)) != empty || get32(R.data + list_entry(own, LIST_FACES, s)) != black) return -1;
	uint32_t next = FREE_LIB_TEAM + (uint32_t)k * MATE_ROOM;
	uint32_t sprite = copy_sprite_at(XR[xrom].data, lists, LIST_NAVIS, navi, &next, next + MATE_ROOM);
	uint32_t face = sprite ? copy_sprite_at(XR[xrom].data, lists, LIST_FACES, navi, &next, FREE_LIB_TEAM + (uint32_t)(k + 1) * MATE_ROOM) : 0;
	if (!face) return -1;
	emu_write32(BUS + list_entry(own, LIST_NAVIS, s), sprite);
	emu_write32(BUS + list_entry(own, LIST_FACES, s), face);
	if (emu_debug_on()) fprintf(stderr, "xnavi: teammate %d of %s at %#x, %u bytes\n", navi, XR[xrom].layout->name, s, next - FREE_LIB_TEAM - (uint32_t)k * MATE_ROOM);
	return s;
}

int xnavi_guardian(int xrom, int navi) {
	if (xrom < 0 || xrom >= XROM_COUNT || !XR[xrom].data || !XR[xrom].layout->sprite_lists || !R.data || !R.layout || !R.layout->sprite_lists)
		return -1;
	uint32_t own = R.layout->sprite_lists, lists = XR[xrom].layout->sprite_lists;
	uint32_t empty = get32(R.data + list_entry(own, LIST_NAVIS, EMPTY_SPRITE)), black = get32(R.data + list_entry(own, LIST_FACES, EMPTY_FACE));
	/* (still a placeholder in the player's ROM) */
	if (get32(R.data + list_entry(own, LIST_NAVIS, GUARD_SLOT)) != empty || get32(R.data + list_entry(own, LIST_FACES, GUARD_SLOT)) != black) return -1;
	uint32_t next = XNAVI_GUARD_AT;
	uint32_t sprite = copy_sprite_at(XR[xrom].data, lists, LIST_NAVIS, navi, &next, XNAVI_END);
	uint32_t face = sprite ? copy_sprite_at(XR[xrom].data, lists, LIST_FACES, navi, &next, XNAVI_END) : 0;
	if (!face) return -1;
	emu_write32(BUS + list_entry(own, LIST_NAVIS, GUARD_SLOT), sprite);
	emu_write32(BUS + list_entry(own, LIST_FACES, GUARD_SLOT), face);
	if (emu_debug_on()) fprintf(stderr, "xnavi: guardian %d of %s at %d, %u bytes\n", navi, XR[xrom].layout->name, GUARD_SLOT, next - XNAVI_GUARD_AT);
	return GUARD_SLOT;
}

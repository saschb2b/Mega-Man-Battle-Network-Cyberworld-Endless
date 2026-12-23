/* xpeople.h. His field sprite is in the GBA games' form on the DS too and
 * goes in as it is. A portrait is not: the DS draws a blink and each shape
 * of the mouth as whole frames, BN6 as one frame and what is laid over it,
 * so its frames are folded into one (docs/rom/bn5-ds.md, People). */
#include "xpeople.h"

#include <string.h>

#include "bn5_ds.h"
#include "bytes.h"
#include "emu.h"
#include "rom.h"
#include "text.h"

#define BUS 0x08000000u
enum { LIST_PEOPLE = 5, LIST_FACES = 8 };        /* BN6's sprite lists */
enum { HIKARI = 0x25, HIKARI_PLACE = 0x27 };     /* BN6's own; a number it leaves on a white dot */

/* The portraits in the order of the view's, and the number of each: on
 * BN6's black face, none of the Navis' (portrait.c, xnavi.c), and none the
 * chat box gives a palette bank of its own (docs/rom/graphics.md) */
static const struct { uint8_t face; char mood; uint8_t number; } moods[] = {
	{ FACE_DAD, '?', 0x21 }, { FACE_DAD, '!', 0x23 }, { FACE_DAD, '~', 0x24 }, { FACE_DAD, '+', 0x25 }, { FACE_LAN, '!', 0x1F },
};
enum { MOODS = sizeof moods / sizeof *moods, MOOD_ROOM = 0x800 };
#define FACES (FREE_CAMP_FOLK + ((BN5_DS_HIKARI_SIZE + 0xFFu) & ~0xFFu))
_Static_assert(FACES + MOODS * MOOD_ROOM <= FREE_CAMP_FOLK_END, "the camp's people past their room (free_space.h)");

static bool ready(void) { return xrom_loaded(XROM_BN5_DS_US) && R.data && R.layout && R.layout->sprite_lists; }

/* `at` listed as entry `i` of BN6's sprite list `list`, where the core has
 * the list now (the moved viruses' longer one, xvirus_grow.c) */
static void list_at(int list, int i, uint32_t at) {
	emu_write32(emu_read32(BUS + R.layout->sprite_lists + 4 * (uint32_t)list) + 4 * (uint32_t)i, at);
}

int xpeople_hikari(void) {
	if (!ready()) return HIKARI;
	emu_write(FREE_CAMP_FOLK, XR[XROM_BN5_DS_US].data + BN5_DS_HIKARI, BN5_DS_HIKARI_SIZE);
	list_at(LIST_PEOPLE, HIKARI_PLACE, FREE_CAMP_FOLK);
	return HIKARI_PLACE;
}

/* ---- a portrait folded ---- */

enum { HEAD = 4, FRAME = 20, TILE = 32, OBJECT = 5, COLOURS = 4 + 64 };
enum { MAX_TILES = 48, SETS = 8, LISTS = 8, LIST_ROOM = 8 * OBJECT, SUBS = 3, SUB_ROOM = 30 };

/* Its frame's tiles, the face's own and behind them what each of the DS's
 * frames adds; those frames' lists of objects; and still, blinking and
 * speaking, a list, its frames and a flag at a time */
typedef struct {
	uint8_t tiles[MAX_TILES * TILE], list[LISTS][LIST_ROOM], sub[SUBS][SUB_ROOM];
	uint32_t own, bytes, set[SETS];
	int past[SETS], sets, lists, list_len[LISTS], sub_len[SUBS];
} Face;

/* The tiles at `at` of the DS's: how many places further back what they
 * add is here */
static int add_tiles(Face *f, const uint8_t *s, uint32_t at) {
	for (int k = 0; k < f->sets; ++k) if (f->set[k] == at) return f->past[k];
	uint32_t more = get32(s + at) - f->own;
	if (f->sets == SETS || f->bytes + more > sizeof f->tiles) return 0;
	memcpy(f->tiles + f->bytes, s + at + 4 + f->own, more);
	f->set[f->sets] = at;
	f->past[f->sets] = (int)((f->bytes - f->own) / TILE);
	f->bytes += more;
	return f->past[f->sets++];
}

/* The first list of objects of the table at `at`, those past the face's
 * own tiles moved on by `past`: which list it is here */
static int add_list(Face *f, const uint8_t *s, uint32_t at, int past) {
	uint8_t one[LIST_ROOM];
	int n = 0;
	for (const uint8_t *o = s + at + get32(s + at); n + 2 * OBJECT <= LIST_ROOM && (o[0] & o[1]) != 0xFF; o += OBJECT, n += OBJECT) {
		memcpy(one + n, o, OBJECT);
		if (o[0] * (uint32_t)TILE >= f->own) one[n] = (uint8_t)(o[0] + past);
	}
	memset(one + n, 0xFF, OBJECT);
	n += OBJECT;
	for (int k = 0; k < f->lists; ++k) if (f->list_len[k] == n && !memcmp(f->list[k], one, (size_t)n)) return k;
	if (f->lists == LISTS) return 0;
	memcpy(f->list[f->lists], one, (size_t)n);
	f->list_len[f->lists] = n;
	return f->lists++;
}

/* The DS's file at `file` read (its offsets are from past its head) */
static void fold(Face *f, const uint8_t *file) {
	const uint8_t *s = file + HEAD;
	memset(f, 0, sizeof *f);
	f->set[0] = get32(s + get32(s));
	f->own = f->bytes = get32(s + f->set[0]);
	f->sets = 1;
	memcpy(f->tiles, s + f->set[0] + 4, f->own);
	for (int a = 0; a < file[3] && a < SUBS; ++a) {
		uint8_t *to = f->sub[a];
		const uint8_t *from = s + get32(s + 4 * a);
		int n = 0;
		for (; n + 6 <= SUB_ROOM; from += FRAME) {
			to[n++] = (uint8_t)add_list(f, s, get32(from + 12), add_tiles(f, s, get32(from)));
			to[n++] = from[16];   /* (its frames, and whether it ends or loops here) */
			to[n++] = from[18];
			if (from[18] & 0xC0) break;
		}
		memset(to + n, 0xFF, 3);
		f->sub_len[a] = n + 3;
	}
}

/* `n` runs of `len` bytes, `room` apart, behind a table of where each is:
 * the bytes it takes */
static uint32_t put_table(uint8_t *to, const uint8_t *from, int room, const int *len, int n) {
	uint32_t at = 4 * (uint32_t)n;
	for (int k = 0; k < n; ++k) {
		put32(to + 4 * k, at);
		memcpy(to + at, from + k * room, (size_t)len[k]);
		at += (uint32_t)len[k];
	}
	return (at + 3) & ~3u;
}

/* The sprite of it in BN6's form: its size */
static uint32_t pack(uint8_t *to, const Face *f, const uint8_t *file) {
	const uint8_t *s = file + HEAD;
	uint8_t *b = to + HEAD, *frame = b + 4;
	uint32_t tiles = 4 + FRAME, colours = tiles + 4 + f->bytes, subs = colours + COLOURS;
	to[0] = (uint8_t)(f->bytes / TILE);
	to[2] = to[3] = 1;
	put32(b, 4);
	put32(b + tiles, f->bytes);
	memcpy(b + tiles + 4, f->tiles, f->bytes);
	memcpy(b + colours, s + get32(s + get32(s) + 4), COLOURS);
	uint32_t lists = subs + put_table(b + subs, f->sub[0], SUB_ROOM, f->sub_len, SUBS);
	uint32_t end = lists + put_table(b + lists, f->list[0], LIST_ROOM, f->list_len, f->lists);
	put32(frame, tiles);
	put32(frame + 4, colours);
	put32(frame + 8, subs);
	put32(frame + 12, lists);
	frame[16] = 1;
	frame[18] = 0x80;
	return HEAD + end;
}

int xpeople_face(int face, char mood) {
	int k = 0;
	while (k < MOODS && (moods[k].face != face || moods[k].mood != mood)) ++k;
	if (k == MOODS || !ready()) return face;
	static Face f;
	static uint8_t sprite[MOOD_ROOM];
	const uint8_t *file = XR[XROM_BN5_DS_US].data + BN5_DS_MOODS + (uint32_t)k * BN5_DS_MOOD_STEP;
	uint32_t at = FACES + (uint32_t)k * MOOD_ROOM;
	memset(sprite, 0, sizeof sprite);
	fold(&f, file);
	emu_write(at, sprite, (int)pack(sprite, &f, file));
	list_at(LIST_FACES, moods[k].number, at);
	return moods[k].number;
}

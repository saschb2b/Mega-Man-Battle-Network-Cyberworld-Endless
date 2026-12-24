/* Another game's songs in BN6: an MP2K song is a header (its tracks, its
 * voice group), the tracks' command streams, and the voice group's voices
 * with what they point at: samples, programmable waves, the sub-voices
 * and key tables of key splits and drum kits. Two songs using the same
 * sample or drum kit share its copy. Only keys the songs use are filled. */
#include "xsong.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "bn4_tournament.h"
#include "bn5_ds.h"
#include "bn5_liberation.h"
#include "bn5_music.h"
#include "bn6.h"
#include "bytes.h"
#include "claims.h"
#include "debug.h"
#include "emu.h"
#include "rom.h"
#include "song_table.h"

#define XSONG_AT    FREE_SONGS              /* (docs/engine/emulation/) */
#define XSONG_END   FREE_SONGS_END
#define SLOT_FIRST  BN6_SONGS_EMPTY_FIRST   /* BN6's empty song slots: a shared header of no tracks (docs/rom/), */
#define SLOT_LAST   0x31    /* eight area themes and four battle themes. 0x32 and 0x33 start the Navi pool. */
#define BOARD_THEME 0x41    /* BN5's board and guardian prelude need a byte too */
#define WIN_THEME   0x370   /* the four wins pass their numbers in registers (docs/rom/sound.md) */
#define SOUND_FIRST 0x34                     /* the tracks' sounds' fixed slots: from, */
#define SOUND_LAST  BN6_SONGS_EMPTY_LAST     /* ... to */
#define XSONG_GROWN 128                      /* the sounds copied into the grown table's slots (song_table.h) kept track of, at most */
#define BGM_PLAYER  31      /* BN6's music player, 8 tracks */
#define TRACKS_MAX  8
#define SEQ_MAX     0x8000  /* a song's sequence: its tracks and header */
#define PTRS_MAX    512
#define TODO_MAX    1024    /* the ways a walk has still to go: a track's start or a branch's each (BN4's 0x1C holds 227) */
#define BUS         0x08000000u

bool xsong_walk(const uint8_t *seq, uint32_t n, uint32_t base, const uint32_t *starts, int nstarts, uint32_t *ptrs, int *nptrs, int maxptrs,
                uint8_t programs[16]) {
	static uint8_t seen[SEQ_MAX / 8];
	if (n > SEQ_MAX) return false;
	memset(seen, 0, (n + 7) / 8);
	static uint32_t todo[TODO_MAX];
	int ntodo = 0;
	for (int t = 0; t < nstarts && ntodo < TODO_MAX; ++t) todo[ntodo++] = starts[t];
	while (ntodo) {
		uint32_t o = todo[--ntodo];
		while (o < n && !(seen[o >> 3] >> (o & 7) & 1)) {
			seen[o >> 3] |= (uint8_t)(1 << (o & 7));
			uint8_t c = seq[o];
			if (c == 0xB1) break;   /* FINE */
			if (c == 0xB9) return false;   /* (MEMACC, whose branches carry pointers too: none in the songs read so far) */
			/* GOTO, PATT, REPT (a count before its pointer): the pointer to
			 * move, and the way on there (a PATT returns, as the pattern
			 * written in place the first time runs on past its PEND) */
			if (c == 0xB2 || c == 0xB3 || c == 0xB5) {
				uint32_t at = o + 1 + (c == 0xB5);
				if (at + 4 > n || *nptrs >= maxptrs || ntodo >= TODO_MAX) return false;
				uint32_t to = get32(seq + at) - base;
				if (to >= n) return false;
				ptrs[(*nptrs)++] = at;
				todo[ntodo++] = to;
				if (c == 0xB2) break;
				o = at + 4;
				continue;
			}
			/* VOICE, and any more given it by running status (every other
			 * command's arguments are under 0x80 too, and skip so) */
			if (c == 0xBD) {
				for (++o; o < n && seq[o] < 0x80; ++o) programs[seq[o] >> 3] |= (uint8_t)(1 << (seq[o] & 7));
				continue;
			}
			++o;
		}
	}
	return true;
}

/* (a byte of the sequence, 0xFF past its end: no argument, no command run on) */
static uint8_t seq_at(const uint8_t *seq, uint32_t n, uint32_t o) { return o < n ? seq[o] : 0xFF; }

/* Where a track's command `cmd` (its arguments from `a`) leaves off: the
 * next command's offset, `n` where it ends the track (FINE, the commands
 * that end it as FINE does); its VOICE's program and its note's or EOT's
 * key noted (a note's velocity and extra gate after its key) */
static uint32_t track_step(const uint8_t *seq, uint32_t n, uint8_t cmd, uint32_t a, uint8_t programs[16], uint8_t keys[16]) {
	if (cmd <= 0xB0 || cmd == 0xB4) return a;   /* a wait, PEND (the pattern's run past, as xsong_walk takes it) */
	if (cmd == 0xBD) {
		uint8_t p = seq_at(seq, n, a);
		if (p < 0x80) programs[p >> 3] |= (uint8_t)(1 << (p & 7));
		return a + 1;
	}
	if ((cmd >= 0xBA && cmd <= 0xC5) || cmd == 0xC8) return a + 1;   /* one argument each */
	if (cmd == 0xCC) return a + 2;   /* PORT: a register and its byte */
	if (cmd == 0xCD) {   /* XCMD: its sub-command, then a pointer's four bytes or one */
		uint8_t x = seq_at(seq, n, a);
		return x == 1 ? a + 5 : x == 2 || (x >= 4 && x <= 11) ? a + 2 : n;
	}
	if (cmd < 0xCE) return n;
	uint8_t k = seq_at(seq, n, a);
	if (k >= 0x80) return a;
	keys[k >> 3] |= (uint8_t)(1 << (k & 7));
	++a;
	for (int i = 0; cmd >= 0xCF && i < 2 && seq_at(seq, n, a) < 0x80; ++i) ++a;
	return a;
}

bool xsong_track_keys(const uint8_t *seq, uint32_t n, uint32_t base, uint32_t start, uint8_t programs[16], uint8_t keys[16]) {
	static uint8_t seen[SEQ_MAX / 8];
	if (n > SEQ_MAX) return false;
	memset(seen, 0, (n + 7) / 8);
	static struct { uint32_t o; uint8_t running; } todo[TODO_MAX];
	int ntodo = 0;
	todo[ntodo++] = (__typeof__(todo[0])){ start, 0 };
	while (ntodo) {
		uint32_t o = todo[--ntodo].o;
		uint8_t running = todo[ntodo].running;
		while (o < n && !(seen[o >> 3] >> (o & 7) & 1)) {
			seen[o >> 3] |= (uint8_t)(1 << (o & 7));
			/* (a byte under 0x80 runs the last command from VOICE on again, its arguments from there) */
			uint8_t cmd = seq[o];
			uint32_t a = o + 1;
			if (cmd < 0x80) {
				if (!running) break;
				cmd = running;
				a = o;
			} else if (cmd >= 0xBD) running = cmd;
			/* GOTO, PATT, REPT: the way on there too */
			if (cmd == 0xB2 || cmd == 0xB3 || cmd == 0xB5) {
				uint32_t at = a + (cmd == 0xB5);
				if (at + 4 > n || ntodo >= TODO_MAX || get32(seq + at) - base >= n) return false;
				todo[ntodo++] = (__typeof__(todo[0])){ get32(seq + at) - base, running };
				o = cmd == 0xB2 ? n : at + 4;
				continue;
			}
			o = track_step(seq, n, cmd, a, programs, keys);
		}
	}
	return true;
}

/* What is copied into the core's ROM copy: whether it is, its end, the
 * slots and songs, and the pieces songs share, by their address in their
 * own ROM. */
static struct {
	bool ready;
	uint32_t next;
	XsongRoom *room;       /* (a pack: what is put goes into these, in turn, not into the core; the one in use, */
	int rooms, in;
	bool shares;           /* ... and whether its songs share a drum kit, as the core's do) */
	bool full;
	int nsongs;
	struct { int rom, song, slot; uint32_t header, over; } song[SOUND_LAST - SLOT_FIRST + 1 + XSONG_GROWN];   /* (and the grown table's; over: the header in its place, xsong_bn5_rows, 0 its own) */
	int nmoved;
	struct { int rom; uint32_t from, to; } moved[PTRS_MAX];
} X;

static XsongPart xr;   /* the ROM the song comes from, or as much of it as is read */
/* The keys of every track whose VOICE selects each program. */
static uint8_t kit_keys[128][16];

/* `len` bytes of that ROM at a bus address, NULL where it does not hold them all */
static const uint8_t *bytes(uint32_t ptr, uint32_t len) {
	uint32_t off = ptr - xr.at;
	return off < xr.size && len <= xr.size - off ? xr.data + off : NULL;
}

/* An address in a pack's rooms, NULL in none of them */
static uint8_t *packed(uint32_t at) {
	for (int i = 0; i < X.rooms; ++i)
		if (at - X.room[i].at < X.room[i].size) return X.room[i].out + (at - X.room[i].at);
	return NULL;
}

/* Where the next `len` bytes go: on from the last, or a pack's next room where this one cannot take them */
static uint32_t place(uint32_t len) {
	while (X.in + 1 < X.rooms && X.next + len > X.room[X.in].at + X.room[X.in].size) X.next = X.room[++X.in].at;
	return X.next;
}

/* `len` bytes into the free space, at a word; 0 where it is full. */
static uint32_t put(const uint8_t *src, uint32_t len) {
	uint32_t at = place(len);
	if (X.room) {
		XsongRoom *r = &X.room[X.in];
		if (!len || at < r->at || at - r->at > r->size || len > r->size - (at - r->at)) { X.full = true; return 0; }
		memcpy(r->out + (at - r->at), src, len);
		r->used = at - r->at + len;
		X.next = (at + len + 3) & ~3u;
		return at;
	}
	if (len && at + len > XSONG_END) {
		static bool told;
		if (!told) fprintf(stderr, "xsong: %u bytes past FREE_SONGS, %u of %u taken: the song is not copied\n", (unsigned)len, (unsigned)(at - XSONG_AT), (unsigned)(XSONG_END - XSONG_AT));
		told = true;
	}
	if (!len || at + len > XSONG_END) return 0;
	/* Shared play uses Gregar's rows, independent of the local copies. */
	emu_write_audio(at, src, NULL, len);
	X.next = (at + len + 3) & ~3u;
	return at;
}

static uint32_t moved(uint32_t from) {
	for (int i = 0; i < X.nmoved; ++i)
		if (X.moved[i].rom == xr.id && X.moved[i].from == from) return X.moved[i].to;
	return 0;
}

static uint32_t keep(uint32_t from, uint32_t to) {
	if (to && X.nmoved < PTRS_MAX) X.moved[X.nmoved++] = (__typeof__(X.moved[0])){ xr.id, from, to };
	return to;
}

/* `len` bytes at `ptr` of the song's ROM, copied once; 0 where they are
 * not in it or there is no room. */
static uint32_t copy_once(uint32_t ptr, uint32_t len) {
	const uint8_t *from = bytes(ptr, len);
	uint32_t to = moved(ptr);
	if (to || !from) return to;
	return keep(ptr, put(from, len));
}

/* A sample: its 16-byte header (the length at +12), then the length and
 * one more byte, as the mixer reads one past the end. */
static uint32_t copy_wave(uint32_t ptr) {
	const uint8_t *head = bytes(ptr, 16);
	uint32_t len = head ? get32(head + 12) : 0;
	return head && len < 0x100000 ? copy_once(ptr, 16 + len + 1) : 0;
}

static bool copy_voice(const uint8_t *v, uint8_t out[12], bool sub, const uint8_t *keys);

/* A key split's or drum kit's sub-voices (`n`), copied once; 0 where they
 * cannot be. */
static uint32_t copy_subs(uint32_t ptr, int n) {
	const uint8_t *from = bytes(ptr, (uint32_t)n * 12);
	uint32_t to = moved(ptr);
	if (to || !from) return to;
	uint8_t subs[128 * 12];
	for (int i = 0; i < n; ++i)
		if (!copy_voice(from + i * 12, subs + i * 12, true, NULL)) return 0;
	return keep(ptr, put(subs, (uint32_t)n * 12));
}

/* Each kit is keyed by its source ROM and address. The first song
 * initializes its unused keys to a silent nested kit. A later song
 * fills only still-silent keys. Previously installed keys and their
 * wave pointers stay untouched. Standalone packs remain independent. */
static uint32_t copy_kit(uint32_t ptr, const uint8_t keys[16]) {
	const uint8_t *from = bytes(ptr, 128 * 12);
	uint32_t to = X.room && !X.shares ? 0 : moved(ptr);
	if (!from) return 0;
	uint8_t subs[128 * 12] = { 0 };
	for (int k = 0; k < 128; ++k) {
		uint32_t pos = 12u * (uint32_t)k;
		if (!(keys[k >> 3] >> (k & 7) & 1)) subs[pos] = 0x80;
		else if (!copy_voice(from + pos, subs + pos, true, NULL)) return 0;
	}
	if (X.room && !X.shares) return put(subs, sizeof subs);
	claims_begin("Shared drum kits (xsong.c)");
	if (!to) to = keep(ptr, put(subs, sizeof subs));
	else for (unsigned pos = 0; pos < sizeof subs; pos += 12) {
		uint8_t *key = X.room ? packed(to + pos) : NULL;
		if (subs[pos] == 0x80 || (key ? get32(key) : emu_read32(to + pos)) != 0x80) continue;
		if (key) memcpy(key, subs + pos, 12);
		else emu_write_audio(to + pos, subs + pos, NULL, 12);
	}
	claims_end();
	return to;
}

/* A voice (12 bytes: its type first, a pointer at +4 and, for a key
 * split, its key table at +8) with what it points at copied and its
 * pointers moved there; a key split or drum kit inside another, which the
 * sequencer never follows, with its pointers cleared; a drum kit for the
 * keys selected by the track (none leaves an empty voice). */
static bool copy_voice(const uint8_t *v, uint8_t out[12], bool sub, const uint8_t *keys) {
	memcpy(out, v, 12);
	uint8_t type = v[0];
	uint32_t p = get32(v + 4), to = 0;
	if (type & 0xC0) {
		if (sub) { memset(out + 4, 0, 8); return true; }
		if (type & 0x80) {
			uint8_t any = 0;
			for (int k = 0; k < 16; ++k) any |= keys[k];
			if (!any) { memset(out, 0, 12); return true; }
			to = copy_kit(p, keys);
			put32(out + 4, to);
			return to != 0;
		}
		/* (a key split: the table, read at the note's key, names the
		 * sub-voices it needs) */
		uint32_t q = get32(v + 8);
		const uint8_t *key = bytes(q, 128);
		if (!key) return false;
		int n = 0;
		for (int k = 0; k < 128; ++k) if (key[k] >= n) n = key[k] + 1;
		uint32_t table = copy_once(q, 128);
		if (n > 128 || !table || !(to = copy_subs(p, n))) return false;
		put32(out + 4, to);
		put32(out + 8, table);
		return true;
	}
	if ((type & 7) == 0) to = copy_wave(p);            /* a sample */
	else if ((type & 7) == 3) to = copy_once(p, 16);   /* a programmable wave */
	else return true;                                  /* square and noise: no pointer */
	put32(out + 4, to);
	return to != 0;
}

/* The song's voice group, the voices it selects copied (the rest left
 * empty); its address, 0 where it cannot be. */
static uint32_t copy_voices(uint32_t group, const uint8_t programs[16]) {
	int last = -1;
	for (int p = 0; p < 128; ++p) if (programs[p >> 3] >> (p & 7) & 1) last = p;
	const uint8_t *from = bytes(group, (uint32_t)(last + 1) * 12);
	if (last < 0 || !from) return 0;
	uint8_t voices[128 * 12];
	memset(voices, 0, sizeof voices);
	for (int p = 0; p <= last; ++p) {
		if (!(programs[p >> 3] >> (p & 7) & 1)) continue;
		const uint8_t *voice = from + p * 12;
		/* Program zero is included by default. The DS credits leave it
		 * empty and select other programs before the first note. */
		if (!p && last > 0 && xr.id == XROM_BN5_DS_US && !memcmp(voice, (const uint8_t[12]){ 0 }, 12)) continue;
		if (!copy_voice(voice, voices + p * 12, false, kit_keys[p])) return 0;
	}
	return put(voices, (uint32_t)(last + 1) * 12);
}

/* The song copied: its header's address here, 0 where it cannot be. */
static uint32_t copy_song(uint32_t header) {
	const uint8_t *head = bytes(header, 8);
	int nt = head ? head[0] : 0;
	if (nt < 1 || nt > TRACKS_MAX || !bytes(header, 8 + 4 * (uint32_t)nt)) return 0;
	uint32_t lo = header, hi = header + 8 + 4 * (uint32_t)nt, starts[TRACKS_MAX];
	for (int t = 0; t < nt; ++t) {
		starts[t] = get32(head + 8 + 4 * t);
		if (starts[t] >= header) return 0;
		if (starts[t] < lo) lo = starts[t];
	}
	const uint8_t *song = hi - lo > SEQ_MAX ? NULL : bytes(lo, hi - lo);
	if (!song) return 0;
	for (int t = 0; t < nt; ++t) starts[t] -= lo;
	/* (program 0: a track's voice before any VOICE) */
	uint8_t programs[16] = { 1 };
	static uint32_t ptrs[PTRS_MAX];
	int nptrs = 0;
	if (!xsong_walk(song, hi - lo, lo, starts, nt, ptrs, &nptrs, PTRS_MAX, programs)) return 0;
	/* (each track's keys to the kits its VOICEs select, and key 0, which a
	 * note before any key's plays: a track begins with it, Clear64byte's) */
	memset(kit_keys, 0, sizeof kit_keys);
	for (int t = 0; t < nt; ++t) {
		uint8_t selects[16] = { 0 }, keys[16] = { 1 };
		if (!xsong_track_keys(song, hi - lo, lo, starts[t], selects, keys)) return 0;
		for (int p = 0; p < 128; ++p)
			for (int k = 0; selects[p >> 3] >> (p & 7) & 1 && k < 16; ++k) kit_keys[p][k] |= keys[k];
	}
	uint32_t voices = copy_voices(get32(head + 4), programs);
	if (!voices) return 0;
	/* the sequence where it will be: its pointers moved by as much */
	static uint8_t seq[SEQ_MAX];
	memcpy(seq, song, hi - lo);
	uint32_t at = place(hi - lo), shift = at - lo;
	for (int i = 0; i < nptrs; ++i) put32(seq + ptrs[i], get32(seq + ptrs[i]) + shift);
	put32(seq + (header - lo) + 4, voices);
	for (int t = 0; t < nt; ++t) put32(seq + (header - lo) + 8 + 4 * (uint32_t)t, at + starts[t]);
	return put(seq, hi - lo) == at ? at + (header - lo) : 0;
}

/* a sound's slot: one of the tracks' fixed ones among BN6's empty songs, or one of the grown table's */
static bool sound_slot(int slot) {
	return (slot >= SOUND_FIRST && slot <= SOUND_LAST) || (slot >= (int)SONG_GROWN_FIRST && song_slot_ok(slot));
}

/* whether a slot still holds what nothing copied into: BN6's entry of the player's ROM, a grown slot's the empty song */
static bool slot_empty(int slot) {
	uint32_t e[2], at = song_entry_bus(slot);
	song_entry_empty(slot, e);
	return at && emu_read32(at) == e[0] && emu_read32(at + 4) == e[1];
}

static int link_song(int song) {
	/* NetBattles use one common table. Skip Gregar's silent entries. */
	switch (song) {
	case 0xe0: return 0xe1;
	case 0x104: return 0x105;
	case 0x117: return 0x119;
	case 0x148: case 0x150: return 0x147;
	case 0x167: case 0x16b: return 0x146;
	default: return song;
	}
}

/* Extra ROM `xrom` whole: empty where it is not read */
static XsongPart xsong_part(int xrom) {
	if (xrom < 0 || xrom >= XROM_COUNT || !XR[xrom].data || !XR[xrom].layout->song_table) return (XsongPart){ .id = xrom };
	return (XsongPart){ XR[xrom].data, BUS, ROM_SIZE, BUS + XR[xrom].layout->song_table, xrom };
}

/* A song's row in its ROM's table, NULL past what is read of it */
static const uint8_t *song_row(int song) { return song < 0 ? NULL : bytes(xr.table + (uint32_t)song * 8, 8); }

/* Song `song` of extra ROM `xrom` copied in after those before it, and
 * entered in slot `slot` (a theme's, theme_slot), played by
 * BN6's music player, or (`own`: a sound's, SOUND_FIRST to SOUND_LAST) by
 * the players its game's entry names (as BN6's and BN5's players are the
 * same 32); false where it cannot be (the slot then stays BN6's empty
 * one). */
static int sound_player(int xrom, int song);

static bool theme_slot(int slot) {
	return (slot >= SLOT_FIRST && slot <= SLOT_LAST) || slot == BOARD_THEME || slot == BOARD_THEME + 1 ||
		((slot == WIN_THEME + 2 || slot == WIN_THEME + 3) && song_slot_ok(slot));
}

static bool copy_at(int xrom, int song, bool own, int slot) {
	if ((own ? !sound_slot(slot) : !theme_slot(slot)) || X.nsongs >= (int)(sizeof X.song / sizeof *X.song)) return false;
	xr = xsong_part(xrom);
	const uint8_t *was = song_row(song);
	uint32_t header = was ? copy_song(get32(was)) : 0;
	if (!header) return false;
	uint8_t entry[8];
	put32(entry, header);
	int player = own ? sound_player(xrom, song) : 0;
	put16(entry + 4, own ? (player ? (uint16_t)player : get16(was + 4)) : BGM_PLAYER);
	put16(entry + 6, own ? (player ? (uint16_t)player : get16(was + 6)) : BGM_PLAYER);
	int common = link_song(song);
	if (common < 0 || common >= (int)BN6_SONG_COUNT) return false;
	const uint8_t *shared = R.data + R.layout->song_table + (uint32_t)common * 8;
	song_entry_write(slot, entry, shared);
	X.song[X.nsongs++] = (__typeof__(X.song[0])){ xrom, song, slot, header, 0 };
	if (emu_debug_on())
		fprintf(stderr, "xsong: song %#x of %s in slot %#x, %u bytes of songs so far\n", song, XR[xrom].layout->name, slot, X.next - XSONG_AT);
	return true;
}

static int slot_of(int xrom, int song) {
	for (int i = 0; i < X.nsongs; ++i)
		if (X.song[i].rom == xrom && X.song[i].song == song) return X.song[i].slot;
	return -1;
}

/* ---- BN5's music laid over with other rows of its table (xsong_bn5_rows) ---- */

static struct {
	int (*row)(int song);        /* which, NULL its own */
	int (*laid)(int song);       /* ... as they lie there now */
	XsongRoom room[4];           /* where BN5's themes are, and how much of it is laid over */
	int rooms;
	uint8_t *under;              /* what that held */
} G;

/* What the first install lays from `at` on is of BN5's music */
static void over_room(uint32_t at) {
	XsongRoom *last = G.rooms ? &G.room[G.rooms - 1] : NULL;
	if (last && last->at + last->size == at) last->size = X.next - last->at;
	else if (G.rooms < (int)(sizeof G.room / sizeof *G.room)) G.room[G.rooms++] = (XsongRoom){ .at = at, .size = X.next - at };
}

static void over_lift(void) {
	const uint8_t *p = G.under;
	for (int i = 0; p && i < G.rooms; p += G.room[i++].used) emu_write_audio(G.room[i].at, p, NULL, G.room[i].used);
	for (int i = 0; i < X.nsongs; ++i) {
		if (X.song[i].over) song_entry_local(X.song[i].slot, X.song[i].header);
		X.song[i].over = 0;
	}
	free(G.under);
	G.under = NULL;
}

/* The songs `rooms` hold in the place of what lies there */
static bool over_put(const XsongRoom *rooms, const int *which, const uint32_t *headers, int n) {
	uint32_t used = 0;
	for (int i = 0; i < G.rooms; ++i) used += G.room[i].used = rooms[i].used;
	uint8_t *p = G.under = malloc(used);
	if (!p) return false;
	for (int i = 0; i < G.rooms; p += G.room[i++].used) {
		emu_read_bytes(G.room[i].at, p, G.room[i].used);
		emu_write_audio(G.room[i].at, rooms[i].out, NULL, G.room[i].used);
	}
	for (int k = 0; k < n; ++k) song_entry_local(X.song[which[k]].slot, X.song[which[k]].over = headers[k]);
	if (emu_debug_on()) fprintf(stderr, "xsong: %d of BN5's songs laid over, %u bytes\n", n, (unsigned)used);
	return true;
}

static void over_lay(void) {
	enum { SONGS = 24 };
	uint16_t rows[SONGS];
	uint32_t headers[SONGS], size = 0;
	int which[SONGS], n = 0;
	for (int i = 0; i < X.nsongs && n < SONGS; ++i) {
		int row = X.song[i].rom == XROM_BN5_DS_US ? G.row(X.song[i].song) : 0;
		if (row <= 0) continue;
		rows[n] = (uint16_t)row;
		which[n++] = i;
	}
	XsongRoom rooms[sizeof G.room / sizeof *G.room];
	for (int i = 0; i < G.rooms; ++i) size += G.room[i].size;
	uint8_t *room = n && size ? malloc(size) : NULL, *p = room;
	if (!room) return;
	for (int i = 0; i < G.rooms; p += rooms[i++].size) rooms[i] = (XsongRoom){ .out = p, .at = G.room[i].at, .size = G.room[i].size };
	const XsongPart bn5 = xsong_part(XROM_BN5_DS_US);
	if (!xsong_pack_all(&bn5, rows, n, rooms, G.rooms, headers) || !over_put(rooms, which, headers, n))
		fprintf(stderr, "xsong: BN5's songs stay as they are, no room for the others\n");
	free(room);
}

static void over_settle(void) {
	if (!X.ready || G.laid == G.row) return;
	over_lift();
	G.laid = G.row;
	if (G.row) over_lay();
}

/* The core's ROM copy made anew: the songs went with the old */
static void check_core(void) {
	if (!X.nsongs || emu_read32(song_entry_bus(X.song[0].slot)) == (X.song[0].over ? X.song[0].over : X.song[0].header)) return;
	memset(&X, 0, sizeof X);
	free(G.under);
	G = (__typeof__(G)){ .row = G.row };
}

void xsong_bn5_rows(int (*row)(int song)) {
	check_core();
	G.row = row;
	over_settle();
}

static bool copy_in(int xrom, int song, bool own, int slot) {
	/* (BN5's later songs share drum kits and waves with its themes) */
	bool over = G.under && xrom == XROM_BN5_DS_US && song <= BN5_DS_LAST_MUSIC;
	if (over) over_lift();
	bool ok = copy_at(xrom, song, own, slot);
	if (over) over_lay();
	return ok;
}

/* A theme of the first install's */
static void theme_in(int xrom, int song, int slot) {
	uint32_t at = X.next;
	if (copy_in(xrom, song, false, slot) && xrom == XROM_BN5_DS_US) over_room(at);
}

int xsong_install(int xrom, int song, int fallback) {
	if (!R.layout || !R.layout->song_table) return fallback;
	check_core();
	/* every song the other games' areas play, the first time, in their
	 * order: each lands where it did in the session a checkpoint's state
	 * was saved in, whose music player points into it, whichever area the
	 * run has come to first */
	if (!X.ready) {
		X.ready = true;
		X.next = XSONG_AT;
		for (int k = 0; k < XAREAS_MAX; ++k) {
			const NetAreaDef *x = net_area_def(NET_AREAS + k);
			if (x && x->xrom > 0 && x->xsong && slot_of(x->xrom - 1, x->xsong) < 0) theme_in(x->xrom - 1, x->xsong, SLOT_FIRST + X.nsongs);
		}
		/* then the battle themes of the games whose areas are there (after
		 * the areas' own, which a state saved before them points into) */
		for (int i = 0; i < XROM_COUNT; ++i)
			for (int b = 0; b < 2; ++b) {
				int theme = XR[i].data && XR[i].layout->nareas ? XR[i].layout->battle_songs[b] : 0;
				if (theme && slot_of(i, theme) < 0) theme_in(i, theme, SLOT_FIRST + X.nsongs);
			}
		/* then BN5's Liberation Missions' songs, a dark layer's board's
		 * (docs/game/liberation/), after the rest, which keep their places:
		 * its own, its opening (BN5's before a fight, a guardian's prelude
		 * on its areas too), its win and a battle's won in one turn
		 * (docs/multirom/music.md) */
		static const uint8_t board_songs[] = { BN5_SONG_LIBERATION, BN5_SONG_MISSION_OPEN, BN5_SONG_LIB_WON, BN5_SONG_ONE_TURN_WIN };
		static const int board_slots[] = { BOARD_THEME, BOARD_THEME + 1, WIN_THEME + 2, WIN_THEME + 3 };
		for (size_t k = 0; k < sizeof board_songs; ++k) {
			if (board_slots[k] >= (int)SONG_GROWN_FIRST && !song_table_grow()) break;
			theme_in(XROM_BN5_DS_US, board_songs[k], board_slots[k]);
		}
	}
	over_settle();
	int slot = slot_of(xrom, song);
	return slot < 0 ? fallback : slot;
}

/* `n` songs laid out in `rooms`, their headers' addresses into `headers` */
static bool pack(const XsongPart *from, const uint16_t *songs, int n, XsongRoom *rooms, int nrooms, bool shares, uint32_t *headers) {
	/* (the music's copies and what they share kept aside: a pack shares nothing with them) */
	static __typeof__(X) kept;
	const XsongPart kept_xr = xr;
	kept = X;
	memset(&X, 0, sizeof X);
	X.room = rooms;
	X.rooms = nrooms;
	X.shares = shares;
	X.next = rooms->at;
	for (int i = 0; i < nrooms; ++i) {
		memset(rooms[i].out, 0, rooms[i].size);
		rooms[i].used = 0;
	}
	xr = *from;
	bool ok = true;
	for (int i = 0; ok && i < n; ++i) {
		const uint8_t *row = song_row(songs[i]);
		headers[i] = row ? copy_song(get32(row)) : 0;
		ok = headers[i] && !X.full;
	}
	X = kept;
	xr = kept_xr;
	return ok;
}

uint32_t xsong_pack(int xrom, int song, uint32_t at, uint8_t *out, uint32_t room) {
	const XsongPart from = xsong_part(xrom);
	XsongRoom r = { .out = out, .at = at, .size = room };
	const uint16_t number = (uint16_t)song;
	uint32_t header;
	return !(at & 3) && song == number && pack(&from, &number, 1, &r, 1, false, &header) ? header : 0;
}

bool xsong_pack_all(const XsongPart *from, const uint16_t *songs, int n, XsongRoom *rooms, int nrooms, uint32_t *headers) {
	return nrooms > 0 && pack(from, songs, n, rooms, nrooms, true, headers);
}

int xsong_slot_holding(uint32_t header) {
	for (int n = 0; song_slot_ok(n); ++n)
		if (emu_read32(song_entry_bus(n)) == header) return n;
	return -1;
}

int xsong_copy_of(int slot, int *xrom) {
	for (int i = 0; i < X.nsongs; ++i)
		if (X.song[i].slot == slot) {
			if (xrom) *xrom = X.song[i].rom;
			return X.song[i].song;
		}
	return -1;
}

int xsong_with_header(int xrom, uint32_t header) {
	for (int i = 0; i < X.nsongs; ++i)
		if (X.song[i].over && X.song[i].over == header) return -1;
	for (int i = 0; i < X.nsongs; ++i)
		if (X.song[i].header == header && X.song[i].rom == xrom) return X.song[i].song;
	return -1;
}

/* Another game's sounds that are no BN6 song, each at a slot of its own
 * whichever track's code plays it (issue #82's plan for its tracks and its
 * amendments; docs/rom/sound.md, BN6's empty song slots): copied by the
 * first install that needs it, found there by the others */
/* (`player`: the music player BN6 plays it on, where its game's would share one with a BN6 sound played with it; 0 its game's) */
/* Keep Team Colonel's MP2K player assignments for the DS effects.
 * SSAR player 0 alone would cut off the previous sound on every hit.
 * tools/bn5_ds.py checks these overrides against the GBA reference. */
static const struct { uint8_t xrom; uint16_t song; uint16_t slot; uint8_t player; } XSOUNDS[] = {
	{ XROM_BN5_DS_US, 0xC0, 0x62, 6 }, { XROM_BN5_DS_US, 0xB7, 0x61, 14 }, { XROM_BN5_DS_US, 0xBA, 0x60, 11 },
	{ XROM_BN5_DS_US, 0x70, 0x5F, 29 }, { XROM_BN5_DS_US, 0x117, 0x5E, 16 }, { XROM_BN5_DS_US, 0x129, 0x5D, 17 },
	{ XROM_BN5_DS_US, 0x16B, 0x5C, 29 }, { XROM_BN5_DS_US, 0xE1, 0x5B, 5 }, { XROM_BN5_DS_US, 0x115, 0x5A, 18 },
	{ XROM_BN5_DS_US, 0x105, 0x59, 14 }, { XROM_BN5_DS_US, 0x10C, 0x58, 7 }, { XROM_BN5_DS_US, 0x10D, 0x57, 6 },
	{ XROM_BN5_DS_US, 0xCF, 0x56, 14 }, { XROM_BN5_DS_US, 0xBC, 0x55, 25 }, { XROM_BN5_DS_US, 0x6F, 0x54, 29 },
	{ XROM_BN5_DS_US, 0xE4, 0x53, 29 }, { XROM_BN5_DS_US, 0x12E, 0x52, 12 }, { XROM_BN5_DS_US, 0xA6, 0x51, 7 },
	{ XROM_BN5_DS_US, 0xC6, 0x50, 20 }, { XROM_BN5_DS_US, 0xBD, 0x4F, 9 }, { XROM_BN5_DS_US, 0x10E, 0x4E, 5 },
	/* The bracket starts its theme with an eight-bit immediate. Keep
	 * BN5's unused assignment for 0x119 in the grown table instead. */
	{ XROM_BN4_RED_SUN_US, BN4_SONG_BRACKET, 0x4D, BGM_PLAYER },
	/* These battles pass the full number at the start hook. */
	{ XROM_BN4_RED_SUN_US, BN4_SONG_DUO, 0x374, BGM_PLAYER },
	{ XROM_BN4_RED_SUN_US, BN4_SONG_TOURNAMENT, 0x375, BGM_PLAYER },
	/* (the base camp's: src/director/camp_music.c) */
	{ XROM_BN5_DS_US, BN5_SONG_HOPE, 0x376, BGM_PLAYER },
	{ XROM_BN5_DS_US, 0x119, 0x1FB, 14 }, { XROM_BN5_DS_US, 0x8E, 0x4C, 20 }, { XROM_BN5_DS_US, 0x148, 0x4B, 5 },
	/* (the Darkloids', from the first slot up: the chips' own go down, PileDrvr's 0x148 at 0x4B, from 0x4A) */
	{ XROM_BN5_DS_US, 0xE3, 0x40, 29 },
	/* (Team ProtoMan's from 0x43 up, the Darkloids needing none past 0xE3: GyroMan's three, Meddy's, MagnetMan's; docs/game/team-protoman.md) */
	{ XROM_BN5_DS_US, 0x103, 0x43, 16 }, { XROM_BN5_DS_US, 0x104, 0x44, 15 }, { XROM_BN5_DS_US, 0x14C, 0x45, 3 },
	{ XROM_BN5_DS_US, 0xE0, 0x46, 6 }, { XROM_BN5_DS_US, 0x100, 0x47, 19 },
	/* (Nebula's LarkMan's after them: docs/multirom/navis.md, LarkMan) */
	{ XROM_BN5_DS_US, 0x13C, 0x48, 17 },
	/* (Nebula Grey's, issue #1057's claim: 0x6B by one movs, at the fixed slots' next up; 0x146 and 0x147 at the grown table's
	 * last two its movs and adds #0xFF reach) */
	{ XROM_BN5_DS_US, 0x6B, 0x49, 22 }, { XROM_BN5_DS_US, 0x146, 0x1FD, 7 }, { XROM_BN5_DS_US, 0x147, 0x1FE, 6 },
	/* ... and his battle's, BN5's Final Battle, on BN6's music player 31, past the themes' slots (all twelve taken): begun by
	 * the battle's start's hook (win_song.h) */
	{ XROM_BN5_DS_US, 0x17, 0x1FC, 31 },
	/* (Bass's at 0x4A, the fixed slots' next past Nebula Grey's: his Hell's Rolling's ring's; docs/multirom/navis.md, Bass) */
	{ XROM_BN5_DS_US, 0xB3, 0x4A, 18 },
	/* (Team ProtoMan's Souls', the grown table's 0x340 up, docs/project/claims: GyroSoul's propeller set, BN5's 0x080102F4;
	 * A on MeddySoul's grey capsule, BN5's 0x08024A20) */
	{ XROM_BN5_DS_US, 0x167, 0x340, 16 }, { XROM_BN5_DS_US, 0x69, 0x341, 5 },
	/* (BN5's battles' win songs, its Victory and Fanfare, on its areas' layers: src/director/win_song.c; the Darkloids' next from 0x43) */
	{ XROM_BN5_DS_US, BN5_SONG_VICTORY, WIN_THEME }, { XROM_BN5_DS_US, BN5_SONG_FANFARE, WIN_THEME + 1 },
	/* BN4's families' (tools/xrecipe_bn4.py's SOUND_SLOTS, by install order from the themes' top down: Spikey's, Shrimpy's,
	 * Walla's, Elmperor's, CirKill's; docs/multirom/bn4.md, Its sounds) */
	{ XROM_BN4_RED_SUN_US, 0xBC, 0x3F }, { XROM_BN4_RED_SUN_US, 0xC4, 0x3E }, { XROM_BN4_RED_SUN_US, 0x9F, 0x3D },
	{ XROM_BN4_RED_SUN_US, 0xC9, 0x3C }, { XROM_BN4_RED_SUN_US, 0xCA, 0x3B }, { XROM_BN4_RED_SUN_US, 0x70, 0x3A },
	{ XROM_BN4_RED_SUN_US, 0x9A, 0x39 }, { XROM_BN4_RED_SUN_US, 0xA6, 0x38 }, { XROM_BN4_RED_SUN_US, 0xB7, 0x37 },
	{ XROM_BN4_RED_SUN_US, 0x9D, 0x36 }, { XROM_BN4_RED_SUN_US, 0xFC, 0x35 }, { XROM_BN4_RED_SUN_US, 0xF9, 0x34 },
	/* BN4's chips' (tools/xchiprecipe_bn4.py's SOUND_SLOTS), in the grown table's slots (song_table.h, from SONG_GROWN_FIRST up,
	 * the owner's call 6 of docs/multirom/bn4-chips.md): PanlSht's shot's */
	{ XROM_BN4_RED_SUN_US, 0x1C6, SONG_GROWN_FIRST + 0 }, { XROM_BN4_RED_SUN_US, 0xBF, SONG_GROWN_FIRST + 1 },
	/* ... ShotStar's star's fall (its burst, 0x70, the families' slot 0x3A above) */
	{ XROM_BN4_RED_SUN_US, 0x146, SONG_GROWN_FIRST + 2 },
	/* ... Counter's hit (Repair's 0x9A the families' slot 0x39 above) */
	{ XROM_BN4_RED_SUN_US, 0xBE, SONG_GROWN_FIRST + 3 },
	/* ... WhitWeb's web */
	/* Spidy's web can follow a hit by six frames. BN6 plays that hit on
	 * player 22, which would silence the web. Player 30 has a free track. */
	{ XROM_BN4_RED_SUN_US, 0xF7, SONG_GROWN_FIRST + 4, 30 },
	/* ... Boomer's boomerang */
	{ XROM_BN4_RED_SUN_US, 0xAB, SONG_GROWN_FIRST + 5 },
	/* ... MokoRus's Moko */
	{ XROM_BN4_RED_SUN_US, 0xC7, SONG_GROWN_FIRST + 6 },
	/* ... SidBmbo's bamboo */
	{ XROM_BN4_RED_SUN_US, 0x8E, SONG_GROWN_FIRST + 7 },
	/* ... TimeBomb's bomb set down, its count's tick and its last ticks */
	{ XROM_BN4_RED_SUN_US, 0xB0, SONG_GROWN_FIRST + 8 }, { XROM_BN4_RED_SUN_US, 0xE3, SONG_GROWN_FIRST + 9 },
	{ XROM_BN4_RED_SUN_US, 0xE4, SONG_GROWN_FIRST + 10 },
	/* ... the attack families' units', from 0x200 up (a block of their own, as several units are moved side by side): the
	 * spread chips' shot (its bursts' 0x9F and 0xBC the families' slots 0x3D and 0x3F above) */
	{ XROM_BN4_RED_SUN_US, 0x8D, SONG_GROWN_FIRST + 0x26 },   /* (0x200) */
	/* ... Thunder's ball's launch (its own copy: Billy's thunder is BN6's object, with BN6's sound) */
	{ XROM_BN4_RED_SUN_US, 0xAD, SONG_GROWN_FIRST + 0x27 },   /* (0x201) */
	/* ... MagBolt's bolt and its hum */
	{ XROM_BN4_RED_SUN_US, 0xF8, SONG_GROWN_FIRST + 0x28 }, { XROM_BN4_RED_SUN_US, 0xB9, SONG_GROWN_FIRST + 0x29 },   /* (0x202, 0x203) */
	/* ... PropBom's bomb's propeller and its burst as it is struck */
	{ XROM_BN4_RED_SUN_US, 0x133, SONG_GROWN_FIRST + 0x2A }, { XROM_BN4_RED_SUN_US, 0xC8, SONG_GROWN_FIRST + 0x2B },   /* (0x204, 0x205) */
	/* ... the bombs' state's throw (SeekBom's unit) */
	{ XROM_BN4_RED_SUN_US, 0x90, SONG_GROWN_FIRST + 0x2C },   /* (0x206) */
	{ XROM_BN4_RED_SUN_US, 0xA4, SONG_GROWN_FIRST + 0x2D },   /* (0x207: GutPnch's fist's punch) */
	{ XROM_BN4_RED_SUN_US, 0x132, SONG_GROWN_FIRST + 0x2E },   /* (0x208: RollAro's arrow) */
	{ XROM_BN4_RED_SUN_US, 0xA0, SONG_GROWN_FIRST + 0x2F },   /* (0x209: TopMan, BurnerMan and AquaMan) */
	{ XROM_BN4_RED_SUN_US, 0xB6, SONG_GROWN_FIRST + 0x30 },   /* (0x20A: TopMan) */
	{ XROM_BN4_RED_SUN_US, 0xBA, SONG_GROWN_FIRST + 0x31 },   /* (0x20B: SparkMan) */
	{ XROM_BN4_RED_SUN_US, 0xA1, SONG_GROWN_FIRST + 0x32 },   /* (0x20C: AquaMan) */
	{ XROM_BN4_RED_SUN_US, 0x128, SONG_GROWN_FIRST + 0x33 },   /* (0x20D: SearchMan) */
	{ XROM_BN4_RED_SUN_US, 0x109, SONG_GROWN_FIRST + 0x35 },   /* (0x20F: PopUp) */
	{ XROM_BN4_RED_SUN_US, 0x15C, SONG_GROWN_FIRST + 0x86 },   /* (0x260: PopUp) */
	{ XROM_BN4_RED_SUN_US, 0x12F, SONG_GROWN_FIRST + 0x34 },   /* (0x20E: SearchMan) */
	/* ... the sweep's third line's units, from 0x240 up: AquaUp's geyser, GreenWd's tower, Ligtnin's bolt */
	{ XROM_BN4_RED_SUN_US, 0x120, SONG_GROWN_FIRST + 0x66 }, { XROM_BN4_RED_SUN_US, 0x13E, SONG_GROWN_FIRST + 0x67 },   /* (0x240, 0x241) */
	{ XROM_BN4_RED_SUN_US, 0x143, SONG_GROWN_FIRST + 0x68 },   /* (0x242) */
	/* ... BigHamr's and GodHammr's */
	{ XROM_BN4_RED_SUN_US, 0xA2, SONG_GROWN_FIRST + 0x69 }, { XROM_BN4_RED_SUN_US, 0x122, SONG_GROWN_FIRST + 0x6A },   /* (0x243, 0x244) */
	/* MetlGer and BugChain */
	{ XROM_BN4_RED_SUN_US, 0x6F, SONG_GROWN_FIRST + 0x6B },
	{ XROM_BN4_RED_SUN_US, 0x149, SONG_GROWN_FIRST + 0x6D }, { XROM_BN4_RED_SUN_US, 0x15D, SONG_GROWN_FIRST + 0x6E },
	/* ... the BN4 Souls' line's, from 0x300 up: ThunSoul's ring (SandRing's ring's too) */
	{ XROM_BN4_RED_SUN_US, 0x91, SONG_GROWN_FIRST + 0x126 },   /* (0x300) */
	{ XROM_BN4_RED_SUN_US, 0xA7, SONG_GROWN_FIRST + 0x127 },   /* (0x301: GutsSoul's rapid buster's shots) */
	{ XROM_BN4_RED_SUN_US, 0xAC, SONG_GROWN_FIRST + 0x128 },   /* (0x302: NumSoul's charged shot's object) */
	{ XROM_BN4_RED_SUN_US, 0x126, SONG_GROWN_FIRST + 0x129 },  /* (0x303: WoodSoul's charged shot's tornado) */
	{ XROM_BN4_RED_SUN_US, 0xC1, SONG_GROWN_FIRST + 0x12A },   /* (0x304: ProtSoul's shield) */
	{ XROM_BN4_RED_SUN_US, 0x8B, SONG_GROWN_FIRST + 0x12B },   /* (0x305: the Guard state's shockwave) */
	/* ... ColdMan's Navi chip's, past the Souls' (docs/project/claims/coldman-chip.json): his ice cube set down, his kick, the
	 * cube's break */
	{ XROM_BN4_RED_SUN_US, 0xAA, SONG_GROWN_FIRST + 0x136 }, { XROM_BN4_RED_SUN_US, 0x150, SONG_GROWN_FIRST + 0x137 },   /* (0x310, 0x311) */
	{ XROM_BN4_RED_SUN_US, 0xA3, SONG_GROWN_FIRST + 0x138 },   /* (0x312) */
	/* ... LaserMan's Navi chip's (docs/project/claims/bn4-laserman-1057.json): his laser */
	{ XROM_BN4_RED_SUN_US, 0x103, SONG_GROWN_FIRST + 0x13E },   /* (0x318) */
	/* ... KendoMan's Navi chip's (docs/project/claims/bn4-kendoman.json): his lunge */
	{ XROM_BN4_RED_SUN_US, 0x88, SONG_GROWN_FIRST + 0x142 },   /* (0x31C) */
	/* BN4's late families' (tools/xrecipe_bn4.py's LATE_SOUND_SLOTS), the grown table's 0x380 up (xvirus_recipe.h
	 * XV_BN4_GROWN_SLOT_FIRST; docs/rom/sound.md, The song table grown): Kilby's, MagTect's (its 0xF8 the chips' 0x202 above) */
	{ XROM_BN4_RED_SUN_US, 0xCD, SONG_GROWN_FIRST + 0x1A6 }, { XROM_BN4_RED_SUN_US, 0xB8, SONG_GROWN_FIRST + 0x1A7 },   /* (0x380, 0x381) */
	{ XROM_BN4_RED_SUN_US, 0xF6, SONG_GROWN_FIRST + 0x1A8 },   /* (Spidy, 0x382) */
	{ XROM_BN4_RED_SUN_US, 0xCB, SONG_GROWN_FIRST + 0x1A9 },   /* (Dharma, 0x383) */
	{ XROM_BN4_RED_SUN_US, 0xC6, SONG_GROWN_FIRST + 0x1AA }, { XROM_BN4_RED_SUN_US, 0xC5, SONG_GROWN_FIRST + 0x1AB },   /* (Moloko, 0x384, 0x385) */
	/* ... the dark chips' from 0x280 (the range tools/xchiprecipe_bn4.py gives them): the panel changer's, its last two its
	 * numbers plus 0x17B, as one call plays both (SOUND_ADDS) */
	{ XROM_BN4_RED_SUN_US, 0x105, 0x280 }, { XROM_BN4_RED_SUN_US, 0x106, 0x281 }, { XROM_BN4_RED_SUN_US, 0x107, 0x282 },
	{ XROM_BN4_RED_SUN_US, 0x124, 0x29F },
	/* ... DrkVulcn's shots (the dark chips' 0x283 up: docs/project/claims/bn4-dark-units.json) */
	/* (on BN6's player 22, which BN6 gives one song, 0x6B: BN4's player 14 is BN6's release of a charged shot's, 0x72, which cut
	 * SrchSoul's first two shots' sound after his charged shot's release, BN4's 0x72 on its player 26: bn4_soul_srch t142) */
	{ XROM_BN4_RED_SUN_US, 0xBB, 0x283, 22 },
	{ XROM_BN4_RED_SUN_US, 0x8C, 0x2C0 },   /* DrkCanon */
	{ XROM_BN4_RED_SUN_US, 0x6A, 0x2C1 },   /* FinalGun */
	/* ... the Elem chips' shot, its two sounds by one call, each its number plus 0x1DD (SOUND_ADDS) */
	{ XROM_BN4_RED_SUN_US, 0xA8, 0x285 }, { XROM_BN4_RED_SUN_US, 0x14C, 0x329 },
	/* ... DarkBomb's bomb, its two sounds (the dark chips' 0x286 and 0x287) */
	{ XROM_BN4_RED_SUN_US, 0xA9, 0x286 }, { XROM_BN4_RED_SUN_US, 0xBD, 0x287 },
	/* ... BugCurse's curse (0x288) */
	{ XROM_BN4_RED_SUN_US, 0x141, 0x288 },
	/* ... AirHoc's puck, its launch and its bounce (the air line's 0x289 up: docs/project/claims/bn4-air-units.json) */
	{ XROM_BN4_RED_SUN_US, 0xC0, 0x289 }, { XROM_BN4_RED_SUN_US, 0xCC, 0x28A },
	{ XROM_BN4_RED_SUN_US, 0xE5, 0x28B }, { XROM_BN4_RED_SUN_US, 0xE6, 0x28C }, { XROM_BN4_RED_SUN_US, 0x11F, 0x28D },   /* the breaths (family 0x33): their trail's two, the breath */
	{ XROM_BN4_RED_SUN_US, 0xC3, 0x28E },   /* Binder */
	{ XROM_BN4_RED_SUN_US, 0xD5, 0x292 }, { XROM_BN4_RED_SUN_US, 0x160, 0x293 },   /* GunSol */
	{ XROM_BN4_RED_SUN_US, 0x127, 0x29A }, { XROM_BN4_RED_SUN_US, 0x139, 0x29B },   /* DarkNeo */
	{ XROM_BN4_RED_SUN_US, 0x19E, 0x296 }, { XROM_BN4_RED_SUN_US, 0x19F, 0x297 }, { XROM_BN4_RED_SUN_US, 0x1A0, 0x298 },   /* RedSun and BlueMoon */
	{ XROM_BN4_RED_SUN_US, 0x161, 0x294 }, { XROM_BN4_RED_SUN_US, 0x162, 0x295 },   /* P.Driver */
};

/* the player a copied sound is given (XSOUNDS' `player`), 0 its game's */
static int sound_player(int xrom, int song) {
	for (size_t i = 0; i < sizeof XSOUNDS / sizeof *XSOUNDS; ++i)
		if (XSOUNDS[i].xrom == xrom && XSOUNDS[i].song == song) return XSOUNDS[i].player;
	return 0;
}

int xsong_sound_slot(int xrom, int song) {
	for (size_t i = 0; i < sizeof XSOUNDS / sizeof *XSOUNDS; ++i)
		if (XSOUNDS[i].xrom == xrom && XSOUNDS[i].song == song) return XSOUNDS[i].slot;
	return -1;
}

int xsong_install_sound(int xrom, int song, int fallback) {
	/* (the areas' songs and themes first, so each keeps its place) */
	xsong_install(xrom, -1, fallback);
	if (!R.layout || !R.layout->song_table || !R.data || !X.ready) return fallback;
	int slot = xsong_sound_slot(xrom, song);
	if (slot < 0 || slot_of(xrom, song) == slot) return slot < 0 ? fallback : slot;
	/* (a grown slot's: the table grown first, as xsong_install_at grows it, where no install before has: Nebula Grey's 0x146
	 * and 0x147 with BN5 alone, or before BN4's chips) */
	if (slot >= (int)SONG_GROWN_FIRST && !song_table_grow()) return fallback;
	/* (copied only where the slot is still BN6's empty one, the player's ROM's entry; else another's install put it there) */
	if (!slot_empty(slot)) return slot;
	return copy_in(xrom, song, true, slot) ? slot : fallback;
}

bool xsong_found(int xrom, int song, int slot) {
	/* (the areas' songs and themes first, so each keeps its place) */
	xsong_install(xrom, -1, -1);
	if (!R.layout || !R.layout->song_table || !X.ready || !sound_slot(slot) || xsong_sound_slot(xrom, song) != slot)
		return false;
	if (slot_of(xrom, song) == slot) return true;
	if (X.nsongs >= (int)(sizeof X.song / sizeof *X.song)) return false;
	X.song[X.nsongs++] = (__typeof__(X.song[0])){ xrom, song, slot, emu_read32(song_entry_bus(slot)), 0 };
	return true;
}

static bool slot_taken(int slot) {
	for (int i = 0; i < X.nsongs; ++i)
		if (X.song[i].slot == slot) return true;
	return false;
}

int xsong_install_at(int xrom, int song, int slot) {
	xsong_install(xrom, -1, -1);
	/* (a grown slot's: the table grown first, as BN4's chips grow it, so a slot of it is there with BN5 alone too) */
	if (slot >= (int)SONG_GROWN_FIRST && !song_table_grow()) return -1;
	if (!R.layout || !R.layout->song_table || !R.data || !X.ready || !sound_slot(slot) || xsong_sound_slot(xrom, song) != slot)
		return -1;
	/* (copied before, or noted where another track's install copied it: at its slot alone, one BN5 sound one slot) */
	int at = slot_of(xrom, song);
	if (at >= 0) return at == slot ? slot : -1;
	/* (the slot still BN6's empty one, as the player's ROM has it: no copy of anything there yet) */
	if (slot_taken(slot) || !slot_empty(slot)) return -1;
	return copy_in(xrom, song, true, slot) ? slot : -1;
}

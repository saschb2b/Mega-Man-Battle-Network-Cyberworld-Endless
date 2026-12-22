/* mp2k_tune.h: a track's commands walked as mp2k_seq.c plays them, with
 * their waits counted instead of waited for. */
#include "mp2k_tune.h"

#include <stdbool.h>
#include <stddef.h>

#include "bn6.h"
#include "rom.h"

/* (MPlayStart's tempo until a TEMPO says another) */
enum { START_TEMPO = 150, WALK_MOST = 100000, OPEN = -1 };

typedef struct {
	const uint8_t *rom;
	uint32_t at, stack[3];
	int level, repeat, tick, shift, key, tempo;
	uint8_t running;
	bool over;
} Walk;

/* Where a walk's notes go: those from `from` on, a tie's length once it ends */
typedef struct { TuneNote *out; int n, most, from; } Notes;

static const uint8_t *song_rom(int rom) {
	if (rom <= 0) return R.data;
	return xrom_loaded(rom - 1) && XR[rom - 1].layout ? XR[rom - 1].data : NULL;
}

static uint8_t u8(const Walk *w, uint32_t at) { return rom_is_ptr(at) ? w->rom[at - 0x08000000] : 0xB1; }

static uint32_t u32(const Walk *w, uint32_t at) {
	return (uint32_t)u8(w, at) | (uint32_t)u8(w, at + 1) << 8 | (uint32_t)u8(w, at + 2) << 16 | (uint32_t)u8(w, at + 3) << 24;
}

/* gClockTable, BN6's for every game's songs as the player reads it */
static int clock_ticks(int i) { return R.data[BN6_M4A_CLOCK_TABLE - 0x08000000 + (uint32_t)i]; }

static bool begin(Walk *w, int rom, int song, int track) {
	*w = (Walk){ .rom = song_rom(rom), .tempo = START_TEMPO };
	if (!w->rom || !R.data || song < 0) return false;
	uint32_t table = 0x08000000 + (rom > 0 ? XR[rom - 1].layout->song_table : R.layout->song_table);
	uint32_t header = u32(w, table + 8 * (uint32_t)song);
	if (!rom_is_ptr(header) || track < 0 || track >= u8(w, header)) return false;
	w->at = u32(w, header + 8 + 4 * (uint32_t)track);
	return true;
}

static void note(Walk *w, int cmd, Notes *to) {
	int gate = clock_ticks(cmd - 0xCF);
	if (u8(w, w->at) < 0x80) {
		w->key = u8(w, w->at++);
		if (u8(w, w->at) < 0x80 && u8(w, ++w->at) < 0x80) gate += u8(w, w->at++);
	}
	if (!to || w->tick < to->from || to->n == to->most) return;
	to->out[to->n++] = (TuneNote){ w->tick, gate ? gate : OPEN, w->key + w->shift };
}

static void end_tie(Walk *w, Notes *to) {
	if (u8(w, w->at) < 0x80) w->key = u8(w, w->at++);
	for (int i = to ? to->n - 1 : -1; i >= 0; --i)
		if (to->out[i].len == OPEN && to->out[i].key == w->key + w->shift) {
			to->out[i].len = w->tick - to->out[i].tick;
			return;
		}
}

static void rept(Walk *w) {
	int count = u8(w, w->at++);
	if (count && ++w->repeat >= count) {
		w->repeat = 0;
		w->at += 4;
	} else w->at = u32(w, w->at);
}

/* XCMD's own argument: a whole address, or a byte */
static uint32_t xcmd_size(int x) { return x == 1 ? 4 : x == 2 || (x >= 4 && x <= 11) ? 1 : 0; }

/* The controls with one byte after them, none of the notes' concern */
static bool one_byte(int cmd) { return cmd == 0xBA || (cmd >= 0xBD && cmd <= 0xC5) || cmd == 0xC8; }

static void command(Walk *w, int cmd, Notes *to) {
	switch (cmd) {
	case 0xB2: w->at = u32(w, w->at); break;
	case 0xB3:
		if (w->level >= 3) { w->over = true; break; }
		w->stack[w->level++] = w->at + 4;
		w->at = u32(w, w->at);
		break;
	case 0xB4: if (w->level) w->at = w->stack[--w->level]; break;
	case 0xB5: rept(w); break;
	case 0xB9: w->at += u8(w, w->at) >= 6 && u8(w, w->at) <= 17 ? 7 : 3; break;
	case 0xBB: w->tempo = 2 * u8(w, w->at++); break;
	case 0xBC: w->shift = (int8_t)u8(w, w->at++); break;
	case 0xCC: w->at += 2; break;
	case 0xCD: w->at += 1 + xcmd_size(u8(w, w->at)); break;
	case 0xCE: end_tie(w, to); break;
	default:
		if (one_byte(cmd)) ++w->at;
		else w->over = true;
		break;
	}
}

/* On through the commands until the next wait has passed */
static void walk(Walk *w, Notes *to) {
	int cmd = u8(w, w->at);
	if (cmd < 0x80) cmd = w->running;
	else {
		++w->at;
		if (cmd >= 0xBD) w->running = (uint8_t)cmd;
	}
	if (cmd >= 0xCF) note(w, cmd, to);
	else if (cmd > 0xB0) command(w, cmd, to);
	else w->tick += clock_ticks(cmd - 0x80);
}

int mp2k_tune_notes(int rom, int song, int track, int from, int to, TuneNote *out, int most) {
	Walk w;
	Notes notes = { out, 0, most, from };
	if (!begin(&w, rom, song, track)) return 0;
	for (int i = 0; i < WALK_MOST && !w.over && w.tick < to && notes.n < most; ++i) walk(&w, &notes);
	for (int i = 0; i < notes.n; ++i)
		if (out[i].len == OPEN) out[i].len = to - out[i].tick;
	return notes.n;
}

int mp2k_tune_tempos(int rom, int song, int to, TuneTempo *out, int most) {
	Walk w;
	int n = 1;
	out[0] = (TuneTempo){ -1, START_TEMPO };
	for (int track = 0; begin(&w, rom, song, track); ++track) {
		for (int i = 0; i < WALK_MOST && !w.over && w.tick < to; ++i) {
			int was = w.tempo, at = 0;
			walk(&w, NULL);
			if (w.tempo == was) continue;
			while (at < n && out[at].tick < w.tick) ++at;
			if (at < n && out[at].tick == w.tick) { out[at].tempo = w.tempo; continue; }
			if (n == most) break;
			for (int k = n++; k > at; --k) out[k] = out[k - 1];
			out[at] = (TuneTempo){ w.tick, w.tempo };
		}
	}
	return n;
}

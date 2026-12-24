#include "rom_undo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "debug.h"
#include "emu.h"
#include "free_space_watch.h"

enum { PAGE = 256, PAGES = (FREE_END - 0x08000000u) / PAGE };

typedef struct { uint32_t at; uint8_t was[PAGE]; } Page;

static struct {
	bool on, short_of_memory;
	uint8_t *kept;   /* a bit a page */
	Page *pages;
	int n, room;
	uint32_t hash;   /* the ROM copy's as the visit began, for the debug line */
} U;

/* The ROM copy, hashed (FNV-1a over its words): the debug line's proof that it came back */
static uint32_t rom_hash(void) {
	uint32_t h = 2166136261u, words[1024];
	for (uint32_t at = 0x08000000u; at < FREE_END; at += sizeof words) {
		emu_read_bytes(at, (uint8_t *)words, sizeof words);
		for (size_t i = 0; i < sizeof words / sizeof *words; ++i) h = (h ^ words[i]) * 16777619u;
	}
	return h;
}

bool rom_undo_begin(void) {
	if (U.on) return true;
	memset(&U, 0, sizeof U);
	U.kept = calloc(PAGES / 8 + 1, 1);
	if (!U.kept) return false;
	U.on = true;
	if (emu_debug_on()) U.hash = rom_hash();
	return true;
}

bool rom_undo_on(void) { return U.on; }

static bool keep(uint32_t at) {
	if (U.n == U.room) {
		int room = U.room ? 2 * U.room : 64;
		Page *more = realloc(U.pages, (size_t)room * sizeof *more);
		if (!more) return false;
		U.pages = more;
		U.room = room;
	}
	Page *p = &U.pages[U.n++];
	p->at = at;
	emu_read_bytes(at, p->was, PAGE);
	return true;
}

void rom_undo_note(uint32_t at, uint32_t len) {
	if (!U.on || !len || at < 0x08000000u || at >= FREE_END) return;
	uint32_t last = (at + len - 1 - 0x08000000u) / PAGE;
	for (uint32_t p = (at - 0x08000000u) / PAGE; p <= last && p < PAGES; ++p) {
		if (U.kept[p / 8] & 1u << p % 8) continue;
		U.kept[p / 8] |= (uint8_t)(1u << p % 8);
		U.short_of_memory |= !keep(0x08000000u + p * PAGE);
	}
}

/* A page's bytes that differ, a word at a time where it holds the end of
 * one region of the free space and the start of the next: no write runs
 * over both (free_space_watch.h) */
static void put(const Page *p) {
	uint8_t now[PAGE];
	emu_read_bytes(p->at, now, PAGE);
	if (!memcmp(now, p->was, PAGE)) return;
	int step = free_space_region(p->at) == free_space_region(p->at + PAGE - 1) ? PAGE : 4;
	for (int i = 0; i < PAGE; i += step)
		if (memcmp(now + i, p->was + i, (size_t)step)) emu_write(p->at + (uint32_t)i, p->was + i, (size_t)step);
}

bool rom_undo_end(void) {
	if (!U.on) return true;
	U.on = false;
	for (int i = 0; i < U.n; ++i) put(&U.pages[i]);
	if (emu_debug_on()) fprintf(stderr, "rom undo: %d pages put back, the ROM copy %08x, then %08x\n", U.n, (unsigned)U.hash, (unsigned)rom_hash());
	if (U.short_of_memory) fprintf(stderr, "rom undo: out of memory, some of the ROM copy is not as it was\n");
	free(U.pages);
	free(U.kept);
	U.pages = NULL;
	U.kept = NULL;
	return !U.short_of_memory;
}

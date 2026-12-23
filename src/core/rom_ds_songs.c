/* rom_ds_songs.h. */
#include "rom_ds_songs.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "bytes.h"

enum { LIST_SONGS, LIST_EFFECTS, LIST_BANKS, LIST_WAVES, LIST_PLAYERS };

static DsMusic music;
static uint8_t *store;

const DsMusic *rom_ds_songs(void) { return store ? &music : NULL; }

/* The archive, and where its files go: counted alone while `to` is NULL */
typedef struct {
	const uint8_t *sdat;
	uint32_t size;
	uint8_t *to;
	size_t bytes;
	bool whole;
} Copy;

static const uint8_t *info_of(const Copy *c) { return c->sdat + get32(c->sdat + 24); }

/* The archive's record `id` of one of its lists, as its place in them: 0 none */
static uint32_t record_at(const Copy *c, unsigned list, unsigned id) {
	return get32(info_of(c) + get32(info_of(c) + 8 + 4 * list) + 4 + 4 * id);
}

static const uint8_t *record(const Copy *c, unsigned list, unsigned id) { return info_of(c) + record_at(c, list, id); }

static const uint8_t *keep(Copy *c, unsigned file) {
	const uint8_t *row = c->sdat + get32(c->sdat + 32) + 12 + 16 * file;
	uint32_t at = get32(row), n = get32(row + 4);
	if (at > c->size || n > c->size - at) {
		c->whole = false;
		return NULL;
	}
	uint8_t *kept = c->to ? c->to + c->bytes : NULL;
	if (kept) memcpy(kept, c->sdat + at, n);
	c->bytes += (n + 3) & ~3u;
	return kept;
}

/* An instrument bank and its waves */
static DsBank keep_bank(Copy *c, unsigned bank) {
	const uint8_t *files = record(c, LIST_BANKS, bank);
	DsBank b = { .instruments = keep(c, get16(files)) };
	b.waves = keep(c, get16(record(c, LIST_WAVES, get16(files + 4))));
	return b;
}

/* Every song, and each instrument bank the first time a song names it; the
 * effects and theirs */
static void copy(Copy *c) {
	unsigned banks[2] = { 0 }, n = 0;
	c->bytes = 0;
	c->whole = true;
	for (unsigned i = 1; i <= BN5_DS_LAST_MUSIC && c->whole; ++i) {
		const uint8_t *row = record(c, LIST_SONGS, i);
		unsigned bank = get16(row + 4), b = 0;
		while (b < n && banks[b] != bank) ++b;
		if (b == n) {
			if (n == 2) { c->whole = false; return; }
			banks[n++] = bank;
			music.bank[b] = keep_bank(c, bank);
		}
		music.song[i].bank = (uint8_t)b;
		music.song[i].volume = row[6];
		music.song[i].sequence = keep(c, get16(row));
	}
	music.effects = keep(c, get16(record(c, LIST_EFFECTS, 0)));
	music.effect_bank = keep_bank(c, 0);
	for (unsigned i = 0; i < DS_SOUND_PLAYERS; ++i)
		music.most[i] = record_at(c, LIST_PLAYERS, i) ? record(c, LIST_PLAYERS, i)[0] : 0;
}

bool rom_ds_songs_keep(const uint8_t *sdat, uint32_t size) {
	Copy c = { .sdat = sdat, .size = size };
	free(store);
	store = NULL;
	copy(&c);
	if (!c.whole || !(c.to = malloc(c.bytes))) return false;
	copy(&c);
	store = c.to;
	return true;
}

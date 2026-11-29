/* archive.h. The profile keeps a nibble a chip id, a bit for each of its
 * codes as ChipInfo lists them (four at most, '*' among them). */
#include "archive.h"

#include "bn6_chips.h"
#include "chip_pool.h"
#include "chips.h"
#include "data.h"
#include "meta.h"
#include "save.h"

int archive_pack_of(int kinds) {
	return kinds >= ARCHIVE_STEP_3 ? 3 : kinds >= ARCHIVE_STEP_2 ? 2 : kinds >= ARCHIVE_STEP_1 ? 1 : 0;
}

int archive_next_step(int kinds) {
	return kinds < ARCHIVE_STEP_1 ? ARCHIVE_STEP_1 : kinds < ARCHIVE_STEP_2 ? ARCHIVE_STEP_2 : kinds < ARCHIVE_STEP_3 ? ARCHIVE_STEP_3 : 0;
}

int archive_whole_of(int ncodes) { return ncodes <= 0 ? 0 : (1 << (ncodes > 4 ? 4 : ncodes)) - 1; }

static bool in_range(int id) { return id > 0 && id < META_LIBRARY_IDS && id / 2 < ARCHIVE_BYTES; }

bool archive_takes(int id) { return in_range(id) && chip_pool_tier(id) >= 0 && archive_codes(id) > 0; }

int archive_codes(int id) {
	if (!in_range(id)) return 0;
	ChipInfo ci;
	chip_info(id, &ci);
	return ci.ncodes > 4 ? 4 : ci.ncodes;
}

int archive_mask(int id) { return in_range(id) ? profile.archive[id / 2] >> (id & 1) * 4 & 0xF : 0; }

int archive_slot(int id, int code) {
	if (!in_range(id) || code < 0 || code > 26) return -1;
	ChipInfo ci;
	chip_info(id, &ci);
	char c = code == 26 ? '*' : (char)('A' + code);
	for (int s = 0; s < ci.ncodes && s < 4; ++s)
		if (ci.codes[s] == c) return s;
	return -1;
}

bool archive_lacks(int id, int code) {
	int s = archive_slot(id, code);
	return s >= 0 && archive_takes(id) && !(archive_mask(id) >> s & 1);
}

int archive_left(int id) {
	int whole = archive_whole_of(archive_codes(id)), left = 0, have = archive_mask(id);
	for (int s = 0; s < 4; ++s) left += (whole >> s & 1) && !(have >> s & 1);
	return left;
}

bool archive_done(int id) { return archive_takes(id) && !archive_left(id); }

int archive_send(int id, int code) {
	if (!archive_lacks(id, code)) return ARCHIVE_NONE;
	profile.archive[id / 2] |= (uint8_t)(1 << (archive_slot(id, code) + (id & 1) * 4));
	return archive_left(id) ? ARCHIVE_SENT : ARCHIVE_KIND;
}

int archive_kinds(void) {
	int n = 0;
	for (int id = 1; in_range(id); ++id)
		if (profile.archive[id / 2] >> (id & 1) * 4 & 0xF) n += archive_done(id);
	return n;
}

int archive_pack(void) { return archive_pack_of(archive_kinds()); }

void archive_fill(int kinds) {
	for (int id = 1; in_range(id) && kinds > 0; ++id) {
		const uint8_t *rec = chips_record(id);
		if (!rec || rec[BN6_CHIP_LIBRARY_TYPE] != 0 || !archive_takes(id) || archive_done(id)) continue;
		profile.archive[id / 2] |= (uint8_t)(archive_whole_of(archive_codes(id)) << (id & 1) * 4);
		--kinds;
	}
}

/* (its own stream, so the layer's draws stay as they were) */
static uint32_t next(uint32_t *s) {
	*s ^= *s << 13;
	*s ^= *s >> 17;
	*s ^= *s << 5;
	return *s;
}

static bool standard(int id) {
	const uint8_t *rec = chips_record(id);
	return rec && rec[BN6_CHIP_LIBRARY_TYPE] == 0 && archive_done(id);
}

int archive_pack_pick(uint32_t seed, int *ids, int most) {
	static int pool[META_LIBRARY_IDS];
	int n = 0, got = 0;
	for (int id = 1; in_range(id); ++id)
		if (profile.archive[id / 2] >> (id & 1) * 4 & 0xF && standard(id)) pool[n++] = id;
	uint32_t s = seed ^ 0xA2C41BE5u;
	if (!s) s = 0x9E3779B9u;
	while (got < most && n > 0) {
		int k = (int)(next(&s) % (uint32_t)n);
		ids[got++] = pool[k];
		pool[k] = pool[--n];
	}
	return got;
}

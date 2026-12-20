/* One copy per missing code. Keep the active partner's next meal in the
 * Pack without picking or feeding anything on the player's behalf.
 * docs/game/meta/archive.md */
#include "archive_batch.h"

#include "archive.h"
#include "bn6.h"
#include "chips.h"
#include "den.h"
#include "gamecall.h"
#include "pack_spares.h"
#include "save.h"

_Static_assert(CHIPS_IDS <= sizeof ((ArchiveBatch *)0)->give, "Archive inventory too small");

/* A spare the lab already knows, or any copy past the one it can take,
 * can feed a partner without costing the lab a code. */
static void inventory(ArchiveBatch *b, bool hungry) {
	for (int id = 1; id < CHIPS_IDS; ++id) {
		const uint8_t *rec = chips_record(id);
		for (int s = 0; rec && s < 4; ++s) {
			int code = rec[BN6_CHIP_CODES + s];
			if (code > 26) continue;
			int copies = pack_spare(id, code);
			if (!copies) continue;
			if (archive_lacks(id, code)) {
				b->give[id] |= 1u << s;
				++b->count;
				--copies;
			}
			if (hungry && copies && den_edible(id)) b->extra[id == b->favorite] += copies;
		}
	}
}

/* Reserve preferred chips first. Among equally filling chips use the
 * extras first, then hold back only the missing codes still needed. */
static int reserve(ArchiveBatch *b, int need, bool preferred) {
	int value = preferred ? 2 : 1;
	int n = (need + value - 1) / value;
	if (n > b->extra[preferred]) n = b->extra[preferred];
	b->kept += n;
	need -= value * n;
	for (int id = CHIPS_IDS - 1; id && need > 0; --id) {
		if (!b->give[id] || (id == b->favorite) != preferred || !den_edible(id)) continue;
		for (int bit = 8; bit && need > 0; bit >>= 1) {
			if (!(b->give[id] & bit)) continue;
			b->give[id] &= ~bit;
			b->hold[id] |= bit;
			--b->count;
			++b->kept;
			need -= value;
		}
	}
	return need;
}

void archive_plan(ArchiveBatch *b) {
	*b = (ArchiveBatch){ 0 };
	int ai = partner_run()->active;
	int goal = partner_current() ? den_goal(ai) : 0;
	int need = goal && !partner_learned(ai, goal) ? partner_food(goal) - profile.growth[ai].food : 0;
	if (need > 0) b->favorite = den_favorite(ai);
	inventory(b, need > 0);
	if (need > 0) need = reserve(b, need, true);
	if (need > 0) reserve(b, need, false);
}

/* The individual menu still shows the kinds nearest completion first. */
static bool before(ArchivePick a, ArchivePick b) {
	return a.left != b.left ? a.left < b.left : a.id < b.id;
}

static void insert_pick(ArchiveOffers *list, ArchivePick o) {
	int k = list->n;
	if (k < ARCHIVE_LISTED) ++list->n;
	else if (before(o, list->pick[k - 1])) --k;
	else return;
	for (; k && before(o, list->pick[k - 1]); --k) list->pick[k] = list->pick[k - 1];
	list->pick[k] = o;
}

void archive_offers(ArchiveOffers *list) {
	ArchiveBatch b;
	archive_plan(&b);
	*list = (ArchiveOffers){ .send = b.count, .kept = b.kept };
	for (int id = 1; id < CHIPS_IDS; ++id) {
		unsigned choices = b.give[id] | b.hold[id];
		if (!choices) continue;
		const uint8_t *rec = chips_record(id);
		uint8_t left = (uint8_t)archive_left(id);
		for (int s = 0; s < 4; ++s)
			if (choices & (1u << s))
				insert_pick(list, (ArchivePick){ id, rec[BN6_CHIP_CODES + s], left, (b.hold[id] & (1u << s)) != 0 });
	}
}

int archive_take_one(int id, int code) {
	int spare = pack_spare(id, code);
	if (!spare || !archive_lacks(id, code) || !game_call_ret(BN6_TAKE_CHIPS, id, code, 1, NULL) ||
	    pack_spare(id, code) != spare - 1) return ARCHIVE_NONE;
	return archive_send(id, code);
}

ArchiveReport archive_collect(int expected) {
	ArchiveBatch b;
	archive_plan(&b);
	ArchiveReport r = { .kept = (uint8_t)b.kept, .family = partner_run()->active };
	if (expected >= 0 && b.count != expected) return r;
	for (int id = 1; id < CHIPS_IDS; ++id) {
		if (!b.give[id]) continue;
		const uint8_t *rec = chips_record(id);
		for (int s = 0; s < 4; ++s) {
			if (!(b.give[id] & (1u << s))) continue;
			int sent = archive_take_one(id, rec[BN6_CHIP_CODES + s]);
			if (!sent) continue;
			++r.sent;
			if (sent == ARCHIVE_KIND) {
				if (r.filled < ARCHIVE_NAMED) r.name[r.filled] = (uint16_t)id;
				++r.filled;
			}
		}
	}
	r.kinds = (uint16_t)archive_kinds();
	return r;
}

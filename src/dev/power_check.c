/* power_check.h. */
#include "power_check.h"

#include <stdint.h>
#include <string.h>

#include "bn6.h"
#include "bytes.h"
#include "chip_power.h"
#include "chips.h"
#include "emu.h"
#include "gamecall.h"
#include "xchips_shown.h"

/* BN6's pseudo-chips of the Crosses' charge attacks: no PET lists one, and
 * their number is the Cross's level's, which the PET does not know */
#define CHARGE_FIRST 400
#define CHARGE_LAST 410

/* BN6's limits on a best time in frames, ten seconds and two more a step (BN6_NAVI_TIME_STEPS) */
#define LIMIT_FIRST 600
#define LIMIT_STEP 120
#define NO_TIME 0xFFFF

static struct { int checked, wrong, first; char ours[12], theirs[12]; } C;

/* BN6's word for chip `id`, as a card writes it ("" none); false where its routine never ran */
static bool bn6_word(int id, char *out, size_t n) {
	uint32_t got[2];
	if (!game_call_ret(BN6_PACK_POWER, (uint32_t)id, 0, 0, got)) return false;
	if (got[1]) snprintf(out, n, "???");
	else if (got[0] == BN6_SORT_NO_POWER) out[0] = 0;
	else snprintf(out, n, "%u", (unsigned)got[0]);
	return true;
}

static void compare(int id) {
	char ours[12], theirs[12], name[ROM_NAME];
	if (!bn6_word(id, theirs, sizeof theirs)) return;
	chip_power_words(id, ours, sizeof ours);
	++C.checked;
	if (!strcmp(ours, theirs)) return;
	chips_name(id, name, sizeof name);
	printf("power check: %d %s \"%s\", BN6's \"%s\"\n", id, name, ours, theirs);
	if (C.wrong++) return;
	C.first = id;
	memcpy(C.ours, ours, sizeof ours);
	memcpy(C.theirs, theirs, sizeof theirs);
}

/* BN6's Navi chips SP, where MegaMan's best time against every Navi is `frames` */
static void compare_timed(unsigned frames) {
	uint8_t times[2 * BN6_NAVI_POWER_ROWS];
	for (int i = 0; i < BN6_NAVI_POWER_ROWS; ++i) put16(times + 2 * i, (uint16_t)frames);
	emu_write(BN6_NAVI_TIMES, times, sizeof times);
	xchips_shown_see();
	for (int id = 1; id < CHIPS_BN6_RECORDS; ++id) {
		const uint8_t *rec = chips_record(id);
		int row = rec ? get16(rec + BN6_CHIP_ATTACK_POWER) - BN6_NAVI_POWER_FIRST : -1;
		if (row >= 0 && row < BN6_NAVI_POWER_ROWS) compare(id);
	}
}

void power_check(void) {
	memset(&C, 0, sizeof C);
	for (int id = 1; id < CHIPS_IDS; ++id)
		if (id < CHARGE_FIRST || id > CHARGE_LAST) compare(id);
	/* on each limit and a frame past it, then at no time at all and at none kept; the save's own times put back */
	uint8_t kept[2 * BN6_NAVI_POWER_ROWS];
	emu_read_bytes(BN6_NAVI_TIMES, kept, sizeof kept);
	for (unsigned step = 0; step < BN6_NAVI_TIME_STEP_COUNT; ++step) {
		compare_timed(LIMIT_FIRST + LIMIT_STEP * step);
		compare_timed(LIMIT_FIRST + LIMIT_STEP * step + 1);
	}
	compare_timed(0);
	compare_timed(NO_TIME);
	emu_write(BN6_NAVI_TIMES, kept, sizeof kept);
	xchips_shown_see();
	printf("power check: %d powers, %d wrong\n", C.checked, C.wrong);
}

void power_check_describe(FILE *f) {
	if (!C.checked) return;
	fprintf(f, "powerschecked %d\npowerswrong %d\n", C.checked, C.wrong);
	if (C.wrong) fprintf(f, "powerwrong %d %s %s\n", C.first, C.ours[0] ? C.ours : "none", C.theirs[0] ? C.theirs : "none");
}

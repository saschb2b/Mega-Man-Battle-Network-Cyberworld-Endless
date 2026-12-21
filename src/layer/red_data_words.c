/* Red Data's offer and answers, in the game's own chat box. */
#include "scripts.h"

#include <stdio.h>

#include "bn6_map.h"
#include "data.h"
#include "script_kit.h"
#include "shop.h"

/* Script numbers in red_data_words, starting at the NPC's script 0. */
enum { START, LEAVE, WIN, FIGHT, SPEND, READY, BARE, HELD };

/* Leave is first. B goes there too, including with an Untrap held.
 * Pack the options on the last line so the wager stays in view. */
static void offer(TextArchive *t, const char *prize, int risk, int spend) {
	static const char *const labels[] = { "Leave ", "Risk ", "Untrap" };
	int n = spend >= 0 ? 3 : 2;
	ta_open(t);
	ta_text(t, prize);
	ta_text(t, "\n50% chip,50% viruses\n");
	for (int k = 0; k < n; ++k) {
		int lr = ((k + n - 1) % n) << 4 | (k + 1) % n;
		uint8_t opt[] = { 0xEB, 0, (uint8_t)lr, (uint8_t)(k * 0x11), 0xEC, 0, 1 };
		ta_bytes(t, opt, sizeof opt);
		ta_text(t, labels[k]);
	}
	int to[] = { LEAVE, risk, spend };
	ta_choose(t, to, n, LEAVE);
}

/* Check the live SubChip flag first, before looking in the Pack. A PET
 * activation already spent the item. A held one costs one only on Untrap.
 * Both go straight to the same prize as a successful risk. */
uint32_t red_data_words(int chip, int code, int taken, int trap, bool trapped) {
	static TextArchive a;
	ChipInfo ci;
	chip_info(chip, &ci);
	char prize[48];
	snprintf(prize, sizeof prize, "Red Data! %s %c", ci.name, code == 26 ? '*' : 'A' + code);
	ta_begin(&a);
	ta_script(&a);
	ta_if_flag(&a, BN6_FLAG_UNTRAP, READY);
	const uint8_t stock[] = { 0xEF, 0x07, SUB_UNTRAP, 1, HELD, HELD, BARE };
	ta_bytes(&a, stock, sizeof stock);
	ta_closing(&a);
	ta_script(&a);
	ta_flag_set(&a, taken);
	ta_give_chip(&a, chip, code, 1);
	bool first = true;
	ta_got_chip(&a, ci.name, code, &first);
	ta_end(&a);
	ta_script(&a);
	ta_flag_set(&a, taken);
	ta_flag_set(&a, trap);
	ta_page(&a, FACE_MEGAMAN, "It's a trap,Lan!\nViruses!!", true);
	ta_end(&a);
	ta_script(&a);
	static const uint8_t take[] = { 0xF4, 0x01, SUB_UNTRAP, 1 };
	ta_bytes(&a, take, sizeof take);
	ta_jump(&a, WIN);
	ta_script(&a);
	ta_flag_clear(&a, BN6_FLAG_UNTRAP);
	ta_jump(&a, WIN);
	ta_script(&a);
	offer(&a, prize, trapped ? FIGHT : WIN, -1);
	ta_script(&a);
	offer(&a, prize, trapped ? FIGHT : WIN, SPEND);
	return ta_commit(&a);
}

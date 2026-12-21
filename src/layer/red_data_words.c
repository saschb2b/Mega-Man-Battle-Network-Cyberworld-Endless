/* Red Data's offer and answers, in the game's own chat box. */
#include "scripts.h"

#include "bn6_map.h"
#include "data.h"
#include "script_kit.h"
#include "shop.h"

/* Script numbers in red_data_words, starting at the NPC's script 0. */
enum { START, LEAVE, WIN, FIGHT, SPEND, READY, BARE, HELD };

/* Put the odds on the action. The chip stays hidden until the receipt.
 * Leave is first. B goes there too, even from the Untrap row. */
static void offer(TextArchive *t, int risk, bool held) {
	static const char *const labels[] = { "Leave it", "Open (50% trap)", "Use Untrap (safe)" };
	int to[] = { LEAVE, risk, SPEND };
	int n = held ? 3 : 2;
	ta_open(t);
	if (!held) ta_text(t, "Red Data\n");
	ta_options(t, labels, n);
	ta_choose(t, to, n, LEAVE);
}

/* Check the live SubChip flag first, before looking in the Pack. A PET
 * activation already spent the item. A held one costs one only on Untrap.
 * Both go straight to the same prize as a successful risk. */
uint32_t red_data_words(int chip, int code, int taken, int trap, bool trapped) {
	static TextArchive a;
	ChipInfo ci;
	chip_info(chip, &ci);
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
	offer(&a, trapped ? FIGHT : WIN, false);
	ta_script(&a);
	offer(&a, trapped ? FIGHT : WIN, true);
	return ta_commit(&a);
}

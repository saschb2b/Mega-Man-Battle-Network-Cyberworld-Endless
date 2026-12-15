/* One packet per transmitter, independent of the radio sample and of
 * what the player mutates in the folder after arriving. The preview
 * and all three awards read the same rolls. */
#include "layer_objs.h"

#include "chip_pool.h"
#include "data.h"
#include "game.h"
#include "loot.h"
#include "run.h"
#include "script_kit.h"

static void packets(LayerObjs *out) {
	/* Draw without replacement. Only base-game Standard chips can be
	 * on a line. A second game's ROM can come and go on CONTINUE. */
	short deck[512];
	int n = chip_pool_list(CHIP_NET_BN6, deck, 512), left = 0;
	for (int i = 0; i < n; ++i)
		if (chip_standard(deck[i])) deck[left++] = deck[i];
	for (int k = 0; k < 3 && left; ++k) {
		int at = rng_range(0, left - 1), id = deck[at];
		deck[at] = deck[--left];
		ChipInfo ci;
		chip_info(id, &ci);
		char c = loot_folder_code(id, true);
		if (!c) c = ci.ncodes ? ci.codes[rng_range(0, ci.ncodes - 1)] : '*';
		out->radio[k].id = id;
		out->radio[k].code = c == '*' ? 26 : c - 'A';
	}
}

void crosstalk_prizes(LayerObjs *out, TextArchive *text) {
	uint32_t was = rng_state();
	rng_seed((run.layer_seed & ~3u) ^ 0x52414449u);
	packets(out);
	rng_restore(was);
	for (int skip = 0; skip < 3; ++skip) {
		out->radio[skip].prize = ta_script(text);
		bool first = true;
		for (int k = 0; k < 3; ++k) {
			if (k == skip) continue;
			int id = out->radio[k].id, code = out->radio[k].code;
			ChipInfo ci;
			chip_info(id, &ci);
			ta_give_chip(text, id, code, 1);
			ta_got_chip(text, ci.name, code, &first);
		}
		ta_flag_set(text, LAYER_SERVER_TAKEN_FLAG);
		ta_end(text);
	}
}

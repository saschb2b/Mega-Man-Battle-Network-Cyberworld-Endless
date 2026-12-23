/* layer_objs.h's NaviCust programs a layer holds beside its guardian's
 * draft (docs/game/navicust.md, 2), where the run already takes a risk: one
 * in a blue Mystery Data on each of the Undernet's layers, as BN6 hides its
 * own, and one beside a Server's three chips. */
#include "layer_objs.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_shop.h"
#include "debug.h"
#include "navicust.h"
#include "run.h"

/* One that fits beside those MegaMan has, on the board as the layer finds
 * it, of the tier `deeper` layers on. */
static NaviProgram one_found(int deeper) {
	int have = 0, w, h;
	while (have < (int)sizeof run.programs && run.programs[have]) ++have;
	navicust_board((run.depth > 6) + (run.depth > 12), &w, &h);
	return navicust_find(run.depth + deeper, run.programs, have, w, h);
}

bool layer_hides_program(int kind, int biome) { return kind == LAYER_UNDERNET || (kind == LAYER_NORMAL && biome == BIOME_UNDERNET); }

/* (the least of them, the last placed: the farthest detour's stays the best,
 * net_gen.c) */
int layer_program_md(const int taken[LAYER_FINDS], int others) {
	int least = -1, spare = 0;
	for (int i = 0, k = 0; i < layer.nobj && k < 16; ++i) {
		const NetObj *o = &layer.obj[i];
		if (o->type != OBJ_MYSTERY) continue;
		++k;
		bool had = o->param < 1 || o->param == MD_PURPLE;
		for (int t = 0; t < LAYER_FINDS; ++t) had |= taken[t] == i;
		if (had) continue;
		++spare;
		if (least < 0 || o->param <= layer.obj[least].param) least = i;
	}
	return spare > others ? least : -1;
}

void layer_program_put(MysteryData *m) {
	NaviProgram p = one_found(0);
	if (!p.program) return;
	int item = BN6_PROGRAM_ITEMS + p.program * 4;
	const uint8_t c[8] = { MD_KIND_PROGRAM, 0x20, 0xFF, p.color, (uint8_t)item, (uint8_t)(item >> 8), 0, 0 };
	memcpy(m->content, c, 8);
	if (emu_debug_on()) fprintf(stderr, "program: %d (colour %d) in the Mystery Data at %d %d\n", p.program, p.color, m->x, m->y);
}

void layer_program_server(ScriptsVault *v, const ShopItem *vendor, int n) {
	/* (none the layer's vendor lists: there it costs BugFrags alone) */
	for (int tries = 0; tries < 8; ++tries) {
		NaviProgram p = one_found(2);
		bool sold = false;
		for (int k = 0; k < n; ++k) sold |= vendor[k].kind == BN6_SHOP_KIND_PROGRAM && vendor[k].id / 4 == p.program;
		if (sold) continue;
		v->program = p.program;
		v->color = p.color;
		break;
	}
	if (emu_debug_on()) fprintf(stderr, "server: program %d (colour %d)\n", v->program, v->color);
}

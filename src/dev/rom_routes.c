/* Source records, the catalogues after installation, and what the
 * director actually puts on ordinary layers. docs/multirom/status.md. */
#include "rom_routes.h"

#ifndef __PSP__

#include <stdlib.h>

#include "bn4.h"
#include "bn5.h"
#include "bn6.h"
#include "chip_pool.h"
#include "chips.h"
#include "darkchips.h"
#include "director_layer.h"
#include "director_state.h"
#include "loot.h"
#include "net.h"
#include "rom.h"
#include "run.h"
#include "xchips.h"
#include "xchips_registry.h"

/* How a run comes by a chip no find holds for its darkness: 1 a dark win, 2
 * a flame, 0 for any other (docs/game/meta/darkchips.md) */
static int dark_route(int id) {
	if (!id || !(xreg4_dark(id) || xchips_for_dark(id))) return 0;
	for (int k = DARK_KINDS; k < DARK_TOTAL; ++k)
		if (dark_chip_id(k) == id) return 2;
	return 1;
}

/* Include blank rows, shared names, pseudo-chips and all advances. Keep
 * the source class separate from the run's potentially different one. */
static void source(FILE *out, int game, const uint8_t *base, int count) {
	for (int i = 0; i < count; ++i) {
		const uint8_t *row = base + BN6_CHIP_RECORD_SIZE * i;
		int cls = row[game == 4 ? BN4_CHIP_CLASS : BN6_CHIP_LIBRARY_TYPE];
		int codes = 0, id = i, how = -1;
		for (int k = 0; k < 4; ++k) codes += row[BN6_CHIP_CODES + k] <= 26;
		if (game == 4) {
			const XChipReg4 *r = xreg4_of(i);
			id = r ? r->bn6 : xchips_bn4_paid(i);
			if (r) how = r->how;
		} else if (game == 5) {
			const XChipReg *r = xreg_of_bn5(i);
			id = r ? r->bn6 : xchips_bn6_of(i);
			if (r) how = r->how;
		}
		fprintf(out, "@chip %d %d %d %d %d %d %d\n", game, i, cls, codes, id, how, dark_route(id));
	}
}

static void catalogues(FILE *out) {
	source(out, 6, R.data + R.layout->chip_data, CHIPS_BN6_RECORDS);
	source(out, 5, XR[XROM_BN5_DS_US].data + BN5_CHIP_RECORDS, BN5_CHIPS);
	source(out, 4, XR[XROM_BN4_RED_SUN_US].data + (BN4_CHIP_RECORDS - 0x08000000u), BN4_CHIP_COUNT);
	for (int net = 0; net < CHIP_NETS; ++net) {
		short pool[XREG_IDS];
		int count = chip_pool_list(net, pool, XREG_IDS);
		for (int i = 0; i < count; ++i) fprintf(out, "@pool %d %d %d\n", net, pool[i], chip_pool_tier(pool[i]));
	}
}

/* Read the built objects. A layer without a dealer still rolls stock,
 * which nobody can buy. Count only a shop with a script on the map. */
static void placed(FILE *out) {
	const LayerObjs *o = &D.objs;
	fprintf(out, "@layer %u %d %d %d %d %d %d %d\n", run.seed, run.depth, D.layer_tiles,
		run.biome, loot_older_share ? loot_older_net : 0, loot_older_share, D.next.xrecord != 0, o->guardian.navi);
	for (int i = 0; i < o->nmd; ++i)
		if (o->md_find[i] >> 16 == 1) fprintf(out, "@md %u\n", o->md_find[i] & 0xFFFFu);
	if (o->script_of[OBJ_SHOP] >= 0)
		for (int i = 0; i < o->ndealer; ++i)
			if (o->dealer[i].kind == 2) fprintf(out, "@shop %d\n", o->dealer[i].id);
	if (o->dark_flame >= 0 && D.dark_kind >= 0) fprintf(out, "@flame %d\n", dark_chip_id(D.dark_kind));
	for (int i = 0; i < D.next.nfoes; ++i) fprintf(out, "@foe %d\n", D.next.foes[i].id);
}

bool rom_routes(FILE *out) {
	const char *arg = getenv("CYBERWORLD_CENSUS_RUNS");
	if (!arg) return true;
	char *end;
	long runs = strtol(arg, &end, 10);
	if (runs < 1 || runs > 10000) return false;
	long first = 0;
	if (*end == ',') first = strtol(end + 1, &end, 10);
	if (*end || first < 0 || first > 10000) return false;
	catalogues(out);
	for (long i = first; i < first + runs; ++i) {
		run_new(0xEC0A0000u + (uint32_t)i * 7919u);
		run.mode = RUN_ENDLESS;
		for (int depth = 1; depth <= CYCLE_LAYERS; ++depth) {
			run.depth = depth;
			run.side_kind = LAYER_NORMAL;
			if (!new_layer()) {
				fprintf(stderr, "rom census: cannot build seed %u depth %d area %d\n", run.seed, depth, D.layer_tiles);
				return false;
			}
			placed(out);
		}
	}
	return true;
}

#endif

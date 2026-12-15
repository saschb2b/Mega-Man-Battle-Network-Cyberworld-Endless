/* One snapshot on arrival. The two low bits of this layer's seed
 * remember the wiring, even on a different machine. The three unused
 * Mystery Data flags here remember the committed line, and the unused
 * Server flags the fight and award. No new save fields. */
#include "crosstalk.h"

#include <string.h>

#include "bn6_fields.h"
#include "cinema.h"
#include "crosstalk_state.h"
#include "data.h"
#include "director.h"
#include "director_hold.h"
#include "director_layer.h"
#include "director_state.h"
#include "flags.h"
#include "encounter.h"
#include "group_pool.h"
#include "netmap.h"
#include "radio_music.h"
#include "save.h"
#include "talk.h"

Radio CT;

void crosstalk_stop(void) {
	if (CT.here) {
		radio_phone_close();
		radio_music(0);
		emu_encounters_hold(false);
	}
	memset(&CT, 0, sizeof CT);
	radio_field_reset();
}

void crosstalk_begin(void) {
	crosstalk_stop();
	if (run.side_kind != LAYER_CROSSTALK) return;
	CT.here = true;
	CT.shift = (int)(run.layer_seed & 3u) % 3;
	CT.chosen = -1;
	CT.cursor = 2;
	emu_encounters_hold(true);
	const GroupFam *pool;
	group_pool(&pool);
	if (!radio_trio(run.depth, run.layer_seed, &CT.trio)) return;
	for (int i = 0; i < 3; ++i) {
		flag_clear(MAPSLOT_MD_FLAG + i);
		enemy_name(pool[CT.trio.fam[i]].ver[CT.trio.ver[i]].id, CT.names[i], sizeof CT.names[i]);
	}
}

/* The layer is built before CONTINUE restores its map flags. Restore
 * the crossing before the first frame, even under the area card. */
void crosstalk_resume(void) {
	if (!CT.here) return;
	for (int i = 0; i < 3; ++i)
		if (flag_get(MAPSLOT_MD_FLAG + i)) {
			CT.chosen = i;
			CT.built = 256;
		}
}

bool crosstalk_shut(void) {
	return CT.here && CT.trio.n && !flag_get(LAYER_SERVER_TAKEN_FLAG);
}

static void intercept(void) {
	const GroupFam *pool;
	group_pool(&pool);
	GroupFill g = { 0 };
	for (int i = 0; i < 3; ++i) {
		if (i == radio_foe(CT.chosen)) continue;
		g.fam[g.n] = CT.trio.fam[i];
		g.ver[g.n++] = CT.trio.ver[i];
	}
	Encounter e = { .biome = run.biome, .held = true, .from_biome = -1, .from_pick = -1 };
	group_place(pool, &g, &e);
	radio_music(0);
	radio_phone_close();
	set_encounter(&e, true);
	D.challenge = true;
}

void crosstalk_over(bool won) {
	if (won) flag_set(LAYER_SERVER_WON_FLAG);
}

static bool free_on_bank(void) {
	return !D.warping && !D.challenge && !D.area_card && !D.beat[0] && !cinema_busy() &&
		!emu_battle_forcing() && hold_save_ok();
}

static void crossing(void) {
	int x, y;
	if (!netmap_panel(bn6_player_x(), bn6_player_y(), &x, &y)) return;
	if (CT.chosen < 0) {
		if (y <= layer.rooms[0].y) CT.up = true;
		return;
	}
	if (flag_get(LAYER_SERVER_TAKEN_FLAG)) return;
	if (flag_get(LAYER_SERVER_WON_FLAG)) {
		D.checkpoint = true;
		talk_script(D.objs.archive, D.objs.radio[CT.chosen].prize);
	} else if (y < layer.rooms[1].y + layer.rooms[1].h) intercept();
}

void crosstalk_update(void) {
	if (!CT.here) return;
	radio_phone_update();
	if (CT.chosen >= 0 && CT.built < 256) CT.built += 8;
	if (CT.trio.n && free_on_bank()) crossing();
	if (!D.challenge) radio_music(CT.chosen < 0 ? 7 : 7 ^ (1 << CT.chosen));
	radio_field_update();
}

bool director_radio_shown(void) { return CT.up; }

void crosstalk_describe(FILE *f) {
	if (!CT.here) return;
	fprintf(f, "wiring %d\nbridge %d\ntransmitted %s\nintercept %s\nradiochoice %d\n", CT.shift + 1, CT.chosen + 1,
		flag_get(LAYER_SERVER_TAKEN_FLAG) ? "yes" : "no", flag_get(LAYER_SERVER_WON_FLAG) ? "won" : D.challenge ? "fighting" : "waiting", CT.cursor + 1);
	for (int i = 0; i < 3; ++i)
		fprintf(f, "signal%d %d %d %s\n", i + 1, D.objs.radio[i].id, D.objs.radio[i].code, CT.names[radio_foe(i)]);
}

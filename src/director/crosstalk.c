/* A circuit with two guarded relays. Its three choices, each relay's
 * win, the combined fight and the award live in the layer's map flags.
 * No part of a checkpoint needs a live network. */
#include "crosstalk.h"

#include <string.h>

#include "audio.h"
#include "battle_data.h"
#include "bn6_fields.h"
#include "cinema.h"
#include "crosstalk_state.h"
#include "data.h"
#include "director.h"
#include "director_hold.h"
#include "director_layer.h"
#include "director_state.h"
#include "encounter.h"
#include "flags.h"
#include "fork_words.h"
#include "group_pool.h"
#include "net_crosstalk.h"
#include "netmap.h"
#include "radio_music.h"
#include "save.h"
#include "talk.h"

Radio CT;

void crosstalk_stop(void) {
	if (CT.here) {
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
	CT.cursor = -1;
	emu_encounters_hold(true);
	for (int flag = RADIO_CUT_FLAG; flag <= RADIO_GATE_FLAG; ++flag) flag_clear(flag);
	const GroupFam *pool;
	group_pool(&pool);
	if (!radio_groups(run.depth, run.layer_seed, &CT.trio, CT.packs)) {
		CT.trio.n = 0;
		flag_set(RADIO_GATE_FLAG);
		return;
	}
	for (int i = 0; i < 3; ++i) {
		const GroupFam *f = &pool[CT.trio.fam[i]];
		int v = CT.trio.ver[i];
		enemy_name(f->ver[v].id, CT.names[i], sizeof CT.names[i]);
		CT.known[i] = (battle_data_versions(f->family) & (1u << v)) != 0;
	}
}

/* The layer is built before CONTINUE restores its map flags. */
void crosstalk_resume(void) {
	if (!CT.here) return;
	for (int i = 0; i < 3; ++i) if (flag_get(RADIO_CUT_FLAG + i)) CT.chosen = i;
	for (int i = 0; i < 2; ++i) if (flag_get(RADIO_RELAY_FLAG + i)) CT.relays |= 1 << i;
	if (CT.relays == 3) CT.built = 256;
}

bool crosstalk_shut(void) {
	return CT.here && CT.trio.n && !flag_get(LAYER_SERVER_TAKEN_FLAG);
}

int crosstalk_pending(void) { return CT.here && CT.trio.n ? 3 ^ CT.relays : 0; }

static int distance_to(int room) {
	const Room *r = &layer.rooms[room];
	int x, y;
	netmap_world(r->ax, r->ay, &x, &y);
	int dx = bn6_player_x() - x, dy = bn6_player_y() - y;
	return dx * dx + dy * dy;
}

/* Three adjacent diamonds along the near lip of the starting island. */
void radio_pad(int i, int *x, int *y) {
	*x = layer.rooms[CT_HUB].ax + i;
	*y = layer.rooms[CT_HUB].ay + 2 - i;
}

static void pads(void) {
	int closest = -1, near = 23 * 23;
	for (int i = 0; i < 3; ++i) {
		int x, y, wx, wy;
		radio_pad(i, &x, &y);
		netmap_world(x, y, &wx, &wy);
		int dx = bn6_player_x() - wx, dy = bn6_player_y() - wy;
		int d = dx * dx + dy * dy;
		if (d < near) { closest = i; near = d; }
	}
	if (CT.cursor != closest) CT.moved = CT.frame;
	CT.cursor = closest;
}

/* The starting island and then the nearest live relay, for the map,
 * the arrow and the test walker. */
bool crosstalk_goal(int *x, int *y) {
	int pending = crosstalk_pending();
	if (!pending) return false;
	if (CT.chosen < 0) { radio_pad(1, x, y); return true; }
	int k = pending == 2 || (pending == 3 && distance_to(CT_EAST) < distance_to(CT_WEST));
	const Room *r = &layer.rooms[CT_WEST + k];
	*x = r->ax;
	*y = r->ay;
	return true;
}

static GroupFill combined(void) {
	GroupFill g = { 0 };
	for (int i = 0; i < 3; ++i) {
		if (i == radio_foe(CT.chosen)) continue;
		g.fam[g.n] = CT.trio.fam[i];
		g.ver[g.n++] = CT.trio.ver[i];
	}
	return g;
}

static void intercept(int fight) {
	const GroupFam *pool;
	group_pool(&pool);
	CT.fight = fight;
	GroupFill g = fight == 3 ? combined() : CT.packs[radio_foe((CT.chosen + fight) % 3)];
	Encounter e = { .biome = run.biome, .held = true, .from_biome = -1, .from_pick = -1 };
	group_place(pool, &g, &e);
	radio_music(0);
	set_encounter(&e, true);
	emu_battle_unpaid();  /* both chips together, once, on the far bank */
	D.challenge = true;
}

void crosstalk_over(bool won) {
	if (!CT.fight) return;
	emu_battle_unwatch();
	if (!won) { CT.fight = 0; return; }
	if (CT.fight == 3) flag_set(LAYER_SERVER_WON_FLAG);
	else {
		int i = CT.fight - 1;
		CT.relays |= 1 << i;
		flag_set(RADIO_RELAY_FLAG + i);
		if (CT.relays == 3) flag_set(RADIO_GATE_FLAG);
		CT.note = CT.fight;
	}
	CT.fight = 0;
	D.checkpoint = true;
}

static void crossing(void) {
	if (CT.chosen < 0) { pads(); return; }
	if (CT.note) {
		if (talk_start(fork_radio_clear(CT.note - 1, CT.relays), FACE_MEGAMAN)) CT.note = 0;
		return;
	}
	if (flag_get(LAYER_SERVER_TAKEN_FLAG)) return;
	if (flag_get(LAYER_SERVER_WON_FLAG)) {
		if (talk_script(D.objs.archive, D.objs.radio[CT.chosen].prize)) D.checkpoint = true;
		return;
	}
	if (CT.relays != 3) {
		for (int i = 0; i < 2; ++i)
			if (!(CT.relays & (1 << i)) && distance_to(CT_WEST + i) <= 44 * 44) { intercept(i + 1); return; }
		return;
	}
	int x, y;
	const Room *r = &layer.rooms[CT_EXIT];
	if (netmap_panel(bn6_player_x(), bn6_player_y(), &x, &y) && x >= r->x && x < r->x + r->w && y < r->y + r->h) intercept(3);
}

void crosstalk_update(void) {
	if (!CT.here) return;
	++CT.frame;
	if (CT.go) --CT.go;
	CT.field = CT.trio.n && !D.warping && !D.challenge && !D.area_card && !D.beat[0] && !cinema_busy() &&
		!emu_battle_forcing() && hold_save_ok();
	if (CT.field) crossing();
	if (!D.challenge) radio_music(CT.chosen < 0 ? 7 : 7 ^ (1 << CT.chosen));
	radio_field_update();
}

bool director_radio_at(void) {
	return CT.field && CT.chosen < 0 && CT.cursor >= 0 && !D.map_shown;
}

/* Only a fresh press cuts the line. Walking across a pad with the
 * button held leaves it alone, and MegaMan can still listen there. */
bool director_radio_action(bool cut, bool listen) {
	if ((!cut && !listen) || !director_radio_at()) return false;
	if (listen) talk_start(fork_radio_read(CT.cursor), FACE_MEGAMAN);
	else {
		CT.chosen = CT.cursor;
		flag_set(RADIO_CUT_FLAG + CT.chosen);
		D.checkpoint = true;
		CT.go = 24;
		audio_sfx(SFX_CONFIRM);
	}
	return true;
}

void crosstalk_describe(FILE *f) {
	if (!CT.here) return;
	fprintf(f, "wiring %d\nbridge %d\ntransmitted %s\nintercept %s\nradiochoice %d\n", CT.shift + 1, CT.chosen + 1,
		flag_get(LAYER_SERVER_TAKEN_FLAG) ? "yes" : "no", flag_get(LAYER_SERVER_WON_FLAG) ? "won" : D.challenge ? "fighting" : "waiting", CT.cursor + 1);
	fprintf(f, "relays %d\nradiofight %d\n", CT.relays, CT.fight);
	for (int i = 0; i < 3; ++i)
		fprintf(f, "signal%d %d %d %s\n", i + 1, D.objs.radio[i].id, D.objs.radio[i].code, CT.names[radio_foe(i)]);
}

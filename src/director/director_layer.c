/* Layers made and entered: the area a layer is drawn in and its host map,
 * its song, its flags, the run's start in the town and the layer's start,
 * the label the map shows and the next random battle's roll. */
#include "director_layer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bass_field.h"
#include "boss.h"
#include "cinema.h"
#include "darkbn6.h"
#include "darkchips.h"
#include "debug.h"
#include "devtools.h"
#include "director.h"
#include "director_board.h"
#include "director_dark.h"
#include "director_duel.h"
#include "director_folder.h"
#include "director_home.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "game.h"
#include "gamecall.h"
#include "guardians.h"
#include "loot.h"
#include "meta.h"
#include "netmap.h"
#include "platform.h"
#include "powers.h"
#include "rivals.h"
#include "souls.h"
#include "story_words.h"
#include "talk.h"
#include "xbackdrop.h"
#include "xnavi.h"
#include "xsong.h"

/* The director: the run's structure around the game.
 *
 * A layer is generated (net_gen), built into its area's map (netmap), given
 * its exit pad and Mystery Data (mapslot, npc), and entered through the
 * game's warp. The game then runs everything MegaMan does; the director only
 * watches his position to take him to the next layer, and keeps the next
 * random battle's enemies in step with the depth. */

int director_debug_biome = -1;
int director_debug_area = -1;

/* An act begins (or a side layer): its title card, as Hades names each
 * region on entering it. */
void begin_area(bool new_act) {
	D.area_card = true;
	D.arrived = 0;
	if (!new_act) return;
	D.act_viruses = run.viruses_deleted;
	D.act_frames = 0;
	D.act_resumed = false;
}

/* The label the game keeps at the map's bottom right: its own name for the
 * original map ("AquarumComp3") gave way to where the run is. The game's
 * label routine is pointed at an archive of ours whose every name is it. */
#define LABEL_AT    FREE_LABEL
#define LABEL_SIZE  0x1000
#define PET_LABEL_AT FREE_PET_LABEL          /* the PET's PLACE: the area and the layer (docs/engine/emulation/) */

#define LABEL_LETTERS 12

/* The archive holds more than names: the PET prints its HP, zenny and
 * BugFrags by scripts 0xF0-0xF2, and others are placeholders. A copy of the
 * player's own archive is written with only its twelve-letter names pointed
 * at the label. */
static int label_archive(const char *label, uint8_t *out, int max) {
	uint32_t src = rom_u32(BN6_MAP_NAMES_PTR - 0x08000000u) - 0x08000000u;
	if (src + 2 > ROM_SIZE) return 0;
	int n = rom_u16(src) / 2, end = 0;
	if (n <= 0 || n > 512) return 0;
	for (int k = 0; k < n; ++k) {
		int o = rom_u16(src + 2 * (uint32_t)k), j = o;
		while (src + (uint32_t)j < ROM_SIZE && R.data[src + (uint32_t)j] != 0xE6) ++j;
		if (j + 1 > end) end = j + 1;
	}
	if (end + 2 * LABEL_LETTERS + 1 > max) return 0;
	memcpy(out, R.data + src, (size_t)end);
	char padded[20];
	snprintf(padded, sizeof padded, "%*.*s", LABEL_LETTERS, LABEL_LETTERS, label);
	int len = end + ta_encode(padded, out + end, 2 * LABEL_LETTERS);
	out[len++] = 0xE6;
	for (int k = 0; k < n; ++k) {
		const uint8_t *s = R.data + src + rom_u16(src + 2 * (uint32_t)k);
		int letters = 0;
		while (*s < 0xE5 && letters <= LABEL_LETTERS) { s += rom_code_len(s, 2); ++letters; }
		if (*s != 0xE6 || letters != LABEL_LETTERS) continue;
		out[2 * k] = (uint8_t)end;
		out[2 * k + 1] = (uint8_t)(end >> 8);
	}
	return len;
}

void map_label(void) {
	char name[16];
	if (D.town) snprintf(name, sizeof name, "%s", home_place_name());
	else if (run.side_kind == LAYER_UNDERNET) snprintf(name, sizeof name, "Undernet");
	else if (run.side_kind == LAYER_SECRET) snprintf(name, sizeof name, "Secret Area");
	else if (run.side_kind == LAYER_CROSSTALK) snprintf(name, sizeof name, "Crosstalk");
	else if (run.side_kind == LAYER_GLITCH) snprintf(name, sizeof name, "Layer %d?", run.depth);
	else if (run.side_kind == LAYER_BACK) snprintf(name, sizeof name, "%s", guardian_area_short(run.biome));
	else if (run.biome == BIOME_NEST) snprintf(name, sizeof name, "Cybeast Nest");
	else snprintf(name, sizeof name, "Layer %d", run.depth);
	/* the PET's PLACE says where, beside the layer ("ACDC HP 8"): a
	 * label of its own, the map's entry keeping "Layer 8" */
	char place[16];
	if (D.town || run.side_kind != LAYER_NORMAL || run.biome == BIOME_NEST) snprintf(place, sizeof place, "%s", name);
	else snprintf(place, sizeof place, "%s %d", guardian_area_short(run.biome), run.depth);
	director_map_label(home_in_hp() || home_in_den() || home_in_cafe() ? home_hp_label() : name, place);
}

void director_map_label(const char *name, const char *place) {
	static char last[16], last_place[16];
	if (!strcmp(name, last) && !strcmp(place, last_place) && emu_read32(BN6_MAP_NAMES_PTR) == LABEL_AT &&
		emu_read32(BN6_PET_MAP_NAMES_PTR) == PET_LABEL_AT) return;
	snprintf(last, sizeof last, "%s", name);
	snprintf(last_place, sizeof last_place, "%s", place);
	/* (right-aligned with spaces: the game pads its own with underscores,
	 * which show) */
	static uint8_t a[LABEL_SIZE];
	int len = label_archive(name, a, sizeof a);
	if (!len) return;
	emu_write(LABEL_AT, a, (size_t)len);
	emu_write32(BN6_MAP_NAMES_PTR, LABEL_AT);
	int plen = label_archive(place, a, sizeof a);
	if (plen) {
		emu_write(PET_LABEL_AT, a, (size_t)plen);
		emu_write32(BN6_PET_MAP_NAMES_PTR, PET_LABEL_AT);
	} else emu_write32(BN6_PET_MAP_NAMES_PTR, LABEL_AT);
}

/* A Navi on the net has named the act's guardian this session: the first
 * bystander on its first layer, or the Net Dealer's word from its second
 * (docs/game/meta/what-megaman-knows.md). */
bool guardian_heard(void) {
	return D.layer_act && (D.heard_act == D.layer_act || D.dealer_act == D.layer_act ||
		(flag_get(LAYER_DEALER_TOLD_FLAG) && layer_objs_dealer_named));
}

bool director_guardian_heard(void) { return guardian_heard(); }

/* (issue #864: the folder the layer's whisper told is heard, the profile's) */
void layer_whisper_heard(void) {
	if (D.objs.folder_told) meta_folder_hear(D.objs.folder_told);
}

/* The next battle's enemies, for the game's encounter roll. */
void set_encounter(const Encounter *e, bool force) {
	D.foes = e->nfoes;
	D.next = *e;
	if (emu_debug_on()) {
		fprintf(stderr, "encounter field %02x player %02x:", e->field, e->player);
		for (int i = 0; i < e->nfoes; ++i) fprintf(stderr, " %d/%d/%d@%d,%d", e->foes[i].kind, e->foes[i].family, e->foes[i].version, e->foes[i].col, e->foes[i].row);
		fprintf(stderr, "%s\n", e->group ? " group" : "");
	}
	if (force) emu_battle_force(e);
	else emu_encounter_set(e);
	D.rolled[emu_encounter_slot()] = *e;
}

static const __typeof__(R.layout->net_area[0]) *area(int biome) {
	return &R.layout->net_area[biome < 0 || biome >= NET_AREAS ? 0 : biome];
}

/* The area of the run's layer at `depth` of kind `side` (LAYER_*) */
int layer_biome_at(int depth, int side) {
	if (director_debug_biome >= 0 && director_debug_biome < BIOME_COUNT) return director_debug_biome;
	if (side == LAYER_CROSSTALK) return BIOME_SKY;
	if (side == LAYER_UNDERNET) return BIOME_UNDERNET;
	if (side == LAYER_SECRET) return BIOME_SECRET;
	return biome_for_depth(depth);
}

static int layer_biome(void) { return layer_biome_at(run.depth, run.side_kind); }

unsigned fork_holds_in(int depth, int side, int biome) {
	if (lib_layer_dark_at(depth, side)) return FORK_DARK;
	return layer_holds(run_layer_seed(depth, side), depth, biome >= 0 ? biome : layer_biome_at(depth, side), side);
}

/* MegaMan stays in the run: no jacking out, and no PET save to the game's
 * own flash (the run keeps its checkpoints). The NaviCust is there from the
 * start, for the programs a run finds and buys. */
void lock_run(void) {
	flag_set(BN6_FLAG_NO_JACK);
	flag_set(BN6_FLAG_NO_PET_SAVE);
	flag_set(BN6_FLAG_NAVICUST);
}

/* The next random battle: the run's first two and every one on the first
 * layer after a guardian from the lower half of the act's band
 * (docs/game/progression/); from the second act one in four with a visitor of
 * the other net (visitors.h, docs/multirom/). */
int encounter_kind(int index) {
	bool opening = run.side_kind == LAYER_NORMAL && layer_in_act(run.depth) == 0 && (run.depth == 1 ? index < 2 : true);
	bool first = run.depth == 1 && run.side_kind == LAYER_NORMAL && index == 0;
	return first ? ENC_FIRST : opening ? ENC_EASY : ENC_NORMAL;
}

void roll_encounter(void) {
	/* (a dive's: the layer's n-th battle the same for every diver, director_state.h) */
	if (dive_battles()) {
		Encounter e = dive_battle(D.battles);
		if (dev.gem) loot_add_gem(&e);
		set_encounter(&e, false);
		return;
	}
	/* (a Glitch layer's battles harden as it comes apart: docs/game/glitch-layer.md) */
	int depth = run.depth;
	bool mixed = false;
	glitch_battle(&depth, &mixed);
	loot_groups_always = dev.group > 0 ? 1 + dev.group : dev.groups || mixed;
	loot_lure = programs_lure();   /* (OilBody's, Fish's, Battery's or Jungle's: these rolls' alone) */
	Encounter e = loot_random_battle(depth, run.biome, encounter_kind(D.battles), run.layer_seed, D.battles);
	echo_encounter(&e);
	loot_lure = 0;
	if (dev.gem) loot_add_gem(&e);
	if (e.arc_beat && emu_debug_on()) {
		static int said = -1;
		if (said != run.depth * 64 + D.battles)
			fprintf(stderr, "arc beat %d at depth %d: template %d, the signature family %d (enemy %#x)\n", e.arc_beat, run.depth, e.group - 1,
				e.signature ? e.foes[e.signature - 1].family : 0, e.signature ? (unsigned)e.foes[e.signature - 1].id : 0);
		said = run.depth * 64 + D.battles;
	}
	set_encounter(&e, false);
}

/* The layer's Server's battle, rolled as the layer is built, aside from
 * its own rolls as the duel's is, so its words can name what it holds: a
 * Navi's signal said as one, his name where MegaMan has battled him (a
 * playtester's "strong virus signal" held ElementMan SP, session 65), and
 * the same battle after a CONTINUE. */
static void server_roll(void) {
	static char words[96];
	layer_objs_server_navi = "";
	D.server_rolled = false;
	uint32_t saved = rng_state();
	LootMemory fought, none = LOOT_MEMORY_NONE;
	loot_memory(&fought);
	loot_memory_set(&none);
	rng_seed(run.layer_seed ^ 0x5E4FE4C5u);
	D.server_enc = loot_challenge_battle(run.depth, run.biome);
	D.server_rolled = true;
	loot_memory_set(&fought);
	rng_restore(saved);
	if (emu_debug_on()) {
		fprintf(stderr, "server battle:");
		for (int k = 0; k < D.server_enc.nfoes; ++k) fprintf(stderr, " %d/%d/%d", D.server_enc.foes[k].kind, D.server_enc.foes[k].family, D.server_enc.foes[k].version);
		fprintf(stderr, "\n");
	}
	for (int k = 0; k < D.server_enc.nfoes; ++k) {
		const Foe *f = &D.server_enc.foes[k];
		if (f->kind != FOE_NAVI) continue;
		static const char *const suffix[4] = { "", " EX", " SP", " DS" };
		bool known = f->family >= 1 && f->family < RIVAL_NAVIS && (guardian_known(f->family) || rival(f->family)->met);
		if (known) snprintf(words, sizeof words, "It's %s%s!", guardian(f->family)->name, suffix[f->version & 3]);
		else snprintf(words, sizeof words, "One we've never battled.");
		layer_objs_server_navi = words;
		break;
	}
}

/* The net area a layer is drawn in: the biome's own, another game's that
 * dresses it in this run (run_dress), or the test hook's area of another
 * game (docs/multirom/), laid out as the BN6 area it is like, which then
 * is the layer's biome. */
void director_net_biome_arg(const char *v) {
	if (v[0] == 'x') {
		director_debug_area = run_debug_area = NET_AREAS + atoi(v + 1);
	} else director_debug_biome = atoi(v);
}

static int layer_area(int *biome) {
	const NetAreaDef *x = director_debug_area >= 0 ? net_area_def(director_debug_area) : NULL;
	/* (a trip back as its act was dressed) */
	if (!x) return run.side_kind == LAYER_NORMAL || run.side_kind == LAYER_BACK ? run_dress(*biome) : *biome;
	*biome = x->like;
	return director_debug_area;
}

/* ... of the run's layer as it stands, a dark layer's its mission's, and
 * its biome */
static int layer_drawn_in(int *biome) {
	*biome = layer_biome();
	int tiles = layer_area(biome);
	return lib_layer_dark() ? lib_layer_tiles(tiles, *biome) : tiles;
}

/* how long the last layer took without its area's maps, and the last maps learned */
static double made_ms, learned_ms;

double layer_make_ms(void) {
	int biome, tiles = layer_drawn_in(&biome);
	return made_ms + (netmap_known(tiles) ? 0 : learned_ms);
}

/* The song an area's layers play: another game's area its own theme,
 * copied into BN6 (docs/multirom/), where it can be; else `song`, the
 * BN6 area's. Its battles' themes (encounter_song) and its guardian's
 * prelude (guardian_prelude_song) the same way: that game's virus battle,
 * boss and before-the-boss music, else BN6's. */
static int layer_song(int tiles, int song) {
	const NetAreaDef *x = net_area_def(tiles);
	static const int bn6[2] = { ENCOUNTER_SONG_BATTLE, ENCOUNTER_SONG_BOSS };
	for (int b = 0; b < 2; ++b) {
		int theirs = x && x->xrom > 0 ? XR[x->xrom - 1].layout->battle_songs[b] : 0;
		encounter_song[b] = theirs ? xsong_install(x->xrom - 1, theirs, bn6[b]) : bn6[b];
	}
	int prelude = x && x->xrom > 0 ? XR[x->xrom - 1].layout->prelude_song : 0;
	guardian_prelude_song = prelude ? xsong_install(x->xrom - 1, prelude, GUARDIAN_PRELUDE) : GUARDIAN_PRELUDE;
	/* (BN5's last boss's battle to its Final Battle, BN5_SONG_FINAL_BATTLE: 0x17, where BN5's ROM is read) */
	guardian_nebula_grey_song = xsong_install_sound(XROM_BN5_DS_US, 0x17, 0);
	encounter_game = x && x->xrom > 0 ? x->xrom - 1 : -1;   /* (and its game's win songs, where its layout names them) */
	/* The Graveyard theme follows the real Bass, including the walk
	 * back from the seal. His prelude and the battle still interrupt it. */
	if (bass_layer()) return net_area_def(BIOME_GRAVEYARD)->song;
	return x && x->xrom > 0 && x->xsong ? xsong_install(x->xrom - 1, x->xsong, song) : song;
}

/* The checkpoint stores live track pointers into the ROM copy. Even on
 * the same layer a new sample length can move an imported song. Stop
 * stale tracks before the first frame so the warp starts the map's song. */
void layer_resume_music(bool same_map) {
	uint32_t header = emu_read32(BN6_MUSIC_PLAYER);
	bool imported = header >= FREE_SONGS && header < FREE_SONGS_END;
	if (!same_map || (imported && xsong_slot_holding(header) != emu_read8(BN6_SONG_PLAYING)))
		emu_write32(BN6_MUSIC_STATUS, emu_read32(BN6_MUSIC_STATUS) | BN6_MUSIC_STOPPED);
}

/* The layer's own flags, cleared as a layer begins: what has been told on
 * it (L, the dealer, the vendor, a heal, Chaud's call, its choices and
 * flame) and what its gates and its Server gave. */
static void layer_flags_clear(void) {
	static const int flags[] = { LAYER_TOLD_FLAG, LAYER_DEALER_TOLD_FLAG, LAYER_VENDOR_TOLD_FLAG, LAYER_HEAL_TOLD_FLAG, LAYER_VAULT_FLAG,
		LAYER_OFFICIAL_FLAG, LAYER_DUEL_CALLED_FLAG, LAYER_PCODE_FLAG, LAYER_NUMBER_SEALED_FLAG, LAYER_DARK_TAKEN_FLAG, LAYER_SERVER_WON_FLAG,
		LAYER_SERVER_TAKEN_FLAG, LAYER_COPY_WON_FLAG, LAYER_COPY_TAKEN_FLAG, LAYER_TOURNEY_IN_FLAG, LAYER_TOURNEY_WON_FLAG,
		LAYER_TOURNEY_LOST_FLAG, LAYER_RELAY_IN_FLAG, LAYER_RELAY_WON_FLAG, LAYER_RELAY_LOST_FLAG, LAYER_RELAY_TAKEN_FLAG,
		LAYER_RESCUE_WON_FLAG, LAYER_RESCUE_PAID_FLAG, LAYER_VOICE_FACE_FLAG };
	for (unsigned k = 0; k < sizeof flags / sizeof *flags; ++k) flag_clear(flags[k]);
	for (int k = 0; k < LAYER_DUTY_FLAGS; ++k) flag_clear(LAYER_DUTY_FLAG + k);
	for (int f = LAYER_TOLD_BASE; f <= LAYER_TOLD_FLAME; ++f) flag_clear(f);
}

/* The map an area's layers take over, the Navi their bystanders are
 * (layer_objs_bystander), the map objects it lends them (layer_objs_xlooks),
 * their battles' background (encounter_backdrop) and the map's backdrop and
 * animations: another game's area its own, copied into BN6
 * (docs/multirom/), where they can be. */
static void layer_host(int tiles, int *group, int *number) {
	const NetAreaDef *a = net_area_def(tiles);
	if (!a) a = net_area_def(0);
	layer_objs_bystander = a->xrom > 0 && a->xnavi ? xnavi_slot(a->xrom - 1, a->xnavi, LAYER_BYSTANDER) : LAYER_BYSTANDER;
	layer_objs_bystander2 = a->xrom > 0 && a->xnavi2 ? xnavi_slot(a->xrom - 1, a->xnavi2, layer_objs_bystander) : layer_objs_bystander;
	layer_objs_xlooks = a->xrom > 0 ? a->xlooks : 0;
	encounter_backdrop = xbackdrop_install(tiles);
	xbackdrop_layer(tiles, run.layer_seed);
	/* (and its battles: its game's records for the map fought in BN6's
	 * engine where every one of them can be, the deep's both nets', the
	 * older net's share of its finds and stock, loot.h; else, an install
	 * that failed, the BN6 area's it dresses) */
	loot_layer_nets(run.biome, tiles);
	/* (the act's arc by the area the act wears, on its dark layer too: loot.h) */
	int own = run.biome;
	loot_arc_area(layer_area(&own));
	loot_arc = !dev.noarc && run.side_kind == LAYER_NORMAL;   /* (the acts' arcs, the main path's: group_arc.h) */
	D.territory_native = loot_territory >= 0;
	D.deep = loot_deep[0] >= 0;
	if (emu_debug_on()) fprintf(stderr, "layer nets: territory %d deep %d %d, older chips %d%%\n", loot_territory, loot_deep[0], loot_deep[1],
		loot_older_share);
	dark_flame_setup();
	if (a->xrom) { *group = a->over[0]; *number = a->over[1]; }
	else { *group = a->group; *number = a->host ? a->host - 1 : a->number; }
	/* (a backdrop's tiles land clear of the layer's, or BN6 draws them and
	 * turns them over its floor: said whatever the log, docs/rom/bn4.md) */
	uint32_t lo, hi;
	if (netmap_backdrop_over(tiles, &lo, &hi))
		fprintf(stderr, "layer: map %#x:%d's backdrop loads its tiles at %08x-%08x, over the layer's own\n", (unsigned)*group, *number, (unsigned)lo, (unsigned)hi);
}

/* A dark layer no board fits on its mission's map (`*tiles`): made again on
 * the first mission's, where every dark layer stood before each took its
 * own (docs/game/liberation/building/mission-look.md), else plain; false
 * where a map cannot be built */
static bool dark_again(int *tiles, int biome, LayerKit *kit) {
	int first = lib_look_area(1);
	if (first >= 0 && first != *tiles) {
		D.layer_tiles = *tiles = first;
		netmap_kit(first, kit);
		layer_make_dark = true;
		layer_generate(run.layer_seed, run.depth, biome, run.side_kind, kit);
		layer_make_dark = false;
		if (!netmap_build_layer(first, run.layer_seed)) return false;
		if (lib_layer_made()) return true;
	}
	layer_generate(run.layer_seed, run.depth, biome, run.side_kind, kit);
	return netmap_build_layer(*tiles, run.layer_seed);
}

/* (what of the run's extras the layer holds, in the debug log: an
 * autopilot run's check that one switched off never comes,
 * docs/game/meta/extras.md) */
static void extras_log(int tiles) {
	if (!emu_debug_on()) return;
	/* (the Glitch layer's way: this layer's exit pad's, docs/game/ways-on.md) */
	int glitch = run.side_kind == LAYER_NORMAL && !layer.boss_layer && !layer.dark && run_glitch_at(run.depth), battler = 0, tourney = 0;
	for (int i = 0; i < layer.nobj; ++i) {
		battler += layer.obj[i].type == OBJ_BATTLER;
		tourney += layer.obj[i].type == OBJ_TOURNEY && !layer.obj[i].param;
	}
	fprintf(stderr, "layer extras: off %d dark %d bracket %d glitch %d battler %d flame %d older area %d guardian %d\n", run.extras_off, layer.dark,
		tourney, glitch, battler, D.dark_kind >= 0, tiles >= NET_AREAS,
		guardian_moved(run_layer_guardian()));
}

static void prepare_layer_objects(void) {
	/* (the layer just left had its Net Dealer speak: this act's next say
	 * a line, not the greeting and the pick's reasons again, 5 to 8 boxes
	 * on every layer for a playtester) */
	if (D.layer_act && flag_get(LAYER_DEALER_TOLD_FLAG) && layer_objs_dealer_named) D.dealer_act = D.layer_act;
	D.layer_act = run.side_kind == LAYER_NORMAL ? (run.depth - 1) / 3 + 1 : 0;
	layer_objs_dealer_again = D.layer_act && D.dealer_act == D.layer_act;
	drafts_sync();   /* (the draft fits what turns, and what is compressed) */
	soult_sync();   /* (... and offers the older Net's program while the run holds a Soul) */
	floor_sync();   /* (... and what the next area's floors ask for) */
	navicust_set_lures(!dive_battles());   /* (... and an element's lure where a layer's battles are the run's own) */
	D.duel_call_due = false;
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_DUEL) duel_roll();
	layer_objs_server_navi = "";
	D.server_rolled = false;
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_CHALLENGE) { server_roll(); break; }
}

static bool build_layer(void) {
	int biome, tiles = layer_drawn_in(&biome);
	run.biome = biome;
	D.layer_tiles = tiles;
	/* The crossing's seed includes the wiring frozen at the fork. */
	if (run.side_kind == LAYER_BACK) run.layer_seed = home_back_seed(run.depth, run.clock);
	else if (run.side_kind != LAYER_CROSSTALK) run.layer_seed = run_layer_seed(run.depth, run.side_kind);
	LayerKit kit;
	netmap_kit(tiles, &kit);
	/* (a dark layer: its map's floor a liberation's board, docs/game/liberation/;
	 * a plain one where no board fits it, its map built again) */
	/* (a dark layer forced by --dev dark is kept as chosen, for its CONTINUE) */
	layer_make_dark = lib_layer_dark();
	run.dark_taken = (uint8_t)(run.dark_taken | (uint8_t)layer_make_dark);
	layer_generate(run.layer_seed, run.depth, biome, run.side_kind, &kit);
	layer_make_dark = false;
	if (emu_debug_on()) fprintf(stderr, "layer depth %d biome %d layout %d stairs %d rise %d\n", run.depth, biome, layer.layout, layer.nstairs, layer.rise);
	if (!netmap_build_layer(tiles, run.layer_seed)) return false;
	if (layer.dark && !lib_layer_made() && !dark_again(&tiles, biome, &kit)) return false;
	if (layer.dark) lib_fence_build();

	const __typeof__(R.layout->net_area[0]) *a = area(biome);
	layer_host(tiles, &D.group, &D.number);   /* (the map its layers take over, their bystanders) */
	extras_log(tiles);
	prepare_layer_objects();
	int song = layer_song(tiles, a->song);   /* (before the objects: the guardian's prelude names its song) */
	if (!layer_objs_install(D.group, D.number, &D.objs) || !area_game_install(D.group, D.number)) return false;
	lib_begin();
	glitch_layer_begin();
	/* (the run's choices: a dark layer or the Undernet's entered, once) */
	runlog_layer_entered((uint32_t)run.depth << 8 | (uint32_t)run.side_kind, layer.dark, run.side_kind);
	D.song = run.side_kind == LAYER_CROSSTALK ? 0 : lib_board_song(song);
	mapslot_music(D.group, D.number, D.song);
	D.chosen = D.choices_due = 0;
	boss_begin_layer(D.objs.archive, &D.objs.guardian);
	tourney_begin_layer();
	relay_begin_layer();
	crosstalk_begin();

	D.battles = 0;
	echo_begin();
	roll_encounter();
	D.start_x = D.objs.start_x;
	D.start_y = D.objs.start_y;
	D.start_face = layer.arrive_face;
	patrol_begin();
	area_game_begin();
	D.free_x = D.start_x;
	D.free_y = D.start_y;
	D.wedged = 0;
	/* until MegaMan takes it, the exit pad leads back to the layer's start */
	mapslot_exit_to(D.group, D.number, D.start_x, D.start_y, D.start_face);
	D.active = true;
	D.frame = 0;
	D.gameover = false;
	D.act_guardian = D.objs.guardian.navi ? guardian(D.objs.guardian.navi)->name : NULL;
	bool first_of_act = run.side_kind == LAYER_NORMAL && layer_in_act(run.depth) == 0;
	if (first_of_act || run.side_kind != LAYER_NORMAL || biome == BIOME_NEST) begin_area(first_of_act);
	arrival_words();
	memset(D.seen, 0, sizeof D.seen);
	D.layer_told = false;
	D.fragment_due = false;
	D.spin_due = false;
	D.duel = false;
	D.duel_verdict_due = false;
	D.duel_card = D.duel_age = D.duel_offer = D.duel_pan = 0;
	D.duel_hush = 0;
	spins_sync();
	D.bugs_known = false;
	D.off_told = false;
	D.last_stop_told = false;
	D.heal_declined = false;
	D.heal_near = 0;
	D.fork_side = FORK_UNROLLED;
	D.fork_open = D.fork_asked = false;
	D.final_told = false;
	D.checkpoint_data = false;
	D.pet_refreshed = false;
	layer_flags_clear();
	official_sync(false);
	D.arrow_pending = false;
	cinema_arrow(0, 0);
	D.after_call = run.side_kind == LAYER_SECRET || D.objs.guardian.navi == SUPER_CYBEAST;
	talk_reset();
	return true;
}

/* build_layer timed (layer_make_ms) */
bool new_layer(void) {
	leave_forget();
	/* (no battle watched: a duel's, left by a battle never finished) */
	emu_battle_unwatch();
	/* (the chip records as the run's helpers have them, in the ROM copy,
	 * which a state does not hold; BN6's own DarkChips' made whole there,
	 * and looked for in the Pack once on the map) */
	star_records(run_all_star());
	darkbn6_records();
	D.dark_pack_due = true;
	uint64_t t0 = SDL_GetPerformanceCounter();
	netmap_make_begin();
	bool ok = build_layer();
	netmap_make_end();
	double ms = (double)(SDL_GetPerformanceCounter() - t0) * 1000.0 / (double)SDL_GetPerformanceFrequency();
	made_ms = ms - netmap_times.learn;
	if (netmap_times.learn > 0) learned_ms = netmap_times.learn;
	/* (its parts, for a slow system's log.txt: docs/devtools/profiling.md) */
	printf("net: layer made in %.0f ms: maps learned %.0f, floor %.0f, tiles %.0f, coordinates %.0f\n", ms, netmap_times.learn,
		netmap_times.fix, netmap_times.pick, netmap_times.coords);
	return ok;
}

/* What this session has heard, forgotten by a run begun or continued (a
 * last run's act 1 is not this one's). */
void forget_heard(void) { D.heard_act = D.dealer_act = 0; D.mail_quiet = false; D.mail_due = 0; }

bool director_start_run(void) {
	D.gift_rerolled = false;
	D.echo = (EchoNote){ 0 };
	director_start_seen();
	drop_events();
	dark_new_run(run.seed);
	souls_new_run(run.seed);
	runlog_tally_begin(run.seed);
	/* Only this run's board and dialogue state start over. */
	off_board_forget();
	forget_heard();
	if (emu_debug_on()) {
		fprintf(stderr, "run guardians:");
		for (int a = 0; a < 4; ++a) {
			int g = run_guardian(run.biome_order[a]);
			fprintf(stderr, " %s%s", guardian(g)->name, guardian_known(g) || rival(g)->met ? "" : "(new)");
		}
		fprintf(stderr, " nest %s\n", guardian(run.boss_order[BIOME_NEST])->name);
	}
	set_start_folder();
	library_to_game();
	powers_bring();
	codes_bring();
	dev_folder();
	dev_programs();
	star_folder_pack();
	partner_equip();
	note_folder_codes();
	meta_library_from_here();
	director_start_noted();
	/* (or one begun and quit before any save: no run to continue, and no
	 * deletion either, session 74) */
	bool abandoned = meta_run_was_open();
	/* the first layer, behind Lan's HP's portal, which the town's port
	 * reaches (director_home.c) */
	if (!new_layer()) return false;
	if (home_run_start(abandoned)) return true;
	fprintf(stderr, "town: not built; starting in the net\n");
	lock_run();
	emu_warp(D.group, D.number, D.start_x, D.start_y, D.start_face);
	D.checkpoint = true;
	return true;
}

bool director_start_layer(void) {
	D.gift_rerolled = false;
	if (run.depth == 1) D.echo = (EchoNote){ 0 };
	director_start_seen();
	drop_events();
	off_board_forget();
	forget_heard();
	D.town = false;
	/* (--dev side=N: a test's start on a side layer, once) */
	if (dev.side == LAYER_CROSSTALK && crosstalk_available(run.depth)) crosstalk_enter();
	if (dev.side == LAYER_UNDERNET || dev.side == LAYER_SECRET || dev.side == LAYER_GLITCH) run.side_kind = dev.side;
	dev.side = 0;
	/* (a headless run starting in the net: its folder as the town would
	 * have set it, and no DarkChips but the dev flag's) */
	if (run.depth == 1 && run.side_kind == LAYER_NORMAL) { set_start_folder(); library_to_game(); dark_new_run(run.seed); souls_new_run(run.seed); }
	else { dark_begin(run.seed); souls_begin(run.seed); }
	/* (and the Cross it brought at any depth, as a run has it there, and
	 * BeastOut, and its chips in * with the All * helper) */
	powers_bring();
	codes_bring();
	dev_folder();
	dev_programs();
	star_folder_pack();
	partner_equip();
	note_folder_codes();
	meta_library_from_here();
	director_start_noted();
	if (!new_layer()) return false;
	lock_run();
	emu_warp(D.group, D.number, D.start_x, D.start_y, D.start_face);
	D.checkpoint = true;
	return true;
}

/* lanhp.h. The run's home in the player's Lan's HP slot. The two
 * active pads keep their native cells and departures. ROUTE still
 * uses the old link indices to identify its choices. */
#include "lanhp.h"

#include <stdint.h>
#include <stdlib.h>

#include "area_src.h"
#include "bn6.h"
#include "bn6_expression.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
#include "hp_map.h"
#include "mapslot.h"
#include "npc.h"
#include "pad_art.h"

#define SONG 0x13          /* BN6's for every homepage, Lan's too */
#define ARRIVAL_ENTRY 1    /* the blue pad */
#define ENTRIES 6
/* A link square's marker (map objects 0xCB-0xCE, sprite list 7's 0x88)
 * shows while its story flag is set, else it turns its link's warp off:
 * flag LINK_OPEN + n for warp entry 3 + n (docs/rom/world.md, Lan's HP) */
#define FIRST_LINK 3
#define LINK_OPEN 0x017D

/* Keep the original route slot order. Only the pink pad has floor
 * triggers here. The other four destinations open through ROUTE. */
static const int portal_entry[LANHP_PORTALS] = { 2, 5, 4, 3, 6 };

/* The courier at the bulletin board, with BN6's burst for news. */
#define OFF_THE_MAP (-2000)  /* where no camera sees whoever waits there */
#define COURIER_FACE 3     /* +y: towards the room, from the board */
#define COURIER_SPRITE 60
#define MARK_SPRITE 0x07
#define MARK_Z 46
#define COURIER_TEXT 2048  /* the bytes his words may take (a request's chip asked for, seven held and the keys: 780, issue #841; with the Chip Trader's pick among them, issue 842). The rooms
                            * here have as much again and more to spare for a Japanese BN6, whose small letters take two bytes (rom_text.h) */

/* The Net Square's gate (docs/world/home/square-gate.md; docs/online/): BN6's
 * great white teleporter (sprite list 7's 0x06: its core lit in animation
 * 0, dark in 2) on the free floor at the middle crossing, the way out
 * to other players; its keeper, a Mr.Prog (list 6's 60) beside it, facing
 * the room, his words an archive of their own, which the director writes */
#define GATE_SPRITE 0x06
#define GATE_LIT 0
#define GATE_DARK 2
#define GATE_FLICKER 8     /* frames lit and dark while a call is under way */
#define GATE_REACH 14      /* MegaMan on its core: within this of its middle */
#define KEEPER_FACE 7      /* -y: towards the room */
#define KEEPER_SPRITE 60
#define KEEPER_TEXT 2304

/* The Battle Lab (docs/game/battle-lab.md, Where it lives): the lab's
 * station. Its keeper, a Navi of Dad's lab (BN6's teal
 * Navi: the owner's call of 12 November 2026, over a Mr.Prog, whose mint
 * read as frozen), stands at its front; behind her BN6's own
 * glass capsule (list 7's 61), where the copies are made, and beside it,
 * clear of the courier's burst, its orange monitor of green bars (149),
 * the gauge. Each talks as the keeper does, whose words are an archive of
 * their own, which the director writes */
#define LAB_FACE 3         /* +y: towards the room and whoever walks up to him */
#define LAB_SPRITE 0x41    /* list 6's teal Navi: no one else in a run has this look */
#define LAB_CAPSULE 61
#define LAB_MONITOR 149
#define LAB_TEXT 1152

/* The sparring HeelNavi (docs/world/level-design/virus-battler.md, Practice
 * at home; issue #921): BN6's own BtlrCard seller's look (list 6's 0x43,
 * a HeelNavi), on the practice floor; there while the player has a card of
 * their own, his words an archive of their own, which the director writes */
#define SPAR_FACE 3        /* +y: towards the room */
#define SPAR_SPRITE 0x43
#define SPAR_TEXT 1536

/* The chip archive's Mr.Prog (docs/game/meta/archive.md, issue #918): a
 * Mr.Prog of Dad's lab, at the archive;
 * there in every run but the week's net, his words an archive of their
 * own, which the director writes */
#define ARCHIVE_FACE 5     /* -x: face the visitor on the gold landing */
#define ARCHIVE_SPRITE 60
#define ARCHIVE_TEXT 1920

/* On the original HP the pink trigger missed MegaMan at (194, 0)
 * and at (176, 0) on its left rim. Measure the 62 by 42 ring at his
 * feet, relative to the moved trigger (docs/rom/world.md, Lan's HP). */
#define PINK_ACROSS 31
#define PINK_DOWN 21
#define PINK_FRONT 4

static struct {
	bool read;
	CoordCell pads[64];                  /* the two live pads from section 3 */
	int npads;
	int x[ENTRIES + 1], y[ENTRIES + 1];   /* each entry's spot: its cells' middle */
	int x0[ENTRIES + 1], y0[ENTRIES + 1], x1[ENTRIES + 1], y1[ENTRIES + 1];   /* ... and their bounds */
	int arrive_x, arrive_y;
	uint32_t warps;                       /* the HP's own warp list */
	uint8_t jack_out[16];                 /* BN6's blue pad's entry: its jack-out */
	uint32_t courier_text;                /* the courier's words' room, 0 none */
	uint32_t keeper_text;                 /* the gate keeper's */
	uint32_t lab_text;                    /* the Battle Lab's keeper's */
	uint32_t spar_text;                   /* the sparring HeelNavi's */
	uint32_t archive_text;                /* the chip archive's Mr.Prog's */
	uint32_t gate_anim;                   /* the gate's animation byte, 0 none */
	uint32_t guest_anim;                  /* the other MegaMan's */
} H;

static bool read_spots(void) {
	if (H.read) return true;
	int g, n;
	if (!mapslot_jack_record(1, &g, &n, &H.arrive_x, &H.arrive_y) || g != LANHP_GROUP || n != LANHP_NUMBER) return false;
	AreaSrc a;
	if (!area_src_load(LANHP_GROUP, LANHP_NUMBER, &a)) return false;
	H.arrive_x += HP_BLUE_DX;
	H.npads = 0;
	int count[ENTRIES + 1] = { 0 };
	long sx[ENTRIES + 1] = { 0 }, sy[ENTRIES + 1] = { 0 };
	for (int i = 0; i < a.nsec[3]; ++i) {
		CoordCell *c = &a.sec[3][i];
		int v = c->value;
		if (v < 1 || v > ENTRIES) continue;
		if (v < FIRST_LINK) {
			if (H.npads == (int)(sizeof H.pads / sizeof H.pads[0])) { area_src_free(&a); return false; }
			c->x += v == ARRIVAL_ENTRY ? HP_BLUE_DX : HP_PINK_DX;
			H.pads[H.npads++] = *c;
		}
		if (!count[v]++) { H.x0[v] = H.x1[v] = c->x; H.y0[v] = H.y1[v] = c->y; }
		if (c->x < H.x0[v]) H.x0[v] = c->x;
		if (c->y < H.y0[v]) H.y0[v] = c->y;
		if (c->x > H.x1[v]) H.x1[v] = c->x;
		if (c->y > H.y1[v]) H.y1[v] = c->y;
		sx[v] += c->x + 4;
		sy[v] += c->y + 4;
	}
	area_src_free(&a);
	/* (the blue pad's warp as BN6 has it, before the HP is taken over) */
	uint32_t list = mapslot_warps(LANHP_GROUP, LANHP_NUMBER);
	if (!list) return false;
	for (int i = 0; i < 16; ++i) H.jack_out[i] = emu_read8(list + (uint32_t)i);
	for (int v = 1; v <= ENTRIES; ++v) {
		if (!count[v]) return false;
		H.x[v] = (int)(sx[v] / count[v]);
		H.y[v] = (int)(sy[v] / count[v]);
	}
	H.read = true;
	return true;
}

/* the courier and his mark into `npcs`, he gone while
 * LANHP_COURIER_GONE_FLAG is set, his mark while LANHP_COURIER_TOLD_FLAG
 * is (the director sets it with the first); his words' room cleared (an
 * archive of one empty script) */
static void courier(NpcList *npcs) {
	static const uint8_t empty[COURIER_TEXT] = { 2, 0, 0xE6 };   /* (one script: ts_end) */
	H.courier_text = mapslot_alloc(empty, sizeof empty);
	if (!H.courier_text || !npc_need_sprite(npcs, 6, COURIER_SPRITE) || !npc_need_sprite(npcs, 5, MARK_SPRITE)) return;
	uint32_t prog = npc_talker(6, COURIER_SPRITE, HP_MAIL_X, HP_MAIL_Y, 0, COURIER_FACE, H.courier_text, 0, LANHP_COURIER_GONE_FLAG, false);
	/* (a step before him in depth, drawn over him where they meet) */
	uint32_t mark = npc_mark(5, MARK_SPRITE, HP_MAIL_X - 1, HP_MAIL_Y + 1, MARK_Z, 0, LANHP_COURIER_TOLD_FLAG);
	if (prog) npcs->script[npcs->n++] = prog;
	if (prog && mark) npcs->script[npcs->n++] = mark;
	/* The BBS and the courier answer the same request. Keep the two
	 * behind the turn, where neither can stop a walk along the planks. */
	if (prog && npc_need_sprite(npcs, 7, 0x34)) {
		uint32_t board = npc_talker(7, 0x34, HP_BOARD_X, HP_BOARD_Y, 0, 0, H.courier_text, 0, LANHP_COURIER_GONE_FLAG, false);
		if (board) npcs->script[npcs->n++] = board;
	}
}

/* the other MegaMan into `npcs`, the first of them: his object is the
 * game's first, and what the room has no space for with him is a bench */
static void guest(NpcList *npcs) {
	if (!npc_need_sprite(npcs, 6, BN6_OW_MEGAMAN)) return;
	uint32_t at = npc_live(6, BN6_OW_MEGAMAN, OFF_THE_MAP, OFF_THE_MAP, 0, 0, &H.guest_anim);
	npcs->script[npcs->n++] = at;
}

void lanhp_guest(int x, int y, int anim) {
	if (H.guest_anim) npc_set_down(0, H.guest_anim, x, y, 0, anim);
}

/* the gate and its keeper into `npcs`, his words' room cleared */
static void gate(NpcList *npcs) {
	static const uint8_t empty[KEEPER_TEXT] = { 2, 0, 0xE6 };
	H.gate_anim = 0;
	H.keeper_text = mapslot_alloc(empty, sizeof empty);
	if (!H.keeper_text || !npc_need_sprite(npcs, 7, GATE_SPRITE) || !npc_need_sprite(npcs, 6, KEEPER_SPRITE)) return;
	uint32_t pad = npc_floor_live(7, GATE_SPRITE, HP_GATE_X, HP_GATE_Y, GATE_LIT, &H.gate_anim);
	uint32_t keeper = npc_talker(6, KEEPER_SPRITE, HP_KEEPER_X, HP_KEEPER_Y, 0, KEEPER_FACE, H.keeper_text, 0, -1, false);
	if (pad) npcs->script[npcs->n++] = pad;
	else H.gate_anim = 0;
	if (keeper) npcs->script[npcs->n++] = keeper;
}

/* the Battle Lab's station into `npcs`: its keeper, capsule and monitor, the keeper's words' room cleared */
static void lab(NpcList *npcs, bool open) {
	static const uint8_t empty[LAB_TEXT] = { 2, 0, 0xE6 };
	H.lab_text = mapslot_alloc(empty, sizeof empty);
	if (!open || !H.lab_text || !npc_need_sprite(npcs, 6, LAB_SPRITE) || !npc_need_sprite(npcs, 7, LAB_CAPSULE) || !npc_need_sprite(npcs, 7, LAB_MONITOR)) return;
	uint32_t part[3] = {
		npc_talker(7, LAB_CAPSULE, HP_TANK_X, HP_TANK_Y, HP_RISE, 0, H.lab_text, 0, LANHP_LAB_GONE_FLAG, false),
		npc_talker(7, LAB_MONITOR, HP_SCOPE_X, HP_SCOPE_Y, HP_RISE, 0, H.lab_text, 0, LANHP_LAB_GONE_FLAG, false),
	};
	part[2] = npc_talker(6, LAB_SPRITE, HP_LAB_X, HP_LAB_Y, HP_RISE, LAB_FACE, H.lab_text, 0, LANHP_LAB_GONE_FLAG, false);
	for (int i = 0; i < 3; ++i)
		if (part[i]) npcs->script[npcs->n++] = part[i];
}

/* the sparring HeelNavi into `npcs`, his words' room cleared */
static void spar(NpcList *npcs) {
	static const uint8_t empty[SPAR_TEXT] = { 2, 0, 0xE6 };
	H.spar_text = mapslot_alloc(empty, sizeof empty);
	if (!H.spar_text || !npc_need_sprite(npcs, 6, SPAR_SPRITE)) return;
	uint32_t heel = npc_talker(6, SPAR_SPRITE, HP_SPARRING_X, HP_SPARRING_Y, HP_RISE, SPAR_FACE, H.spar_text, 0, LANHP_SPAR_GONE_FLAG, false);
	if (heel) npcs->script[npcs->n++] = heel;
}

/* the chip archive's Mr.Prog into `npcs`, his words' room cleared */
static void archive(NpcList *npcs) {
	static const uint8_t empty[ARCHIVE_TEXT] = { 2, 0, 0xE6 };
	H.archive_text = mapslot_alloc(empty, sizeof empty);
	if (!H.archive_text || !npc_need_sprite(npcs, 6, ARCHIVE_SPRITE)) return;
	if (npc_need_sprite(npcs, 7, 0x5C)) {
		uint32_t slot = npc_talker(7, 0x5C, HP_SLOT_X, HP_SLOT_Y, 0, 0, H.archive_text, 0, LANHP_ARCHIVE_GONE_FLAG, false);
		if (slot) npcs->script[npcs->n++] = slot;
	}
	uint32_t prog = npc_talker(6, ARCHIVE_SPRITE, HP_FILE_X, HP_FILE_Y, 0, ARCHIVE_FACE, H.archive_text, 0, LANHP_ARCHIVE_GONE_FLAG, false);
	if (prog) npcs->script[npcs->n++] = prog;
}

/* Set dressing at the edges, clear of the approaches. The props' sprite
 * and height are those of their own maps (docs/rom/net-maps.md). */
static void fixture(NpcList *npcs, int sprite, int x, int y, int z) {
	if (!npc_need_sprite(npcs, 7, sprite)) return;
	uint32_t at = npc_mark(7, sprite, x, y, z, 0, -1);
	if (at) npcs->script[npcs->n++] = at;
}

/* The BtlrCard's first resident greets MegaMan at the turn. The den
 * itself has a separate map and its own return landing. */
static void den_guide(NpcList *npcs) {
	uint32_t archive_at = npc_trigger(LANHP_DEN_FLAG);
	if (!archive_at || !npc_need_sprite(npcs, BN6_SPRITES_VIRUSES, 1)) return;
	uint32_t guide = npc_talker(BN6_SPRITES_VIRUSES, 1, HP_GUIDE_X, HP_GUIDE_Y, 0, 0, archive_at, 0, -1, false);
	if (guide) npcs->script[npcs->n++] = guide;
}

/* Keep the two borrowed slots disjoint even when the waiting layer
 * uses a homepage. Slots 1/5 always mean Den in a saved home. */
static int den_slot, cafe_slot, wash_slot;
static HpVisit current;

int lanhp_cafe_number(void) { return current.cafe ? cafe_slot : -1; }

int lanhp_wash_number(void) { return current.cafe ? wash_slot : -1; }

/* Still recognise a saved visit where there is no cafe to go back to (the
 * friends' own file gone from beside the run's). */
bool lanhp_wash_save(int number) { return number == wash_slot; }

void lanhp_cafe_link(uint32_t back) {
	mapslot_warp(H.warps, LANHP_CAFE_WARP, LANHP_GROUP, cafe_slot, CAFE_START, CAFE_EXIT_Y, 1);
	mapslot_warp(back, LANHP_CAFE_WARP, LANHP_GROUP, LANHP_NUMBER, HP_CAFE_START, HP_CAFE_RETURN_Y, 5);
}

/* Lan can open the link while he is in town. Only the garden and its
 * walls need replacing. Leave the live HP's NPCs and destinations alone. */
static bool garden_install(const HpVisit *visit) {
	CoordExtra pads = { 0 };
	pads.cells[3] = H.pads;
	pads.n[3] = H.npads;
	current = *visit;
	hp_garden_begin(visit);
	return hp_map_install(visit, &pads);
}

bool lanhp_open_cafe(void) {
	if (current.cafe) return true;
	HpVisit visit = current;
	visit.cafe = true;
	return garden_install(&visit);
}

int lanhp_den_number(void) { return den_slot; }

static bool den_map(void) {
	NpcList npcs = { 0 };
	fixture(&npcs, 0x5C, DEN_JUKE_X, DEN_JUKE_Y, 0);
	if (!mapslot_install(LANHP_GROUP, den_slot, &npcs, NULL, 0)) return false;
	uint32_t back = mapslot_own_warps(LANHP_GROUP, den_slot, DEN_START_X, DEN_EXIT_Y, 1);
	if (!back) return false;
	/* The beam lands on each pad. The link's own walk carries
	 * MegaMan clear of the rim before control returns. */
	mapslot_warp(H.warps, LANHP_DEN_WARP, LANHP_GROUP, den_slot, DEN_START_X, DEN_EXIT_Y, 1);
	mapslot_warp(back, LANHP_DEN_WARP, LANHP_GROUP, LANHP_NUMBER, HP_DEN_X, HP_DEN_START, 7);
	return mapslot_music_home(8, LANHP_GROUP, den_slot, SONG);
}

static void fixtures(NpcList *npcs, const HpVisit *visit) {
	fixture(npcs, 0x2B, 48, 144, 0);         /* Central's WELCOME */
	fixture(npcs, 0x2B, -48, 144, 0);
	fixture(npcs, 0x1F, -160, 180, 0);
	if (visit->spar) den_guide(npcs);
	if (!visit->cafe && !visit->meeting) fixture(npcs, 0x1F, 208, 112, 0);
	if (!visit->lab) fixture(npcs, 0x1F, 16, -208, HP_RISE);
	if (!visit->spar) fixture(npcs, 0x1F, 144, -208, HP_RISE);
}

bool lanhp_install(const HpVisit *visit, int layer_group, int layer_number) {
	/* Both homepages have full entrance tables. Do not disturb the
	 * layer which is already built behind the pink warp. */
	den_slot = !visit->spar ? -1 : layer_group == LANHP_GROUP && layer_number == 1 ? 5 : 1;
	cafe_slot = layer_group == LANHP_GROUP && layer_number == 3 ? 6 : 3;
	/* HOMEPAGES 2 and 4 have empty records. Keep the spare of
	 * 3 and 6 unless the layer itself needs one. In that case the
	 * Den can only be in 1, leaving 5 free. */
	wash_slot = layer_group == LANHP_GROUP && (layer_number == 3 || layer_number == 6) ? 5 : 6;
	if (!read_spots() || !garden_install(visit)) return false;
	NpcList npcs = { 0 };
	mapslot_hp(true);
	H.guest_anim = 0;
	if (visit->guest) guest(&npcs);
	courier(&npcs);
	gate(&npcs);
	lab(&npcs, visit->lab);
	spar(&npcs);
	archive(&npcs);
	fixtures(&npcs, visit);
	bool ok = mapslot_install(LANHP_GROUP, LANHP_NUMBER, &npcs, NULL, 0) &&
		(H.warps = mapslot_own_warps(LANHP_GROUP, LANHP_NUMBER, H.arrive_x, H.arrive_y, 1)) != 0 &&
		mapslot_music_home(0, LANHP_GROUP, LANHP_NUMBER, SONG) && (!visit->spar || den_map());
	mapslot_hp(false);
	if (ok) emu_write(H.warps + 16u * (ARRIVAL_ENTRY - 1), H.jack_out, sizeof H.jack_out);
	return ok;
}

bool lanhp_courier_say(const uint8_t *archive, int n) {
	if (!H.courier_text || n <= 0 || n > COURIER_TEXT) return false;
	emu_write(H.courier_text, archive, (size_t)n);
	return true;
}

bool lanhp_keeper_say(const uint8_t *archive, int n) {
	if (!H.keeper_text || n <= 0 || n > KEEPER_TEXT) return false;
	emu_write(H.keeper_text, archive, (size_t)n);
	return true;
}

bool lanhp_lab_say(const uint8_t *archive, int n) {
	if (!H.lab_text || n <= 0 || n > LAB_TEXT) return false;
	emu_write(H.lab_text, archive, (size_t)n);
	return true;
}

bool lanhp_spar_say(const uint8_t *archive, int n) {
	if (!H.spar_text || n <= 0 || n > SPAR_TEXT) return false;
	emu_write(H.spar_text, archive, (size_t)n);
	return true;
}

bool lanhp_archive_say(const uint8_t *archive, int n) {
	if (!H.archive_text || n <= 0 || n > ARCHIVE_TEXT) return false;
	emu_write(H.archive_text, archive, (size_t)n);
	return true;
}

void lanhp_gate_calling(bool on) {
	static unsigned t;
	t = on ? t + 1 : 0;
	if (H.gate_anim) emu_write8(H.gate_anim, on && t / GATE_FLICKER % 2 ? GATE_DARK : GATE_LIT);
}

bool lanhp_on_gate(int x, int y) { return abs(x - HP_GATE_X) <= GATE_REACH && abs(y - HP_GATE_Y) <= GATE_REACH; }

void lanhp_arrival(int *x, int *y) {
	if (!read_spots()) { *x = *y = 0; return; }
	*x = H.arrive_x;
	*y = H.arrive_y;
}

/* The rooms were given their slots beside the first way's layer. Another
 * way's, or a trip back's, is made as MegaMan leaves and can take one of
 * them over: the map is the layer's then, and no room of home's until
 * the next visit (issue #1439). */
static void slot_taken(int group, int number) {
	if (group != LANHP_GROUP) return;
	if (den_slot == number) den_slot = -1;
	if (cafe_slot == number) cafe_slot = -1;
	if (wash_slot == number) wash_slot = -1;
}

void lanhp_portal(int k, int group, int number, int x, int y, int facing) {
	if (k < 0 || k >= LANHP_PORTALS) return;
	slot_taken(group, number);
	mapslot_warp(H.warps, portal_entry[k], group, number, x, y, facing);
}

int lanhp_portal_of(int entry) {
	for (int k = 0; k < LANHP_PORTALS; ++k) if (portal_entry[k] == entry) return k;
	return -1;
}

void lanhp_lit(unsigned lit) {
	for (int k = 0; k < LANHP_PORTALS; ++k) {
		int e = portal_entry[k];
		if (!k && (lit & 1)) flag_clear(BN6_FLAG_WARP_OFF + e);
		else flag_set(BN6_FLAG_WARP_OFF + e);
		if (e >= FIRST_LINK) flag_clear(LINK_OPEN + e - FIRST_LINK);
	}
}

int lanhp_portal_ahead(int x, int y, int face) {
	/* Try BN6's probe for A, then twice and three times its reach
	 * so the pink ring can be checked from the edge. */
	int dx, dy;
	npc_probe(face, &dx, &dy);
	for (int m = 1; m <= 3; ++m) {
		int k = lanhp_portal_near(x + dx * m, y + dy * m, 2);
		if (k >= 0) return k;
	}
	return -1;
}

void lanhp_take(int k) {
	if (k >= 0 && k < LANHP_PORTALS) emu_warp_link(portal_entry[k]);
}

void lanhp_portal_spot(int k, int *x, int *y) {
	if (k < 0 || k >= LANHP_PORTALS || !read_spots()) { *x = *y = 0; return; }
	*x = H.x[portal_entry[k]];
	*y = H.y[portal_entry[k]];
}

int lanhp_portal_near(int x, int y, int reach) {
	if (!read_spots()) return -1;
	int e = portal_entry[0];
	PadArt art = { H.x[e] - PINK_FRONT, H.y[e] + PINK_FRONT, PINK_ACROSS, PINK_DOWN };
	if (x >= H.x0[e] - reach && y >= H.y0[e] - reach && x < H.x1[e] + 8 + reach && y < H.y1[e] + 8 + reach) return 0;
	return pad_art_on(&art, x, y, reach) ? 0 : -1;
}

bool lanhp_pad_take(int x, int y) {
	int e = portal_entry[0];
	if (lanhp_portal_near(x, y, 0) != 0 || flag_get(BN6_FLAG_WARP_OFF + e) || emu_read8(BN6_WARP_PENDING)) return false;
	emu_warp_link(e);
	return true;
}

/* lanhp.h. BN6's own Lan's HP (map 0x88:00) is a little hub already: its
 * blue pad, where the jack-in from Lan's PC lands (destination 1) and
 * whose warp jacks MegaMan out (warp entry 1, departure 0x10), its pink pad
 * to Central Area 1 (2) and four link squares on its floor to the
 * Aquarium, Green, Sky and ACDC HPs (3 to 6; docs/rom/world.md, Lan's HP).
 * The run's portals are the pink pad and the links; where each leads is
 * the director's. The blue pad stays BN6's way out. */
#include "lanhp.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "bn6.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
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

/* the warp entry (its trigger cells' value) of each portal: the pink pad,
 * then the floor's link squares, nearest the pink pad's side first */
static const int portal_entry[LANHP_PORTALS] = { 2, 5, 4, 3, 6 };

/* The room's people stand in one row along its back left wall, facing the
 * room, the owner's call once the link squares were no way any more
 * (docs/world/home/lans-hp.md, The row): from the corner by the blue pad's
 * way in, the courier, the Battle Lab's station, the sparring HeelNavi,
 * the chip archive's Mr.Prog, a step apart as the screen shows them (its
 * columns x + y: -156, the lab's monitor -125, -92, -62, -28), all 30
 * units and more off the way from the blue pad to the corridor (y -24 to
 * -1). The Net Square's gate keeps the room's front right to itself.
 *
 * The courier (piece 2): a Mr.Prog (sprite list 6's 60) at the row's
 * near end, BN6's "!!" burst (list 5's 0x07, the counter's sign in
 * AsterLand) over his head; his words an archive of their own, which the
 * director writes */
#define COURIER_X (-98)
#define COURIER_Y (-58)
#define COURIER_FACE 3     /* +y: towards the room, as the whole row */
#define COURIER_SPRITE 60
#define MARK_SPRITE 0x07
#define MARK_Z 46
#define COURIER_TEXT 1280  /* the bytes his words may take (a request's chip asked for, seven held and the keys: 780, issue #841; with the Chip Trader's pick among them, issue 842) */

/* The Net Square's gate (docs/world/home/square-gate.md; docs/online/): BN6's
 * great white teleporter (sprite list 7's 0x06: its core lit in animation
 * 0, dark in 2) on the free floor at the room's front, the way out
 * to other players; its keeper, a Mr.Prog (list 6's 61) beside it, facing
 * the room, his words an archive of their own, which the director writes */
#define GATE_SPRITE 0x06
#define GATE_LIT 0
#define GATE_DARK 2
#define GATE_FLICKER 8     /* frames lit and dark while a call is under way */
#define GATE_X 16
#define GATE_Y 72
#define GATE_REACH 14      /* MegaMan on its core: within this of its middle */
#define KEEPER_X (-36)
#define KEEPER_Y 76
#define KEEPER_FACE 7      /* -y: towards the room */
#define KEEPER_SPRITE 61
#define KEEPER_TEXT 1536

/* The Battle Lab (docs/game/battle-lab.md, Where it lives): the lab's
 * station, second in the row. Its keeper, a Navi of Dad's lab (BN6's teal
 * Navi: the owner's call of 12 November 2026, over a Mr.Prog, whose mint
 * read as frozen), stands at its front; on the wall behind her BN6's own
 * glass capsule (list 7's 61), where the copies are made, and beside it,
 * clear of the courier's burst, its orange monitor of green bars (149),
 * the gauge. Each talks as the keeper does, whose words are an archive of
 * their own, which the director writes */
#define LAB_X (-34)
#define LAB_Y (-58)
#define LAB_FACE 3         /* +y: towards the room and whoever walks up to him */
#define LAB_SPRITE 0x41    /* list 6's teal Navi, by BN6's own variation of her sprite (npc_variation): no one else in a run has this look */
#define LAB_CAPSULE 61
#define LAB_CAPSULE_X (-12)
#define LAB_CAPSULE_Y (-82)
#define LAB_MONITOR 149
#define LAB_MONITOR_X (-41)
#define LAB_MONITOR_Y (-84)
#define LAB_TEXT 768

/* The sparring HeelNavi (docs/world/level-design/virus-battler.md, Practice
 * at home; issue #921): BN6's own BtlrCard seller's look (list 6's 0x43,
 * a HeelNavi), third in the row; there while the profile holds the card,
 * his words an archive of their own, which the director writes */
#define SPAR_X (-4)
#define SPAR_Y (-58)
#define SPAR_FACE 3        /* +y: towards the room */
#define SPAR_SPRITE 0x43
#define SPAR_TEXT 1024

/* The chip archive's Mr.Prog (docs/game/meta/archive.md, issue #918): a
 * Mr.Prog of Dad's lab, the row's far end, left of BN6's glass table;
 * there in every run but the week's net, his words an archive of their
 * own, which the director writes */
#define ARCHIVE_X 30
#define ARCHIVE_Y (-58)
#define ARCHIVE_FACE 3     /* +y: towards the room */
#define ARCHIVE_SPRITE 60
#define ARCHIVE_TEXT 1280

/* A way back's look (issue #110): BN6's own link marker (list 7's 0x88),
 * whose map objects 0xCB-0xCE show each link square its town's emblem
 * (animations 1-4), in its plain animation 0 instead, a ring on a cyan
 * square; a mark of ours on each link square the older portals use
 * (portals FIRST_BACK on), there while the flag of its portal is clear.
 * The link itself stays locked by BN6's own rule, its story flag clear:
 * its marker hidden, and its warp turned off every frame, until
 * lanhp_take. */
#define LINK_MARKER 0x88
#define FIRST_BACK 3        /* home's HOME_WAYS: the older portals after the ways */
#define BACK_DARK_FLAG 0x1470   /* + k - FIRST_BACK: set while portal k is no way back */

/* A portal draws in front of its trigger cells, BN6's own and ours alike.
 * MegaMan seen on a link marker's middle stood 14 units short of its
 * cells' middle in x and 12 past it in y, outside them, and A from the
 * marker's front corner reached none of them (session 73). The pink pad
 * is BN6's own art over BN6's own cells (x 192 to 223, y -32 to -1), and
 * BN6's trigger stops short of their front corner on the line
 * x - y = 201 (walked in from the front at x 194 to 200: it fired at y -7,
 * -5, -3 and -1, v0.12.0 the same): MegaMan seen on its pink middle,
 * at 194, 0 or 186, 6, stood outside it, and a playtester stood there in
 * four runs and never warped (session 74). Stretched towards the screen's
 * front, the pad's zone still left out its left rim, where a playtester
 * stood at 176, 0 for 150 frames (session 75). A portal's zone for the
 * checks, the questions and the pink pad's step is its cells and its art
 * as MegaMan stands on it (pad_art.h): the pink pad's ring, measured on
 * the screen 62 by 42 pixels round a middle 4 units in front of its
 * cells' (-x, +y); a link's marker, its sprite on its cells' middle. */
#define PINK_ACROSS 31
#define PINK_DOWN 21
#define PINK_FRONT 4

static struct {
	bool read;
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
} H;

static bool read_spots(void) {
	if (H.read) return true;
	int g, n;
	if (!mapslot_jack_record(1, &g, &n, &H.arrive_x, &H.arrive_y) || g != LANHP_GROUP || n != LANHP_NUMBER) return false;
	AreaSrc a;
	if (!area_src_load(LANHP_GROUP, LANHP_NUMBER, &a)) return false;
	int count[ENTRIES + 1] = { 0 };
	long sx[ENTRIES + 1] = { 0 }, sy[ENTRIES + 1] = { 0 };
	for (int i = 0; i < a.nsec[3]; ++i) {
		const CoordCell *c = &a.sec[3][i];
		int v = c->value;
		if (v < 1 || v > ENTRIES) continue;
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
	uint32_t prog = npc_talker(6, COURIER_SPRITE, COURIER_X, COURIER_Y, 0, COURIER_FACE, H.courier_text, 0, LANHP_COURIER_GONE_FLAG, false);
	/* (a step before him in depth, drawn over him where they meet) */
	uint32_t mark = npc_mark(5, MARK_SPRITE, COURIER_X - 1, COURIER_Y + 1, MARK_Z, 0, LANHP_COURIER_TOLD_FLAG);
	if (prog) npcs->script[npcs->n++] = prog;
	if (prog && mark) npcs->script[npcs->n++] = mark;
}

/* the gate and its keeper into `npcs`, his words' room cleared */
static void gate(NpcList *npcs) {
	static const uint8_t empty[KEEPER_TEXT] = { 2, 0, 0xE6 };
	H.gate_anim = 0;
	H.keeper_text = mapslot_alloc(empty, sizeof empty);
	if (!H.keeper_text || !npc_need_sprite(npcs, 7, GATE_SPRITE) || !npc_need_sprite(npcs, 6, KEEPER_SPRITE)) return;
	uint32_t pad = npc_floor_live(7, GATE_SPRITE, GATE_X, GATE_Y, GATE_LIT, &H.gate_anim);
	uint32_t keeper = npc_talker(6, KEEPER_SPRITE, KEEPER_X, KEEPER_Y, 0, KEEPER_FACE, H.keeper_text, 0, -1, false);
	if (pad) npcs->script[npcs->n++] = pad;
	else H.gate_anim = 0;
	if (keeper) npcs->script[npcs->n++] = keeper;
}

/* the Battle Lab's station into `npcs`: its keeper, capsule and monitor, the keeper's words' room cleared */
static void lab(NpcList *npcs) {
	static const uint8_t empty[LAB_TEXT] = { 2, 0, 0xE6 };
	H.lab_text = mapslot_alloc(empty, sizeof empty);
	if (!H.lab_text || !npc_need_sprite(npcs, 6, LAB_SPRITE) || !npc_need_sprite(npcs, 7, LAB_CAPSULE) || !npc_need_sprite(npcs, 7, LAB_MONITOR)) return;
	uint32_t part[3] = {
		npc_talker(7, LAB_CAPSULE, LAB_CAPSULE_X, LAB_CAPSULE_Y, 0, 0, H.lab_text, 0, LANHP_LAB_GONE_FLAG, false),
		npc_talker(7, LAB_MONITOR, LAB_MONITOR_X, LAB_MONITOR_Y, 0, 0, H.lab_text, 0, LANHP_LAB_GONE_FLAG, false),
	};
	part[2] = npc_talker(6, LAB_SPRITE, LAB_X, LAB_Y, 0, LAB_FACE, H.lab_text, 0, LANHP_LAB_GONE_FLAG, false);
	npc_variation(part[2]);
	for (int i = 0; i < 3; ++i)
		if (part[i]) npcs->script[npcs->n++] = part[i];
}

/* the sparring HeelNavi into `npcs`, his words' room cleared */
static void spar(NpcList *npcs) {
	static const uint8_t empty[SPAR_TEXT] = { 2, 0, 0xE6 };
	H.spar_text = mapslot_alloc(empty, sizeof empty);
	if (!H.spar_text || !npc_need_sprite(npcs, 6, SPAR_SPRITE)) return;
	uint32_t heel = npc_talker(6, SPAR_SPRITE, SPAR_X, SPAR_Y, 0, SPAR_FACE, H.spar_text, 0, LANHP_SPAR_GONE_FLAG, false);
	if (heel) npcs->script[npcs->n++] = heel;
}

/* the chip archive's Mr.Prog into `npcs`, his words' room cleared */
static void archive(NpcList *npcs) {
	static const uint8_t empty[ARCHIVE_TEXT] = { 2, 0, 0xE6 };
	H.archive_text = mapslot_alloc(empty, sizeof empty);
	if (!H.archive_text || !npc_need_sprite(npcs, 6, ARCHIVE_SPRITE)) return;
	uint32_t prog = npc_talker(6, ARCHIVE_SPRITE, ARCHIVE_X, ARCHIVE_Y, 0, ARCHIVE_FACE, H.archive_text, 0, LANHP_ARCHIVE_GONE_FLAG, false);
	if (prog) npcs->script[npcs->n++] = prog;
}

/* the ways back's marks into `npcs` */
static void back_marks(NpcList *npcs) {
	if (!npc_need_sprite(npcs, 7, LINK_MARKER)) return;
	for (int k = FIRST_BACK; k < LANHP_PORTALS && npcs->n < 32; ++k) {
		int e = portal_entry[k];
		uint32_t at = npc_floor_mark(7, LINK_MARKER, H.x[e], H.y[e], 0, BACK_DARK_FLAG + k - FIRST_BACK);
		if (at) npcs->script[npcs->n++] = at;
	}
}

bool lanhp_install(void) {
	if (!read_spots()) return false;
	NpcList npcs;
	memset(&npcs, 0, sizeof npcs);
	/* (its own decorations, BN6's four objects under the floor, their
	 * sprite asked for: else BN6 draws its placeholder, a white ball) */
	npcs.objects = mapslot_objects(LANHP_GROUP, LANHP_NUMBER);
	npc_objects_sprites(&npcs);
	mapslot_hp(true);
	courier(&npcs);
	gate(&npcs);
	lab(&npcs);
	spar(&npcs);
	archive(&npcs);
	back_marks(&npcs);
	bool ok = mapslot_install(LANHP_GROUP, LANHP_NUMBER, &npcs, NULL, 0) &&
		(H.warps = mapslot_own_warps(LANHP_GROUP, LANHP_NUMBER, H.arrive_x, H.arrive_y, 1)) != 0 &&
		mapslot_music_home(0, LANHP_GROUP, LANHP_NUMBER, SONG);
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

bool lanhp_on_gate(int x, int y) { return abs(x - GATE_X) <= GATE_REACH && abs(y - GATE_Y) <= GATE_REACH; }


void lanhp_arrival(int *x, int *y) {
	if (!read_spots()) { *x = *y = 0; return; }
	*x = H.arrive_x;
	*y = H.arrive_y;
}

void lanhp_portal(int k, int group, int number, int x, int y, int facing) {
	if (k < 0 || k >= LANHP_PORTALS) return;
	mapslot_warp(H.warps, portal_entry[k], group, number, x, y, facing);
}

int lanhp_portal_of(int entry) {
	for (int k = 0; k < LANHP_PORTALS; ++k) if (portal_entry[k] == entry) return k;
	return -1;
}

void lanhp_lit(unsigned lit, unsigned back) {
	for (int k = 0; k < LANHP_PORTALS; ++k) {
		int e = portal_entry[k];
		bool mark = (back >> k & 1) != 0, on = (lit >> k & 1) && !mark;
		/* (a link's own warp stays off, a way on's too: a link asks first,
		 * and its yes takes it, lanhp_take; the pink pad warps as BN6's) */
		if (on && e < FIRST_LINK) flag_clear(BN6_FLAG_WARP_OFF + e);
		else flag_set(BN6_FLAG_WARP_OFF + e);
		if (k >= FIRST_BACK) {
			if (mark) flag_clear(BACK_DARK_FLAG + k - FIRST_BACK);
			else flag_set(BACK_DARK_FLAG + k - FIRST_BACK);
		}
		if (e < FIRST_LINK) continue;
		if (on) flag_set(LINK_OPEN + e - FIRST_LINK);
		else flag_clear(LINK_OPEN + e - FIRST_LINK);
	}
}

int lanhp_portal_ahead(int x, int y, int face) {
	/* (BN6's own probe for A, then two and three times as far: a link
	 * square is flat, and MegaMan checks it from its edge) */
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

static PadArt portal_art(int k) {
	int e = portal_entry[k];
	if (k == 0) return (PadArt){ H.x[e] - PINK_FRONT, H.y[e] + PINK_FRONT, PINK_ACROSS, PINK_DOWN };
	return (PadArt){ H.x[e], H.y[e], PAD_MARK_ACROSS, PAD_MARK_DOWN };
}

int lanhp_portal_near(int x, int y, int reach) {
	if (!read_spots()) return -1;
	for (int k = 0; k < LANHP_PORTALS; ++k) {
		int e = portal_entry[k];
		PadArt art = portal_art(k);
		if ((x >= H.x0[e] - reach && y >= H.y0[e] - reach && x < H.x1[e] + 8 + reach && y < H.y1[e] + 8 + reach) || pad_art_on(&art, x, y, reach)) return k;
	}
	return -1;
}

bool lanhp_pad_take(int x, int y) {
	int e = portal_entry[0];
	if (lanhp_portal_near(x, y, 0) != 0 || flag_get(BN6_FLAG_WARP_OFF + e) || emu_read8(BN6_WARP_PENDING)) return false;
	emu_warp_link(e);
	return true;
}

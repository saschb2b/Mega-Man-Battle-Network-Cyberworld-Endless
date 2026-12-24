/* reward_pick.h. The offers a layer's scripts made, the flags their
 * scripts set to open one, its keys and the script its choice runs. */
#include "reward_pick.h"

#include <stdio.h>
#include <string.h>

#include "audio.h"
#include "blockers.h"
#include "bn6.h"
#include "director.h"
#include "chip_entry.h"
#include "chip_worth.h"
#include "data.h"
#include "director_folder.h"
#include "director_save.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "meta.h"
#include "loot.h"
#include "pet_look.h"
#include "platform.h"
#include "reward_pick_state.h"
#include "run.h"
#include "talk.h"

PickState RP;

static PickOffer offers[PICK_KINDS], reroll;
static bool offered[PICK_KINDS];
static int due = -1;   /* a choice's script to start, once the game takes it */
static void (*pick_cb)(int idx);   /* dynamic pick callback (NULL for archive scripts) */

void reward_pick_reroll(const PickOffer *o) { reroll = *o; }

void reward_pick_offer(int kind, const PickOffer *o) {
	if (kind < 0 || kind >= PICK_KINDS || !o) return;
	offers[kind] = *o;
	int room = kind == PICK_WORKSHOP ? PICK_ROOM : PICK_MOST;
	if (offers[kind].n > room) offers[kind].n = (uint8_t)room;
	offered[kind] = true;
}

int reward_pick_rows(void) { return RP.o.n + (RP.o.frags > 0); }

/* Browsing Guardian Data or the workshop's list is deliberate. The first
 * row still needs the full pause if the player only paged through the last
 * dialogue. Moving never carries a held or repeatedly pressed A into a
 * pick. */
bool reward_pick_ready(void) {
	bool browsed = (RP.kind == PICK_DRAFT || RP.kind == PICK_WORKSHOP) && RP.moved > 0;
	return !roll_asking() && !RP.work && (browsed || RP.t + 1 >= PICK_SEEN) && RP.rest >= PICK_REST;
}

/* A choice's variant `mark` (a code, a colour), its count `held` more:
 * listed once, in the order they come */
static void add_held(int k, int mark, int held) {
	int i = 0;
	while (i < RP.nvar[k] && RP.var[k][i] != mark) ++i;
	if (i == RP.nvar[k]) {
		if (i >= PICK_VARIANTS) return;
		RP.var[k][i] = (uint8_t)mark;
		++RP.nvar[k];
	}
	RP.var_held[k][i] = (uint8_t)(RP.var_held[k][i] + held > 99 ? 99 : RP.var_held[k][i] + held);
}

/* A chip's codes, the one offered among them, and its copies in each in
 * the Folder and the Pack */
static void chip_held(int k, const uint16_t *folder, const uint16_t *pack, const uint8_t *copies, int np) {
	const PickChoice *c = &RP.o.c[k];
	ChipInfo ci;
	chip_info(c->id, &ci);
	for (int i = 0; i < ci.ncodes && i < PICK_VARIANTS; ++i) add_held(k, ci.codes[i] == '*' ? 26 : ci.codes[i] - 'A', 0);
	add_held(k, c->code, 0);
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i)
		if (folder[i] && chip_entry_id(folder[i]) == c->id) add_held(k, (int)chip_entry_code(folder[i]), 1);
	for (int i = 0; i < np; ++i)
		if (chip_entry_id(pack[i]) == c->id) add_held(k, (int)chip_entry_code(pack[i]), copies[i]);
}

/* A program's colours, and its copies of each on MegaMan's board (as the
 * draft counts them, run.programs) */
static void program_held(int k) {
	int p = RP.o.c[k].id, part, color;
	/* (a variant of no colour of the six, BN6's records' blank ones, not
	 * listed) */
	for (int v = 0; v < 4; ++v)
		if (navicust_part(p * 4 + v, &part, &color) && color >= 1 && color <= 6) add_held(k, color, 0);
	for (int i = 0; i < (int)sizeof run.programs && run.programs[i]; ++i)
		if (run.programs[i] / 4 == p && navicust_part(run.programs[i], &part, &color) && color >= 1 && color <= 6) add_held(k, color, 1);
}

#define PICK_PACK_MOST 1024   /* the Pack's entries read at most, a chip in a code each (order_sort.c's) */
static void count_held(void) {
	static uint16_t folder[BN6_FOLDER_ENTRIES], pack[PICK_PACK_MOST];
	static uint8_t copies[PICK_PACK_MOST];
	director_folder_now(folder);
	int np = director_pack_now(pack, copies, PICK_PACK_MOST), hp;
	director_megaman_hp(&hp, &RP.max_hp);
	RP.purse = (int)emu_read32(BN6_BUGFRAGS);
	/* (HPMemory's offer at BN6's soft cap is none: out of the pick, the other choices in its place, issue 934) */
	int room = (int)BN6_HP_MEMORY_LIMIT - emu_read16(BN6_NAVI_BASE_MAX_HP);
	RP.hp_room = room;
	if (room <= 0)
		for (int k = 0; k < RP.o.n && k < PICK_MOST; ++k)
			if (RP.o.c[k].what == PICK_HP) {
				for (int j = k; j + 1 < RP.o.n && j + 1 < PICK_MOST; ++j) RP.o.c[j] = RP.o.c[j + 1];
				--RP.o.n;
				break;
			}
	for (int k = 0; k < RP.o.n && k < PICK_MOST; ++k) {
		if (RP.o.c[k].what == PICK_CHIP) chip_held(k, folder, pack, copies, np);
		else if (RP.o.c[k].what == PICK_PROGRAM) program_held(k);
		else if (RP.o.c[k].what == PICK_HP) {
			int gain = RP.o.c[k].id * 20;
			RP.hp_gain = gain > room ? room : gain;
		}
	}
}

bool vault_locked(int kind) {
	if (kind == PICK_VAULT) return D.objs.vault_count < meta_vault_need(run.depth);
	return (kind == PICK_ORDER || kind == PICK_OFFICIAL) && !flag_get(LAYER_CLEARED_FLAG);
}

static void open_kind(int kind) {
	memset(&RP, 0, sizeof RP);
	RP.up = true;
	RP.kind = kind;
	RP.vault = kind == PICK_VAULT || kind == PICK_ORDER || kind == PICK_OFFICIAL;
	if (RP.vault) {
		RP.locked = vault_locked(kind);
		Sprite *cube = sprite_get(SPR_OBJECT, SECURITY_CUBE_SPRITE);
		if (cube) anim_play(&RP.cube, cube, 0);
		platform_picture_taps(true);
		audio_sfx(RP.locked ? SFX_SELECT : SFX_CHIP_SELECT);
		/* No rows, scripts or chip IDs exposed while the lock holds. */
		if (RP.locked) return;
	}
	if (kind == PICK_GIFT && reroll.n) RP.roll = D.gift_rerolled ? ROLL_USED : ROLL_READY;
	RP.o = RP.roll == ROLL_USED ? reroll : offers[kind];
	count_held();
}

void reward_pick_open_cb(int kind, const PickOffer *o, void (*on_pick)(int idx)) {
	if (kind < 0 || kind >= PICK_KINDS || !o || o->n == 0) return;
	reward_pick_offer(kind, o);
	pick_cb = on_pick;
	open_kind(kind);
}

/* The pick its script asked for: its kind's bits and REWARD_PICK_FLAG as
 * SetEventFlag set them (director_pick_flag), never as the flags read.
 * BN6's own save (BN6_SAVE_GAME, after every trade among others)
 * holds the RAM from 0x02000000 XOR-masked with a key of the save's
 * (BN6_SAVE_KEY, bn6_save.h) while it writes the cartridge, some eight frames with
 * the chat box shut: read then, the flags were the key's bits, and a
 * trader's trade whose key held 0x147C's opened the layer's vault, or
 * any pick its other bits named, over the save; the flags cleared on
 * masked bytes were set again as it unmasked them (issue #734). */
static bool asked;
static int asked_kind;

void director_pick_flag(int flag) {
	if (flag >= REWARD_KIND_FLAG && flag < REWARD_KIND_FLAG + REWARD_KIND_BITS) asked_kind |= 1 << (flag - REWARD_KIND_FLAG);
	else if (flag == REWARD_PICK_FLAG) asked = true;
}

void director_pick_watch(void) {
	if (!D.active) {
		asked = false;
		asked_kind = 0;
		return;
	}
	if (due >= 0 && talk_script(D.objs.archive, due)) due = -1;
	/* (the chat box closed first: its last box showed again under the
	 * game as the screen left) */
	if (RP.up || !asked || emu_read8(BN6_CHATBOX)) return;
	int kind = asked_kind;
	asked = false;
	asked_kind = 0;
	/* (the pick's script has ended, the RAM its own: its flags go with it) */
	for (int b = 0; b < REWARD_KIND_BITS; ++b) flag_clear(REWARD_KIND_FLAG + b);
	flag_clear(REWARD_PICK_FLAG);
	if (kind == PICK_WORKSHOP) workshop_open();
	else if (kind < PICK_KINDS && offered[kind] && offers[kind].n > 0) open_kind(kind);
}

static void choose(int script, int idx) {
	if (RP.vault) {
		platform_picture_taps(false);
		audio_sfx(idx < 0 ? SFX_CANCEL : SFX_CHIP_OK);
	}
	RP.up = false;
	if (pick_cb) {
		void (*cb)(int) = pick_cb;
		pick_cb = NULL;
		cb(idx);
		return;
	}
	due = script;
}

/* As on the Request BBS, review the decision in the existing page.
 * Keep the cursor in place and let A rest again on the replacement. */
static bool roll_gifts(uint32_t now) {
	if (RP.roll == ROLL_READY && (now & KEY_R)) {
		RP.roll = ROLL_NO;
		audio_sfx(SFX_SELECT);
		return true;
	}
	if (!roll_asking()) return false;
	if ((now & (KEY_B | KEY_R)) || ((now & KEY_A) && RP.roll == ROLL_NO)) {
		RP.roll = ROLL_READY;
		RP.moved = RP.t;
		audio_sfx(SFX_CANCEL);
	} else if (now & KEY_A) {
		keep_gift_reroll();
		int cursor = RP.cursor, t = RP.t;
		uint32_t keys = RP.was;
		open_kind(PICK_GIFT);
		RP.cursor = cursor < RP.o.n ? cursor : 0;
		RP.t = RP.moved = t;
		RP.was = keys;
		audio_sfx(SFX_CONFIRM);
	} else if (now & (KEY_LEFT | KEY_RIGHT)) {
		RP.roll = RP.roll == ROLL_NO ? ROLL_YES : ROLL_NO;
		audio_sfx(SFX_CURSOR);
	}
	return true;
}

/* The workshop's A: its price paid, and the work on the screen before it
 * closes; a purse too light takes nothing */
static void work(void) {
	bool paid = RP.o.c[RP.cursor].price <= RP.purse;
	audio_sfx(paid ? SFX_COMPRESS : SFX_ERROR);
	RP.work = paid;
}

static bool working(void) {
	if (!RP.work) return false;
	if (++RP.work > PICK_WORK) choose(-1, RP.cursor);
	return true;
}

static void act(uint32_t now, bool ready) {
	if ((now & KEY_A) && ready) {
		if (RP.kind == PICK_WORKSHOP) work();
		/* (the choice's script, or the skip's from its row) */
		else choose(RP.cursor < RP.o.n ? RP.o.c[RP.cursor].script : RP.o.skip, RP.cursor);
	} else if (now & KEY_B) {
		/* (a skip with a row: B goes to it, A takes it; a vault's leaves) */
		if (RP.o.frags > 0) RP.cursor = RP.o.n;
		else if (RP.o.skip == PICK_B_LEAVES) choose(-1, -1);
		else if (RP.o.skip >= 0) choose(RP.o.skip, -1);
	}
}

/* A locked cube takes a dismissal. While a vault opens, only Back
 * reaches the list so the player can still leave. */
static bool vault_waiting(uint32_t now, bool tap) {
	if (RP.cube.spr && (RP.locked || RP.t < VAULT_OPEN)) {
		if (!RP.locked && RP.t == VAULT_RELEASE) anim_play(&RP.cube, RP.cube.spr, 1);
		else anim_update(&RP.cube);
	}
	if (RP.locked) {
		if (RP.t >= 12 && (tap || (now & (KEY_A | KEY_B)))) choose(-1, -1);
		return true;
	}
	if (RP.vault && RP.t == VAULT_RELEASE) audio_sfx(SFX_SELECT);
	return RP.vault && RP.t < VAULT_OPEN && !(now & KEY_B);
}

static bool vault_list_hit(int x, int y, int rows) {
	return x >= P.core_x + VAULT_LIST_X && x < P.core_x + CORE_W &&
	       y >= P.core_y + VAULT_LIST_Y && y < P.core_y + VAULT_LIST_Y + rows * VAULT_ROW;
}

void director_pick_keys(uint32_t keys) {
	if (!RP.up) return;
	/* (as the cursor showed it the frame before) */
	bool ready = reward_pick_ready();
	++RP.t;
	uint32_t now = keys & ~RP.was;
	RP.was = keys;
	RP.rest = keys & KEY_A ? 0 : RP.rest + 1;
	int x, y;
	bool tap = RP.vault && platform_tap(&x, &y);
	if (vault_waiting(now, tap) || working()) return;
	int open = RP.kind == PICK_DRAFT || RP.kind == PICK_WORKSHOP ? LOOK_FADE_IN : PICK_LOCK;
	if (RP.t < open || roll_gifts(now)) return;
	int rows = reward_pick_rows(), was = RP.cursor;
	if (tap && vault_list_hit(x, y, rows)) {
		int row = (y - P.core_y - VAULT_LIST_Y) / VAULT_ROW;
		now = row == was ? KEY_A : 0;
		RP.cursor = row;
	}
	if (now & KEY_UP) RP.cursor = (RP.cursor + rows - 1) % rows;
	else if (now & KEY_DOWN) RP.cursor = (RP.cursor + 1) % rows;
	else act(now, ready);
	if (RP.cursor != was) {
		RP.moved = RP.t;
		if (RP.vault) audio_sfx(SFX_CHIP_CURSOR);
		else if (RP.kind == PICK_GIFT || RP.kind == PICK_WORKSHOP) audio_sfx(SFX_CURSOR);
	}
}

bool director_pick_shown(void) { return RP.up; }

void director_pick_shut(void) {
	if (RP.up && RP.vault) platform_picture_taps(false);
	RP.up = false;
	due = -1;
	pick_cb = NULL;
	asked = false;
	asked_kind = 0;
}

/* The chips actually offered, including a pack's extras. */
static void describe_gift(FILE *f, const PickChoice *c) {
	ChipInfo ci;
	chip_info(c->id, &ci);
	fprintf(f, "giftlead %s %s\ngiftpower %d\ngiftpack %d", c->archived ? "archive" : "support",
		chip_direct(c->id) ? "direct" : "other", ci.power, 1 + c->more);
	int fits = 0;
	for (int k = 0; k <= c->more && k <= PICK_MORE; ++k) {
		int id = k ? c->more_id[k - 1] : c->id;
		int code = k ? c->more_code[k - 1] : c->code;
		int letter = code == CHIP_CODE_STAR ? '*' : 'A' + code;
		fprintf(f, " %d%c", id, letter);
		bool matches = letter == '*';
		for (int j = 0; j < 3; ++j) matches |= run.codes[j] == code + 1;
		if (matches && !loot_folder_full(id)) ++fits;
	}
	fprintf(f, "\ngiftfits %d\n", fits);
	static const char *const rolls[] = { "off", "ready", "no", "yes", "used" };
	fprintf(f, "giftroll %s\n", rolls[RP.roll]);
}

/* A pick in the state's words (director_describe's; tests/scenarios reads
 * them): which it is, what each row offers (a chip or a program by its
 * id, HPMemory by how many) and of which kind (a chip attacks or helps:
 * chip_worth.h), its rows (the skip's among them), the
 * cursor's row (`pickrow` from 0, `pickat` K/N as a player counts it) and
 * what that row is (`pickof` chip, program, hp or skip), and whether an A
 * would take it yet. Reads alone. */
void director_pick_describe(FILE *f) {
	static const char *const kinds[PICK_KINDS] = { "draft", "vault", "order", "official", "server", "copy", "gift", "workshop", "relay", "friend" };
	static const char *const what[3] = { "chip", "program", "hpmemory" };
	static const char *const of[3] = { "chip", "program", "hp" };
	if (!RP.up) return;
	if (RP.locked) {
		fprintf(f, "vaultlock %s\n", kinds[RP.kind]);
		return;
	}
	fprintf(f, "pick %s\noffers", kinds[RP.kind]);
	for (int k = 0; k < RP.o.n; ++k) fprintf(f, " %s:%d", what[RP.o.c[k].what % 3], RP.o.c[k].id);
	fprintf(f, "%s\nofferkinds", RP.o.frags > 0 ? " bugfrags" : "");
	for (int k = 0; k < RP.o.n; ++k)
		fprintf(f, " %s", RP.o.c[k].what % 3 ? what[RP.o.c[k].what % 3] : chip_attacks(RP.o.c[k].id) ? "attacks" : "helps");
	fprintf(f, "\npickrows %d\npickrow %d\npickat %d/%d\npickof %s\npickready %s\n", reward_pick_rows(),
		RP.cursor, RP.cursor + 1, reward_pick_rows(), RP.cursor < RP.o.n && RP.o.c[RP.cursor].what <= PICK_HP ? of[RP.o.c[RP.cursor].what] : "skip",
		reward_pick_ready() ? "yes" : "no");
	if (RP.kind == PICK_WORKSHOP)
		fprintf(f, "workprice %d\nworkfits %d\nworking %s\n", RP.o.c[RP.cursor].price, RP.o.c[RP.cursor].lets, RP.work ? "yes" : "no");
	if (RP.kind == PICK_GIFT)
		for (int k = 0; k < RP.o.n; ++k)
			if (RP.o.c[k].what == PICK_CHIP) describe_gift(f, &RP.o.c[k]);
}

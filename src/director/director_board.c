/* The NaviCust's board watched (docs/game/navicust.md): the programs placed
 * and left off, what fits, its bugs as the RUN leaves them, the Spins and
 * the TagChip system the profile holds, compression codes and RegUps. */
#include "director_board.h"

#include <stdio.h>
#include <stddef.h>
#include <string.h>

#include "board_words.h"
#include "boss.h"
#include "cinema.h"
#include "debug.h"
#include "devtools.h"
#include "director.h"
#include "director_folder.h"
#include "director_state.h"
#include "emu.h"
#include "floors.h"
#include "forms.h"
#include "gamecall.h"
#include "guardians.h"
#include "meta.h"
#include "save.h"
#include "save_blob.h"
#include "souls.h"
#include "super_boss.h"
#include "talk.h"
#include "xncp.h"

static bool free_to_speak(void);

/* The programs seen on the board since the run went on (a variant a bit):
 * one taken off since was the player's choice, and MegaMan told a
 * playtester to install the SlipRunr he had just taken off, three times
 * (session 63). And those MegaMan has said all about, off the board:
 * after that, L's word is a line, and only where it fits as the board
 * stands (another heard the same five boxes on HP+100, which needed a
 * Spin, five times in two layers, after the PET, in L's words and after
 * each battle). A new run forgets both; a CONTINUE takes them back. */
static uint8_t placed_seen[NAVICUST_VARIANTS / 8 + 1];
static uint8_t off_explained[NAVICUST_VARIANTS / 8 + 1];

static bool bit_of(const uint8_t *set, int v) { return set[v >> 3] >> (v & 7) & 1; }
static void bit_set(uint8_t *set, int v) { set[v >> 3] |= (uint8_t)(1 << (v & 7)); }

/* Whether MegaMan has said all about program variant v off the board */
bool off_board_explained(int v) { return bit_of(off_explained, v); }
void off_board_explain(int v) { bit_set(off_explained, v); }

/* (a program taken off leaves its slot empty and the others in theirs, and
 * the next one placed takes the first empty one: bn6f sub_813BA48,
 * sub_813BA08) */
int director_board_program(int slot) {
	int v = emu_read16(BN6_NAVICUST_PLACED + (uint32_t)slot * 8);
	return v < NAVICUST_VARIANTS ? v : 0;
}

static void placed_note(void) {
	for (int e = 0; e < BN6_NAVICUST_SLOTS; ++e) {
		int id = director_board_program(e);
		if (id) bit_set(placed_seen, id);
	}
}

void off_board_forget(void) {
	memset(placed_seen, 0, sizeof placed_seen);
	memset(off_explained, 0, sizeof off_explained);
}

/* ... kept beside the checkpoint, for the run whose seed it names: a
 * CONTINUE had forgotten both, and a playtester heard a program's whole
 * reminder again after each one (session 65) */
#define BOARD_NOTE_MAGIC 0x42524432u   /* "BRD2": a bit a variant to program 48's (BRD1's ended at 46's; one of those is forgotten, a reminder heard once more) */
typedef struct { uint32_t seed; uint8_t placed[sizeof placed_seen], explained[sizeof off_explained]; } BoardNote;
_Static_assert(sizeof(BoardNote) == 56 && offsetof(BoardNote, seed) == 0 && offsetof(BoardNote, placed) == 4 &&
	offsetof(BoardNote, explained) == 29, "Board save layout changed");

void off_board_save(void) {
	BoardNote b;
	memset(&b, 0, sizeof b);   /* (its padding too: the blob is written whole) */
	b.seed = run.seed;
	memcpy(b.placed, placed_seen, sizeof b.placed);
	memcpy(b.explained, off_explained, sizeof b.explained);
	save_write_blob("run.board", BOARD_NOTE_MAGIC, &b, sizeof b);
}

void off_board_load(void) {
	BoardNote b;
	off_board_forget();
	if (!save_read_blob("run.board", BOARD_NOTE_MAGIC, &b, sizeof b) || b.seed != run.seed) return;
	memcpy(placed_seen, b.placed, sizeof placed_seen);
	memcpy(off_explained, b.explained, sizeof off_explained);
}

/* A program MegaMan has that is not on the NaviCust's board (the key
 * items count a program whether placed or not; the board's list holds the
 * placed ones): its name, "" for one outside the draft's pool, NULL for
 * none. A playtester played two acts believing a Guardian Data's UnderSht
 * was running. */
const char *program_off_board(int *variant) {
	static char name[16];
	uint32_t items = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_ITEMS);
	*variant = 0;
	for (int v = 4; v < NAVICUST_VARIANTS; ++v) {
		int owned = emu_read8(items + BN6_PROGRAM_ITEMS + (uint32_t)v), placed = 0, kind, color;
		/* (no program's: the list's own RUN! is a key item too, held from the NaviCust's first visit on, and SoulT+1's come after it) */
		if (!owned || bit_of(placed_seen, v) || !navicust_part(v, &kind, &color)) continue;
		for (int e = 0; e < BN6_NAVICUST_SLOTS; ++e) placed += director_board_program(e) == v;
		if (owned <= placed) continue;
		*variant = v;
		const char *about = navicust_about(v / 4);
		const char *colon = about ? strchr(about, ':') : NULL;
		snprintf(name, sizeof name, "%.*s", colon ? (int)(colon - about) : 0, colon ? about : "");
		return name;
	}
	return NULL;
}

/* A program variant's shape as the PET has it: compressed where its code
 * was entered (BN6's flags BN6_FLAG_COMPRESSED + variant, which the
 * NaviCust's shapes read; a playtester's two compressed Custom1 fit, and
 * MegaMan said the second would not: issue #54). Not the draft's, made
 * with the layer before a CONTINUE's state is back: that goes by the codes
 * the profile knows (navicust_set_codes). */
static bool shape_with(int v, int program, NaviShape *out) {
	/* (`program`'s compressed whatever the PET says: 0 none) */
	return navicust_shape_as(v, v / 4 == program || flag_get(BN6_FLAG_COMPRESSED + v), out);
}
static bool shape_now(int v, NaviShape *out) { return shape_with(v, 0, out); }

/* The NaviCust's board as the game has it: the variants on it, then those
 * MegaMan has that are not, where they fit beside them (a program left
 * off because it cannot fit is left out); how many. */
int board_programs(uint8_t *out, int max) {
	uint32_t items = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_ITEMS);
	int n = 0, w, h;
	navicust_board(key_item(SCRIPTS_EXP_MEMORY), &w, &h);
	NaviShape s[10];
	int ns = 0;
	for (int e = 0; e < BN6_NAVICUST_SLOTS && n < max; ++e) {
		int id = director_board_program(e);
		if (!id) continue;
		out[n++] = (uint8_t)id;
		if (ns < 10 && shape_now(id, &s[ns])) ++ns;
	}
	if (items < BN6_EWRAM || items >= BN6_EWRAM_END) return n;
	for (int v = 4; v < NAVICUST_VARIANTS && n < max && ns < 10; ++v) {
		int owned = emu_read8(items + BN6_PROGRAM_ITEMS + (uint32_t)v), placed = 0;
		for (int i = 0; i < n; ++i) placed += out[i] == v;
		for (int k = placed; k < owned && n < max && ns < 10; ++k) {
			if (!shape_now(v, &s[ns]) || !navicust_pack(s, ns + 1, w, h)) break;
			out[n++] = (uint8_t)v;
			++ns;
		}
	}
	return n;
}

/* A copy of program `p`, in the first of its colours the ROM draws, given
 * as BN6 gives one (its check beside its count: the NaviCust lists no
 * other); whether there was one to give */
static bool dev_give_program(int p, uint32_t items, uint32_t check) {
	for (int v = p * 4; v < p * 4 + 4; ++v) {
		NaviShape s;
		if (!navicust_shape(v, &s) || !s.color) continue;
		uint32_t id = BN6_PROGRAM_ITEMS + (uint32_t)v;
		if (!emu_read8(items + id)) emu_write8(items + id, 1);
		emu_write8(check + id, (uint8_t)(emu_read8(BN6_KEY_ITEM_SEEDS + id) ^ 0x55));
		return true;
	}
	return false;
}

/* --dev programs=N: a copy of each of the first N programs, the
 * NaviCustomizer's list, for a capture; program=P one of P besides (a
 * draft's held count) */
void dev_programs(void) {
	uint32_t items = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_ITEMS), check = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_CHECK);
	if ((dev.programs <= 0 && dev.program <= 0) || items < BN6_EWRAM || items >= BN6_EWRAM_END || check < BN6_EWRAM || check >= BN6_EWRAM_END) return;
	for (int p = 1, given = 0; p < 47 && given < dev.programs; ++p) given += dev_give_program(p, items, check);
	if (dev.program > 0 && dev.program < NAVICUST_VARIANTS / 4) dev_give_program(dev.program, items, check);
}

/* Whether variant `v` fits the board beside the programs placed on it,
 * copies of it among them (a second Custom1 beside the first: issue #54),
 * each as the PET has it, and `program`'s compressed whatever the PET says
 * (the workshop's, before it is bought; 0 none). */
bool fits_beside_with(int v, int program) {
	int w, h, ns = 0;
	navicust_board(key_item(SCRIPTS_EXP_MEMORY), &w, &h);
	NaviShape s[10];
	for (int e = 0; e < BN6_NAVICUST_SLOTS && ns < 9; ++e)
		if (shape_with(director_board_program(e), program, &s[ns])) ++ns;
	return !shape_with(v, program, &s[ns]) || navicust_pack(s, ns + 1, w, h);
}

bool fits_beside_placed(int v) { return fits_beside_with(v, 0); }

/* The NaviCust's rotations (key items 0x50-0x55, one a colour: white,
 * yellow, pink, red, blue, green; "Lets you rotate white parts with the L
 * and R Button"): BN6 hands them out over its story; a run has those the
 * profile found in the net, one a run (docs/game/meta/), and no other: a
 * program of another colour lies as its record draws it, and the drafts
 * offer only what fits so (navicust_set_spins). */
void grant_spins(void) {
	uint32_t items = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_ITEMS), check = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_CHECK);
	if (items < BN6_EWRAM || items >= BN6_EWRAM_END || check < BN6_EWRAM || check >= BN6_EWRAM_END) return;
	/* (the count and the item's check, its seed ^ 0x55, as the game's own
	 * giving writes them: a count without it reads as none) */
	unsigned held = meta_spins();
	for (uint32_t c = 1; c <= 6; ++c) {
		uint32_t id = 0x4F + c;
		uint8_t want = (uint8_t)(emu_read8(BN6_KEY_ITEM_SEEDS + id) ^ 0x55);
		if (held >> (c - 1) & 1) {
			if (!emu_read8(items + id) || emu_read8(check + id) != want) {
				emu_write8(items + id, 1);
				emu_write8(check + id, want);
			}
		} else if (emu_read8(items + id)) emu_write8(items + id, 0);
	}
	/* (and the TagChip system, Chaud's first clearance's: issue #51) */
	uint8_t want = (uint8_t)(emu_read8(BN6_KEY_ITEM_SEEDS + SCRIPTS_TAG_CHIP) ^ 0x55);
	if (rival_clearance() >= 1 && (!emu_read8(items + SCRIPTS_TAG_CHIP) || emu_read8(check + SCRIPTS_TAG_CHIP) != want)) {
		emu_write8(items + SCRIPTS_TAG_CHIP, 1);
		emu_write8(check + SCRIPTS_TAG_CHIP, want);
	}
}

void drafts_sync(void) {
	uint64_t codes = 0;
	for (int p = 1; p < NAVICUST_PROGRAMS; ++p) codes |= (uint64_t)profile_code_entered(p) << p;
	navicust_set_codes(codes);
	navicust_set_spins(meta_spins());
}

/* The Spins as the profile has them, in the game's key items and the
 * drafts: as a layer is made and after a checkpoint's state (a run saved
 * by an older build held all six) */
void spins_sync(void) {
	drafts_sync();
	grant_spins();
}

/* SoulT+1's place in the layer about to be offered (docs/game/navicust.md,
 * 11; navicust_set_soul), by the run's form (docs/game/meta/forms.md):
 * open while the run held a Soul as the layer was made (forms_held_layer:
 * the same on a CONTINUE's rebuild) or its guardian gives one it held none
 * of, whose draft it leads; never in CROSS, which holds no Soul and is
 * given none, nor where the core has no program 48 (BN5's ROM not read).
 * A run of before forms (the mix) by BN5's Souls alone, as it was: a
 * guardian of Team Colonel's or Team ProtoMan's whose Soul it lacks. */
void soult_sync(void) {
	bool mix = run.form == RUN_FORM_MIX, souls = mix || run.form == RUN_FORM_SOUL_BN5 || run.form == RUN_FORM_SOUL_BN4;
	unsigned held = mix ? souls_layer_bn5() : forms_held_layer();
	bool gives = false;
	for (int i = 0; i < layer.nobj; ++i) {
		int navi = layer.obj[i].param;
		if (layer.obj[i].type != OBJ_BOSS) continue;
		/* (the Cybeast and Bass pay no Soul: forms_after_boss) */
		if (mix) gives = (guardian_older(navi) || guardian_team(navi)) && !(held >> (guardian_bn5_ai(navi) - 1) & 1);
		else gives = souls && !super_boss(navi) && forms_pay(run.form, navi, held, run.layer_seed) != 0;
	}
	navicust_set_soul(xncp_installed() && souls && (held || gives), gives);
}

/* The floor of the act after the layer's guardian, for his draft
 * (docs/game/navicust.md, 2): the area the run planned for it, as this run
 * draws it. */
void floor_sync(void) {
	int answer[2] = { 0, 0 }, biome = biome_for_depth(run.depth + 1), tiles = run_dress(biome);
	if (run.side_kind == LAYER_NORMAL && is_boss_depth(run.depth))
		navicust_floor(floors_share(biome, tiles, NAVICUST_HOLES), floors_share(biome, tiles, NAVICUST_BAD_FLOOR), answer);
	navicust_set_floor(answer);
	if (answer[0] && emu_debug_on()) fprintf(stderr, "floor: area %d (%d) asks for program %d, then %d\n", biome, tiles, answer[0], answer[1]);
}

/* A key item the game gave (EV_ITEM_GIVEN): a ScrtData, which MegaMan
 * says is for; the run's Spin, from its Mystery Data, which the profile
 * keeps and MegaMan says what it does. */
void item_given(int item) {
	looks_item_given(item, D.objs.look_palette);
	if (item >= SCRIPTS_REG_UP1 && item <= SCRIPTS_REG_UP1 + 2) D.reg_due = true;
	if (item == SCRIPTS_SECRET_DATA) {
		int n = key_item(SCRIPTS_SECRET_DATA);
		if (n > run.fragments && D.objs.fragment_found >= 0) D.fragment_due = true;
		run.fragments = n;
	}
	int c = D.objs.spin_colour;
	if (c && item == 0x4F + c && !(meta_spins() >> (c - 1) & 1)) {
		meta_spin_found(c);
		navicust_set_spins(meta_spins());
		D.spin_due = D.objs.spin_found >= 0;
	}
}

void spin_watch(void) {
	if (D.spin_due && !boss_cinematic() && !boss_fighting() && cinema_input_mode() == CINEMA_FREE &&
		talk_script(D.objs.archive, D.objs.spin_found))
		D.spin_due = false;
	/* (and MegaMan's palettes got: docs/game/looks-earning.md, Earning) */
	if (!D.spin_due) looks_due_frame();
}

/* MegaMan's words on Reg memory as a RegUp is found (issue #51): what it
 * is for, the first time in any run, else how much there is now; and once,
 * for a profile whose Chaud's clearance came before the TagChip system did,
 * what that does (a first clearance has Chaud say it). Said once the
 * PET's return has calmed, as code_watch's. */
void reg_watch(void) {
	if (D.pet_seen || !free_to_speak()) return;
	int reg = emu_read8(BN6_NAVI_REG), kind;
	if (D.reg_due && !profile.reg_taught) kind = REG_LESSON;
	else if (D.reg_due) kind = REG_UP;
	else if (rival_clearance() >= 1 && !profile.tag_taught) kind = REG_TAGCHIP;
	else return;
	if (!talk_start(reg_words(kind, reg), FACE_MEGAMAN)) return;
	if (D.reg_due) profile.reg_taught = 1;
	else profile.tag_taught = 1;
	D.reg_due = false;
	profile_save();
}

/* A compression code entered on the NaviCust screen (BN6 sets the flags of
 * the program's four colours at once), the first time in any run: into the
 * profile's codebook, Dad's Compression mail made again with it, and MegaMan
 * says where it is kept (issue #50). */
void code_watch(void) {
	for (int p = 1; p < NAVICUST_PROGRAMS; ++p) {
		if (profile_code_entered(p) || !navicust_in_pool(p) || !flag_get(BN6_FLAG_COMPRESSED + p * 4)) continue;
		profile_code_note(p);
		profile_save();
		D.pet_refreshed = false;
		D.code_due = p;
	}
	/* (once bug_watch has taken the PET's return, its frames calm: said as
	 * the PET closed, the box was drawn over its fading screen, garbled) */
	const char *about = D.code_due ? navicust_about(D.code_due) : NULL;
	if (!about || D.pet_seen || !free_to_speak()) return;
	if (talk_start(compressed_words(about), FACE_MEGAMAN)) D.code_due = 0;
}

/* The codes the profile knows, entered for MegaMan as a run begins (docs/
 * docs/game/meta/compression-codes.md): the flags of each program's four colours
 * set, as BN6's code input sets them, so the NaviCust lists it compressed;
 * its code entered again undoes it, as in BN6. Not on a program placed on
 * the board, whose cells the grid holds (none in a fresh game). A
 * CONTINUE's state keeps the flags as the player left them. */
void codes_bring(void) {
	/* (codes=N: the first N programs' codes known, as if entered in a run
	 * before, docs/devtools/) */
	for (int p = 1, known = 0; p < NAVICUST_PROGRAMS && known < dev.codes; ++p) {
		char code[12];
		if (!navicust_code(p, code)) continue;
		if (!profile_code_entered(p)) { profile_code_note(p); profile_save(); }
		++known;
	}
	for (int p = 1; p < NAVICUST_PROGRAMS; ++p) {
		char code[12];
		bool placed = false;
		if (!profile_code_entered(p) || !navicust_code(p, code)) continue;
		for (int e = 0; e < BN6_NAVICUST_SLOTS && !placed; ++e) placed = director_board_program(e) / 4 == p;
		for (int v = p * 4; v < p * 4 + 4 && !placed; ++v) flag_set(BN6_FLAG_COMPRESSED + v);
	}
}

/* The game's board: its grid, its programs from their records and its size;
 * none of them (n 0) without a ROM's records. */
NaviBoard board_now(void) {
	static NaviPart parts[BN6_NAVICUST_SLOTS];
	static uint8_t grid[NAVICUST_GRID * NAVICUST_GRID];
	static char names[BN6_NAVICUST_SLOTS][16];
	NaviBoard b = { grid, parts, 0, 0, 0 };
	navicust_board(key_item(SCRIPTS_EXP_MEMORY), &b.w, &b.h);
	if (!R.data || !R.layout || !R.layout->navicust_programs) return b;
	for (int i = 0; i < BN6_NAVICUST_SLOTS; ++i) {
		int v = director_board_program(i);
		const char *about = v ? navicust_about(v / 4) : NULL, *colon = about ? strchr(about, ':') : NULL;
		int kind, color;
		parts[i] = (NaviPart){ NULL, -1, 0 };
		if (!navicust_part(v, &kind, &color)) continue;
		snprintf(names[i], sizeof names[0], "%.*s", colon ? (int)(colon - about) : 0, colon ? about : "");
		parts[i] = (NaviPart){ colon ? names[i] : NULL, kind, color };
		b.n = i + 1;
	}
	for (int i = 0; i < NAVICUST_GRID * NAVICUST_GRID; ++i) grid[i] = emu_read8(BN6_NAVICUST_GRID + (uint32_t)i);
	return b;
}

/* Why the board bugs, from the game's own grid and its programs'
 * records (navicust_bug_cause), or NULL. */
const char *bug_cause(void) {
	NaviBoard b = board_now();
	return b.n ? navicust_bug_cause(b.grid, b.parts, b.n, b.w, b.h) : NULL;
}

/* Whether program variant `v` fits the board's free cells as its programs
 * stand (true where that cannot be read) */
bool fits_as_it_stands(int v) {
	NaviShape s;
	NaviBoard b = board_now();
	return !shape_now(v, &s) || navicust_fits_free(b.grid, b.parts, b.n, &s, b.w, b.h);
}

const char *director_board_bug(void) { return bug_cause(); }

bool director_board_fits(int v) { return fits_as_it_stands(v); }

/* The draft left for its BugFrags (the run's choices, docs/game/core-loop.md):
 * its skip and a program taken set the same flag, so the BugFrags the
 * Guardian Data paid tell them apart, the skip's alone */
void draft_skip_watch(void) {
	static bool waiting;
	static uint32_t before;
	if (boss_reward_waiting()) {
		if (!waiting) before = emu_read32(BN6_BUGFRAGS);
		waiting = true;
		return;
	}
	if (!waiting) return;
	waiting = false;
	int frags = navicust_skip_frags(run.depth);
	if (frags > 0 && emu_read32(BN6_BUGFRAGS) >= before + (uint32_t)frags) runlog_choice(CHOICE_DRAFT_SKIP);
}

/* MegaMan free to speak of the NaviCust: no talk, staging, fade or chat box,
 * and the game not holding him for lines of its own. A Chip Trader's lines go
 * on on the map after its trade screen: a talk begun in between took their
 * box, held the D-pad so that "Try again?" never reached No, and A traded
 * again (issue #25). Nor during a guardian's staging, whose own scripts
 * (defeat, fall, theme) overwrite BN6's chat slot and leave talk's player
 * lock held with no box open. */
static bool free_to_speak(void) {
	return !talk_busy() && !cinema_busy() && !boss_cinematic() && !boss_fighting() &&
		cinema_input_mode() == CINEMA_FREE && !emu_read8(BN6_CHATBOX) && !emu_read8(BN6_DIALOGUE_LOCK) &&
		emu_read8(BN6_FADE_ACTIVE) != 1 && flag_get(BN6_FLAG_PLAYER_CAN_MOVE);
}

/* The board as the player sets it in the NaviCust: each slot's program,
 * column, row and turns, and the grid they fill. */
static uint32_t board_hash(void) {
	uint32_t h = 2166136261u;
	for (int i = 0; i < BN6_NAVICUST_SLOTS; ++i) {
		uint32_t e = BN6_NAVICUST_PLACED + (uint32_t)i * 8;
		h = (h ^ (emu_read32(e) & 0xFF00FFFFu)) * 16777619u;
		h = (h ^ emu_read16(e + 4)) * 16777619u;
	}
	for (int i = 0; i < NAVICUST_GRID * NAVICUST_GRID; ++i) h = (h ^ emu_read8(BN6_NAVICUST_GRID + (uint32_t)i)) * 16777619u;
	return h;
}

#define BUG_CALM 10
#define BUG_PAY_MOST 5   /* BugFrags a battle won bugged pays at most */

/* The BugFrags battles won bugged have earned, still to give and to say
 * (bug_watch gives them on the settled map); the first said this session */
static int pay_due;
static bool pay_told;

void bug_pay_battle(bool won) {
	/* (a BugFrag a bug level, the counts the map last held: fighting bugged
	 * pays risk in resources, docs/game/navicust.md 3; five at most, a board
	 * bugged on purpose a program an act, not every one; BugStop zeroes
	 * the counts, so pays none) */
	if (!won || !D.bugs_known) return;
	int levels = 0;
	for (int t = 0; t < NAVICUST_BUGS; ++t) levels += D.bugs[t];
	pay_due += levels > BUG_PAY_MOST ? BUG_PAY_MOST : levels;
}

/* The NaviCust's bugs, named in MegaMan's words when they change: after the
 * player runs the NaviCust in the PET, or an ExpMemry grows the board
 * (docs/game/navicust.md). A bug the player can read is a price they chose; the
 * game only says that there is one. Read on the layer's first quiet frame
 * without a word, so a layer entered bugged does not repeat it; spoken
 * BUG_CALM frames after the map is back, before a step (issue #13: a
 * second's wait, kept since a talk opened straight out of the PET had
 * drawn its letters as noise, let MegaMan walk first; a talk opened six
 * frames after the PET closed, from its menu and from the NaviCust, drew
 * them whole). */
void bug_watch(void) {
	/* (a reading the game has held BUG_CALM frames: it rewrites the counts
	 * in passes that span frames, and its save scrambles them for eight) */
	static int last, calm;
	static uint8_t held[NAVICUST_BUGS];
	static uint32_t held_board;
	static int held_size;
	uint8_t now[NAVICUST_BUGS];
	for (int t = 0; t < NAVICUST_BUGS; ++t) now[t] = emu_read8(BN6_NAVICUST_BUGS + (uint32_t)t);
	uint32_t board = board_hash();
	int size = key_item(SCRIPTS_EXP_MEMORY);
	bool same = !memcmp(now, held, sizeof now) && board == held_board && size == held_size;
	calm = D.frame == last + 1 && same ? calm + 1 : 0;
	last = D.frame;
	memcpy(held, now, sizeof now);
	held_board = board;
	held_size = size;
	if (calm < BUG_CALM) return;
	placed_note();
	if (!D.bugs_known) {
		memcpy(D.bugs, now, sizeof now);
		D.board = board;
		D.board_size = size;
		D.bugs_known = true;
		return;
	}
	if (pay_due && free_to_speak()) {
		if (emu_debug_on()) fprintf(stderr, "navicust: a bugged win pays %d BugFrags\n", pay_due);
		game_call(BN6_GIVE_BUGFRAGS, (uint32_t)pay_due, 0);
		if (!pay_told) pay_told = talk_start(bug_pay_words(pay_due), FACE_MEGAMAN);
		pay_due = 0;
		return;
	}
	/* (back from the PET with a program left off the board: said at once,
	 * where L said it only on the next layer; a playtester ran the NaviCust
	 * without placing his Guardian Data's HP+100) */
	if (D.pet_seen && free_to_speak()) {
		D.pet_seen = false;
		const char *say = off_board_words();
		if (say && talk_start(say, FACE_MEGAMAN)) { D.off_told = true; return; }
	}
	/* (the counts alone changed, the board as it was: the game's own work.
	 * Every reload of MegaMan's stats counts them anew, as a trade screen
	 * opens and closes, and with BugStop zeroes them; MegaMan said a
	 * player's NaviCust ran clean after each trade, then named its bug
	 * again; issue #25) */
	if (board == D.board && size == D.board_size) { memcpy(D.bugs, now, sizeof now); return; }
	if (!memcmp(D.bugs, now, sizeof now)) { D.board = board; D.board_size = size; return; }
	if (!free_to_speak()) return;
	bool had = false;
	for (int t = 0; t < NAVICUST_BUGS; ++t) had |= D.bugs[t] != 0;
	const char *words = navicust_bug_words(now);
	if (*words ? talk_start(words, FACE_MEGAMAN) : !had || talk_start(clean_words(), FACE_MEGAMAN)) {
		memcpy(D.bugs, now, sizeof now);
		D.board = board;
		D.board_size = size;
	}
}

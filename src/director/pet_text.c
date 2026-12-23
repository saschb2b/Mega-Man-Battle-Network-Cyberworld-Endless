/* The PET's KeyItem and E-Mail screens with the run's own words
 * (docs/game/pet.md, docs/rom/). */
#include "pet_text.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle_data.h"
#include "bn6.h"
#include "boss.h"
#include "claims.h"
#include "director.h"
#include "emu.h"
#include "flags.h"
#include "friend_words.h"
#include "guardians.h"
#include "lab_keeper.h"
#include "looks_words.h"
#include "layer_objs.h"
#include "meta.h"
#include "navicust.h"
#include "powers.h"
#include "rivals.h"
#include "rom.h"
#include "run.h"
#include "save.h"

#define NAMES_AT   FREE_PET_TEXT           /* the key items' names */
#define DESCS_AT   FREE_PET_DESCS          /* ... their descriptions */
#define MAILS_AT   FREE_PET_MAILS          /* the mails' senders and subjects */
#define BODIES_AT  FREE_PET_BODIES         /* ... their bodies */
#define NAMES_MAX  0x1000
#define DESCS_MAX  0x3000
#define MAILS_MAX  0x2000
#define BODIES_MAX 0xC000

/* the bytes of a name of our own (eight letters), a description (its
 * opening, three lines of twenty letters, its end) and a mail's line: a
 * Japanese BN6's small letters take two each */
#define NAME_BYTES 20
#define DESC_BYTES 160
#define LINE_BYTES 48
#define BODY_BYTES 3600   /* (a text of 2000) */

/* the run's own key items, in ids BN6 leaves nameless (0x47-0x4F; each
 * its own place in the screen's order, Gregar's table at 0x0812A4A0) */
enum { ITEM_SCRT = 0x31, ITEM_COLORS = 0x4D /* ColrData: scripts.h's SCRIPTS_COLOR_DATA */, ITEM_CODES = 0x47, ITEM_PASS = 0x48, ITEM_LIBRARY = 0x49, ITEM_RETIRED = 0x4A, ITEM_JUKEBOX = PET_ITEM_JUKEBOX, ITEM_LAB = 0x4C };

typedef struct { const uint8_t *b; int len; } Script;

static int u16at(const uint8_t *p, int i) { return p[2 * i] | p[2 * i + 1] << 8; }

/* An archive of `n` scripts (u16 offsets from its start, then the scripts)
 * made from `src`, script i replaced where rep[i].len, the rest as they
 * were (those that shared an offset share one again: BN6's empty entries
 * share the next's). Its size, 0 where it would not fit. */
static int rebuild(const uint8_t *src, int src_len, int n, const Script *rep, uint8_t *out, int max) {
	int len = 2 * n;
	if (len > max) return 0;
	for (int i = 0; i < n; ++i) {
		int o = u16at(src, i), at = -1;
		const uint8_t *b = rep[i].b;
		int bl = rep[i].len;
		if (!bl) {
			for (int j = 0; j < i && at < 0; ++j)
				if (!rep[j].len && u16at(src, j) == o) at = u16at(out, j);
			int end = src_len;
			for (int j = 0; j < n; ++j) {
				int oj = u16at(src, j);
				if (oj > o && oj < end) end = oj;
			}
			b = src + o;
			bl = o < src_len ? end - o : 0;
		}
		if (at < 0) {
			if (len + bl > max || len > 0xFFFF) return 0;
			memcpy(out + len, b, (size_t)bl);
			at = len;
			len += bl;
		}
		out[2 * i] = (uint8_t)at;
		out[2 * i + 1] = (uint8_t)(at >> 8);
	}
	return len;
}

/* A compressed archive of the ROM's, unpacked: its scripts, past the four
 * bytes BN6's unpacking skips (decompAndCopyData). NULL where it is not. */
static uint8_t *unpack(uint32_t at, int *len) {
	uint32_t off = at - 0x08000000u;
	if (off + 4 > ROM_SIZE || R.data[off] != 0x10) return NULL;
	size_t n = 0;
	uint8_t *d = lz77_decompress(R.data + off, ROM_SIZE - off, &n);
	if (!d || n < 8) { free(d); return NULL; }
	memmove(d, d + 4, n - 4);
	*len = (int)n - 4;
	return d;
}

/* words in the game's charmap, ending with `tail` */
static int words(const char *s, const uint8_t *tail, int ntail, uint8_t *out, int max) {
	int k = ta_encode(s, out, max - ntail);
	memcpy(out + k, tail, (size_t)ntail);
	return k + ntail;
}

/* ---- KeyItem ---- */

/* A description: BN6's own opening (its box and font, from ScrtData's),
 * `s` in lines of twenty letters at most, three at most, the end. */
static int description(const uint8_t *vanilla_31, const char *s, uint8_t *out, int max) {
	int k = 16;
	if (max < 64) return 0;
	memcpy(out, vanilla_31, 16);
	char line[32];
	int lines = 0;
	const char *p = s;
	while (*p && lines < 3) {
		int n = (int)strlen(p) > 20 ? 20 : (int)strlen(p);
		if (p[n]) { int c = n; while (c > 0 && p[c] != ' ') --c; if (c > 0) n = c; }
		snprintf(line, sizeof line, "%.*s", n, p);
		if (lines) out[k++] = 0xE9;
		k += ta_encode(line, out + k, max - k - 4);
		p += n;
		while (*p == ' ') ++p;
		++lines;
	}
	out[k++] = 0xEE;
	out[k++] = 0xFF;
	return k;
}

/* The guardians whose code MegaMan has (deleted GATE_CODE times, in any
 * runs): how many, and into `text` (NULL: none) what the NaviCode says of
 * them, two by name at most (three lines of twenty letters: four names
 * pushed the end off the box). */
static int codes_known(char *text, int size) {
	static const uint8_t navis[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18 };
	int n = 0, first = 0, second = 0;
	for (unsigned i = 0; i < sizeof navis; ++i) {
		if (rival(navis[i])->megaman_won < GATE_CODE) continue;
		if (!n) first = navis[i];
		else if (n == 1) second = navis[i];
		++n;
	}
	if (!text) return n;
	if (!n) snprintf(text, (size_t)size, "No codes yet. Delete a guardian twice for his.");
	else if (n == 1) snprintf(text, (size_t)size, "%s's code. It opens the gate sealed with it.", guardian(first)->name);
	else if (n == 2) snprintf(text, (size_t)size, "%s's and %s's codes. Each opens its gate.", guardian(first)->name, guardian(second)->name);
	/* (all of them in Dad's Records mail: a playtester asked whose the
	 * other two of four were) */
	else snprintf(text, (size_t)size, "%d codes. Dad's Records mail lists them.", n);
	return n;
}

/* R in the shop uses the same item archive as the PET but a quick box
 * of its own. Preserve the opening of the game's item description. */
static Script heal_description(const uint8_t *src, const char *line, uint8_t out[DESC_BYTES]) {
	static const uint8_t hold[] = { 0xEE, 0xFF, 0, 0 };
	memcpy(out, src + u16at(src, SUB_MINI_ENERGY), 5);
	return (Script){ out, 5 + words(line, hold, sizeof hold, out + 5, DESC_BYTES - 5) };
}

static void install_descriptions(void) {
	int len = 0;
	uint8_t *src = unpack(BN6_KEY_DESCS, &len);
	if (!src) return;
	int n = u16at(src, 0) / 2;
	static uint8_t out[DESCS_MAX], scrt[DESC_BYTES], codes[DESC_BYTES], pass[DESC_BYTES], library[DESC_BYTES], jukebox[DESC_BYTES], lab[DESC_BYTES];
	Script rep[256] = { 0 };
	if (n > 256 || SUB_HALF_ENERGY >= n) { free(src); return; }
	uint8_t heals[3][DESC_BYTES];
	rep[SUB_MINI_ENERGY] = heal_description(src, "25% of max HP.\nAt least 50 HP.\nOne heal per shop.", heals[0]);
	rep[SUB_HALF_ENERGY] = heal_description(src, "Half of max HP.\nOne heal per shop.", heals[1]);
	rep[SUB_FULL_ENERGY] = heal_description(src, "Restores all HP.\nOne heal per shop.", heals[2]);
	const uint8_t *v31 = src + u16at(src, ITEM_SCRT);
	char text[160];
	rep[ITEM_SCRT] = (Script){ scrt, description(v31, "Three of these open the golden gate to the Secret Area.", scrt, sizeof scrt) };
	codes_known(text, sizeof text);
	rep[ITEM_CODES] = (Script){ codes, description(v31, text, codes, sizeof codes) };
	rep[ITEM_PASS] = (Script){ pass, description(v31, "Clearing the Secret Area opened the dark way to the Undernet.", pass, sizeof pass) };
	/* (a collector's vault's need, on this layer: "vaults here" read as a
	 * place) */
	/* (what a vault holds: a playtester saw its count move and knew
	 * nothing else of it) */
	snprintf(text, sizeof text, "Library: %d chips. Vaults open at %d. Rare chips inside!", meta_library_count(-1), meta_vault_need(run.depth));
	rep[ITEM_LIBRARY] = (Script){ library, description(v31, text, library, sizeof library) };
	rep[ITEM_JUKEBOX] = (Script){ jukebox, description(v31, "Press A for your songs. Leave one on for your run!", jukebox, sizeof jukebox) };
	/* (the Battle Lab's pass, docs/game/battle-lab.md: what the lab holds) */
	snprintf(text, sizeof text, "The Battle Lab's pass. Data on %d virus families.", battle_data_families_complete());
	rep[ITEM_LAB] = (Script){ lab, description(v31, text, lab, sizeof lab) };
	int size = rebuild(src, len, n, rep, out, sizeof out);
	free(src);
	if (!size) return;
	emu_write(DESCS_AT, out, (size_t)size);
	emu_write32(BN6_KEY_DESC_PTR, DESCS_AT);
	if (emu_read32(BN6_SHOP_ITEM_DESC) == BN6_SHOP_ITEM_TEXT) {
		claims_begin("the shop's item descriptions (pet_text.c)");
		emu_write32(BN6_SHOP_ITEM_DESC, DESCS_AT);
		claims_end();
	}
}

static void install_names(void) {
	uint32_t src = BN6_KEY_NAMES - 0x08000000u;
	if (src + 0x400 > ROM_SIZE) return;
	const uint8_t *a = R.data + src;
	int n = u16at(a, 0) / 2, end = 0;
	if (n < ITEM_LAB + 1 || n > 256) return;
	/* (BN6's last nine ids have no name: their entries stand at the last one's end) */
	for (int i = 0; i < n; ++i) {
		int o = u16at(a, i), j = o;
		while (j < o + 64 && src + (uint32_t)j < ROM_SIZE && a[j] != 0xE6) ++j;
		if (j < o + 64 && j + 1 > end) end = j + 1;
	}
	static const uint8_t e6[] = { 0xE6 };
	static uint8_t out[NAMES_MAX], codes[NAME_BYTES], pass[NAME_BYTES], library[NAME_BYTES], jukebox[NAME_BYTES], lab[NAME_BYTES], colors[NAME_BYTES];
	Script rep[256] = { 0 };
	uint8_t heals[SUB_UNLOCKER - SUB_MINI_ENERGY][NAME_BYTES];
	for (int id = SUB_MINI_ENERGY; id < SUB_UNLOCKER; ++id) {
		const char *name = shop_heal_name(id);
		if (!name) continue;
		uint8_t *buf = heals[id - SUB_MINI_ENERGY];
		rep[id] = (Script){ buf, words(name, e6, 1, buf, sizeof heals[0]) };
	}
	rep[ITEM_CODES] = (Script){ codes, words("NaviCode", e6, 1, codes, sizeof codes) };
	rep[ITEM_PASS] = (Script){ pass, words("DarkPass", e6, 1, pass, sizeof pass) };
	rep[ITEM_LIBRARY] = (Script){ library, words("LibCard", e6, 1, library, sizeof library) };
	rep[ITEM_JUKEBOX] = (Script){ jukebox, words("Jukebox", e6, 1, jukebox, sizeof jukebox) };
	rep[ITEM_LAB] = (Script){ lab, words("LabPass", e6, 1, lab, sizeof lab) };
	rep[ITEM_COLORS] = (Script){ colors, words("ColrData", e6, 1, colors, sizeof colors) };
	int size = rebuild(a, end, n, rep, out, sizeof out);
	if (!size) return;
	emu_write(NAMES_AT, out, (size_t)size);
	/* (the KeyItem screen's, the text scripts', the shop's and SubChip's) */
	static const uint32_t ptrs[] = BN6_KEY_NAMES_PTRS;
	for (unsigned i = 0; i < sizeof ptrs / sizeof *ptrs; ++i)
		if (emu_read32(ptrs[i]) == BN6_KEY_NAMES) emu_write32(ptrs[i], NAMES_AT);
}

/* Counts for the run's own items, from the profile, with the check the
 * game's giving writes (a count without it reads as none: CheckKeyItem). */
static void item_set(int id, int count) {
	uint32_t items = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_ITEMS), check = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_CHECK);
	if (items < BN6_EWRAM || items >= BN6_EWRAM_END || check < BN6_EWRAM || check >= BN6_EWRAM_END) return;
	emu_write8(items + (uint32_t)id, (uint8_t)count);
	if (count) emu_write8(check + (uint32_t)id, (uint8_t)(emu_read8(BN6_KEY_ITEM_SEEDS + (uint32_t)id) ^ 0x55));
}

/* ---- E-Mail: Dad's, one a guardian, his battle data as MegaMan logged it ---- */

/* a guardian's mail: its id is the navi's (BN6's own mails 1-18 are the
 * story's, which a run never delivers); then the lab's two */
static bool mail_of(int navi) { return guardian_mailed(navi); }
enum { MAIL_REPORT = 19, MAIL_RECORDS = 20, MAIL_CODES = 21, MAIL_BBS = 22, MAIL_LAB = 23, MAIL_LOOKS = 24,
	MAIL_HOLIDAY = 25, MAIL_FRIEND = 26, MAIL_CLUB = 27, MAIL_PATROL = 28, MAIL_FILM = PET_MAIL_FILM, MAIL_LAST = MAIL_FILM };
/* (the friends' letters, in the preview alone) */
static bool mail_kept_back(int m) { return m >= MAIL_FRIEND && m <= MAIL_PATROL && !friends_enabled(); }

/* (the profile owns a palette past Classic: Dad's mail on the colours,
 * docs/game/looks-earning.md, Earning) */
static bool looks_there(void) { return (profile.looks_owned & ~1u) != 0; }

/* `s` into a mail's pages: lines of twenty letters at most, three a page,
 * a page's end waiting and clearing (E7 00 F2) as BN6's mails do, '\f'
 * turning the page early; the bytes written, or -1 where they would not
 * fit. */
static int mail_pages(const char *s, uint8_t *out, int max) {
	int k = 0, lines = 0;
	char line[32];
	const char *p = s;
	while (*p) {
		if (*p == '\f') { if (lines) lines = 3; ++p; continue; }
		int n = (int)strcspn(p, "\n\f");
		if (n > 20) n = 20;
		if (p[n] && p[n] != '\n' && p[n] != '\f') { int c = n; while (c > 0 && p[c] != ' ') --c; if (c > 0) n = c; }
		if (k + LINE_BYTES > max) return -1;
		if (lines == 3) { out[k++] = 0xE7; out[k++] = 0x00; out[k++] = 0xF2; lines = 0; }
		else if (lines) out[k++] = 0xE9;
		snprintf(line, sizeof line, "%.*s", n, p);
		k += ta_encode(line, out + k, max - k - 8);
		p += n;
		while (*p == ' ' || *p == '\n') ++p;
		++lines;
	}
	return k;
}

/* Dad's words, a page or more, then the mail's end: the dive's report and
 * the records, made again on each layer */
static int note_body(const char *text, int face, uint8_t *out, int max) {
	const uint8_t dad[] = { 0xFC, 0x06, 0xF5, 0x00, (uint8_t)face, 0xF5, 0x02, 0x01, 0xF5, 0x03, 0x00, 0xE8, 0x10 },
		end[] = { 0xE7, 0x00, 0xEE, 0xFF, 0x00, 0x00 };
	if (max < (int)(sizeof dad + sizeof end) + 8) return 0;
	memcpy(out, dad, sizeof dad);
	int k = (int)sizeof dad, n = mail_pages(text, out + k, max - k - (int)sizeof end);
	if (n < 0) return 0;
	k += n;
	memcpy(out + k, end, sizeof end);
	return k + (int)sizeof end;
}

/* The Cross the run brought, after its folder (" and HeatCross (fire
 * chips +50...; Aqua attacks do 2x to it).", or "."), with what it does
 * to a Navi where that differs */
static const char *cross_words(void) {
	static char buf[200];
	const char *weak = run.cross ? powers_cross_weakness(run.cross) : NULL;
	const char *strong = run.cross ? powers_cross_strength(run.cross) : NULL;
	const char *navis = run.cross ? powers_cross_on_navis(run.cross) : NULL;
	if (!run.cross) return ".";
	if (weak && strong)
		snprintf(buf, sizeof buf, " and %s.\fIn it,%c%s.\f%s%s%s attacks do double to it,and break it.", powers_cross_name(run.cross), strong[0] - 'A' + 'a', strong + 1,
			navis ? navis : "", navis ? ".\f" : "", weak);
	else if (weak) snprintf(buf, sizeof buf, " and %s.\f%s attacks do double to it,and break it.", powers_cross_name(run.cross), weak);
	else snprintf(buf, sizeof buf, " and %s.", powers_cross_name(run.cross));
	return buf;
}

/* The report's where: the layer and the act's area, or a trip back
 * (docs/world/home/); the new length */
static int where_text(char *s, int k, int size, const char *area) {
	#define ADD(...) (k += snprintf(s + k, k < size ? (size_t)(size - k) : 0, __VA_ARGS__))
	if (run.side_kind == LAYER_BACK) return ADD("You went back to %s.", area);
	if (run.mode == RUN_SHORT) ADD("You're on layer %d of %d.", run.depth, SHORT_LAYERS + (run.threat >= 10));
	else ADD("You're on layer %d.", run.depth);
	if (run.side_kind == LAYER_NORMAL && run.biome != BIOME_NEST) ADD(" Act %d is %s.", ((run.depth - 1) % CYCLE_LAYERS) / 3 + 1, area);
	else ADD(" You're in %s.", area);
	#undef ADD
	return k;
}

/* The dive as the lab sees it: where, what waits, what was brought (the
 * SciLab link that Comm had opened, as Dad's mail: BN6's own screen, its
 * own music) */
static void report_text(char *s, int size) {
	int k = 0;
	#define ADD(...) (k += snprintf(s + k, k < size ? (size_t)(size - k) : 0, __VA_ARGS__))
	ADD("Lan,here's your dive as the lab sees it.\f");
	const char *area = guardian_area_name(run.side_kind == LAYER_UNDERNET ? BIOME_UNDERNET : run.side_kind == LAYER_SECRET ? BIOME_SECRET : run.biome);
	k = where_text(s, k, size, area);
	int navi = run.side_kind == LAYER_NORMAL ? run_guardian(run.biome) : 0;
	/* (made again as his battle ends: a playtester read "guards this
	 * act's end" after deleting the Nest's last guardian) */
	bool down = navi && is_boss_depth(run.depth) && boss_done();
	if (down && run.mode == RUN_SHORT && run_short_last(run.depth))
		ADD("\f%s is deleted! The whole Net has gone quiet.\fJack out and come home,Lan!", guardian(navi)->name);
	else if (down) ADD("\f%s is deleted. The way on is open!", guardian(navi)->name);
	/* (met at his arena, a battle ended or not: the act's card names him too) */
	else if (navi && guardian_met(navi)) ADD("\f%s guards this act's end. MegaMan knows him.", guardian(navi)->name);
	else if (navi && director_guardian_heard()) ADD("\fThe Net says %s guards this act.", guardian(navi)->name);
	else if (navi) ADD("\fA strong Navi guards this act's end. We don't know who yet.");
	ADD("\fYou've found %d of 3 ScrtData%s.", run.fragments > 3 ? 3 : run.fragments, run.secret_cleared ? ",and the gate's open" : "");
	if (run.clock) ADD("\fTrips back: %d. The Net kept copying: the guardians ahead are %d%% tougher.", run.clock, run.clock * RUN_CLOCK_PERCENT);
	ADD("\fYou brought the %s folder%s", meta_folder(run.folder)->name, cross_words());
	ADD("\fThe threat is %d.", run.threat);
	if (run.helpers & ((1 << HELPERS) - 1)) {
		ADD(" Your helpers are");
		for (int h = 0; h < HELPERS; ++h) if (run.helpers >> h & 1) ADD(" %s", meta_helper(h)->name);
		ADD(".");
	}
	#undef ADD
}

/* Every guardian met, in any run, with how their battles went, a line
 * each, and whose code MegaMan holds */
static void records_text(char *s, int size) {
	static const uint8_t navis[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18 };
	int k = 0, met = 0;
	#define ADD(...) (k += snprintf(s + k, k < size ? (size_t)(size - k) : 0, __VA_ARGS__))
	ADD("Lan,MegaMan's battle records! Wins,then losses.\f");
	for (unsigned i = 0; i < sizeof navis; ++i) {
		const Rival *r = rival(navis[i]);
		if (!r->met && !r->megaman_won && !r->navi_won) continue;
		++met;
		ADD("%s %d-%d%s\n", guardian(navis[i])->name, r->megaman_won, r->navi_won, r->megaman_won >= GATE_CODE ? ",code" : "");
	}
	if (!met) ADD("No guardians met yet.\n");
	/* (what ", code" means, once one is held) */
	for (unsigned i = 0; i < sizeof navis; ++i)
		if (rival(navis[i])->megaman_won >= GATE_CODE) { ADD("\"code\" means we hold his NaviCode.\n"); break; }
	/* (the rival's duels: docs/game/rival.md) */
	if (profile.duel_won + profile.duel_lost) {
		ADD("\fProtoMan duels\n%dW  %dL\nNext: %s", profile.duel_won, profile.duel_lost, duel_next(profile.duel_won));
		DuelFinish last = profile.duel_last;
		if (last.his) {
			char mine[16], his[16];
			duel_clock(mine, last.mine);
			duel_clock(his, last.his);
			ADD("\fLast race\nUs  %s\nHim %s", mine, his);
		}
	}
	ADD("\f%d of %d guardians met. Your best dive reached layer %d", met, (int)sizeof navis, profile.best_depth);
	if (profile.nest_clears) ADD(",and you beat the Nest %d time%s", profile.nest_clears, profile.nest_clears == 1 ? "" : "s");
	ADD(".");
	#undef ADD
}

/* The compression codes entered in any run (issue #50), three a page: the
 * programs Dad's lab compresses before every dive (docs/game/meta/), each as
 * the NaviCust lists it (SuprArmr, as eight letters allow), its code five
 * and five, a line of twenty. (Not how to enter one, nor that entered
 * again it undoes itself: BN6's own, its button named, and the mail comes
 * only after one was entered, docs/voice/rules.md, What nobody says) */
static void codes_text(char *s, int size) {
	int k = 0;
	#define ADD(...) (k += snprintf(s + k, k < size ? (size_t)(size - k) : 0, __VA_ARGS__))
	ADD("Lan,I compress these for MegaMan before every dive.\f");
	for (int p = 1; p < NAVICUST_PROGRAMS; ++p) {
		const char *about = navicust_about(p);
		char code[12];
		if (!profile_code_entered(p) || !about || !navicust_code(p, code)) continue;
		int n = (int)strcspn(about, ":");
		if (n > 8) ADD("%-8s %s\n", p == 1 ? "SuprArmr" : "", code);
		else ADD("%-8.*s %s\n", n, about, code);
	}
	#undef ADD
}

/* The Endless Net BBS (docs/game/meta/rumors.md): netizens' threads, a post
 * a page or two, each with its poster's face (the townsfolk's for the
 * kids: a person's face is its sprite less 0x20, town.c), more as the
 * profile goes deeper; each true, or a joke that says so. */
typedef struct { int face; const char *who, *what; } Post;

static int bbs_posts(Post *out) {
	int n = 0;
	#define POST(f, w, t) (out[n++] = (Post){ (f), (w), (t) })
	POST(0x14, "DiveKid", "Jacked in at the statue again. The paths were all different. AGAIN!");
	POST(FACE_NAVI, "NetSurfer", "Every dive,kid. And it only goes down.");
	POST(0x0F, "GigaHunter", "The kids say there's a Giga chip under the bus in Central Town!");
	POST(FACE_HEEL, "BusStopper", "I checked. Gum wrapper.");
	POST(0x0F, "GigaHunter", "...They said it only shows at midnight.");
	POST(FACE_TECH, "PAfan", "Sword,WideSwrd,then LongSwrd. One code,in that order. Trust me!");
	POST(FACE_PROG, "Skeptic", "No way... LifeSrd! It's real!");
	POST(0x0B, "FamousFan", "Mr.Famous says he finished the Endless Net blindfolded! Wow!");
	POST(FACE_NAVI, "Realist", "It's endless. Nobody finishes it.");
	if (profile.best_depth >= 3) POST(FACE_HEEL, "GuardianWatch", "The guardians down there fight like the real ones. Learn their moves!");
	if (profile.best_depth >= 5) {
		POST(0x0E, "Wanderer", "I swear I walked on nothing past a walkway. Some floor can't be seen!");
		POST(0x16, "SeasideKid", "Look for a lonely pad out in the void.");
	}
	if (profile.spins) POST(FACE_TECH, "SpinCollector", "Found a Spin in a blue Mystery Data. Now my programs turn!");
	if (profile.duel_won) POST(0x19, "ChaudFan", "Beat ProtoMan's time,and Chaud shows you TagChips. Worth it!");
	if (profile.best_depth >= 10 || profile.nest_clears) POST(FACE_NAVI, "DeepDiver", "I reached the Nest. Something down there copies everything... Spooky.");
	/* (Bass waits in the Secret Area once it has been cleared: docs/game/bosses/super-bosses.md,
	 * Super bosses) */
	if (profile.marks & MARK_SECRET) {
		int wins = rival(SUPER_BASS)->megaman_won;
		const char *rumor = "A cloaked Navi in the Secret Area! It deleted a copy in one blow... then went still as stone.";
		if (profile.heard & HEARD_BASS) rumor = "It was the cloaked Navi who called out to Lan! This time the kid answered him.";
		else if (wins >= 2) rumor = "The cloaked Navi's still waiting. Said he'd know them by the gold or silver armor.";
		else if (wins == 1) rumor = "Who's Lan? Some kid behind the golden gate keeps asking if he's ready. Creepy...";
		POST(FACE_HEEL, "Lurker", rumor);
	}
	/* (the shelf's floor: a starting folder still locked three finished
	 * runs on, told here plainly, NEW with the post; docs/game/meta/shelf.md) */
	static const Post told[FOLDER_COUNT] = {
		[FOLDER_BLADE] = { 0x19, "SwordNut", "Deleted my first guardian. Next dive,my whole folder was swords!" },
		[FOLDER_STORM] = { FACE_NAVI, "Zapper", "Took down an Aqua guardian. Ever since,I dive with Elec chips. ZAP!" },
		[FOLDER_ZCANON] = { 0x14, "CannonKid", "Pulled off my first Program Advance! Next dive my folder was packed with combos!" },
		[FOLDER_BUSTING] = { FACE_HEEL, "NoHeals", "Cleared a whole area without one Recovery chip. Next dive,heavy hitters only!" },
		[FOLDER_LEAN] = { FACE_TECH, "TenDown", "Made it ten layers down! Now any five of my chips make a hand." },
		[FOLDER_STEADY] = { 0x19, "LongHaul", "Made it to the third area! Next dive my folder had Recov30s to spare." },
		[FOLDER_NAVI] = { FACE_NAVI, "NaviPal", "Used my first Navi chip. Next dive,three Navis came along in my folder!" },
		[FOLDER_EMBER] = { FACE_NAVI, "Firestarter", "Beat a guardian as HeatCross. Next dive,I set grass and burned it. Toasty!" },
		[FOLDER_TIDE] = { 0x19, "Splasher", "Put out a Fire guardian. Ever since,I dive with Aqua chips. Splash!" },
		[FOLDER_BREAKER] = { FACE_TECH, "Wrecker", "Won a battle with the viruses down to three panels! Next dive,I grabbed and broke the rest." },
	};
	for (int f = FOLDER_STANDARD + 1; f < FOLDER_COUNT; ++f)
		if (meta_folder_floored(f) && told[f].what) out[n++] = told[f];
	#undef POST
	return n;
}

/* The BBS's mail: each post in its poster's face, the box cleared between
 * them (as a guardian's mail turns to MegaMan's) */
static int bbs_body(uint8_t *out, int max) {
	static Post post[24];
	static const uint8_t end[] = { 0xE7, 0x00, 0xEE, 0xFF, 0x00, 0x00 };
	int n = bbs_posts(post), k = 0;
	char s[200];
	for (int i = 0; i < n; ++i) {
		const uint8_t open[] = { 0xFC, 0x06, 0xF5, 0x00, (uint8_t)post[i].face, 0xF5, 0x02, 0x01, 0xF5, 0x03, 0x00, 0xE8, 0x10 };
		const uint8_t turn[] = { 0xE7, 0x00, 0xF2, 0xF5, 0x00, (uint8_t)post[i].face };
		const uint8_t *head = i ? turn : open;
		int hn = i ? (int)sizeof turn : (int)sizeof open;
		if (k + hn + (int)sizeof end + 8 > max) return 0;
		memcpy(out + k, head, (size_t)hn);
		k += hn;
		snprintf(s, sizeof s, "%s:\n%s", post[i].who, post[i].what);
		int w = mail_pages(s, out + k, max - k - (int)sizeof end);
		if (w < 0) return 0;
		k += w;
	}
	memcpy(out + k, end, sizeof end);
	return k + (int)sizeof end;
}

/* A guardian's mail: Dad's face and words, then MegaMan's, the warning as
 * he logged it (the briefing's: the tip's boxes, "|@M " apart), in BN6's
 * own mail form (a face set up with FC 06 and F5 02/03, the box opened
 * with E8 10; the map chat's F5/E8 00 drew the mail as a chat box, its
 * banner garbled). */
static int mail_body(int navi, uint8_t *out, int max) {
	static const uint8_t dad[] = { 0xFC, 0x06, 0xF5, 0x00, FACE_DAD, 0xF5, 0x02, 0x01, 0xF5, 0x03, 0x00, 0xE8, 0x10 };
	static const uint8_t turn[] = { 0xE7, 0x00, 0xF2, 0xF5, 0x00, FACE_MEGAMAN }, next[] = { 0xE7, 0x00, 0xF2 },
		end[] = { 0xE7, 0x00, 0xEE, 0xFF, 0x00, 0x00 };
	char s[400];
	int k = 0, n;
	#define PUT(b) do { if (k + (int)sizeof b > max) return 0; memcpy(out + k, b, sizeof b); k += (int)sizeof b; } while (0)
	PUT(dad);
	snprintf(s, sizeof s, "Lan,I sorted out MegaMan's data on %s's copy.\fHere it is,just as he logged it.", guardian(navi)->name);
	if ((n = mail_pages(s, out + k, max - k)) < 0) return 0;
	k += n;
	PUT(turn);
	const char *tip = guardian_tip(navi);
	for (bool first = true; tip && *tip; first = false) {
		const char *bar = strstr(tip, "|@M ");
		int len = bar ? (int)(bar - tip) : (int)strlen(tip);
		snprintf(s, sizeof s, "%.*s", len, tip);
		if (!first) PUT(next);
		if ((n = mail_pages(s, out + k, max - k)) < 0) return 0;
		k += n;
		tip = bar ? bar + 4 : NULL;
	}
	PUT(end);
	#undef PUT
	return k;
}

/* Dad's mail on the Battle Lab (docs/game/battle-lab.md, How it is earned):
 * what the lab made, where it waits and when MegaMan is there (the mail
 * comes on a layer, and a playtester looked for a way home mid-act to
 * reach it, session 77), then what it holds so far */
static void lab_mail_text(char *out, size_t n) {
	snprintf(out, n, "Lan,the lab built\nsomething from your\nbattle data.\f"
		"A place to fight\ncopies of viruses\nMegaMan knows well.\f"
		"Our lab's Navi waits\nin your HP. No copy\ncan delete MegaMan.\f"
		"Stop by when you\ncome home after a\nguardian,OK?\f"
		"So far the data is\ncomplete on %d\nvirus families.", battle_data_families_complete());
}

/* SciLab's, of its keynote (docs/game/keynote.md, The mail): the show
 * begins as it is closed, so it is a page */
static const char film_letter[] = "Lan,our new PET is\nhere! The show is in\nthis video.";

static const char *mail_sender(int m) {
	if (m == MAIL_FRIEND) return "Mayl";
	if (m == MAIL_CLUB) return "Dex";
	if (m == MAIL_FILM) return "SciLab";
	return m == MAIL_BBS ? "NetBBS" : "Dad";
}

static void note_text(int m, char *text, int size) {
	if (m == MAIL_REPORT) report_text(text, size);
	else if (m == MAIL_RECORDS) records_text(text, size);
	else if (m == MAIL_LAB) lab_mail_text(text, size);
	else if (m == MAIL_LOOKS) snprintf(text, size, "%s", looks_mail_text());
	else if (m == MAIL_HOLIDAY) snprintf(text, size, "%s", looks_holiday_mail_text());
	else if (m == MAIL_FRIEND) friend_note(text, size);
	else if (m == MAIL_PATROL) snprintf(text, size, "%s", friend_patrol_letter());
	else if (m == MAIL_CLUB) snprintf(text, size, "%s", friend_club_letter());
	else if (m == MAIL_FILM) snprintf(text, size, "%s", film_letter);
	else codes_text(text, size);
}

static void install_mails(void) {
	int slen = 0, blen = 0;
	uint8_t *senders = unpack(BN6_MAIL_TEXT, &slen), *bodies = unpack(BN6_MAIL_BODIES, &blen);
	if (!senders || !bodies) { free(senders); free(bodies); return; }
	int ns = u16at(senders, 0) / 2, nb = u16at(bodies, 0) / 2;
	static uint8_t sout[MAILS_MAX], bout[BODIES_MAX], from[MAIL_LAST + 1][LINE_BYTES], about[MAIL_LAST + 1][LINE_BYTES], body[MAIL_LAST + 1][BODY_BYTES];
	Script srep[512] = { 0 }, brep[256] = { 0 };
	if (ns > 512 || nb > 256 || ns < 2 * (MAIL_LAST + 1) || nb < MAIL_LAST + 1) { free(senders); free(bodies); return; }
	static const uint8_t tail[] = { 0xE7, 0x00, 0xE6 };
	for (int m = 1; m <= MAIL_LAST; ++m) {
		if (mail_kept_back(m)) continue;
		if (m >= MAIL_REPORT) {
			static char text[2000];
			static const char *const subjects[] = { "Dive report", "Records", "Compression", "Endless Net", "Battle Lab", NULL, NULL, "The ducks!", "Come early?", "Rescue duty", "The new PET" };
			note_text(m, text, sizeof text);
			srep[2 * m] = (Script){ from[m], words(mail_sender(m), tail, 3, from[m], sizeof from[m]) };
			const char *subject = m == MAIL_LOOKS ? looks_mail_subject() : m == MAIL_HOLIDAY ? looks_holiday_mail_subject() : subjects[m - MAIL_REPORT];
			srep[2 * m + 1] = (Script){ about[m], words(subject, tail, 3, about[m], sizeof about[m]) };
			brep[m] = (Script){ body[m], m == MAIL_BBS ? bbs_body(body[m], sizeof body[m]) : note_body(text, pet_mail_face(m), body[m], sizeof body[m]) };
			uint8_t row[4] = { 0x04, emu_read8(BN6_MAIL_TABLE + 4u * (uint32_t)m + 1), 0x08, (uint8_t)(0x20 + m) };
			emu_write(BN6_MAIL_TABLE + 4u * (uint32_t)m, row, sizeof row);
			continue;
		}
		if (!mail_of(m)) continue;
		srep[2 * m] = (Script){ from[m], words("Dad", tail, 3, from[m], sizeof from[m]) };
		srep[2 * m + 1] = (Script){ about[m], words(guardian(m)->name, tail, 3, about[m], sizeof about[m]) };
		brep[m] = (Script){ body[m], mail_body(m, body[m], sizeof body[m]) };
		/* its row: a plain mail (bit 7 would file it in Lan's HP), the
		 * sender's and the subject's places in the sorts */
		uint8_t row[4] = { 0x04, emu_read8(BN6_MAIL_TABLE + 4u * (uint32_t)m + 1), 0x08, (uint8_t)(0x40 + m) };
		emu_write(BN6_MAIL_TABLE + 4u * (uint32_t)m, row, sizeof row);
	}
	int ssize = rebuild(senders, slen, ns, srep, sout, sizeof sout), bsize = rebuild(bodies, blen, nb, brep, bout, sizeof bout);
	free(senders);
	free(bodies);
	if (!ssize || !bsize) return;
	emu_write(MAILS_AT, sout, (size_t)ssize);
	emu_write(BODIES_AT, bout, (size_t)bsize);
	if (emu_read32(BN6_MAIL_TEXT_PTR) == BN6_MAIL_TEXT_BUF) emu_write32(BN6_MAIL_TEXT_PTR, MAILS_AT);
	if (emu_read32(BN6_MAIL_BODY_PTR) == BN6_MAIL_BODY_BUF) emu_write32(BN6_MAIL_BODY_PTR, BODIES_AT);
}

int pet_mail_face(int m) {
	if (m == MAIL_FRIEND && friends_enabled()) return FACE_MAYL;
	if (m == MAIL_CLUB && friends_enabled()) return FACE_DEX;
	if (m == MAIL_PATROL && friends_enabled()) return FACE_DAD;
	if (m == MAIL_BBS) return FACE_NONE;
	return (m >= MAIL_REPORT && m <= MAIL_CODES) || m == MAIL_LAB || m == MAIL_LOOKS || m == MAIL_HOLIDAY || m == MAIL_FILM || mail_of(m) ? FACE_DAD : FACE_NONE;
}

/* The game's own giving of mail `m` (bn6f addMail_802f238), done here:
 * received and unread, first in the list of 128, the count one more. */
static bool mail_deliver(int m) {
	if (flag_get(BN6_FLAG_MAIL_GOT + m)) return false;
	flag_set(BN6_FLAG_MAIL_GOT + m);
	flag_set(BN6_FLAG_MAIL_NEW + m);
	flag_clear(BN6_FLAG_MAIL_READ + m);
	uint8_t list[128];
	for (int i = 0; i < 128; ++i) list[i] = emu_read8(BN6_MAIL_LIST + (uint32_t)i);
	memmove(list + 1, list, sizeof list - 1);
	list[0] = (uint8_t)m;
	emu_write(BN6_MAIL_LIST, list, sizeof list);
	emu_write32(BN6_MAIL_COUNT, emu_read32(BN6_MAIL_COUNT) + 1);
	return true;
}

/* Mail `m` first in the list (the lab's, as each layer makes them again):
 * taken out where it stands and put back at the head, the count as it was */
static void mail_first(int m) {
	uint8_t list[128];
	int n = 0;
	for (int i = 0; i < 128; ++i) {
		int id = emu_read8(BN6_MAIL_LIST + (uint32_t)i);
		if (id != m) list[n++] = (uint8_t)id;
	}
	if (n == 128) return;
	memmove(list + 1, list, (size_t)n);
	list[0] = (uint8_t)m;
	for (int i = n + 1; i < 128; ++i) list[i] = 0;
	emu_write(BN6_MAIL_LIST, list, sizeof list);
}

/* A checkpoint carries the inbox in BN6's RAM. Keep the order and
 * read marks of every other message when leaving the preview. */
static void remove_letter(int m) {
	if (!flag_get(BN6_FLAG_MAIL_GOT + m)) return;
	uint32_t n = emu_read32(BN6_MAIL_COUNT);
	if (n > BN6_MAIL_MAX) return;
	for (uint32_t i = 0; i < n; ++i) {
		if (emu_read8(BN6_MAIL_LIST + i) != m) continue;
		for (; i + 1 < n; ++i) emu_write8(BN6_MAIL_LIST + i, emu_read8(BN6_MAIL_LIST + i + 1));
		emu_write8(BN6_MAIL_LIST + i, 0);
		emu_write32(BN6_MAIL_COUNT, n - 1);
		flag_clear(BN6_FLAG_MAIL_GOT + m);
		flag_clear(BN6_FLAG_MAIL_NEW + m);
		flag_clear(BN6_FLAG_MAIL_READ + m);
		break;
	}
}

void pet_friend_restore(void) {
	if (friends_enabled()) return;
	remove_letter(MAIL_PATROL);
	remove_letter(MAIL_CLUB);
	remove_letter(MAIL_FRIEND);
}

bool pet_club_read(void) {
	return flag_get(BN6_FLAG_MAIL_GOT + MAIL_CLUB) && flag_get(BN6_FLAG_MAIL_READ + MAIL_CLUB);
}

void pet_patrol_read(void) {
	if (!friends_enabled() || friendship.project[FRIEND_GUTS] >= CLUB_BRIEFED || !flag_get(BN6_FLAG_MAIL_GOT + MAIL_PATROL) ||
	    !flag_get(BN6_FLAG_MAIL_READ + MAIL_PATROL)) return;
	friendship.project[FRIEND_GUTS] = CLUB_BRIEFED;
	friends_save();
}

static void patrol_mail(void) {
	if (!friends_enabled() || friendship.close[FRIEND_GUTS] != 4) return;
	mail_deliver(MAIL_PATROL);
	if (friendship.project[FRIEND_GUTS] >= CLUB_BRIEFED) {
		flag_clear(BN6_FLAG_MAIL_NEW + MAIL_PATROL);
		flag_set(BN6_FLAG_MAIL_READ + MAIL_PATROL);
	}
}

void pet_mail_film(bool seen) {
	mail_deliver(MAIL_FILM);
	if (!seen || !flag_get(BN6_FLAG_MAIL_NEW + MAIL_FILM)) return;
	flag_clear(BN6_FLAG_MAIL_NEW + MAIL_FILM);
	flag_set(BN6_FLAG_MAIL_READ + MAIL_FILM);
}

/* Preserve the letter on later visits. Reading it or answering
 * Dex in person retires the NEW mark, even on a fresh homecoming. */
void pet_friend_refresh(void) {
	install_mails();
	mail_deliver(MAIL_FRIEND);
	if (friendship.close[FRIEND_GUTS] < 3) return;
	mail_deliver(MAIL_CLUB);
	patrol_mail();
	if (friendship.club != CLUB_UNOPENED) {
		flag_clear(BN6_FLAG_MAIL_NEW + MAIL_CLUB);
		flag_set(BN6_FLAG_MAIL_READ + MAIL_CLUB);
	}
}

void pet_text_install(void) {
	install_names();
	install_descriptions();
	install_mails();
}

bool pet_text_items_held(void) {
	uint32_t items = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_KEY_ITEMS);
	/* (no toolkit to read: nothing to give either) */
	if (items < BN6_EWRAM || items >= BN6_EWRAM_END) return true;
	return emu_read8(items + (uint32_t)ITEM_RETIRED) == 0 && emu_read8(items + (uint32_t)ITEM_JUKEBOX) != 0;
}

void pet_text_items(void) {
	install_descriptions();
	int codes = codes_known(NULL, 0);
	item_set(ITEM_CODES, codes > 99 ? 99 : codes);
	item_set(ITEM_PASS, meta_dark_way_open() ? 1 : 0);
	item_set(ITEM_LIBRARY, 1);
	item_set(ITEM_RETIRED, 0);   /* Clear the old Square item on restored checkpoints. */
	item_set(ITEM_JUKEBOX, 1);
	item_set(ITEM_LAB, lab_there() ? 1 : 0);
}

/* (the lab's two at the head of the list, NEW only with news: the report
 * on an act's first layer, a new guardian ahead; the records once a
 * battle has changed them. A playtester never saw either NEW, so never
 * knew when to read them) */
static bool records_news(void) {
	static const uint8_t navis[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18 };
	uint32_t mark = 1;
	for (unsigned i = 0; i < sizeof navis; ++i) {
		const Rival *r = rival(navis[i]);
		mark = mark * 31u + (uint32_t)(r->met * 7 + r->megaman_won * 101 + r->navi_won * 1009);
	}
	mark += ((uint32_t)profile.duel_won << 16) | profile.duel_lost;
	if (mark == profile.records_mark) return false;
	profile.records_mark = mark;
	profile_save();
	return true;
}

/* The lab's mails: which are there (`there`) and which have news (`news`),
 * each as it is marked so in the profile */
static void lab_mails(bool there[MAIL_LAST + 1], bool news[MAIL_LAST + 1]) {
	for (int m = MAIL_REPORT; m <= MAIL_LAST; ++m) there[m] = true;
	news[MAIL_REPORT] = run.side_kind == LAYER_NORMAL && layer_in_act(run.depth) == 0;
	news[MAIL_RECORDS] = records_news();
	/* (and the codes', third, from the first code entered: NEW with each
	 * new one, issue #50) */
	int entered = profile_codes_entered();
	there[MAIL_CODES] = entered > 0;
	news[MAIL_CODES] = entered > profile.codes_mailed;
	if (news[MAIL_CODES]) { profile.codes_mailed = (uint8_t)entered; profile_save(); }
	/* (and the BBS's, last, NEW with each new post) */
	static Post post[24];
	int posts = bbs_posts(post);
	news[MAIL_BBS] = posts > profile.bbs_seen;
	if (news[MAIL_BBS]) { profile.bbs_seen = (uint8_t)posts; profile_save(); }
	/* (and the Battle Lab's, once the lab has sent it: NEW with each family whose data is complete since) */
	int data = battle_data_families_complete();
	there[MAIL_LAB] = lab_there();
	news[MAIL_LAB] = there[MAIL_LAB] && (data > profile.lab_mailed || !profile.lab_mailed);
	if (news[MAIL_LAB]) { profile.lab_mailed = (uint8_t)(data ? data : 1); profile_save(); }
	/* (and the colours', from the first palette past Classic: NEW once) */
	there[MAIL_LOOKS] = looks_there();
	news[MAIL_LOOKS] = there[MAIL_LOOKS] && !profile.looks_mailed;
	if (news[MAIL_LOOKS]) { profile.looks_mailed = 1; profile_save(); }
	/* (and December's, in a run of that season: NEW as it first comes,
	 * mail_deliver's, docs/game/seasons/december.md) */
	there[MAIL_FRIEND] = news[MAIL_FRIEND] = false;
	there[MAIL_CLUB] = news[MAIL_CLUB] = false;
	there[MAIL_PATROL] = news[MAIL_PATROL] = false;
	there[MAIL_FILM] = news[MAIL_FILM] = false;   /* (keynote_news.c's) */
	there[MAIL_HOLIDAY] = run_season() == SEASON_DECEMBER;
	news[MAIL_HOLIDAY] = false;
}

int pet_text_refresh(void) {
	pet_friend_restore();
	pet_text_items();
	install_mails();
	int got = 0;
	for (int m = 1; m <= 18; ++m)
		if (mail_of(m) && guardian_known(m) && mail_deliver(m)) got = m;
	bool there[MAIL_LAST + 1], news[MAIL_LAST + 1];
	lab_mails(there, news);
	for (int m = MAIL_LAST; m >= MAIL_REPORT; --m) {
		if (!there[m]) continue;
		mail_deliver(m);
		if (news[m]) { flag_set(BN6_FLAG_MAIL_NEW + m); flag_clear(BN6_FLAG_MAIL_READ + m); }
		mail_first(m);
	}
	patrol_mail();
	return got;
}

const char *pet_saved_text(void) { return "Run saved."; }

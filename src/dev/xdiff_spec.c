/* xdiff_spec.h's parser: each NAME=VALUE item into the spec */
#include "xdiff_spec.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn5.h"
#include "chip_entry.h"
#include "emu.h"
#include "soulbn4.h"
#include "soulteam.h"

/* ---- the spec ---- */

static uint32_t buttons(const char *s) {
	static const struct { const char *name; uint32_t key; } names[] = {
		{ "A", KEY_A }, { "B", KEY_B }, { "SELECT", KEY_SELECT }, { "START", KEY_START }, { "RIGHT", KEY_RIGHT },
		{ "LEFT", KEY_LEFT }, { "UP", KEY_UP }, { "DOWN", KEY_DOWN }, { "R", KEY_R }, { "L", KEY_L },
	};
	char buf[64];
	snprintf(buf, sizeof buf, "%s", s);
	uint32_t k = 0;
	char *save = NULL;
	for (char *t = strtok_r(buf, "+", &save); t; t = strtok_r(NULL, "+", &save))
		for (size_t i = 0; i < sizeof names / sizeof *names; ++i)
			if (!strcmp(t, names[i].name)) k |= names[i].key;
	return k;
}

/* "4F@62,01@51": enemy ids at column, row */
static bool foes_parse(Spec *s, char *v) {
	char *save = NULL;
	for (char *t = strtok_r(v, ",", &save); t; t = strtok_r(NULL, ",", &save)) {
		unsigned id;
		int c, r;
		if (sscanf(t, "%x@%1d%1d", &id, &c, &r) != 3 || c < 1 || c > 6 || r < 1 || r > 3 || s->nfoes >= MAX_FOES) return false;
		s->foes[s->nfoes].id = (int)id;
		s->foes[s->nfoes++].panel = r << 4 | c;
	}
	return s->nfoes > 0;
}

/* "150:UP:5,200:B+UP:2" */
static bool keys_parse(Spec *s, char *v) {
	char *save = NULL;
	for (char *t = strtok_r(v, ",", &save); t; t = strtok_r(NULL, ",", &save)) {
		unsigned at, n;
		char k[48];
		if (sscanf(t, "%u:%47[^:]:%u", &at, k, &n) != 3 || s->nkeys >= MAX_KEYS) return false;
		s->keys[s->nkeys++] = (Key){ at, n, buttons(k) };
	}
	return true;
}

/* "0000,000C,0236": hex numbers into out (at most max); how many, -1 where one is not */
static int hex_list(char *v, int *out, int max) {
	int n = 0;
	char *save = NULL;
	for (char *t = strtok_r(v, ",", &save); t; t = strtok_r(NULL, ",", &save)) {
		char *end;
		long x = strtol(t, &end, 16);
		if (*end || x < 0 || x > 0xFFFF || n >= max) return -1;
		out[n++] = (int)x;
	}
	return n;
}

/* "1:A.4/-.8/RIGHT.4": a Custom screen's keys, its screen and its steps */
static bool script_parse(Spec *s, int game, char *v) {
	if (s->nscripts >= MAX_SCRIPTS) return false;
	CustomScript *c = &s->scripts[s->nscripts];
	char *colon = strchr(v, ':');
	if (!colon || (c->screen = atoi(v)) < 1) return false;
	c->game = game;
	c->nsteps = 0;
	char *save = NULL;
	for (char *t = strtok_r(colon + 1, "/", &save); t; t = strtok_r(NULL, "/", &save)) {
		char *dot = strrchr(t, '.');
		if (!dot || c->nsteps >= MAX_SCRIPT_STEPS || atoi(dot + 1) < 1) return false;
		*dot = 0;
		c->steps[c->nsteps++] = (ScriptStep){ strcmp(t, "-") ? buttons(t) : 0, atoi(dot + 1) };
	}
	++s->nscripts;
	return c->nsteps > 0;
}

/* "342C,0001" or "258:12": a folder's or a deck's entries into out (at most max), each hex chip | code << 9 or, for a chip
 * past nine bits, hex chip:code; BN6's (`bn6`) kept in this build's form (chip_entry.h), BN5's as they are, nine-bit; how
 * many, -1 where one is not */
static int entry_list(char *v, int *out, int max, bool bn6) {
	int n = 0;
	char *save = NULL;
	for (char *t = strtok_r(v, ",", &save); t; t = strtok_r(NULL, ",", &save)) {
		char *end;
		long x = strtol(t, &end, 16), code = *end == ':' ? strtol(end + 1, &end, 16) : -1;
		if (*end || x < 0 || x > 0xFFFF || n >= max) return -1;
		if (code < 0) out[n++] = bn6 ? chip_entry_from9((uint16_t)x) : (int)x;
		else if (!bn6 || x > (long)CHIP_ID_MASK || code > 0x1F) return -1;
		else out[n++] = chip_entry((unsigned)x, (unsigned)code);
	}
	return n;
}

/* (`name` is `stem` and a game's digit: 4 where `bn4` lets BN4's, 5 or 6) */
static bool item_of(const char *name, const char *stem, bool bn4) {
	size_t n = strlen(stem);
	return !strncmp(name, stem, n) && (name[n] == '5' || name[n] == '6' || (bn4 && name[n] == '4')) && !name[n + 1];
}

/* MegaMan's setup in each game: event flags, a folder, his buster, kept from harm, the Custom screens' keys; -1 where
 * `name` is none of them */
static int megaman_parse(Spec *s, const char *name, char *v) {
	/* (the reference's is BN5's or, a BN4 spec's, BN4's: one place, as a spec has one reference) */
	int last = name[strlen(name) - 1], k = last == '5' || last == '4' ? 0 : 1, got[BN6_FOLDER_ENTRIES];
	if (item_of(name, "flags", false)) return (s->nflags[k] = hex_list(v, s->flags[k], MAX_FLAGS)) > 0;
	if (item_of(name, "folder", true)) {
		int n = entry_list(v, got, BN6_FOLDER_ENTRIES, k == 1);
		for (int i = 0; n > 0 && i < BN6_FOLDER_ENTRIES; ++i) s->folder[k][i] = (uint16_t)got[i % n];
		return (s->nfolder[k] = n) > 0;
	}
	if (item_of(name, "deck", true)) {
		int n = entry_list(v, got, BN6_FOLDER_ENTRIES, k == 1);
		for (int i = 0; n > 0 && i < BN6_FOLDER_ENTRIES; ++i) s->deck[k][i] = (uint16_t)got[i % n];
		return (s->ndeck[k] = n > 0 ? BN6_FOLDER_ENTRIES : 0) > 0;
	}
	if (item_of(name, "cust", true)) return script_parse(s, last - '0', v);
	if (!strcmp(name, "buster"))
		return sscanf(v, "%d:%d:%d", &s->buster[0], &s->buster[1], &s->buster[2]) == 3 && s->buster[0] >= 0 && s->buster[0] <= BN5_BUSTER_MAX &&
			s->buster[1] >= 0 && s->buster[1] <= BN5_BUSTER_MAX && s->buster[2] >= 0 && s->buster[2] <= BN5_BUSTER_MAX;
	if (!strcmp(name, "safe")) return (s->safe = atoi(v) != 0), 1;
	if (!strcmp(name, "dark")) return (s->dark = atoi(v) != 0), 1;
	return -1;
}

/* ncp5=VARIANT:COL:ROW, ncp6=: hex, a NaviCust program on each game's own board (xdiff_ncp.h); -1 another item */
static int ncp_parse(Spec *s, const char *name, const char *v) {
	if (!item_of(name, "ncp", false)) return -1;
	int k = name[strlen(name) - 1] == '5' ? 0 : 1;
	unsigned a, b, c;
	if (sscanf(v, "%x:%x:%x", &a, &b, &c) != 3 || !a || a > 0xFF || b > 6 || c > 6) return 0;
	s->ncp[k].variant = (int)a;
	s->ncp[k].col = (int)b;
	s->ncp[k].row = (int)c;
	return 1;
}

/* film=FROM:TO:STEP:PREFIX, and state4=PATH and state5=PATH (BN4's or BN5's state for romlab): 1 taken, 0 refused, -1 another item */
static int film_parse(Spec *s, const char *name, const char *v) {
	if (!strcmp(name, "state4")) return snprintf(s->state4, sizeof s->state4, "%s", v) > 0;
	if (!strcmp(name, "state5")) return snprintf(s->state5, sizeof s->state5, "%s", v) > 0;
	if (strcmp(name, "film")) return -1;
	Film *m = &s->film;
	return sscanf(v, "%d:%d:%d:%159s", &m->from, &m->to, &m->step, m->prefix) == 4 && m->step > 0 && m->to >= m->from;
}

/* the Souls BN6's MegaMan holds, the rule or parts of them broken (the comparator's own test), and BN4's karma; -1 where `name` is
 * none of them */
static int souls_parse(Spec *s, const char *name, const char *v) {
	if (!strcmp(name, "souls4")) return (s->souls4 = (unsigned)strtoul(v, NULL, 16)) != 0 && s->souls4 < 1u << 12;
	if (!strcmp(name, "karma4")) return (s->karma4 = atoi(v)) >= 0 && s->karma4 <= 0xFFFF;
	if (!strcmp(name, "calm4")) return (s->calm4 = atoi(v) != 0), 1;
	if (!strcmp(name, "confuse6")) return (s->confuse6 = atoi(v) != 0), 1;
	if (!strcmp(name, "mood4")) return (s->mood4 = atoi(v) != 0), 1;
	if (!strcmp(name, "souls6")) return (s->souls6 = (unsigned)strtoul(v, NULL, 16)) != 0;
	if (!strcmp(name, "souls5")) return (s->souls5 = (unsigned)strtoul(v, NULL, 16)) != 0 && s->souls5 < 1u << SOULS_TEAM;
	if (!strcmp(name, "unitebreak")) return (s->unitebreak = atoi(v)) > 0;
	if (!strcmp(name, "soulbreak")) return (s->soulbreak = atoi(v)) > 0;
	return -1;
}

/* the Dark Soul's chip AI's lists: BN6's written from BN5's (dslist), MegaMan's side's in BN5 given (dschips, BN5's ids) */
static int dark_parse(Spec *s, const char *name, char *v) {
	int got[BN6_FOLDER_ENTRIES];
	if (!strcmp(name, "dslist")) return (s->dslist = atoi(v) != 0), 1;
	if (strcmp(name, "dschips")) return -1;
	int n = hex_list(v, got, BN6_FOLDER_ENTRIES);
	for (int i = 0; i < n; ++i) s->dschips[i] = (uint16_t)got[i];
	s->dslist = true;
	return (s->ndschips = n) > 0;
}

/* the spec's numbers: MegaMan's panel, HP and element, the frames, the seed, the foes held, the field's column
 * pattern; -1 where `name` is none of them */
/* setupskip=KEY:N,...: the opening's draws of each KEY paired from its end (Spec.skip_key); -1 where `name` is not it */
static int skips_parse(Spec *s, const char *name, const char *v) {
	if (strcmp(name, "setupskip")) return -1;
	for (const char *p = v; *p && s->nskips < XD_SETUP_SKIPS; ++s->nskips) {
		unsigned key;
		int n, used = 0;
		if (sscanf(p, "%x:%d%n", &key, &n, &used) != 2 || n <= 0 || n > 64) return 0;
		s->skip_key[s->nskips] = key;
		s->skip_n[s->nskips] = n;
		p += used;
		if (*p == ',') ++p;
		else if (*p) return 0;
	}
	return s->nskips > 0;
}

/* panels=CR:T[/T6][@N][,CR:T...]: each panel (column C, row R, a hex digit each, the field's 1-6 and 1-3) given type T (hex) as
 * the fight begins, or at fight frame N (decimal) by the fight's timer, in BN6's battle type T6 where it is given (BN4's lava 8,
 * BN6's 0xD) */
static bool panels_parse(Spec *s, const char *v) {
	for (const char *p = v; *p; ) {
		unsigned cr, t;
		int n = 0;
		if (s->npanels >= MAX_PANELS || sscanf(p, "%2x:%x%n", &cr, &t, &n) != 2 || !n) return false;
		unsigned col = cr >> 4, row = cr & 0xF;
		unsigned t6 = t;
		p += n;
		if (*p == '/' && (sscanf(p + 1, "%x%n", &t6, &n) != 1 || !n)) return false;
		if (*p == '/') p += 1 + n;
		unsigned at = 0;
		if (*p == '@' && (sscanf(p + 1, "%u%n", &at, &n) != 1 || !n || at > 0xFFFF)) return false;
		if (*p == '@') p += 1 + n;
		s->panels[s->npanels].at = (uint16_t)at;
		if (col < 1 || col > 6 || row < 1 || row > 3 || !t || t > 0x1F || !t6 || t6 > 0x1F) return false;
		s->panels[s->npanels].col = (uint8_t)col;
		s->panels[s->npanels].row = (uint8_t)row;
		s->panels[s->npanels].type6 = (uint8_t)t6;
		s->panels[s->npanels++].type = (uint8_t)t;
		if (*p == ',') ++p;
		else if (*p) return false;
	}
	return s->npanels > 0;
}

static int numbers_parse(Spec *s, const char *name, const char *v) {
	unsigned a, b;
	if (!strcmp(name, "hp")) return (s->hp = atoi(v)) > 0 && s->hp <= 9999;
	if (!strcmp(name, "frames")) return (s->frames = atoi(v)) > 0;
	if (!strcmp(name, "hold")) return (s->hold = atoi(v)) > 0 && s->hold <= 0xFFFF;
	if (!strcmp(name, "hide")) return (s->hide = atoi(v)) > 0 && s->hide <= 0xFFFF;
	if (!strcmp(name, "panels")) return panels_parse(s, v);
	if (!strcmp(name, "lag")) return (s->lag = atoi(v)) > 0 && s->lag <= 4;
	if (!strcmp(name, "mm_element")) return (s->mm_element = atoi(v)) >= 0 && s->mm_element <= 4;
	if (!strcmp(name, "sides")) return sscanf(v, "%x", &a) == 1 && a && a < 0x40 && (s->sides = (int)a) > 0;
	bool mm = !strcmp(name, "mm"), seed = !strcmp(name, "seed");
	if (!mm && !seed) return -1;
	if ((mm ? sscanf(v, "%1u%1u", &a, &b) : sscanf(v, "%x:%x", &a, &b)) != 2) return 0;
	if (seed) {
		s->seed[0] = a;
		s->seed[1] = b;
		return 1;
	}
	/* (columns 1-4: a field where MegaMan's side is four wide or Surrounded, sides=30 or 33) */
	if (a < 1 || a > 4 || b < 1 || b > 3) return 0;
	s->mm = (int)(b << 4 | a);
	return 1;
}

/* "080050EC:08004C98:1A[:0]": a BN6 routine whose body is BN5's, a draw within it keyed by its BN5 twin (rng=replay), and
 * the word BN5's draws there take where not BN6's */
static bool twin_parse(Spec *s, const char *v) {
	unsigned a, b, n;
	int word = -1;
	int got = sscanf(v, "%x:%x:%x:%d", &a, &b, &n, &word);
	if (s->ntwins >= MAX_TWINS || got < 3 || !n || word < -1 || word > 1) return false;
	s->twins[s->ntwins++] = (XdTwin){ a, b, n, word };
	return true;
}

/* the comparator's own test's breaks: a poke (poke5=: at an address of
 * BN5's moved code, written at its copy; poke6=: at BN6's own address,
 * though a moved range's BN4 or BN5 addresses hold it), a call aimed elsewhere; and a
 * spec's change made in both games' copies alike (both=, an address of
 * BN5's: an element given, to put the engine's handling of it under
 * test), or in each game at its own place (each=BN5:BN6:value:size: a
 * table of the engine's both games have); -1 where `name` is none of them */
static int breaks_parse(Spec *s, const char *name, const char *v) {
	unsigned a, b, c;
	int n = 2;
	if (!strcmp(name, "each")) {
		if (s->npokes >= MAX_POKES || sscanf(v, "%x:%x:%x:%d", &a, &b, &c, &n) != 4 || (n != 1 && n != 2 && n != 4)) return 0;
		s->pokes[s->npokes++] = (Poke){ b, c, n, false, false, a, false };
		return 1;
	}
	bool call = !strcmp(name, "call"), both = !strcmp(name, "both"), bn5 = !strcmp(name, "poke5"), own = !strcmp(name, "poke6");
	if (!call && !both && !bn5 && !own && strcmp(name, "poke")) return -1;
	if (s->npokes >= MAX_POKES) return 0;
	if (call ? sscanf(v, "%x:%x", &a, &b) != 2 : sscanf(v, "%x:%x:%d", &a, &b, &n) < 2 || (n != 1 && n != 2 && n != 4) || (both && n == 1)) return 0;
	s->pokes[s->npokes++] = (Poke){ a, b, call ? 0 : n, both, bn5, 0, own };
	return 1;
}

/* game=bn5|bn6: one of them alone; bn4: BN4's own battle alone (xdiff_bn4.h); bn4:trace BN4's traced alone (OUT.bn4),
 * bn4:bn6 BN4's traced against BN6's (OUT.bn4 and OUT.bn6, xdiff_bn4_trace.h) */
static bool game_parse(Spec *s, const char *v) {
	s->bn5 = !strcmp(v, "bn5");
	s->bn6 = !strcmp(v, "bn6") || !strcmp(v, "bn4:bn6");
	s->bn4 = !strcmp(v, "bn4") ? XD_BN4_ALONE : !strcmp(v, "bn4:trace") ? XD_BN4_TRACE : !strcmp(v, "bn4:bn6") ? XD_BN4_BN6 : 0;
	return s->bn5 || s->bn6 || s->bn4;
}

void xd_flags5_put(const Spec *s, uint32_t flags, uint8_t (*rd8)(uint32_t), void (*wr8)(uint32_t, uint8_t)) {
	for (int i = 0; i < s->nflags[0]; ++i) {
		uint32_t f = (uint32_t)s->flags[0][i], a = flags + (f >> 3);
		wr8(a, (uint8_t)(rd8(a) | 0x80u >> (f & 7)));
	}
	for (int n = SOUL_TEAM_FIRST; n < SOUL_TEAM_FIRST + SOULS_TEAM; ++n) {
		if (!(s->souls5 >> (n - SOUL_TEAM_FIRST) & 1)) continue;
		uint32_t f = SOUL_TEAM_FLAG(n), a = flags + (f >> 3);
		wr8(BN5_SOUL_FLAGS + (uint32_t)(n - 1), (uint8_t)f);
		wr8(a, (uint8_t)(rd8(a) | 0x80u >> (f & 7)));
	}
}

bool xd_spec_bn4_code(const Spec *s) { return s->bn4 || (s->souls6 & SOULS_HELD_BN4_MASK) != 0; }

/* MegaMan's setup, then his NaviCust's */
static int subject_parse(Spec *s, const char *name, char *v) {
	int r = megaman_parse(s, name, v);
	return r < 0 ? ncp_parse(s, name, v) : r;
}

static bool item_parse(Spec *s, const char *name, char *v) {
	int r = numbers_parse(s, name, v);
	if (r < 0) r = breaks_parse(s, name, v);
	if (r < 0) r = subject_parse(s, name, v);
	if (r < 0) r = dark_parse(s, name, v);
	if (r < 0) r = souls_parse(s, name, v);
	if (r < 0) r = film_parse(s, name, v);
	if (r < 0) r = skips_parse(s, name, v);
	if (r >= 0) return r > 0;
	if (!strcmp(name, "foes")) return foes_parse(s, v);
	if (!strcmp(name, "keys")) return keys_parse(s, v);
	if (!strcmp(name, "out")) return snprintf(s->out, sizeof s->out, "%s", v) > 0;
	if (!strcmp(name, "rng")) return (s->follow = !strcmp(v, "follow")) || (s->replay = !strcmp(v, "replay"));
	if (!strcmp(name, "twin")) return twin_parse(s, v);
	if (!strcmp(name, "shot")) {
		Shot *h = &s->shots[s->nshots];
		return s->nshots < MAX_SHOTS && sscanf(v, "%d:%d:%d:%159s", &h->game, &h->screen, &h->frame, h->path) == 4 && ++s->nshots;
	}
	if (!strcmp(name, "field")) {
		unsigned f, f6 = 0x100;
		int got = sscanf(v, "%x:%x", &f, &f6);
		s->field = got >= 1 && f < 0x100 ? (int)f : -1;
		s->field6 = got == 2 && f6 < 0x100 ? (int)f6 : -1;
		return s->field >= 0 && (got == 1 || s->field6 >= 0);
	}
	if (!strcmp(name, "game")) return game_parse(s, v);
	return false;
}

bool xd_spec_parse(const char *text, Spec *s) {
	*s = (Spec){ .mm = 0x22, .hp = 100, .frames = 1200, .field6 = -1, .karma4 = -1, .mm_element = -1, .seed = { 0x12345678u, 0x9ABCDEF0u }, .bn5 = true, .bn6 = true,
		.buster = { -1, -1, -1 } };
	snprintf(s->out, sizeof s->out, "xdiff");
	char buf[4096];
	snprintf(buf, sizeof buf, "%s", text);
	char *save = NULL;
	for (char *t = strtok_r(buf, ";", &save); t; t = strtok_r(NULL, ";", &save)) {
		char *eq = strchr(t, '=');
		if (!eq) { fprintf(stderr, "xdiff: %s is no item (NAME=VALUE)\n", t); return false; }
		*eq = 0;
		if (!item_parse(s, t, eq + 1)) { fprintf(stderr, "xdiff: %s=%s is not understood\n", t, eq + 1); return false; }
	}
	return s->nfoes > 0;
}

/* (a GBA address in EWRAM) */
static bool in_ewram(uint32_t a) { return a >= BN6_EWRAM && a < BN6_EWRAM_END; }

void xd_folder_put(const FolderPlaces *p, const uint16_t *folder) {
	uint32_t folders = p->rd32(p->toolkit + p->folders), marks = p->rd32(p->toolkit + p->marks);
	if (!in_ewram(folders) || !in_ewram(marks)) { fprintf(stderr, "xdiff: no folder in this game's state\n"); return; }
	for (uint32_t i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
		uint32_t id = folder[i] & p->id_mask;
		p->wr16(folders + 2 * i, folder[i]);
		p->wr8(marks + id, (uint8_t)(p->rd8(p->keys + id) ^ p->key_xor));
	}
	if (p->regular) p->wr8(p->regular, 0xFF);
	for (uint32_t i = 0; p->tags && i < 2; ++i) p->wr8(p->tags + i, 0xFF);
}

/* The folder's chips in BN6's pack too, one of each chip and code at least: the battle's deal takes a chip of the folder only
 * where its code is one of its record's and the pack counts one so (0x08006EA4), and gives BN6's junk chip 389 for it else
 * (the chips' specs use codes BN6's records have) */
void xd_pack_own(const uint16_t *folder) {
	uint32_t pack = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_PACK), records = emu_read32(BN6_CHIP_TABLE_REF);
	for (uint32_t i = 0; i < BN6_FOLDER_ENTRIES && in_ewram(pack); ++i) {
		uint32_t id = chip_entry_id(folder[i]), code = chip_entry_code(folder[i]), k = 0;
		uint32_t at = bn6_pack_entry(pack, id);
		if (!at) continue;
		while (k < 4 && emu_read8(records + BN6_CHIP_RECORD_SIZE * id + BN6_CHIP_CODES + k) != code) ++k;
		if (k == 4) k = 0;
		if (!emu_read8(at + k)) emu_write8(at + k, 1);
	}
}

/* (the opening's draws of the spec's keys paired from its end, xd_replay_setup_skip: with rng=replay against BN4's alone; false
 * where the log has no room for them) */
bool xd_setup_skips(const Spec *s, XdLog *a, XdLog *b) {
	for (int i = 0; s->replay && s->bn4 && a && b && i < s->nskips; ++i)
		if (!xd_replay_setup_skip(b, s->skip_key[i], s->skip_n[i])) return false;
	return true;
}

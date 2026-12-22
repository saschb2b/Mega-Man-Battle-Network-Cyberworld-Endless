/* lockstep: two layouts of one game side by side, the same buttons for both, their pictures, their play and their memory
 * compared frame by frame. tools/rom_lockstep.py builds it in romlab's image and writes its scripts.
 *
 *   lockstep A.gba B.gba MAP OUTDIR < script
 *
 * B has the USA build's layout (docs/rom/), and every address in a script is B's. A is the cartridge: MAP holds a u32 for
 * each halfword of its ROM, that halfword's place in B or FFFFFFFF. MAP "-" when both have one layout.
 *
 *   run N | keys K... | tap K [N] | mash K N     frames with these keys (tap: 8 more with none)
 *   rnd SEED N [K...]                            N frames of random presses, these keys never
 *   set8|16|32 ADDR VALUE, clr8|16|32 ADDR BITS  both sides' memory
 *   warp GROUP MAP                               onto a map, through the game's own warp
 *   fight ID...                                  a battle against up to four enemies, through the game's own start
 *   skip LOW HIGH [beside]                       memory left out of the comparison (beside: but in a battle)
 *   moved D...                                   buffers of the work RAM, and pointers into them, may be this much higher in A (hex)
 *   god HP                                       MegaMan's HP, held there in every battle (0: let go)
 *   keep, back                                   both sides' states kept, and taken up again
 *   shot NAME                                    both pictures as PPM
 *   ram N                                        each word that differs, up to N lines
 *   mark NAME                                    what differed since the last mark: a line `mark NAME ...` */
#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <mgba-util/vfs.h>
#include <mgba/internal/gba/gba.h>
#include <mgba/internal/arm/arm.h>
#include <mgba/internal/arm/isa-inlines.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NONE 0xFFFFFFFFu
#define ROM_HALVES 0x400000u
/* the game's own (the USA build's places; the names in docs/rom/ and src/emu/bn6.h) */
#define FRAME_COUNT 0x0200A210u  /* u16, one more each frame of the main loop */
#define UPDATE      0x080050ECu  /* the main loop's call of the map's update: the game stands between two frames there */
#define ENTER_MAP   0x08005C04u  /* onto the map in WARP */
#define WARP        0x02011BB0u
#define START_FIGHT 0x08005BC8u  /* a battle from its record */
#define GAME_STATE  0x02001B80u  /* u8, the sub-mode: 8 and 0xC a battle */
#define HP          0x0203A9D4u  /* u16, MegaMan's in a battle, his most beside it */
#define FREE_ROM    0x087FFE00u  /* empty in both: the records a script starts a battle or a warp with */
#define BUFFERS     0x02011800u  /* from here to the work RAM's end each mode unpacks what it needs */
#define INNER       0x03005B00u  /* the code BN6 copies into the inner memory, from INNER_ROM */
#define INNER_END   0x03007A00u
#define INNER_ROM   0x001D6000u

static struct mCore *core[2];
static color_t *shown[2];
static unsigned width, height, keys;
static uint32_t *to_b, *to_a;    /* NULL: one layout */
static const char *out;
static int hp_held;

static struct ARMCore *cpu(int k) { return core[k]->cpu; }
static uint32_t pc(int k) { return cpu(k)->gprs[ARM_PC] - (cpu(k)->executionMode == MODE_THUMB ? 2 : 4); }
static uint32_t word(int k, uint32_t at) { return core[k]->rawRead32(core[k], at, -1); }
static uint32_t half(int k, uint32_t at) { return core[k]->rawRead16(core[k], at, -1); }
static uint32_t odd(int k, uint32_t at) { uint32_t v = 0; for (int i = 4; i-- > 0;) v = v << 8 | core[k]->rawRead8(core[k], at + i, -1); return v; }
static void put(int k, uint32_t at, uint32_t v, int bytes) { for (int i = 0; i < bytes; ++i) core[k]->rawWrite8(core[k], at + i, -1, v >> 8 * i & 255); }

/* a value of A as B would hold it: a pointer into the ROM, the inner memory's code or the work RAM the layouts keep apart */
static uint32_t as_b(uint32_t v) {
	if (!to_b) return v;
	uint32_t top = v & 0xFF800000u, m = NONE;
	if (top == 0x08000000u || top == 0x88000000u) {
		m = to_b[(v & 0x7FFFFF) >> 1];
		return m == NONE ? v : top | m | (v & 1);
	}
	if (v >= INNER && v < INNER_END) {
		m = to_b[(v - INNER + INNER_ROM) >> 1];
		return m == NONE ? v : m - INNER_ROM + INNER + (v & 1);
	}
	return v;
}

/* B's work RAM or ROM address as A has it: the save block's end 0x40 lower, the modes' memory 0x400 and 0x600 higher */
static uint32_t a_of(uint32_t at) {
	if (!to_b) return at;
	if (at >> 23 == 0x08000000u >> 23) { uint32_t m = to_a[(at & 0x7FFFFF) >> 1]; return m == NONE ? at : 0x08000000u | m | (at & 1); }
	if (at >= 0x0200370Cu && at < 0x0200513Cu) return at - 0x40;
	if (at >= 0x02011800u && at < 0x02013A00u) return at + 0x400;
	if (at >= 0x02013A00u && at < 0x02033A00u) return at + 0x600;
	return at;
}

static uint32_t moves[32], skips[32][3];
static int nmoves, nskips;

static int alike(uint32_t a, uint32_t b) {
	if (a == b || as_b(a) == b || (b >> 24 == 2 && a_of(b) == a) || (b >> 24 == 0x82 && (a_of(b & 0x7FFFFFFF) | 0x80000000u) == a)) return 1;
	for (int i = 0; i < nmoves && a >> 24 == 2 && b >> 24 == 2; ++i) if (a - b == moves[i]) return 1;
	return 0;
}
static int elsewhere(uint32_t at, uint32_t b) {
	for (int i = 0; at >= BUFFERS && i < nmoves; ++i) if (at + moves[i] < 0x02040000u && at + moves[i] >= BUFFERS && alike(word(0, at + moves[i]), b)) return 1;
	return 0;
}

/* ---- what differed since the last mark ---- */

static struct { long frames, pictures, first, parted; int pixels; } seen;
static long frames, lag[2], apart;    /* apart: the frames in a row the play has been */
static int shots;

static void ppm(const char *name) {
	for (int k = 0; k < 2; ++k) {
		char path[700]; snprintf(path, sizeof path, "%s/%s_%c.ppm", out, name, "ab"[k]);
		FILE *f = fopen(path, "wb"); if (!f) continue;
		fprintf(f, "P6\n%u %u\n255\n", width, height);
		for (unsigned i = 0; i < width * height; ++i) for (int s = 0; s < 24; s += 8) fputc(shown[k][i] >> s & 255, f);
		fclose(f);
	}
}

static int in_battle(int k) { int mode = core[k]->rawRead8(core[k], GAME_STATE, -1); return mode == 8 || mode == 0xC; }

/* the end of the memory `at` is left out with, 0 where it is compared */
static uint32_t skipped(uint32_t at) {
	int fighting = in_battle(0) && in_battle(1);
	for (int i = 0; i < nskips; ++i) if (at >= skips[i][0] && at < skips[i][1] && !(skips[i][2] && fighting)) return skips[i][1];
	return 0;
}

/* both random numbers and, in a battle, the HP of MegaMan and of two enemies. A side that lags is seen in the middle of its
 * frame, before its dice are rolled: only what is still apart LASTING frames on has parted */
#define LASTING 8
static int parted(void) {
	static const uint32_t at[] = { 0x020013F0u, 0x02001120u, HP, HP + 0xD8, HP + 2 * 0xD8 };
	for (int i = 0; i < (in_battle(0) && in_battle(1) ? 5 : 2); ++i) {
		uint32_t a = word(0, at[i]), b = word(1, at[i]);
		if (i >= 2) a &= 0xFFFF, b &= 0xFFFF;
		if (a != b && !(i >= 2 && (!a || !b))) return 1;    /* (one side's enemy is not there yet: the next frame tells) */
	}
	return 0;
}

/* how many words of memory differ, up to `show` of them told */
static int memory(int show) {
	uint32_t sp = cpu(0)->gprs[ARM_SP] > cpu(1)->gprs[ARM_SP] ? cpu(0)->gprs[ARM_SP] : cpu(1)->gprs[ARM_SP];    /* below it lie only old values */
	const uint32_t area[][2] = { { 0x02000000u, 0x02040000u }, { 0x03000000u, INNER }, { sp & ~3u, 0x03007F00u } };
	int n = 0;
	for (unsigned r = 0; r < sizeof area / sizeof *area; ++r)
		for (uint32_t at = area[r][0]; at < area[r][1]; at += 4) {
			uint32_t past = skipped(at);
			if (past) { at = past - 4; continue; }
			uint32_t mine = a_of(at), a = word(0, mine), b = word(1, at);
			int ok = alike(a, b) || (at >> 24 == 2 && elsewhere(at, b));
			/* a pointer that starts inside this word or the one before */
			for (int s = -3; s < 4 && !ok; ++s) if (s) { uint32_t x = odd(0, mine + s), y = odd(1, at + s); ok = x != y && alike(x, y); }
			if (ok) continue;
			if (n++ < show) printf("ram %08x %08x %08x wants %08x\n", at, a, b, as_b(a));
		}
	return n;
}

static void mark(const char *name) {
	printf("mark %s frames %ld pictures %ld first %ld pixels %d parted %ld memory %d\n", name, seen.frames, seen.pictures, seen.first, seen.pixels, seen.parted, memory(0));
	fflush(stdout);
	memset(&seen, 0, sizeof seen);
}

/* ---- frames ---- */

static void frame(void) {
	for (int k = 0; k < 2; ++k) {
		if (hp_held && in_battle(k)) put(k, HP, hp_held, 2);
		core[k]->setKeys(core[k], keys); core[k]->runFrame(core[k]);
	}
	/* tied to the game's own count of its frames: the side that lagged gets the frames it needs */
	for (int i = 0; i < 40; ++i) {
		int16_t d = (int16_t) (half(0, FRAME_COUNT) - half(1, FRAME_COUNT));
		if (!d) break;
		int k = d > 0; ++lag[k]; core[k]->runFrame(core[k]);
		if (i == 39) printf("stuck at frame %ld: a pc %08x (%08x), b pc %08x\n", frames, pc(0), as_b(pc(0)), pc(1));
	}
	++frames; ++seen.frames;
	apart = parted() ? apart + 1 : 0;
	if (!seen.parted && apart >= LASTING) seen.parted = seen.frames < LASTING ? 1 : seen.frames - LASTING + 1;
	int d = 0;
	for (unsigned i = 0; i < width * height; ++i) d += ((shown[0][i] ^ shown[1][i]) & 0xFFFFFF) != 0;    /* (mGBA's own flags above the colour) */
	if (!d) return;
	if (!seen.pictures++) seen.first = seen.frames;
	if (d > seen.pixels) {
		seen.pixels = d;
		if (to_b && d > 16 && shots < 40) { char name[32]; snprintf(name, sizeof name, "differs%06ld", frames); ppm(name); ++shots; }
	}
}
static void run(long n) { while (n-- > 0) frame(); }

/* random presses, more of A and of the directions than of the rest */
static void random_presses(unsigned long s, long n, unsigned never) {
	static const unsigned pick[24] = { 0, 1, 1, 1, 1, 2, 2, 8, 0x10, 0x20, 0x40, 0x80, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 1, 0, 0x51, 0x92, 0, 1 };
	for (int left = 0; n-- > 0; --left, frame())
		if (!left) { s = s * 1103515245u + 12345u; unsigned r = s >> 16 & 0x7fff; left = 2 + r % 24; keys = pick[(r >> 5) % 24] & ~never; }
	keys = 0;
}

/* ---- the game's own routines ---- */

static int step_to(int k, uint32_t at) {
	for (long n = 0; n < 60000000; ++n) { if (pc(k) == at) return 1; core[k]->step(core[k]); }
	return 0;
}
static void go(struct ARMCore *c, uint32_t at) { c->gprs[ARM_PC] = at & ~1u; ThumbWritePC(c); }

/* `fn` called with r0 where the main loop would run the map's update, and back */
static void call_game(uint32_t fn, uint32_t r0) {
	for (int k = 0; k < 2; ++k) {
		struct ARMCore *c = cpu(k); uint32_t kept[8];
		int ok = step_to(k, k ? UPDATE : a_of(UPDATE));
		uint32_t lr = c->gprs[ARM_LR];
		memcpy(kept, c->gprs + 4, sizeof kept);
		c->gprs[0] = r0; c->gprs[ARM_LR] = FREE_ROM | 1;
		go(c, k ? fn : a_of(fn));
		if (!ok || !step_to(k, FREE_ROM)) { printf("stuck in %08x: %c\n", fn, "ab"[k]); return; }
		memcpy(c->gprs + 4, kept, sizeof kept); go(c, lr);
	}
}
static void warp(int group, int map) {
	const unsigned char w[32] = { group, map, 0, 5, [17] = 1, [20] = (FREE_ROM + 0x40) & 255, (FREE_ROM + 0x40) >> 8 & 255, FREE_ROM >> 16 & 255, FREE_ROM >> 24 };
	for (int k = 0; k < 2; ++k) for (int i = 0; i < 32; ++i) { put(k, FREE_ROM + 0x40 + i, w[i], 1); put(k, (k ? WARP : a_of(WARP)) + i, w[i], 1); }
	call_game(ENTER_MAP, 0);
}
static void fight(const unsigned *id, int n) {
	static const unsigned char panel[4] = { 0x25, 0x16, 0x34, 0x14 };
	const uint32_t list = FREE_ROM + 0xA0;
	unsigned char e[32] = { 0x00, 0x22, 0x00, 0x00 }, r[16] = { 0x00, 0x36, 0x15, 0x00, 0xFF, 0x00, 0x38, 0x00, 0xE2, 0x49, 0x00, 0x00, list & 255, list >> 8 & 255, list >> 16 & 255, list >> 24 };
	int p = 4;
	for (int i = 0; i < n; ++i) { e[p++] = 0x11; e[p++] = panel[i]; e[p++] = id[i] & 255; e[p++] = id[i] >> 8; }
	e[p] = 0xF0;
	for (int k = 0; k < 2; ++k) for (int i = 0; i < 32; ++i) { put(k, list + i, e[i], 1); if (i < 16) put(k, FREE_ROM + 0x80 + i, r[i], 1); }
	call_game(START_FIGHT, FREE_ROM + 0x80);
}

static void states(int take) {
	static void *kept[2];
	for (int k = 0; k < 2; ++k) {
		if (!kept[k]) kept[k] = malloc(core[k]->stateSize(core[k]));
		if (take) core[k]->saveState(core[k], kept[k]); else core[k]->loadState(core[k], kept[k]);
	}
	if (!take) { keys = 0; apart = 0; memset(&seen, 0, sizeof seen); }
}

/* ---- the script ---- */

static const char *arg(void) { const char *s = strtok(NULL, " \r\n"); return s ? s : ""; }
static long number(void) { return strtol(arg(), NULL, 10); }
static uint32_t hex(void) { return strtoul(arg(), NULL, 16); }
static unsigned key(const char *s) {
	static const char *const names[] = { "A", "B", "SELECT", "START", "RIGHT", "LEFT", "UP", "DOWN", "R", "L" };
	for (unsigned i = 0; i < 10; ++i) if (!strcmp(s, names[i])) return 1u << i;
	return 0;
}
static unsigned key_list(void) { unsigned k = 0; for (const char *s; *(s = arg());) k |= key(s); return k; }
static void poke(const char *cmd) {
	int bytes = atoi(cmd + 3) / 8, clear = *cmd == 'c'; uint32_t at = hex(), v = hex();
	for (int k = 0; k < 2; ++k) { uint32_t x = k ? at : a_of(at); put(k, x, clear ? odd(k, x) & ~v : v, bytes); }
}
static void command(const char *cmd) {
	if (!strcmp(cmd, "run")) run(number());
	else if (!strcmp(cmd, "keys")) keys = key_list();
	else if (!strcmp(cmd, "tap")) { keys = key(arg()); long n = number(); run(n ? n : 2); keys = 0; run(8); }
	else if (!strcmp(cmd, "mash")) { unsigned b = key(arg()); long n = number(); for (long i = 0; i < n; ++i) { keys = i % 8 < 3 ? b : 0; frame(); } keys = 0; }
	else if (!strcmp(cmd, "rnd")) { long s = number(), n = number(); random_presses((unsigned long) s, n, key_list()); }
	else if (!strncmp(cmd, "set", 3) || !strncmp(cmd, "clr", 3)) poke(cmd);
	else if (!strcmp(cmd, "warp")) { int g = (int) hex(); warp(g, (int) hex()); }
	else if (!strcmp(cmd, "fight")) { unsigned id[4]; int n = 0; const char *s; while (n < 4 && *(s = arg())) id[n++] = strtoul(s, NULL, 16); fight(id, n); }
	else if (!strcmp(cmd, "skip") && nskips < 32) { skips[nskips][0] = hex(); skips[nskips][1] = hex(); skips[nskips++][2] = !strcmp(arg(), "beside"); }
	else if (!strcmp(cmd, "moved")) { const char *s; while (nmoves < 32 && *(s = arg())) moves[nmoves++] = strtoul(s, NULL, 16); }
	else if (!strcmp(cmd, "god")) hp_held = (int) number();
	else if (!strcmp(cmd, "keep")) states(1);
	else if (!strcmp(cmd, "back")) states(0);
	else if (!strcmp(cmd, "shot")) ppm(arg());
	else if (!strcmp(cmd, "ram")) printf("ram differs in %d words\n", memory((int) number()));
	else if (!strcmp(cmd, "mark")) mark(arg());
	else { printf("no command: %s\n", cmd); exit(2); }
}

static void quiet(struct mLogger *l, int c, enum mLogLevel v, const char *f, va_list a) { (void) l; (void) c; (void) v; (void) f; (void) a; }
static int load(int k, const char *rom) {
	core[k] = mCoreFind(rom);
	if (!core[k] || !core[k]->init(core[k])) return 0;
	mCoreInitConfig(core[k], NULL);
	core[k]->desiredVideoDimensions(core[k], &width, &height);
	shown[k] = calloc(width * height, sizeof *shown[k]);
	core[k]->setVideoBuffer(core[k], shown[k], width);
	if (!mCoreLoadFile(core[k], rom)) return 0;
	core[k]->loadSave(core[k], VFileMemChunk(NULL, 0));    /* (an empty one in memory: nothing is written beside the ROM) */
	core[k]->reset(core[k]);
	return 1;
}
static int load_map(const char *path) {
	if (!strcmp(path, "-")) return 1;
	to_b = malloc(ROM_HALVES * 4); to_a = malloc(ROM_HALVES * 4); memset(to_a, 0xFF, ROM_HALVES * 4);
	FILE *f = fopen(path, "rb");
	if (!f || fread(to_b, 4, ROM_HALVES, f) != ROM_HALVES) return 0;
	fclose(f);
	for (uint32_t i = 0; i < ROM_HALVES; ++i) if (to_b[i] != NONE && to_a[to_b[i] >> 1] == NONE) to_a[to_b[i] >> 1] = i * 2;
	return 1;
}

int main(int argc, char **argv) {
	static struct mLogger logger = { .log = quiet };
	if (argc != 5) return 2;
	mLogSetDefaultLogger(&logger);
	out = argv[4];
	if (!load(0, argv[1]) || !load(1, argv[2]) || !load_map(argv[3])) { fprintf(stderr, "lockstep: cannot read %s, %s or %s\n", argv[1], argv[2], argv[3]); return 2; }
	for (char line[4096]; fgets(line, sizeof line, stdin);) { const char *cmd = strtok(line, " \t\r\n"); if (cmd && *cmd != '#') command(cmd); }
	printf("done: %ld frames, lag frames given a %ld b %ld\n", frames, lag[0], lag[1]);
	return 0;
}

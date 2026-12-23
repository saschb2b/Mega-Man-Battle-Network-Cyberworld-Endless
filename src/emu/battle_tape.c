#include "battle_tape.h"

#if CW_BATTLE_CLIPS
#include <stdlib.h>
#include <string.h>

#include <mgba/core/core.h>
#include <mgba/internal/arm/arm.h>
#include <mgba/internal/gba/gba.h>
#include <mgba/internal/gba/io.h>

#include "emu.h"

/* One ordered stream. A word's top four bits name the operation, the
 * low 28 hold a GBA address, keys or register index. The effects of a
 * hook end in the instruction mGBA actually ran in place of its BKPT. */
enum { TAPE_KEYS, TAPE_BYTE, TAPE_HALF, TAPE_WORD, TAPE_BYTES, TAPE_HALT, TAPE_REG, TAPE_EXEC, TAPE_END };
#define TAPE_ARG 0x0FFFFFFFu
/* The race's extra word can only count up to the number of frames
 * that fit in the tape, leaving the high bit for a counted hit. */
#define TAPE_HIT 0x80000000u
#define TAPE_PAGE 4096u
#define TAPE_PAGES (EMU_ROM_SIZE / TAPE_PAGE)
/* Allocation guard. A player may leave the game at chip select all day. */
#define TAPE_MAX_BYTES (16u * 1024u * 1024u)

bool tape_live;
static struct {
	struct mCore *source, *other;
	uint8_t *old[TAPE_PAGES];
	uint32_t *log;
	size_t n, room, read, clock_at;
	unsigned frames, played;
	bool failed, mismatch, race;
	uint32_t check;
	void (*met)(uint32_t pc, uint32_t r0);
} T;

void tape_drop(void) {
	tape_live = false;
	for (unsigned i = 0; i < TAPE_PAGES; ++i) free(T.old[i]);
	free(T.log);
	memset(&T, 0, sizeof T);
}

void tape_begin(struct mCore *core, bool race) {
	tape_drop();
	T.source = core;
	T.race = race;
	tape_live = true;
}

static uint32_t *reserve(size_t n) {
	if (T.failed) return NULL;
	if (n > TAPE_MAX_BYTES / sizeof *T.log - T.n) { T.failed = true; return NULL; }
	if (T.n + n > T.room) {
		size_t room = T.room ? T.room : 4096;
		while (room < T.n + n) room *= 2;
		uint32_t *p = realloc(T.log, room * sizeof *p);
		if (!p) { T.failed = true; return NULL; }
		T.room = room;
		T.log = p;
	}
	T.n += n;
	return T.log + T.n - n;
}

static void pair(unsigned kind, uint32_t arg, uint32_t data) {
	uint32_t *p = reserve(2);
	if (p) { p[0] = kind << 28 | arg; p[1] = data; }
}

/* No second cartridge during play. Remember just the pages changed since
 * the snapshot, even during GAME OVER on the way to the summary. */
static void preserve(uint32_t addr, size_t n) {
	if (!T.source || T.failed || !n || addr < 0x08000000u || addr >= 0x08000000u + EMU_ROM_SIZE) return;
	const struct GBA *g = T.source->board;
	unsigned off = addr - 0x08000000u;
	for (unsigned page = off / TAPE_PAGE; page < TAPE_PAGES && page * TAPE_PAGE < off + n; ++page) {
		if (T.old[page]) continue;
		T.old[page] = malloc(TAPE_PAGE);
		if (!T.old[page]) { T.failed = true; return; }
		memcpy(T.old[page], (const uint8_t *)g->memory.rom + page * TAPE_PAGE, TAPE_PAGE);
	}
}

void tape_keys(uint32_t keys) {
	if (!tape_live) return;
	uint32_t *p = reserve(T.race ? 2 : 1);
	if (!p) return;
	*p = keys & TAPE_ARG;
	++T.frames;
	if (T.race) {
		T.clock_at = T.n - 1;
		p[1] = 0;
	}
}

/* Reserve beside the keys, fill after the director sees this frame.
 * Hooks in between may have grown and moved the log. */
void tape_clock(uint32_t elapsed, bool hit) {
	if (!T.failed && T.clock_at) T.log[T.clock_at] = elapsed | (hit ? TAPE_HIT : 0);
}

void tape_write(uint32_t a, uint32_t v, unsigned width) {
	preserve(a, width);
	if (tape_live) pair(width == 1 ? TAPE_BYTE : width == 2 ? TAPE_HALF : TAPE_WORD, a & TAPE_ARG, v);
}

void tape_bytes(uint32_t a, const void *data, size_t n) {
	preserve(a, n);
	if (!tape_live || !n) return;
	if (n > TAPE_MAX_BYTES) { T.failed = true; return; }
	uint32_t *p = reserve(2 + (n + 3) / 4);
	if (!p) return;
	p[0] = (uint32_t)TAPE_BYTES << 28 | (a & TAPE_ARG);
	p[1] = (uint32_t)n;
	memcpy(p + 2, data, n);
}

void tape_halt(void) {
	uint32_t *p = reserve(1);
	if (p) *p = (uint32_t)TAPE_HALT << 28;
}

void tape_answer(const struct ARMCore *cpu, uint32_t pc, uint32_t op, const uint32_t regs[13], uint32_t lr) {
	for (unsigned i = 0; i < 13; ++i)
		if (regs[i] != (uint32_t)cpu->gprs[i]) pair(TAPE_REG, i, regs[i]);
	if (lr != (uint32_t)cpu->gprs[ARM_LR]) pair(TAPE_REG, ARM_LR, lr);
	pair(TAPE_EXEC, pc, op);
}

/* Check the final picture's source data as well as each hook's address.
 * No reading back or encoding video during play. */
static uint32_t picture_check(const struct mCore *c) {
	const struct GBA *g = c->board;
	const uint16_t *v = g->video.vram;
	uint32_t h = 0;
	for (unsigned i = 0; i < 0x18000 / 2; ++i) h = h * 31 + v[i];
	return h;
}

unsigned tape_finish(void) {
	tape_live = false;
	uint32_t *p = reserve(1);
	if (p) *p = (uint32_t)TAPE_END << 28;
	T.check = picture_check(T.source);
	return T.failed ? 0 : T.frames;
}

static void write_back(struct mCore *c, unsigned kind, uint32_t a) {
	uint32_t v = T.log[T.read++];
	if (kind == TAPE_BYTE && a >> 24 == 4) GBAIOWrite8(c->board, a & 0xFFFFFFu, (uint8_t)v);
	else if (kind == TAPE_WORD && a >> 24 == 4) GBAIOWrite32(c->board, a & 0xFFFFFCu, v);
	else if (kind == TAPE_BYTE) c->rawWrite8(c, a, -1, (uint8_t)v);
	else if (kind == TAPE_HALF) c->rawWrite16(c, a, -1, (uint16_t)v);
	else if (kind == TAPE_WORD) c->rawWrite32(c, a, -1, v);
	else {
		const uint8_t *bytes = (const uint8_t *)(T.log + T.read);
		for (uint32_t i = 0; i < v; ++i) c->rawWrite8(c, a + i, -1, bytes[i]);
		T.read += (v + 3) / 4;
	}
}

/* Writes outside a frame precede TAPE_KEYS. Inside a frame they precede TAPE_EXEC. */
static uint32_t take(unsigned until) {
	struct mCore *c = T.other;
	struct ARMCore *cpu = c->cpu;
	while (!T.mismatch && T.read < T.n) {
		uint32_t w = T.log[T.read++], a = w & TAPE_ARG, kind = w >> 28;
		if (kind == until) return a;
		if (kind == TAPE_KEYS || kind == TAPE_EXEC || kind == TAPE_END) break;
		if (kind == TAPE_HALT) GBAHalt(c->board);
		else if (kind == TAPE_REG) cpu->gprs[a] = (int32_t)T.log[T.read++];
		else write_back(c, kind, a);
	}
	T.mismatch = true;
	return 0;
}

static void instruction(struct ARMCore *cpu, unsigned ahead) {
	uint32_t pc = take(TAPE_EXEC);
	if (T.mismatch || (uint32_t)cpu->gprs[ARM_PC] != pc + ahead) { T.mismatch = true; return; }
	if (T.met) T.met(pc, (uint32_t)cpu->gprs[0]);
	ARMRunFake(cpu, T.log[T.read++]);
}

static void thumb(struct ARMCore *cpu, int imm) { instruction(cpu, 4); }
static void arm(struct ARMCore *cpu, int imm) { instruction(cpu, 8); }

void tape_watch(void (*met)(uint32_t pc, uint32_t r0)) { T.met = met; }

bool tape_rewind(struct mCore *other) {
	if (tape_live || T.failed || !T.source || !other || other == T.source) return false;
	const struct GBA *from = T.source->board;
	struct GBA *to = other->board;
	if (from->memory.romSize < EMU_ROM_SIZE || to->memory.romSize < EMU_ROM_SIZE) return false;
	for (unsigned i = 0; i < TAPE_PAGES; ++i) {
		const uint8_t *p = T.old[i] ? T.old[i] : (const uint8_t *)from->memory.rom + i * TAPE_PAGE;
		memcpy((uint8_t *)to->memory.rom + i * TAPE_PAGE, p, TAPE_PAGE);
	}
	struct ARMCore *cpu = other->cpu;
	cpu->irqh.bkpt16 = thumb;
	cpu->irqh.bkpt32 = arm;
	T.other = other;
	T.read = T.played = 0;
	T.mismatch = false;
	return true;
}

bool tape_step(uint32_t *elapsed, bool *hit) {
	struct mCore *c = T.other;
	uint32_t keys = take(TAPE_KEYS);
	if (T.mismatch) return false;
	if (T.race) {
		uint32_t clock = T.log[T.read++];
		*elapsed = clock & ~TAPE_HIT;
		*hit = (clock & TAPE_HIT) != 0;
	}
	c->setKeys(c, keys);
	c->runFrame(c);
	if (++T.played == T.frames) {
		/* The director may have written once more after the last frame. */
		take(TAPE_END);
		if (picture_check(c) != T.check) return false;
	}
	return !T.mismatch;
}
#endif

/* A battle's GBA keys and everything the host did to the core after the
 * opening snapshot. Only in memory. A spare core plays the answers back
 * without calling any of the live game's hooks or the director. */
#ifndef CW_BATTLE_TAPE_H
#define CW_BATTLE_TAPE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if !defined(CW_GPSP) && !defined(__3DS__) && !defined(__EMSCRIPTEN__)
#define CW_BATTLE_CLIPS 1

struct mCore;
struct ARMCore;

/* emu.c, between frames only. */
struct mCore *tape_source(void);
void tape_begin(struct mCore *core, bool race);
/* The race clock seen after the frame, zero while hidden. */
void tape_clock(uint32_t elapsed, bool hit);
unsigned tape_finish(void);
void tape_drop(void);
/* Restore the cartridge before loading the opening snapshot on a
 * private core. Run a frame for each input. A mismatch fails the export. */
bool tape_rewind(struct mCore *other);
/* `met` is told the hooks that core comes past, each with its r0 (NULL
 * none), until the tape is dropped */
void tape_watch(void (*met)(uint32_t pc, uint32_t r0));
bool tape_step(uint32_t *elapsed, bool *hit);

/* Called only on the source core, in order, even on a threaded build. */
extern bool tape_live;
void tape_keys(uint32_t keys);
void tape_write(uint32_t addr, uint32_t value, unsigned width);
void tape_bytes(uint32_t addr, const void *data, size_t size);
void tape_halt(void);
void tape_answer(const struct ARMCore *cpu, uint32_t pc, uint32_t op, const uint32_t regs[13], uint32_t lr);
#else
#define CW_BATTLE_CLIPS 0
#define tape_live false
#define tape_write(a, v, n) ((void)0)
#define tape_bytes(a, p, n) ((void)0)
#define tape_halt() ((void)0)
#define tape_answer(cpu, pc, op, regs, lr) ((void)0)
#define tape_keys(k) ((void)0)
#endif
#endif

/* Hooks: a BKPT written over one instruction of the game's code calls the
 * engine's C right there, mid-frame, with the CPU's registers (docs/
 * docs/engine/emulation/hooks.md; issue #27). The game's code stays the player's ROM's;
 * only the core's copy is patched.
 *
 * Two kinds, and neither touches the director's state, since a hook runs on
 * the core's own thread where it has one (the New 3DS, CYBERWORLD_EMU_THREAD):
 * - an event hook queues the registers it met, and the director takes the
 *   queue up after the frame (emu_hook_events);
 * - an answer hook returns, or changes, what the director prepared before the
 *   frame.
 * A hook reads and writes the game's memory with hook_read and hook_write:
 * emu_read and emu_write wait for the frame the hook runs in.
 *
 * Each core has a table of its own, found by the CPU that meets the BKPT:
 * BN6's (hook_attach, which the calls that name no core take) and, for the
 * differential alone (src/dev/xdiff.c), the guest's (hook_core). A hook
 * reads and writes the core it runs on. Two cores' hooks run one core's
 * frame at a time: the guest's hooks are a dev tool's, whose frames run on
 * the thread BN6's do. */
#ifndef CW_HOOK_H
#define CW_HOOK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct mCore;
typedef struct HookCore HookCore;   /* a core's hooks: its table and its queue */

/* A core's hooks at most: the game's and every installer's on BN6's core
 * (measured: 197 in a run's guardian battle with a BN4 Soul, both other
 * ROMs read, 2026-11; 241 on a dark layer's board with ProtoSoul held and
 * both other ROMs read, 2026-12, once DarkMegaMan's and Nebula Grey's song's
 * hooks came in; 192 and then 240 were the room until then, and a hook
 * past it was refused: player_body's and the win song's, the Liberation's
 * bodies and a guardian's data lost) with room to come. A slot is 40 bytes
 * (24 on a 32-bit build); a BKPT met finds its hook through a bucket of its
 * address (16 bits a bucket, hook.c), the table read through only where two
 * hooks share one. A hook the full table refuses is told on stderr. */
#define HOOK_MAX 320

/* What a hook reads, and may change: r0-r12 and lr go back into the CPU
 * (BN6's routines keep their object in r5); sp is read only; pc is the
 * hooked instruction's address. */
typedef struct {
	uint32_t r[13];
	uint32_t sp, lr, pc;
} HookRegs;

typedef enum {
	HOOK_CONTINUE,   /* the hooked instruction runs, with the registers as the hook left them */
	HOOK_RETURN,     /* bx lr, r0 and r1 the result: only at a routine's first instruction, before it pushes */
	HOOK_JUMP,       /* bx r12: on to r[12] (its bit 0 set for Thumb code) */
} HookAct;

typedef HookAct (*EmuHook)(HookRegs *regs, void *user);

/* What an event hook queued, or an answer hook posted (hook_post). */
typedef struct {
	uint32_t addr;   /* the hooked instruction */
	int kind;        /* the caller's tag (emu_hook_event) */
	uint32_t r[8], lr;   /* r0-r7 and lr as it met them */
} HookEvent;

/* Our BKPT handler, before the board's: once, as the core is made. Its
 * table is the one the calls below that name no core take. */
void hook_attach(struct mCore *core);
/* Another core's own table, our handler put before its board's at the
 * first call (NULL where every entry is taken): the guest's, for the
 * differential's hooks on BN5's code. */
HookCore *hook_core(struct mCore *core);
/* The core's table gone and its board's handler back, before the core is
 * let go (a test's cores). */
void hook_detach(struct mCore *core);

/* The table, for a core that is not running (emu.c's emu_hook and the
 * others wait for the frame first): a Thumb instruction at `addr` (its
 * address, bit 0 ignored), or an ARM one (hook_add_arm). False where none
 * fits: another hook there, or the table full. */
bool hook_add(uint32_t addr, EmuHook fn, void *user);
bool hook_add_arm(uint32_t addr, EmuHook fn, void *user);
bool hook_add_event(uint32_t addr, int kind);
/* A copy of `core`'s ROM (`size` bytes from 0x08000000) with its hooks'
 * originals in place of their BKPTs: what the game's code is under them
 * (the shared dive's party core, src/online/party_core.c, takes the run's
 * ROM copy so) */
void hook_originals(struct mCore *core, uint8_t *rom, size_t size);
/* hook_add on a core of its own (hook_core's) */
bool hook_on(HookCore *core, uint32_t addr, EmuHook fn, void *user);
void hook_remove(uint32_t addr);
/* Hooks in RAM written again, over what a state or a reset put there. */
void hook_reapply(void);
/* The queued events, oldest first; how many. */
int hook_drain(HookEvent *out, int max);
/* From an answer hook: an event of this kind with the registers it has,
 * where only some calls are worth one (a routine every object runs). */
void hook_post(const HookRegs *r, int kind);
/* Cores attached at once: BN6's, and the differential's guest or the
 * Arena's pair (src/online/arena_pair.c) or a test's, and a partner's own
 * Custom screen's GBA for UNITE (two where --dev arena2v2 stands in for
 * both partners: src/online/arena_team_screen.c) */
#define HOOK_CORES 5
/* From a hook: its core's entry, 0 to HOOK_CORES - 1, for what a hook
 * keeps between two of its calls (a way back through a stub): one a core,
 * since two cores' hooks run in turn there, a run loop at a time (the
 * Arena's pair) */
int hook_slot(void);
/* ... and a core's own, between frames (-1: none attached) */
int hook_slot_of(struct mCore *core);
/* `fn` run between frames as a hook of `core` runs: hook_read8 and the rest,
 * hook_slot and what hooks keep, its; false where the core has no hooks */
bool hook_run_on(struct mCore *core, void (*fn)(void *user), void *user);
/* What hooks keep between two of their calls, one a core: an array of
 * HOOK_CORES entries of `each` bytes indexed by hook_slot, named once as
 * its hooks are installed (the same array again is no second), so that a
 * rollback puts a core's back with its state (docs/online/arena/rollback/overview.md,
 * Rollback); false where the table of them is full */
bool hook_keep_slots(void *array, size_t each);
/* the bytes a core's entries take in all, and them copied out or back */
size_t hook_kept_size(void);
void hook_kept_save(int slot, void *out);
void hook_kept_load(int slot, const void *in);
/* From an answer hook: the CPU halted until the next interrupt it takes,
 * once the hooked instruction has run (a wait the game would spin through:
 * only where an interrupt will end it). */
void hook_halt(void);

/* The game's memory, from a hook. */
uint8_t hook_read8(uint32_t addr);
uint16_t hook_read16(uint32_t addr);
uint32_t hook_read32(uint32_t addr);
void hook_write8(uint32_t addr, uint8_t v);
void hook_write16(uint32_t addr, uint16_t v);
void hook_write32(uint32_t addr, uint32_t v);

/* Hits so far (CYBERWORLD_EMU_DEBUG's 30-frame line), events lost to a
 * full queue, and BKPTs of ours met where no hook is: every core's. */
extern uint32_t hook_hits, hook_dropped, hook_strays;

#endif

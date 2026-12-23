/* start_3ds.h. The 3DS's own start, before the game's: libctru's memory
 * split replaced, mGBA's unused ROM buffer given back, the third core
 * probed, the SD card's folders, the output to 3dslink or log.txt, the
 * three ROMs and the heap's use. */
#include "start_3ds.h"

#ifdef __3DS__
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* (libctru's parts, not <3ds.h>: its Friends service has a Profile too) */
#include <3ds/types.h>
#include <3ds/os.h>
#include <3ds/services/soc.h>
#include <3ds/3dslink.h>
#include <3ds/env.h>
#include <3ds/svc.h>
#include <3ds/result.h>
#include <3ds/allocator/mappable.h>
#include <3ds/services/apt.h>
#include <3ds/services/ptmsysm.h>
#include <3ds/thread.h>
#include <malloc.h>

#include "emu.h"
#include "game.h"
#include "rom.h"
#include "bn5_ds.h"
#include "start_console.h"

/* (the main thread's stack: libctru's 32 KB is tight for the game's
 * deepest calls, a layer's making; the browser build's is 1 MB too) */
u32 __stacksize__ = 1u << 20;

/* (whether the New 3DS's third core takes a thread of the game's: emu.c
 * runs the GBA core there) */
static void core2_probe(void *arg) { *(volatile bool *)arg = true; }

/* The app's memory, split before main in place of libctru's split (and
 * mGBA's fixed sizes): the heap takes all its area holds, 96 MB, the
 * linear heap (the screens' and the sound's buffers) what is left, at
 * least 8 MB. The Homebrew Launcher gives a New 3DS app 124 MB, a 3DS 64:
 * a heap of all but the linear heap's share passed the area on the one,
 * a fixed 36 MB was too small for the game's ROM copies on both. */
void __system_allocateHeaps(void);   /* (libctru's, replaced) */
void __system_allocateHeaps(void) {
	extern char *fake_heap_start, *fake_heap_end;
	extern u32 __ctru_heap, __ctru_linear_heap;
	/* (the sizes env.h reads in its own accessors, written here) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
	extern u32 __ctru_heap_size, __ctru_linear_heap_size;
#pragma GCC diagnostic pop
	Handle limit = 0;
	s64 most = 0, used = 0;
	ResourceLimitType commit = RESLIMIT_COMMIT;
	if (R_FAILED(svcGetResourceLimit(&limit, CUR_PROCESS_HANDLE))) svcBreak(USERBREAK_PANIC);
	svcGetResourceLimitLimitValues(&most, limit, &commit, 1);
	svcGetResourceLimitCurrentValues(&used, limit, &commit, 1);
	svcCloseHandle(limit);
	u32 left = (u32)(most - used) & ~0xFFFu, linear = 8u << 20;
	if (left <= linear) svcBreak(USERBREAK_PANIC);
	u32 heap = left - linear;
	if (heap > OS_HEAP_AREA_END - OS_HEAP_AREA_BEGIN) heap = OS_HEAP_AREA_END - OS_HEAP_AREA_BEGIN;
	__ctru_heap_size = heap;
	__ctru_linear_heap_size = left - heap;
	if (R_FAILED(svcControlMemory(&__ctru_heap, OS_HEAP_AREA_BEGIN, 0, heap, MEMOP_ALLOC, MEMPERM_READ | MEMPERM_WRITE))
	    || R_FAILED(svcControlMemory(&__ctru_linear_heap, 0, 0, __ctru_linear_heap_size, MEMOP_ALLOC_LINEAR, MEMPERM_READ | MEMPERM_WRITE)))
		svcBreak(USERBREAK_PANIC);
	mappableInit(OS_MAP_AREA_BEGIN, OS_MAP_AREA_END);
	fake_heap_start = (char *)__ctru_heap;
	fake_heap_end = fake_heap_start + heap;
}

static char rom_3ds[600];   /* the 3DS's own rom folder */

/* mGBA's 3DS setup (its ctru-heap.c, linked in with the core) takes a ROM
 * buffer from the heap before main, 16 MB (docker/mgba.sh), for its own
 * loaders (mCorePreloadVF, mCoreLoadFile), which the game never calls:
 * emu.c hands the core its padded copy as a file in memory, which the core
 * maps as it is (GBALoadROM maps a 16 MB ROM, and patches it in place).
 * Given back, the heap holds the extra ROMs' files (BN5's, BN4's) with room to spare
 * (docs/engine/emulation/3ds-memory.md). */
extern uint32_t *romBuffer;
extern size_t romBufferSize;

static void buffer_give_back(void) {
	size_t had = romBuffer ? romBufferSize : 0;
	free(romBuffer);
	romBuffer = NULL;
	romBufferSize = 0;
	printf("3ds: mGBA's ROM buffer given back to the heap, %lu KB (the core runs the game's own copy)\n", (unsigned long)(had / 1024));
}

/* (the heap's use, mallinfo's: with trimming off, the space taken from the
 * heap's area never shrinks, so it is the high-water mark) */
void start_3ds_heap(char *out, size_t n) {
	struct mallinfo m = mallinfo();
	snprintf(out, n, "heap %lu KB in use, %lu KB at most of %lu KB", (unsigned long)(m.uordblks / 1024),
		(unsigned long)(m.arena / 1024), (unsigned long)(envGetHeapSize() / 1024));
}

/* (whether ptm:sysm, which sets the clock, answers is asked first for the
 * log) */
void console_start(bool data_dir_given) {
	/* (the heap's high-water mark kept: start_3ds_heap) */
	mallopt(M_TRIM_THRESHOLD, INT_MAX);
	Result sysm = ptmSysmInit();
	if (R_SUCCEEDED(sysm)) ptmSysmExit();
	osSetSpeedupEnable(true);
	volatile bool third = false;
	union { volatile bool *c; void *v; } arg = { &third };   /* (the thread writes it through a volatile) */
	Thread probe = threadCreate(core2_probe, arg.v, 0x1000, 0x30, 2, false);
	if (probe) { threadJoin(probe, U64_MAX); threadFree(probe); }
	bool n3ds = false;
	APT_CheckNew3DS(&n3ds);
	char mem[300];
	snprintf(mem, sizeof mem, "3ds: %s, %s, heap %lu KB, linear heap %lu KB; the speedup %s; the third core %s",
		n3ds ? "New 3DS" : "3DS", envIsHomebrew() ? "homebrew" : "title",
		(unsigned long)(envGetHeapSize() / 1024), (unsigned long)(envGetLinearHeapSize() / 1024),
		R_SUCCEEDED(sysm) ? "on" : "refused", third ? "free for the game" : probe ? "ran nothing" : "refused");
	if (__3dslink_host.s_addr) {
		u32 *soc = memalign(0x1000, 0x100000);
		/* (a line at a time, as log.txt: what a run that stops said reaches 3dslink) */
		if (soc && socInit(soc, 0x100000) == 0 && link3dsStdio() >= 0) setvbuf(stdout, NULL, _IOLBF, 0);
	}
	if (!data_dir_given) snprintf(g_data_dir, sizeof g_data_dir, "sdmc:/3ds/cyberworld-endless");
	snprintf(rom_3ds, sizeof rom_3ds, "%s/rom", g_data_dir);
	mkdir("sdmc:/3ds", 0777);
	mkdir(g_data_dir, 0777);
	mkdir(rom_3ds, 0777);
	/* (started from the Homebrew Launcher: the output into log.txt beside
	 * the saves, as the handhelds' launcher keeps it) */
	if (!__3dslink_host.s_addr) {
		char log[600];
		snprintf(log, sizeof log, "%s/log.txt", g_data_dir);
		console_log(log);
	}
	printf("%s\n", mem);
	buffer_give_back();
}

/* The extra ROMs (BN5's, then BN4's) read
 * beside BN6's, each of them: 8 MB a file in a 96 MB heap. Until 0.24.0 a
 * New 3DS read one, as with both a long run outgrew the heap; since the
 * learned maps shrank (14 November 2026) twelve long runs with both peak
 * at 72 MB, nothing refused (tools/heap3ds.py --cases all --cap 86;
 * docs/engine/emulation/3ds-memory.md, A third ROM). A third extra ROM is
 * modelled there before a 3DS reads it. */
_Static_assert(XROM_COUNT == 2, "a third extra ROM: model the 3DS's heap with it (tools/heap3ds.py --cases all --cap 86) before it is read here");

bool console_rom(const char *rom_dir, char *msg, size_t n) {
	const char *places[] = { rom_3ds, "sdmc:/3ds/cyberworld-endless/rom", "sdmc:/roms/gba", "sdmc:/roms/nds", "sdmc:/roms", "sdmc:/gba", "sdmc:/nds" };
	u64 t0 = osGetTime();
	bool found = rom_dir ? rom_find(rom_dir, msg, n) : rom_find_in(places, sizeof places / sizeof *places, msg, n);
	char heap[120];
	start_3ds_heap(heap, sizeof heap);
	printf("3ds: ROMs checked in %llu ms, %s\n", (unsigned long long)(osGetTime() - t0), heap);
	return found;
}
#endif

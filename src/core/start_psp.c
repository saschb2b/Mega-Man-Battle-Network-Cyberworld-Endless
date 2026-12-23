/* The PSP's own start (start_console.h), before the game's: the module's
 * name and its main thread, the heap, the CPU's clock, the memory stick's
 * folders, the output to log.txt, and the ROMs. */
#include "start_console.h"

#ifdef __PSP__
#include <limits.h>
#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <pspkernel.h>
#include <psppower.h>

#include <SDL.h>

#include "frame_log.h"
#include "game.h"
#include "rom.h"

/* SDL2main names the module and starts the main thread in user mode with
 * the VFPU, and its HOME button's exit. The memory is MEMSIZE=1's
 * (PARAM.SFO), 51 MB on a PSP-2000 or later, for the module, this stack and
 * the heap (docs/engine/emulation/small-handhelds.md). The stack held 28 KB
 * at the deepest, a layer's making; the reserve is what the heap leaves for
 * the other threads (the sound's 64 KB, the save writer's 32) and the
 * system's own. */
#define HEAP_RESERVE_KB 256
PSP_MAIN_THREAD_STACK_SIZE_KB(256);
PSP_HEAP_SIZE_KB(-1);   /* (all there is but the reserve) */
PSP_HEAP_THRESHOLD_SIZE_KB(HEAP_RESERVE_KB);

static unsigned heap_kb;   /* all the heap may take */

/* (the C library takes the heap's block before main and tells nobody its
 * size: asked for what is left of it and given back) */
static void heap_measure(void) {
	mallopt(M_TRIM_THRESHOLD, INT_MAX);   /* (the heap's high-water mark kept, as the 3DS's) */
	size_t left = 0;
	for (size_t step = 32u << 20; step >= 1024; step /= 2)
		while (sbrk((ptrdiff_t)step) != (void *)-1) left += step;
	sbrk(-(ptrdiff_t)left);
	heap_kb = (unsigned)((left + (size_t)mallinfo().arena) / 1024);
}

/* An allocation the heap had no room for goes to log.txt with its size
 * (the Makefile's --wrap: SDL's and the core's too), whatever its caller
 * then makes of it */
void *__real_malloc(size_t size);
void *__real_calloc(size_t count, size_t size);
void *__real_realloc(void *old, size_t size);
void *__wrap_malloc(size_t size);
void *__wrap_calloc(size_t count, size_t size);
void *__wrap_realloc(void *old, size_t size);

static void *had(void *got, size_t size) {
	if (!got && size) printf("psp: no room in the heap for %u bytes\n", (unsigned)size);
	return got;
}

void *__wrap_malloc(size_t size) { return had(__real_malloc(size), size); }
void *__wrap_calloc(size_t count, size_t size) { return had(__real_calloc(count, size), count * size); }
void *__wrap_realloc(void *old, size_t size) { return had(__real_realloc(old, size), size); }

/* What SDL refuses, each of its words once: a texture wider than the 512
 * pixels a PSP takes left every line of the engine's font undrawn, and
 * nothing told */
static void SDLCALL sdl_said(void *none, int category, SDL_LogPriority priority, const char *words) {
	static uint32_t heard[32];
	static int n;
	(void)none; (void)category; (void)priority;
	uint32_t h = 2166136261u;
	for (const char *p = words; *p; ++p) h = (h ^ (uint8_t)*p) * 16777619u;
	for (int i = 0; i < n; ++i) if (heard[i] == h) return;
	if (n == sizeof heard / sizeof *heard) return;
	heard[n++] = h;
	printf("psp: SDL: %s\n", words);
}

static char rom_psp[600];   /* the game's own rom folder */

void console_args(int *argc, char ***argv) {
	static char *words[48];
	struct stat is;
	FILE *f = stat("args.txt", &is) ? NULL : fopen("args.txt", "r");
	if (!f) return;
	/* (as long as it is: a session's --input is a few thousand letters, and
	 * its walk was cut off at 1,023 without a word) */
	char *text = malloc((size_t)is.st_size + 1);
	size_t n = text ? fread(text, 1, (size_t)is.st_size, f) : 0;
	fclose(f);
	if (!text) return;
	text[n] = 0;
	int k = 0;
	for (int i = 0; i < *argc && k < 47; ++i) words[k++] = (*argv)[i];
	for (char *w = strtok(text, " \t\r\n"); w && k < 47; w = strtok(NULL, " \t\r\n")) words[k++] = w;
	words[k] = NULL;
	*argc = k;
	*argv = words;
}

/* The heap in words for frame_log, as start_3ds_heap's, and how much of the
 * main thread's stack was never touched */
static void heap_words(char *out, size_t n) {
	struct mallinfo m = mallinfo();
	snprintf(out, n, "heap %u KB in use, %u KB at most of %u KB, %u KB of the stack never used", (unsigned)(m.uordblks / 1024),
		(unsigned)(m.arena / 1024), heap_kb, (unsigned)(sceKernelGetThreadStackFreeSize(0) / 1024));
}

void console_start(bool data_dir_given) {
	heap_measure();
	/* (the PSP's highest clock: its 333 MHz Allegrex runs the GBA's core
	 * and the engine on one core, docs/engine/emulation/psp-and-ds.md) */
	scePowerSetClockFrequency(333, 333, 166);
	frame_log_heap_from(heap_words);
	/* (the game's folder beside its EBOOT, where PSP homebrew keeps its
	 * files: ms0:/PSP/GAME/cyberworld-endless, or ef0: on a PSP Go's own
	 * memory) */
	if (!data_dir_given) {
		char cwd[400];
		if (getcwd(cwd, sizeof cwd)) snprintf(g_data_dir, sizeof g_data_dir, "%s", cwd);
		else snprintf(g_data_dir, sizeof g_data_dir, "ms0:/PSP/GAME/cyberworld-endless");
	}
	snprintf(rom_psp, sizeof rom_psp, "%s/rom", g_data_dir);
	mkdir(g_data_dir, 0777);
	mkdir(rom_psp, 0777);
	char log[600];
	snprintf(log, sizeof log, "%s/log.txt", g_data_dir);
	console_log(log);
	SDL_LogSetOutputFunction(sdl_said, NULL);
	SDL_LogSetPriority(SDL_LOG_CATEGORY_ERROR, SDL_LOG_PRIORITY_DEBUG);   /* (SDL_SetError's) */
	printf("psp: the CPU at %d MHz, a heap of %u KB and %u KB beside it\n", scePowerGetCpuClockFrequency(), heap_kb,
		(unsigned)(sceKernelTotalFreeMemSize() / 1024));
	/* (a PSP starts its games with no command line: env.txt beside the
	 * EBOOT, where there is one, sets the variables a test sets on a
	 * computer, NAME=value a line: CYBERWORLD_AUTOPILOT=1 the autopilot,
	 * psp/README.md) */
	char envs[600], line[256];
	snprintf(envs, sizeof envs, "%s/env.txt", g_data_dir);
	FILE *f = fopen(envs, "r");
	while (f && fgets(line, sizeof line, f)) {
		line[strcspn(line, "\r\n")] = 0;
		char *eq = strchr(line, '=');
		if (!eq || line[0] == '#') continue;
		*eq = 0;
		setenv(line, eq + 1, 1);
		printf("psp: %s=%s from env.txt\n", line, eq + 1);
	}
	if (f) fclose(f);
}

bool console_rom(const char *rom_dir, char *msg, size_t n) {
	if (rom_dir) return rom_find(rom_dir, msg, n);
	/* (the game's own rom folder, then where PSP players keep GBA ROMs for
	 * their emulators, BN5's DS one put beside them: a header check passes
	 * over the other games) */
	const char *places[] = { rom_psp, "ms0:/ROMS/GBA", "ms0:/ROMS", "ms0:/PSP/GAME/gpSP", "ef0:/ROMS/GBA" };
	return rom_find_in(places, sizeof places / sizeof *places, msg, n);
}
#endif

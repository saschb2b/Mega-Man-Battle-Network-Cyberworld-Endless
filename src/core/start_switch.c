/* The Switch's own start (start_console.h), before the game's: the
 * sockets, the SD card's folders, the output to nxlink or log.txt, the
 * memory the Homebrew Menu gave, and the ROMs. */
#include "start_console.h"

#ifdef __SWITCH__
#include <inttypes.h>
#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

/* (libnx's parts, not <switch.h>) */
#include <switch/types.h>
#include <switch/result.h>
#include <switch/arm/thread_context.h>
#include <switch/kernel/svc.h>
#include <switch/kernel/thread.h>
#include <netinet/in.h>
#include <switch/services/nifm.h>
#include <switch/services/ssl.h>
#include <switch/runtime/devices/socket.h>
#include <switch/runtime/nxlink.h>
#include <switch/services/applet.h>

#include "game.h"
#include "rom.h"

static char rom_switch[600];   /* the game's own rom folder */

/* A crash said in log.txt before the system's box ("the software was
 * closed"): its kind, where it was as an offset into the game's .nro
 * (addr2line on the build's .elf names the line: switch/README.md), the
 * address it touched, the thread's stack and whether that address lies
 * just below it (a stack run out), and the calls under it as far as the
 * frame pointers say; then handed on as libnx's own end does, so
 * Atmosphère's crash report is written as before (issue #925: a Switch
 * that closed as its link was tried again, nothing in its log) */
alignas(16) u8 __nx_exception_stack[0x4000];
u64 __nx_exception_stack_size = sizeof __nx_exception_stack;
extern char __start__[];   /* (the .nro's first byte: libnx's switch.ld) */
void __libnx_exception_handler(ThreadExceptionDump *ctx);

/* (straight to log.txt's end through its descriptor: stdio's locks may be
 * held by the thread that crashed) */
static void crash_say(const char *line, int n) {
	int fd = fileno(stderr);
	if (fd < 0 || n <= 0) return;
	lseek(fd, 0, SEEK_END);
	if (write(fd, line, (size_t)(n < 200 ? n : 199)) < 0) return;
}

void __libnx_exception_handler(ThreadExceptionDump *ctx) {
	char line[200];
	uint64_t base = (uint64_t)(uintptr_t)__start__;
	Thread *t = threadGetSelf();
	uint64_t low = t ? (uint64_t)(uintptr_t)t->stack_mirror : 0, high = t ? low + t->stack_sz : 0;
	uint64_t far = ctx->far.x;
	crash_say(line, snprintf(line, sizeof line, "crash: kind %#" PRIx32 " at .nro+%#" PRIx64 ", lr .nro+%#" PRIx64 ", touching %#" PRIx64 "\n",
	                         ctx->error_desc, ctx->pc.x - base, ctx->lr.x - base, far));
	bool overflow = t && far < low && far + 0x10000 >= low;
	crash_say(line, snprintf(line, sizeof line, "crash: the thread's stack %#" PRIx64 "-%#" PRIx64 ", sp %#" PRIx64 "%s\n", low, high,
	                         ctx->sp.x, overflow ? ": the address just below it, the stack run out" : ""));
	/* (the frame pointers' chain, each frame within the stack) */
	int n = snprintf(line, sizeof line, "crash: calls");
	uint64_t fp = ctx->fp.x;
	for (int i = 0; i < 8 && fp >= low && fp + 16 <= high && !(fp & 7) && n < (int)sizeof line - 26; ++i) {
		const uint64_t *frame = (const uint64_t *)(uintptr_t)fp;
		n += snprintf(line + n, sizeof line - (size_t)n, " .nro+%#" PRIx64, frame[1] - base);
		if (frame[0] <= fp) break;
		fp = frame[0];
	}
	line[n++] = '\n';
	crash_say(line, n);
	/* (unhandled, as libnx's own end says it: the system's box and report) */
	svcReturnFromException(0xF801);
}

void console_start(bool data_dir_given) {
	bool net = R_SUCCEEDED(socketInitializeDefault());
	bool linked = net && __nxlink_host.s_addr && nxlinkStdio() >= 0;
	if (!data_dir_given) snprintf(g_data_dir, sizeof g_data_dir, "sdmc:/switch/cyberworld-endless");
	snprintf(rom_switch, sizeof rom_switch, "%s/rom", g_data_dir);
	mkdir("sdmc:/switch", 0777);
	mkdir(g_data_dir, 0777);
	mkdir(rom_switch, 0777);
	/* (started from the Homebrew Menu: the output into log.txt beside the
	 * saves, as the 3DS's and the handhelds' launcher keep it) */
	if (!linked) {
		char log[600];
		snprintf(log, sizeof log, "%s/log.txt", g_data_dir);
		console_log(log);
	}
	/* (the Album's Homebrew Menu runs the game as an applet, with less
	 * memory than a title's, which a game held with R gives) */
	u64 total = 0, used = 0;
	svcGetInfo(&total, InfoType_TotalMemorySize, CUR_PROCESS_HANDLE, 0);
	svcGetInfo(&used, InfoType_UsedMemorySize, CUR_PROCESS_HANDLE, 0);
	AppletType type = appletGetAppletType();
	printf("switch: %s, %s, memory %lu MB, %lu MB in use; the sockets %s\n",
		type == AppletType_Application || type == AppletType_SystemApplication ? "a title's" : "an applet",
		appletGetOperationMode() == AppletOperationMode_Console ? "docked" : "handheld",
		(unsigned long)(total >> 20), (unsigned long)(used >> 20), net ? "up" : "refused");
}

bool console_rom(const char *rom_dir, char *msg, size_t n) {
	if (rom_dir) return rom_find(rom_dir, msg, n);
	/* (the game's own rom folder, then where Switch players keep GBA ROMs:
	 * a header check passes over the other games without reading them;
	 * the game's own folder's too where --data-dir gave another) */
	const char *places[] = { rom_switch, "sdmc:/switch/cyberworld-endless/rom", "sdmc:/roms/gba", "sdmc:/roms", "sdmc:/gba" };
	size_t count = sizeof places / sizeof *places;
	char first[512] = "", close[512] = "";
	bool rom_ok = false;
	for (size_t i = 0; !rom_ok && i < count; ++i) {
		rom_ok = rom_find(places[i], msg, n);
		if (!i) snprintf(first, sizeof first, "%s", msg);
		if (!rom_ok && rom_find_close && !close[0]) snprintf(close, sizeof close, "%s", msg);
	}
	/* (a near miss, the wrong version found, says more than where to put one) */
	if (!rom_ok) {
		snprintf(msg, n, "%s", close[0] ? close : first);
		return false;
	}
	/* (BN5's beside BN6's is read with it, rom.c; else in the other places) */
	for (size_t i = 0; !XR[XROM_BN5_COLONEL_US].data && i < count; ++i) xrom_find(places[i]);
	return true;
}
#endif

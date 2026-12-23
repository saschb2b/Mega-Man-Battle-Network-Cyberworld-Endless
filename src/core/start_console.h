/* A console's own start, before the game's (main.c): the New 3DS's
 * (start_3ds.c), the Switch's (start_switch.c), the PlayStation Vita's
 * (start_vita.c), the PSP's (start_psp.c) and the PS4's and PS5's
 * (start_ps4.c), each built where it runs; CW_CONSOLE says this build is
 * one. */
#ifndef CW_START_CONSOLE_H
#define CW_START_CONSOLE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#if defined(__3DS__) || defined(__SWITCH__) || defined(__vita__) || defined(__PSP__) || defined(CW_PS4) || defined(CW_PS5)
#define CW_CONSOLE 1
#endif

/* The console's start: its folder for the saves and the ROM (g_data_dir,
 * where --data-dir gave none), its network and clocks, and stdout to the
 * PC that sent the game over the network, else to log.txt beside the
 * saves */
void console_start(bool data_dir_given);
/* stdout and stderr into log.txt at `path`: emptied once, then both
 * appended, each line where it happened, stderr unbuffered so a crash
 * keeps its last line (stdout opened "w" kept an offset of its own, and
 * stderr's lines, the online ones among them, came out of their order;
 * issue #925) */
static inline void console_log(const char *path) {
	FILE *fresh = fopen(path, "w");
	if (fresh) fclose(fresh);
	if (freopen(path, "a", stdout)) setvbuf(stdout, NULL, _IOLBF, 0);
	if (freopen(path, "a", stderr)) setvbuf(stderr, NULL, _IONBF, 0);
}
/* The ROM: --rom-dir's, else the game's own rom folder, then where the
 * console's players keep GBA and DS ROMs; `msg` where there is none. BN5's
 * and BN4's beside it, or in those folders */
bool console_rom(const char *rom_dir, char *msg, size_t n);
#ifdef __PSP__
/* The command line a PSP's start has not: args.txt's words beside the
 * EBOOT after argv's, where there is one (psp/README.md) */
void console_args(int *argc, char ***argv);
#endif
#ifdef CW_PS5
/* The game's end, its exit code said: on the PS5, whose app may not end
 * itself (its process crashes on the way out), a wait for the system to
 * close it */
void console_park(int code);
#endif

#endif

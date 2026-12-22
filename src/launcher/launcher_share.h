/* The ROMs from another device (launcher_share.c; docs/engine/
 * rom-sharing.md): what the ROMs screen, a handheld's ROM CHECK and the
 * question over the game (launcher_ask.c) ask of the copy (rom_share.h). A
 * desktop with every ROM shares them, and its player is asked before each
 * copy; a device that lacks some is offered one as soon as such a desktop
 * is on its network. */
#ifndef CW_LAUNCHER_SHARE_H
#define CW_LAUNCHER_SHARE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "rom_share.h"

/* ---- a copy to this device ---- */

typedef enum { COPY_NONE, COPY_OFFERED, COPY_ASKING, COPY_COMING } CopyState;
typedef struct {
	CopyState state;
	char name[SHARE_NAME];   /* the device with the ROMs */
	int slot, part;          /* the cartridge coming (-1 none) and its percent */
	int percent;             /* the whole copy's */
} CopyView;
const CopyView *copy_view(void);
/* A copy asked for or coming */
bool copy_busy(void);

/* What a frame brought */
typedef enum {
	COPY_NOTHING,
	COPY_LANDED,   /* a ROM more in the ROM folder: read it */
	COPY_ENDED,    /* the copy over: `msg` says why where it is not whole, else "" */
} CopyNews;
/* Each frame of a screen that takes ROMs: the search, or the copy on */
CopyNews copy_tick(char *msg, size_t n);
/* The offer taken: the missing ROMs asked for, to be kept in `rom_dir` */
bool copy_start(const char *rom_dir);
void copy_cancel(void);
/* The line for the offer, the wait and the copy */
void copy_note(char *out, size_t n);

/* ---- this device's ROMs shared ---- */

/* Whether this build shares: the desktops, which keep a full set at hand */
bool share_here(void);
/* The player's setting (settings.ini's share_roms), on until turned off */
bool share_on(void);
void share_turn(bool on);
/* Each frame of the game: sharing kept up while it is on and every ROM is in */
void share_tick(void);
bool share_sending(void);
/* The line under the SHARE button, or the copy going out */
void share_note(char *out, size_t n);
/* A copy's end not said yet, once: its line, and whether it was whole */
bool share_news(char *out, size_t n, bool *whole);

/* `romcopy` and `romshare` in a headless run's state (game.h's launcher_describe) */
void share_describe(FILE *f);

#endif

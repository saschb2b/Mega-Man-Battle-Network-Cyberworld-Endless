/* The launcher's words (launcher_text.c): its labels, buttons and notes,
 * in the plain style of the game's menus (docs/voice/rules.md), apart from the
 * logic that says when. */
#ifndef CW_LAUNCHER_TEXT_H
#define CW_LAUNCHER_TEXT_H

#include <stdbool.h>
#include <stddef.h>

#include "rom.h"

enum { SLOTS = ROM_SLOTS };

/* What a note is about: its colour */
enum { NOTE_INFO, NOTE_GOOD, NOTE_BAD };

/* The files a look came across that all but fill a slot, a row for each
 * slot, and one for BN5's GBA version. That one is no fault: it is there for
 * its music, or from the days when it filled BN5's slot */
enum { NEAR_GBA = SLOTS, NEARS };

/* The words that stand alone */
typedef enum {
	W_TITLE, W_NEEDED, W_READY, W_CHECK, W_QUIT, W_RESTART, W_REPLACE,
	W_CHOOSE_FILES, W_FOLDER, W_FILES, W_LOOK_AGAIN, W_WAITING,
	W_PLAY, W_DONE, W_ADD, W_BACK, W_SCAN,
	W_NO_MATCH, W_NO_FILES, W_RESCAN, W_CANCELLED, W_FAILED,
	W_COPYING, W_COPY, W_CANCEL, W_SHARE, W_STOP_SHARING,
	W_UNPACK, W_NO_MEMBER, W_BAD_ZIP, W_UNREADABLE, W_NOT_ROM,
	W_GBA_ASK, W_GBA_HERE, W_GBA_ON, W_GBA_TOO, W_GBA_LOST, W_GBA_SILENT,   /* BN5's GBA version, for its music (bn5_gba.h) */
	W_COUNT
} LauncherWord;
const char *launcher_word(LauncherWord w);

/* A cartridge's names: on its open spot ("BN6"), under it ("Cybeast
 * Gregar (USA)", brief where three stand side by side, "Gregar (USA)",
 * and the least a narrow screen shows, "DS (USA)"), and on the read-only
 * check (its name's two lines, then its file's kind, ".nds") */
typedef enum { CAPTION_FULL, CAPTION_BRIEF, CAPTION_LEAST, CAPTIONS } CaptionSize;
const char *slot_short(int slot);
const char *slot_caption(int slot, CaptionSize size);
const char *slot_check_line(int slot, int line);

/* The cursor's note and the results of a whole selection. `gba`: BN5's GBA
 * version was found, and its open spot says what that one is for */
void note_slot_empty(int slot, unsigned kind, bool gba, char *out, size_t n);
void note_slot_ready(int slot, char *out, size_t n);
void note_play(bool from_title, char *out, size_t n);
void note_alt(unsigned kind, char *out, size_t n);
/* Where BN5's GBA version goes on a system without a chooser */
void note_gba_put(const char *folder, char *out, size_t n);
void note_added(unsigned added, unsigned already, unsigned in, char *out, size_t n);
void note_not_kept(unsigned lost, char *out, size_t n);
void note_refused(const char *file, const char *why, char *out, size_t n);
void note_problem(const char *why, int rejected, unsigned added, char *out, size_t n);
int refuse_slot(const char code[4]);
const char *refuse_why(const char code[4], int slot_of_code);

/* The saves' line: where they are kept. A phone's is two lines, the first
 * one standing alone where there is room for no more: its folder's name
 * (NULL or "": none chosen), whether automatic copies are enabled, and
 * `refused` where the last copy could not be written there */
void saves_line_desktop(const char *where, char *out, size_t n);
void saves_line_phone(const char *folder, bool automatic, bool refused, char *out, size_t n);

/* "Press Esc again to quit", as frame_loop.c says it where there is a ROM */
const char *quit_words(bool pad);

#endif

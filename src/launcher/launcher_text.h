/* The launcher's words (launcher_text.c): its labels, buttons and notes,
 * in the plain style of the game's menus (docs/voice/rules.md), apart from the
 * logic that says when. */
#ifndef CW_LAUNCHER_TEXT_H
#define CW_LAUNCHER_TEXT_H

#include <stdbool.h>
#include <stddef.h>

/* The cartridges: BN6's, then one an extra ROM (rom.h's XRomId, slot
 * 1 + the ROM's), each shown where its ROM is offered (rom.h's
 * xrom_offered); a set of them as bits, 1 << SLOT_* */
enum { SLOT_BN6, SLOT_BN5, SLOT_BN4, SLOTS };

/* The launcher's gate, independent of discovery order. */
enum { ROMS_REQUIRED = 1u << SLOT_BN6 };

/* What a note is about: its colour */
enum { NOTE_INFO, NOTE_GOOD, NOTE_BAD };

/* The words that stand alone */
typedef enum {
	W_TITLE, W_NEEDED, W_OPTIONAL, W_READY,
	W_CHOOSE_FILES, W_FOLDER, W_FILES, W_LOOK_AGAIN, W_WAITING,
	W_PLAY, W_DONE, W_ADD, W_BACK, W_SCAN,
	W_NO_MATCH, W_NO_FILES, W_RESCAN, W_CANCELLED, W_FAILED,
	W_UNPACK, W_NO_MEMBER, W_BAD_ZIP, W_UNREADABLE, W_NOT_ROM,
	W_COUNT
} LauncherWord;
const char *launcher_word(LauncherWord w);

/* A cartridge's names: on its open spot ("BN6"), under it ("Cybeast
 * Gregar (USA)", or `brief` where three stand side by side: "Gregar
 * (USA)"), on its label (one line, or two on a large one) */
const char *slot_short(int slot);
const char *slot_caption(int slot, bool brief);
const char *slot_label(int slot, int line, bool large);

/* The cursor's note and the results of a whole selection. */
void note_slot_empty(int slot, unsigned kind, char *out, size_t n);
void note_slot_ready(int slot, char *out, size_t n);
void note_play(unsigned in, unsigned missing, bool from_title, char *out, size_t n);
void note_alt(unsigned kind, char *out, size_t n);
void note_added(unsigned added, unsigned already, unsigned in, char *out, size_t n);
void note_not_kept(unsigned lost, char *out, size_t n);
void note_refused(const char *file, const char *why, char *out, size_t n);
void note_problem(const char *why, int rejected, unsigned added, char *out, size_t n);
int refuse_slot(const char code[4], unsigned shown);
const char *refuse_why(const char code[4], int slot_of_code, bool changed, unsigned shown);
void note_gone(unsigned gone, char *out, size_t n);

/* The saves' line: where they are kept. A phone's is two lines, the first
 * one standing alone where there is room for no more: its folder's name
 * (NULL or "": none chosen), whether automatic copies are enabled, and
 * `refused` where the last copy could not be written there */
void saves_line_desktop(const char *where, char *out, size_t n);
void saves_line_phone(const char *folder, bool automatic, bool refused, char *out, size_t n);

/* "Press Esc again to quit", as main.c says it where there is a ROM */
const char *quit_words(bool pad);

#endif

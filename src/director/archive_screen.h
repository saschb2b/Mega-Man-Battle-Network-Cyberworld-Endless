/* Chip Archive in Lan's HP, and its Arena folder in either world. */
#ifndef CW_ARCHIVE_SCREEN_H
#define CW_ARCHIVE_SCREEN_H
#include "archive_batch.h"
#include "save.h"
#include <stdio.h>

/* The greeting borrows the desk's flag while the player is held. */
#define ARCHIVE_HEARD_FLAG 0x14EA

enum { FILE_READY, FILE_NEED, FILE_DONE, FILE_MENU, FILE_TABS, FILE_ROWS = 3 };
enum { FILE_AUTO, FILE_SEND, FILE_ARENA, FILE_ACTIONS };
enum { FILE_NONE, FILE_ONE, FILE_MEAL, FILE_ALL, FILE_REPLACE, FILE_DISCARD };
typedef struct {
	uint16_t id;
	uint8_t code, have, total;
	bool held;
} FileRow;
typedef struct {
	bool up, online, arena, editing, yes;
	int tab, item, first, action, confirm, n, codes, kinds, notice;
	int preset, invalid, finished;
	ArchiveReport report;
	ArchiveFolder draft;
	ArchiveBatch pack;
	FileRow rows[4 * 1024];
} ArchiveScreen;

void archive_screen_open(ArchiveReport report);
void archive_screen_draw(const ArchiveScreen *a, int x, int y);
const ArchiveBatch *archive_refresh(void);
#endif

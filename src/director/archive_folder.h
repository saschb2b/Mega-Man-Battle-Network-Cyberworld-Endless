/* A player's permanent 1v1 folder. docs/game/meta/archive.md */
#ifndef CW_ARCHIVE_FOLDER_H
#define CW_ARCHIVE_FOLDER_H
#include "save.h"

enum { ARCHIVE_HP = 1000, ARCHIVE_BUSTER = 3, ARCHIVE_REG = 50, ARCHIVE_MEGA = 5, ARCHIVE_GIGA = 1, ARCHIVE_COPIES = 5 };
bool archive_folder_preset(int preset, ArchiveFolder *out);
bool archive_folder_current(ArchiveFolder *out);
/* First entry needing another code, or -1. Check both players' game rules,
 * and only the local player's collection. */
int archive_folder_check(const ArchiveFolder *folder, bool collection);
void archive_folder_install(const ArchiveFolder *folder, uint32_t data);
bool archive_folder_edit(const ArchiveFolder *folder);
void archive_folder_cancel(void);
bool archive_folder_frame(uint32_t keys, ArchiveFolder *out);
bool archive_folder_seen(void);
#endif

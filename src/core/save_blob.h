/* Checksummed save files in savedata/, shared by save.c and the readers of
 * older formats in save_legacy.c; written by the save queue's thread
 * (save_queue.h: what reads or removes them outside these waits for it). */
#ifndef CW_SAVE_BLOB_H
#define CW_SAVE_BLOB_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "save_queue.h"

void save_path(char *out, size_t n, const char *name);
bool save_write_blob(const char *name, uint32_t magic, const void *data, size_t n);
/* The set held back (save_queue.h) written, all of it, before this returns */
void save_held_write(void);
bool save_read_blob(const char *name, uint32_t magic, void *data, size_t n);
/* The same for a struct that grows at its end: a blob up to n bytes, the
 * rest zeroed. */
bool save_read_blob_upto(const char *name, uint32_t magic, void *data, size_t n);

/* Dates belong to the active profile. A legacy checkpoint can only
 * supply the date of the local state file, marked separately. */
void save_dates_load(void);
void save_date_mark(void);
uint32_t save_date_read(int slot, bool *file_date);

/* Older formats, turned into the current ones (save_legacy.c). */
bool legacy_load_run(void);
/* ... and whether the run it read keeps its state's folders nine-bit (every
 * format before "CWED"), for load_run to convert once */
bool legacy_run_nine(void);
void legacy_move_state(void);

#endif

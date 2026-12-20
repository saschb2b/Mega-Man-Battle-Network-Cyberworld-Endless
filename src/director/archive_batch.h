/* The archive's picks, bulk collection and home receipt (issue #1015). */
#ifndef CW_ARCHIVE_BATCH_H
#define CW_ARCHIVE_BATCH_H

#include <stdbool.h>
#include <stdint.h>

enum { ARCHIVE_LISTED = 6, ARCHIVE_NAMED = 2 };

typedef struct {
	uint16_t id;
	uint8_t code, left;
	bool food;
} ArchivePick;

typedef struct {
	ArchivePick pick[ARCHIVE_LISTED];
	int n, send, kept;   /* menu length, all sendable codes, copies kept for food */
} ArchiveOffers;

/* Appended to the act note for an unread report at home. */
typedef struct {
	uint16_t sent, filled, kinds;
	uint8_t kept, family;
	uint16_t name[ARCHIVE_NAMED];
} ArchiveReport;

/* The complete inventory in chip record order, for the terminal. */
typedef struct {
	uint8_t give[1024], hold[1024];
	int favorite, extra[2], kept, count;
} ArchiveBatch;
void archive_plan(ArchiveBatch *b);
void archive_offers(ArchiveOffers *list);
/* Return ARCHIVE_NONE unless the Pack actually gave up a spare. */
int archive_take_one(int id, int code);
/* Recount on confirmation. Pass -1 on arrival, before there is a menu. */
ArchiveReport archive_collect(int expected);

#endif

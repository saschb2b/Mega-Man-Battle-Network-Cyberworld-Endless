/* The archive Mr.Prog's native menus and his report (issue #1015). */
#ifndef CW_ARCHIVE_WORDS_H
#define CW_ARCHIVE_WORDS_H

#include "archive_batch.h"
#include "text.h"

/* A choice in the archive's existing pick flags. Zero means no action. */
enum { ARCHIVE_ALL = ARCHIVE_LISTED + 1, ARCHIVE_AUTO, ARCHIVE_BITS = 4 };

typedef struct {
	bool first, manual;
	int heard, pick, kinds;
	const char *const *labels;
	const ArchiveOffers *offers;
	const ArchiveReport *report;
} ArchiveTalk;
int ta_archive(TextArchive *t, const ArchiveTalk *a);
int ta_archive_report(TextArchive *t, const ArchiveReport *r);
int ta_archive_mode(TextArchive *t, bool manual);

/* One individually picked chip, checked again as the choice closes. */
typedef struct {
	const char *name;
	int code, left, codes, kinds;
	bool gone;
} ArchiveSent;
int ta_archive_sent(TextArchive *t, const ArchiveSent *s);

#endif

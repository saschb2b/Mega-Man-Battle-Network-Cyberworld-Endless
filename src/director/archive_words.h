/* What the chip archive's Mr.Prog in Lan's HP says (archive_words.c;
 * docs/game/meta/archive.md; docs/voice/rules.md, Mr.Prog: capitals,
 * cheerful, one thing explained): his first words once a profile, the
 * archive's count and what it makes of the next dive's first gift, the
 * chips he would take, and his word on a chip sent. */
#ifndef CW_ARCHIVE_WORDS_H
#define CW_ARCHIVE_WORDS_H

#include <stdbool.h>

#include "text.h"

#define ARCHIVE_LISTED 6   /* the chips his talk offers at most */

/* His talk, its script in `t`: his first words once a profile (`first`,
 * ending by setting `heard`), else a box; the archive's count (`kinds`)
 * and the gift's step; then `n` chips to send (`labels`, "Cannon B"),
 * two a box with More... going on, each setting `pick` + its index, or
 * that MegaMan has none the archive lacks. */
typedef struct {
	bool first;
	int heard, pick;
	int kinds;
	const char *const *labels;
	int n;
} ArchiveTalk;
int ta_archive(TextArchive *t, const ArchiveTalk *a);

/* His word on chip `name` in code `code` (0-25, 26 '*') sent: `left` of
 * its `codes` still to send, the kind archived where none is left, the
 * archive's count after (`kinds`) and the gift's step if it grew; or
 * the chip no spare any more (`gone`). Its script in `t`. */
typedef struct {
	const char *name;
	int code, left, codes, kinds;
	bool gone;
} ArchiveSent;
int ta_archive_sent(TextArchive *t, const ArchiveSent *s);

#endif

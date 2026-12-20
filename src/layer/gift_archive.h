/* The first layer's gift (docs/game/meta/archive.md). */
#ifndef CW_GIFT_ARCHIVE_H
#define CW_GIFT_ARCHIVE_H

#include "text.h"

/* Build the greeting and both sets of rewards. The layer's event flag
 * marks a gift taken from either set. */
int gift_archive(TextArchive *text, int flag);

#endif

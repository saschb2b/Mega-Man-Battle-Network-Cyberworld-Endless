/* The first layer's gift drawn from the chip archive (gift_archive.c;
 * docs/game/meta/archive.md): its chip, and the pack's more, set in a
 * ScriptsGift (scripts.h) from the archived kinds. */
#ifndef CW_GIFT_ARCHIVE_H
#define CW_GIFT_ARCHIVE_H

#include <stdbool.h>

#include "data.h"
#include "scripts.h"

/* `g`'s chip, and as many more as the archive's step gives (GIFT_MORE at
 * most), drawn by the run's layer seed; `ci` (ARCHIVE_PACK_MOST) keeps
 * their names while `g` is read. False, `g` untouched, where the archive
 * gives none (fewer than ARCHIVE_STEP_1 kinds, or the week's net). */
bool gift_archive(ScriptsGift *g, ChipInfo *ci);

#endif

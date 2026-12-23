/* What BN6's Humor and Poem have MegaMan say as L is pressed, read from the
 * player's ROM (docs/rom/navicust.md, The net's programs): an archive a
 * program, whose first script leads on by the map MegaMan stands on to one
 * of six. Never written into the code (docs/game/navicust.md, 12). */
#ifndef CW_PROGRAM_TALK_H
#define CW_PROGRAM_TALK_H

#include <stdbool.h>
#include <stdint.h>

#include "text.h"

/* The script of archive `a` (`n` bytes: u16 offsets, then the scripts)
 * that its first one leads to on map `number` of group `group`, as BN6
 * reads its checks, and there the `turn`th of those BN6 would draw one of
 * (they come round in order, so none is heard twice in a row): its bytes
 * into *at, up to its end; how many, 0 where the archive reads otherwise. */
int program_talk_pick(const uint8_t *a, int n, int group, int number, unsigned turn, const uint8_t **at);
/* ... Humor's, or Poem's where `poem`, as the one script of `out`; false
 * without a ROM that has it. */
bool program_talk_script(bool poem, int group, int number, unsigned turn, TextArchive *out);

#endif

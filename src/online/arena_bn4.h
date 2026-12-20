/* --dev arena,arenabn4=N, the carried board or folder and the two
 * GBAs' readings for tests/scenarios/arena_bn4.py. */
#ifndef CW_ARENA_BN4_H
#define CW_ARENA_BN4_H

#include <stdio.h>

#include "arena.h"

void arena_bn4_loadout(OnlineLoadout *l, int which);
void arena_bn4_describe(FILE *f, const Arena *arena);
void arena_scene_describe(FILE *f);

#endif

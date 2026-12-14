/* How the week's dive began (dive_start.c; docs/online/weekly-net.md, The
 * start's fingerprint): what the director's start calls is in director.h
 * (director_start_seen, director_start_noted); these are its reckonings,
 * the unit tests' too. */
#ifndef CW_DIVE_START_H
#define CW_DIVE_START_H

#include <stdbool.h>
#include <stdint.h>

#include "bn6.h"
#include "weekly.h"

/* FNV-1a over a folder's thirty entries, each little-endian */
uint32_t dive_start_folder_hash(const uint16_t folder[BN6_FOLDER_ENTRIES]);
/* The WEEKLY_START_* bits a start earns: its setup the week's standard
 * (the Standard folder, threat 0, no helper, no Cross or Soul brought,
 * the week's form for `seed`), and MegaMan a new game's (`fresh`) */
unsigned dive_start_off(const WeeklyStart *s, uint32_t seed, unsigned soul_start, bool fresh);

#endif

/* Double Team DS Crosses occupy the BN5 starting slot only. The first
 * twelve choices remain the guardian Souls, in BN5 order. */
#ifndef CW_BN5_CROSS_H
#define CW_BN5_CROSS_H

#include <stdbool.h>

enum { BN5_BASS_GOLD = 13, BN5_BASS_SILVER, BN5_SOL, BN5_STARTS = BN5_SOL };
static inline bool bn5_cross(int start) { return start >= BN5_BASS_GOLD && start <= BN5_SOL; }

/* Folder and Library ids (xchips_registry.c), including GunDelEX. */
enum { GUNDEL_S1 = 15, GUNDEL_S3 = 17, DJANGO = 524, DJANGO_SP, DJANGO_DS, GUNDEL_EX = 942 };

#endif

/* xchips_bn4.c: BN4's chips' code as units for BN6's battle engine, written by tools/xchiprecipe_bn4.py from the two
 * ROMs (python3 tools/xchiprecipe_bn4.py; --check says whether this is what it writes). Do not edit: change the generator
 * (or tools/bn4_twins.py, its pairs and their audits) and write it again. Numbers alone (docs/multirom/bn4-chips.md):
 * addresses in BN4 Red Sun (USA) and BN6 Cybeast Gregar (USA), counts and the CRC32s of the ranges the install copies from
 * the player's ROM; nothing of either game's. The units are the generator's, whole (no decision open), in install order;
 * src/emu/xchips_code.c installs them, and the registry's XREG_MOVED rows of BN4's (src/core/xchips_registry_bn4.c) name
 * the chips that run them. */
#include "xchips_bn4.h"

#include "bn4.h"
#include "bn6.h"
#include "bn6_link.h"
#include "rom.h"
#include "xchips_bn4_art.h"
#include "xchips_code.h"
#include "xnavi_recipe.h"
#include "xnavi_recipe.h"

/* ---- PanlSht: BN4's support 0x26 (080E7A59) as BN6's 0xa6; its chips 178 (559), 179 (560), 180 (561) ---- */
/* its fourth-kind 0x4f (080E79B8-080E7BF0), which its routine (080E7A58) spawns: moved */
/* its sprite 3:0x38 (080DCAD0): BN6's 3:0x70, copied */
/* its sound 0xbf (080DCBEC): BN4's song copied into the grown song table's slot 0x1db, on BN4's player 9 */
/* its sound 0x1c6 (080DCB58): BN4's song copied into the grown song table's slot 0x1da, on BN4's player 17 */

static const XvBlock panlsht_blocks[] = {
	{ 0x080E79B8, 0x080E7BF0, XC4_CODE + 0x0, 0x4F07EE8Bu },
	{ 0x080DCAA4, 0x080DCC5C, XC4_CODE + 0x240, 0x7D7EC92Fu },
};
static const XvData panlsht_data[] = {
	{ 0x080E79C6, 0x080E79C8, XV_RAW },
	{ 0x080E79C8, 0x080E79CC, XV_POOL },
	{ 0x080E79CC, 0x080E79D8, XV_TABLE },
	{ 0x080E79E6, 0x080E79E8, XV_RAW },
	{ 0x080E79E8, 0x080E79EC, XV_POOL },
	{ 0x080E79EC, 0x080E79FC, XV_TABLE },
	{ 0x080E7A0A, 0x080E7A0C, XV_RAW },
	{ 0x080E7A0C, 0x080E7A10, XV_POOL },
	{ 0x080E7A10, 0x080E7A18, XV_TABLE },
	{ 0x080E7A8A, 0x080E7A8C, XV_RAW },
	{ 0x080E7A8C, 0x080E7A90, XV_POOL },
	{ 0x080E7A90, 0x080E7A9C, XV_TABLE },
	{ 0x080E7B34, 0x080E7B38, XV_POOL },
	{ 0x080E7B38, 0x080E7B3C, XV_RAW },
	{ 0x080E7B96, 0x080E7B98, XV_RAW },
	{ 0x080E7B98, 0x080E7B9C, XV_POOL },
	{ 0x080E7B9C, 0x080E7BA8, XV_RAW },
	{ 0x080E7BDC, 0x080E7BE0, XV_POOL },
	{ 0x080E7BE0, 0x080E7BF0, XV_RAW },
	{ 0x080DCAB6, 0x080DCAB8, XV_RAW },
	{ 0x080DCAB8, 0x080DCABC, XV_POOL },
	{ 0x080DCABC, 0x080DCAC8, XV_TABLE },
	{ 0x080DCBA0, 0x080DCBA4, XV_POOL },
	{ 0x080DCBA4, 0x080DCBB0, XV_TABLE },
	{ 0x080DCC56, 0x080DCC58, XV_RAW },
	{ 0x080DCC58, 0x080DCC5C, XV_POOL },
};
static const XvPair panlsht_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009BAC, 0x0800C9F8 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
};
static const XvPair panlsht_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm panlsht_imms[] = {
	{ 0x080DCACE, THUMB_MOVS, 2, 0, 0x38, 0x70 },   /* its object's sprite: list 3 0x38 in BN4, 0x70 in BN6 (copied) */
	{ 0x080DCB24, THUMB_LDRB, 0, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080DCB72, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DCC3E, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E7A5C, THUMB_MOVS, 0, 0, 0x4F, 0x91 },   /* its object's type 0x4f: moved, the dispatch's 0x91 */
	{ 0x080E7A6C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E7AB8, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E7B0E, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E7B74, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
};
static const XvType panlsht_types[] = {
	{ 3, 0x7B, XV_TYPE_MOVED4, 0x7B },   /* BN4's third-kind 0x7b, moved, the chips' page */
	{ 4, 0x91, XV_TYPE_MOVED, 0x4F },   /* BN4's fourth-kind 0x4f, moved, the dispatch's 0x91 */
};
static const XvSprite panlsht_sprites[] = {
	{ 3, 0x38, 3, 0x70, XC4_ROOM_ROW(0), 0x400 },   /* BN4's 3:0x38, the room's row 0 */
};
static const XvSoundCall panlsht_sound_calls[] = {
	{ 0x080DCBEC, 0x1DB },   /* its sound 0xbf: BN4's song at the grown table's slot 0x1db */
	{ 0x080DCB58, 0x1DA },   /* its sound 0x1c6: BN4's song at the grown table's slot 0x1da */
};
static const XcSong panlsht_songs[] = { { 0xBF, 0x1DB }, { 0x1C6, 0x1DA } };

#define PANLSHT_CODE { .name = "PanlSht (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x0), \
	.blocks = panlsht_blocks, .nblocks = (int)(sizeof panlsht_blocks / sizeof *panlsht_blocks), \
	.data = panlsht_data, .ndata = (int)(sizeof panlsht_data / sizeof *panlsht_data), \
	.calls = panlsht_calls, .ncalls = (int)(sizeof panlsht_calls / sizeof *panlsht_calls), \
	.words = panlsht_words, .nwords = (int)(sizeof panlsht_words / sizeof *panlsht_words), \
	.imms = panlsht_imms, .nimms = (int)(sizeof panlsht_imms / sizeof *panlsht_imms), \
	.types = panlsht_types, .ntypes = (int)(sizeof panlsht_types / sizeof *panlsht_types), \
	.sound_calls = panlsht_sound_calls, .nsound_calls = (int)(sizeof panlsht_sound_calls / sizeof *panlsht_sound_calls), \
	.sprites = panlsht_sprites, .nsprites = (int)(sizeof panlsht_sprites / sizeof *panlsht_sprites) }
/* ---- ShotStar: BN4's support 0x19 (080E5D79) as BN6's 0x99; its chips 210 (570) ---- */
/* its fourth-kind 0x34 (080E5C90-080E5E38), which its routine (080E5D78) spawns: moved */
/* its third-kind 0x56 (080D85AA-080D87B0), spawned through 080D879A: no BN6 type proved its twin, moved */
/* its fourth-kind 0x35 (080E5E38-080E5EF4): no BN6 type of its body, moved with him */
/* its table 080D8580's kind 1: sprite 3:0x31 in BN4, 0x71 in BN6 (copied) */
/* its table 080D8580's kind 6: sprite 3:0x31 in BN4, 0x71 in BN6 (copied) */
/* its effect 0x6: BN6's 0xcf, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0x146 (080D86CE): BN4's song copied into the grown song table's slot 0x1dc, on BN4's player 6 */

static const XvBlock shotstar_blocks[] = {
	{ 0x080E5C90, 0x080E5E38, XC4_CODE + 0x400, 0xD23F0E2Bu },
	{ 0x080D85AA, 0x080D87B0, XC4_CODE + 0x5B2, 0x52072B37u },
	{ 0x080E5E38, 0x080E5EF4, XC4_CODE + 0x7C0, 0x0A0D54D6u },
	{ 0x080D8580, 0x080D85AA, XC4_CODE + 0x880, 0x6C5C9366u },
};
static const XvData shotstar_data[] = {
	{ 0x080E5C9E, 0x080E5CA0, XV_RAW },
	{ 0x080E5CA0, 0x080E5CA4, XV_POOL },
	{ 0x080E5CA4, 0x080E5CB0, XV_TABLE },
	{ 0x080E5CBE, 0x080E5CC0, XV_RAW },
	{ 0x080E5CC0, 0x080E5CC4, XV_POOL },
	{ 0x080E5CC4, 0x080E5CD4, XV_TABLE },
	{ 0x080E5CE2, 0x080E5CE4, XV_RAW },
	{ 0x080E5CE4, 0x080E5CE8, XV_POOL },
	{ 0x080E5CE8, 0x080E5CF8, XV_TABLE },
	{ 0x080E5E0A, 0x080E5E0C, XV_RAW },
	{ 0x080E5E0C, 0x080E5E10, XV_POOL },
	{ 0x080E5E10, 0x080E5E20, XV_RAW },
	{ 0x080E5E20, 0x080E5E24, XV_POOL },
	{ 0x080E5E24, 0x080E5E38, XV_RAW },
	{ 0x080D85B8, 0x080D85BC, XV_POOL },
	{ 0x080D85BC, 0x080D85C8, XV_TABLE },
	{ 0x080D866E, 0x080D8670, XV_RAW },
	{ 0x080D8670, 0x080D867C, XV_POOL },
	{ 0x080D869A, 0x080D86AC, XV_RAW },
	{ 0x080D86AC, 0x080D86B0, XV_POOL },
	{ 0x080D86B0, 0x080D86BC, XV_TABLE },
	{ 0x080D8764, 0x080D8768, XV_POOL },
	{ 0x080D87AE, 0x080D87B0, XV_RAW },
	{ 0x080E5E46, 0x080E5E48, XV_RAW },
	{ 0x080E5E48, 0x080E5E4C, XV_POOL },
	{ 0x080E5E4C, 0x080E5E58, XV_TABLE },
	{ 0x080E5E94, 0x080E5E98, XV_POOL },
	{ 0x080D8580, 0x080D85AA, XV_RAW },
};
static const XvPair shotstar_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009BAC, 0x0800C9F8 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair shotstar_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm shotstar_imms[] = {
	{ 0x080D8702, THUMB_MOVS, 4, 0, 0x6, 0xCF },   /* its effect: 0x6 in BN4, 0xcf in BN6 (moved) */
	{ 0x080D8708, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080D8790, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E5D3C, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E5D7C, THUMB_MOVS, 0, 0, 0x34, 0x92 },   /* its object's type 0x34: moved, the dispatch's 0x92 */
	{ 0x080E5D8C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E5EEC, THUMB_MOVS, 0, 0, 0x35, 0x93 },   /* its object's type 0x35: moved, the dispatch's 0x93 */
};
static const XvType shotstar_types[] = {
	{ 3, 0x56, XV_TYPE_MOVED4, 0x56 },   /* BN4's third-kind 0x56, moved, the chips' page */
	{ 4, 0x92, XV_TYPE_MOVED, 0x34 },   /* BN4's fourth-kind 0x34, moved, the dispatch's 0x92 */
	{ 4, 0x93, XV_TYPE_MOVED, 0x35 },   /* BN4's fourth-kind 0x35, moved, the dispatch's 0x93 */
};
static const XvSprite shotstar_sprites[] = {
	{ 3, 0x31, 3, 0x71, XC4_ROOM_ROW(1), 0x300 },   /* BN4's 3:0x31, the room's row 1 */
	{ 5, 0x0A, 5, 0xEF, XC4_ROOM_ROW(2), 0xD00 },   /* BN4's 5:0xa, the room's row 2 */
};
static const XvId shotstar_effects[] = { { 0x06, 0xCF } };
static const XvByte shotstar_bytes[] = {
	{ 0x080D8586, 0x31, 0x71 },   /* its table's kind 1: list 3 0x31 in BN4, 0x71 in BN6 (copied) */
	{ 0x080D85A4, 0x31, 0x71 },   /* its table's kind 6: list 3 0x31 in BN4, 0x71 in BN6 (copied) */
};
static const XvSoundCall shotstar_sound_calls[] = {
	{ 0x080D86CE, 0x1DC },   /* its sound 0x146: BN4's song at the grown table's slot 0x1dc */
};
static const XcSong shotstar_songs[] = { { 0x70, 0x3A }, { 0x146, 0x1DC } };

#define SHOTSTAR_CODE { .name = "ShotStar (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x400), \
	.blocks = shotstar_blocks, .nblocks = (int)(sizeof shotstar_blocks / sizeof *shotstar_blocks), \
	.data = shotstar_data, .ndata = (int)(sizeof shotstar_data / sizeof *shotstar_data), \
	.calls = shotstar_calls, .ncalls = (int)(sizeof shotstar_calls / sizeof *shotstar_calls), \
	.words = shotstar_words, .nwords = (int)(sizeof shotstar_words / sizeof *shotstar_words), \
	.imms = shotstar_imms, .nimms = (int)(sizeof shotstar_imms / sizeof *shotstar_imms), \
	.types = shotstar_types, .ntypes = (int)(sizeof shotstar_types / sizeof *shotstar_types), \
	.sound_calls = shotstar_sound_calls, .nsound_calls = (int)(sizeof shotstar_sound_calls / sizeof *shotstar_sound_calls), \
	.sprites = shotstar_sprites, .nsprites = (int)(sizeof shotstar_sprites / sizeof *shotstar_sprites), \
	.effects = shotstar_effects, .neffects = (int)(sizeof shotstar_effects / sizeof *shotstar_effects), \
	.bytes = shotstar_bytes, .nbytes = (int)(sizeof shotstar_bytes / sizeof *shotstar_bytes) }
/* ---- Repair: BN4's misc 0xb (0800C721) as BN6's 0x8b; its chips 115 (557) ---- */
/* its routine (0800C720), a routine of BN4's by itself: copied */
/* its effect 0x7: BN6's 0xce, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x9a: BN4's song at slot 0x39, the families' slot for it (FAMILY_SLOTS) */

static const XvBlock repair_blocks[] = {
	{ 0x0800C720, 0x0800C75C, XC4_CODE + 0x8B0, 0x61E08481u },
};
static const XvData repair_data[] = {
};
static const XvPair repair_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair repair_words[] = {
};
static const XvImm repair_imms[] = {
	{ 0x0800C728, THUMB_ADDS, 0, 0, 0x68, 0xA0 },   /* the battle state's obstacles by side: BN4 +0x68, BN6 +0xA0 (BN4_OBSTACLE_ADD 0x0800B230 and BN6_OBSTACLE_ADD 0x0800F614, the same routine but for that adds; three words a side, 0xC apart in both) */
	{ 0x0800C746, THUMB_MOVS, 4, 0, 0x7, 0xCE },   /* its effect: 0x7 in BN4, 0xce in BN6 (moved) */
	{ 0x0800C74C, THUMB_MOVS, 0, 0, 0x9A, 0x39 },   /* its sound 0x9a: BN4's copied into BN6's slot 0x39, a BN4 family's too */
};
static const XvType repair_types[] = {
};
static const XvSprite repair_sprites[] = {
	{ 3, 0x12, 4, 0x9F, XC4_ROOM_ROW(3), 0x1300 },   /* BN4's 3:0x12, the room's row 3 */
};
static const XvId repair_effects[] = { { 0x07, 0xCE } };
static const XcSong repair_songs[] = { { 0x9A, 0x39 } };

#define REPAIR_CODE { .name = "Repair (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x800), \
	.blocks = repair_blocks, .nblocks = (int)(sizeof repair_blocks / sizeof *repair_blocks), \
	.data = repair_data, .ndata = (int)(sizeof repair_data / sizeof *repair_data), \
	.calls = repair_calls, .ncalls = (int)(sizeof repair_calls / sizeof *repair_calls), \
	.words = repair_words, .nwords = (int)(sizeof repair_words / sizeof *repair_words), \
	.imms = repair_imms, .nimms = (int)(sizeof repair_imms / sizeof *repair_imms), \
	.types = repair_types, .ntypes = (int)(sizeof repair_types / sizeof *repair_types), \
	.sprites = repair_sprites, .nsprites = (int)(sizeof repair_sprites / sizeof *repair_sprites), \
	.effects = repair_effects, .neffects = (int)(sizeof repair_effects / sizeof *repair_effects) }
/* ---- Counter: BN4's misc 0x0 (080CFE03) as BN6's 0x80; its chips 60 (567), 61 (568), 62 (569) ---- */
/* its routine (080CFE02) lies in the third-kind 0x17's code (080CFD48-080CFE5C), which it spawns: moved */
/* its sprite 5:0x10 (080CFD74): BN6's 5:0xee, copied */
/* its sound 0xbe (080CFD96): BN4's song copied into the grown song table's slot 0x1dd, on BN4's player 9 */

static const XvBlock counter_blocks[] = {
	{ 0x080CFD48, 0x080CFE5C, XC4_CODE + 0x8F0, 0x52937DA2u },
};
static const XvData counter_data[] = {
	{ 0x080CFD5A, 0x080CFD5C, XV_RAW },
	{ 0x080CFD5C, 0x080CFD60, XV_POOL },
	{ 0x080CFD60, 0x080CFD6C, XV_TABLE },
	{ 0x080CFDB8, 0x080CFDBC, XV_POOL },
	{ 0x080CFDE0, 0x080CFDE4, XV_RAW },
};
static const XvPair counter_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
};
static const XvPair counter_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm counter_imms[] = {
	{ 0x080CFD70, THUMB_MOVS, 2, 0, 0x10, 0xEE },   /* its object's sprite: list 5 0x10 in BN4, 0xee in BN6 (copied) */
	{ 0x080CFD9E, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CFDF4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CFE26, THUMB_LSLS, 0, 0, 0x2, 0x4 },   /* a side's players in the battle state: BN4 a word a side's first from +0x44, BN6 0x10 bytes a side from +0xD0 */
	{ 0x080CFE28, THUMB_ADDS, 0, 0, 0x44, 0xD0 },   /* a side's players in the battle state: BN4 +0x44, BN6 +0xD0 */
	{ 0x080CFE38, THUMB_LDRB, 1, 1, 0xB, 0xD },   /* a player's collision data's counter byte: BN4 +0xB (BN4_COLL_COUNTER), BN6 +0xD (BN6_COLL_COUNTER) */
};
static const XvNumber counter_numbers[] = {
	{ 0x080CFDB8, 0x04050601, 0x04050601 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4), as 0x0405FF01: BN6's own attacks pass the same (five of its pools; GutsMan's states, MegaMan's 0x080F052C and 0x080F0606) */
};
static const XvType counter_types[] = {
	{ 3, 0x17, XV_TYPE_MOVED4, 0x17 },   /* BN4's third-kind 0x17, moved, the chips' page */
};
static const XvSprite counter_sprites[] = {
	{ 5, 0x10, 5, 0xEE, XC4_ROOM_ROW(4), 0xB00 },   /* BN4's 5:0x10, the room's row 4 */
};
static const XvSoundCall counter_sound_calls[] = {
	{ 0x080CFD96, 0x1DD },   /* its sound 0xbe: BN4's song at the grown table's slot 0x1dd */
};
static const XcSong counter_songs[] = { { 0xBE, 0x1DD } };

#define COUNTER_CODE { .name = "Counter (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xC00), \
	.blocks = counter_blocks, .nblocks = (int)(sizeof counter_blocks / sizeof *counter_blocks), \
	.data = counter_data, .ndata = (int)(sizeof counter_data / sizeof *counter_data), \
	.calls = counter_calls, .ncalls = (int)(sizeof counter_calls / sizeof *counter_calls), \
	.words = counter_words, .nwords = (int)(sizeof counter_words / sizeof *counter_words), \
	.imms = counter_imms, .nimms = (int)(sizeof counter_imms / sizeof *counter_imms), \
	.numbers = counter_numbers, .nnumbers = (int)(sizeof counter_numbers / sizeof *counter_numbers), \
	.types = counter_types, .ntypes = (int)(sizeof counter_types / sizeof *counter_types), \
	.sound_calls = counter_sound_calls, .nsound_calls = (int)(sizeof counter_sound_calls / sizeof *counter_sound_calls), \
	.sprites = counter_sprites, .nsprites = (int)(sizeof counter_sprites / sizeof *counter_sprites) }
/* ---- WhitWeb: BN4's misc 0x8 (080D4F21) as BN6's 0x88; its chips 72 (574), 73 (575), 74 (576) ---- */
/* its routine (080D4F20) lies in the third-kind 0x3d's code (080D4D30-080D4F40), which it spawns: moved */
/* its sprite 4:0x1c (080D4D74): BN6's 4:0x9e, copied */
/* its effect 0xf: BN6's 0xcd, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xf7 (080D4DF0): BN4's song copied into the grown song table's slot 0x1de, on BN4's player 22 */

static const XvBlock whitweb_blocks[] = {
	{ 0x080D4D30, 0x080D4F40, XC4_CODE + 0xA10, 0x86F46E82u },
};
static const XvData whitweb_data[] = {
	{ 0x080D4D42, 0x080D4D44, XV_RAW },
	{ 0x080D4D44, 0x080D4D48, XV_POOL },
	{ 0x080D4D48, 0x080D4D54, XV_TABLE },
	{ 0x080D4E5E, 0x080D4E60, XV_RAW },
	{ 0x080D4E60, 0x080D4E68, XV_POOL },
	{ 0x080D4E68, 0x080D4E6C, XV_TABLE },
	{ 0x080D4E6C, 0x080D4E74, XV_RAW },
	{ 0x080D4F0C, 0x080D4F10, XV_POOL },
	{ 0x080D4F10, 0x080D4F20, XV_RAW },
	{ 0x080D4F3E, 0x080D4F40, XV_RAW },
};
static const XvPair whitweb_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair whitweb_words[] = {
};
static const XvImm whitweb_imms[] = {
	{ 0x080D4D70, THUMB_MOVS, 2, 0, 0x1C, 0x9E },   /* its object's sprite: list 4 0x1c in BN4, 0x9e in BN6 (copied) */
	{ 0x080D4E18, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D4E48, THUMB_MOVS, 4, 0, 0xF, 0xCD },   /* its effect: 0xf in BN4, 0xcd in BN6 (moved) */
	{ 0x080D4E4E, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080D4EB0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType whitweb_types[] = {
	{ 3, 0x3D, XV_TYPE_MOVED4, 0x3D },   /* BN4's third-kind 0x3d, moved, the chips' page */
};
static const XvSprite whitweb_sprites[] = {
	{ 4, 0x1C, 4, 0x9E, XC4_ROOM_ROW(5), 0x600 },   /* BN4's 4:0x1c, the room's row 5 */
	{ 5, 0x01, 5, 0xED, XC4_ROOM_ROW(6), 0x1800 },   /* BN4's 5:0x1, the room's row 6 */
};
static const XvId whitweb_effects[] = { { 0x0F, 0xCD } };
static const XvSoundCall whitweb_sound_calls[] = {
	{ 0x080D4DF0, 0x1DE },   /* its sound 0xf7: BN4's song at the grown table's slot 0x1de */
};
static const XcSong whitweb_songs[] = { { 0x70, 0x3A }, { 0xF7, 0x1DE } };

#define WHITWEB_CODE { .name = "WhitWeb (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x1000), \
	.blocks = whitweb_blocks, .nblocks = (int)(sizeof whitweb_blocks / sizeof *whitweb_blocks), \
	.data = whitweb_data, .ndata = (int)(sizeof whitweb_data / sizeof *whitweb_data), \
	.calls = whitweb_calls, .ncalls = (int)(sizeof whitweb_calls / sizeof *whitweb_calls), \
	.words = whitweb_words, .nwords = (int)(sizeof whitweb_words / sizeof *whitweb_words), \
	.imms = whitweb_imms, .nimms = (int)(sizeof whitweb_imms / sizeof *whitweb_imms), \
	.types = whitweb_types, .ntypes = (int)(sizeof whitweb_types / sizeof *whitweb_types), \
	.sound_calls = whitweb_sound_calls, .nsound_calls = (int)(sizeof whitweb_sound_calls / sizeof *whitweb_sound_calls), \
	.sprites = whitweb_sprites, .nsprites = (int)(sizeof whitweb_sprites / sizeof *whitweb_sprites), \
	.effects = whitweb_effects, .neffects = (int)(sizeof whitweb_effects / sizeof *whitweb_effects) }
/* ---- Boomer: BN4's misc 0x2 (080D344F) as BN6's 0x82; its chips 75 (584), 76 (585), 77 (586) ---- */
/* its routine (080D344E) lies in the third-kind 0x32's code (080D3234-080D3468), which it spawns: moved */
/* its sprite 4:0x14 (080D3268): BN6's 4:0x9d, copied */
/* its sound 0xab (080D32F4): BN4's song copied into the grown song table's slot 0x1df, on BN4's player 28 */

static const XvBlock boomer_blocks[] = {
	{ 0x080D3234, 0x080D3468, XC4_CODE + 0xC20, 0x5EBC617Fu },
	{ 0x080D31EC, 0x080D3234, XC4_CODE + 0xE60, 0x9FE81DFDu },
};
static const XvData boomer_data[] = {
	{ 0x080D3246, 0x080D3248, XV_RAW },
	{ 0x080D3248, 0x080D324C, XV_POOL },
	{ 0x080D324C, 0x080D3258, XV_TABLE },
	{ 0x080D32FE, 0x080D3300, XV_RAW },
	{ 0x080D3300, 0x080D3304, XV_POOL },
	{ 0x080D3364, 0x080D3368, XV_POOL },
	{ 0x080D3368, 0x080D336C, XV_TABLE },
	{ 0x080D3406, 0x080D3408, XV_RAW },
	{ 0x080D3408, 0x080D340C, XV_POOL },
	{ 0x080D340C, 0x080D3418, XV_RAW },
	{ 0x080D3418, 0x080D341C, XV_POOL },
	{ 0x080D341C, 0x080D3428, XV_RAW },
	{ 0x080D3428, 0x080D3430, XV_POOL },
	{ 0x080D3464, 0x080D3468, XV_POOL },
	{ 0x080D31EC, 0x080D3234, XV_RAW },
};
static const XvPair boomer_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
};
static const XvPair boomer_words[] = {
};
static const XvImm boomer_imms[] = {
	{ 0x080D3264, THUMB_MOVS, 2, 0, 0x14, 0x9D },   /* its object's sprite: list 4 0x14 in BN4, 0x9d in BN6 (copied) */
	{ 0x080D3318, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D3444, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType boomer_types[] = {
	{ 3, 0x32, XV_TYPE_MOVED4, 0x32 },   /* BN4's third-kind 0x32, moved, the chips' page */
};
static const XvSprite boomer_sprites[] = {
	{ 4, 0x14, 4, 0x9D, XC4_ROOM_ROW(7), 0xF00 },   /* BN4's 4:0x14, the room's row 7 */
};
static const XvSoundCall boomer_sound_calls[] = {
	{ 0x080D32F4, 0x1DF },   /* its sound 0xab: BN4's song at the grown table's slot 0x1df */
};
static const XcSong boomer_songs[] = { { 0xAB, 0x1DF } };

#define BOOMER_CODE { .name = "Boomer (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x1C00), \
	.blocks = boomer_blocks, .nblocks = (int)(sizeof boomer_blocks / sizeof *boomer_blocks), \
	.data = boomer_data, .ndata = (int)(sizeof boomer_data / sizeof *boomer_data), \
	.calls = boomer_calls, .ncalls = (int)(sizeof boomer_calls / sizeof *boomer_calls), \
	.words = boomer_words, .nwords = (int)(sizeof boomer_words / sizeof *boomer_words), \
	.imms = boomer_imms, .nimms = (int)(sizeof boomer_imms / sizeof *boomer_imms), \
	.types = boomer_types, .ntypes = (int)(sizeof boomer_types / sizeof *boomer_types), \
	.sound_calls = boomer_sound_calls, .nsound_calls = (int)(sizeof boomer_sound_calls / sizeof *boomer_sound_calls), \
	.sprites = boomer_sprites, .nsprites = (int)(sizeof boomer_sprites / sizeof *boomer_sprites) }
/* ---- MokoRus: BN4's misc 0x1 (080D252B) as BN6's 0x81; its chips 130 (577), 131 (578), 132 (579) ---- */
/* its routine (080D252A) lies in the third-kind 0x2c's code (080D235C-080D2568), which it spawns: moved */
/* its sprite 1:0x11 (080D2388): BN6's 1:0x7f, copied */
/* its effect 0x1: BN6's 0xcc, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xc7 (080D245E): BN4's song copied into the grown song table's slot 0x1e0, on BN4's player 9 */

static const XvBlock mokorus_blocks[] = {
	{ 0x080D235C, 0x080D2568, XC4_CODE + 0xEB0, 0xAAEAC10Du },
};
static const XvData mokorus_data[] = {
	{ 0x080D236E, 0x080D2370, XV_RAW },
	{ 0x080D2370, 0x080D2374, XV_POOL },
	{ 0x080D2374, 0x080D2380, XV_TABLE },
	{ 0x080D243E, 0x080D2440, XV_RAW },
	{ 0x080D2440, 0x080D2444, XV_POOL },
	{ 0x080D2444, 0x080D244C, XV_TABLE },
	{ 0x080D2500, 0x080D2504, XV_POOL },
	{ 0x080D2504, 0x080D250C, XV_RAW },
	{ 0x080D2564, 0x080D2568, XV_POOL },
};
static const XvPair mokorus_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair mokorus_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm mokorus_imms[] = {
	{ 0x080D2384, THUMB_MOVS, 2, 0, 0x11, 0x7F },   /* its object's sprite: list 1 0x11 in BN4, 0x7f in BN6 (copied) */
	{ 0x080D23E0, THUMB_MOVS, 3, 0, 0x21, 0x61 },   /* its hit's bits (the collision setup's r3): struck and pushed is bit 0x01 with a push bit in BN4 (BN4_STRUCK_PUSHED), bit 0x40 with one in BN6 (BN6_STRUCK_PUSHED) */
	{ 0x080D2412, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D242E, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D24B0, THUMB_MOVS, 4, 0, 0x1, 0xCC },   /* its effect: 0x1 in BN4, 0xcc in BN6 (moved) */
	{ 0x080D24F0, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D2520, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType mokorus_types[] = {
	{ 3, 0x2C, XV_TYPE_MOVED4, 0x2C },   /* BN4's third-kind 0x2c, moved, the chips' page */
};
static const XvSprite mokorus_sprites[] = {
	{ 1, 0x11, 1, 0x7F, XC4_ROOM_ROW(8), 0x3900 },   /* BN4's 1:0x11, the room's row 8 */
	{ 5, 0x02, 5, 0xEC, XC4_ROOM_ROW(9), 0x1300 },   /* BN4's 5:0x2, the room's row 9 */
	{ 5, 0x0D, 5, 0xEB, XC4_ROOM_ROW(10), 0x2300 },   /* BN4's 5:0xd, the room's row 10 */
};
static const XvId mokorus_effects[] = { { 0x01, 0xCC }, { 0x15, 0xCB } };
static const XvSoundCall mokorus_sound_calls[] = {
	{ 0x080D245E, 0x1E0 },   /* its sound 0xc7: BN4's song at the grown table's slot 0x1e0 */
};
static const XcSong mokorus_songs[] = { { 0xC7, 0x1E0 } };

#define MOKORUS_CODE { .name = "MokoRus (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x2000), \
	.blocks = mokorus_blocks, .nblocks = (int)(sizeof mokorus_blocks / sizeof *mokorus_blocks), \
	.data = mokorus_data, .ndata = (int)(sizeof mokorus_data / sizeof *mokorus_data), \
	.calls = mokorus_calls, .ncalls = (int)(sizeof mokorus_calls / sizeof *mokorus_calls), \
	.words = mokorus_words, .nwords = (int)(sizeof mokorus_words / sizeof *mokorus_words), \
	.imms = mokorus_imms, .nimms = (int)(sizeof mokorus_imms / sizeof *mokorus_imms), \
	.types = mokorus_types, .ntypes = (int)(sizeof mokorus_types / sizeof *mokorus_types), \
	.sound_calls = mokorus_sound_calls, .nsound_calls = (int)(sizeof mokorus_sound_calls / sizeof *mokorus_sound_calls), \
	.sprites = mokorus_sprites, .nsprites = (int)(sizeof mokorus_sprites / sizeof *mokorus_sprites), \
	.effects = mokorus_effects, .neffects = (int)(sizeof mokorus_effects / sizeof *mokorus_effects) }
/* ---- SidBmbo: BN4's misc 0x5 (080D5DDB) as BN6's 0x85; its chips 78 (571), 79 (572), 80 (573) ---- */
/* BN4's misc run waits 0x28 frames after its routine (080EC9AC): its entry the installer's wrapper */
/* its routine (080D5DDA) lies in the third-kind 0x44's code (080D5C50-080D5DF4), which it spawns: moved */
/* its sprite 1:0xc (080D5C7C): BN6's 1:0x7e, copied */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x8e (080D5D36): BN4's song copied into the grown song table's slot 0x1e1, on BN4's player 9 */

static const XvBlock sidbmbo_blocks[] = {
	{ 0x080D5C50, 0x080D5DF4, XC4_CODE + 0x10C0, 0x957B533Eu },
};
static const XvData sidbmbo_data[] = {
	{ 0x080D5C62, 0x080D5C64, XV_RAW },
	{ 0x080D5C64, 0x080D5C68, XV_POOL },
	{ 0x080D5C68, 0x080D5C74, XV_TABLE },
	{ 0x080D5CEE, 0x080D5CF0, XV_RAW },
	{ 0x080D5CF0, 0x080D5CF4, XV_POOL },
	{ 0x080D5CF4, 0x080D5CFC, XV_TABLE },
	{ 0x080D5D1E, 0x080D5D20, XV_RAW },
	{ 0x080D5D20, 0x080D5D24, XV_POOL },
	{ 0x080D5D24, 0x080D5D2C, XV_TABLE },
	{ 0x080D5D82, 0x080D5D84, XV_RAW },
	{ 0x080D5D84, 0x080D5D88, XV_POOL },
	{ 0x080D5DF2, 0x080D5DF4, XV_RAW },
};
static const XvPair sidbmbo_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair sidbmbo_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm sidbmbo_imms[] = {
	{ 0x080D5C78, THUMB_MOVS, 2, 0, 0xC, 0x7E },   /* its object's sprite: list 1 0xc in BN4, 0x7e in BN6 (copied) */
	{ 0x080D5CE2, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D5D60, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D5DAA, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D5DD0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber sidbmbo_numbers[] = {
	{ 0x080D5D84, 0x04050401, 0x04050401 },   /* a collision region's spawn word (Kilby's: its ldr r4 at 0x080BC946, then bl 0x080CD7E2, object_spawnCollisionRegion, whose twin BN6's 0x080C6BDA takes r4 the same), the form of 0x04050601 and 0x0405FF01; BN6's ROM holds the word too (0x080E4A4C) */
};
static const XvType sidbmbo_types[] = {
	{ 3, 0x44, XV_TYPE_MOVED4, 0x44 },   /* BN4's third-kind 0x44, moved, the chips' page */
};
static const XvSprite sidbmbo_sprites[] = {
	{ 1, 0x0C, 1, 0x7E, XC4_ROOM_ROW(11), 0x3300 },   /* BN4's 1:0xc, the room's row 11 */
};
static const XvSoundCall sidbmbo_sound_calls[] = {
	{ 0x080D5D36, 0x1E1 },   /* its sound 0x8e: BN4's song at the grown table's slot 0x1e1 */
};
static const XcSong sidbmbo_songs[] = { { 0x8E, 0x1E1 } };

#define SIDBMBO_CODE { .name = "SidBmbo (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x2400), \
	.blocks = sidbmbo_blocks, .nblocks = (int)(sizeof sidbmbo_blocks / sizeof *sidbmbo_blocks), \
	.data = sidbmbo_data, .ndata = (int)(sizeof sidbmbo_data / sizeof *sidbmbo_data), \
	.calls = sidbmbo_calls, .ncalls = (int)(sizeof sidbmbo_calls / sizeof *sidbmbo_calls), \
	.words = sidbmbo_words, .nwords = (int)(sizeof sidbmbo_words / sizeof *sidbmbo_words), \
	.imms = sidbmbo_imms, .nimms = (int)(sizeof sidbmbo_imms / sizeof *sidbmbo_imms), \
	.numbers = sidbmbo_numbers, .nnumbers = (int)(sizeof sidbmbo_numbers / sizeof *sidbmbo_numbers), \
	.types = sidbmbo_types, .ntypes = (int)(sizeof sidbmbo_types / sizeof *sidbmbo_types), \
	.sound_calls = sidbmbo_sound_calls, .nsound_calls = (int)(sizeof sidbmbo_sound_calls / sizeof *sidbmbo_sound_calls), \
	.sprites = sidbmbo_sprites, .nsprites = (int)(sizeof sidbmbo_sprites / sizeof *sidbmbo_sprites) }
/* ---- Spreads: BN4's attack 0x1e (080EC761) as BN6's 0xd0; its chips 19 (588), 20 (589), 21 (590), 22 (591), 23 (592), 24 (593), 192 (594), 321 (606), 322 (607) ---- */
/* MegaMan's state 0x1e (080EC760-080EC842), the family of its chips' records: moved */
/* AquaSoul's power attack 0x23 (0800CF42), which returns the family: copied with it */
/* its table 080CD524's kind 10: sprite 3:0x19 in BN4, 0x72 in BN6 (copied) */
/* its table 080CD524's kind 6: sprite 3:0xd in BN4, 0x73 in BN6 (copied) */
/* its table 080CD524's kind 14: sprite 3:0x1c in BN4, 0x74 in BN6 (copied) */
/* its table 080CD524's kind 50: sprite 3:0x19 in BN4, 0x72 in BN6 (copied) */
/* its table 080CD524's kind 12: sprite 3:0x1e in BN4, 0x75 in BN6 (copied) */
/* its table 080CD524's kind 35: sprite 3:0x39 in BN4, 0x76 in BN6 (copied) */
/* its table 080CD524's kind 36: sprite 3:0x39 in BN4, 0x76 in BN6 (copied) */
/* its table 080CD524's kind 37: sprite 3:0x39 in BN4, 0x76 in BN6 (copied) */
/* its table 080CD524's kind 47: sprite 3:0x2 in BN4, 0x77 in BN6 (copied) */
/* its table 080CD524's kind 44: sprite 3:0x45 in BN4, 0x78 in BN6 (copied) */
/* its table 080CD524's kind 49: sprite 3:0x1d in BN4, 0x79 in BN6 (copied) */
/* its table 080CD524's kind 17: sprite 3:0x2 in BN4, 0x77 in BN6 (copied) */
/* its table 080CD524's kind 29: sprite 3:0x36 in BN4, 0x7a in BN6 (copied) */
/* its table 080CD524's kind 5: sprite 3:0x4 in BN4, 0x7b in BN6 (copied) */
/* its table 080CD524's kind 15: sprite 3:0x16 in BN4, 0x7c in BN6 (copied) */
/* its table 080CD524's kind 24: sprite 3:0x29 in BN4, 0x7d in BN6 (copied) */
/* its table 080CD524's kind 25: sprite 3:0x29 in BN4, 0x7d in BN6 (copied) */
/* its table 080CD524's kind 26: sprite 3:0x29 in BN4, 0x7d in BN6 (copied) */
/* its table 080CD524's kind 27: sprite 3:0x29 in BN4, 0x7d in BN6 (copied) */
/* its table 080CD524's kind 4: sprite 3:0x2 in BN4, 0x77 in BN6 (copied) */
/* its table 080CD524's kind 42: sprite 3:0x2 in BN4, 0x77 in BN6 (copied) */
/* its table 080CD524's kind 31: sprite 3:0x3b in BN4, 0x7e in BN6 (copied) */
/* its table 080CD524's kind 32: sprite 3:0x3b in BN4, 0x7e in BN6 (copied) */
/* its table 080CD524's kind 33: sprite 3:0x3b in BN4, 0x7e in BN6 (copied) */
/* its table 080CD524's kind 34: sprite 3:0x3b in BN4, 0x7e in BN6 (copied) */
/* its table 080CD524's kind 48: sprite 3:0x1 in BN4, 0x7f in BN6 (copied) */
/* its table 080CD524's kind 16: sprite 3:0x6 in BN4, 0x80 in BN6 (copied) */
/* its table 080CD524's kind 46: sprite 3:0x43 in BN4, 0x81 in BN6 (copied) */
/* its effect 0x25 (its table 080CF3DC's): BN6's 0xca, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x9f (its table 080CF3DC's): BN4's song at slot 0x3d, the families' slot for it (FAMILY_SLOTS) */
/* its effect 0x29 (its table 080CF3DC's): BN6's 0xc9, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xbc (its table 080CF3DC's): BN4's song at slot 0x3f, the families' slot for it (FAMILY_SLOTS) */
/* its effect 0x6a (its table 080CF3DC's): BN6's 0xc8, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x64 (its table 080CF3DC's): BN6's 0xc7, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x8d (its table 080CF3DC's kind 0xf): BN4's song at the grown table's slot 0x200, made r0 by the site's shim where the row gives its own byte */
/* its sound 0x8d (080EC7DE): BN4's song copied into the grown song table's slot 0x200, on BN4's player 17 */
/* its chip 18 has no row of the registry (the run's by name, or none) */
/* its chip 192 is a dark chip of BN4's (row 594): a battle it is used in costs 20 max HP */
/* its chip 321 (id 606) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 322 (id 607) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock spreads_blocks[] = {
	{ 0x080EC760, 0x080EC842, XC4_CODE + 0x1270, 0x6A2FF2DDu },
	{ 0x080CD5F8, 0x080CD728, XC4_CODE + 0x1360, 0x0069BF7Du },
	{ 0x080CF420, 0x080CF5B8, XC4_CODE + 0x1490, 0x701B9ED2u },
	{ 0x080CD524, 0x080CD5F8, XC4_CODE + 0x1630, 0x40F51A6Du },
	{ 0x080CF3DC, 0x080CF420, XC4_CODE + 0x1710, 0x148921CFu },
	{ 0x0800CF42, 0x0800CF62, XC4_CODE + 0x1762, 0x31E09036u },
};
static const XvData spreads_data[] = {
	{ 0x080EC772, 0x080EC774, XV_RAW },
	{ 0x080EC774, 0x080EC778, XV_POOL },
	{ 0x080EC778, 0x080EC780, XV_TABLE },
	{ 0x080EC808, 0x080EC814, XV_POOL },
	{ 0x080EC814, 0x080EC820, XV_RAW },
	{ 0x080CD606, 0x080CD608, XV_RAW },
	{ 0x080CD608, 0x080CD60C, XV_POOL },
	{ 0x080CD60C, 0x080CD618, XV_TABLE },
	{ 0x080CD708, 0x080CD720, XV_RAW },
	{ 0x080CD720, 0x080CD728, XV_POOL },
	{ 0x080CF42E, 0x080CF430, XV_RAW },
	{ 0x080CF430, 0x080CF434, XV_POOL },
	{ 0x080CF434, 0x080CF440, XV_TABLE },
	{ 0x080CF4C2, 0x080CF4D4, XV_RAW },
	{ 0x080CF4D4, 0x080CF4D8, XV_POOL },
	{ 0x080CF4D8, 0x080CF4E0, XV_TABLE },
	{ 0x080CF51A, 0x080CF51C, XV_RAW },
	{ 0x080CF51C, 0x080CF520, XV_POOL },
	{ 0x080CF520, 0x080CF528, XV_TABLE },
	{ 0x080CF5B4, 0x080CF5B8, XV_POOL },
	{ 0x080CD524, 0x080CD5F8, XV_RAW },
	{ 0x080CF3DC, 0x080CF420, XV_RAW },
};
static const XvPair spreads_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* search, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* search, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* search, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FD0, 0x08002F7E },   /* search, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x0801288C, 0x08019F8C },   /* project:project:chips, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012ED0, 0x0801A082 },   /* project:melody, DIFF (audited) */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801457E, 0x0801BD3C },   /* search, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair spreads_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm spreads_imms[] = {
	{ 0x0800CF5E, THUMB_MOVS, 0, 0, 0x1E, 0xD0 },   /* AquaSoul's power attack 0x23: the family it returns, BN4's 0x1e, BN6's grown 0xd0 */
	{ 0x080CF492, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CF546, THUMB_LDRB, 0, 7, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080CF548, THUMB_LDRB, 1, 7, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080CF58E, THUMB_LDRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CF5A6, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EC764, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EC788, THUMB_MOVS, 0, 0, 0xE, 0xB },   /* MegaMan's animation as he fires a spread chip: BN4's 0x0E, BN6's 0x0B of its own sprite of him (BN6's twin family 0x25 sets it at 0x080EDF14, through 0x0800F2B6, which stores it and 0xFF as BN4's state does) */
	{ 0x080EC796, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the battle NaviStats' Navi, 0 MegaMan (his arm's animation by it): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI) */
};
static const XvType spreads_types[] = {
	{ 3, 0x02, XV_TYPE_MOVED4, 0x02 },   /* BN4's third-kind 0x2, moved, the chips' page */
	{ 3, 0x12, XV_TYPE_MOVED4, 0x12 },   /* BN4's third-kind 0x12, moved, the chips' page */
};
static const XvSprite spreads_sprites[] = {
	{ 3, 0x19, 3, 0x72, XC4_ROOM_ROW(12), 0x3600 },   /* BN4's 3:0x19, the room's row 12 */
	{ 3, 0x0D, 3, 0x73, XC4_ROOM_ROW(13), 0x2400 },   /* BN4's 3:0xd, the room's row 13 */
	{ 3, 0x1C, 3, 0x74, XC4_ROOM_ROW(14), 0x2700 },   /* BN4's 3:0x1c, the room's row 14 */
	{ 3, 0x1E, 3, 0x75, XC4_ROOM_ROW(15), 0x1900 },   /* BN4's 3:0x1e, the room's row 15 */
	{ 3, 0x39, 3, 0x76, XC4_ROOM_ROW(16), 0x1B00 },   /* BN4's 3:0x39, the room's row 16 */
	{ 3, 0x02, 3, 0x77, XC4_ROOM_ROW(17), 0xF00 },   /* BN4's 3:0x2, the room's row 17 */
	{ 3, 0x45, 3, 0x78, XC4_ROOM_ROW(18), 0x1500 },   /* BN4's 3:0x45, the room's row 18 */
	{ 3, 0x1D, 3, 0x79, XC4_ROOM_ROW(19), 0x2500 },   /* BN4's 3:0x1d, the room's row 19 */
	{ 3, 0x36, 3, 0x7A, XC4_ROOM_ROW(20), 0x300 },   /* BN4's 3:0x36, the room's row 20 */
	{ 3, 0x04, 3, 0x7B, XC4_ROOM_ROW(21), 0xF00 },   /* BN4's 3:0x4, the room's row 21 */
	{ 3, 0x16, 3, 0x7C, XC4_ROOM_ROW(22), 0x1B00 },   /* BN4's 3:0x16, the room's row 22 */
	{ 3, 0x29, 3, 0x7D, XC4_ROOM_ROW(23), 0x2100 },   /* BN4's 3:0x29, the room's row 23 */
	{ 3, 0x3B, 3, 0x7E, XC4_ROOM_ROW(24), 0x1700 },   /* BN4's 3:0x3b, the room's row 24 */
	{ 3, 0x01, 3, 0x7F, XC4_ROOM_ROW(25), 0x5800 },   /* BN4's 3:0x1, the room's row 25 */
	{ 3, 0x06, 3, 0x80, XC4_ROOM_ROW(26), 0x1000 },   /* BN4's 3:0x6, the room's row 26 */
	{ 3, 0x43, 3, 0x81, XC4_ROOM_ROW(27), 0x1C00 },   /* BN4's 3:0x43, the room's row 27 */
	{ 3, 0x1A, 4, 0x9C, XC4_ROOM_ROW(28), 0x1100 },   /* BN4's 3:0x1a, the room's row 28 */
	{ 5, 0x11, 5, 0xEA, XC4_ROOM_ROW(29), 0x2F00 },   /* BN4's 5:0x11, the room's row 29 */
	{ 5, 0x0F, 5, 0xE9, XC4_ROOM_ROW(30), 0xA00 },   /* BN4's 5:0xf, the room's row 30 */
	{ 5, 0x04, 5, 0xE8, XC4_ROOM_ROW(31), 0xE00 },   /* BN4's 5:0x4, the room's row 31 */
};
static const XvId spreads_effects[] = { { 0x25, 0xCA }, { 0x29, 0xC9 }, { 0x6A, 0xC8 }, { 0x64, 0xC7 } };
static const XvByte spreads_bytes[] = {
	{ 0x080CD54D, 0x19, 0x72 },   /* its table's kind 10: list 3 0x19 in BN4, 0x72 in BN6 (copied) */
	{ 0x080CD53D, 0x0D, 0x73 },   /* its table's kind 6: list 3 0xd in BN4, 0x73 in BN6 (copied) */
	{ 0x080CD55D, 0x1C, 0x74 },   /* its table's kind 14: list 3 0x1c in BN4, 0x74 in BN6 (copied) */
	{ 0x080CD5ED, 0x19, 0x72 },   /* its table's kind 50: list 3 0x19 in BN4, 0x72 in BN6 (copied) */
	{ 0x080CD555, 0x1E, 0x75 },   /* its table's kind 12: list 3 0x1e in BN4, 0x75 in BN6 (copied) */
	{ 0x080CD5B1, 0x39, 0x76 },   /* its table's kind 35: list 3 0x39 in BN4, 0x76 in BN6 (copied) */
	{ 0x080CD5B5, 0x39, 0x76 },   /* its table's kind 36: list 3 0x39 in BN4, 0x76 in BN6 (copied) */
	{ 0x080CD5B9, 0x39, 0x76 },   /* its table's kind 37: list 3 0x39 in BN4, 0x76 in BN6 (copied) */
	{ 0x080CD5E1, 0x02, 0x77 },   /* its table's kind 47: list 3 0x2 in BN4, 0x77 in BN6 (copied) */
	{ 0x080CD5D5, 0x45, 0x78 },   /* its table's kind 44: list 3 0x45 in BN4, 0x78 in BN6 (copied) */
	{ 0x080CD5E9, 0x1D, 0x79 },   /* its table's kind 49: list 3 0x1d in BN4, 0x79 in BN6 (copied) */
	{ 0x080CD569, 0x02, 0x77 },   /* its table's kind 17: list 3 0x2 in BN4, 0x77 in BN6 (copied) */
	{ 0x080CD599, 0x36, 0x7A },   /* its table's kind 29: list 3 0x36 in BN4, 0x7a in BN6 (copied) */
	{ 0x080CD539, 0x04, 0x7B },   /* its table's kind 5: list 3 0x4 in BN4, 0x7b in BN6 (copied) */
	{ 0x080CD561, 0x16, 0x7C },   /* its table's kind 15: list 3 0x16 in BN4, 0x7c in BN6 (copied) */
	{ 0x080CD585, 0x29, 0x7D },   /* its table's kind 24: list 3 0x29 in BN4, 0x7d in BN6 (copied) */
	{ 0x080CD589, 0x29, 0x7D },   /* its table's kind 25: list 3 0x29 in BN4, 0x7d in BN6 (copied) */
	{ 0x080CD58D, 0x29, 0x7D },   /* its table's kind 26: list 3 0x29 in BN4, 0x7d in BN6 (copied) */
	{ 0x080CD591, 0x29, 0x7D },   /* its table's kind 27: list 3 0x29 in BN4, 0x7d in BN6 (copied) */
	{ 0x080CD535, 0x02, 0x77 },   /* its table's kind 4: list 3 0x2 in BN4, 0x77 in BN6 (copied) */
	{ 0x080CD5CD, 0x02, 0x77 },   /* its table's kind 42: list 3 0x2 in BN4, 0x77 in BN6 (copied) */
	{ 0x080CD5A1, 0x3B, 0x7E },   /* its table's kind 31: list 3 0x3b in BN4, 0x7e in BN6 (copied) */
	{ 0x080CD5A5, 0x3B, 0x7E },   /* its table's kind 32: list 3 0x3b in BN4, 0x7e in BN6 (copied) */
	{ 0x080CD5A9, 0x3B, 0x7E },   /* its table's kind 33: list 3 0x3b in BN4, 0x7e in BN6 (copied) */
	{ 0x080CD5AD, 0x3B, 0x7E },   /* its table's kind 34: list 3 0x3b in BN4, 0x7e in BN6 (copied) */
	{ 0x080CD5E5, 0x01, 0x7F },   /* its table's kind 48: list 3 0x1 in BN4, 0x7f in BN6 (copied) */
	{ 0x080CD565, 0x06, 0x80 },   /* its table's kind 16: list 3 0x6 in BN4, 0x80 in BN6 (copied) */
	{ 0x080CD59D, 0x19, 0x4D },   /* its table's kind 30: bass's battle sprite, loaded at its Navi chip's seat */
	{ 0x080CD5DD, 0x43, 0x81 },   /* its table's kind 46: list 3 0x43 in BN4, 0x81 in BN6 (copied) */
	{ 0x080CF3EE, 0x25, 0xCA },   /* its table's kind 0x4's effect: 0x25 in BN4, 0xca in BN6 (moved) */
	{ 0x080CF3EF, 0x9F, 0x3D },   /* its table's kind 0x4's sound: BN4's 0x9f at BN6's slot 0x3d */
	{ 0x080CF3F2, 0x25, 0xCA },   /* its table's kind 0x5's effect: 0x25 in BN4, 0xca in BN6 (moved) */
	{ 0x080CF3F3, 0x9F, 0x3D },   /* its table's kind 0x5's sound: BN4's 0x9f at BN6's slot 0x3d */
	{ 0x080CF3F6, 0x25, 0xCA },   /* its table's kind 0x6's effect: 0x25 in BN4, 0xca in BN6 (moved) */
	{ 0x080CF3F7, 0x9F, 0x3D },   /* its table's kind 0x6's sound: BN4's 0x9f at BN6's slot 0x3d */
	{ 0x080CF3FA, 0x25, 0xCA },   /* its table's kind 0x7's effect: 0x25 in BN4, 0xca in BN6 (moved) */
	{ 0x080CF3FB, 0x9F, 0x3D },   /* its table's kind 0x7's sound: BN4's 0x9f at BN6's slot 0x3d */
	{ 0x080CF3FE, 0x29, 0xC9 },   /* its table's kind 0x8's effect: 0x29 in BN4, 0xc9 in BN6 (moved) */
	{ 0x080CF3FF, 0xBC, 0x3F },   /* its table's kind 0x8's sound: BN4's 0xbc at BN6's slot 0x3f */
	{ 0x080CF402, 0x29, 0xC9 },   /* its table's kind 0x9's effect: 0x29 in BN4, 0xc9 in BN6 (moved) */
	{ 0x080CF403, 0xBC, 0x3F },   /* its table's kind 0x9's sound: BN4's 0xbc at BN6's slot 0x3f */
	{ 0x080CF406, 0x29, 0xC9 },   /* its table's kind 0xa's effect: 0x29 in BN4, 0xc9 in BN6 (moved) */
	{ 0x080CF407, 0xBC, 0x3F },   /* its table's kind 0xa's sound: BN4's 0xbc at BN6's slot 0x3f */
	{ 0x080CF40A, 0x29, 0xC9 },   /* its table's kind 0xb's effect: 0x29 in BN4, 0xc9 in BN6 (moved) */
	{ 0x080CF40B, 0xBC, 0x3F },   /* its table's kind 0xb's sound: BN4's 0xbc at BN6's slot 0x3f */
	{ 0x080CF412, 0x25, 0xCA },   /* its table's kind 0xd's effect: 0x25 in BN4, 0xca in BN6 (moved) */
	{ 0x080CF413, 0x9F, 0x3D },   /* its table's kind 0xd's sound: BN4's 0x9f at BN6's slot 0x3d */
	{ 0x080CF416, 0x6A, 0xC8 },   /* its table's kind 0xe's effect: 0x6a in BN4, 0xc8 in BN6 (moved) */
	{ 0x080CF41A, 0x64, 0xC7 },   /* its table's kind 0xf's effect: 0x64 in BN4, 0xc7 in BN6 (moved) */
};
static const XvSoundCall spreads_sound_calls[] = {
	{ 0x080CF56A, 0x200, false, 0x8D },   /* its table 080CF3DC's kind 0xf's sound 0x8d: BN4's song at the grown table's slot 0x200, where r0 holds it */
	{ 0x080EC7DE, 0x200 },   /* its sound 0x8d: BN4's song at the grown table's slot 0x200 */
};
static const XcSong spreads_songs[] = { { 0x9F, 0x3D }, { 0xBC, 0x3F }, { 0x8D, 0x200 } };

#define SPREADS_CODE { .name = "Spreads (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x2800), \
	.blocks = spreads_blocks, .nblocks = (int)(sizeof spreads_blocks / sizeof *spreads_blocks), \
	.data = spreads_data, .ndata = (int)(sizeof spreads_data / sizeof *spreads_data), \
	.calls = spreads_calls, .ncalls = (int)(sizeof spreads_calls / sizeof *spreads_calls), \
	.words = spreads_words, .nwords = (int)(sizeof spreads_words / sizeof *spreads_words), \
	.imms = spreads_imms, .nimms = (int)(sizeof spreads_imms / sizeof *spreads_imms), \
	.types = spreads_types, .ntypes = (int)(sizeof spreads_types / sizeof *spreads_types), \
	.sound_calls = spreads_sound_calls, .nsound_calls = (int)(sizeof spreads_sound_calls / sizeof *spreads_sound_calls), \
	.sprites = spreads_sprites, .nsprites = (int)(sizeof spreads_sprites / sizeof *spreads_sprites), \
	.effects = spreads_effects, .neffects = (int)(sizeof spreads_effects / sizeof *spreads_effects), \
	.bytes = spreads_bytes, .nbytes = (int)(sizeof spreads_bytes / sizeof *spreads_bytes) }
/* ---- FlmLine: BN4's attack 0x22 (080ECAAF) as BN6's 0xd1; its chips 12 (595), 13 (596), 14 (597), 329 (608), 330 (609), 331 (610) ---- */
/* MegaMan's state 0x22 (080ECAAE-080ECB74), the family of its chips' records: moved */
/* its third-kind 0x19 (080CFF80-080D014E), spawned through 080D00D8: no BN6 type proved its twin, moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 4:0xa (080CFFB2): BN6's 4:0x9b, copied */
/* its sound 0x9d: BN4's song at slot 0x36, the families' slot for it (FAMILY_SLOTS) */
/* its chip 329 (id 608) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 330 (id 609) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 331 (id 610) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock flmline_blocks[] = {
	{ 0x080ECAAE, 0x080ECB74, XC4_CODE + 0x1792, 0xACD55EB9u },
	{ 0x080CFF80, 0x080D014E, XC4_CODE + 0x1860, 0x12544EF6u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x1A30, 0x6FFE1431u },
};
static const XvData flmline_data[] = {
	{ 0x080ECAC0, 0x080ECAC4, XV_POOL },
	{ 0x080ECAC4, 0x080ECACC, XV_TABLE },
	{ 0x080CFF92, 0x080CFF94, XV_RAW },
	{ 0x080CFF94, 0x080CFF98, XV_POOL },
	{ 0x080CFF98, 0x080CFFA4, XV_TABLE },
	{ 0x080D002E, 0x080D0030, XV_RAW },
	{ 0x080D0030, 0x080D0034, XV_POOL },
	{ 0x080D0034, 0x080D0040, XV_TABLE },
	{ 0x080D013A, 0x080D014E, XV_RAW },
};
static const XvPair flmline_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
};
static const XvPair flmline_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm flmline_imms[] = {
	{ 0x080CFFAE, THUMB_MOVS, 2, 0, 0xA, 0x9B },   /* its object's sprite: list 4 0xa in BN4, 0x9b in BN6 (copied) */
	{ 0x080CFFF8, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's slot 0x36, a BN4 family's too */
	{ 0x080D0014, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D00CC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080ECAB2, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080ECAD4, THUMB_MOVS, 0, 0, 0xD, 0xA },   /* MegaMan's animation as he readies FlmLine: BN4's 0x0D, BN6's 0x0A of its own sprite of him (one frame of 2 in each art) */
	{ 0x080ECAEA, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the battle NaviStats' Navi, 0 MegaMan (his arm's animation by it): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI) */
	{ 0x080ECB14, THUMB_MOVS, 0, 0, 0x11, 0xD },   /* MegaMan's animation as he fires FlmLine: BN4's 0x11, BN6's 0x0D of its own sprite of him (frames of 3 and 2 in each art) */
};
static const XvType flmline_types[] = {
	{ 3, 0x19, XV_TYPE_MOVED4, 0x19 },   /* BN4's third-kind 0x19, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite flmline_sprites[] = {
	{ 4, 0x0A, 4, 0x9B, XC4_ROOM_ROW(32), 0x1F00 },   /* BN4's 4:0xa, the room's row 32 */
};
static const XcSong flmline_songs[] = { { 0x9D, 0x36 } };

#define FLMLINE_CODE { .name = "FlmLine (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x2C00), \
	.blocks = flmline_blocks, .nblocks = (int)(sizeof flmline_blocks / sizeof *flmline_blocks), \
	.data = flmline_data, .ndata = (int)(sizeof flmline_data / sizeof *flmline_data), \
	.calls = flmline_calls, .ncalls = (int)(sizeof flmline_calls / sizeof *flmline_calls), \
	.words = flmline_words, .nwords = (int)(sizeof flmline_words / sizeof *flmline_words), \
	.imms = flmline_imms, .nimms = (int)(sizeof flmline_imms / sizeof *flmline_imms), \
	.types = flmline_types, .ntypes = (int)(sizeof flmline_types / sizeof *flmline_types), \
	.sprites = flmline_sprites, .nsprites = (int)(sizeof flmline_sprites / sizeof *flmline_sprites) }
/* ---- Thunder: BN4's attack 0x26 (080ECE15) as BN6's 0xd6; its chips 57 (647), 58 (648), 59 (649) ---- */
/* MegaMan's state 0x26 (080ECE14-080ECEAE), the family of its chips' records: moved */
/* its sprite 4:0x11 (080D2048): BN6's 4:0x9a, copied */
/* its sound 0xad (080D20B0): BN4's song copied into the grown song table's slot 0x201, on BN4's player 26 */

static const XvBlock thunder_blocks[] = {
	{ 0x080ECE14, 0x080ECEAE, XC4_CODE + 0x1A60, 0x9EFCA62Au },
	{ 0x080D2000, 0x080D2224, XC4_CODE + 0x1B00, 0xC7652602u },
};
static const XvData thunder_data[] = {
	{ 0x080ECE26, 0x080ECE28, XV_RAW },
	{ 0x080ECE28, 0x080ECE2C, XV_POOL },
	{ 0x080ECE2C, 0x080ECE34, XV_TABLE },
	{ 0x080D2012, 0x080D2014, XV_RAW },
	{ 0x080D2014, 0x080D2018, XV_POOL },
	{ 0x080D2018, 0x080D2024, XV_TABLE },
	{ 0x080D210A, 0x080D210C, XV_RAW },
	{ 0x080D210C, 0x080D2110, XV_POOL },
	{ 0x080D2110, 0x080D2114, XV_TABLE },
	{ 0x080D2114, 0x080D2118, XV_POOL },
	{ 0x080D21CC, 0x080D21D4, XV_POOL },
	{ 0x080D221C, 0x080D2224, XV_POOL },
};
static const XvPair thunder_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
};
static const XvPair thunder_words[] = {
};
static const XvImm thunder_imms[] = {
	{ 0x080D2044, THUMB_MOVS, 2, 0, 0x11, 0x9A },   /* its object's sprite: list 4 0x11 in BN4, 0x9a in BN6 (copied) */
	{ 0x080D20DE, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D216A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080ECE18, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080ECE3C, THUMB_MOVS, 0, 0, 0x12, 0xE },   /* MegaMan's animation as he throws Thunder: BN4's 0x12, BN6's 0x0E of its own sprite of him (frames of 1, 2, 2 and 3 in each art) */
};
static const XvNumber thunder_numbers[] = {
	{ 0x080D221C, 0x04000000, 0x04000000 },   /* a panel's flag, the thunder's search for its target by its side (BN4 0x080D21E8 after its panel's flags, 0x08009A86; BN6's own thunder tests the same bit, 0x080CAE60) */
	{ 0x080D2220, 0x08000000, 0x08000000 },   /* ... the other side's (BN4 0x080D2208; BN6's 0x080CAE66) */
};
static const XvType thunder_types[] = {
	{ 3, 0x2A, XV_TYPE_MOVED4, 0x2A },   /* BN4's third-kind 0x2a, moved, the chips' page */
};
static const XvSprite thunder_sprites[] = {
	{ 4, 0x11, 4, 0x9A, XC4_ROOM_ROW(33), 0xB00 },   /* BN4's 4:0x11, the room's row 33 */
};
static const XvSoundCall thunder_sound_calls[] = {
	{ 0x080D20B0, 0x201 },   /* its sound 0xad: BN4's song at the grown table's slot 0x201 */
};
static const XcSong thunder_songs[] = { { 0xAD, 0x201 } };

#define THUNDER_CODE { .name = "Thunder (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x3000), \
	.blocks = thunder_blocks, .nblocks = (int)(sizeof thunder_blocks / sizeof *thunder_blocks), \
	.data = thunder_data, .ndata = (int)(sizeof thunder_data / sizeof *thunder_data), \
	.calls = thunder_calls, .ncalls = (int)(sizeof thunder_calls / sizeof *thunder_calls), \
	.words = thunder_words, .nwords = (int)(sizeof thunder_words / sizeof *thunder_words), \
	.imms = thunder_imms, .nimms = (int)(sizeof thunder_imms / sizeof *thunder_imms), \
	.numbers = thunder_numbers, .nnumbers = (int)(sizeof thunder_numbers / sizeof *thunder_numbers), \
	.types = thunder_types, .ntypes = (int)(sizeof thunder_types / sizeof *thunder_types), \
	.sound_calls = thunder_sound_calls, .nsound_calls = (int)(sizeof thunder_sound_calls / sizeof *thunder_sound_calls), \
	.sprites = thunder_sprites, .nsprites = (int)(sizeof thunder_sprites / sizeof *thunder_sprites) }
/* ---- TwnFng: BN4's attack 0x34 (080ED4C7) as BN6's 0xd3; its chips 69 (656), 70 (657), 71 (658), 335 (614), 336 (615), 337 (616) ---- */
/* MegaMan's state 0x34 (080ED4C6-080ED572), the family of its chips' records: moved */
/* its sprite 4:0x27 (080D79EC): BN6's 4:0x99, copied */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xa6: BN4's song at slot 0x38, the families' slot for it (FAMILY_SLOTS) */
/* its chip 335 (id 614) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 336 (id 615) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 337 (id 616) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock twnfng_blocks[] = {
	{ 0x080ED4C6, 0x080ED572, XC4_CODE + 0x1D32, 0x5BDE5F2Cu },
	{ 0x080D79B8, 0x080D7B64, XC4_CODE + 0x1DE0, 0x709BC9C5u },
};
static const XvData twnfng_data[] = {
	{ 0x080ED4D8, 0x080ED4DC, XV_POOL },
	{ 0x080ED4DC, 0x080ED4E8, XV_TABLE },
	{ 0x080D79CA, 0x080D79CC, XV_RAW },
	{ 0x080D79CC, 0x080D79D0, XV_POOL },
	{ 0x080D79D0, 0x080D79DC, XV_TABLE },
	{ 0x080D7AA0, 0x080D7AA4, XV_POOL },
	{ 0x080D7AA4, 0x080D7AAC, XV_TABLE },
	{ 0x080D7B5A, 0x080D7B5C, XV_RAW },
	{ 0x080D7B5C, 0x080D7B64, XV_POOL },
};
static const XvPair twnfng_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012ED0, 0x0801A082 },   /* project:melody, DIFF (audited) */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair twnfng_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm twnfng_imms[] = {
	{ 0x080D79E8, THUMB_MOVS, 2, 0, 0x27, 0x99 },   /* its object's sprite: list 4 0x27 in BN4, 0x99 in BN6 (copied) */
	{ 0x080D7A54, THUMB_MOVS, 0, 0, 0xA6, 0x38 },   /* its sound 0xa6: BN4's copied into BN6's slot 0x38, a BN4 family's too */
	{ 0x080D7A8C, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D7AB0, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D7B0C, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D7B50, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080ED4CA, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080ED4EA, THUMB_MOVS, 0, 0, 0x12, 0xE },   /* MegaMan's animation as he throws TwnFng: BN4's 0x12, BN6's 0x0E of its own sprite of him (frames of 1, 2, 2 and 3 in each art) */
};
static const XvType twnfng_types[] = {
	{ 3, 0x51, XV_TYPE_MOVED4, 0x51 },   /* BN4's third-kind 0x51, moved, the chips' page */
};
static const XvSprite twnfng_sprites[] = {
	{ 4, 0x27, 4, 0x99, XC4_ROOM_ROW(34), 0x300 },   /* BN4's 4:0x27, the room's row 34 */
};
static const XcSong twnfng_songs[] = { { 0xA6, 0x38 } };

#define TWNFNG_CODE { .name = "TwnFng (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x3400), \
	.blocks = twnfng_blocks, .nblocks = (int)(sizeof twnfng_blocks / sizeof *twnfng_blocks), \
	.data = twnfng_data, .ndata = (int)(sizeof twnfng_data / sizeof *twnfng_data), \
	.calls = twnfng_calls, .ncalls = (int)(sizeof twnfng_calls / sizeof *twnfng_calls), \
	.words = twnfng_words, .nwords = (int)(sizeof twnfng_words / sizeof *twnfng_words), \
	.imms = twnfng_imms, .nimms = (int)(sizeof twnfng_imms / sizeof *twnfng_imms), \
	.types = twnfng_types, .ntypes = (int)(sizeof twnfng_types / sizeof *twnfng_types), \
	.sprites = twnfng_sprites, .nsprites = (int)(sizeof twnfng_sprites / sizeof *twnfng_sprites) }
/* ---- MagBolt: BN4's attack 0x59 (080EE013) as BN6's 0xd5; its chips 35 (642), 36 (643), 37 (644), 341 (620), 342 (621), 343 (622) ---- */
/* MegaMan's state 0x59 (080EE012-080EE1A2), the family of its chips' records: moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sound 0xb9 (080EE0E0, 080EE100): BN4's song copied into the grown song table's slot 0x203, on BN4's player 16 */
/* its sound 0xf8 (080EE0DA): BN4's song copied into the grown song table's slot 0x202, on BN4's player 8 */
/* 08012DAA: its call to 0800AF90 (bn4_twins.SIDED): its left and right by the object's side, BN6's way */
/* its chip 341 (id 620) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 342 (id 621) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 343 (id 622) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock magbolt_blocks[] = {
	{ 0x080EE012, 0x080EE1A2, XC4_CODE + 0x1F92, 0x29ED9811u },
	{ 0x080DBCA0, 0x080DBD94, XC4_CODE + 0x2130, 0x1B22F5D9u },
	{ 0x0800AF90, 0x0800AFB0, XC4_CODE + 0x2230, 0x268EACF4u },
	{ 0x08012D9A, 0x08012DB2, XC4_CODE + 0x2252, 0xCE602857u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x2270, 0x6FFE1431u },
};
static const XvData magbolt_data[] = {
	{ 0x080EE024, 0x080EE028, XV_POOL },
	{ 0x080EE028, 0x080EE034, XV_TABLE },
	{ 0x080EE13E, 0x080EE140, XV_RAW },
	{ 0x080EE140, 0x080EE148, XV_POOL },
	{ 0x080EE148, 0x080EE16C, XV_RAW },
	{ 0x080DBCAE, 0x080DBCB0, XV_RAW },
	{ 0x080DBCB0, 0x080DBCB4, XV_POOL },
	{ 0x080DBCB4, 0x080DBCC0, XV_TABLE },
};
static const XvPair magbolt_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x08012886, 0x08019F86 },   /* project:fireman, LAYOUT */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
};
static const XvPair magbolt_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm magbolt_imms[] = {
	{ 0x08012D9E, THUMB_LDRB, 2, 4, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x08012DA0, THUMB_LDRB, 3, 4, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x08012DA4, THUMB_STRB, 0, 4, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x08012DA8, THUMB_STRB, 1, 4, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x08012DAE, THUMB_STRB, 0, 4, 0xA, 0xC },   /* collision data +0xa in BN4, +0xc in BN6 */
	{ 0x080DBCD2, THUMB_MOVS, 3, 0, 0x3, 0x43 },   /* its hit's bits (the collision setup's r3): with the pull's push bit, struck and pushed is bit 0x01 in BN4 (BN4_STRUCK_PUSHED), bit 0x40 in BN6 (BN6_STRUCK_PUSHED) */
	{ 0x080DBD12, THUMB_LDR, 0, 2, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DBD86, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EE016, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EE044, THUMB_MOVS, 0, 0, 0xD, 0xA },   /* MegaMan's animation as he holds MagBolt out: BN4's 0x0D, BN6's 0x0A of its own sprite of him (one frame of 2 in each art) */
	{ 0x080EE052, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the battle NaviStats' Navi, 0 MegaMan (his arm's animation by it): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI) */
};
static const XvType magbolt_types[] = {
	{ 3, 0x75, XV_TYPE_MOVED4, 0x75 },   /* BN4's third-kind 0x75, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const uint32_t magbolt_sides[] = {
	0x08012DAA,   /* its call to 0800AF90 (bn4_twins.SIDED): its left and right by the object's side, BN6's way */
};
static const XvSoundCall magbolt_sound_calls[] = {
	{ 0x080EE0E0, 0x203 },   /* its sound 0xb9: BN4's song at the grown table's slot 0x203 */
	{ 0x080EE100, 0x203 },   /* its sound 0xb9: BN4's song at the grown table's slot 0x203 */
	{ 0x080EE0DA, 0x202 },   /* its sound 0xf8: BN4's song at the grown table's slot 0x202 */
};
static const XcSong magbolt_songs[] = { { 0xB9, 0x203 }, { 0xF8, 0x202 } };

#define MAGBOLT_CODE { .name = "MagBolt (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x3800), \
	.blocks = magbolt_blocks, .nblocks = (int)(sizeof magbolt_blocks / sizeof *magbolt_blocks), \
	.data = magbolt_data, .ndata = (int)(sizeof magbolt_data / sizeof *magbolt_data), \
	.calls = magbolt_calls, .ncalls = (int)(sizeof magbolt_calls / sizeof *magbolt_calls), \
	.words = magbolt_words, .nwords = (int)(sizeof magbolt_words / sizeof *magbolt_words), \
	.imms = magbolt_imms, .nimms = (int)(sizeof magbolt_imms / sizeof *magbolt_imms), \
	.types = magbolt_types, .ntypes = (int)(sizeof magbolt_types / sizeof *magbolt_types), \
	.sides = magbolt_sides, .nsides = (int)(sizeof magbolt_sides / sizeof *magbolt_sides), \
	.sound_calls = magbolt_sound_calls, .nsound_calls = (int)(sizeof magbolt_sound_calls / sizeof *magbolt_sound_calls) }
/* ---- PropBom: BN4's attack 0x62 (080EE533) as BN6's 0xd4; its chips 157 (671), 158 (672), 159 (673) ---- */
/* MegaMan's state 0x62 (080EE532-080EE5EA), the family of its chips' records: moved */
/* its sprite 4:0x2b (080DEBA0): BN6's 4:0x98, copied */
/* its effect 0x0: BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x8d (080EE586): BN4's song copied into the grown song table's slot 0x200, on BN4's player 17 */
/* its sound 0xc8 (080DEC6E): BN4's song copied into the grown song table's slot 0x205, on BN4's player 11 */
/* its sound 0x133 (080DEC08): BN4's song copied into the grown song table's slot 0x204, on BN4's player 28 */

static const XvBlock propbom_blocks[] = {
	{ 0x080EE532, 0x080EE5EA, XC4_CODE + 0x22A2, 0x6CCC9E41u },
	{ 0x080DEB70, 0x080DED60, XC4_CODE + 0x2360, 0x5D37AB7Eu },
};
static const XvData propbom_data[] = {
	{ 0x080EE544, 0x080EE548, XV_POOL },
	{ 0x080EE548, 0x080EE554, XV_TABLE },
	{ 0x080EE5B6, 0x080EE5B8, XV_RAW },
	{ 0x080EE5B8, 0x080EE5BC, XV_POOL },
	{ 0x080EE5BC, 0x080EE5CC, XV_RAW },
	{ 0x080DEB88, 0x080DEB8C, XV_POOL },
	{ 0x080DEB8C, 0x080DEB98, XV_TABLE },
	{ 0x080DEC74, 0x080DEC80, XV_RAW },
	{ 0x080DEC8E, 0x080DEC90, XV_RAW },
	{ 0x080DEC90, 0x080DEC98, XV_POOL },
	{ 0x080DEC98, 0x080DECA4, XV_TABLE },
	{ 0x080DED2C, 0x080DED30, XV_POOL },
	{ 0x080DED5E, 0x080DED60, XV_RAW },
};
static const XvPair propbom_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B230, 0x0800F614 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B272, 0x0800F656 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801457E, 0x0801BD3C },   /* search, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair propbom_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm propbom_imms[] = {
	{ 0x080DEB9C, THUMB_MOVS, 2, 0, 0x2B, 0x98 },   /* its object's sprite: list 4 0x2b in BN4, 0x98 in BN6 (copied) */
	{ 0x080DEBF8, THUMB_STRH, 1, 0, 0x1E, 0x2E },   /* collision data +0x1e in BN4, +0x2e in BN6 */
	{ 0x080DEC2A, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DEC58, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080DEC66, THUMB_MOVS, 4, 0, 0x0, 0xC6 },   /* its effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
	{ 0x080DED04, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DED16, THUMB_MOVS, 2, 0, 0x0, 0xC6 },   /* its effect over a pattern of panels: 0x0 in BN4, 0xc6 in BN6 (as its own spawn of it) */
	{ 0x080DED44, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EE536, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EE55C, THUMB_MOVS, 0, 0, 0x12, 0xE },   /* MegaMan's animation as he throws PropBom: BN4's 0x12, BN6's 0x0E of its own sprite of him (frames of 1, 2, 2 and 3 in each art) */
	{ 0x080EE58A, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the battle NaviStats' Navi, 0 MegaMan (the bomb's height by it): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI) */
};
static const XvNumber propbom_numbers[] = {
	{ 0x080DED2C, 0x0405FF11, 0x0405FF11 },   /* PropBom's bomb's blast's hit word (BN4 0x080DED2C, r4 of the hit area's spawn 0x080CD7E2): its bits, its reach and its frames, bytes of a number as MagBolt's pull's */
};
static const XvType propbom_types[] = {
	{ 3, 0x8C, XV_TYPE_MOVED4, 0x8C },   /* BN4's third-kind 0x8c, moved, the chips' page */
};
static const XvSprite propbom_sprites[] = {
	{ 4, 0x2B, 4, 0x98, XC4_ROOM_ROW(35), 0x700 },   /* BN4's 4:0x2b, the room's row 35 */
	{ 5, 0x00, 5, 0xE7, XC4_ROOM_ROW(36), 0x1C00 },   /* BN4's 5:0x0, the room's row 36 */
};
static const XvId propbom_effects[] = { { 0x00, 0xC6 } };
static const XvSoundCall propbom_sound_calls[] = {
	{ 0x080EE586, 0x200 },   /* its sound 0x8d: BN4's song at the grown table's slot 0x200 */
	{ 0x080DEC6E, 0x205 },   /* its sound 0xc8: BN4's song at the grown table's slot 0x205 */
	{ 0x080DEC08, 0x204 },   /* its sound 0x133: BN4's song at the grown table's slot 0x204 */
};
static const XcSong propbom_songs[] = { { 0x8D, 0x200 }, { 0xC8, 0x205 }, { 0x133, 0x204 } };

#define PROPBOM_CODE { .name = "PropBom (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x3C00), \
	.blocks = propbom_blocks, .nblocks = (int)(sizeof propbom_blocks / sizeof *propbom_blocks), \
	.data = propbom_data, .ndata = (int)(sizeof propbom_data / sizeof *propbom_data), \
	.calls = propbom_calls, .ncalls = (int)(sizeof propbom_calls / sizeof *propbom_calls), \
	.words = propbom_words, .nwords = (int)(sizeof propbom_words / sizeof *propbom_words), \
	.imms = propbom_imms, .nimms = (int)(sizeof propbom_imms / sizeof *propbom_imms), \
	.numbers = propbom_numbers, .nnumbers = (int)(sizeof propbom_numbers / sizeof *propbom_numbers), \
	.types = propbom_types, .ntypes = (int)(sizeof propbom_types / sizeof *propbom_types), \
	.sound_calls = propbom_sound_calls, .nsound_calls = (int)(sizeof propbom_sound_calls / sizeof *propbom_sound_calls), \
	.sprites = propbom_sprites, .nsprites = (int)(sizeof propbom_sprites / sizeof *propbom_sprites), \
	.effects = propbom_effects, .neffects = (int)(sizeof propbom_effects / sizeof *propbom_effects) }
/* ---- ThunSoul: BN4's attack 0x47 (080EDC5B) as BN6's 0xd7; its chips 47 (583) ---- */
/* MegaMan's state 0x47 (080EDC5A-080EDD2E), the family of its chips' records: moved */
/* ThunSoul's power attack 0x58 (0800D298), which returns the family: copied with it */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 3:0x3a (080DAFF4): BN6's 3:0x82, copied */
/* its sprite 3:0x37 (080DAFF4, by 080DAFE6): BN6's 3:0x83, copied */
/* its sound 0x91 (its table 080DAFB0's kind 0x0): BN4's song at the grown table's slot 0x300, played through the unit's shim */
/* its sound 0x8d (its table 080DAFB0's kind 0x3): BN4's song at the grown table's slot 0x200, played through the unit's shim */

static const XvBlock thunsoul_blocks[] = {
	{ 0x080EDC5A, 0x080EDD2E, XC4_CODE + 0x2552, 0xD47325F6u },
	{ 0x080DAFBC, 0x080DB0EC, XC4_CODE + 0x2630, 0x351F2B25u },
	{ 0x080DAFB0, 0x080DAFBC, XC4_CODE + 0x2760, 0xEF4D0545u },
	{ 0x0800D298, 0x0800D2B4, XC4_CODE + 0x2770, 0x92FC0667u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x2790, 0x6FFE1431u },
};
static const XvData thunsoul_data[] = {
	{ 0x080EDC6C, 0x080EDC70, XV_POOL },
	{ 0x080EDC70, 0x080EDC78, XV_TABLE },
	{ 0x080DAFCA, 0x080DAFCC, XV_RAW },
	{ 0x080DAFCC, 0x080DAFD0, XV_POOL },
	{ 0x080DAFD0, 0x080DAFDC, XV_TABLE },
	{ 0x080DB066, 0x080DB068, XV_RAW },
	{ 0x080DB068, 0x080DB06C, XV_POOL },
	{ 0x080DB0EA, 0x080DB0EC, XV_RAW },
	{ 0x080DAFB0, 0x080DAFBC, XV_RAW },
};
static const XvPair thunsoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
};
static const XvPair thunsoul_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm thunsoul_imms[] = {
	{ 0x0800D2B0, THUMB_MOVS, 0, 0, 0x47, 0xD7 },   /* ThunSoul's power attack 0x58: the family it returns, BN4's 0x47, BN6's grown 0xd7 */
	{ 0x080DAFE6, THUMB_MOVS, 2, 0, 0x37, 0x83 },   /* its object's sprite on its other path: list 3 0x37 in BN4, 0x83 in BN6 (copied) */
	{ 0x080DAFEE, THUMB_MOVS, 2, 0, 0x3A, 0x82 },   /* its object's sprite: list 3 0x3a in BN4, 0x82 in BN6 (copied) */
	{ 0x080DB078, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DB088, THUMB_MOVS, 2, 0, 0xA, 0x11 },   /* SandRing's holding panel (XPANEL_HOLDING) */
	{ 0x080DB0E0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EDC5E, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvType thunsoul_types[] = {
	{ 3, 0x6D, XV_TYPE_MOVED4, 0x6D },   /* BN4's third-kind 0x6d, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite thunsoul_sprites[] = {
	{ 3, 0x3A, 3, 0x82, XC4_ROOM_ROW(37), 0x500 },   /* BN4's 3:0x3a, the room's row 37 */
	{ 3, 0x37, 3, 0x83, XC4_ROOM_ROW(38), 0xD00 },   /* BN4's 3:0x37, the room's row 38 */
};
static const XvSoundCall thunsoul_sound_calls[] = {
	{ 0x080DB05C, 0x300, false, 0x91 },   /* its table 080DAFB0's kind 0x0's sound 0x91: BN4's song at the grown table's slot 0x300 */
	{ 0x080DB05C, 0x200, false, 0x8D },   /* its table 080DAFB0's kind 0x3's sound 0x8d: BN4's song at the grown table's slot 0x200 */
};
static const XcSong thunsoul_songs[] = { { 0x91, 0x300 }, { 0x8D, 0x200 } };

#define THUNSOUL_CODE { .name = "ThunSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x4000), \
	.blocks = thunsoul_blocks, .nblocks = (int)(sizeof thunsoul_blocks / sizeof *thunsoul_blocks), \
	.data = thunsoul_data, .ndata = (int)(sizeof thunsoul_data / sizeof *thunsoul_data), \
	.calls = thunsoul_calls, .ncalls = (int)(sizeof thunsoul_calls / sizeof *thunsoul_calls), \
	.words = thunsoul_words, .nwords = (int)(sizeof thunsoul_words / sizeof *thunsoul_words), \
	.imms = thunsoul_imms, .nimms = (int)(sizeof thunsoul_imms / sizeof *thunsoul_imms), \
	.types = thunsoul_types, .ntypes = (int)(sizeof thunsoul_types / sizeof *thunsoul_types), \
	.sound_calls = thunsoul_sound_calls, .nsound_calls = (int)(sizeof thunsoul_sound_calls / sizeof *thunsoul_sound_calls), \
	.sprites = thunsoul_sprites, .nsprites = (int)(sizeof thunsoul_sprites / sizeof *thunsoul_sprites) }
/* ---- GutsSoul: BN4's attack 0x12 (080EBF6B) as BN6's 0xd8; its chips  ---- */
/* MegaMan's state 0x12 (080EBF6A-080EC01E), the family of its chips' records: moved */
/* GutsSoul's power attack 0x24 (0800CF62), which returns the family: copied with it */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 3:0x4: list 3 0x7b, as Spreads copied it */
/* its sprite 3:0x4 (080D0AA4): BN6's 3:0x7b, copied */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xa4 (080EBFB4): BN4's song copied into the grown song table's slot 0x207, on BN4's player 9 */

static const XvBlock gutssoul_blocks[] = {
	{ 0x080EBF6A, 0x080EC01E, XC4_CODE + 0x27C2, 0x3AF9D65Eu },
	{ 0x080D0A74, 0x080D0BBC, XC4_CODE + 0x2880, 0x97FC157Cu },
	{ 0x080D0A60, 0x080D0A72, XC4_CODE + 0x29D0, 0xF9D9A51Au },
	{ 0x0800CF62, 0x0800CF88, XC4_CODE + 0x29F2, 0x98BBFE0Bu },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x2A20, 0x6FFE1431u },
};
static const XvData gutssoul_data[] = {
	{ 0x080EBF7C, 0x080EBF80, XV_POOL },
	{ 0x080EBF80, 0x080EBF88, XV_TABLE },
	{ 0x080D0A82, 0x080D0A84, XV_RAW },
	{ 0x080D0A84, 0x080D0A88, XV_POOL },
	{ 0x080D0A88, 0x080D0A94, XV_TABLE },
	{ 0x080D0B24, 0x080D0B28, XV_POOL },
	{ 0x080D0A60, 0x080D0A72, XV_RAW },
	{ 0x0800CF82, 0x0800CF84, XV_ZERO },
	{ 0x0800CF84, 0x0800CF88, XV_POOL },
};
static const XvPair gutssoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair gutssoul_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm gutssoul_imms[] = {
	{ 0x0800CF7E, THUMB_MOVS, 0, 0, 0x12, 0xD8 },   /* GutsSoul's power attack 0x24: the family it returns, BN4's 0x12, BN6's grown 0xd8 */
	{ 0x080D0AA2, THUMB_MOVS, 2, 0, 0x4, 0x7B },   /* its object's sprite: list 3 0x4 in BN4, 0x7b in BN6 (copied) */
	{ 0x080D0B3C, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D0B5C, THUMB_STRB, 0, 7, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D0B5E, THUMB_STRB, 1, 7, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D0B86, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D0BB4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EBF6E, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EBFDE, THUMB_MOVS, 7, 0, 0x21, 0x61 },   /* his punch's hit's bits (the collision region's r7): struck and pushed is bit 0x01 with a push bit in BN4 (BN4_STRUCK_PUSHED), bit 0x40 with one in BN6 (BN6_STRUCK_PUSHED), GutPnch's row's */
};
static const XvNumber gutssoul_numbers[] = {
	{ 0x0800CF84, 0x04050601, 0x04050601 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4), as 0x0405FF01: BN6's own attacks pass the same (five of its pools; GutsMan's states, MegaMan's 0x080F052C and 0x080F0606) */
};
static const XvType gutssoul_types[] = {
	{ 3, 0x1E, XV_TYPE_MOVED4, 0x1E },   /* BN4's third-kind 0x1e, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSoundCall gutssoul_sound_calls[] = {
	{ 0x080EBFB4, 0x207 },   /* its sound 0xa4: BN4's song at the grown table's slot 0x207 */
};
static const XcSong gutssoul_songs[] = { { 0xA4, 0x207 } };

#define GUTSSOUL_CODE { .name = "GutsSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x4400), \
	.blocks = gutssoul_blocks, .nblocks = (int)(sizeof gutssoul_blocks / sizeof *gutssoul_blocks), \
	.data = gutssoul_data, .ndata = (int)(sizeof gutssoul_data / sizeof *gutssoul_data), \
	.calls = gutssoul_calls, .ncalls = (int)(sizeof gutssoul_calls / sizeof *gutssoul_calls), \
	.words = gutssoul_words, .nwords = (int)(sizeof gutssoul_words / sizeof *gutssoul_words), \
	.imms = gutssoul_imms, .nimms = (int)(sizeof gutssoul_imms / sizeof *gutssoul_imms), \
	.numbers = gutssoul_numbers, .nnumbers = (int)(sizeof gutssoul_numbers / sizeof *gutssoul_numbers), \
	.types = gutssoul_types, .ntypes = (int)(sizeof gutssoul_types / sizeof *gutssoul_types), \
	.sound_calls = gutssoul_sound_calls, .nsound_calls = (int)(sizeof gutssoul_sound_calls / sizeof *gutssoul_sound_calls) }
/* ---- SeekBom: BN4's attack 0x9 (080EB3FF) as BN6's 0xd2; its chips 160 (598), 161 (599), 162 (600) ---- */
/* MegaMan's state 0x9 (080EB3FE-080EB51E), the family of its chips' records: moved */
/* its subfamily 0x9's entry (080DEEF2) lies in the third-kind 0x8d's code (080DED60-080DEFEC): moved */
/* its fourth-kind 0x11 (080E3328-080E33E8): no BN6 type of its body, moved with him */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 4:0x24 (080DED8C): BN6's 4:0x97, copied */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its fourth-kind 0x11's effect, its +0x5: 0x0 from its spawns (2 in the unit's code): through a shim that gives r4 0xc6 for 0x0 */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0x90 (080EB454): BN4's song copied into the grown song table's slot 0x206, on BN4's player 8 */

static const XvBlock seekbom_blocks[] = {
	{ 0x080EB3FE, 0x080EB51E, XC4_CODE + 0x2A52, 0x5D011E1Au },
	{ 0x080DED60, 0x080DEFEC, XC4_CODE + 0x2B80, 0xE55B2946u },
	{ 0x080E3328, 0x080E33E8, XC4_CODE + 0x2E10, 0xF6B3BF48u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x2ED0, 0x6FFE1431u },
};
static const XvData seekbom_data[] = {
	{ 0x080EB410, 0x080EB414, XV_POOL },
	{ 0x080EB414, 0x080EB41C, XV_TABLE },
	{ 0x080EB4BA, 0x080EB4BC, XV_RAW },
	{ 0x080EB4BC, 0x080EB4C4, XV_POOL },
	{ 0x080EB4C4, 0x080EB4EC, XV_TABLE },
	{ 0x080EB4EC, 0x080EB500, XV_RAW },
	{ 0x080DED72, 0x080DED74, XV_RAW },
	{ 0x080DED74, 0x080DED78, XV_POOL },
	{ 0x080DED78, 0x080DED84, XV_TABLE },
	{ 0x080DEE30, 0x080DEE34, XV_POOL },
	{ 0x080DEE34, 0x080DEE3C, XV_TABLE },
	{ 0x080DEFDC, 0x080DEFE0, XV_POOL },
	{ 0x080DEFE0, 0x080DEFE8, XV_RAW },
	{ 0x080DEFE8, 0x080DEFEC, XV_POOL },
	{ 0x080E3336, 0x080E3338, XV_RAW },
	{ 0x080E3338, 0x080E3344, XV_TABLE },
	{ 0x080E3344, 0x080E3348, XV_POOL },
	{ 0x080E3364, 0x080E3368, XV_POOL },
	{ 0x080E3368, 0x080E336C, XV_RAW },
	{ 0x080E337A, 0x080E337C, XV_RAW },
	{ 0x080E337C, 0x080E3380, XV_POOL },
	{ 0x080E3380, 0x080E3384, XV_TABLE },
};
static const XvPair seekbom_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001956, 0x08001330 },   /* search, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair seekbom_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080CE2B9, 0x0810A953 },   /* its subfamily 0x2's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D2749, 0x0810A953 },   /* its subfamily 0x3's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D3A59, 0x0810A953 },   /* its subfamily 0x4's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D5B63, 0x0810A953 },   /* its subfamily 0x5's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D645F, 0x0810A953 },   /* its subfamily 0x6's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DC30D, 0x0810A953 },   /* its subfamily 0x7's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DCA7D, 0x0810A953 },   /* its subfamily 0x8's entry, which no chip of the unit names: BN6's null routine */
};
static const XvImm seekbom_imms[] = {
	{ 0x080DED88, THUMB_MOVS, 2, 0, 0x24, 0x97 },   /* its object's sprite: list 4 0x24 in BN4, 0x97 in BN6 (copied) */
	{ 0x080DEDFC, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DEE18, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080DEE80, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080DEEEC, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E33C0, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080E33D8, THUMB_MOVS, 0, 0, 0x11, 0x94 },   /* its object's type 0x11: moved, the dispatch's 0x94 */
	{ 0x080EB402, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvType seekbom_types[] = {
	{ 3, 0x8D, XV_TYPE_MOVED4, 0x8D },   /* BN4's third-kind 0x8d, moved, the chips' page */
	{ 4, 0x94, XV_TYPE_MOVED, 0x11 },   /* BN4's fourth-kind 0x11, moved, the dispatch's 0x94 */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite seekbom_sprites[] = {
	{ 4, 0x24, 4, 0x97, XC4_ROOM_ROW(39), 0x600 },   /* BN4's 4:0x24, the room's row 39 */
};
static const XvSoundCall seekbom_sound_calls[] = {
	{ 0x080EB454, 0x206 },   /* its sound 0x90: BN4's song at the grown table's slot 0x206 */
};
static const XvEffectCall seekbom_effect_calls[] = {
	{ 0x080E33B6, 1, { { 0x00, 0xC6 } } },   /* its fourth-kind 0x11's effect, its +0x5: 0x0 from its spawns (2 in the unit's code): 0x0 BN6's 0xc6 */
};
static const XcSong seekbom_songs[] = { { 0x70, 0x3A }, { 0x90, 0x206 } };

#define SEEKBOM_CODE { .name = "SeekBom (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x4800), \
	.blocks = seekbom_blocks, .nblocks = (int)(sizeof seekbom_blocks / sizeof *seekbom_blocks), \
	.data = seekbom_data, .ndata = (int)(sizeof seekbom_data / sizeof *seekbom_data), \
	.calls = seekbom_calls, .ncalls = (int)(sizeof seekbom_calls / sizeof *seekbom_calls), \
	.words = seekbom_words, .nwords = (int)(sizeof seekbom_words / sizeof *seekbom_words), \
	.imms = seekbom_imms, .nimms = (int)(sizeof seekbom_imms / sizeof *seekbom_imms), \
	.types = seekbom_types, .ntypes = (int)(sizeof seekbom_types / sizeof *seekbom_types), \
	.sound_calls = seekbom_sound_calls, .nsound_calls = (int)(sizeof seekbom_sound_calls / sizeof *seekbom_sound_calls), \
	.effect_calls = seekbom_effect_calls, .neffect_calls = (int)(sizeof seekbom_effect_calls / sizeof *seekbom_effect_calls), \
	.sprites = seekbom_sprites, .nsprites = (int)(sizeof seekbom_sprites / sizeof *seekbom_sprites) }
/* ---- Meteors: BN4's misc 0x11 (080EAE93) as BN6's 0x91; its chips 163 (674), 164 (675), 165 (676) ---- */
/* its routine (080EAE92) lies in the fourth-kind 0x81's code (080EADF4-080EAEA6), which it spawns: moved */
/* its third-kind 0x56: ShotStar's copy, the dispatch's 0x56, shared (its spawner copied) */

static const XvBlock meteors_blocks[] = {
	{ 0x080EADF4, 0x080EAEA6, XC4_CODE + 0x2F00, 0x8C47ED0Fu },
	{ 0x080D877C, 0x080D879A, XC4_CODE + 0x2FC0, 0x50812991u },
};
static const XvData meteors_data[] = {
	{ 0x080EAE02, 0x080EAE04, XV_RAW },
	{ 0x080EAE04, 0x080EAE08, XV_POOL },
	{ 0x080EAE08, 0x080EAE14, XV_TABLE },
	{ 0x080EAE28, 0x080EAE2C, XV_POOL },
	{ 0x080EAE2C, 0x080EAE34, XV_TABLE },
};
static const XvPair meteors_calls[] = {
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800FC48, 0x08016168 },   /* project:project:chips, SAME (audited) */
};
static const XvPair meteors_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm meteors_imms[] = {
	{ 0x080D8790, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EAE54, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EAE70, THUMB_MOVS, 0, 0, 0x81, 0x95 },   /* its object's type 0x81: moved, the dispatch's 0x95 */
	{ 0x080EAE80, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType meteors_types[] = {
	{ 4, 0x95, XV_TYPE_MOVED, 0x81 },   /* BN4's fourth-kind 0x81, moved, the dispatch's 0x95 */
	{ 3, 0x56, XV_TYPE_SHARED4, 0x56 },   /* BN4's third-kind 0x56, ShotStar's copy */
};

#define METEORS_CODE { .name = "Meteors (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x4C00), \
	.blocks = meteors_blocks, .nblocks = (int)(sizeof meteors_blocks / sizeof *meteors_blocks), \
	.data = meteors_data, .ndata = (int)(sizeof meteors_data / sizeof *meteors_data), \
	.calls = meteors_calls, .ncalls = (int)(sizeof meteors_calls / sizeof *meteors_calls), \
	.words = meteors_words, .nwords = (int)(sizeof meteors_words / sizeof *meteors_words), \
	.imms = meteors_imms, .nimms = (int)(sizeof meteors_imms / sizeof *meteors_imms), \
	.types = meteors_types, .ntypes = (int)(sizeof meteors_types / sizeof *meteors_types) }
/* ---- TimeBomb: BN4's support 0x11 (080E4CA7) as BN6's 0x91; its chips 97 (529) ---- */
/* its fourth-kind 0x27 (080E4C3C-080E4F5C), which its routine (080E4CA6) spawns: moved */
/* its fourth-kind 0x24 (080E4A0A-080E4AD4): no BN6 type of its body, moved with him */
/* its third-kind 0x4b is an actor (080D6CB8: the actors' runner with its table 080D6CCC, 7 states): its table in BN6's layout, 9 states, its own from 8 */
/* its sprite 3:0x23 (080D6C28): BN6's 3:0x84, copied */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x0 (its table 080E4A00's): BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x0: BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x2's sprite 5:0x2 is listed by MokoRus (5:0xec): installed with it */
/* its effect 0x2: BN6's 0xc5, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x2's sprite 5:0x2, which MokoRus lists: listed by it too, the same number (5:0xec), as its effect's row needs its sprite among its own */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xb0 (080D6C52): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xbc: BN4's song at slot 0x3f, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xe3 (080D6D92, 080D6DB6): BN4's song copied into the grown song table's slot 0x1e3, on BN4's player 8 */
/* its sound 0xe4 (080D6DDA): BN4's song copied into the grown song table's slot 0x1e4, on BN4's player 28 */
/* its chip 346 has no row of the registry (the run's by name, or none) */

static const XvBlock timebomb_blocks[] = {
	{ 0x080E4C3C, 0x080E4F5C, XC4_CODE + 0x2FE0, 0x12C9A5CFu },
	{ 0x080D6BF8, 0x080D6ED4, XC4_CODE + 0x3300, 0xF7AE8E1Du },
	{ 0x080E4A0A, 0x080E4AD4, XC4_CODE + 0x35E2, 0xB899F21Fu },
	{ 0x08012618, 0x08012630, XC4_CODE + 0x36B0, 0x4286738Eu },
	{ 0x080E4A00, 0x080E4A0A, XC4_CODE + 0x36D0, 0xF8D9D3A5u },
	{ 0x08111888, 0x0811188E, XC4_CODE + 0x36E0, 0x7B317508u },
};
static const XvData timebomb_data[] = {
	{ 0x080E4C4A, 0x080E4C4C, XV_RAW },
	{ 0x080E4C4C, 0x080E4C50, XV_POOL },
	{ 0x080E4C50, 0x080E4C5C, XV_TABLE },
	{ 0x080E4C6A, 0x080E4C6C, XV_RAW },
	{ 0x080E4C6C, 0x080E4C70, XV_POOL },
	{ 0x080E4C70, 0x080E4C80, XV_TABLE },
	{ 0x080E4D64, 0x080E4D74, XV_POOL },
	{ 0x080E4D74, 0x080E4D94, XV_RAW },
	{ 0x080E4DD6, 0x080E4DD8, XV_RAW },
	{ 0x080E4DD8, 0x080E4DE0, XV_POOL },
	{ 0x080E4DE0, 0x080E4DE4, XV_RAW },
	{ 0x080E4E60, 0x080E4E68, XV_POOL },
	{ 0x080D6C06, 0x080D6C08, XV_RAW },
	{ 0x080D6C08, 0x080D6C0C, XV_POOL },
	{ 0x080D6C0C, 0x080D6C18, XV_TABLE },
	{ 0x080D6C90, 0x080D6C98, XV_POOL },
	{ 0x080D6C98, 0x080D6CA0, XV_RAW },
	{ 0x080D6CC6, 0x080D6CC8, XV_RAW },
	{ 0x080D6CC8, 0x080D6CCC, XV_POOL },
	{ 0x080D6CCC, 0x080D6CE8, XV_TABLE },
	{ 0x080D6D50, 0x080D6D58, XV_POOL },
	{ 0x080D6D66, 0x080D6D68, XV_RAW },
	{ 0x080D6D68, 0x080D6D6C, XV_POOL },
	{ 0x080D6D6C, 0x080D6D7C, XV_TABLE },
	{ 0x080D6D9C, 0x080D6DA0, XV_POOL },
	{ 0x080D6DC0, 0x080D6DC4, XV_POOL },
	{ 0x080D6DE4, 0x080D6DE8, XV_POOL },
	{ 0x080D6E5E, 0x080D6E60, XV_RAW },
	{ 0x080D6E60, 0x080D6E64, XV_POOL },
	{ 0x080D6E64, 0x080D6E6C, XV_RAW },
	{ 0x080D6ED2, 0x080D6ED4, XV_RAW },
	{ 0x080E4A18, 0x080E4A1C, XV_POOL },
	{ 0x080E4A1C, 0x080E4A28, XV_TABLE },
	{ 0x080E4A90, 0x080E4A94, XV_POOL },
	{ 0x080E4AD0, 0x080E4AD4, XV_POOL },
	{ 0x08012618, 0x08012630, XV_RAW },
	{ 0x080E4A00, 0x080E4A0A, XV_RAW },
};
static const XvPair timebomb_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E44, 0x08002DD8 },   /* search, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EFE, 0x08002EAC },   /* search, SAME */
	{ 0x08002FF8, 0x08002FA6 },   /* search, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800B230, 0x0800F614 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B272, 0x0800F656 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x0801393E, 0x0801AD12 },   /* project:project:chips, DIFF (audited) */
	{ 0x08013F3E, 0x0801B394 },   /* project:project:chips, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair timebomb_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x0801013B, 0x080165B9 },   /* project:research, DIFF */
	{ 0x08010277, 0x080166AF },   /* project:project:chips, DIFF */
	{ 0x080104AD, 0x08016B03 },   /* project:research, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080112C5, 0x08017CC1 },   /* project:project:chips, SAME */
};
static const XvImm timebomb_imms[] = {
	{ 0x080D6C26, THUMB_MOVS, 2, 0, 0x23, 0x84 },   /* its object's sprite: list 3 0x23 in BN4, 0x84 in BN6 (copied) */
	{ 0x080D6D10, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D6D46, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D6E06, THUMB_LDRB, 0, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080D6E18, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D6E3C, THUMB_MOVS, 0, 0, 0xBC, 0x3F },   /* its sound 0xbc: BN4's copied into BN6's slot 0x3f, a BN4 family's too */
	{ 0x080D6E7C, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080D6E88, THUMB_MOVS, 4, 0, 0x0, 0xC6 },   /* its effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
	{ 0x080E4AA0, THUMB_MOVS, 0, 0, 0x24, 0x96 },   /* its object's type 0x24: moved, the dispatch's 0x96 */
	{ 0x080E4CAA, THUMB_MOVS, 0, 0, 0x27, 0x97 },   /* its object's type 0x27: moved, the dispatch's 0x97 */
	{ 0x080E4CBA, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E4E56, THUMB_MOVS, 4, 0, 0x2, 0xC5 },   /* its effect: 0x2 in BN4, 0xc5 in BN6 (moved) */
};
static const XvNumber timebomb_numbers[] = {
	{ 0x080D6CC8, 0x080D6CCC, 0x088F4380 },   /* its state table: the unit's in BN6's layout, at its home's XC4_HOME_STATES */
};
static const XvRef timebomb_states[] = {
	{ 0x080D6CE9, true, 0, false },   /* 0: its own */
	{ 0x080165B9, false, 0, false },   /* 1: BN6's */
	{ 0x080D6E6D, true, 0, false },   /* 2: its own */
	{ 0x080166AF, false, 0, false },   /* 3: BN6's */
	{ 0x08016B03, false, 0, false },   /* 4: BN6's */
	{ 0x08017CC1, false, 0, false },   /* 5: BN6's */
	{ 0x08016B37, false, 0, false },   /* 6: BN6's */
	{ 0x08016B73, false, 0, false },   /* 7: BN6's */
	{ 0x080D6D59, true, 0, false },   /* 8: its own */
};
static const XvType timebomb_types[] = {
	{ 3, 0x4B, XV_TYPE_MOVED4, 0x4B },   /* BN4's third-kind 0x4b, moved, the chips' page */
	{ 4, 0x96, XV_TYPE_MOVED, 0x24 },   /* BN4's fourth-kind 0x24, moved, the dispatch's 0x96 */
	{ 4, 0x97, XV_TYPE_MOVED, 0x27 },   /* BN4's fourth-kind 0x27, moved, the dispatch's 0x97 */
};
static const XvSprite timebomb_sprites[] = {
	{ 3, 0x23, 3, 0x84, XC4_ROOM_ROW(40), 0xC00 },   /* BN4's 3:0x23, the room's row 40 */
	{ 5, 0x02, 5, 0xEC, XC4_ROOM_ROW(41), 0x1300 },   /* BN4's 5:0x2, the room's row 41 */
};
static const XvId timebomb_effects[] = { { 0x02, 0xC5 } };
static const XvByte timebomb_bytes[] = {
	{ 0x080E4A02, 0x00, 0xC6 },   /* its table's kind 0x1's effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
};
static const XvSoundCall timebomb_sound_calls[] = {
	{ 0x080D6C52, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080D6D92, 0x1E3 },   /* its sound 0xe3: BN4's song at the grown table's slot 0x1e3 */
	{ 0x080D6DB6, 0x1E3 },   /* its sound 0xe3: BN4's song at the grown table's slot 0x1e3 */
	{ 0x080D6DDA, 0x1E4 },   /* its sound 0xe4: BN4's song at the grown table's slot 0x1e4 */
};
static const XcSong timebomb_songs[] = { { 0x70, 0x3A }, { 0xB0, 0x1E2 }, { 0xBC, 0x3F }, { 0xE3, 0x1E3 }, { 0xE4, 0x1E4 } };

#define TIMEBOMB_CODE { .name = "TimeBomb (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x5000), \
	.blocks = timebomb_blocks, .nblocks = (int)(sizeof timebomb_blocks / sizeof *timebomb_blocks), \
	.data = timebomb_data, .ndata = (int)(sizeof timebomb_data / sizeof *timebomb_data), \
	.calls = timebomb_calls, .ncalls = (int)(sizeof timebomb_calls / sizeof *timebomb_calls), \
	.words = timebomb_words, .nwords = (int)(sizeof timebomb_words / sizeof *timebomb_words), \
	.imms = timebomb_imms, .nimms = (int)(sizeof timebomb_imms / sizeof *timebomb_imms), \
	.numbers = timebomb_numbers, .nnumbers = (int)(sizeof timebomb_numbers / sizeof *timebomb_numbers), \
	.states = timebomb_states, .nstates = (int)(sizeof timebomb_states / sizeof *timebomb_states), \
	.types = timebomb_types, .ntypes = (int)(sizeof timebomb_types / sizeof *timebomb_types), \
	.sound_calls = timebomb_sound_calls, .nsound_calls = (int)(sizeof timebomb_sound_calls / sizeof *timebomb_sound_calls), \
	.sprites = timebomb_sprites, .nsprites = (int)(sizeof timebomb_sprites / sizeof *timebomb_sprites), \
	.effects = timebomb_effects, .neffects = (int)(sizeof timebomb_effects / sizeof *timebomb_effects), \
	.bytes = timebomb_bytes, .nbytes = (int)(sizeof timebomb_bytes / sizeof *timebomb_bytes) }
/* ---- Ligtnin: BN4's misc 0xc (080DF98D) as BN6's 0x8c; its chips 166 (677), 167 (678), 168 (679), 181 (689), 182 (690), 183 (691), 184 (692), 185 (693), 186 (694) ---- */
/* its routine (080DF98C) lies in the third-kind 0x93's code (080DF7F8-080DF9B0), which it spawns: moved */
/* its sprite 5:0x14 (080DF01C): BN6's 5:0xe6, copied */
/* its table 080DF674's kind 0: sprite 3:0x25 in BN4, 0x85 in BN6 (copied) */
/* its table 080DF674's kind 1: sprite 3:0xb in BN4, 0x86 in BN6 (copied) */
/* its effect 0x6b: BN6's 0xc4, moved (no effect of BN6's draws its sprite's bytes) */
/* its table 080DF674's kind 0: its sound 0x120, BN4's song copied into the grown song table's slot 0x240 */
/* its table 080DF674's kind 1: its sound 0x13e, BN4's song copied into the grown song table's slot 0x241 */
/* its sound 0x143 (080DF05E): BN4's song copied into the grown song table's slot 0x242, on BN4's player 23 */

static const XvBlock ligtnin_blocks[] = {
	{ 0x080DF7F8, 0x080DF9B0, XC4_CODE + 0x36F0, 0xCD3C14E6u },
	{ 0x080DEFEC, 0x080DF128, XC4_CODE + 0x38B0, 0xE3E47628u },
	{ 0x080DF68C, 0x080DF7F8, XC4_CODE + 0x39F0, 0xD07CF041u },
	{ 0x080DF674, 0x080DF68C, XC4_CODE + 0x3B60, 0x38CC9DEFu },
	{ 0x08014446, 0x0801447A, XC4_CODE + 0x3B82, 0x6AADAE25u },
};
static const XvData ligtnin_data[] = {
	{ 0x080DF806, 0x080DF808, XV_RAW },
	{ 0x080DF808, 0x080DF80C, XV_POOL },
	{ 0x080DF80C, 0x080DF818, XV_TABLE },
	{ 0x080DF894, 0x080DF898, XV_POOL },
	{ 0x080DF898, 0x080DF8A4, XV_TABLE },
	{ 0x080DF8F4, 0x080DF8F8, XV_POOL },
	{ 0x080DF8F8, 0x080DF908, XV_RAW },
	{ 0x080DF950, 0x080DF954, XV_POOL },
	{ 0x080DF954, 0x080DF964, XV_RAW },
	{ 0x080DF9A6, 0x080DF9A8, XV_RAW },
	{ 0x080DF9A8, 0x080DF9B0, XV_POOL },
	{ 0x080DEFFA, 0x080DEFFC, XV_RAW },
	{ 0x080DEFFC, 0x080DF000, XV_POOL },
	{ 0x080DF000, 0x080DF00C, XV_TABLE },
	{ 0x080DF0F4, 0x080DF0F8, XV_POOL },
	{ 0x080DF0F8, 0x080DF108, XV_RAW },
	{ 0x080DF126, 0x080DF128, XV_RAW },
	{ 0x080DF69E, 0x080DF6A0, XV_RAW },
	{ 0x080DF6A0, 0x080DF6A4, XV_POOL },
	{ 0x080DF6A4, 0x080DF6B0, XV_TABLE },
	{ 0x080DF742, 0x080DF744, XV_RAW },
	{ 0x080DF744, 0x080DF748, XV_POOL },
	{ 0x080DF748, 0x080DF754, XV_TABLE },
	{ 0x080DF7EE, 0x080DF7F0, XV_RAW },
	{ 0x080DF7F0, 0x080DF7F4, XV_POOL },
	{ 0x080DF7F4, 0x080DF7F8, XV_RAW },
	{ 0x080DF674, 0x080DF68C, XV_RAW },
};
static const XvPair ligtnin_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009BAC, 0x0800C9F8 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair ligtnin_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm ligtnin_imms[] = {
	{ 0x080DF01A, THUMB_MOVS, 2, 0, 0x14, 0xE6 },   /* its object's sprite: list 5 0x14 in BN4, 0xe6 in BN6 (copied) */
	{ 0x080DF0DA, THUMB_MOVS, 4, 0, 0x6B, 0xC4 },   /* its effect: 0x6b in BN4, 0xc4 in BN6 (moved) */
	{ 0x080DF11C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF726, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DF7E4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF8AE, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080DF8B0, THUMB_CMP, 1, 0, 0x3, 0x3 },   /* BN4's panel type 0x3, BN6's 0x3 */
	{ 0x080DF8B6, THUMB_LDRB, 2, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080DF8D8, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF912, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080DF914, THUMB_CMP, 1, 0, 0x6, 0x6 },   /* BN4's panel type 0x6, BN6's 0x6 */
	{ 0x080DF91A, THUMB_LDRB, 2, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080DF93C, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF978, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF99C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber ligtnin_numbers[] = {
	{ 0x080DF9AC, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
};
static const XvType ligtnin_types[] = {
	{ 3, 0x8E, XV_TYPE_MOVED4, 0x8E },   /* BN4's third-kind 0x8e, moved, the chips' page */
	{ 3, 0x92, XV_TYPE_MOVED4, 0x92 },   /* BN4's third-kind 0x92, moved, the chips' page */
	{ 3, 0x93, XV_TYPE_MOVED4, 0x93 },   /* BN4's third-kind 0x93, moved, the chips' page */
};
static const XvSprite ligtnin_sprites[] = {
	{ 5, 0x14, 5, 0xE6, XC4_ROOM_ROW(42), 0x700 },   /* BN4's 5:0x14, the room's row 42 */
	{ 3, 0x25, 3, 0x85, XC4_ROOM_ROW(43), 0x1900 },   /* BN4's 3:0x25, the room's row 43 */
	{ 3, 0x0B, 3, 0x86, XC4_ROOM_ROW(44), 0x1800 },   /* BN4's 3:0xb, the room's row 44 */
	{ 5, 0x05, 5, 0xE5, XC4_ROOM_ROW(45), 0x5500 },   /* BN4's 5:0x5, the room's row 45 */
};
static const XvId ligtnin_effects[] = { { 0x6B, 0xC4 } };
static const XvByte ligtnin_bytes[] = {
	{ 0x080DF675, 0x25, 0x85 },   /* its table's kind 0: list 3 0x25 in BN4, 0x85 in BN6 (copied) */
	{ 0x080DF681, 0x0B, 0x86 },   /* its table's kind 1: list 3 0xb in BN4, 0x86 in BN6 (copied) */
	{ 0x080DF67E, 0x20, 0x40 },   /* its table's kind 0: its sound 0x120 in BN4, the grown table's slot 0x240 in BN6 (byte 0) */
	{ 0x080DF67F, 0x01, 0x02 },   /* its table's kind 0: its sound 0x120 in BN4, the grown table's slot 0x240 in BN6 (byte 1) */
	{ 0x080DF68A, 0x3E, 0x41 },   /* its table's kind 1: its sound 0x13e in BN4, the grown table's slot 0x241 in BN6 (byte 0) */
	{ 0x080DF68B, 0x01, 0x02 },   /* its table's kind 1: its sound 0x13e in BN4, the grown table's slot 0x241 in BN6 (byte 1) */
};
static const XvSoundCall ligtnin_sound_calls[] = {
	{ 0x080DF05E, 0x242 },   /* its sound 0x143: BN4's song at the grown table's slot 0x242 */
};
static const XcSong ligtnin_songs[] = { { 0x120, 0x240 }, { 0x13E, 0x241 }, { 0x143, 0x242 } };

#define LIGTNIN_CODE { .name = "Ligtnin (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x5400), \
	.blocks = ligtnin_blocks, .nblocks = (int)(sizeof ligtnin_blocks / sizeof *ligtnin_blocks), \
	.data = ligtnin_data, .ndata = (int)(sizeof ligtnin_data / sizeof *ligtnin_data), \
	.calls = ligtnin_calls, .ncalls = (int)(sizeof ligtnin_calls / sizeof *ligtnin_calls), \
	.words = ligtnin_words, .nwords = (int)(sizeof ligtnin_words / sizeof *ligtnin_words), \
	.imms = ligtnin_imms, .nimms = (int)(sizeof ligtnin_imms / sizeof *ligtnin_imms), \
	.numbers = ligtnin_numbers, .nnumbers = (int)(sizeof ligtnin_numbers / sizeof *ligtnin_numbers), \
	.types = ligtnin_types, .ntypes = (int)(sizeof ligtnin_types / sizeof *ligtnin_types), \
	.sound_calls = ligtnin_sound_calls, .nsound_calls = (int)(sizeof ligtnin_sound_calls / sizeof *ligtnin_sound_calls), \
	.sprites = ligtnin_sprites, .nsprites = (int)(sizeof ligtnin_sprites / sizeof *ligtnin_sprites), \
	.effects = ligtnin_effects, .neffects = (int)(sizeof ligtnin_effects / sizeof *ligtnin_effects), \
	.bytes = ligtnin_bytes, .nbytes = (int)(sizeof ligtnin_bytes / sizeof *ligtnin_bytes) }
/* ---- Hole: BN4's support 0xb (080E45F7) as BN6's 0x8b; its chips 82 (527), 216 (528), 193 (562) ---- */
/* its fourth-kind 0x20 (080E4584-080E4618), which its routine (080E45F6) spawns: moved */
/* its fourth-kind 0x6a (080E9838-080E98E0), which its routine (080E98BC) spawns: moved */
/* its fourth-kind 0x1f (080E4354-080E4584): no BN6 type of its body, moved with him */
/* its table 080E423C's row 0x1: +0x0 0x8, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its table 080E423C's row 0x4: +0x0 0xa, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its table 080E423C's row 0x5: +0x0 0x5, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its sound 0x105 (080E4394): BN4's song copied into the grown song table's slot 0x280, on BN4's player 15 */
/* its sound 0x106 (080E43E8): BN4's song copied into the grown song table's slot 0x281, on BN4's player 14 */
/* its sound 0x107 (080E447A, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x282, on BN4's player 22 */
/* its sound 0x124 (080E447A, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x29f, on BN4's player 18 */
/* its chip 82 is a dark chip of BN4's (row 527): a battle it is used in costs 20 max HP */
/* its chip 122 has no row of the registry (the run's by name, or none) */
/* its chip 139 has no row of the registry (the run's by name, or none) */
/* its chip 208 has no row of the registry (the run's by name, or none) */
/* its chip 216 is a dark chip of BN4's (row 528): a battle it is used in costs 20 max HP */
/* its chip 193 is a dark chip of BN4's (row 562): a battle it is used in costs 20 max HP */

static const XvBlock hole_blocks[] = {
	{ 0x080E4584, 0x080E4618, XC4_CODE + 0x3BC0, 0x4B619B7Eu },
	{ 0x080E9838, 0x080E98E0, XC4_CODE + 0x3C60, 0xD3ADC8B1u },
	{ 0x080E4354, 0x080E4584, XC4_CODE + 0x3D10, 0xCF968AD5u },
	{ 0x080E423C, 0x080E4354, XC4_CODE + 0x3F40, 0x77CB1EA6u },
};
static const XvData hole_data[] = {
	{ 0x080E4592, 0x080E4594, XV_RAW },
	{ 0x080E4594, 0x080E4598, XV_POOL },
	{ 0x080E4598, 0x080E45A4, XV_TABLE },
	{ 0x080E45B2, 0x080E45B4, XV_RAW },
	{ 0x080E45B4, 0x080E45B8, XV_POOL },
	{ 0x080E45B8, 0x080E45C8, XV_TABLE },
	{ 0x080E9846, 0x080E9848, XV_RAW },
	{ 0x080E9848, 0x080E984C, XV_POOL },
	{ 0x080E984C, 0x080E9858, XV_TABLE },
	{ 0x080E9866, 0x080E9868, XV_RAW },
	{ 0x080E9868, 0x080E986C, XV_POOL },
	{ 0x080E986C, 0x080E987C, XV_TABLE },
	{ 0x080E98DE, 0x080E98E0, XV_RAW },
	{ 0x080E4362, 0x080E4364, XV_RAW },
	{ 0x080E4364, 0x080E4368, XV_POOL },
	{ 0x080E4368, 0x080E4374, XV_TABLE },
	{ 0x080E43B0, 0x080E43B8, XV_POOL },
	{ 0x080E43B8, 0x080E43C8, XV_TABLE },
	{ 0x080E423C, 0x080E4354, XV_RAW },
};
static const XvPair hole_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E38, 0x0800CC52 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
};
static const XvPair hole_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
};
static const XvImm hole_imms[] = {
	{ 0x080E441C, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E444C, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E456C, THUMB_MOVS, 0, 0, 0x1F, 0x98 },   /* its object's type 0x1f: moved, the dispatch's 0x98 */
	{ 0x080E45FA, THUMB_MOVS, 0, 0, 0x20, 0x99 },   /* its object's type 0x20: moved, the dispatch's 0x99 */
	{ 0x080E460A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E98C0, THUMB_MOVS, 0, 0, 0x6A, 0x9A },   /* its object's type 0x6a: moved, the dispatch's 0x9a */
	{ 0x080E98D0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType hole_types[] = {
	{ 4, 0x98, XV_TYPE_MOVED, 0x1F },   /* BN4's fourth-kind 0x1f, moved, the dispatch's 0x98 */
	{ 4, 0x99, XV_TYPE_MOVED, 0x20 },   /* BN4's fourth-kind 0x20, moved, the dispatch's 0x99 */
	{ 4, 0x9A, XV_TYPE_MOVED, 0x6A },   /* BN4's fourth-kind 0x6a, moved, the dispatch's 0x9a */
};
static const XvByte hole_bytes[] = {
	{ 0x080E42B4, 0x09, 0x05 },   /* its table's row 0x6: +0x0 0x9 in BN4, 0x5 in BN6 */
	{ 0x080E42C8, 0x09, 0x05 },   /* its table's row 0x7: +0x0 0x9 in BN4, 0x5 in BN6 */
	{ 0x080E42F0, 0x0B, 0x10 },   /* its table's row 0x9: +0x0 0xb in BN4, 0x10 in BN6 */
	{ 0x080E4304, 0x0B, 0x10 },   /* its table's row 0xa: +0x0 0xb in BN4, 0x10 in BN6 */
	{ 0x080E432C, 0x0B, 0x10 },   /* its table's row 0xc: +0x0 0xb in BN4, 0x10 in BN6 */
};
static const XvSoundCall hole_sound_calls[] = {
	{ 0x080E4394, 0x280 },   /* its sound 0x105: BN4's song at the grown table's slot 0x280 */
	{ 0x080E43E8, 0x281 },   /* its sound 0x106: BN4's song at the grown table's slot 0x281 */
	{ 0x080E447A, 0x17B, true },   /* its sounds 0x107, 0x124: BN4's numbers plus 0x17b, their slots of the grown table (the panel changer's sound as it sets its panels (0x080E4460-0x080E447A): none for its kinds 9 and 0xA (Hole's, DrkLine's: beq past the call), 0x124 for 8 and 0xD (poison: movs r0,#0x25; adds r0,#0xff at 0x080E4476), 0x107 for the rest (movs r0,#8; adds r0,#0xff at 0x080E446A), DrkStage's Holes 0xC) */
};
static const XcSong hole_songs[] = { { 0x105, 0x280 }, { 0x106, 0x281 }, { 0x107, 0x282 }, { 0x124, 0x29F } };

#define HOLE_CODE { .name = "Hole (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x5800), \
	.blocks = hole_blocks, .nblocks = (int)(sizeof hole_blocks / sizeof *hole_blocks), \
	.data = hole_data, .ndata = (int)(sizeof hole_data / sizeof *hole_data), \
	.calls = hole_calls, .ncalls = (int)(sizeof hole_calls / sizeof *hole_calls), \
	.words = hole_words, .nwords = (int)(sizeof hole_words / sizeof *hole_words), \
	.imms = hole_imms, .nimms = (int)(sizeof hole_imms / sizeof *hole_imms), \
	.types = hole_types, .ntypes = (int)(sizeof hole_types / sizeof *hole_types), \
	.sound_calls = hole_sound_calls, .nsound_calls = (int)(sizeof hole_sound_calls / sizeof *hole_sound_calls), \
	.bytes = hole_bytes, .nbytes = (int)(sizeof hole_bytes / sizeof *hole_bytes) }
/* ---- GutsManChip: BN4's navi 0x5 (080B9B1D) as BN6's 0x85; its chips 224 (535), 225 (536), 226 (537) ---- */
/* its object, the fourth kind's 0x10 (080E31E8-080E3328), not moved: BN6's Navi object in its place */
/* the chip's Navi, the first kind's 0x14 (080B999C-080B9B44), which his spawner (080B9B1C) spawns: moved */
/* his battle sprite 2:0x2 (080B99C8): gutsman's, list 2's 0x41 (seat 1) */
/* its sound 0xb0 (080B9A3E): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its chip 226 is a dark chip of BN4's (row 537): a battle it is used in costs 20 max HP */

static const XvBlock gutsmanchip_blocks[] = {
	{ 0x080B999C, 0x080B9B44, XC4_CODE + 0x4060, 0x15E72429u },
};
static const XvData gutsmanchip_data[] = {
	{ 0x080B99AE, 0x080B99B0, XV_RAW },
	{ 0x080B99B0, 0x080B99B4, XV_POOL },
	{ 0x080B99B4, 0x080B99C0, XV_TABLE },
	{ 0x080B9A12, 0x080B9A14, XV_RAW },
	{ 0x080B9A14, 0x080B9A18, XV_POOL },
	{ 0x080B9A18, 0x080B9A28, XV_TABLE },
	{ 0x080B9AEE, 0x080B9AF0, XV_RAW },
	{ 0x080B9AF0, 0x080B9AF4, XV_POOL },
	{ 0x080B9B42, 0x080B9B44, XV_RAW },
};
static const XvPair gutsmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080D0894, XN_BN4_CODE + 0x958 },   /* gutsman's copy of BN4's 080D0894 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
};
static const XvPair gutsmanchip_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm gutsmanchip_imms[] = {
	{ 0x080B99C4, THUMB_MOVS, 2, 0, 0x2, 0x41 },   /* his battle sprite: BN4's list 2 0x2, the moved Navi's 0x41 in BN6 (gutsman's) */
	{ 0x080B9ABA, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080B9ACE, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080B9B20, THUMB_MOVS, 0, 0, 0x14, 0xA0 },   /* the chip's Navi's type 0x14 (the first kind): moved, the dispatch's 0xa0 */
	{ 0x080B9B30, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber gutsmanchip_numbers[] = {
	{ 0x080B9AF0, 0x04050601, 0x04050601 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4), as 0x0405FF01: BN6's own attacks pass the same (five of its pools; GutsMan's states, MegaMan's 0x080F052C and 0x080F0606) */
};
static const XvType gutsmanchip_types[] = {
	{ 1, 0xA0, XV_TYPE_MOVED, 0x14 },   /* BN4's first-kind 0x14, moved, the dispatch's 0xa0 */
};
static const XvSoundCall gutsmanchip_sound_calls[] = {
	{ 0x080B9A3E, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong gutsmanchip_songs[] = { { 0xB0, 0x1E2 } };

#define GUTSMANCHIP_CODE { .name = "GutsManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x6000), \
	.blocks = gutsmanchip_blocks, .nblocks = (int)(sizeof gutsmanchip_blocks / sizeof *gutsmanchip_blocks), \
	.data = gutsmanchip_data, .ndata = (int)(sizeof gutsmanchip_data / sizeof *gutsmanchip_data), \
	.calls = gutsmanchip_calls, .ncalls = (int)(sizeof gutsmanchip_calls / sizeof *gutsmanchip_calls), \
	.words = gutsmanchip_words, .nwords = (int)(sizeof gutsmanchip_words / sizeof *gutsmanchip_words), \
	.imms = gutsmanchip_imms, .nimms = (int)(sizeof gutsmanchip_imms / sizeof *gutsmanchip_imms), \
	.numbers = gutsmanchip_numbers, .nnumbers = (int)(sizeof gutsmanchip_numbers / sizeof *gutsmanchip_numbers), \
	.types = gutsmanchip_types, .ntypes = (int)(sizeof gutsmanchip_types / sizeof *gutsmanchip_types), \
	.sound_calls = gutsmanchip_sound_calls, .nsound_calls = (int)(sizeof gutsmanchip_sound_calls / sizeof *gutsmanchip_sound_calls) }
/* ---- DrkVulcn: BN4's attack 0x1f (080EC843) as BN6's 0xfd; its chips 190 (601) ---- */
/* MegaMan's state 0x1f (080EC842-080EC972), the family of its chips' records: moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its third-kind 0x12: Spreads's copy, the dispatch's 0x12, shared (its spawner copied) */
/* its sound 0xbb (080EC918): BN4's song copied into the grown song table's slot 0x283, on BN4's player 14 */
/* its chip 15 has no row of the registry (the run's by name, or none) */
/* its chip 16 has no row of the registry (the run's by name, or none) */
/* its chip 17 has no row of the registry (the run's by name, or none) */
/* its chip 190 is a dark chip of BN4's (row 601): a battle it is used in costs 20 max HP */
/* its chip 220 has no row of the registry (the run's by name, or none) */

static const XvBlock drkvulcn_blocks[] = {
	{ 0x080EC842, 0x080EC972, XC4_CODE + 0x4212, 0x6C6AADB3u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x4350, 0x6FFE1431u },
	{ 0x080CF596, 0x080CF5B4, XC4_CODE + 0x4382, 0x70AA170Eu },
};
static const XvData drkvulcn_data[] = {
	{ 0x080EC854, 0x080EC858, XV_POOL },
	{ 0x080EC858, 0x080EC864, XV_TABLE },
	{ 0x080EC92C, 0x080EC934, XV_POOL },
	{ 0x080EC934, 0x080EC940, XV_RAW },
};
static const XvPair drkvulcn_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
};
static const XvPair drkvulcn_words[] = {
};
static const XvImm drkvulcn_imms[] = {
	{ 0x080CF5A6, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EC846, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EC86C, THUMB_MOVS, 0, 0, 0xD, 0xA },   /* MegaMan's animation as he fires DrkVulcn: BN4's 0x0D, BN6's 0x0A of its own sprite of him (one frame of 2 in each art) */
	{ 0x080EC87A, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the battle NaviStats' Navi, 0 MegaMan (his arm's kind's high byte by it): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI) */
	{ 0x080EC8D4, THUMB_MOVS, 0, 0, 0x11, 0xD },   /* MegaMan's animation as each of DrkVulcn's shots leaves: BN4's 0x11, BN6's 0x0D of its own sprite of him (FlmLine's fire: frames of 3 and 2 in each art) */
	{ 0x080EC950, THUMB_MOVS, 0, 0, 0xD, 0xA },   /* MegaMan's animation between DrkVulcn's shots: BN4's 0x0D, BN6's 0x0A (one frame of 2 in each art) */
};
static const XvType drkvulcn_types[] = {
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
	{ 3, 0x12, XV_TYPE_SHARED4, 0x12 },   /* BN4's third-kind 0x12, Spreads's copy */
};
static const XvSoundCall drkvulcn_sound_calls[] = {
	{ 0x080EC918, 0x283 },   /* its sound 0xbb: BN4's song at the grown table's slot 0x283 */
};
static const XcSong drkvulcn_songs[] = { { 0xBB, 0x283 } };

#define DRKVULCN_CODE { .name = "DrkVulcn (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x6400), \
	.blocks = drkvulcn_blocks, .nblocks = (int)(sizeof drkvulcn_blocks / sizeof *drkvulcn_blocks), \
	.data = drkvulcn_data, .ndata = (int)(sizeof drkvulcn_data / sizeof *drkvulcn_data), \
	.calls = drkvulcn_calls, .ncalls = (int)(sizeof drkvulcn_calls / sizeof *drkvulcn_calls), \
	.words = drkvulcn_words, .nwords = (int)(sizeof drkvulcn_words / sizeof *drkvulcn_words), \
	.imms = drkvulcn_imms, .nimms = (int)(sizeof drkvulcn_imms / sizeof *drkvulcn_imms), \
	.types = drkvulcn_types, .ntypes = (int)(sizeof drkvulcn_types / sizeof *drkvulcn_types), \
	.sound_calls = drkvulcn_sound_calls, .nsound_calls = (int)(sizeof drkvulcn_sound_calls / sizeof *drkvulcn_sound_calls) }
/* ---- Elem: BN4's attack 0x60 (080EE2AF) as BN6's 0xfe; its chips 25 (637), 26 (638), 126 (662), 128 (663), 213 (697) ---- */
/* MegaMan's state 0x60 (080EE2AE-080EE426), the family of its chips' records: moved */
/* its fourth-kind 0x1f (080E4354-080E4584): no BN6 type of its body, moved with him */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 3:0xe (080CE320): BN6's 3:0x87, copied */
/* its table 080E423C's row 0x1: +0x0 0x8, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its table 080E423C's row 0x4: +0x0 0xa, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its table 080E423C's row 0x5: +0x0 0x5, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its sound 0x105 (080E4394): BN4's song copied into the grown song table's slot 0x280, on BN4's player 15 */
/* its sound 0x106 (080E43E8): BN4's song copied into the grown song table's slot 0x281, on BN4's player 14 */
/* its sound 0x107 (080E447A, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x282, on BN4's player 22 */
/* its sound 0x124 (080E447A, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x29f, on BN4's player 18 */
/* its sound 0xa8 (080EE394, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x285, on BN4's player 9 */
/* its sound 0x14c (080EE394, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x329, on BN4's player 9 */
/* its chip 213 is a dark chip of BN4's (row 697): a battle it is used in costs 20 max HP */

static const XvBlock elem_blocks[] = {
	{ 0x080EE2AE, 0x080EE426, XC4_CODE + 0x43A2, 0xB0B60FB4u },
	{ 0x080CE2D8, 0x080CE4D0, XC4_CODE + 0x4520, 0x00B1870Eu },
	{ 0x080E4354, 0x080E4584, XC4_CODE + 0x4720, 0xCF968AD5u },
	{ 0x080E423C, 0x080E4354, XC4_CODE + 0x4950, 0x77CB1EA6u },
	{ 0x08014446, 0x0801447A, XC4_CODE + 0x4A72, 0x6AADAE25u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x4AB0, 0x6FFE1431u },
};
static const XvData elem_data[] = {
	{ 0x080EE2C0, 0x080EE2C4, XV_POOL },
	{ 0x080EE2C4, 0x080EE2CC, XV_TABLE },
	{ 0x080EE3BA, 0x080EE3C0, XV_RAW },
	{ 0x080EE3C0, 0x080EE3D0, XV_POOL },
	{ 0x080EE3D0, 0x080EE3FC, XV_RAW },
	{ 0x080CE2F6, 0x080CE2F8, XV_RAW },
	{ 0x080CE2F8, 0x080CE2FC, XV_POOL },
	{ 0x080CE2FC, 0x080CE308, XV_TABLE },
	{ 0x080CE440, 0x080CE444, XV_POOL },
	{ 0x080CE444, 0x080CE44C, XV_TABLE },
	{ 0x080E4362, 0x080E4364, XV_RAW },
	{ 0x080E4364, 0x080E4368, XV_POOL },
	{ 0x080E4368, 0x080E4374, XV_TABLE },
	{ 0x080E43B0, 0x080E43B8, XV_POOL },
	{ 0x080E43B8, 0x080E43C8, XV_TABLE },
	{ 0x080E423C, 0x080E4354, XV_RAW },
};
static const XvPair elem_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E38, 0x0800CC52 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x08012886, 0x08019F86 },   /* project:fireman, LAYOUT */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
};
static const XvPair elem_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm elem_imms[] = {
	{ 0x080CE31E, THUMB_MOVS, 2, 0, 0xE, 0x87 },   /* its object's sprite: list 3 0xe in BN4, 0x87 in BN6 (copied) */
	{ 0x080CE358, THUMB_LDRB, 0, 5, 0xE, 0xF },   /* its palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element) */
	{ 0x080CE3D2, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE47E, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE486, THUMB_LDRB, 7, 5, 0xE, 0xF },   /* its palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element) */
	{ 0x080CE4B0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE4BC, THUMB_STRB, 7, 0, 0xE, 0xF },   /* the flame's spawner (SHARED3's 0x09, FireSoul's copy): the object it spawned: palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element, which BN4's +0x17 store before it set) */
	{ 0x080E441C, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E444C, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E456C, THUMB_MOVS, 0, 0, 0x1F, 0x9B },   /* its object's type 0x1f: moved, the dispatch's 0x9b */
	{ 0x080EE2B2, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EE2E0, THUMB_LDRB, 0, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080EE344, THUMB_MOVS, 0, 0, 0xD, 0xA },   /* MegaMan's animation as he fires an Elem chip: BN4's 0x0D, BN6's 0x0A of its own sprite of him (one frame of 2 in each art) */
	{ 0x080EE34E, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the battle NaviStats' Navi, 0 MegaMan (his arm's kind's high byte by it): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI) */
};
static const XvType elem_types[] = {
	{ 3, 0x09, XV_TYPE_MOVED4, 0x09 },   /* BN4's third-kind 0x9, moved, the chips' page */
	{ 4, 0x9B, XV_TYPE_MOVED, 0x1F },   /* BN4's fourth-kind 0x1f, moved, the dispatch's 0x9b */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite elem_sprites[] = {
	{ 3, 0x0E, 3, 0x87, XC4_ROOM_ROW(46), 0x900 },   /* BN4's 3:0xe, the room's row 46 */
};
static const XvByte elem_bytes[] = {
	{ 0x080E42B4, 0x09, 0x05 },   /* its table's row 0x6: +0x0 0x9 in BN4, 0x5 in BN6 */
	{ 0x080E42C8, 0x09, 0x05 },   /* its table's row 0x7: +0x0 0x9 in BN4, 0x5 in BN6 */
	{ 0x080E42F0, 0x0B, 0x10 },   /* its table's row 0x9: +0x0 0xb in BN4, 0x10 in BN6 */
	{ 0x080E4304, 0x0B, 0x10 },   /* its table's row 0xa: +0x0 0xb in BN4, 0x10 in BN6 */
	{ 0x080E432C, 0x0B, 0x10 },   /* its table's row 0xc: +0x0 0xb in BN4, 0x10 in BN6 */
};
static const XvSoundCall elem_sound_calls[] = {
	{ 0x080E4394, 0x280 },   /* its sound 0x105: BN4's song at the grown table's slot 0x280 */
	{ 0x080E43E8, 0x281 },   /* its sound 0x106: BN4's song at the grown table's slot 0x281 */
	{ 0x080E447A, 0x17B, true },   /* its sounds 0x107, 0x124: BN4's numbers plus 0x17b, their slots of the grown table (the panel changer's sound as it sets its panels (0x080E4460-0x080E447A): none for its kinds 9 and 0xA (Hole's, DrkLine's: beq past the call), 0x124 for 8 and 0xD (poison: movs r0,#0x25; adds r0,#0xff at 0x080E4476), 0x107 for the rest (movs r0,#8; adds r0,#0xff at 0x080E446A), DrkStage's Holes 0xC) */
	{ 0x080EE394, 0x1DD, true },   /* its sounds 0xa8, 0x14c: BN4's numbers plus 0x1dd, their slots of the grown table (the Elem chips' shot's sound (0x080EE386-0x080EE394): 0xA8 (movs r0,#0xa8 at 0x080EE386) where the state's +0xF lacks 4, 0x14C (movs r0,#0x4d; adds r0,#0xff at 0x080EE390) where it holds it; neither BN6's song, each copied at its number plus 0x1DD: 0x285 in the dark chips' range, 0x329 claimed beside it) */
};
static const XcSong elem_songs[] = { { 0x105, 0x280 }, { 0x106, 0x281 }, { 0x107, 0x282 }, { 0x124, 0x29F }, { 0xA8, 0x285 }, { 0x14C, 0x329 } };

#define ELEM_CODE { .name = "Elem (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x6800), \
	.blocks = elem_blocks, .nblocks = (int)(sizeof elem_blocks / sizeof *elem_blocks), \
	.data = elem_data, .ndata = (int)(sizeof elem_data / sizeof *elem_data), \
	.calls = elem_calls, .ncalls = (int)(sizeof elem_calls / sizeof *elem_calls), \
	.words = elem_words, .nwords = (int)(sizeof elem_words / sizeof *elem_words), \
	.imms = elem_imms, .nimms = (int)(sizeof elem_imms / sizeof *elem_imms), \
	.types = elem_types, .ntypes = (int)(sizeof elem_types / sizeof *elem_types), \
	.sound_calls = elem_sound_calls, .nsound_calls = (int)(sizeof elem_sound_calls / sizeof *elem_sound_calls), \
	.sprites = elem_sprites, .nsprites = (int)(sizeof elem_sprites / sizeof *elem_sprites), \
	.bytes = elem_bytes, .nbytes = (int)(sizeof elem_bytes / sizeof *elem_bytes) }
/* ---- PitRng: BN4's misc 0xd (080E9A37) as BN6's 0x8d; its chips 332 (611), 333 (612), 334 (613) ---- */
/* its routine (080E9A36) lies in the fourth-kind 0x6c's code (080E999C-080E9A50), which it spawns: moved */
/* its third-kind 0x32: Boomer's copy, the dispatch's 0x32, shared (its spawner copied) */
/* its chip 332 (id 611) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 333 (id 612) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 334 (id 613) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock pitrng_blocks[] = {
	{ 0x080E999C, 0x080E9A50, XC4_CODE + 0x4AE0, 0xA5D50BFEu },
	{ 0x080D3430, 0x080D344E, XC4_CODE + 0x4BA0, 0x1CB27713u },
};
static const XvData pitrng_data[] = {
	{ 0x080E99AA, 0x080E99AC, XV_RAW },
	{ 0x080E99AC, 0x080E99B0, XV_POOL },
	{ 0x080E99B0, 0x080E99BC, XV_TABLE },
	{ 0x080E99D6, 0x080E99D8, XV_RAW },
	{ 0x080E99D8, 0x080E99DC, XV_POOL },
	{ 0x080E99DC, 0x080E99E4, XV_TABLE },
};
static const XvPair pitrng_calls[] = {
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
};
static const XvPair pitrng_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm pitrng_imms[] = {
	{ 0x080D3444, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E9A12, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E9A3A, THUMB_MOVS, 0, 0, 0x6C, 0x9C },   /* its object's type 0x6c: moved, the dispatch's 0x9c */
	{ 0x080E9A46, THUMB_STRB, 2, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType pitrng_types[] = {
	{ 4, 0x9C, XV_TYPE_MOVED, 0x6C },   /* BN4's fourth-kind 0x6c, moved, the dispatch's 0x9c */
	{ 3, 0x32, XV_TYPE_SHARED4, 0x32 },   /* BN4's third-kind 0x32, Boomer's copy */
};

#define PITRNG_CODE { .name = "PitRng (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x6C00), \
	.blocks = pitrng_blocks, .nblocks = (int)(sizeof pitrng_blocks / sizeof *pitrng_blocks), \
	.data = pitrng_data, .ndata = (int)(sizeof pitrng_data / sizeof *pitrng_data), \
	.calls = pitrng_calls, .ncalls = (int)(sizeof pitrng_calls / sizeof *pitrng_calls), \
	.words = pitrng_words, .nwords = (int)(sizeof pitrng_words / sizeof *pitrng_words), \
	.imms = pitrng_imms, .nimms = (int)(sizeof pitrng_imms / sizeof *pitrng_imms), \
	.types = pitrng_types, .ntypes = (int)(sizeof pitrng_types / sizeof *pitrng_types) }
/* ---- FirePlus: BN4's support 0x4c (080EAD2F) as BN6's 0xcc; its chips 285 (563) ---- */
/* its fourth-kind 0x7f (080EAC98-080EAD54), which its routine (080EAD2E) spawns: moved */
/* its fourth-kind 0x1f (080E4354-080E4584): no BN6 type of its body, moved with him */
/* its table 080E423C's row 0x1: +0x0 0x8, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its table 080E423C's row 0x4: +0x0 0xa, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its table 080E423C's row 0x5: +0x0 0x5, none of BN6's, left as BN4's (+0 a row's panel type: BN4's plain 2, poison 4, grass 6 and ice 7 BN6's numbers too, its holy 9 BN6's 5 (BN4_PANEL_HOLY: BN6's 5's word), its Hole 0xB the engine's 16 (XPANEL_HOLE); its 5, 8 and 0xA (rows 5, 1 and 4) BN6 has none of, rows no moved chip's parameter names (docs/rom/bn4.md, The panel changer and the Hole panel)) */
/* its sound 0x105 (080E4394): BN4's song copied into the grown song table's slot 0x280, on BN4's player 15 */
/* its sound 0x106 (080E43E8): BN4's song copied into the grown song table's slot 0x281, on BN4's player 14 */
/* its sound 0x107 (080E447A, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x282, on BN4's player 22 */
/* its sound 0x124 (080E447A, one of the call's: SOUND_ADDS): BN4's song copied into the grown song table's slot 0x29f, on BN4's player 18 */
/* its chip 286 (id 564) sits out: ThunPlus, left out by the owner's call 12 (docs/multirom/bn4-chips.md): no chip's damage changes, a HUD icon alone */
/* its chip 287 (id 565) sits out: AquaPowr, left out by the owner's call 12 */
/* its chip 288 (id 566) sits out: WoodPowr, left out by the owner's call 12 */

static const XvBlock fireplus_blocks[] = {
	{ 0x080EAC98, 0x080EAD54, XC4_CODE + 0x4BC0, 0x4F5D5678u },
	{ 0x080E4354, 0x080E4584, XC4_CODE + 0x4C80, 0xCF968AD5u },
	{ 0x080E423C, 0x080E4354, XC4_CODE + 0x4EB0, 0x77CB1EA6u },
};
static const XvData fireplus_data[] = {
	{ 0x080EACA6, 0x080EACA8, XV_RAW },
	{ 0x080EACA8, 0x080EACAC, XV_POOL },
	{ 0x080EACAC, 0x080EACB8, XV_TABLE },
	{ 0x080EACC6, 0x080EACC8, XV_RAW },
	{ 0x080EACC8, 0x080EACCC, XV_POOL },
	{ 0x080EACCC, 0x080EACDC, XV_TABLE },
	{ 0x080EAD50, 0x080EAD54, XV_POOL },
	{ 0x080E4362, 0x080E4364, XV_RAW },
	{ 0x080E4364, 0x080E4368, XV_POOL },
	{ 0x080E4368, 0x080E4374, XV_TABLE },
	{ 0x080E43B0, 0x080E43B8, XV_POOL },
	{ 0x080E43B8, 0x080E43C8, XV_TABLE },
	{ 0x080E423C, 0x080E4354, XV_RAW },
};
static const XvPair fireplus_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E38, 0x0800CC52 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BFF4, XC_STUBS },   /* the user's battle data by his side (0x02035B20 + 0xC0 a side), where the object stores its four timers (+0x3C to +0x42: its element's 480, the rest 0). BN6 keeps other fields there and reads the timers nowhere (BN4's one reader is its HUD's icon, 0x08014CC0, which BN6 has none of), so the call is the stub that returns 0 and the four stores go to 0x3C-0x42, the BIOS's addresses, which take no store: the timers are not kept */
};
static const XvPair fireplus_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
};
static const XvImm fireplus_imms[] = {
	{ 0x080E441C, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E444C, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E456C, THUMB_MOVS, 0, 0, 0x1F, 0x9D },   /* its object's type 0x1f: moved, the dispatch's 0x9d */
	{ 0x080EAD32, THUMB_MOVS, 0, 0, 0x7F, 0x9E },   /* its object's type 0x7f: moved, the dispatch's 0x9e */
	{ 0x080EAD42, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType fireplus_types[] = {
	{ 4, 0x9D, XV_TYPE_MOVED, 0x1F },   /* BN4's fourth-kind 0x1f, moved, the dispatch's 0x9d */
	{ 4, 0x9E, XV_TYPE_MOVED, 0x7F },   /* BN4's fourth-kind 0x7f, moved, the dispatch's 0x9e */
};
static const XvByte fireplus_bytes[] = {
	{ 0x080E42B4, 0x09, 0x05 },   /* its table's row 0x6: +0x0 0x9 in BN4, 0x5 in BN6 */
	{ 0x080E42C8, 0x09, 0x05 },   /* its table's row 0x7: +0x0 0x9 in BN4, 0x5 in BN6 */
	{ 0x080E42F0, 0x0B, 0x10 },   /* its table's row 0x9: +0x0 0xb in BN4, 0x10 in BN6 */
	{ 0x080E4304, 0x0B, 0x10 },   /* its table's row 0xa: +0x0 0xb in BN4, 0x10 in BN6 */
	{ 0x080E432C, 0x0B, 0x10 },   /* its table's row 0xc: +0x0 0xb in BN4, 0x10 in BN6 */
};
static const XvSoundCall fireplus_sound_calls[] = {
	{ 0x080E4394, 0x280 },   /* its sound 0x105: BN4's song at the grown table's slot 0x280 */
	{ 0x080E43E8, 0x281 },   /* its sound 0x106: BN4's song at the grown table's slot 0x281 */
	{ 0x080E447A, 0x17B, true },   /* its sounds 0x107, 0x124: BN4's numbers plus 0x17b, their slots of the grown table (the panel changer's sound as it sets its panels (0x080E4460-0x080E447A): none for its kinds 9 and 0xA (Hole's, DrkLine's: beq past the call), 0x124 for 8 and 0xD (poison: movs r0,#0x25; adds r0,#0xff at 0x080E4476), 0x107 for the rest (movs r0,#8; adds r0,#0xff at 0x080E446A), DrkStage's Holes 0xC) */
};
static const XcSong fireplus_songs[] = { { 0x105, 0x280 }, { 0x106, 0x281 }, { 0x107, 0x282 }, { 0x124, 0x29F } };

#define FIREPLUS_CODE { .name = "FirePlus (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x7000), \
	.blocks = fireplus_blocks, .nblocks = (int)(sizeof fireplus_blocks / sizeof *fireplus_blocks), \
	.data = fireplus_data, .ndata = (int)(sizeof fireplus_data / sizeof *fireplus_data), \
	.calls = fireplus_calls, .ncalls = (int)(sizeof fireplus_calls / sizeof *fireplus_calls), \
	.words = fireplus_words, .nwords = (int)(sizeof fireplus_words / sizeof *fireplus_words), \
	.imms = fireplus_imms, .nimms = (int)(sizeof fireplus_imms / sizeof *fireplus_imms), \
	.types = fireplus_types, .ntypes = (int)(sizeof fireplus_types / sizeof *fireplus_types), \
	.sound_calls = fireplus_sound_calls, .nsound_calls = (int)(sizeof fireplus_sound_calls / sizeof *fireplus_sound_calls), \
	.bytes = fireplus_bytes, .nbytes = (int)(sizeof fireplus_bytes / sizeof *fireplus_bytes) }
/* ---- DarkBomb: BN4's attack 0x9 (080EB3FF) as BN6's 0xfc; its chips 189 (696) ---- */
/* MegaMan's state 0x9 (080EB3FE-080EB51E), the family of its chips' records: moved */
/* its subfamily 0x2's entry (080CE2B8) lies in the third-kind 0x8's code (080CE0A4-080CE2D8): moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 3:0x2: list 3 0x77, as Spreads copied it */
/* its sprite 3:0x2 (080CE0D0): BN6's 3:0x77, copied */
/* its sprite 3:0x11 (080CE4FC): BN6's 3:0x88, copied */
/* its sprite 5:0x12 (080CF32C): BN6's 5:0xe4, copied */
/* its effect 0x2b's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x2b (its table 080CE277's): BN6's 0xc3, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x1: 0xcc, as MokoRus moved it */
/* its effect 0x1's sprite 5:0x2 is listed by MokoRus (5:0xec): installed with it */
/* its effect 0x1: BN6's 0xcc, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x2b's sprite 5:0x0, which PropBom lists: listed by it too, the same number (5:0xe7), as its effect's row needs its sprite among its own */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0x90 (080EB454): BN4's song copied into the grown song table's slot 0x206, on BN4's player 8 */
/* its sound 0xa9 (080CE546): BN4's song copied into the grown song table's slot 0x286, on BN4's player 9 */
/* its sound 0xbd (080CF34E): BN4's song copied into the grown song table's slot 0x287, on BN4's player 11 */
/* its chip 189 is a dark chip of BN4's (row 696): a battle it is used in costs 20 max HP */

static const XvBlock darkbomb_blocks[] = {
	{ 0x080EB3FE, 0x080EB51E, XC4_CODE + 0x4FD2, 0x5D011E1Au },
	{ 0x080CE0A4, 0x080CE2D8, XC4_CODE + 0x5100, 0x1ACC68FCu },
	{ 0x080CE4D0, 0x080CE6E0, XC4_CODE + 0x5340, 0x842E9CE2u },
	{ 0x080CF300, 0x080CF420, XC4_CODE + 0x5550, 0x067A9553u },
	{ 0x080CE088, 0x080CE0A4, XC4_CODE + 0x5670, 0x0603CAF7u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x5690, 0x6FFE1431u },
};
static const XvData darkbomb_data[] = {
	{ 0x080EB410, 0x080EB414, XV_POOL },
	{ 0x080EB414, 0x080EB41C, XV_TABLE },
	{ 0x080EB4BA, 0x080EB4BC, XV_RAW },
	{ 0x080EB4BC, 0x080EB4C4, XV_POOL },
	{ 0x080EB4C4, 0x080EB4D0, XV_POOL },
	{ 0x080EB4D0, 0x080EB500, XV_RAW },
	{ 0x080CE0B6, 0x080CE0B8, XV_RAW },
	{ 0x080CE0B8, 0x080CE0BC, XV_POOL },
	{ 0x080CE0BC, 0x080CE0C8, XV_TABLE },
	{ 0x080CE130, 0x080CE134, XV_POOL },
	{ 0x080CE182, 0x080CE184, XV_RAW },
	{ 0x080CE184, 0x080CE188, XV_POOL },
	{ 0x080CE188, 0x080CE190, XV_TABLE },
	{ 0x080CE24C, 0x080CE264, XV_RAW },
	{ 0x080CE264, 0x080CE270, XV_POOL },
	{ 0x080CE270, 0x080CE280, XV_RAW },
	{ 0x080CE2D6, 0x080CE2D8, XV_RAW },
	{ 0x080CE4E2, 0x080CE4E4, XV_RAW },
	{ 0x080CE4E4, 0x080CE4E8, XV_POOL },
	{ 0x080CE4E8, 0x080CE4F4, XV_TABLE },
	{ 0x080CE5AE, 0x080CE6E0, XV_RAW },
	{ 0x080CF312, 0x080CF314, XV_RAW },
	{ 0x080CF314, 0x080CF318, XV_POOL },
	{ 0x080CF318, 0x080CF324, XV_TABLE },
	{ 0x080CF3B0, 0x080CF3B4, XV_POOL },
	{ 0x080CF3B4, 0x080CF3B8, XV_RAW },
	{ 0x080CF3D8, 0x080CF3DC, XV_POOL },
	{ 0x080CF3DC, 0x080CF420, XV_RAW },
	{ 0x080CE088, 0x080CE0A4, XV_RAW },
};
static const XvPair darkbomb_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB14, 0x0800E24C },   /* search, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801457E, 0x0801BD3C },   /* search, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair darkbomb_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080D2749, 0x0810A953 },   /* its subfamily 0x3's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D3A59, 0x0810A953 },   /* its subfamily 0x4's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D5B63, 0x0810A953 },   /* its subfamily 0x5's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D645F, 0x0810A953 },   /* its subfamily 0x6's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DC30D, 0x0810A953 },   /* its subfamily 0x7's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DCA7D, 0x0810A953 },   /* its subfamily 0x8's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DEEF3, 0x0810A953 },   /* its subfamily 0x9's entry, which no chip of the unit names: BN6's null routine */
};
static const XvImm darkbomb_imms[] = {
	{ 0x080CE0CC, THUMB_MOVS, 2, 0, 0x2, 0x77 },   /* its object's sprite: list 3 0x2 in BN4, 0x77 in BN6 (copied) */
	{ 0x080CE14E, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE16A, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080CE1E8, THUMB_STRB, 0, 7, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080CE1EA, THUMB_STRB, 1, 7, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080CE20A, THUMB_LDRB, 0, 7, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080CE20C, THUMB_LDRB, 1, 7, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080CE216, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080CE230, THUMB_MOVS, 4, 0, 0x1, 0xCC },   /* its effect: 0x1 in BN4, 0xcc in BN6 (moved) */
	{ 0x080CE290, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE2A8, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE2CA, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE4F8, THUMB_MOVS, 2, 0, 0x11, 0x88 },   /* its object's sprite: list 3 0x11 in BN4, 0x88 in BN6 (copied) */
	{ 0x080CE570, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE5A2, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CF328, THUMB_MOVS, 2, 0, 0x12, 0xE4 },   /* its object's sprite: list 5 0x12 in BN4, 0xe4 in BN6 (copied) */
	{ 0x080CF386, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CF3CC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EB402, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvNumber darkbomb_numbers[] = {
	{ 0x080CF3D8, 0x0A05FF01, 0x0A05FF01 },   /* DarkBomb's bomb's blast's hit word (BN4 0x080CF38A, r4 of the hit area's spawn 0x080CD7E2): its bits, its reach and its frames, bytes of a number as PropBom's */
};
static const XvType darkbomb_types[] = {
	{ 3, 0x08, XV_TYPE_MOVED4, 0x08 },   /* BN4's third-kind 0x8, moved, the chips' page */
	{ 3, 0x0A, XV_TYPE_MOVED4, 0x0A },   /* BN4's third-kind 0xa, moved, the chips' page */
	{ 3, 0x11, XV_TYPE_MOVED4, 0x11 },   /* BN4's third-kind 0x11, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite darkbomb_sprites[] = {
	{ 3, 0x11, 3, 0x88, XC4_ROOM_ROW(47), 0xD00 },   /* BN4's 3:0x11, the room's row 47 */
	{ 5, 0x12, 5, 0xE4, XC4_ROOM_ROW(48), 0x1800 },   /* BN4's 5:0x12, the room's row 48 */
	{ 5, 0x00, 5, 0xE7, XC4_ROOM_ROW(49), 0x1C00 },   /* BN4's 5:0x0, the room's row 49 */
};
static const XvId darkbomb_effects[] = { { 0x2B, 0xC3 } };
static const XvByte darkbomb_bytes[] = {
	{ 0x080CE27D, 0x2B, 0xC3 },   /* its table's kind 0x6's effect: 0x2b in BN4, 0xc3 in BN6 (moved) */
};
static const XvSoundCall darkbomb_sound_calls[] = {
	{ 0x080EB454, 0x206 },   /* its sound 0x90: BN4's song at the grown table's slot 0x206 */
	{ 0x080CE546, 0x286 },   /* its sound 0xa9: BN4's song at the grown table's slot 0x286 */
	{ 0x080CF34E, 0x287 },   /* its sound 0xbd: BN4's song at the grown table's slot 0x287 */
};
static const XcSong darkbomb_songs[] = { { 0x70, 0x3A }, { 0x90, 0x206 }, { 0xA9, 0x286 }, { 0xBD, 0x287 } };

#define DARKBOMB_CODE { .name = "DarkBomb (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x7400), \
	.blocks = darkbomb_blocks, .nblocks = (int)(sizeof darkbomb_blocks / sizeof *darkbomb_blocks), \
	.data = darkbomb_data, .ndata = (int)(sizeof darkbomb_data / sizeof *darkbomb_data), \
	.calls = darkbomb_calls, .ncalls = (int)(sizeof darkbomb_calls / sizeof *darkbomb_calls), \
	.words = darkbomb_words, .nwords = (int)(sizeof darkbomb_words / sizeof *darkbomb_words), \
	.imms = darkbomb_imms, .nimms = (int)(sizeof darkbomb_imms / sizeof *darkbomb_imms), \
	.numbers = darkbomb_numbers, .nnumbers = (int)(sizeof darkbomb_numbers / sizeof *darkbomb_numbers), \
	.types = darkbomb_types, .ntypes = (int)(sizeof darkbomb_types / sizeof *darkbomb_types), \
	.sound_calls = darkbomb_sound_calls, .nsound_calls = (int)(sizeof darkbomb_sound_calls / sizeof *darkbomb_sound_calls), \
	.sprites = darkbomb_sprites, .nsprites = (int)(sizeof darkbomb_sprites / sizeof *darkbomb_sprites), \
	.effects = darkbomb_effects, .neffects = (int)(sizeof darkbomb_effects / sizeof *darkbomb_effects), \
	.bytes = darkbomb_bytes, .nbytes = (int)(sizeof darkbomb_bytes / sizeof *darkbomb_bytes) }
/* ---- GutPnch: BN4's navi 0x36 (080C85C3) as BN6's 0xb6; its chips 154 (668), 155 (669), 156 (670) ---- */
/* its object, the fourth kind's 0x64 (080E90CC-080E9200), not moved: BN6's Navi object in its place */
/* its object plays 0xb0 as it steps MegaMan in (080E91BC), BN6's Navi object none: the unit's step_in */
/* the chip's Navi, the first kind's 0x42 (080C83F8-080C85E8), which his spawner (080C85C2) spawns: moved */
/* his battle sprite 2:0x2 (080C8424): gutsman's, list 2's 0x41 (seat 1) */
/* its sound 0xa4 (080C8534): BN4's song copied into the grown song table's slot 0x207, on BN4's player 9 */
/* its sound 0xb0 (080C849A): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */

static const XvBlock gutpnch_blocks[] = {
	{ 0x080C83F8, 0x080C85E8, XC4_CODE + 0x56C0, 0x328E9BC4u },
};
static const XvData gutpnch_data[] = {
	{ 0x080C840A, 0x080C840C, XV_RAW },
	{ 0x080C840C, 0x080C8410, XV_POOL },
	{ 0x080C8410, 0x080C841C, XV_TABLE },
	{ 0x080C846E, 0x080C8470, XV_RAW },
	{ 0x080C8470, 0x080C8474, XV_POOL },
	{ 0x080C8474, 0x080C8484, XV_TABLE },
	{ 0x080C84F6, 0x080C84F8, XV_RAW },
	{ 0x080C84F8, 0x080C84FC, XV_POOL },
	{ 0x080C84FC, 0x080C8508, XV_TABLE },
	{ 0x080C856E, 0x080C8570, XV_RAW },
	{ 0x080C8570, 0x080C8574, XV_POOL },
};
static const XvPair gutpnch_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
};
static const XvPair gutpnch_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm gutpnch_imms[] = {
	{ 0x080C8420, THUMB_MOVS, 2, 0, 0x2, 0x41 },   /* his battle sprite: BN4's list 2 0x2, the moved Navi's 0x41 in BN6 (gutsman's) */
	{ 0x080C855A, THUMB_MOVS, 7, 0, 0x21, 0x61 },   /* its punch's hit's bits (the collision region's r7): struck and pushed is bit 0x01 with a push bit in BN4 (BN4_STRUCK_PUSHED), bit 0x40 with one in BN6 (BN6_STRUCK_PUSHED) */
	{ 0x080C85C6, THUMB_MOVS, 0, 0, 0x42, 0xA1 },   /* the chip's Navi's type 0x42 (the first kind): moved, the dispatch's 0xa1 */
	{ 0x080C85D6, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber gutpnch_numbers[] = {
	{ 0x080C8570, 0x04050601, 0x04050601 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4), as 0x0405FF01: BN6's own attacks pass the same (five of its pools; GutsMan's states, MegaMan's 0x080F052C and 0x080F0606) */
};
static const XvType gutpnch_types[] = {
	{ 1, 0xA1, XV_TYPE_MOVED, 0x42 },   /* BN4's first-kind 0x42, moved, the dispatch's 0xa1 */
};
static const XvSoundCall gutpnch_sound_calls[] = {
	{ 0x080C8534, 0x207 },   /* its sound 0xa4: BN4's song at the grown table's slot 0x207 */
	{ 0x080C849A, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong gutpnch_songs[] = { { 0xA4, 0x207 }, { 0xB0, 0x1E2 } };

#define GUTPNCH_CODE { .name = "GutPnch (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x7800), \
	.blocks = gutpnch_blocks, .nblocks = (int)(sizeof gutpnch_blocks / sizeof *gutpnch_blocks), \
	.data = gutpnch_data, .ndata = (int)(sizeof gutpnch_data / sizeof *gutpnch_data), \
	.calls = gutpnch_calls, .ncalls = (int)(sizeof gutpnch_calls / sizeof *gutpnch_calls), \
	.words = gutpnch_words, .nwords = (int)(sizeof gutpnch_words / sizeof *gutpnch_words), \
	.imms = gutpnch_imms, .nimms = (int)(sizeof gutpnch_imms / sizeof *gutpnch_imms), \
	.numbers = gutpnch_numbers, .nnumbers = (int)(sizeof gutpnch_numbers / sizeof *gutpnch_numbers), \
	.types = gutpnch_types, .ntypes = (int)(sizeof gutpnch_types / sizeof *gutpnch_types), \
	.sound_calls = gutpnch_sound_calls, .nsound_calls = (int)(sizeof gutpnch_sound_calls / sizeof *gutpnch_sound_calls) }
/* ---- BugCurse: BN4's support 0x2a (080E825F) as BN6's 0xaa; its chips 303 (730) ---- */
/* its fourth-kind 0x56 (080E81C4-080E8284), which its routine (080E825E) spawns: moved */
/* its sprite 3:0x3f (080DD3C8): BN6's 3:0x89, copied */
/* its sound 0x141 (080DD40C): BN4's song copied into the grown song table's slot 0x288, on BN4's player 25 */
/* its chip 303 is a dark chip of BN4's (row 730): a battle it is used in costs 20 max HP */

static const XvBlock bugcurse_blocks[] = {
	{ 0x080E81C4, 0x080E8284, XC4_CODE + 0x58B0, 0x5CEAD780u },
	{ 0x080DD39C, 0x080DD538, XC4_CODE + 0x5970, 0x94A97B07u },
	{ 0x08014446, 0x0801447A, XC4_CODE + 0x5B12, 0x6AADAE25u },
};
static const XvData bugcurse_data[] = {
	{ 0x080E81D2, 0x080E81D4, XV_RAW },
	{ 0x080E81D4, 0x080E81D8, XV_POOL },
	{ 0x080E81D8, 0x080E81E4, XV_TABLE },
	{ 0x080E81F2, 0x080E81F4, XV_RAW },
	{ 0x080E81F4, 0x080E81F8, XV_POOL },
	{ 0x080E81F8, 0x080E8208, XV_TABLE },
	{ 0x080E8280, 0x080E8284, XV_POOL },
	{ 0x080DD3AE, 0x080DD3B0, XV_RAW },
	{ 0x080DD3B0, 0x080DD3B4, XV_POOL },
	{ 0x080DD3B4, 0x080DD3C0, XV_TABLE },
	{ 0x080DD428, 0x080DD42C, XV_POOL },
	{ 0x080DD42C, 0x080DD434, XV_TABLE },
	{ 0x080DD490, 0x080DD494, XV_POOL },
	{ 0x080DD494, 0x080DD498, XV_RAW },
	{ 0x080DD4F6, 0x080DD4F8, XV_RAW },
	{ 0x080DD4F8, 0x080DD4FC, XV_POOL },
	{ 0x080DD4FC, 0x080DD516, XV_RAW },
	{ 0x080DD530, 0x080DD538, XV_POOL },
};
static const XvPair bugcurse_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800C456, XC4_FIRST_ACTOR },   /* the other side's object (r0 the side): BN4's first of the other side's three in its battle state (+0x48 on), a virus too; BN6's twin, its side's MegaMan alone (0x080103BC), finds none against viruses, so the curse would not be cast: the project's own routine, a side's first of its four in BN6's battle state (+0xD0 + side x 0x10) */
	{ 0x0800D772, 0x080136CC },   /* project:project:chips, SAME */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
};
static const XvPair bugcurse_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm bugcurse_imms[] = {
	{ 0x080DD3C6, THUMB_MOVS, 2, 0, 0x3F, 0x89 },   /* its object's sprite: list 3 0x3f in BN4, 0x89 in BN6 (copied) */
	{ 0x080DD4AC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DD4D4, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* BugCurse's curse placed by the other side's battle NaviStats' Navi (its offsets by Navi at 0x080DD4FC): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI), 0 for a virus side in both */
	{ 0x080DD522, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E8238, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E8262, THUMB_MOVS, 0, 0, 0x56, 0x9F },   /* its object's type 0x56: moved, the dispatch's 0x9f */
	{ 0x080E8272, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber bugcurse_numbers[] = {
	{ 0x080DD534, 0x0605FF01, 0x0605FF01 },   /* BugCurse's curse's hit word (BN4 0x080DD528, r4 of the hit area's spawn 0x080CD7E2): its bits, its reach and its frames, bytes of a number as PropBom's */
};
static const XvType bugcurse_types[] = {
	{ 3, 0x80, XV_TYPE_MOVED4, 0x80 },   /* BN4's third-kind 0x80, moved, the chips' page */
	{ 4, 0x9F, XV_TYPE_MOVED, 0x56 },   /* BN4's fourth-kind 0x56, moved, the dispatch's 0x9f */
};
static const XvSprite bugcurse_sprites[] = {
	{ 3, 0x3F, 3, 0x89, XC4_ROOM_ROW(50), 0x1100 },   /* BN4's 3:0x3f, the room's row 50 */
};
static const XvSoundCall bugcurse_sound_calls[] = {
	{ 0x080DD40C, 0x288 },   /* its sound 0x141: BN4's song at the grown table's slot 0x288 */
};
static const XcSong bugcurse_songs[] = { { 0x141, 0x288 } };

#define BUGCURSE_CODE { .name = "BugCurse (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x7C00), \
	.blocks = bugcurse_blocks, .nblocks = (int)(sizeof bugcurse_blocks / sizeof *bugcurse_blocks), \
	.data = bugcurse_data, .ndata = (int)(sizeof bugcurse_data / sizeof *bugcurse_data), \
	.calls = bugcurse_calls, .ncalls = (int)(sizeof bugcurse_calls / sizeof *bugcurse_calls), \
	.words = bugcurse_words, .nwords = (int)(sizeof bugcurse_words / sizeof *bugcurse_words), \
	.imms = bugcurse_imms, .nimms = (int)(sizeof bugcurse_imms / sizeof *bugcurse_imms), \
	.numbers = bugcurse_numbers, .nnumbers = (int)(sizeof bugcurse_numbers / sizeof *bugcurse_numbers), \
	.types = bugcurse_types, .ntypes = (int)(sizeof bugcurse_types / sizeof *bugcurse_types), \
	.sound_calls = bugcurse_sound_calls, .nsound_calls = (int)(sizeof bugcurse_sound_calls / sizeof *bugcurse_sound_calls), \
	.sprites = bugcurse_sprites, .nsprites = (int)(sizeof bugcurse_sprites / sizeof *bugcurse_sprites) }
/* ---- AirHoc: BN4's attack 0x27 (080ECEAF) as BN6's 0xfb; its chips 63 (650), 64 (651), 65 (652), 338 (617), 339 (618), 340 (619) ---- */
/* MegaMan's state 0x27 (080ECEAE-080ECF44), the family of its chips' records: moved */
/* its fourth-kind 0x28 (080E4F5C-080E503C): no BN6 type of its body, moved with him */
/* its sprite 4:0x12 (080D27B4): BN6's 4:0x96, copied */
/* its sprite 4:0x12 (080E4F8C, by its spawn's word at 080D2B04): BN6's 4:0x96, copied */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xc0 (080D282C): BN4's song copied into the grown song table's slot 0x289, on BN4's player 27 */
/* its sound 0xcc (080D29CE, 080D29E6, 080D29F8, 080D2A20, 080D2A34, 080D2A80): BN4's song copied into the grown song table's slot 0x28a, on BN4's player 30 */
/* its chip 338 (id 617) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 339 (id 618) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */
/* its chip 340 (id 619) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock airhoc_blocks[] = {
	{ 0x080ECEAE, 0x080ECF44, XC4_CODE + 0x5B52, 0x2A21B6B1u },
	{ 0x080D2788, 0x080D2B28, XC4_CODE + 0x5BF0, 0x54BA89C5u },
	{ 0x080E4F5C, 0x080E503C, XC4_CODE + 0x5F90, 0x12DCA5A7u },
	{ 0x080D2768, 0x080D2786, XC4_CODE + 0x6070, 0x2393F975u },
};
static const XvData airhoc_data[] = {
	{ 0x080ECEC0, 0x080ECEC4, XV_POOL },
	{ 0x080ECEC4, 0x080ECECC, XV_TABLE },
	{ 0x080D279A, 0x080D279C, XV_RAW },
	{ 0x080D279C, 0x080D27A0, XV_POOL },
	{ 0x080D27A0, 0x080D27AC, XV_TABLE },
	{ 0x080D283A, 0x080D283C, XV_RAW },
	{ 0x080D283C, 0x080D2840, XV_POOL },
	{ 0x080D28C0, 0x080D28C4, XV_POOL },
	{ 0x080D28C4, 0x080D28C8, XV_TABLE },
	{ 0x080D2AFA, 0x080D2AFC, XV_RAW },
	{ 0x080D2AFC, 0x080D2B08, XV_POOL },
	{ 0x080D2B26, 0x080D2B28, XV_RAW },
	{ 0x080E4F6A, 0x080E4F6C, XV_RAW },
	{ 0x080E4F6C, 0x080E4F70, XV_POOL },
	{ 0x080E4F70, 0x080E4F7C, XV_TABLE },
	{ 0x080D2768, 0x080D2786, XV_RAW },
};
static const XvPair airhoc_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EAC, 0x08002E52 },   /* search, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* search, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair airhoc_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm airhoc_imms[] = {
	{ 0x080D27B0, THUMB_MOVS, 2, 0, 0x12, 0x96 },   /* its object's sprite: list 4 0x12 in BN4, 0x96 in BN6 (copied) */
	{ 0x080D2854, THUMB_LDR, 0, 4, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D285E, THUMB_LDRH, 4, 4, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2872, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2874, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D287A, THUMB_LDRB, 1, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080D28A0, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D28A2, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D28B0, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D2922, THUMB_STRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2924, THUMB_STRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D2990, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2992, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D299C, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D299E, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D29AC, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D2A54, THUMB_LDRB, 1, 4, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080D2A72, THUMB_LDRB, 1, 4, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080D2B1C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E5024, THUMB_MOVS, 0, 0, 0x28, 0xA0 },   /* its object's type 0x28: moved, the dispatch's 0xa0 */
	{ 0x080ECEB2, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080ECED4, THUMB_MOVS, 0, 0, 0x10, 0xC },   /* MegaMan's animation as he strikes AirHoc's puck: BN4's 0x10, BN6's 0x0C of its own sprite of him (frames of 2, 2, 2 and 10 in each art; BN6 has no twin family) */
};
static const XvCallIn airhoc_calls_in[] = {
	{ 0x080D288C, 0x68806D68, XC4_COLL_PANEL_WORD },   /* the puck's move test (0x080D2886-0x080D2894): ldr r0,[r5,#0x54]; ldr r0,[r0,#8], a word of its collision data (its panel's column and row, its panel's byte, its counter time) against the halfword of its panel last frame (0x080D285E); BN6 keeps the four bytes at +0xA to +0xD, off a word, so a stub joins its two halfwords */
};
static const XvNumber airhoc_numbers[] = {
	{ 0x080D2B04, 0x00001210, 0x00009610 },   /* its spawn's word, its sprite 4:0x12 in BN4, 0x96 in BN6 (copied) */
};
static const XvType airhoc_types[] = {
	{ 3, 0x2E, XV_TYPE_MOVED4, 0x2E },   /* BN4's third-kind 0x2e, moved, the chips' page */
	{ 4, 0xA0, XV_TYPE_MOVED, 0x28 },   /* BN4's fourth-kind 0x28, moved, the dispatch's 0xa0 */
};
static const XvSprite airhoc_sprites[] = {
	{ 4, 0x12, 4, 0x96, XC4_ROOM_ROW(51), 0x300 },   /* BN4's 4:0x12, the room's row 51 */
};
static const XvSoundCall airhoc_sound_calls[] = {
	{ 0x080D282C, 0x289 },   /* its sound 0xc0: BN4's song at the grown table's slot 0x289 */
	{ 0x080D29CE, 0x28A },   /* its sound 0xcc: BN4's song at the grown table's slot 0x28a */
	{ 0x080D29E6, 0x28A },   /* its sound 0xcc: BN4's song at the grown table's slot 0x28a */
	{ 0x080D29F8, 0x28A },   /* its sound 0xcc: BN4's song at the grown table's slot 0x28a */
	{ 0x080D2A20, 0x28A },   /* its sound 0xcc: BN4's song at the grown table's slot 0x28a */
	{ 0x080D2A34, 0x28A },   /* its sound 0xcc: BN4's song at the grown table's slot 0x28a */
	{ 0x080D2A80, 0x28A },   /* its sound 0xcc: BN4's song at the grown table's slot 0x28a */
};
static const XcSong airhoc_songs[] = { { 0xC0, 0x289 }, { 0xCC, 0x28A } };

#define AIRHOC_CODE { .name = "AirHoc (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x8000), \
	.blocks = airhoc_blocks, .nblocks = (int)(sizeof airhoc_blocks / sizeof *airhoc_blocks), \
	.data = airhoc_data, .ndata = (int)(sizeof airhoc_data / sizeof *airhoc_data), \
	.calls = airhoc_calls, .ncalls = (int)(sizeof airhoc_calls / sizeof *airhoc_calls), \
	.words = airhoc_words, .nwords = (int)(sizeof airhoc_words / sizeof *airhoc_words), \
	.imms = airhoc_imms, .nimms = (int)(sizeof airhoc_imms / sizeof *airhoc_imms), \
	.calls_in = airhoc_calls_in, .ncalls_in = (int)(sizeof airhoc_calls_in / sizeof *airhoc_calls_in), \
	.numbers = airhoc_numbers, .nnumbers = (int)(sizeof airhoc_numbers / sizeof *airhoc_numbers), \
	.types = airhoc_types, .ntypes = (int)(sizeof airhoc_types / sizeof *airhoc_types), \
	.sound_calls = airhoc_sound_calls, .nsound_calls = (int)(sizeof airhoc_sound_calls / sizeof *airhoc_sound_calls), \
	.sprites = airhoc_sprites, .nsprites = (int)(sizeof airhoc_sprites / sizeof *airhoc_sprites) }
/* ---- RollAro: BN4's navi 0x35 (080C83D5) as BN6's 0xb5; its chips 151 (665), 152 (666), 153 (667) ---- */
/* its object, the fourth kind's 0x63 (080E8FA0-080E90CC), not moved: BN6's Navi object in its place */
/* his spawner (080C83D4) takes his side in r3, which BN6's Navi object does not hand: the unit's entry a wrapper that loads it */
/* the chip's Navi, the first kind's 0x41 (080C8120-080C83F8), which his spawner (080C83D4) spawns: moved */
/* his battle sprite 2:0x1 (080C8150): roll's, list 2's 0x40 (seat 0) */
/* its effect 0x2e: BN6's 0xc2, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xb0 (080C81F8): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0x132 (080C82DE): BN4's song copied into the grown song table's slot 0x208, on BN4's player 27 */

static const XvBlock rollaro_blocks[] = {
	{ 0x080C8120, 0x080C83F8, XC4_CODE + 0x6090, 0x0907F6F2u },
};
static const XvData rollaro_data[] = {
	{ 0x080C812E, 0x080C8130, XV_RAW },
	{ 0x080C8130, 0x080C813C, XV_TABLE },
	{ 0x080C813C, 0x080C8140, XV_POOL },
	{ 0x080C818E, 0x080C8190, XV_RAW },
	{ 0x080C8190, 0x080C8194, XV_POOL },
	{ 0x080C81AA, 0x080C81AC, XV_RAW },
	{ 0x080C81AC, 0x080C81B8, XV_TABLE },
	{ 0x080C81B8, 0x080C81BC, XV_POOL },
	{ 0x080C81CA, 0x080C81CC, XV_RAW },
	{ 0x080C81CC, 0x080C81D0, XV_POOL },
	{ 0x080C81D0, 0x080C81D8, XV_TABLE },
	{ 0x080C826C, 0x080C8270, XV_POOL },
	{ 0x080C8270, 0x080C827C, XV_TABLE },
	{ 0x080C8328, 0x080C832C, XV_POOL },
	{ 0x080C832C, 0x080C8334, XV_TABLE },
};
static const XvPair rollaro_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x080CE80E, XN_BN4_CODE + 0x49E },   /* gutsman's copy of BN4's 080CE80E (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair rollaro_words[] = {
};
static const XvImm rollaro_imms[] = {
	{ 0x080C814E, THUMB_MOVS, 2, 0, 0x1, 0x40 },   /* his battle sprite: BN4's list 2 0x1, the moved Navi's 0x40 in BN6 (roll's) */
	{ 0x080C81EC, THUMB_MOVS, 4, 0, 0x2E, 0xC2 },   /* its effect: 0x2e in BN4, 0xc2 in BN6 (moved) */
	{ 0x080C83CC, THUMB_MOVS, 4, 0, 0x2E, 0xC2 },   /* its effect: 0x2e in BN4, 0xc2 in BN6 (moved) */
	{ 0x080C83D8, THUMB_MOVS, 0, 0, 0x41, 0xA2 },   /* the chip's Navi's type 0x41 (the first kind): moved, the dispatch's 0xa2 */
};
static const XvType rollaro_types[] = {
	{ 1, 0xA2, XV_TYPE_MOVED, 0x41 },   /* BN4's first-kind 0x41, moved, the dispatch's 0xa2 */
};
static const XvSprite rollaro_sprites[] = {
	{ 4, 0x17, 4, 0x95, XC4_ROOM_ROW(52), 0x800 },   /* BN4's 4:0x17, the room's row 52 */
};
static const XvId rollaro_effects[] = { { 0x2E, 0xC2 } };
static const XvSoundCall rollaro_sound_calls[] = {
	{ 0x080C81F8, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080C82DE, 0x208 },   /* its sound 0x132: BN4's song at the grown table's slot 0x208 */
};
static const XcSong rollaro_songs[] = { { 0xB0, 0x1E2 }, { 0x132, 0x208 } };

#define ROLLARO_CODE { .name = "RollAro (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x8400), \
	.blocks = rollaro_blocks, .nblocks = (int)(sizeof rollaro_blocks / sizeof *rollaro_blocks), \
	.data = rollaro_data, .ndata = (int)(sizeof rollaro_data / sizeof *rollaro_data), \
	.calls = rollaro_calls, .ncalls = (int)(sizeof rollaro_calls / sizeof *rollaro_calls), \
	.words = rollaro_words, .nwords = (int)(sizeof rollaro_words / sizeof *rollaro_words), \
	.imms = rollaro_imms, .nimms = (int)(sizeof rollaro_imms / sizeof *rollaro_imms), \
	.types = rollaro_types, .ntypes = (int)(sizeof rollaro_types / sizeof *rollaro_types), \
	.sound_calls = rollaro_sound_calls, .nsound_calls = (int)(sizeof rollaro_sound_calls / sizeof *rollaro_sound_calls), \
	.sprites = rollaro_sprites, .nsprites = (int)(sizeof rollaro_sprites / sizeof *rollaro_sprites), \
	.effects = rollaro_effects, .neffects = (int)(sizeof rollaro_effects / sizeof *rollaro_effects) }
/* ---- BigHamr: BN4's support 0x10 (080E4C17) as BN6's 0x90; its chips 104 (659), 105 (660), 106 (661), 215 (698) ---- */
/* its fourth-kind 0x26 (080E4B88-080E4C3C), which its routine (080E4C16) spawns: moved */
/* its third-kind 0x4a is an actor (080D697C: the actors' runner with its table 080D698C, 8 states): its table in BN6's layout, 10 states, its own from 8 */
/* its sprite 1:0x4 (080D6900): BN6's 1:0x7d, copied */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x0: BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xa2 (080D6ABE): BN4's song copied into the grown song table's slot 0x243, on BN4's player 30 */
/* its sound 0xb0 (080D69B0): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0x122 (080D6A72): BN4's song copied into the grown song table's slot 0x244, on BN4's player 9 */

static const XvBlock bighamr_blocks[] = {
	{ 0x080E4B88, 0x080E4C3C, XC4_CODE + 0x6370, 0x151512BCu },
	{ 0x080D68CC, 0x080D6BF8, XC4_CODE + 0x6430, 0xF792293Bu },
};
static const XvData bighamr_data[] = {
	{ 0x080E4B96, 0x080E4B98, XV_RAW },
	{ 0x080E4B98, 0x080E4B9C, XV_POOL },
	{ 0x080E4B9C, 0x080E4BA8, XV_TABLE },
	{ 0x080E4BB6, 0x080E4BB8, XV_RAW },
	{ 0x080E4BB8, 0x080E4BBC, XV_POOL },
	{ 0x080E4BBC, 0x080E4BCC, XV_TABLE },
	{ 0x080E4C38, 0x080E4C3C, XV_POOL },
	{ 0x080D68DE, 0x080D68E0, XV_RAW },
	{ 0x080D68E0, 0x080D68E4, XV_POOL },
	{ 0x080D68E4, 0x080D68F0, XV_TABLE },
	{ 0x080D6972, 0x080D6974, XV_RAW },
	{ 0x080D6986, 0x080D6988, XV_RAW },
	{ 0x080D6988, 0x080D698C, XV_POOL },
	{ 0x080D698C, 0x080D69AC, XV_TABLE },
	{ 0x080D69EE, 0x080D69F0, XV_RAW },
	{ 0x080D69F0, 0x080D69F4, XV_POOL },
	{ 0x080D69F4, 0x080D6A04, XV_TABLE },
	{ 0x080D6B12, 0x080D6B14, XV_RAW },
	{ 0x080D6B14, 0x080D6B20, XV_POOL },
	{ 0x080D6BB6, 0x080D6BB8, XV_RAW },
	{ 0x080D6BB8, 0x080D6BBC, XV_POOL },
	{ 0x080D6BBC, 0x080D6BCC, XV_RAW },
};
static const XvPair bighamr_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* search, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B230, 0x0800F614 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B272, 0x0800F656 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x0801393E, 0x0801AD12 },   /* project:project:chips, DIFF (audited) */
	{ 0x08013F3E, 0x0801B394 },   /* project:project:chips, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair bighamr_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x0801013B, 0x080165B9 },   /* project:research, DIFF */
	{ 0x08010277, 0x080166AF },   /* project:project:chips, DIFF */
	{ 0x080104AD, 0x08016B03 },   /* project:research, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080112C5, 0x08017CC1 },   /* project:project:chips, SAME */
};
static const XvImm bighamr_imms[] = {
	{ 0x080D68FE, THUMB_MOVS, 2, 0, 0x4, 0x7D },   /* its object's sprite: list 1 0x4 in BN4, 0x7d in BN6 (copied) */
	{ 0x080D69B4, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D69D6, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080D6ACC, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D6AE4, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D6AFE, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D6B56, THUMB_MOVS, 4, 0, 0x0, 0xC6 },   /* its effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
	{ 0x080D6B5C, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080D6BE0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E4BEE, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E4C1A, THUMB_MOVS, 0, 0, 0x26, 0xA1 },   /* its object's type 0x26: moved, the dispatch's 0xa1 */
	{ 0x080E4C2A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber bighamr_numbers[] = {
	{ 0x080D6988, 0x080D698C, 0x088F7B80 },   /* its state table: the unit's in BN6's layout, at its home's XC4_HOME_STATES */
	{ 0x080D6B1C, 0x0A050A01, 0x0A050A01 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, read by the third kind's 3's init, the same code in both: +4 its region kind 1, +5 its hit kind 0x0A, +6 and +7 the collision set-up's 5 and 0x0A): BN6's own attacks pass each byte the same, hit kind 0x0A in 0x06050A01 (six of its pools) and 0x15050A01 (two), which BN4 passes too, and 0x0A at +7 in 0x0A050101, 0x0A050701 and 0x0A05FF01 (BigHamr's, 0x080D6B1C) */
};
static const XvRef bighamr_states[] = {
	{ 0x080D69AD, true, 0, false },   /* 0: its own */
	{ 0x080165B9, false, 0, false },   /* 1: BN6's */
	{ 0x080D6B43, true, 0, false },   /* 2: its own */
	{ 0x080166AF, false, 0, false },   /* 3: BN6's */
	{ 0x08016B03, false, 0, false },   /* 4: BN6's */
	{ 0x08017CC1, false, 0, false },   /* 5: BN6's */
	{ 0x08016B37, false, 0, false },   /* 6: BN6's */
	{ 0x08016B73, false, 0, false },   /* 7: BN6's */
	{ 0x080D69BF, true, 0, false },   /* 8: its own */
	{ 0x080D69E1, true, 0, false },   /* 9: its own */
};
static const XvType bighamr_types[] = {
	{ 3, 0x4A, XV_TYPE_MOVED4, 0x4A },   /* BN4's third-kind 0x4a, moved, the chips' page */
	{ 4, 0xA1, XV_TYPE_MOVED, 0x26 },   /* BN4's fourth-kind 0x26, moved, the dispatch's 0xa1 */
};
static const XvSprite bighamr_sprites[] = {
	{ 1, 0x04, 1, 0x7D, XC4_ROOM_ROW(53), 0x2800 },   /* BN4's 1:0x4, the room's row 53 */
};
static const XvSoundCall bighamr_sound_calls[] = {
	{ 0x080D6ABE, 0x243 },   /* its sound 0xa2: BN4's song at the grown table's slot 0x243 */
	{ 0x080D69B0, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080D6A72, 0x244 },   /* its sound 0x122: BN4's song at the grown table's slot 0x244 */
};
static const XcSong bighamr_songs[] = { { 0x70, 0x3A }, { 0xA2, 0x243 }, { 0xB0, 0x1E2 }, { 0x122, 0x244 } };

#define BIGHAMR_CODE { .name = "BigHamr (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x8800), \
	.blocks = bighamr_blocks, .nblocks = (int)(sizeof bighamr_blocks / sizeof *bighamr_blocks), \
	.data = bighamr_data, .ndata = (int)(sizeof bighamr_data / sizeof *bighamr_data), \
	.calls = bighamr_calls, .ncalls = (int)(sizeof bighamr_calls / sizeof *bighamr_calls), \
	.words = bighamr_words, .nwords = (int)(sizeof bighamr_words / sizeof *bighamr_words), \
	.imms = bighamr_imms, .nimms = (int)(sizeof bighamr_imms / sizeof *bighamr_imms), \
	.numbers = bighamr_numbers, .nnumbers = (int)(sizeof bighamr_numbers / sizeof *bighamr_numbers), \
	.states = bighamr_states, .nstates = (int)(sizeof bighamr_states / sizeof *bighamr_states), \
	.types = bighamr_types, .ntypes = (int)(sizeof bighamr_types / sizeof *bighamr_types), \
	.sound_calls = bighamr_sound_calls, .nsound_calls = (int)(sizeof bighamr_sound_calls / sizeof *bighamr_sound_calls), \
	.sprites = bighamr_sprites, .nsprites = (int)(sizeof bighamr_sprites / sizeof *bighamr_sprites) }
/* ---- NaviPowers: BN4's power 0x0 (0801949F) as BN6's 0x0; its chips  ---- */
/* BN4's computed powers 1001-1022 (0801949E): a Navi chip SP's power (1001-1022): his row of BN4_DS_POWERS (power - 1001), its column by BN4's best deletion time of the Navi (a u16 of the save's rows at 0x02037C80, 0x2C a side) as a BCD time (0x08000BBC) against ten limits (0x080194F0, 0x1000-0x2800), or 5 where flag 0x1187 is set (0x080406A4); BN6's 1205-1226 */
/* BN4's computed powers 1023-1044 (08019518): a Navi chip DS's power (1023-1044): his row of BN4_DS_POWERS (power - 1023), its column 10 less the Hole panels on both sides (0x08009F40 with type 0xB, side 0 and 1), at most 10; BN6's 1227-1248 */
/* BN4's computed powers 1046-1046 (080195AE): DrkCanon's power (1046): the player's missing HP (0x0800C456, +0x26 less +0x24), at most 999, or 0 if absent; BN6's 1250-1250 */
/* BN4's computed powers 1047-1047 (080195CE): RedSun's power (1047), 100 and its side's bonus; BN6's 1251-1251 */
/* BN4's computed powers 1048-1048 (08019606): BlueMoon's power (1048), 200 and its side's bonus; BN6's 1252-1252 */
/* BN4's computed powers 1049-1049 (0801963E): NumbrBl's power (1049): the last two digits of the player's current HP (0x0800C456, +0x24, remainder by 100) or 0 if absent; BN6's 1253-1253 */

static const XvBlock navipowers_blocks[] = {
	{ 0x08018B48, 0x08018D00, XC4_CODE + 0x6760, 0x8441048Du },
	{ 0x08000BBC, 0x08000C2C, XC4_CODE + 0x6920, 0xDEC1F412u },
	{ 0x0801949E, 0x080197E4, XC4_CODE + 0x6992, 0x4B800EB6u },
};
static const XvData navipowers_data[] = {
	{ 0x08018B48, 0x08018D00, XV_RAW },
	{ 0x08000BFA, 0x08000BFC, XV_ZERO },
	{ 0x08000BFC, 0x08000C00, XV_POOL },
	{ 0x08000C00, 0x08000C18, XV_RAW },
	{ 0x08000C18, 0x08000C20, XV_ZERO },
	{ 0x08000C20, 0x08000C2C, XV_POOL },
	{ 0x080194EC, 0x080194F0, XV_POOL },
	{ 0x080194F0, 0x08019518, XV_RAW },
	{ 0x0801955A, 0x080195AE, XV_ZERO },
	{ 0x08019654, 0x080197C4, XV_ZERO },
	{ 0x080197C4, 0x080197E4, XV_POOL },
};
static const XvPair navipowers_calls[] = {
	{ 0x08000A38, 0x08000C00 },   /* search, SAME */
	{ 0x08009F40, 0x0800CDB4 },   /* project:project:chips, LAYOUT */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x080406A4, XC_STUBS },   /* flag 0x1187 tested (BN4_FLAG_1187_TEST): set, an SP's column is 5 whatever the time and RedSun and BlueMoon give 300 and 400. A run never sets it, so use the stub (movs r0,#0: its Z set, as BN4's clear flag leaves it for the bne after it) */
};
static const XvPair navipowers_words[] = {
	{ 0x0203BE70, 0x08E00C30 },   /* RedSun and BlueMoon read a signed count at +2 and +10. In BN4's guest the count is below ten. No BN4 save is loaded, so use the same empty record as the SP powers, signed -1, below the first bonus in both routines. */
	{ 0x02037C80, 0x08E00C30 },   /* BN4's best deletion times of its Navis (the save's rows, 0x2C a side, a u16 a Navi), which BN6 keeps none of: XC_SP_TIMES, 0xFFFF each (none), past every limit, so an SP's power is his row's last column, as BN5's SPs' are */
};
static const XvImm navipowers_imms[] = {
	{ 0x0801951C, THUMB_MOVS, 0, 0, 0xB, 0x10 },   /* the Hole panel counted on side 0: BN4's type 0xB, BN6's 16 (XPANEL_HOLE) */
	{ 0x08019526, THUMB_MOVS, 0, 0, 0xB, 0x10 },   /* ... and on side 1 */
};
static const XvNumber navipowers_numbers[] = {
	{ 0x080197C4, 0x000003E9, 0x000004B5 },   /* the SP powers' base, 1001 (0x080194A8): BN6's records' 1205 (POWER4_BASES) */
	{ 0x080197D0, 0x000003FF, 0x000004CB },   /* the DS powers' base, 1023 (0x08019546): BN6's records' 1227 (POWER4_BASES) */
};
static const XvType navipowers_types[] = {
};

#define NAVIPOWERS_CODE { .name = "NaviPowers (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x8C00), \
	.blocks = navipowers_blocks, .nblocks = (int)(sizeof navipowers_blocks / sizeof *navipowers_blocks), \
	.data = navipowers_data, .ndata = (int)(sizeof navipowers_data / sizeof *navipowers_data), \
	.calls = navipowers_calls, .ncalls = (int)(sizeof navipowers_calls / sizeof *navipowers_calls), \
	.words = navipowers_words, .nwords = (int)(sizeof navipowers_words / sizeof *navipowers_words), \
	.imms = navipowers_imms, .nimms = (int)(sizeof navipowers_imms / sizeof *navipowers_imms), \
	.numbers = navipowers_numbers, .nnumbers = (int)(sizeof navipowers_numbers / sizeof *navipowers_numbers), \
	.types = navipowers_types, .ntypes = (int)(sizeof navipowers_types / sizeof *navipowers_types) }
/* ---- GutsRapid: BN4's attack 0x10 (080EBDC1) as BN6's 0xd9; its chips  ---- */
/* MegaMan's state 0x10 (080EBDC0-080EBE90), the family of its chips' records: moved */
/* its effect 0x5: BN6's 0xc1, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xa7 (080EBE34): BN4's song copied into the grown song table's slot 0x301, on BN4's player 8 */
/* its chip 387 has no row of the registry (the run's by name, or none) */

static const XvBlock gutsrapid_blocks[] = {
	{ 0x080EBDC0, 0x080EBE90, XC4_CODE + 0x6CE0, 0x8294D8D9u },
};
static const XvData gutsrapid_data[] = {
	{ 0x080EBDD2, 0x080EBDD4, XV_RAW },
	{ 0x080EBDD4, 0x080EBDD8, XV_POOL },
	{ 0x080EBDD8, 0x080EBDE4, XV_TABLE },
	{ 0x080EBDFE, 0x080EBE00, XV_RAW },
	{ 0x080EBE00, 0x080EBE04, XV_POOL },
};
static const XvPair gutsrapid_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800B018, 0x0800EAFA },   /* project:mettaur, LAYOUT (audited) */
	{ 0x0800B026, 0x0800EB08 },   /* project:mettaur, LAYOUT (audited) */
	{ 0x0800B590, 0x0800FAAC },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair gutsrapid_words[] = {
};
static const XvImm gutsrapid_imms[] = {
	{ 0x080EBDC4, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EBE18, THUMB_ADDS, 4, 0, 0x5, 0xC1 },   /* its effect: 0x5 in BN4, 0xc1 in BN6 (moved) */
	{ 0x080EBE86, THUMB_STRB, 0, 3, 0x12, 0x18 },   /* his B presses' count, BN4's AI data's +0x12, kept at his side's Souls block's +0x18 (BN6_SOUL_PRESSES) */
	{ 0x080EBE88, THUMB_STRB, 0, 3, 0x11, 0x19 },   /* ... their window, BN4's +0x11, at its +0x19 (BN6_SOUL_WINDOW) */
};
static const XvCallIn gutsrapid_calls_in[] = {
	{ 0x080EBE82, 0x20006DAB, XC4_SOULS_SIDE },   /* the rapid buster's end (0x080EBE82-0x080EBE88): ldr r3,[r5,#0x58]; movs r0,#0, then his presses' count and window cleared at r3's +0x12 and +0x11 (BN4's AI data); BN6's AI data holds others there (+0x11 his chaos power), so the count is kept in his side's Souls block (BN6_SOUL_PRESSES, BN6_SOUL_WINDOW: soulrapid.c), which a stub gives r3, r0 0 */
};
static const XvType gutsrapid_types[] = {
};
static const XvSprite gutsrapid_sprites[] = {
	{ 3, 0x06, 4, 0x94, XC4_ROOM_ROW(54), 0x1000 },   /* BN4's 3:0x6, the room's row 54 */
};
static const XvId gutsrapid_effects[] = { { 0x05, 0xC1 } };
static const XvSoundCall gutsrapid_sound_calls[] = {
	{ 0x080EBE34, 0x301 },   /* its sound 0xa7: BN4's song at the grown table's slot 0x301 */
};
static const XcSong gutsrapid_songs[] = { { 0xA7, 0x301 } };

#define GUTSRAPID_CODE { .name = "GutsRapid (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x9000), \
	.blocks = gutsrapid_blocks, .nblocks = (int)(sizeof gutsrapid_blocks / sizeof *gutsrapid_blocks), \
	.data = gutsrapid_data, .ndata = (int)(sizeof gutsrapid_data / sizeof *gutsrapid_data), \
	.calls = gutsrapid_calls, .ncalls = (int)(sizeof gutsrapid_calls / sizeof *gutsrapid_calls), \
	.words = gutsrapid_words, .nwords = (int)(sizeof gutsrapid_words / sizeof *gutsrapid_words), \
	.imms = gutsrapid_imms, .nimms = (int)(sizeof gutsrapid_imms / sizeof *gutsrapid_imms), \
	.calls_in = gutsrapid_calls_in, .ncalls_in = (int)(sizeof gutsrapid_calls_in / sizeof *gutsrapid_calls_in), \
	.types = gutsrapid_types, .ntypes = (int)(sizeof gutsrapid_types / sizeof *gutsrapid_types), \
	.sound_calls = gutsrapid_sound_calls, .nsound_calls = (int)(sizeof gutsrapid_sound_calls / sizeof *gutsrapid_sound_calls), \
	.sprites = gutsrapid_sprites, .nsprites = (int)(sizeof gutsrapid_sprites / sizeof *gutsrapid_sprites), \
	.effects = gutsrapid_effects, .neffects = (int)(sizeof gutsrapid_effects / sizeof *gutsrapid_effects) }
/* ---- SrchSoul: BN4's attack 0x3e (080EDB5D) as BN6's 0xda; its chips  ---- */
/* MegaMan's state 0x3e (080EDB5C-080EDC5A), the family of its chips' records: moved */
/* SrchSoul's power attack 0xa (0800CDC4), which returns the family: copied with it */
/* SrchSoul's taking of the form 4 (0800E13E, BN4_FORM_ENTERS), which spawns his object: copied with it */
/* its fourth-kind 0x44 (080E6D74-080E6E68): no BN6 type of its body, moved with him */
/* its effect 0x52: BN6's 0xbf, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xbb (080EDC10): BN4's song copied into the grown song table's slot 0x283, on BN4's player 14 */

static const XvBlock srchsoul_blocks[] = {
	{ 0x080EDB5C, 0x080EDC5A, XC4_CODE + 0x6DB0, 0x6222380Fu },
	{ 0x080E6D74, 0x080E6E68, XC4_CODE + 0x6EB0, 0xF5F383E3u },
	{ 0x0800CDC4, 0x0800CDE2, XC4_CODE + 0x6FB0, 0x4711766Bu },
	{ 0x0800E13E, 0x0800E146, XC4_CODE + 0x6FD2, 0xC987C1F6u },
	{ 0x0800FB3C, 0x0800FC48, XC4_CODE + 0x6FE0, 0x84C832A4u },
};
static const XvData srchsoul_data[] = {
	{ 0x080EDB6E, 0x080EDB70, XV_RAW },
	{ 0x080EDB70, 0x080EDB74, XV_POOL },
	{ 0x080EDB74, 0x080EDB80, XV_TABLE },
	{ 0x080EDC32, 0x080EDC34, XV_RAW },
	{ 0x080EDC34, 0x080EDC3C, XV_POOL },
	{ 0x080E6D82, 0x080E6D84, XV_RAW },
	{ 0x080E6D84, 0x080E6D88, XV_POOL },
	{ 0x080E6D88, 0x080E6D94, XV_TABLE },
	{ 0x080E6DA8, 0x080E6DAC, XV_POOL },
	{ 0x080E6DAC, 0x080E6DB4, XV_TABLE },
	{ 0x080E6E46, 0x080E6E48, XV_RAW },
	{ 0x080E6E48, 0x080E6E4C, XV_POOL },
	{ 0x080E6E62, 0x080E6E64, XV_RAW },
	{ 0x080E6E64, 0x080E6E68, XV_POOL },
	{ 0x0800FC32, 0x0800FC34, XV_ZERO },
	{ 0x0800FC34, 0x0800FC38, XV_POOL },
	{ 0x0800FC38, 0x0800FC48, XV_RAW },
};
static const XvPair srchsoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x08007E46, 0x080011EC },   /* project:mettaur, DIFF (audited) */
	{ 0x08007EFA, 0x0800A9EC },   /* search, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair srchsoul_words[] = {
	{ 0x0801056F, 0x08016C9D },   /* project:project:searchman, SAME */
};
static const XvImm srchsoul_imms[] = {
	{ 0x0800CDDE, THUMB_MOVS, 0, 0, 0x3E, 0xDA },   /* SrchSoul's power attack 0xa: the family it returns, BN4's 0x3e, BN6's grown 0xda */
	{ 0x080E6DFE, THUMB_MOVS, 4, 0, 0x52, 0xBF },   /* its effect: 0x52 in BN4, 0xbf in BN6 (moved) */
	{ 0x080E6E50, THUMB_MOVS, 0, 0, 0x44, 0xA4 },   /* its object's type 0x44: moved, the dispatch's 0xa4 */
	{ 0x080EDB60, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EDBAC, THUMB_MOVS, 4, 0, 0x52, 0xBF },   /* its effect: 0x52 in BN4, 0xbf in BN6 (moved) */
};
static const XvNumber srchsoul_numbers[] = {
	{ 0x080EDC38, 0x0A050001, 0x0A050001 },   /* SrchSoul's charged shot's hit word for its first four shots (BN4 0x080EDBEA, r4 of the hit area's spawn 0x080CD7E2; 0x19050001 the last's, 0x080EDBF2): its bits, its reach and its frames, bytes of a number as PropBom's */
};
static const XvType srchsoul_types[] = {
	{ 4, 0xA4, XV_TYPE_MOVED, 0x44 },   /* BN4's fourth-kind 0x44, moved, the dispatch's 0xa4 */
};
static const XvSprite srchsoul_sprites[] = {
	{ 4, 0x23, 4, 0x93, XC4_ROOM_ROW(55), 0x500 },   /* BN4's 4:0x23, the room's row 55 */
};
static const XvId srchsoul_effects[] = { { 0x52, 0xBF } };
static const XvSoundCall srchsoul_sound_calls[] = {
	{ 0x080EDC10, 0x283 },   /* its sound 0xbb: BN4's song at the grown table's slot 0x283 */
};
static const XcSong srchsoul_songs[] = { { 0xBB, 0x283 } };

#define SRCHSOUL_CODE { .name = "SrchSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x9400), \
	.blocks = srchsoul_blocks, .nblocks = (int)(sizeof srchsoul_blocks / sizeof *srchsoul_blocks), \
	.data = srchsoul_data, .ndata = (int)(sizeof srchsoul_data / sizeof *srchsoul_data), \
	.calls = srchsoul_calls, .ncalls = (int)(sizeof srchsoul_calls / sizeof *srchsoul_calls), \
	.words = srchsoul_words, .nwords = (int)(sizeof srchsoul_words / sizeof *srchsoul_words), \
	.imms = srchsoul_imms, .nimms = (int)(sizeof srchsoul_imms / sizeof *srchsoul_imms), \
	.numbers = srchsoul_numbers, .nnumbers = (int)(sizeof srchsoul_numbers / sizeof *srchsoul_numbers), \
	.types = srchsoul_types, .ntypes = (int)(sizeof srchsoul_types / sizeof *srchsoul_types), \
	.sound_calls = srchsoul_sound_calls, .nsound_calls = (int)(sizeof srchsoul_sound_calls / sizeof *srchsoul_sound_calls), \
	.sprites = srchsoul_sprites, .nsprites = (int)(sizeof srchsoul_sprites / sizeof *srchsoul_sprites), \
	.effects = srchsoul_effects, .neffects = (int)(sizeof srchsoul_effects / sizeof *srchsoul_effects) }
/* ---- NumSoul: BN4's attack 0x15 (080EC165) as BN6's 0xdb; its chips  ---- */
/* MegaMan's state 0x15 (080EC164-080EC22E), the family of its chips' records: moved */
/* NumSoul's power attack 0x11 (0800CE08), which returns the family: copied with it */
/* its sprite 3:0xa (080CDA24): BN6's 3:0x8a, copied */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x0: BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x2: 0xc5, as TimeBomb moved it */
/* its effect 0x2's sprite 5:0x2 is listed by MokoRus (5:0xec): installed with it */
/* its effect 0x2: BN6's 0xc5, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x90 (080EC192): BN4's song copied into the grown song table's slot 0x206, on BN4's player 8 */
/* its sound 0xac (080CDC00): BN4's song copied into the grown song table's slot 0x302, on BN4's player 27 */
/* its sound 0xbc: BN4's song at slot 0x3f, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xc8 (080CDAF2, 080CDD28): BN4's song copied into the grown song table's slot 0x205, on BN4's player 11 */

static const XvBlock numsoul_blocks[] = {
	{ 0x080EC164, 0x080EC22E, XC4_CODE + 0x70F0, 0xAE425582u },
	{ 0x080CD9E8, 0x080CDD64, XC4_CODE + 0x71C0, 0x9DB2BCB9u },
	{ 0x0800CE08, 0x0800CE28, XC4_CODE + 0x7540, 0xA363CB2Bu },
	{ 0x08014446, 0x0801447A, XC4_CODE + 0x7562, 0x6AADAE25u },
};
static const XvData numsoul_data[] = {
	{ 0x080EC176, 0x080EC178, XV_RAW },
	{ 0x080EC178, 0x080EC17C, XV_POOL },
	{ 0x080EC17C, 0x080EC184, XV_TABLE },
	{ 0x080EC1FA, 0x080EC1FC, XV_RAW },
	{ 0x080EC1FC, 0x080EC200, XV_POOL },
	{ 0x080EC200, 0x080EC210, XV_RAW },
	{ 0x080CDA0C, 0x080CDA10, XV_POOL },
	{ 0x080CDA10, 0x080CDA1C, XV_TABLE },
	{ 0x080CDB0A, 0x080CDB0C, XV_RAW },
	{ 0x080CDB0C, 0x080CDB14, XV_POOL },
	{ 0x080CDB14, 0x080CDB24, XV_TABLE },
	{ 0x080CDB24, 0x080CDB2C, XV_RAW },
	{ 0x080CDD3C, 0x080CDD58, XV_POOL },
	{ 0x080CDD58, 0x080CDD64, XV_RAW },
};
static const XvPair numsoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x080018AE, 0x08001288 },   /* search, SAME */
	{ 0x08001B00, 0x0800151C },   /* project:gutsman, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E1C, 0x08002DB0 },   /* search, SAME */
	{ 0x08002E44, 0x08002DD8 },   /* search, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AC20, 0x0800E3BE },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B0F6, 0x0800EB9E },   /* project:project:chips, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801457E, 0x0801BD3C },   /* search, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair numsoul_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm numsoul_imms[] = {
	{ 0x0800CE24, THUMB_MOVS, 0, 0, 0x15, 0xDB },   /* NumSoul's power attack 0x11: the family it returns, BN4's 0x15, BN6's grown 0xdb */
	{ 0x080CDA20, THUMB_MOVS, 2, 0, 0xA, 0x8A },   /* its object's sprite: list 3 0xa in BN4, 0x8a in BN6 (copied) */
	{ 0x080CDA42, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CDAB4, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CDADC, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080CDAEA, THUMB_MOVS, 4, 0, 0x0, 0xC6 },   /* its effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
	{ 0x080CDBB0, THUMB_MOVS, 4, 0, 0x2, 0xC5 },   /* its effect: 0x2 in BN4, 0xc5 in BN6 (moved) */
	{ 0x080CDC96, THUMB_MOVS, 2, 0, 0x0, 0xC6 },   /* its effect over a pattern of panels: 0x0 in BN4, 0xc6 in BN6 (as its own spawn of it) */
	{ 0x080CDCA2, THUMB_MOVS, 0, 0, 0xBC, 0x3F },   /* its sound 0xbc: BN4's copied into BN6's slot 0x3f, a BN4 family's too */
	{ 0x080EC168, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvNumber numsoul_numbers[] = {
	{ 0x080CDD48, 0x0405FF0F, 0x0405FF0F },   /* NumSoul's charged shot's object's hit word (BN4 0x080CDD48, r4 of the hit area's spawn 0x080CD7E2): its bits, its reach and its frames, bytes of a number as PropBom's */
};
static const XvType numsoul_types[] = {
	{ 3, 0x05, XV_TYPE_MOVED4, 0x05 },   /* BN4's third-kind 0x5, moved, the chips' page */
};
static const XvSprite numsoul_sprites[] = {
	{ 3, 0x0A, 3, 0x8A, XC4_ROOM_ROW(56), 0x1500 },   /* BN4's 3:0xa, the room's row 56 */
};
static const XvSoundCall numsoul_sound_calls[] = {
	{ 0x080EC192, 0x206 },   /* its sound 0x90: BN4's song at the grown table's slot 0x206 */
	{ 0x080CDC00, 0x302 },   /* its sound 0xac: BN4's song at the grown table's slot 0x302 */
	{ 0x080CDAF2, 0x205 },   /* its sound 0xc8: BN4's song at the grown table's slot 0x205 */
	{ 0x080CDD28, 0x205 },   /* its sound 0xc8: BN4's song at the grown table's slot 0x205 */
};
static const XcSong numsoul_songs[] = { { 0x90, 0x206 }, { 0xAC, 0x302 }, { 0xBC, 0x3F }, { 0xC8, 0x205 } };

#define NUMSOUL_CODE { .name = "NumSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x9800), \
	.blocks = numsoul_blocks, .nblocks = (int)(sizeof numsoul_blocks / sizeof *numsoul_blocks), \
	.data = numsoul_data, .ndata = (int)(sizeof numsoul_data / sizeof *numsoul_data), \
	.calls = numsoul_calls, .ncalls = (int)(sizeof numsoul_calls / sizeof *numsoul_calls), \
	.words = numsoul_words, .nwords = (int)(sizeof numsoul_words / sizeof *numsoul_words), \
	.imms = numsoul_imms, .nimms = (int)(sizeof numsoul_imms / sizeof *numsoul_imms), \
	.numbers = numsoul_numbers, .nnumbers = (int)(sizeof numsoul_numbers / sizeof *numsoul_numbers), \
	.types = numsoul_types, .ntypes = (int)(sizeof numsoul_types / sizeof *numsoul_types), \
	.sound_calls = numsoul_sound_calls, .nsound_calls = (int)(sizeof numsoul_sound_calls / sizeof *numsoul_sound_calls), \
	.sprites = numsoul_sprites, .nsprites = (int)(sizeof numsoul_sprites / sizeof *numsoul_sprites) }
/* ---- FireSoul: BN4's attack 0x19 (080EC44B) as BN6's 0xdc; its chips  ---- */
/* MegaMan's state 0x19 (080EC44A-080EC53E), the family of its chips' records: moved */
/* FireSoul's power attack 0xc (0800CCAE), which returns the family: copied with it */
/* FireSoul's attack for a chip he charged (0800D638), which returns the family: copied with it */
/* FireSoul's taking of the form 5 (0800E11C, BN4_FORM_ENTERS), which spawns his object: copied with it */
/* its fourth-kind 0x12 (080E33E8-080E361C): no BN6 type of its body, moved with him */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its third-kind 0x9: Elem's copy, the dispatch's 0x9, shared (its spawner copied) */
/* its sound 0xa8 (080EC4E2): BN4's song copied into the grown song table's slot 0x285, on BN4's player 9 */

static const XvBlock firesoul_blocks[] = {
	{ 0x080EC44A, 0x080EC53E, XC4_CODE + 0x75A2, 0xFCB479E8u },
	{ 0x080E33E8, 0x080E361C, XC4_CODE + 0x76A0, 0xB3D9EFE6u },
	{ 0x0800CCAE, 0x0800CCD0, XC4_CODE + 0x78E2, 0x1672BCE6u },
	{ 0x0800D638, 0x0800D664, XC4_CODE + 0x7910, 0xEA19CE29u },
	{ 0x0800E11C, 0x0800E12C, XC4_CODE + 0x7940, 0x25F4899Fu },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x7950, 0x6FFE1431u },
	{ 0x080CE49C, 0x080CE4D0, XC4_CODE + 0x7980, 0xD528564Du },
};
static const XvData firesoul_data[] = {
	{ 0x080EC45C, 0x080EC460, XV_POOL },
	{ 0x080EC460, 0x080EC468, XV_TABLE },
	{ 0x080EC4F6, 0x080EC4FC, XV_RAW },
	{ 0x080EC4FC, 0x080EC500, XV_POOL },
	{ 0x080EC500, 0x080EC51C, XV_RAW },
	{ 0x080E33F8, 0x080E33FC, XV_POOL },
	{ 0x080E33FC, 0x080E340C, XV_TABLE },
	{ 0x080E35F6, 0x080E35F8, XV_RAW },
	{ 0x080E35F8, 0x080E35FC, XV_POOL },
	{ 0x080E35FC, 0x080E3604, XV_RAW },
	{ 0x0800CCCC, 0x0800CCD0, XV_POOL },
	{ 0x0800D65E, 0x0800D660, XV_ZERO },
	{ 0x0800D660, 0x0800D664, XV_POOL },
	{ 0x0800E126, 0x0800E128, XV_ZERO },
	{ 0x0800E128, 0x0800E12C, XV_POOL },
};
static const XvPair firesoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E38, 0x0800CC52 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
};
static const XvPair firesoul_words[] = {
};
static const XvImm firesoul_imms[] = {
	{ 0x0800CCC8, THUMB_MOVS, 0, 0, 0x19, 0xDC },   /* FireSoul's power attack 0xc: the family it returns, BN4's 0x19, BN6's grown 0xdc */
	{ 0x0800D63C, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* FireSoul's attack for a chip he charged: his attack's variables, BN4's AI +0x70 (BN4_AI_ATTACK_VARS), BN6's +0xA0 (BN6_AI_ATTACK_VARS) */
	{ 0x0800D65A, THUMB_MOVS, 0, 0, 0x19, 0xDC },   /* FireSoul's attack for a chip he charged: the family it returns, BN4's 0x19, BN6's grown 0xdc */
	{ 0x080CE4B0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE4BC, THUMB_STRB, 7, 0, 0xE, 0xF },   /* the flame's spawner (SHARED3's 0x09, FireSoul's copy): the object it spawned: palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element, which BN4's +0x17 store before it set) */
	{ 0x080E342A, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E3430, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E3480, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E3488, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E34AE, THUMB_LDRB, 1, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E34FC, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E3502, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E3534, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E356E, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E3574, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E3590, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E3596, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E35B6, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E35D6, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080E35DC, THUMB_LDRB, 3, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080E3608, THUMB_MOVS, 0, 0, 0x12, 0xA5 },   /* its object's type 0x12: moved, the dispatch's 0xa5 */
	{ 0x080EC44E, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvType firesoul_types[] = {
	{ 4, 0xA5, XV_TYPE_MOVED, 0x12 },   /* BN4's fourth-kind 0x12, moved, the dispatch's 0xa5 */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
	{ 3, 0x09, XV_TYPE_SHARED4, 0x09 },   /* BN4's third-kind 0x9, Elem's copy */
};
static const XvSoundCall firesoul_sound_calls[] = {
	{ 0x080EC4E2, 0x285 },   /* its sound 0xa8: BN4's song at the grown table's slot 0x285 */
};
static const XcSong firesoul_songs[] = { { 0xA8, 0x285 } };

#define FIRESOUL_CODE { .name = "FireSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x9C00), \
	.blocks = firesoul_blocks, .nblocks = (int)(sizeof firesoul_blocks / sizeof *firesoul_blocks), \
	.data = firesoul_data, .ndata = (int)(sizeof firesoul_data / sizeof *firesoul_data), \
	.calls = firesoul_calls, .ncalls = (int)(sizeof firesoul_calls / sizeof *firesoul_calls), \
	.words = firesoul_words, .nwords = (int)(sizeof firesoul_words / sizeof *firesoul_words), \
	.imms = firesoul_imms, .nimms = (int)(sizeof firesoul_imms / sizeof *firesoul_imms), \
	.types = firesoul_types, .ntypes = (int)(sizeof firesoul_types / sizeof *firesoul_types), \
	.sound_calls = firesoul_sound_calls, .nsound_calls = (int)(sizeof firesoul_sound_calls / sizeof *firesoul_sound_calls) }
/* ---- MetlSoul: BN4's attack 0x14 (080EC0A5) as BN6's 0xdd; its chips  ---- */
/* MegaMan's state 0x14 (080EC0A4-080EC164), the family of its chips' records: moved */
/* MetlSoul's power attack 0x13 (0800CE28), which returns the family: copied with it */
/* MetlSoul's plain shot, power attack 0xb (0800CDE2), which returns BN4's buster's family: copied with it */
/* its effect 0x6: 0xcf, as ShotStar moved it */
/* its effect 0x6's sprite 5:0xa is listed by ShotStar (5:0xef): installed with it */
/* its effect 0x6: BN6's 0xcf, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xa2 (080EC132): BN4's song copied into the grown song table's slot 0x243, on BN4's player 30 */
/* its sound 0xb7: BN4's song at slot 0x37, the families' slot for it (FAMILY_SLOTS) */

static const XvBlock metlsoul_blocks[] = {
	{ 0x080EC0A4, 0x080EC164, XC4_CODE + 0x79C0, 0xE51B2D95u },
	{ 0x0800CDE2, 0x0800CE08, XC4_CODE + 0x7A82, 0x257B857Cu },
	{ 0x0800CE28, 0x0800CE4C, XC4_CODE + 0x7AB0, 0x6B4BF3F8u },
};
static const XvData metlsoul_data[] = {
	{ 0x080EC0B6, 0x080EC0B8, XV_RAW },
	{ 0x080EC0B8, 0x080EC0BC, XV_POOL },
	{ 0x080EC0BC, 0x080EC0C4, XV_TABLE },
	{ 0x0800CE48, 0x0800CE4C, XV_POOL },
};
static const XvPair metlsoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* search, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D772, XC4_BUSTER_DAMAGE },   /* his plain shot's damage (power attack 0x0B: r0 his side, r1 5, then +1): BN4's NaviStats +5 its buster's attack less one, as its own plain shot reads it (0x0800CC34); BN6 keeps the buster's attack otherwise (NaviStats +1 and a table, 0x0801265A), so his damage is BN6's own plain shot's, its +1 0 (IMMS) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair metlsoul_words[] = {
};
static const XvImm metlsoul_imms[] = {
	{ 0x0800CDEC, THUMB_ADDS, 0, 0, 0x1, 0x0 },   /* MetlSoul's plain shot: its damage's +1, which BN6's buster damage holds already (UNIT_AIMS' XC4_BUSTER_DAMAGE) */
	{ 0x0800CE04, THUMB_MOVS, 0, 0, 0x8, 0x11 },   /* MetlSoul's plain shot (power attack 0x0B): the family it returns, BN4's buster's 8, BN6's own 0x11 (BUSTER6) */
	{ 0x0800CE44, THUMB_MOVS, 0, 0, 0x14, 0xDD },   /* MetlSoul's power attack 0x13: the family it returns, BN4's 0x14, BN6's grown 0xdd */
	{ 0x080EC0A8, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EC0DC, THUMB_MOVS, 0, 0, 0xB7, 0x37 },   /* its sound 0xb7: BN4's copied into BN6's slot 0x37, a BN4 family's too */
	{ 0x080EC106, THUMB_MOVS, 7, 0, 0x23, 0x63 },   /* his punch's hit's bits (the collision region's r7): struck and pushed is bit 0x01 with a push bit in BN4 (BN4_STRUCK_PUSHED), bit 0x40 with one in BN6 (BN6_STRUCK_PUSHED), GutsSoul's punch's */
	{ 0x080EC122, THUMB_MOVS, 4, 0, 0x6, 0xCF },   /* its effect: 0x6 in BN4, 0xcf in BN6 (moved) */
};
static const XvNumber metlsoul_numbers[] = {
	{ 0x0800CE48, 0x06050601, 0x06050601 },   /* MetlSoul's charged shot's hit word (BN4 0x0800CE48, its power attack 0x13's literal, the attack's +0xC): its bits, its reach and its frames, bytes of a number as PropBom's */
};
static const XvType metlsoul_types[] = {
};
static const XvSoundCall metlsoul_sound_calls[] = {
	{ 0x080EC132, 0x243 },   /* its sound 0xa2: BN4's song at the grown table's slot 0x243 */
};
static const XcSong metlsoul_songs[] = { { 0xA2, 0x243 }, { 0xB7, 0x37 } };

#define METLSOUL_CODE { .name = "MetlSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xA000), \
	.blocks = metlsoul_blocks, .nblocks = (int)(sizeof metlsoul_blocks / sizeof *metlsoul_blocks), \
	.data = metlsoul_data, .ndata = (int)(sizeof metlsoul_data / sizeof *metlsoul_data), \
	.calls = metlsoul_calls, .ncalls = (int)(sizeof metlsoul_calls / sizeof *metlsoul_calls), \
	.words = metlsoul_words, .nwords = (int)(sizeof metlsoul_words / sizeof *metlsoul_words), \
	.imms = metlsoul_imms, .nimms = (int)(sizeof metlsoul_imms / sizeof *metlsoul_imms), \
	.numbers = metlsoul_numbers, .nnumbers = (int)(sizeof metlsoul_numbers / sizeof *metlsoul_numbers), \
	.types = metlsoul_types, .ntypes = (int)(sizeof metlsoul_types / sizeof *metlsoul_types), \
	.sound_calls = metlsoul_sound_calls, .nsound_calls = (int)(sizeof metlsoul_sound_calls / sizeof *metlsoul_sound_calls) }
/* ---- WoodSoul: BN4's attack 0x28 (080ECF45) as BN6's 0xde; its chips  ---- */
/* MegaMan's state 0x28 (080ECF44-080ED02A), the family of its chips' records: moved */
/* WoodSoul's power attack 0x57 (0800D270), which returns the family: copied with it */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 3:0x17 (080D3014): BN6's 3:0x8b, copied */
/* its sound 0x126 (080D3096): BN4's song copied into the grown song table's slot 0x303, on BN4's player 16 */
/* its chip 8 has no row of the registry (the run's by name, or none) */
/* its chip 27 has no row of the registry (the run's by name, or none) */

static const XvBlock woodsoul_blocks[] = {
	{ 0x080ECF44, 0x080ED02A, XC4_CODE + 0x7AE0, 0x58CCE70Cu },
	{ 0x080D2FDC, 0x080D3234, XC4_CODE + 0x7BD0, 0x12C9E806u },
	{ 0x0800D270, 0x0800D298, XC4_CODE + 0x7E30, 0x971E5692u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x7E60, 0x6FFE1431u },
};
static const XvData woodsoul_data[] = {
	{ 0x080ECF56, 0x080ECF58, XV_RAW },
	{ 0x080ECF58, 0x080ECF5C, XV_POOL },
	{ 0x080ECF5C, 0x080ECF64, XV_TABLE },
	{ 0x080D2FEA, 0x080D2FEC, XV_RAW },
	{ 0x080D2FEC, 0x080D2FF8, XV_TABLE },
	{ 0x080D2FF8, 0x080D2FFC, XV_POOL },
	{ 0x080D31A4, 0x080D31AC, XV_POOL },
	{ 0x080D31AC, 0x080D31BC, XV_POOL },
	{ 0x080D31BC, 0x080D3234, XV_RAW },
	{ 0x0800D292, 0x0800D294, XV_ZERO },
	{ 0x0800D294, 0x0800D298, XV_POOL },
};
static const XvPair woodsoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08043014, XC_STUBS },   /* a count over nine of the NaviStats' fields (by 0x0800D772), each against a list of its own (0x08043070, 0x0804304C), for the tornado's hits: the state's path of subfamily 2 alone (0x080ECFC8), Static's (BN4's chip 27), which no row of the registry plays; WoodSoul's power attack sets subfamily 0 and Tornado (chip 8) is BN6's own by name, so the call is the stub that returns 0 */
};
static const XvPair woodsoul_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm woodsoul_imms[] = {
	{ 0x0800D28E, THUMB_MOVS, 0, 0, 0x28, 0xDE },   /* WoodSoul's power attack 0x57: the family it returns, BN4's 0x28, BN6's grown 0xde */
	{ 0x080D3012, THUMB_MOVS, 2, 0, 0x17, 0x8B },   /* its object's sprite: list 3 0x17 in BN4, 0x8b in BN6 (copied) */
	{ 0x080D305A, THUMB_LDRB, 0, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080D305C, THUMB_CMP, 0, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080D30BC, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D3110, THUMB_LDRB, 0, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080D3112, THUMB_CMP, 0, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080D3140, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080ECF48, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvType woodsoul_types[] = {
	{ 3, 0x31, XV_TYPE_MOVED4, 0x31 },   /* BN4's third-kind 0x31, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite woodsoul_sprites[] = {
	{ 3, 0x17, 3, 0x8B, XC4_ROOM_ROW(57), 0x900 },   /* BN4's 3:0x17, the room's row 57 */
};
static const XvSoundCall woodsoul_sound_calls[] = {
	{ 0x080D3096, 0x303 },   /* its sound 0x126: BN4's song at the grown table's slot 0x303 */
};
static const XcSong woodsoul_songs[] = { { 0x126, 0x303 } };

#define WOODSOUL_CODE { .name = "WoodSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xA400), \
	.blocks = woodsoul_blocks, .nblocks = (int)(sizeof woodsoul_blocks / sizeof *woodsoul_blocks), \
	.data = woodsoul_data, .ndata = (int)(sizeof woodsoul_data / sizeof *woodsoul_data), \
	.calls = woodsoul_calls, .ncalls = (int)(sizeof woodsoul_calls / sizeof *woodsoul_calls), \
	.words = woodsoul_words, .nwords = (int)(sizeof woodsoul_words / sizeof *woodsoul_words), \
	.imms = woodsoul_imms, .nimms = (int)(sizeof woodsoul_imms / sizeof *woodsoul_imms), \
	.types = woodsoul_types, .ntypes = (int)(sizeof woodsoul_types / sizeof *woodsoul_types), \
	.sound_calls = woodsoul_sound_calls, .nsound_calls = (int)(sizeof woodsoul_sound_calls / sizeof *woodsoul_sound_calls), \
	.sprites = woodsoul_sprites, .nsprites = (int)(sizeof woodsoul_sprites / sizeof *woodsoul_sprites) }
/* ---- ProtSoul: BN4's attack 0x25 (080ECCF3) as BN6's 0xdf; its chips  ---- */
/* MegaMan's state 0x25 (080ECCF2-080ECE14), the family of its chips' records: moved */
/* ProtSoul's power attack 0x6a (0800D3C0), which returns the family: copied with it */
/* JunkSoul's taking of the form 10 (0800E146, BN4_FORM_ENTERS), which spawns his object: copied with it */
/* its sprite 3:0x1b (080D2250): BN6's 3:0x8c, copied */
/* its sound 0x8b (080CFC6E): BN4's song copied into the grown song table's slot 0x305, on BN4's player 9 */
/* its sound 0xc1 (080D227E): BN4's song copied into the grown song table's slot 0x304, on BN4's player 8 */
/* its chip 88 has no row of the registry (the run's by name, or none) */
/* its chip 89 has no row of the registry (the run's by name, or none) */
/* its chip 90 has no row of the registry (the run's by name, or none) */

static const XvBlock protsoul_blocks[] = {
	{ 0x080ECCF2, 0x080ECE14, XC4_CODE + 0x7E92, 0x1D545F8Au },
	{ 0x080D2224, 0x080D235C, XC4_CODE + 0x7FC0, 0xB2BFCCB3u },
	{ 0x080CFBB0, 0x080CFD48, XC4_CODE + 0x8100, 0xBDC5644Eu },
	{ 0x080CD330, 0x080CD47C, XC4_CODE + 0x82A0, 0x8C9659F3u },
	{ 0x080CD2A8, 0x080CD330, XC4_CODE + 0x83F0, 0x7964A393u },
	{ 0x080CFB8C, 0x080CFBB0, XC4_CODE + 0x8480, 0x2D6E2192u },
	{ 0x0800D3C0, 0x0800D3E8, XC4_CODE + 0x84B0, 0x2D914F1Fu },
	{ 0x0800E146, 0x0800E174, XC4_CODE + 0x84E2, 0x8B2BBA46u },
};
static const XvData protsoul_data[] = {
	{ 0x080ECD04, 0x080ECD08, XV_POOL },
	{ 0x080ECD08, 0x080ECD0C, XV_TABLE },
	{ 0x080ECDD4, 0x080ECDE4, XV_POOL },
	{ 0x080ECDE4, 0x080ECE14, XV_RAW },
	{ 0x080D2236, 0x080D2238, XV_RAW },
	{ 0x080D2238, 0x080D223C, XV_POOL },
	{ 0x080D223C, 0x080D2248, XV_TABLE },
	{ 0x080D22C0, 0x080D22C4, XV_POOL },
	{ 0x080D22C4, 0x080D22CC, XV_TABLE },
	{ 0x080CFBC2, 0x080CFBC4, XV_RAW },
	{ 0x080CFBC4, 0x080CFBC8, XV_POOL },
	{ 0x080CFBC8, 0x080CFBD4, XV_TABLE },
	{ 0x080CFC7E, 0x080CFC80, XV_RAW },
	{ 0x080CFC80, 0x080CFC84, XV_POOL },
	{ 0x080CFCC4, 0x080CFCC8, XV_POOL },
	{ 0x080CFCC8, 0x080CFCD0, XV_TABLE },
	{ 0x080CFD46, 0x080CFD48, XV_RAW },
	{ 0x080CD342, 0x080CD344, XV_RAW },
	{ 0x080CD344, 0x080CD348, XV_POOL },
	{ 0x080CD348, 0x080CD354, XV_TABLE },
	{ 0x080CD478, 0x080CD47C, XV_POOL },
	{ 0x080CD2A8, 0x080CD330, XV_RAW },
	{ 0x080CFB8C, 0x080CFBB0, XV_RAW },
	{ 0x0800D3E2, 0x0800D3E4, XV_ZERO },
	{ 0x0800D3E4, 0x0800D3E8, XV_POOL },
	{ 0x0800E162, 0x0800E164, XV_ZERO },
	{ 0x0800E164, 0x0800E168, XV_POOL },
	{ 0x0800E168, 0x0800E170, XV_RAW },
	{ 0x0800E170, 0x0800E174, XV_POOL },
};
static const XvPair protsoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* search, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B0CA, 0x0800EB6C },   /* project:project:searchman, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
};
static const XvPair protsoul_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm protsoul_imms[] = {
	{ 0x0800D3DC, THUMB_STRB, 0, 6, 0x1A, 0x15 },   /* ProtSoul's shield (power attack 0x6A): his B and left's lock, 0x28 frames, at his AI data's +0x1A in BN4 (BN4_AI_LEFT_HOLD: its window waits while it stands, 0x0800BE9C) and +0x15 in BN6 (BN6_AI_LEFT_HOLD, 0x08013136; counted down at 0x080107E8) */
	{ 0x0800D3DE, THUMB_MOVS, 0, 0, 0x25, 0xDF },   /* ProtSoul's power attack 0x6a: the family it returns, BN4's 0x25, BN6's grown 0xdf */
	{ 0x080CD38A, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CD3E8, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CFCA6, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D224C, THUMB_MOVS, 2, 0, 0x1B, 0x8C },   /* its object's sprite: list 3 0x1b in BN4, 0x8c in BN6 (copied) */
	{ 0x080ECCF6, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvType protsoul_types[] = {
	{ 3, 0x00, XV_TYPE_MOVED4, 0x00 },   /* BN4's third-kind 0x0, moved, the chips' page */
	{ 3, 0x16, XV_TYPE_MOVED4, 0x16 },   /* BN4's third-kind 0x16, moved, the chips' page */
	{ 3, 0x2B, XV_TYPE_MOVED4, 0x2B },   /* BN4's third-kind 0x2b, moved, the chips' page */
};
static const XvSprite protsoul_sprites[] = {
	{ 3, 0x1B, 3, 0x8C, XC4_ROOM_ROW(58), 0xE00 },   /* BN4's 3:0x1b, the room's row 58 */
};
static const XvSoundCall protsoul_sound_calls[] = {
	{ 0x080CFC6E, 0x305 },   /* its sound 0x8b: BN4's song at the grown table's slot 0x305 */
	{ 0x080D227E, 0x304 },   /* its sound 0xc1: BN4's song at the grown table's slot 0x304 */
};
static const XcSong protsoul_songs[] = { { 0x8B, 0x305 }, { 0xC1, 0x304 } };

#define PROTSOUL_CODE { .name = "ProtSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xA800), \
	.blocks = protsoul_blocks, .nblocks = (int)(sizeof protsoul_blocks / sizeof *protsoul_blocks), \
	.data = protsoul_data, .ndata = (int)(sizeof protsoul_data / sizeof *protsoul_data), \
	.calls = protsoul_calls, .ncalls = (int)(sizeof protsoul_calls / sizeof *protsoul_calls), \
	.words = protsoul_words, .nwords = (int)(sizeof protsoul_words / sizeof *protsoul_words), \
	.imms = protsoul_imms, .nimms = (int)(sizeof protsoul_imms / sizeof *protsoul_imms), \
	.types = protsoul_types, .ntypes = (int)(sizeof protsoul_types / sizeof *protsoul_types), \
	.sound_calls = protsoul_sound_calls, .nsound_calls = (int)(sizeof protsoul_sound_calls / sizeof *protsoul_sound_calls), \
	.sprites = protsoul_sprites, .nsprites = (int)(sizeof protsoul_sprites / sizeof *protsoul_sprites) }
/* ---- RollSoul: BN4's attack 0x1b (080EC575) as BN6's 0xe0; its chips  ---- */
/* MegaMan's state 0x1b (080EC574-080EC642), the family of its chips' records: moved */
/* RollSoul's power attack 0x22 (0800CF20), which returns the family: copied with it */
/* its table 080CE5B0's kind 0: sprite 3:0x10 in BN4, 0x8d in BN6 (copied) */
/* its effect 0x56: BN6's 0xbe, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x132 (080EC5E2): BN4's song copied into the grown song table's slot 0x208, on BN4's player 27 */

static const XvBlock rollsoul_blocks[] = {
	{ 0x080EC574, 0x080EC642, XC4_CODE + 0x8510, 0x9801B3E1u },
	{ 0x080CE6E0, 0x080CE840, XC4_CODE + 0x85E0, 0x5AA41525u },
	{ 0x080CE5B0, 0x080CE6E0, XC4_CODE + 0x8740, 0x69329294u },
	{ 0x0800AD2A, 0x0800B12C, XC4_CODE + 0x8872, 0x793106FEu },
	{ 0x0800CF20, 0x0800CF42, XC4_CODE + 0x8C80, 0x98F648D7u },
};
static const XvData rollsoul_data[] = {
	{ 0x080EC586, 0x080EC588, XV_RAW },
	{ 0x080EC588, 0x080EC58C, XV_POOL },
	{ 0x080EC58C, 0x080EC594, XV_TABLE },
	{ 0x080CE6F2, 0x080CE6F4, XV_RAW },
	{ 0x080CE6F4, 0x080CE6F8, XV_POOL },
	{ 0x080CE6F8, 0x080CE704, XV_TABLE },
	{ 0x080CE828, 0x080CE83C, XV_RAW },
	{ 0x080CE83C, 0x080CE840, XV_POOL },
	{ 0x080CE5B0, 0x080CE6E0, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
};
static const XvPair rollsoul_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800B4B0, XC4_STEP_OUT },   /* the step his pad asks, where he can stand (BN4_STEP_ASK_PANEL, its panel in r0, r1): BN6's ask and test (BN6_STEP_ASK, BN6_STEP_ASK_PANEL), the step in r0 for XC4_STEP_START */
	{ 0x0800B6DC, BN6_SHOT_LAG },   /* the lag's frames by the free panels before him (BN4_SHOT_LAG, r2 0): BN6's twin by body, its table's row 0 BN4's bytes (BN4_SHOT_LAGS, BN6_SHOT_LAGS) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C208, XC_STUBS },   /* the step's style (BN4_STEP_ASK_STYLE, into r2 for the step's start): BN6 reads its own after the attack's end as BN4 does, in XC4_STEP_START, so the call is the stub that returns 0 */
	{ 0x0800C9BA, XC4_STEP_START },   /* the step begun (BN4_STEP_ASK_START, r0, r1 its panel, r2 its style): BN6's, by the step XC4_STEP_OUT left in r0, its style and kind BN6's */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair rollsoul_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm rollsoul_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x0800CF3E, THUMB_MOVS, 0, 0, 0x1B, 0xE0 },   /* RollSoul's power attack 0x22: the family it returns, BN4's 0x1b, BN6's grown 0xe0 */
	{ 0x080CE74A, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE79A, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE7D6, THUMB_MOVS, 4, 0, 0x56, 0xBE },   /* its effect: 0x56 in BN4, 0xbe in BN6 (moved) */
	{ 0x080EC578, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvType rollsoul_types[] = {
	{ 3, 0x0B, XV_TYPE_MOVED4, 0x0B },   /* BN4's third-kind 0xb, moved, the chips' page */
};
static const XvSprite rollsoul_sprites[] = {
	{ 3, 0x10, 3, 0x8D, XC4_ROOM_ROW(59), 0x200 },   /* BN4's 3:0x10, the room's row 59 */
	{ 4, 0x15, 4, 0x92, XC4_ROOM_ROW(60), 0x800 },   /* BN4's 4:0x15, the room's row 60 */
};
static const XvId rollsoul_effects[] = { { 0x56, 0xBE } };
static const XvByte rollsoul_bytes[] = {
	{ 0x080CE5B6, 0x10, 0x8D },   /* its table's kind 0: list 3 0x10 in BN4, 0x8d in BN6 (copied) */
};
static const XvSoundCall rollsoul_sound_calls[] = {
	{ 0x080EC5E2, 0x208 },   /* its sound 0x132: BN4's song at the grown table's slot 0x208 */
};
static const XcSong rollsoul_songs[] = { { 0x132, 0x208 } };

#define ROLLSOUL_CODE { .name = "RollSoul (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xAC00), \
	.blocks = rollsoul_blocks, .nblocks = (int)(sizeof rollsoul_blocks / sizeof *rollsoul_blocks), \
	.data = rollsoul_data, .ndata = (int)(sizeof rollsoul_data / sizeof *rollsoul_data), \
	.calls = rollsoul_calls, .ncalls = (int)(sizeof rollsoul_calls / sizeof *rollsoul_calls), \
	.words = rollsoul_words, .nwords = (int)(sizeof rollsoul_words / sizeof *rollsoul_words), \
	.imms = rollsoul_imms, .nimms = (int)(sizeof rollsoul_imms / sizeof *rollsoul_imms), \
	.types = rollsoul_types, .ntypes = (int)(sizeof rollsoul_types / sizeof *rollsoul_types), \
	.sound_calls = rollsoul_sound_calls, .nsound_calls = (int)(sizeof rollsoul_sound_calls / sizeof *rollsoul_sound_calls), \
	.sprites = rollsoul_sprites, .nsprites = (int)(sizeof rollsoul_sprites / sizeof *rollsoul_sprites), \
	.effects = rollsoul_effects, .neffects = (int)(sizeof rollsoul_effects / sizeof *rollsoul_effects), \
	.bytes = rollsoul_bytes, .nbytes = (int)(sizeof rollsoul_bytes / sizeof *rollsoul_bytes) }
/* ---- ColdManChip: BN4's navi 0x49 (080CC2C1) as BN6's 0xc9; its chips 266 (712), 267 (713), 268 (714) ---- */
/* its object, the fourth kind's 0x7b (080EAA88-080EAB58), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (ColdMan's object steps MegaMan out and counts 0x0A down in the same frame (0x080EAADC-0x080EAAF2), calls the Navi's spawner on the frame its count goes under 0 (the eleventh), counts 0x14 down only while his word is 0 (0x080EAB16-0x080EAB22) and steps MegaMan in and ends on the frame that count goes under 0: no wait after the step in. BN6's object waits 0x1E out of its own state, calls the routine a frame after, waits 0x1E in a state of its own after the word and 0x1E more after its step in) */
/* his spawner (080CC2C0) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080CC2C0) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x56 (080CC04C-080CC3D8), which his spawner (080CC2C0) spawns: moved */
/* his battle sprite 2:0xe (080CC09E): coldman's, list 2's 0x4f (seat 15) */
/* its sprite 4:0x2 (080E1428): BN6's 4:0x91, copied */
/* its effect 0x2: 0xc5, as TimeBomb moved it */
/* its effect 0x2's sprite 5:0x2 is listed by MokoRus (5:0xec): installed with it */
/* its effect 0x2: BN6's 0xc5, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x13's sprite 5:0xd, which MokoRus lists: listed by it too, the same number (5:0xeb), as its effect's row needs its sprite among its own */
/* its sound 0xa3 (080E158A): BN4's song copied into the grown song table's slot 0x312, on BN4's player 9 */
/* its sound 0xaa (080CC13C, 080E148C): BN4's song copied into the grown song table's slot 0x310, on BN4's player 29 */
/* its sound 0xb0 (080CC0E0): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0x150 (080CC2A4): BN4's song copied into the grown song table's slot 0x311, on BN4's player 9 */
/* its chip 268 is a dark chip of BN4's (row 714): a battle it is used in costs 20 max HP */

static const XvBlock coldmanchip_blocks[] = {
	{ 0x080CC04C, 0x080CC3D8, XC4_CODE + 0x8CB0, 0x7EF3D118u },
	{ 0x080E13FC, 0x080E15C8, XC4_CODE + 0x9040, 0x24BA1433u },
};
static const XvData coldmanchip_data[] = {
	{ 0x080CC05E, 0x080CC060, XV_RAW },
	{ 0x080CC060, 0x080CC064, XV_POOL },
	{ 0x080CC064, 0x080CC070, XV_TABLE },
	{ 0x080CC100, 0x080CC104, XV_POOL },
	{ 0x080CC104, 0x080CC110, XV_TABLE },
	{ 0x080CC15C, 0x080CC160, XV_POOL },
	{ 0x080CC160, 0x080CC164, XV_TABLE },
	{ 0x080CC188, 0x080CC18C, XV_POOL },
	{ 0x080CC18C, 0x080CC19C, XV_TABLE },
	{ 0x080CC2BA, 0x080CC2BC, XV_RAW },
	{ 0x080CC2BC, 0x080CC2C0, XV_POOL },
	{ 0x080CC37E, 0x080CC380, XV_RAW },
	{ 0x080CC380, 0x080CC388, XV_POOL },
	{ 0x080CC3D6, 0x080CC3D8, XV_RAW },
	{ 0x080E140E, 0x080E1410, XV_RAW },
	{ 0x080E1410, 0x080E1414, XV_POOL },
	{ 0x080E1414, 0x080E1420, XV_TABLE },
	{ 0x080E1492, 0x080E1494, XV_RAW },
	{ 0x080E1494, 0x080E1498, XV_POOL },
	{ 0x080E14CE, 0x080E14D0, XV_RAW },
	{ 0x080E14D0, 0x080E14D4, XV_POOL },
	{ 0x080E14D4, 0x080E14E0, XV_TABLE },
	{ 0x080E15C4, 0x080E15C8, XV_POOL },
};
static const XvPair coldmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* his sprite unpacked (r0 0xBC, his enemy id 188: BN4's battle sprites of a Navi in LZ77 are unpacked into a cache of eight by this before they are drawn, its 1 or 0 read by no code after it, movs r0,#0x80 at 0x080CC098): BN6 draws the moved Navi's sprite from its seat, which the engine fills as the chip is used (XChipUnit.navis), so the call is the stub that returns 0 */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B44C, 0x0800F830 },   /* project:project:chips, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E621C, 0x080E5AE4 },   /* search, SAME */
};
static const XvPair coldmanchip_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm coldmanchip_imms[] = {
	{ 0x080CC07E, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080CC09C, THUMB_MOVS, 2, 0, 0xE, 0x4F },   /* his battle sprite: BN4's list 2 0xe, the moved Navi's 0x4f in BN6 (coldman's) */
	{ 0x080CC2C4, THUMB_MOVS, 0, 0, 0x56, 0xA3 },   /* the chip's Navi's type 0x56 (the first kind): moved, the dispatch's 0xa3 */
	{ 0x080CC2D4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E1424, THUMB_MOVS, 2, 0, 0x2, 0x91 },   /* its object's sprite: list 4 0x2 in BN4, 0x91 in BN6 (copied) */
	{ 0x080E14A4, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080E14FA, THUMB_LDRB, 0, 0, 0xD, 0xF },   /* collision data +0xd in BN4, +0xf in BN6 */
	{ 0x080E1540, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080E1582, THUMB_MOVS, 4, 0, 0x2, 0xC5 },   /* its effect: 0x2 in BN4, 0xc5 in BN6 (moved) */
	{ 0x080E15B2, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber coldmanchip_numbers[] = {
	{ 0x080CC2BC, 0x0405FF01, 0x0405FF01 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4: its hit's kinds), which BN6's own attacks pass the same (eight of its pools) */
	{ 0x080E15C4, 0x0C800000, 0x0C800000 },   /* the hits word's bits ColdMan's Navi chip's ice cube tests to break where it is (BN4 0x080E14A6, its collision's +0x54, BN6's +0x70): the alliance words both games' hit passes OR in (0x0A800000's kin); BN6's own third-kind 0xA3, the same cube, tests the same word at the same place (0x080DB166, its pool 0x080DB284) */
};
static const XvType coldmanchip_types[] = {
	{ 3, 0xA3, XV_TYPE_MOVED4, 0xA3 },   /* BN4's third-kind 0xa3, moved, the chips' page */
	{ 1, 0xA3, XV_TYPE_MOVED, 0x56 },   /* BN4's first-kind 0x56, moved, the dispatch's 0xa3 */
};
static const XvSprite coldmanchip_sprites[] = {
	{ 4, 0x02, 4, 0x91, XC4_ROOM_ROW(61), 0x1300 },   /* BN4's 4:0x2, the room's row 61 */
	{ 5, 0x0D, 5, 0xEB, XC4_ROOM_ROW(62), 0x2300 },   /* BN4's 5:0xd, the room's row 62 */
};
static const XvId coldmanchip_effects[] = { { 0x13, 0xBD } };
static const XvSoundCall coldmanchip_sound_calls[] = {
	{ 0x080E158A, 0x312 },   /* its sound 0xa3: BN4's song at the grown table's slot 0x312 */
	{ 0x080CC13C, 0x310 },   /* its sound 0xaa: BN4's song at the grown table's slot 0x310 */
	{ 0x080E148C, 0x310 },   /* its sound 0xaa: BN4's song at the grown table's slot 0x310 */
	{ 0x080CC0E0, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080CC2A4, 0x311 },   /* its sound 0x150: BN4's song at the grown table's slot 0x311 */
};
static const XcSong coldmanchip_songs[] = { { 0xA3, 0x312 }, { 0xAA, 0x310 }, { 0xB0, 0x1E2 }, { 0x150, 0x311 } };

#define COLDMANCHIP_CODE { .name = "ColdManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xB000), \
	.blocks = coldmanchip_blocks, .nblocks = (int)(sizeof coldmanchip_blocks / sizeof *coldmanchip_blocks), \
	.data = coldmanchip_data, .ndata = (int)(sizeof coldmanchip_data / sizeof *coldmanchip_data), \
	.calls = coldmanchip_calls, .ncalls = (int)(sizeof coldmanchip_calls / sizeof *coldmanchip_calls), \
	.words = coldmanchip_words, .nwords = (int)(sizeof coldmanchip_words / sizeof *coldmanchip_words), \
	.imms = coldmanchip_imms, .nimms = (int)(sizeof coldmanchip_imms / sizeof *coldmanchip_imms), \
	.numbers = coldmanchip_numbers, .nnumbers = (int)(sizeof coldmanchip_numbers / sizeof *coldmanchip_numbers), \
	.types = coldmanchip_types, .ntypes = (int)(sizeof coldmanchip_types / sizeof *coldmanchip_types), \
	.sound_calls = coldmanchip_sound_calls, .nsound_calls = (int)(sizeof coldmanchip_sound_calls / sizeof *coldmanchip_sound_calls), \
	.sprites = coldmanchip_sprites, .nsprites = (int)(sizeof coldmanchip_sprites / sizeof *coldmanchip_sprites), \
	.effects = coldmanchip_effects, .neffects = (int)(sizeof coldmanchip_effects / sizeof *coldmanchip_effects) }
/* ---- LaserManChip: BN4's navi 0x43 (080CAD99) as BN6's 0xc3; its chips 272 (718), 273 (719), 274 (720) ---- */
/* its object, the fourth kind's 0x75 (080EA3F8-080EA4C8), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (LaserMan's object waits as ColdMan's (0x080EA458, 0x080EA480: 0x0A, then 0x14 while his word is 0)) */
/* his spawner (080CAD98) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080CAD98) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x4e (080CABE4-080CADC0), which his spawner (080CAD98) spawns: moved */
/* his battle sprite 2:0x16 (080CAC36): laserman's, list 2's 0x54 (seat 20) */
/* his battle sprite 2:0x16 (080E0E3C): laserman's, list 2's 0x54 (seat 20) */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xb0 (080CAC78): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0x103 (080CAD68): BN4's song copied into the grown song table's slot 0x318, on BN4's player 5 */
/* its chip 274 is a dark chip of BN4's (row 720): a battle it is used in costs 20 max HP */

static const XvBlock lasermanchip_blocks[] = {
	{ 0x080CABE4, 0x080CADC0, XC4_CODE + 0x9210, 0x8ED6E008u },
	{ 0x080E0E0C, 0x080E1028, XC4_CODE + 0x93F0, 0x3E1DA4EAu },
};
static const XvData lasermanchip_data[] = {
	{ 0x080CABF6, 0x080CABF8, XV_RAW },
	{ 0x080CABF8, 0x080CABFC, XV_POOL },
	{ 0x080CABFC, 0x080CAC08, XV_TABLE },
	{ 0x080CACA8, 0x080CACAC, XV_POOL },
	{ 0x080CACAC, 0x080CACB4, XV_TABLE },
	{ 0x080CACEC, 0x080CACF0, XV_POOL },
	{ 0x080CACF0, 0x080CACFC, XV_TABLE },
	{ 0x080CADBC, 0x080CADC0, XV_POOL },
	{ 0x080E0E1E, 0x080E0E20, XV_RAW },
	{ 0x080E0E20, 0x080E0E24, XV_POOL },
	{ 0x080E0E24, 0x080E0E30, XV_TABLE },
	{ 0x080E0E96, 0x080E0E98, XV_RAW },
	{ 0x080E0E98, 0x080E0E9C, XV_POOL },
	{ 0x080E0E9C, 0x080E0EB4, XV_RAW },
	{ 0x080E0EC2, 0x080E0EC4, XV_RAW },
	{ 0x080E0EC4, 0x080E0EC8, XV_POOL },
	{ 0x080E0EC8, 0x080E0ED0, XV_TABLE },
	{ 0x080E0F46, 0x080E0F48, XV_RAW },
	{ 0x080E0F48, 0x080E0F4C, XV_POOL },
	{ 0x080E0F4C, 0x080E0F64, XV_POOL },
	{ 0x080E0F64, 0x080E0FC8, XV_RAW },
	{ 0x080E1022, 0x080E1024, XV_RAW },
	{ 0x080E1024, 0x080E1028, XV_POOL },
};
static const XvPair lasermanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* his sprite unpacked (r0 0xD0, his enemy id 208), as ColdMan's chip's: BN6 draws the moved Navi's sprite from its seat, which the engine fills as the chip is used (XChipUnit.navis), so the call is the stub that returns 0 */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BFF4, XC4_AI_OF_SIDE },   /* his user's AI data by his side (BN4_AI_OF_SIDE: one a side at 0x02035B20 + 0xC0), whose keys his SP and DS read for the way his laser turns (0x080CAD1C: ldrh of +0x24, BN4_AI_KEYS' second set, BN6's +0x2A: IMMS); BN6 keeps a pool, a player's at his object's +0x58: the project's own routine finds the side's player */
	{ 0x0800D772, 0x080136CC },   /* project:project:chips, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair lasermanchip_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm lasermanchip_imms[] = {
	{ 0x080CAC16, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080CAC34, THUMB_MOVS, 2, 0, 0x16, 0x54 },   /* his battle sprite: BN4's list 2 0x16, the moved Navi's 0x54 in BN6 (laserman's) */
	{ 0x080CAD1C, THUMB_LDRH, 0, 0, 0x24, 0x2A },   /* LaserMan's Navi chip's SP and DS: his user's keys (BN4_AI_KEYS' second set at his AI data's +0x24, its up 0x40, down 0x80 and right 0x10 the way the laser turns), BN6's twin's at +0x2A (0x08012DFC writes BN4's +0x1C to +0x2B at BN6's +0x22 to +0x31, store by store) */
	{ 0x080CAD9C, THUMB_MOVS, 0, 0, 0x4E, 0xA4 },   /* the chip's Navi's type 0x4e (the first kind): moved, the dispatch's 0xa4 */
	{ 0x080CADAC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E0E38, THUMB_MOVS, 2, 0, 0x16, 0x54 },   /* his battle sprite: BN4's list 2 0x16, the moved Navi's 0x54 in BN6 (laserman's) */
	{ 0x080E0FEE, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E1014, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber lasermanchip_numbers[] = {
	{ 0x080E1024, 0x0B05FF08, 0x0B05FF08 },   /* a collision region's spawn word (LaserMan's third kind 0x41's, 0x080D58CE, its r4 to 0x080CD81E), as 0x0405FF09 with its first and last bytes its own */
};
static const XvType lasermanchip_types[] = {
	{ 3, 0xA0, XV_TYPE_MOVED4, 0xA0 },   /* BN4's third-kind 0xa0, moved, the chips' page */
	{ 1, 0xA4, XV_TYPE_MOVED, 0x4E },   /* BN4's first-kind 0x4e, moved, the dispatch's 0xa4 */
};
static const XvSoundCall lasermanchip_sound_calls[] = {
	{ 0x080CAC78, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080CAD68, 0x318 },   /* its sound 0x103: BN4's song at the grown table's slot 0x318 */
};
static const XcSong lasermanchip_songs[] = { { 0xB0, 0x1E2 }, { 0x103, 0x318 } };

#define LASERMANCHIP_CODE { .name = "LaserManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xB400), \
	.blocks = lasermanchip_blocks, .nblocks = (int)(sizeof lasermanchip_blocks / sizeof *lasermanchip_blocks), \
	.data = lasermanchip_data, .ndata = (int)(sizeof lasermanchip_data / sizeof *lasermanchip_data), \
	.calls = lasermanchip_calls, .ncalls = (int)(sizeof lasermanchip_calls / sizeof *lasermanchip_calls), \
	.words = lasermanchip_words, .nwords = (int)(sizeof lasermanchip_words / sizeof *lasermanchip_words), \
	.imms = lasermanchip_imms, .nimms = (int)(sizeof lasermanchip_imms / sizeof *lasermanchip_imms), \
	.numbers = lasermanchip_numbers, .nnumbers = (int)(sizeof lasermanchip_numbers / sizeof *lasermanchip_numbers), \
	.types = lasermanchip_types, .ntypes = (int)(sizeof lasermanchip_types / sizeof *lasermanchip_types), \
	.sound_calls = lasermanchip_sound_calls, .nsound_calls = (int)(sizeof lasermanchip_sound_calls / sizeof *lasermanchip_sound_calls) }
/* ---- MetalManChip: BN4's navi 0x3c (080C8103) as BN6's 0xbc; its chips 245 (700), 246 (701), 247 (702) ---- */
/* its object serves 6 Navis by a table of their spawners: its chips' third parameter 0x10, 080C8102 */
/* its object, the fourth kind's 0x42 (080E6A18-080E6B44), not moved: BN6's Navi object in its place */
/* its object waits ('0x1e', '0x1e') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit steps MegaMan in at once (MetalMan's object waits 0x1E out of its state 0 as BN6's, calls the Navi the frame after, and on the frame his word is clear goes to its state 8, which steps MegaMan in and waits 0x1E before it ends (0x080E6AF8): BN6's state 0xC's work, with no wait of BN6's state 8 before it) */
/* his spawner (080C8102) takes his panel as a halfword in r1 and his side in r3, which BN6's Navi object hands apart and not: the unit's entry a wrapper that joins the one and loads the other (R3_SIDE_XY) */
/* the chip's Navi, the first kind's 0x40 (080C7D44-080C8120), which his spawner (080C8102) spawns: moved */
/* his battle sprite 2:0x9 (080C7D6C): metalman's, list 2's 0x48 (seat 8) */
/* its sound 0xa2 (080C80E4): BN4's song copied into the grown song table's slot 0x243, on BN4's player 30 */
/* its sound 0xb0 (080C7E16): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xb7: BN4's song at slot 0x37, the families' slot for it (FAMILY_SLOTS) */
/* its chip 247 is a dark chip of BN4's (row 702): a battle it is used in costs 20 max HP */

static const XvBlock metalmanchip_blocks[] = {
	{ 0x080C7D44, 0x080C8120, XC4_CODE + 0x9610, 0x5B6D060Au },
	{ 0x0800C09A, 0x0800C0A6, XC4_CODE + 0x99F2, 0xEE9C0802u },
};
static const XvData metalmanchip_data[] = {
	{ 0x080C7D52, 0x080C7D54, XV_RAW },
	{ 0x080C7D54, 0x080C7D60, XV_TABLE },
	{ 0x080C7D60, 0x080C7D64, XV_POOL },
	{ 0x080C7DC4, 0x080C7DC8, XV_POOL },
	{ 0x080C7DDE, 0x080C7DE0, XV_RAW },
	{ 0x080C7DE0, 0x080C7DEC, XV_TABLE },
	{ 0x080C7DEC, 0x080C7DF0, XV_POOL },
	{ 0x080C7DFE, 0x080C7E00, XV_RAW },
	{ 0x080C7E00, 0x080C7E04, XV_POOL },
	{ 0x080C7E04, 0x080C7E08, XV_TABLE },
	{ 0x080C7E6E, 0x080C7E70, XV_RAW },
	{ 0x080C7E70, 0x080C7E74, XV_POOL },
	{ 0x080C7E74, 0x080C7E8C, XV_TABLE },
	{ 0x080C7F38, 0x080C7F3C, XV_POOL },
	{ 0x080C7F3C, 0x080C7F44, XV_RAW },
	{ 0x080C809E, 0x080C80A0, XV_RAW },
	{ 0x080C80A0, 0x080C80A4, XV_POOL },
	{ 0x080C80EA, 0x080C80EC, XV_RAW },
	{ 0x080C80EC, 0x080C80F0, XV_POOL },
};
static const XvPair metalmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009C4C, 0x0800CA8C },   /* project:project:chips, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* search, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x0800BFF4, 0x08010022 },   /* project:project:chips, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080406A4, XC_STUBS },   /* flag 0x1187 tested (BN4_FLAG_1187_TEST) before his fist is aimed: set, he keeps still. A run never sets it, so the call is the stub that returns 0 (as NaviPowers' same call) */
	{ 0x080C79A0, XN_BN4_CODE + 0x12978 },   /* metalman's copy of BN4's 080C79A0 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E5B44, XN_BN4_CODE + 0x6978 },   /* searchman's copy of BN4's 080E5B44 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080F3E36, XN_BN4_CODE + 0x144A6 },   /* metalman's copy of BN4's 080F3E36 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
};
static const XvPair metalmanchip_words[] = {
};
static const XvImm metalmanchip_imms[] = {
	{ 0x080C7D6A, THUMB_MOVS, 2, 0, 0x9, 0x48 },   /* his battle sprite: BN4's list 2 0x9, the moved Navi's 0x48 in BN6 (metalman's) */
	{ 0x080C7F50, THUMB_MOVS, 0, 0, 0xB7, 0x37 },   /* its sound 0xb7: BN4's copied into BN6's slot 0x37, a BN4 family's too */
	{ 0x080C8012, THUMB_LDRH, 0, 3, 0x24, 0x2A },   /* MetalMan's Navi chip: his user's keys held (BN4_AI_KEYS' second set at his AI data's +0x24, its bit 0 whether he aims), BN6's twin's at +0x2A (0x08012DFC writes BN4's +0x1C to +0x2B at BN6's +0x22 to +0x31, LaserMan's chip's same load) */
	{ 0x080C8026, THUMB_LDRH, 0, 3, 0x26, 0x2C },   /* MetalMan's Navi chip: his user's keys' next word (+0x26, its 0x40 and 0x80 his fist's row up and down), BN6's at +0x2C, as +0x24's */
	{ 0x080C8106, THUMB_MOVS, 0, 0, 0x40, 0xA5 },   /* the chip's Navi's type 0x40 (the first kind): moved, the dispatch's 0xa5 */
};
static const XvType metalmanchip_types[] = {
	{ 1, 0xA5, XV_TYPE_MOVED, 0x40 },   /* BN4's first-kind 0x40, moved, the dispatch's 0xa5 */
};
static const XvSoundCall metalmanchip_sound_calls[] = {
	{ 0x080C80E4, 0x243 },   /* its sound 0xa2: BN4's song at the grown table's slot 0x243 */
	{ 0x080C7E16, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong metalmanchip_songs[] = { { 0xA2, 0x243 }, { 0xB0, 0x1E2 }, { 0xB7, 0x37 } };

#define METALMANCHIP_CODE { .name = "MetalManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xB800), \
	.blocks = metalmanchip_blocks, .nblocks = (int)(sizeof metalmanchip_blocks / sizeof *metalmanchip_blocks), \
	.data = metalmanchip_data, .ndata = (int)(sizeof metalmanchip_data / sizeof *metalmanchip_data), \
	.calls = metalmanchip_calls, .ncalls = (int)(sizeof metalmanchip_calls / sizeof *metalmanchip_calls), \
	.words = metalmanchip_words, .nwords = (int)(sizeof metalmanchip_words / sizeof *metalmanchip_words), \
	.imms = metalmanchip_imms, .nimms = (int)(sizeof metalmanchip_imms / sizeof *metalmanchip_imms), \
	.types = metalmanchip_types, .ntypes = (int)(sizeof metalmanchip_types / sizeof *metalmanchip_types), \
	.sound_calls = metalmanchip_sound_calls, .nsound_calls = (int)(sizeof metalmanchip_sound_calls / sizeof *metalmanchip_sound_calls) }
/* ---- KendoManChip: BN4's navi 0x37 (080C89C1) as BN6's 0xb7; its chips 275 (721), 276 (722), 277 (723) ---- */
/* its object, the fourth kind's 0x66 (080E93FC-080E94CC), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (KendoMan's object, ColdMan's code (0x080E945C, 0x080E9484: the same counts at the same steps)) */
/* his spawner (080C89C0) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080C89C0) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x43 (080C85E8-080C8A28), which his spawner (080C89C0) spawns: moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* his battle sprite 2:0xd (080C8646): kendoman's, list 2's 0x55 (seat 21) */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x17 at 080C88A8 (an id added to his side and flags): BN6's 0xbc (moved) */
/* its sound 0x88 (080C88FA): BN4's song copied into the grown song table's slot 0x31c, on BN4's player 9 */
/* its sound 0x8e (080C87F0): BN4's song copied into the grown song table's slot 0x1e1, on BN4's player 9 */
/* its sound 0xb0 (080C868A): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xbe (080C872A): BN4's song copied into the grown song table's slot 0x1dd, on BN4's player 9 */
/* its chip 277 is a dark chip of BN4's (row 723): a battle it is used in costs 20 max HP */

static const XvBlock kendomanchip_blocks[] = {
	{ 0x080C85E8, 0x080C8A28, XC4_CODE + 0x9A00, 0x18404CC1u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x9E40, 0x6FFE1431u },
};
static const XvData kendomanchip_data[] = {
	{ 0x080C85FA, 0x080C85FC, XV_RAW },
	{ 0x080C85FC, 0x080C8600, XV_POOL },
	{ 0x080C8600, 0x080C860C, XV_TABLE },
	{ 0x080C86BA, 0x080C86BC, XV_RAW },
	{ 0x080C86BC, 0x080C86C0, XV_POOL },
	{ 0x080C86C0, 0x080C86D0, XV_TABLE },
	{ 0x080C87B8, 0x080C87C0, XV_POOL },
	{ 0x080C88DA, 0x080C88DC, XV_RAW },
	{ 0x080C88DC, 0x080C88E4, XV_POOL },
	{ 0x080C89BA, 0x080C89BC, XV_RAW },
	{ 0x080C89BC, 0x080C89C0, XV_POOL },
	{ 0x080C8A1C, 0x080C8A20, XV_POOL },
	{ 0x080C8A20, 0x080C8A28, XV_RAW },
};
static const XvPair kendomanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* his sprite unpacked (r0 0xD4, his enemy id 212), as ColdManChip's: BN6 draws the moved Navi's sprite from its seat, so the call is the stub that returns 0 */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080C1DC8, XN_BN4_CODE + 0x1A844 },   /* kendoman's copy of BN4's 080C1DC8 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080C20D0, XN_BN4_CODE + 0x1AB4C },   /* kendoman's copy of BN4's 080C20D0 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD708, XN_BN4_CODE + 0x9BD0 },   /* roll's copy of BN4's 080CD708 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080DCD84, XN_BN4_CODE + 0x10B98 },   /* burnerman's copy of BN4's 080DCD84 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080DCD8E, XN_BN4_CODE + 0x10BA2 },   /* burnerman's copy of BN4's 080DCD8E (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair kendomanchip_words[] = {
};
static const XvImm kendomanchip_imms[] = {
	{ 0x080C861A, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080C8644, THUMB_MOVS, 2, 0, 0xD, 0x55 },   /* his battle sprite: BN4's list 2 0xd, the moved Navi's 0x55 in BN6 (kendoman's) */
	{ 0x080C8686, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080C8758, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080C87E0, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080C8892, THUMB_ADDS, 4, 0, 0x17, 0xBC },   /* its effect: 0x17 in BN4, 0xbc in BN6 (moved; KendoMan's Navi chip's slash's effect (the first kind's 0x43, 0x080C8888-0x080C88A8): r4 ORed with the other side << 8, then the id added) */
	{ 0x080C8990, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080C89C4, THUMB_MOVS, 0, 0, 0x43, 0xA6 },   /* the chip's Navi's type 0x43 (the first kind): moved, the dispatch's 0xa6 */
	{ 0x080C89D4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber kendomanchip_numbers[] = {
	{ 0x080C87BC, 0x04050001, 0x04050001 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, Roll's MegaMan's state 44 at 0x080EF9EC, as 0x04050301): its bytes as 0x04050301's, its third byte 0 */
	{ 0x080C88E0, 0x0405FF04, 0x0405FF04 },   /* a collision region's spawn word (KendoMan's slash at 0x080C2334, r4 of 0x080CD7E2: BN6's 0x080C6BDA), the form of 0x0405FF01 */
	{ 0x080C89BC, 0x0405FF01, 0x0405FF01 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4: its hit's kinds), which BN6's own attacks pass the same (eight of its pools) */
};
static const XvType kendomanchip_types[] = {
	{ 1, 0xA6, XV_TYPE_MOVED, 0x43 },   /* BN4's first-kind 0x43, moved, the dispatch's 0xa6 */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite kendomanchip_sprites[] = {
	{ 3, 0x14, 4, 0x90, XC4_ROOM_ROW(63), 0x2500 },   /* BN4's 3:0x14, the room's row 63 */
};
static const XvId kendomanchip_effects[] = { { 0x17, 0xBC } };
static const XvSoundCall kendomanchip_sound_calls[] = {
	{ 0x080C88FA, 0x31C },   /* its sound 0x88: BN4's song at the grown table's slot 0x31c */
	{ 0x080C87F0, 0x1E1 },   /* its sound 0x8e: BN4's song at the grown table's slot 0x1e1 */
	{ 0x080C868A, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080C872A, 0x1DD },   /* its sound 0xbe: BN4's song at the grown table's slot 0x1dd */
};
static const XcSong kendomanchip_songs[] = { { 0x88, 0x31C }, { 0x8E, 0x1E1 }, { 0xB0, 0x1E2 }, { 0xBE, 0x1DD } };

#define KENDOMANCHIP_CODE { .name = "KendoManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xBC00), \
	.blocks = kendomanchip_blocks, .nblocks = (int)(sizeof kendomanchip_blocks / sizeof *kendomanchip_blocks), \
	.data = kendomanchip_data, .ndata = (int)(sizeof kendomanchip_data / sizeof *kendomanchip_data), \
	.calls = kendomanchip_calls, .ncalls = (int)(sizeof kendomanchip_calls / sizeof *kendomanchip_calls), \
	.words = kendomanchip_words, .nwords = (int)(sizeof kendomanchip_words / sizeof *kendomanchip_words), \
	.imms = kendomanchip_imms, .nimms = (int)(sizeof kendomanchip_imms / sizeof *kendomanchip_imms), \
	.numbers = kendomanchip_numbers, .nnumbers = (int)(sizeof kendomanchip_numbers / sizeof *kendomanchip_numbers), \
	.types = kendomanchip_types, .ntypes = (int)(sizeof kendomanchip_types / sizeof *kendomanchip_types), \
	.sound_calls = kendomanchip_sound_calls, .nsound_calls = (int)(sizeof kendomanchip_sound_calls / sizeof *kendomanchip_sound_calls), \
	.sprites = kendomanchip_sprites, .nsprites = (int)(sizeof kendomanchip_sprites / sizeof *kendomanchip_sprites), \
	.effects = kendomanchip_effects, .neffects = (int)(sizeof kendomanchip_effects / sizeof *kendomanchip_effects) }
/* ---- VideoManChip: BN4's navi 0x34 (080C7845) as BN6's 0xb4; its chips 278 (724), 279 (725), 280 (726) ---- */
/* its object, the fourth kind's 0x5f (080E8BA8-080E8C78), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (VideoMan's object, ColdMan's instruction for instruction (0x080E8BFC-0x080E8C12 its step out and first count, 0x080E8C36-0x080E8C42 its count while his word is 0, 0x080E8C50 its step in): the same waits) */
/* his spawner (080C7844) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080C7844) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x3e (080C76EC-080C7868), which his spawner (080C7844) spawns: moved */
/* his battle sprite 2:0x17 (080C773E): videoman's, list 2's 0x56 (seat 22) */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xb0 (080C777E): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its chip 280 is a dark chip of BN4's (row 726): a battle it is used in costs 20 max HP */

static const XvBlock videomanchip_blocks[] = {
	{ 0x080C76EC, 0x080C7868, XC4_CODE + 0x9E70, 0x8BE2D53Cu },
};
static const XvData videomanchip_data[] = {
	{ 0x080C76FE, 0x080C7700, XV_RAW },
	{ 0x080C7700, 0x080C7704, XV_POOL },
	{ 0x080C7704, 0x080C7710, XV_TABLE },
	{ 0x080C779E, 0x080C77A0, XV_RAW },
	{ 0x080C77A0, 0x080C77A4, XV_POOL },
	{ 0x080C77A4, 0x080C77AC, XV_TABLE },
};
static const XvPair videomanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* his sprite unpacked (r0 0xD8, his enemy id 216, at 0x080C7732), as ColdMan's chip's: BN6 draws the moved Navi's sprite from its seat, filled as the chip is used (XChipUnit.navis), so the call is the stub that returns 0 */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080D92BC, XN_BN4_CODE + 0x1D624 },   /* videoman's copy of BN4's 080D92BC (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair videomanchip_words[] = {
};
static const XvImm videomanchip_imms[] = {
	{ 0x080C771E, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080C773C, THUMB_MOVS, 2, 0, 0x17, 0x56 },   /* his battle sprite: BN4's list 2 0x17, the moved Navi's 0x56 in BN6 (videoman's) */
	{ 0x080C7848, THUMB_MOVS, 0, 0, 0x3E, 0xA7 },   /* the chip's Navi's type 0x3e (the first kind): moved, the dispatch's 0xa7 */
	{ 0x080C7858, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType videomanchip_types[] = {
	{ 1, 0xA7, XV_TYPE_MOVED, 0x3E },   /* BN4's first-kind 0x3e, moved, the dispatch's 0xa7 */
};
static const XvSoundCall videomanchip_sound_calls[] = {
	{ 0x080C777E, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong videomanchip_songs[] = { { 0xB0, 0x1E2 } };

#define VIDEOMANCHIP_CODE { .name = "VideoManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xC000), \
	.blocks = videomanchip_blocks, .nblocks = (int)(sizeof videomanchip_blocks / sizeof *videomanchip_blocks), \
	.data = videomanchip_data, .ndata = (int)(sizeof videomanchip_data / sizeof *videomanchip_data), \
	.calls = videomanchip_calls, .ncalls = (int)(sizeof videomanchip_calls / sizeof *videomanchip_calls), \
	.words = videomanchip_words, .nwords = (int)(sizeof videomanchip_words / sizeof *videomanchip_words), \
	.imms = videomanchip_imms, .nimms = (int)(sizeof videomanchip_imms / sizeof *videomanchip_imms), \
	.types = videomanchip_types, .ntypes = (int)(sizeof videomanchip_types / sizeof *videomanchip_types), \
	.sound_calls = videomanchip_sound_calls, .nsound_calls = (int)(sizeof videomanchip_sound_calls / sizeof *videomanchip_sound_calls) }
/* ---- Breath: BN4's attack 0x33 (080ED413) as BN6's 0xfa; its chips 5 (635), 6 (636), 42 (645), 43 (646) ---- */
/* MegaMan's state 0x33 (080ED412-080ED4C6), the family of its chips' records: moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its effect 0x38 (by 080D3EDC): BN6's 0x8d (moved) */
/* its effect 0x39 (by 080D3EDC): BN6's 0x8c (moved) */
/* its effect 0x3a (by 080D3EDC): BN6's 0x8b (moved) */
/* its effect 0x3b (by 080D3EDC): BN6's 0x8a (moved) */
/* its effect 0x3c (by 080D3EDC): BN6's 0x89 (moved) */
/* its effect 0x3d (by 080D3EDC): BN6's 0x88 (moved) */
/* its effect 0x3e (by 080D3EDC): BN6's 0x87 (moved) */
/* its effect 0x3f (by 080D3EDC): BN6's 0x86 (moved) */
/* its sound 0xa8 (080D3E80): BN4's song copied into the grown song table's slot 0x285, on BN4's player 9 */
/* its sound 0xad (080D3ED2): BN4's song copied into the grown song table's slot 0x201, on BN4's player 26 */
/* its sound 0xe5 (080D3EAA): BN4's song copied into the grown song table's slot 0x28b, on BN4's player 16 */
/* its sound 0xe6 (080D3EBC): BN4's song copied into the grown song table's slot 0x28c, on BN4's player 15 */
/* its sound 0x11f (080D3AB8): BN4's song copied into the grown song table's slot 0x28d, on BN4's player 20 */

static const XvBlock breath_blocks[] = {
	{ 0x080ED412, 0x080ED4C6, XC4_CODE + 0x9FF2, 0xD83638CDu },
	{ 0x080D3A7C, 0x080D3EF0, XC4_CODE + 0xA0B0, 0xB85E8DA5u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0xA530, 0x6FFE1431u },
};
static const XvData breath_data[] = {
	{ 0x080ED424, 0x080ED428, XV_POOL },
	{ 0x080ED428, 0x080ED430, XV_TABLE },
	{ 0x080D3A8E, 0x080D3A90, XV_RAW },
	{ 0x080D3A90, 0x080D3A94, XV_POOL },
	{ 0x080D3A94, 0x080D3AA0, XV_TABLE },
	{ 0x080D3AD0, 0x080D3AD4, XV_POOL },
	{ 0x080D3BDE, 0x080D3BE0, XV_RAW },
	{ 0x080D3BE0, 0x080D3BE4, XV_POOL },
	{ 0x080D3BE4, 0x080D3BF4, XV_RAW },
	{ 0x080D3BF4, 0x080D3BF8, XV_POOL },
	{ 0x080D3BF8, 0x080D3BFC, XV_RAW },
	{ 0x080D3BFC, 0x080D3C00, XV_POOL },
	{ 0x080D3C00, 0x080D3C08, XV_RAW },
	{ 0x080D3C08, 0x080D3C0C, XV_POOL },
	{ 0x080D3C0C, 0x080D3C10, XV_RAW },
	{ 0x080D3C3E, 0x080D3C40, XV_RAW },
	{ 0x080D3C40, 0x080D3C44, XV_POOL },
	{ 0x080D3C44, 0x080D3C48, XV_RAW },
	{ 0x080D3C58, 0x080D3C5C, XV_POOL },
	{ 0x080D3C5C, 0x080D3C6C, XV_TABLE },
	{ 0x080D3DE6, 0x080D3DE8, XV_RAW },
	{ 0x080D3DE8, 0x080D3DEC, XV_POOL },
	{ 0x080D3DEC, 0x080D3DF0, XV_RAW },
	{ 0x080D3DF0, 0x080D3DF4, XV_POOL },
	{ 0x080D3DF4, 0x080D3DF8, XV_RAW },
	{ 0x080D3E60, 0x080D3E64, XV_POOL },
	{ 0x080D3E64, 0x080D3E74, XV_TABLE },
};
static const XvPair breath_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair breath_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm breath_imms[] = {
	{ 0x080D3B56, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D3CDA, THUMB_ADDS, 4, 0, 0x3B, 0x8A },   /* its effect (by 080D3EDC): 0x3b in BN4, 0x8a in BN6 (moved) */
	{ 0x080D3D58, THUMB_ADDS, 4, 0, 0x3D, 0x88 },   /* its effect (by 080D3EDC): 0x3d in BN4, 0x88 in BN6 (moved) */
	{ 0x080ED416, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080ED438, THUMB_MOVS, 0, 0, 0xD, 0xA },   /* MegaMan's animation as he readies a breath: BN4's 0x0D, BN6's 0x0A of its own sprite of him (FlmLine's ready pose, one frame of 2 in each art) */
	{ 0x080ED442, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the battle NaviStats' Navi, 0 MegaMan (his arm's sprite by it): BN4 +0x23 (BN4_NAVI_NAVI), BN6 +0x29 (BN6_NAVI_SIDE_NAVI) */
};
static const XvType breath_types[] = {
	{ 3, 0x36, XV_TYPE_MOVED4, 0x36 },   /* BN4's third-kind 0x36, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite breath_sprites[] = {
	{ 4, 0x18, 4, 0x8F, XC4_ROOM_ROW(64), 0x1100 },   /* BN4's 4:0x18, the room's row 64 */
	{ 4, 0x19, 4, 0x8E, XC4_ROOM_ROW(65), 0x1000 },   /* BN4's 4:0x19, the room's row 65 */
	{ 3, 0x0C, 4, 0x8D, XC4_ROOM_ROW(66), 0xE00 },   /* BN4's 3:0xc, the room's row 66 */
	{ 4, 0x1A, 4, 0x8C, XC4_ROOM_ROW(67), 0xB00 },   /* BN4's 4:0x1a, the room's row 67 */
};
static const XvId breath_effects[] = { { 0x38, 0x8D }, { 0x39, 0x8C }, { 0x3A, 0x8B }, { 0x3B, 0x8A }, { 0x3C, 0x89 }, { 0x3D, 0x88 }, { 0x3E, 0x87 }, { 0x3F, 0x86 } };
static const XvByte breath_bytes[] = {
	{ 0x080D3C44, 0x30, 0x78 },   /* its table's row 0x0: +0x0 0x30 in BN4, 0x78 in BN6 */
	{ 0x080D3C45, 0x32, 0x7A },   /* its table's row 0x1: +0x0 0x32 in BN4, 0x7a in BN6 */
	{ 0x080D3C46, 0x34, 0x7C },   /* its table's row 0x2: +0x0 0x34 in BN4, 0x7c in BN6 */
	{ 0x080D3C47, 0x36, 0x7E },   /* its table's row 0x3: +0x0 0x36 in BN4, 0x7e in BN6 */
	{ 0x080D3DF4, 0x08, 0x0D },   /* its table's row 0x0: +0x0 0x8 in BN4, 0xd in BN6 */
	{ 0x080D3BF8, 0x38, 0x8D },   /* its effect's id by a table of 080D3EDC's callers: 0x38 in BN4, 0x8d in BN6 (moved) */
	{ 0x080D3DEC, 0x39, 0x8C },   /* its effect's id by a table of 080D3EDC's callers: 0x39 in BN4, 0x8c in BN6 (moved) */
	{ 0x080D3BF9, 0x3A, 0x8B },   /* its effect's id by a table of 080D3EDC's callers: 0x3a in BN4, 0x8b in BN6 (moved) */
	{ 0x080D3DED, 0x3C, 0x89 },   /* its effect's id by a table of 080D3EDC's callers: 0x3c in BN4, 0x89 in BN6 (moved) */
	{ 0x080D3BFA, 0x3D, 0x88 },   /* its effect's id by a table of 080D3EDC's callers: 0x3d in BN4, 0x88 in BN6 (moved) */
	{ 0x080D3DEE, 0x3D, 0x88 },   /* its effect's id by a table of 080D3EDC's callers: 0x3d in BN4, 0x88 in BN6 (moved) */
	{ 0x080D3BFB, 0x3E, 0x87 },   /* its effect's id by a table of 080D3EDC's callers: 0x3e in BN4, 0x87 in BN6 (moved) */
	{ 0x080D3DEF, 0x3F, 0x86 },   /* its effect's id by a table of 080D3EDC's callers: 0x3f in BN4, 0x86 in BN6 (moved) */
};
static const XvSoundCall breath_sound_calls[] = {
	{ 0x080D3E80, 0x285 },   /* its sound 0xa8: BN4's song at the grown table's slot 0x285 */
	{ 0x080D3ED2, 0x201 },   /* its sound 0xad: BN4's song at the grown table's slot 0x201 */
	{ 0x080D3EAA, 0x28B },   /* its sound 0xe5: BN4's song at the grown table's slot 0x28b */
	{ 0x080D3EBC, 0x28C },   /* its sound 0xe6: BN4's song at the grown table's slot 0x28c */
	{ 0x080D3AB8, 0x28D },   /* its sound 0x11f: BN4's song at the grown table's slot 0x28d */
};
static const XcSong breath_songs[] = { { 0xA8, 0x285 }, { 0xAD, 0x201 }, { 0xE5, 0x28B }, { 0xE6, 0x28C }, { 0x11F, 0x28D } };

#define BREATH_CODE { .name = "Breath (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xC400), \
	.blocks = breath_blocks, .nblocks = (int)(sizeof breath_blocks / sizeof *breath_blocks), \
	.data = breath_data, .ndata = (int)(sizeof breath_data / sizeof *breath_data), \
	.calls = breath_calls, .ncalls = (int)(sizeof breath_calls / sizeof *breath_calls), \
	.words = breath_words, .nwords = (int)(sizeof breath_words / sizeof *breath_words), \
	.imms = breath_imms, .nimms = (int)(sizeof breath_imms / sizeof *breath_imms), \
	.types = breath_types, .ntypes = (int)(sizeof breath_types / sizeof *breath_types), \
	.sound_calls = breath_sound_calls, .nsound_calls = (int)(sizeof breath_sound_calls / sizeof *breath_sound_calls), \
	.sprites = breath_sprites, .nsprites = (int)(sizeof breath_sprites / sizeof *breath_sprites), \
	.effects = breath_effects, .neffects = (int)(sizeof breath_effects / sizeof *breath_effects), \
	.bytes = breath_bytes, .nbytes = (int)(sizeof breath_bytes / sizeof *breath_bytes) }
/* ---- BinderBall: BN4's attack 0x9 (080EB3FF) as BN6's 0xf7; its chips 38 (580), 39 (581), 40 (582), 44 (532) ---- */
/* MegaMan's state 0x9 (080EB3FE-080EB51E), the family of its chips' records: moved */
/* its subfamily 0x3's entry (080D2748) lies in the third-kind 0x2d's code (080D2568-080D2788): moved */
/* its subfamily 0x4's entry (080D3A58) lies in the third-kind 0x35's code (080D384C-080D3A7C): moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sprite 1:0xa (080D2594): BN6's 1:0x7c, copied */
/* its sprite 3:0x2: list 3 0x77, as Spreads copied it */
/* its sprite 3:0x2 (080D3878): BN6's 3:0x77, copied */
/* its effect 0x12's sprite 5:0x5 is listed by Ligtnin (5:0xe5): installed with it */
/* its effect 0x12: BN6's 0x85, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x12's sprite 5:0x5, which Ligtnin lists: listed by it too, the same number (5:0xe5), as its effect's row needs its sprite among its own */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0x90 (080EB454): BN4's song copied into the grown song table's slot 0x206, on BN4's player 8 */
/* its sound 0xc3 (080D26EE): BN4's song copied into the grown song table's slot 0x28e, on BN4's player 8 */

static const XvBlock binderball_blocks[] = {
	{ 0x080EB3FE, 0x080EB51E, XC4_CODE + 0xA562, 0x5D011E1Au },
	{ 0x080D2568, 0x080D2788, XC4_CODE + 0xA690, 0xCF9FFE02u },
	{ 0x080D384C, 0x080D3A7C, XC4_CODE + 0xA8B0, 0x8F8E937Bu },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0xAAE0, 0x6FFE1431u },
};
static const XvData binderball_data[] = {
	{ 0x080EB410, 0x080EB414, XV_POOL },
	{ 0x080EB414, 0x080EB41C, XV_TABLE },
	{ 0x080EB4BA, 0x080EB4BC, XV_RAW },
	{ 0x080EB4BC, 0x080EB4C4, XV_POOL },
	{ 0x080EB4C4, 0x080EB4EC, XV_TABLE },
	{ 0x080EB4EC, 0x080EB500, XV_RAW },
	{ 0x080D257A, 0x080D257C, XV_RAW },
	{ 0x080D257C, 0x080D2580, XV_POOL },
	{ 0x080D2580, 0x080D258C, XV_TABLE },
	{ 0x080D25E0, 0x080D25E4, XV_POOL },
	{ 0x080D25E4, 0x080D25EC, XV_TABLE },
	{ 0x080D2718, 0x080D271C, XV_POOL },
	{ 0x080D273A, 0x080D273C, XV_RAW },
	{ 0x080D273C, 0x080D2740, XV_POOL },
	{ 0x080D2740, 0x080D2748, XV_RAW },
	{ 0x080D2762, 0x080D2764, XV_RAW },
	{ 0x080D2764, 0x080D2768, XV_POOL },
	{ 0x080D2768, 0x080D2788, XV_RAW },
	{ 0x080D385E, 0x080D3860, XV_RAW },
	{ 0x080D3860, 0x080D3864, XV_POOL },
	{ 0x080D3864, 0x080D3870, XV_TABLE },
	{ 0x080D391C, 0x080D3928, XV_RAW },
	{ 0x080D3932, 0x080D3934, XV_RAW },
	{ 0x080D3934, 0x080D3938, XV_POOL },
	{ 0x080D3938, 0x080D3940, XV_TABLE },
	{ 0x080D3A1E, 0x080D3A20, XV_RAW },
	{ 0x080D3A20, 0x080D3A24, XV_POOL },
	{ 0x080D3A24, 0x080D3A28, XV_RAW },
	{ 0x080D3A78, 0x080D3A7C, XV_POOL },
};
static const XvPair binderball_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001956, 0x08001330 },   /* search, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009C4C, 0x0800CA8C },   /* project:project:chips, DIFF (audited) */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801457E, 0x0801BD3C },   /* search, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair binderball_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080CE2B9, 0x0810A953 },   /* its subfamily 0x2's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D5B63, 0x0810A953 },   /* its subfamily 0x5's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080D645F, 0x0810A953 },   /* its subfamily 0x6's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DC30D, 0x0810A953 },   /* its subfamily 0x7's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DCA7D, 0x0810A953 },   /* its subfamily 0x8's entry, which no chip of the unit names: BN6's null routine */
	{ 0x080DEEF3, 0x0810A953 },   /* its subfamily 0x9's entry, which no chip of the unit names: BN6's null routine */
};
static const XvImm binderball_imms[] = {
	{ 0x080D2590, THUMB_MOVS, 2, 0, 0xA, 0x7C },   /* its object's sprite: list 1 0xa in BN4, 0x7c in BN6 (copied) */
	{ 0x080D26AA, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D26C2, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D270C, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D2758, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D3874, THUMB_MOVS, 2, 0, 0x2, 0x77 },   /* its object's sprite: list 3 0x2 in BN4, 0x77 in BN6 (copied) */
	{ 0x080D38F2, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D390E, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D398C, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D39AE, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D39BA, THUMB_MOVS, 2, 0, 0x0, 0xC6 },   /* its effect over a pattern of panels: 0x0 in BN4, 0xc6 in BN6 (as its own spawn of it) */
	{ 0x080D39CA, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080D39E0, THUMB_MOVS, 4, 0, 0x12, 0x85 },   /* its effect: 0x12 in BN4, 0x85 in BN6 (moved) */
	{ 0x080D39E6, THUMB_MOVS, 0, 0, 0x95, 0x97 },   /* the break's sound at 0x08009C4C and 0x080D39E8, both 0x95. BN6's 0x0800CA8C uses 0x97 */
	{ 0x080D3A52, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EB402, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
};
static const XvNumber binderball_numbers[] = {
	{ 0x080D2718, 0x04050601, 0x04050601 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4), as 0x0405FF01: BN6's own attacks pass the same (five of its pools; GutsMan's states, MegaMan's 0x080F052C and 0x080F0606) */
};
static const XvType binderball_types[] = {
	{ 3, 0x2D, XV_TYPE_MOVED4, 0x2D },   /* BN4's third-kind 0x2d, moved, the chips' page */
	{ 3, 0x35, XV_TYPE_MOVED4, 0x35 },   /* BN4's third-kind 0x35, moved, the chips' page */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite binderball_sprites[] = {
	{ 1, 0x0A, 1, 0x7C, XC4_ROOM_ROW(68), 0x1100 },   /* BN4's 1:0xa, the room's row 68 */
	{ 5, 0x05, 5, 0xE5, XC4_ROOM_ROW(69), 0x5500 },   /* BN4's 5:0x5, the room's row 69 */
};
static const XvId binderball_effects[] = { { 0x12, 0x85 } };
static const XvSoundCall binderball_sound_calls[] = {
	{ 0x080EB454, 0x206 },   /* its sound 0x90: BN4's song at the grown table's slot 0x206 */
	{ 0x080D26EE, 0x28E },   /* its sound 0xc3: BN4's song at the grown table's slot 0x28e */
};
static const XcSong binderball_songs[] = { { 0x70, 0x3A }, { 0x90, 0x206 }, { 0xC3, 0x28E } };

#define BINDERBALL_CODE { .name = "BinderBall (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xC800), \
	.blocks = binderball_blocks, .nblocks = (int)(sizeof binderball_blocks / sizeof *binderball_blocks), \
	.data = binderball_data, .ndata = (int)(sizeof binderball_data / sizeof *binderball_data), \
	.calls = binderball_calls, .ncalls = (int)(sizeof binderball_calls / sizeof *binderball_calls), \
	.words = binderball_words, .nwords = (int)(sizeof binderball_words / sizeof *binderball_words), \
	.imms = binderball_imms, .nimms = (int)(sizeof binderball_imms / sizeof *binderball_imms), \
	.numbers = binderball_numbers, .nnumbers = (int)(sizeof binderball_numbers / sizeof *binderball_numbers), \
	.types = binderball_types, .ntypes = (int)(sizeof binderball_types / sizeof *binderball_types), \
	.sound_calls = binderball_sound_calls, .nsound_calls = (int)(sizeof binderball_sound_calls / sizeof *binderball_sound_calls), \
	.sprites = binderball_sprites, .nsprites = (int)(sizeof binderball_sprites / sizeof *binderball_sprites), \
	.effects = binderball_effects, .neffects = (int)(sizeof binderball_effects / sizeof *binderball_effects) }
/* ---- CircGun: BN4's support 0x33 (080E8B85) as BN6's 0xb3; its chips 66 (653), 67 (654), 68 (655) ---- */
/* its fourth-kind 0x5e (080E8AFC-080E8BA8), which its routine (080E8B84) spawns: moved */
/* its sprite 4:0x22 (080DE640): BN6's 4:0x8b, copied */
/* its sprite 4:0x22 (080DE8B4): BN6's 4:0x8b, copied */
/* its effect 0x27's sprite 5:0x4 is listed by Spreads (5:0xe8): installed with it */
/* its effect 0x27: BN6's 0x84, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x27's sprite 5:0x4, which Spreads lists: listed by it too, the same number (5:0xe8), as its effect's row needs its sprite among its own */
/* its sound 0xbb (080DE952): BN4's song copied into the grown song table's slot 0x283, on BN4's player 14 */
/* its sound 0x128 (080DE6EA): BN4's song copied into the grown song table's slot 0x20d, on BN4's player 8 */
/* its sound 0x12f (080DE8E8): BN4's song copied into the grown song table's slot 0x20e, on BN4's player 8 */

static const XvBlock circgun_blocks[] = {
	{ 0x080E8AFC, 0x080E8BA8, XC4_CODE + 0xAB10, 0x3E65B9E5u },
	{ 0x080DE614, 0x080DE888, XC4_CODE + 0xABC0, 0x9C803715u },
	{ 0x080DE888, 0x080DE994, XC4_CODE + 0xAE40, 0x7BEC8459u },
	{ 0x08014446, 0x0801447A, XC4_CODE + 0xAF52, 0x6AADAE25u },
};
static const XvData circgun_data[] = {
	{ 0x080E8B0A, 0x080E8B0C, XV_RAW },
	{ 0x080E8B0C, 0x080E8B10, XV_POOL },
	{ 0x080E8B10, 0x080E8B1C, XV_TABLE },
	{ 0x080E8B2A, 0x080E8B2C, XV_RAW },
	{ 0x080E8B2C, 0x080E8B30, XV_POOL },
	{ 0x080E8B30, 0x080E8B40, XV_TABLE },
	{ 0x080E8B7C, 0x080E8B80, XV_POOL },
	{ 0x080E8B80, 0x080E8B84, XV_RAW },
	{ 0x080E8BA6, 0x080E8BA8, XV_RAW },
	{ 0x080DE626, 0x080DE628, XV_RAW },
	{ 0x080DE628, 0x080DE62C, XV_POOL },
	{ 0x080DE62C, 0x080DE638, XV_TABLE },
	{ 0x080DE6A0, 0x080DE6A4, XV_POOL },
	{ 0x080DE6A4, 0x080DE6AC, XV_TABLE },
	{ 0x080DE72C, 0x080DE730, XV_POOL },
	{ 0x080DE730, 0x080DE738, XV_TABLE },
	{ 0x080DE816, 0x080DE818, XV_RAW },
	{ 0x080DE818, 0x080DE81C, XV_POOL },
	{ 0x080DE81C, 0x080DE82C, XV_RAW },
	{ 0x080DE882, 0x080DE884, XV_RAW },
	{ 0x080DE884, 0x080DE888, XV_POOL },
	{ 0x080DE89A, 0x080DE89C, XV_RAW },
	{ 0x080DE89C, 0x080DE8A0, XV_POOL },
	{ 0x080DE8A0, 0x080DE8AC, XV_TABLE },
	{ 0x080DE904, 0x080DE908, XV_POOL },
	{ 0x080DE908, 0x080DE910, XV_TABLE },
	{ 0x080DE962, 0x080DE964, XV_RAW },
	{ 0x080DE964, 0x080DE968, XV_POOL },
};
static const XvPair circgun_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BFF4, 0x08010022 },   /* project:project:chips, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair circgun_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm circgun_imms[] = {
	{ 0x080DE63C, THUMB_MOVS, 2, 0, 0x22, 0x8B },   /* its object's sprite: list 4 0x22 in BN4, 0x8b in BN6 (copied) */
	{ 0x080DE700, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE86A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE8B0, THUMB_MOVS, 2, 0, 0x22, 0x8B },   /* its object's sprite: list 4 0x22 in BN4, 0x8b in BN6 (copied) */
	{ 0x080DE936, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE94A, THUMB_MOVS, 4, 0, 0x27, 0x84 },   /* its effect: 0x27 in BN4, 0x84 in BN6 (moved) */
	{ 0x080DE97C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E8B54, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E8B88, THUMB_MOVS, 0, 0, 0x5E, 0xA2 },   /* its object's type 0x5e: moved, the dispatch's 0xa2 */
	{ 0x080E8B98, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber circgun_numbers[] = {
	{ 0x080DE964, 0x0A050001, 0x0A050001 },   /* SrchSoul's charged shot's hit word for its first four shots (BN4 0x080EDBEA, r4 of the hit area's spawn 0x080CD7E2; 0x19050001 the last's, 0x080EDBF2): its bits, its reach and its frames, bytes of a number as PropBom's */
};
static const XvType circgun_types[] = {
	{ 3, 0x89, XV_TYPE_MOVED4, 0x89 },   /* BN4's third-kind 0x89, moved, the chips' page */
	{ 3, 0x8A, XV_TYPE_MOVED4, 0x8A },   /* BN4's third-kind 0x8a, moved, the chips' page */
	{ 4, 0xA2, XV_TYPE_MOVED, 0x5E },   /* BN4's fourth-kind 0x5e, moved, the dispatch's 0xa2 */
};
static const XvSprite circgun_sprites[] = {
	{ 4, 0x22, 4, 0x8B, XC4_ROOM_ROW(70), 0x600 },   /* BN4's 4:0x22, the room's row 70 */
	{ 5, 0x04, 5, 0xE8, XC4_ROOM_ROW(71), 0xE00 },   /* BN4's 5:0x4, the room's row 71 */
};
static const XvId circgun_effects[] = { { 0x27, 0x84 } };
static const XvSoundCall circgun_sound_calls[] = {
	{ 0x080DE952, 0x283 },   /* its sound 0xbb: BN4's song at the grown table's slot 0x283 */
	{ 0x080DE6EA, 0x20D },   /* its sound 0x128: BN4's song at the grown table's slot 0x20d */
	{ 0x080DE8E8, 0x20E },   /* its sound 0x12f: BN4's song at the grown table's slot 0x20e */
};
static const XcSong circgun_songs[] = { { 0xBB, 0x283 }, { 0x128, 0x20D }, { 0x12F, 0x20E } };

#define CIRCGUN_CODE { .name = "CircGun (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xCC00), \
	.blocks = circgun_blocks, .nblocks = (int)(sizeof circgun_blocks / sizeof *circgun_blocks), \
	.data = circgun_data, .ndata = (int)(sizeof circgun_data / sizeof *circgun_data), \
	.calls = circgun_calls, .ncalls = (int)(sizeof circgun_calls / sizeof *circgun_calls), \
	.words = circgun_words, .nwords = (int)(sizeof circgun_words / sizeof *circgun_words), \
	.imms = circgun_imms, .nimms = (int)(sizeof circgun_imms / sizeof *circgun_imms), \
	.numbers = circgun_numbers, .nnumbers = (int)(sizeof circgun_numbers / sizeof *circgun_numbers), \
	.types = circgun_types, .ntypes = (int)(sizeof circgun_types / sizeof *circgun_types), \
	.sound_calls = circgun_sound_calls, .nsound_calls = (int)(sizeof circgun_sound_calls / sizeof *circgun_sound_calls), \
	.sprites = circgun_sprites, .nsprites = (int)(sizeof circgun_sprites / sizeof *circgun_sprites), \
	.effects = circgun_effects, .neffects = (int)(sizeof circgun_effects / sizeof *circgun_effects) }
/* ---- HawkCut: BN4's navi 0x39 (080C8C9F) as BN6's 0xb9; its chips 169 (680), 170 (681), 171 (682) ---- */
/* its object, the fourth kind's 0x68 (080E95E0-080E970C), not moved: BN6's Navi object in its place */
/* the chip's Navi, the first kind's 0x44 (080C8A28-080C8CC4), which his spawner (080C8C9E) spawns: moved */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* his battle sprite 2:0x7 (080C8A54): ProtoMan's (HawkCut's Navi), no moved Navi's: his sprite alone at list 2's 0x46 (seat 6) */
/* its effect 0x17: 0xbc, as KendoManChip moved it */
/* its effect 0x17's sprite 3:0x14 is listed by KendoManChip (4:0x90): installed with it */
/* its effect 0x17: BN6's 0xbc, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x18's sprite 3:0x14 is listed by KendoManChip (4:0x90): installed with it */
/* its effect 0x18: BN6's 0x83, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x18's sprite 3:0x14, which KendoManChip lists: listed by it too, the same number (4:0x90), as its effect's row needs its sprite among its own */
/* its sound 0x8e (080C8B7A, 080C8BF4): BN4's song copied into the grown song table's slot 0x1e1, on BN4's player 9 */
/* its sound 0xb0 (080C8ACE): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */

static const XvBlock hawkcut_blocks[] = {
	{ 0x080C8A28, 0x080C8CC4, XC4_CODE + 0xAF90, 0x120FFD5Du },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0xB230, 0x6FFE1431u },
};
static const XvData hawkcut_data[] = {
	{ 0x080C8A3A, 0x080C8A3C, XV_RAW },
	{ 0x080C8A3C, 0x080C8A40, XV_POOL },
	{ 0x080C8A40, 0x080C8A4C, XV_TABLE },
	{ 0x080C8A9E, 0x080C8AA0, XV_RAW },
	{ 0x080C8AA0, 0x080C8AA4, XV_POOL },
	{ 0x080C8AA4, 0x080C8AB4, XV_TABLE },
	{ 0x080C8B26, 0x080C8B28, XV_RAW },
	{ 0x080C8B28, 0x080C8B2C, XV_POOL },
	{ 0x080C8B2C, 0x080C8B3C, XV_TABLE },
	{ 0x080C8BCE, 0x080C8BD0, XV_RAW },
	{ 0x080C8BD0, 0x080C8BD8, XV_POOL },
	{ 0x080C8C48, 0x080C8C4C, XV_POOL },
};
static const XvPair hawkcut_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair hawkcut_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm hawkcut_imms[] = {
	{ 0x080C8A50, THUMB_MOVS, 2, 0, 0x7, 0x46 },   /* his battle sprite: BN4's list 2 0x7, his seat's 0x46 in BN6 (the sprite alone) */
	{ 0x080C8B92, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080C8BAC, THUMB_ADDS, 4, 0, 0x17, 0xBC },   /* its effect: 0x17 in BN4, 0xbc in BN6 (moved) */
	{ 0x080C8C0C, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080C8C26, THUMB_ADDS, 4, 0, 0x18, 0x83 },   /* its effect: 0x18 in BN4, 0x83 in BN6 (moved) */
	{ 0x080C8CA2, THUMB_MOVS, 0, 0, 0x44, 0xA8 },   /* the chip's Navi's type 0x44 (the first kind): moved, the dispatch's 0xa8 */
	{ 0x080C8CB2, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber hawkcut_numbers[] = {
	{ 0x080C8BD4, 0x0705FF04, 0x0705FF04 },   /* a collision region's spawn word (VideoMan's third kind 0x88's: its ldr r4 at 0x080DE474, then bl 0x080CD7E2, object_spawnCollisionRegion, BN6's twin 0x080C6BDA), the form of 0x0405FF08; BN6's own attacks pass the same (0x080C3118 and five more pools) */
	{ 0x080C8C48, 0x0705FF02, 0x0705FF02 },   /* a collision region's spawn word (HawkCut's Navi's second slash: its ldr r4 at 0x080C8C10, then bl 0x080CD81E), which BN6's own attacks pass the same (four of its pools: 0x080ECD60) */
};
static const XvType hawkcut_types[] = {
	{ 1, 0xA8, XV_TYPE_MOVED, 0x44 },   /* BN4's first-kind 0x44, moved, the dispatch's 0xa8 */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite hawkcut_sprites[] = {
	{ 3, 0x14, 4, 0x90, XC4_ROOM_ROW(72), 0x2500 },   /* BN4's 3:0x14, the room's row 72 */
};
static const XvId hawkcut_effects[] = { { 0x18, 0x83 } };
static const XvSoundCall hawkcut_sound_calls[] = {
	{ 0x080C8B7A, 0x1E1 },   /* its sound 0x8e: BN4's song at the grown table's slot 0x1e1 */
	{ 0x080C8BF4, 0x1E1 },   /* its sound 0x8e: BN4's song at the grown table's slot 0x1e1 */
	{ 0x080C8ACE, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong hawkcut_songs[] = { { 0x8E, 0x1E1 }, { 0xB0, 0x1E2 } };

#define HAWKCUT_CODE { .name = "HawkCut (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xD000), \
	.blocks = hawkcut_blocks, .nblocks = (int)(sizeof hawkcut_blocks / sizeof *hawkcut_blocks), \
	.data = hawkcut_data, .ndata = (int)(sizeof hawkcut_data / sizeof *hawkcut_data), \
	.calls = hawkcut_calls, .ncalls = (int)(sizeof hawkcut_calls / sizeof *hawkcut_calls), \
	.words = hawkcut_words, .nwords = (int)(sizeof hawkcut_words / sizeof *hawkcut_words), \
	.imms = hawkcut_imms, .nimms = (int)(sizeof hawkcut_imms / sizeof *hawkcut_imms), \
	.numbers = hawkcut_numbers, .nnumbers = (int)(sizeof hawkcut_numbers / sizeof *hawkcut_numbers), \
	.types = hawkcut_types, .ntypes = (int)(sizeof hawkcut_types / sizeof *hawkcut_types), \
	.sound_calls = hawkcut_sound_calls, .nsound_calls = (int)(sizeof hawkcut_sound_calls / sizeof *hawkcut_sound_calls), \
	.sprites = hawkcut_sprites, .nsprites = (int)(sizeof hawkcut_sprites / sizeof *hawkcut_sprites), \
	.effects = hawkcut_effects, .neffects = (int)(sizeof hawkcut_effects / sizeof *hawkcut_effects) }
/* ---- NumbrBl: BN4's navi 0x3a (080C8E99) as BN6's 0xba; its chips 172 (683), 173 (684), 174 (685) ---- */
/* its object, the fourth kind's 0x69 (080E970C-080E9838), not moved: BN6's Navi object in its place */
/* the chip's Navi, the first kind's 0x45 (080C8CC4-080C8EC0), which his spawner (080C8E98) spawns: moved */
/* his battle sprite 2:0x8 (080C8CF0): NumberMan's (NumbrBl's Navi), no moved Navi's: his sprite alone at list 2's 0x47 (seat 7) */
/* its sprite 4:0x5 (080DF510): BN6's 4:0x8a, copied */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x0: BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xaa (080DF5CA): BN4's song copied into the grown song table's slot 0x310, on BN4's player 29 */
/* its sound 0xb0 (080C8D6A): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xc8 (080DF59E): BN4's song copied into the grown song table's slot 0x205, on BN4's player 11 */

static const XvBlock numbrbl_blocks[] = {
	{ 0x080C8CC4, 0x080C8EC0, XC4_CODE + 0xB260, 0x394374C2u },
	{ 0x080DF4E4, 0x080DF68C, XC4_CODE + 0xB460, 0x6CB2F0C2u },
};
static const XvData numbrbl_data[] = {
	{ 0x080C8CD6, 0x080C8CD8, XV_RAW },
	{ 0x080C8CD8, 0x080C8CDC, XV_POOL },
	{ 0x080C8CDC, 0x080C8CE8, XV_TABLE },
	{ 0x080C8D3A, 0x080C8D3C, XV_RAW },
	{ 0x080C8D3C, 0x080C8D40, XV_POOL },
	{ 0x080C8D40, 0x080C8D50, XV_TABLE },
	{ 0x080C8DC2, 0x080C8DC4, XV_RAW },
	{ 0x080C8DC4, 0x080C8DC8, XV_POOL },
	{ 0x080C8DC8, 0x080C8DD4, XV_TABLE },
	{ 0x080C8EBE, 0x080C8EC0, XV_RAW },
	{ 0x080DF4F6, 0x080DF4F8, XV_RAW },
	{ 0x080DF4F8, 0x080DF4FC, XV_POOL },
	{ 0x080DF4FC, 0x080DF508, XV_TABLE },
	{ 0x080DF5AC, 0x080DF5B0, XV_POOL },
	{ 0x080DF5B0, 0x080DF5BC, XV_TABLE },
	{ 0x080DF670, 0x080DF674, XV_POOL },
	{ 0x080DF674, 0x080DF68C, XV_RAW },
};
static const XvPair numbrbl_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x08002FF8, 0x08002FA6 },   /* search, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CCF54, XN_BN4_CODE + 0x3128 },   /* windman's copy of BN4's 080CCF54 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair numbrbl_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm numbrbl_imms[] = {
	{ 0x080C8CEC, THUMB_MOVS, 2, 0, 0x8, 0x47 },   /* his battle sprite: BN4's list 2 0x8, his seat's 0x47 in BN6 (the sprite alone) */
	{ 0x080C8E16, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080C8E9C, THUMB_MOVS, 0, 0, 0x45, 0xA9 },   /* the chip's Navi's type 0x45 (the first kind): moved, the dispatch's 0xa9 */
	{ 0x080C8EAC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF50C, THUMB_MOVS, 2, 0, 0x5, 0x8A },   /* its object's sprite: list 4 0x5 in BN4, 0x8a in BN6 (copied) */
	{ 0x080DF57A, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DF596, THUMB_MOVS, 4, 0, 0x0, 0xC6 },   /* its effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
	{ 0x080DF65E, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType numbrbl_types[] = {
	{ 3, 0x91, XV_TYPE_MOVED4, 0x91 },   /* BN4's third-kind 0x91, moved, the chips' page */
	{ 1, 0xA9, XV_TYPE_MOVED, 0x45 },   /* BN4's first-kind 0x45, moved, the dispatch's 0xa9 */
};
static const XvSprite numbrbl_sprites[] = {
	{ 4, 0x05, 4, 0x8A, XC4_ROOM_ROW(73), 0x1000 },   /* BN4's 4:0x5, the room's row 73 */
};
static const XvSoundCall numbrbl_sound_calls[] = {
	{ 0x080DF5CA, 0x310 },   /* its sound 0xaa: BN4's song at the grown table's slot 0x310 */
	{ 0x080C8D6A, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080DF59E, 0x205 },   /* its sound 0xc8: BN4's song at the grown table's slot 0x205 */
};
static const XcSong numbrbl_songs[] = { { 0xAA, 0x310 }, { 0xB0, 0x1E2 }, { 0xC8, 0x205 } };

#define NUMBRBL_CODE { .name = "NumbrBl (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xD400), \
	.blocks = numbrbl_blocks, .nblocks = (int)(sizeof numbrbl_blocks / sizeof *numbrbl_blocks), \
	.data = numbrbl_data, .ndata = (int)(sizeof numbrbl_data / sizeof *numbrbl_data), \
	.calls = numbrbl_calls, .ncalls = (int)(sizeof numbrbl_calls / sizeof *numbrbl_calls), \
	.words = numbrbl_words, .nwords = (int)(sizeof numbrbl_words / sizeof *numbrbl_words), \
	.imms = numbrbl_imms, .nimms = (int)(sizeof numbrbl_imms / sizeof *numbrbl_imms), \
	.types = numbrbl_types, .ntypes = (int)(sizeof numbrbl_types / sizeof *numbrbl_types), \
	.sound_calls = numbrbl_sound_calls, .nsound_calls = (int)(sizeof numbrbl_sound_calls / sizeof *numbrbl_sound_calls), \
	.sprites = numbrbl_sprites, .nsprites = (int)(sizeof numbrbl_sprites / sizeof *numbrbl_sprites) }
/* ---- ThunderManChip: BN4's navi 0x23 (080C5B65) as BN6's 0xa3; its chips 236 (538), 237 (539), 238 (540) ---- */
/* its object serves 6 Navis by a table of their spawners: its chips' third parameter 0x4, 080C5B64 */
/* its object, the fourth kind's 0x42 (080E6A18-080E6B44), not moved: BN6's Navi object in its place */
/* its object waits ('0x1e', '0x1e') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit steps MegaMan in at once (MetalMan's object waits 0x1E out of its state 0 as BN6's, calls the Navi the frame after, and on the frame his word is clear goes to its state 8, which steps MegaMan in and waits 0x1E before it ends (0x080E6AF8): BN6's state 0xC's work, with no wait of BN6's state 8 before it) */
/* his spawner (080C5B64) takes his panel as a halfword in r1 and his side in r3, which BN6's Navi object hands apart and not: the unit's entry a wrapper that joins the one and loads the other (R3_SIDE_XY) */
/* the chip's Navi, the first kind's 0x37 (080C5920-080C5B84), which his spawner (080C5B64) spawns: moved */
/* his battle sprite 2:0x6 (080C5948): thunderman's, list 2's 0x45 (seat 5) */
/* its sound 0xb0 (080C59E6): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its chip 238 is a dark chip of BN4's (row 540): a battle it is used in costs 20 max HP */

static const XvBlock thundermanchip_blocks[] = {
	{ 0x080C5920, 0x080C5B84, XC4_CODE + 0xB610, 0x70B0F58Cu },
};
static const XvData thundermanchip_data[] = {
	{ 0x080C592E, 0x080C5930, XV_RAW },
	{ 0x080C5930, 0x080C593C, XV_TABLE },
	{ 0x080C593C, 0x080C5940, XV_POOL },
	{ 0x080C598E, 0x080C5990, XV_RAW },
	{ 0x080C5990, 0x080C5994, XV_POOL },
	{ 0x080C59AA, 0x080C59AC, XV_RAW },
	{ 0x080C59AC, 0x080C59B8, XV_TABLE },
	{ 0x080C59B8, 0x080C59BC, XV_POOL },
	{ 0x080C59CA, 0x080C59CC, XV_RAW },
	{ 0x080C59CC, 0x080C59D0, XV_POOL },
	{ 0x080C59D0, 0x080C59D8, XV_TABLE },
	{ 0x080C5A70, 0x080C5A74, XV_POOL },
	{ 0x080C5A74, 0x080C5A80, XV_TABLE },
	{ 0x080C5B82, 0x080C5B84, XV_RAW },
};
static const XvPair thundermanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080DB6CE, XN_BN4_CODE + 0x22AE },   /* thunderman's copy of BN4's 080DB6CE (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
};
static const XvPair thundermanchip_words[] = {
};
static const XvImm thundermanchip_imms[] = {
	{ 0x080C5946, THUMB_MOVS, 2, 0, 0x6, 0x45 },   /* his battle sprite: BN4's list 2 0x6, the moved Navi's 0x45 in BN6 (thunderman's) */
	{ 0x080C5B68, THUMB_MOVS, 0, 0, 0x37, 0xAA },   /* the chip's Navi's type 0x37 (the first kind): moved, the dispatch's 0xaa */
};
static const XvType thundermanchip_types[] = {
	{ 1, 0xAA, XV_TYPE_MOVED, 0x37 },   /* BN4's first-kind 0x37, moved, the dispatch's 0xaa */
};
static const XvSoundCall thundermanchip_sound_calls[] = {
	{ 0x080C59E6, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong thundermanchip_songs[] = { { 0xB0, 0x1E2 } };

#define THUNDERMANCHIP_CODE { .name = "ThunderManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xD800), \
	.blocks = thundermanchip_blocks, .nblocks = (int)(sizeof thundermanchip_blocks / sizeof *thundermanchip_blocks), \
	.data = thundermanchip_data, .ndata = (int)(sizeof thundermanchip_data / sizeof *thundermanchip_data), \
	.calls = thundermanchip_calls, .ncalls = (int)(sizeof thundermanchip_calls / sizeof *thundermanchip_calls), \
	.words = thundermanchip_words, .nwords = (int)(sizeof thundermanchip_words / sizeof *thundermanchip_words), \
	.imms = thundermanchip_imms, .nimms = (int)(sizeof thundermanchip_imms / sizeof *thundermanchip_imms), \
	.types = thundermanchip_types, .ntypes = (int)(sizeof thundermanchip_types / sizeof *thundermanchip_types), \
	.sound_calls = thundermanchip_sound_calls, .nsound_calls = (int)(sizeof thundermanchip_sound_calls / sizeof *thundermanchip_sound_calls) }
/* ---- MetlGer: BN4's support 0x22 (080E72ED) as BN6's 0xa2; its chips 175 (686), 176 (687), 177 (688) ---- */
/* its fourth-kind 0x49 (080E7244-080E7310), which its routine (080E72EC) spawns: moved */
/* its third-kind 0x76 is an actor (080DBE84: the actors' runner with its table 080DBEDC, 7 states): its table in BN6's layout, 9 states, its own from 8 */
/* its sprite 4:0x33 (080DBDBC): BN6's 4:0x89, copied */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x0: BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x6f (080DBF34): BN4's song copied into the grown song table's slot 0x245, on BN4's player 9 */
/* its sound 0xa0 (080E72BA): BN4's song copied into the grown song table's slot 0x209, on BN4's player 29 */
/* its sound 0x149 (080DBF6A): BN4's song copied into the grown song table's slot 0x247, on BN4's player 18 */

static const XvBlock metlger_blocks[] = {
	{ 0x080E7244, 0x080E7310, XC4_CODE + 0xB880, 0x93F0C865u },
	{ 0x080DBD94, 0x080DC048, XC4_CODE + 0xB950, 0x551D2464u },
};
static const XvData metlger_data[] = {
	{ 0x080E7252, 0x080E7254, XV_RAW },
	{ 0x080E7254, 0x080E7258, XV_POOL },
	{ 0x080E7258, 0x080E7264, XV_TABLE },
	{ 0x080E7272, 0x080E7274, XV_RAW },
	{ 0x080E7274, 0x080E7278, XV_POOL },
	{ 0x080E7278, 0x080E7288, XV_TABLE },
	{ 0x080E72D8, 0x080E72DC, XV_POOL },
	{ 0x080E72DC, 0x080E72EC, XV_RAW },
	{ 0x080E730E, 0x080E7310, XV_RAW },
	{ 0x080DBDA2, 0x080DBDA4, XV_RAW },
	{ 0x080DBDA4, 0x080DBDA8, XV_POOL },
	{ 0x080DBDA8, 0x080DBDB4, XV_TABLE },
	{ 0x080DBED8, 0x080DBEDC, XV_POOL },
	{ 0x080DBEDC, 0x080DBEF8, XV_TABLE },
	{ 0x080DBFF0, 0x080DBFF4, XV_POOL },
	{ 0x080DC042, 0x080DC044, XV_RAW },
	{ 0x080DC044, 0x080DC048, XV_POOL },
};
static const XvPair metlger_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* search, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800A1AE, 0x0800D086 },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800B230, 0x0800F614 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B272, 0x0800F656 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B28E, 0x0800F672 },   /* project:metalman, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x080139A0, 0x0801AD6A },   /* project:project:metalman, DIFF (audited) */
	{ 0x0801427A, XN_BN4_OBSTACLE_RUN },   /* MetalMan's gear uses the same obstacles' runner as his Navi, ending on an alliance hit with its HP kept (src/emu/xnavi_init.c) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801466A, 0x0801BE28 },   /* project:project:chips, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair metlger_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x0801013B, 0x080165B9 },   /* project:research, DIFF */
	{ 0x08010277, 0x080166AF },   /* project:project:chips, DIFF */
	{ 0x080104AD, 0x08016B03 },   /* project:research, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080112C5, 0x08017CC1 },   /* project:project:chips, SAME */
};
static const XvImm metlger_imms[] = {
	{ 0x080DBDBA, THUMB_MOVS, 2, 0, 0x33, 0x89 },   /* its object's sprite: list 4 0x33 in BN4, 0x89 in BN6 (copied) */
	{ 0x080DBF1A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080DBF2C, THUMB_MOVS, 4, 0, 0x0, 0xC6 },   /* its effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
	{ 0x080DBFE2, THUMB_STRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080DBFE4, THUMB_STRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080DC01A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E72AA, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E72F0, THUMB_MOVS, 0, 0, 0x49, 0xA3 },   /* its object's type 0x49: moved, the dispatch's 0xa3 */
	{ 0x080E7300, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber metlger_numbers[] = {
	{ 0x080DBED8, 0x080DBEDC, 0x088FCF80 },   /* its state table: the unit's in BN6's layout, at its home's XC4_HOME_STATES */
	{ 0x080DBFF0, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
};
static const XvRef metlger_states[] = {
	{ 0x080DBEF9, true, 0, false },   /* 0: its own */
	{ 0x080165B9, false, 0, false },   /* 1: BN6's */
	{ 0x080DBF25, true, 0, false },   /* 2: its own */
	{ 0x080166AF, false, 0, false },   /* 3: BN6's */
	{ 0x08016B03, false, 0, false },   /* 4: BN6's */
	{ 0x08017CC1, false, 0, false },   /* 5: BN6's */
	{ 0x08016B37, false, 0, false },   /* 6: BN6's */
	{ 0x08016B73, false, 0, false },   /* 7: BN6's */
	{ 0x080DBF5F, true, 0, false },   /* 8: its own */
};
static const XvType metlger_types[] = {
	{ 3, 0x76, XV_TYPE_MOVED4, 0x76 },   /* BN4's third-kind 0x76, moved, the chips' page */
	{ 4, 0xA3, XV_TYPE_MOVED, 0x49 },   /* BN4's fourth-kind 0x49, moved, the dispatch's 0xa3 */
};
static const XvSprite metlger_sprites[] = {
	{ 4, 0x33, 4, 0x89, XC4_ROOM_ROW(74), 0x900 },   /* BN4's 4:0x33, the room's row 74 */
};
static const XvSoundCall metlger_sound_calls[] = {
	{ 0x080DBF34, 0x245 },   /* its sound 0x6f: BN4's song at the grown table's slot 0x245 */
	{ 0x080E72BA, 0x209 },   /* its sound 0xa0: BN4's song at the grown table's slot 0x209 */
	{ 0x080DBF6A, 0x247 },   /* its sound 0x149: BN4's song at the grown table's slot 0x247 */
};
static const XcSong metlger_songs[] = { { 0x6F, 0x245 }, { 0xA0, 0x209 }, { 0x149, 0x247 } };

#define METLGER_CODE { .name = "MetlGer (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xDC00), \
	.blocks = metlger_blocks, .nblocks = (int)(sizeof metlger_blocks / sizeof *metlger_blocks), \
	.data = metlger_data, .ndata = (int)(sizeof metlger_data / sizeof *metlger_data), \
	.calls = metlger_calls, .ncalls = (int)(sizeof metlger_calls / sizeof *metlger_calls), \
	.words = metlger_words, .nwords = (int)(sizeof metlger_words / sizeof *metlger_words), \
	.imms = metlger_imms, .nimms = (int)(sizeof metlger_imms / sizeof *metlger_imms), \
	.numbers = metlger_numbers, .nnumbers = (int)(sizeof metlger_numbers / sizeof *metlger_numbers), \
	.states = metlger_states, .nstates = (int)(sizeof metlger_states / sizeof *metlger_states), \
	.types = metlger_types, .ntypes = (int)(sizeof metlger_types / sizeof *metlger_types), \
	.sound_calls = metlger_sound_calls, .nsound_calls = (int)(sizeof metlger_sound_calls / sizeof *metlger_sound_calls), \
	.sprites = metlger_sprites, .nsprites = (int)(sizeof metlger_sprites / sizeof *metlger_sprites) }
/* ---- BugChain: BN4's support 0x1f (080E666D) as BN6's 0x9f; its chips 211 (587) ---- */
/* its fourth-kind 0x3f (080E65E0-080E6718), which its routine (080E666C) spawns: moved */
/* its fourth-kind 0x40 (080E6718-080E6820): no BN6 type of its body, moved with him */
/* its sprite 3:0x32 (080E6744): BN6's 3:0x8e, copied */
/* its sound 0x15d (080E679C): BN4's song copied into the grown song table's slot 0x248, on BN4's player 28 */

static const XvBlock bugchain_blocks[] = {
	{ 0x080E65E0, 0x080E6718, XC4_CODE + 0xBC10, 0xC6E94480u },
	{ 0x080E6718, 0x080E6820, XC4_CODE + 0xBD50, 0x38942AD2u },
};
static const XvData bugchain_data[] = {
	{ 0x080E65EE, 0x080E65F0, XV_RAW },
	{ 0x080E65F0, 0x080E65F4, XV_POOL },
	{ 0x080E65F4, 0x080E6600, XV_TABLE },
	{ 0x080E660E, 0x080E6610, XV_RAW },
	{ 0x080E6610, 0x080E6614, XV_POOL },
	{ 0x080E6614, 0x080E6624, XV_TABLE },
	{ 0x080E6706, 0x080E6708, XV_RAW },
	{ 0x080E6708, 0x080E670C, XV_POOL },
	{ 0x080E670C, 0x080E6718, XV_RAW },
	{ 0x080E672A, 0x080E672C, XV_RAW },
	{ 0x080E672C, 0x080E6730, XV_POOL },
	{ 0x080E6730, 0x080E673C, XV_TABLE },
	{ 0x080E67EC, 0x080E67F0, XV_POOL },
	{ 0x080E67F0, 0x080E680A, XV_RAW },
	{ 0x080E681E, 0x080E6820, XV_RAW },
};
static const XvPair bugchain_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x08007E46, 0x080011EC },   /* project:mettaur, DIFF (audited) */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
	{ 0x0800D742, BN6_NAVI_STATS_ADDR },   /* r0 a side, r0 its battle NaviStats. The whole transfer is hooked to use Gregar's bug layout and levels (xchips_support.c) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
};
static const XvPair bugchain_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x0801056F, 0x08016C9D },   /* project:project:searchman, SAME */
};
static const XvImm bugchain_imms[] = {
	{ 0x080E6670, THUMB_MOVS, 0, 0, 0x3F, 0xA8 },   /* its object's type 0x3f: moved, the dispatch's 0xa8 */
	{ 0x080E6680, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E6740, THUMB_MOVS, 2, 0, 0x32, 0x8E },   /* its object's sprite: list 3 0x32 in BN4, 0x8e in BN6 (copied) */
	{ 0x080E67CA, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* BugChain's mark over its Navi, as BugCurse's (BN4_NAVI_NAVI to BN6_NAVI_SIDE_NAVI) */
	{ 0x080E680E, THUMB_MOVS, 0, 0, 0x40, 0xA9 },   /* its object's type 0x40: moved, the dispatch's 0xa9 */
};
static const XvType bugchain_types[] = {
	{ 4, 0xA8, XV_TYPE_MOVED, 0x3F },   /* BN4's fourth-kind 0x3f, moved, the dispatch's 0xa8 */
	{ 4, 0xA9, XV_TYPE_MOVED, 0x40 },   /* BN4's fourth-kind 0x40, moved, the dispatch's 0xa9 */
};
static const XvSprite bugchain_sprites[] = {
	{ 3, 0x32, 3, 0x8E, XC4_ROOM_ROW(75), 0x1000 },   /* BN4's 3:0x32, the room's row 75 */
};
static const XvSoundCall bugchain_sound_calls[] = {
	{ 0x080E679C, 0x248 },   /* its sound 0x15d: BN4's song at the grown table's slot 0x248 */
};
static const XcSong bugchain_songs[] = { { 0x15D, 0x248 } };

#define BUGCHAIN_CODE { .name = "BugChain (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xE000), \
	.blocks = bugchain_blocks, .nblocks = (int)(sizeof bugchain_blocks / sizeof *bugchain_blocks), \
	.data = bugchain_data, .ndata = (int)(sizeof bugchain_data / sizeof *bugchain_data), \
	.calls = bugchain_calls, .ncalls = (int)(sizeof bugchain_calls / sizeof *bugchain_calls), \
	.words = bugchain_words, .nwords = (int)(sizeof bugchain_words / sizeof *bugchain_words), \
	.imms = bugchain_imms, .nimms = (int)(sizeof bugchain_imms / sizeof *bugchain_imms), \
	.types = bugchain_types, .ntypes = (int)(sizeof bugchain_types / sizeof *bugchain_types), \
	.sound_calls = bugchain_sound_calls, .nsound_calls = (int)(sizeof bugchain_sound_calls / sizeof *bugchain_sound_calls), \
	.sprites = bugchain_sprites, .nsprites = (int)(sizeof bugchain_sprites / sizeof *bugchain_sprites) }
/* ---- SignlRed: BN4's support 0x2b (080E8473) as BN6's 0xab; its chips 305 (732) ---- */
/* its fourth-kind 0x58 (080E83F8-080E8494), which its routine (080E8472) spawns: moved */
/* its third-kind 0x81 is an actor (080DD5E4: the actors' runner with its table 080DD5F8, 7 states): its table in BN6's layout, 9 states, its own from 8 */
/* its sprite 3:0x33 (080DD568): BN6's 3:0x8f, copied */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its effect 0x0: BN6's 0xc6, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xa0 (080DD636): BN4's song copied into the grown song table's slot 0x209, on BN4's player 29 */
/* its sound 0x15c (080DD6AA): BN4's song copied into the grown song table's slot 0x260, on BN4's player 29 */

static const XvBlock signlred_blocks[] = {
	{ 0x080E83F8, 0x080E8494, XC4_CODE + 0xBE60, 0xB64FA434u },
	{ 0x080DD538, 0x080DD798, XC4_CODE + 0xBF00, 0x4F3BD9A6u },
	{ 0x0801447A, 0x080144BC, XC4_CODE + 0xC162, 0x9DB4BC22u },
};
static const XvData signlred_data[] = {
	{ 0x080E8406, 0x080E8408, XV_RAW },
	{ 0x080E8408, 0x080E840C, XV_POOL },
	{ 0x080E840C, 0x080E8418, XV_TABLE },
	{ 0x080E8426, 0x080E8428, XV_RAW },
	{ 0x080E8428, 0x080E842C, XV_POOL },
	{ 0x080E842C, 0x080E843C, XV_TABLE },
	{ 0x080DD546, 0x080DD548, XV_RAW },
	{ 0x080DD548, 0x080DD54C, XV_POOL },
	{ 0x080DD54C, 0x080DD558, XV_TABLE },
	{ 0x080DD5C8, 0x080DD5CC, XV_POOL },
	{ 0x080DD5F2, 0x080DD5F4, XV_RAW },
	{ 0x080DD5F4, 0x080DD5F8, XV_POOL },
	{ 0x080DD5F8, 0x080DD614, XV_TABLE },
	{ 0x080DD644, 0x080DD64C, XV_POOL },
	{ 0x080DD65A, 0x080DD65C, XV_RAW },
	{ 0x080DD65C, 0x080DD660, XV_POOL },
	{ 0x080DD660, 0x080DD668, XV_TABLE },
	{ 0x080DD792, 0x080DD794, XV_RAW },
	{ 0x080DD794, 0x080DD798, XV_POOL },
};
static const XvPair signlred_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x080019A8, 0x08001382 },   /* BN4_APPEAR_BITS_SET, BN6_APPEAR_BITS_SET: the side's bits 4 and 8, read alike at 0x08007C20 and 0x0800A754, AIMED (audited) */
	{ 0x080019B4, 0x0800138E },   /* the matching clear: bics r2,r0 in both, their battle states' +0x64 and +0x5C, AIMED (audited) */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E44, 0x08002DD8 },   /* search, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B230, 0x0800F614 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B272, 0x0800F656 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800B28E, 0x0800F672 },   /* project:metalman, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x0801393E, 0x0801AD12 },   /* project:project:chips, DIFF (audited) */
	{ 0x08013F3E, 0x0801B394 },   /* project:project:chips, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x08015B9E, XC_STUBS },   /* only if 0x1187 is set, clears bit 17 at 0x020363F0+0x4C, unused on Gregar */
	{ 0x080406A4, XC_STUBS },   /* flag 0x1187 before clearing a BN4 mode flag, clear as in MetalMan's chip */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair signlred_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x0801013B, 0x080165B9 },   /* project:research, DIFF */
	{ 0x08010277, 0x080166AF },   /* project:project:chips, DIFF */
	{ 0x080104AD, 0x08016B03 },   /* project:research, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080112C5, 0x08017CC1 },   /* project:project:chips, SAME */
};
static const XvImm signlred_imms[] = {
	{ 0x080DD566, THUMB_MOVS, 2, 0, 0x33, 0x8F },   /* its object's sprite: list 3 0x33 in BN4, 0x8f in BN6 (copied) */
	{ 0x080DD63A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080DD6F8, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080DD70E, THUMB_MOVS, 4, 0, 0x0, 0xC6 },   /* its effect: 0x0 in BN4, 0xc6 in BN6 (moved) */
	{ 0x080DD714, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080E844E, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E8476, THUMB_MOVS, 0, 0, 0x58, 0xAA },   /* its object's type 0x58: moved, the dispatch's 0xaa */
	{ 0x080E8486, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber signlred_numbers[] = {
	{ 0x080DD5F4, 0x080DD5F8, 0x088FD780 },   /* its state table: the unit's in BN6's layout, at its home's XC4_HOME_STATES */
};
static const XvRef signlred_states[] = {
	{ 0x080DD615, true, 0, false },   /* 0: its own */
	{ 0x080165B9, false, 0, false },   /* 1: BN6's */
	{ 0x080DD701, true, 0, false },   /* 2: its own */
	{ 0x080166AF, false, 0, false },   /* 3: BN6's */
	{ 0x08016B03, false, 0, false },   /* 4: BN6's */
	{ 0x08017CC1, false, 0, false },   /* 5: BN6's */
	{ 0x08016B37, false, 0, false },   /* 6: BN6's */
	{ 0x08016B73, false, 0, false },   /* 7: BN6's */
	{ 0x080DD64D, true, 0, false },   /* 8: its own */
};
static const XvType signlred_types[] = {
	{ 3, 0x81, XV_TYPE_MOVED4, 0x81 },   /* BN4's third-kind 0x81, moved, the chips' page */
	{ 4, 0xAA, XV_TYPE_MOVED, 0x58 },   /* BN4's fourth-kind 0x58, moved, the dispatch's 0xaa */
};
static const XvSprite signlred_sprites[] = {
	{ 3, 0x33, 3, 0x8F, XC4_ROOM_ROW(76), 0x700 },   /* BN4's 3:0x33, the room's row 76 */
};
static const XvSoundCall signlred_sound_calls[] = {
	{ 0x080DD636, 0x209 },   /* its sound 0xa0: BN4's song at the grown table's slot 0x209 */
	{ 0x080DD6AA, 0x260 },   /* its sound 0x15c: BN4's song at the grown table's slot 0x260 */
};
static const XcSong signlred_songs[] = { { 0x70, 0x3A }, { 0xA0, 0x209 }, { 0x15C, 0x260 } };

#define SIGNLRED_CODE { .name = "SignlRed (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xE400), \
	.blocks = signlred_blocks, .nblocks = (int)(sizeof signlred_blocks / sizeof *signlred_blocks), \
	.data = signlred_data, .ndata = (int)(sizeof signlred_data / sizeof *signlred_data), \
	.calls = signlred_calls, .ncalls = (int)(sizeof signlred_calls / sizeof *signlred_calls), \
	.words = signlred_words, .nwords = (int)(sizeof signlred_words / sizeof *signlred_words), \
	.imms = signlred_imms, .nimms = (int)(sizeof signlred_imms / sizeof *signlred_imms), \
	.numbers = signlred_numbers, .nnumbers = (int)(sizeof signlred_numbers / sizeof *signlred_numbers), \
	.states = signlred_states, .nstates = (int)(sizeof signlred_states / sizeof *signlred_states), \
	.types = signlred_types, .ntypes = (int)(sizeof signlred_types / sizeof *signlred_types), \
	.sound_calls = signlred_sound_calls, .nsound_calls = (int)(sizeof signlred_sound_calls / sizeof *signlred_sound_calls), \
	.sprites = signlred_sprites, .nsprites = (int)(sizeof signlred_sprites / sizeof *signlred_sprites) }
/* ---- DrkCanon: BN4's attack 0xb (080EB855) as BN6's 0xe4; its chips 187 (695) ---- */
/* MegaMan's state 0xb (080EB854-080EB9EA), the family of its chips' records: moved */
/* subfamily 3: 0x080EB8BC always branches to 0x080EB962, arm 0x30 and shot 1 */
/* its third-kind 0x0: ProtSoul's copy, the dispatch's 0x0, shared (its spawner copied) */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its sound 0x8c (080EB96A): BN4's song copied into the grown song table's slot 0x2c0, on BN4's player 18 */
/* its chip 187 is a dark chip of BN4's (row 695): a battle it is used in costs 20 max HP */

static const XvBlock drkcanon_blocks[] = {
	{ 0x080EB854, 0x080EB9EA, XC4_CODE + 0xC1B0, 0x2475AC8Du },
	{ 0x080CD45A, 0x080CD478, XC4_CODE + 0xC352, 0x54A443C0u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0xC370, 0x6FFE1431u },
};
static const XvData drkcanon_data[] = {
	{ 0x080EB866, 0x080EB868, XV_RAW },
	{ 0x080EB868, 0x080EB86C, XV_POOL },
	{ 0x080EB86C, 0x080EB874, XV_TABLE },
	{ 0x080EB8BE, 0x080EB962, XV_RAW },
	{ 0x080EB99C, 0x080EB9A4, XV_POOL },
	{ 0x080EB9A4, 0x080EB9C4, XV_RAW },
};
static const XvPair drkcanon_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
};
static const XvPair drkcanon_words[] = {
};
static const XvImm drkcanon_imms[] = {
	{ 0x080EB858, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EB87C, THUMB_MOVS, 0, 0, 0x9, 0x8 },   /* MegaMan's animation as he fires DrkCanon, matching the frame times of both games' list 0 entry 0 */
	{ 0x080EB88A, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* the cannon arm's NaviStats Navi, BN4 +0x23, BN6 +0x29 */
	{ 0x080EB9D0, THUMB_MOVS, 0, 0, 0x8, 0x7 },   /* MegaMan's animation as he lowers the cannon, four frames of one tick in both */
};
static const XvType drkcanon_types[] = {
	{ 3, 0x00, XV_TYPE_SHARED4, 0x00 },   /* BN4's third-kind 0x0, ProtSoul's copy */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSoundCall drkcanon_sound_calls[] = {
	{ 0x080EB96A, 0x2C0 },   /* its sound 0x8c: BN4's song at the grown table's slot 0x2c0 */
};
static const XcSong drkcanon_songs[] = { { 0x8C, 0x2C0 } };

#define DRKCANON_CODE { .name = "DrkCanon (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xE800), \
	.blocks = drkcanon_blocks, .nblocks = (int)(sizeof drkcanon_blocks / sizeof *drkcanon_blocks), \
	.data = drkcanon_data, .ndata = (int)(sizeof drkcanon_data / sizeof *drkcanon_data), \
	.calls = drkcanon_calls, .ncalls = (int)(sizeof drkcanon_calls / sizeof *drkcanon_calls), \
	.words = drkcanon_words, .nwords = (int)(sizeof drkcanon_words / sizeof *drkcanon_words), \
	.imms = drkcanon_imms, .nimms = (int)(sizeof drkcanon_imms / sizeof *drkcanon_imms), \
	.types = drkcanon_types, .ntypes = (int)(sizeof drkcanon_types / sizeof *drkcanon_types), \
	.sound_calls = drkcanon_sound_calls, .nsound_calls = (int)(sizeof drkcanon_sound_calls / sizeof *drkcanon_sound_calls) }
/* ---- GunSol: BN4's attack 0x58 (080EDE0F) as BN6's 0xf9; its chips 32 (639), 33 (640), 34 (641), 219 (699) ---- */
/* MegaMan's state 0x58 (080EDE0E-080EE012), the family of its chips' records: moved */
/* its fourth-kind 0x48 (080E7134-080E7244): no BN6 type of its body, moved with him */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* its table 080E7130's kind 0: sprite 3:0x3c in BN4, 0x90 in BN6 (copied) */
/* its table 080E7130's kind 1: sprite 3:0x47 in BN4, 0x91 in BN6 (copied) */
/* its sound 0xd5 (080EDE82): BN4's song copied into the grown song table's slot 0x292, on BN4's player 23 */
/* its sound 0x160 (080E71E6): BN4's song copied into the grown song table's slot 0x293, on BN4's player 4 */

static const XvBlock gunsol_blocks[] = {
	{ 0x080EDE0E, 0x080EE012, XC4_CODE + 0xC3A2, 0xE7707C7Du },
	{ 0x080E7134, 0x080E7244, XC4_CODE + 0xC5B0, 0xD454FABEu },
	{ 0x080E7130, 0x080E7134, XC4_CODE + 0xC6C0, 0x02EEE76Fu },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0xC6D0, 0x6FFE1431u },
};
static const XvData gunsol_data[] = {
	{ 0x080EDE2E, 0x080EDE30, XV_RAW },
	{ 0x080EDE30, 0x080EDE38, XV_POOL },
	{ 0x080EDE38, 0x080EDE44, XV_TABLE },
	{ 0x080EDEE2, 0x080EDEE4, XV_RAW },
	{ 0x080EDEE4, 0x080EDEEC, XV_POOL },
	{ 0x080EDEEC, 0x080EDF00, XV_RAW },
	{ 0x080EDFD4, 0x080EDFDC, XV_POOL },
	{ 0x080E7142, 0x080E7144, XV_RAW },
	{ 0x080E7144, 0x080E7148, XV_POOL },
	{ 0x080E7148, 0x080E7154, XV_TABLE },
	{ 0x080E71A4, 0x080E71A8, XV_POOL },
	{ 0x080E7242, 0x080E7244, XV_RAW },
	{ 0x080E7130, 0x080E7134, XV_RAW },
};
static const XvPair gunsol_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800BA66, 0x0800FDB6 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800BFD0, 0x0800FFFE },   /* project:project:chips, SAME */
	{ 0x0800C780, 0x080EEE36 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800C9FC, 0x08011714 },   /* project:project:chips, DIFF (audited) */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
};
static const XvPair gunsol_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm gunsol_imms[] = {
	{ 0x080E721A, THUMB_MOVS, 0, 0, 0x48, 0xAB },   /* its object's type 0x48: moved, the dispatch's 0xab */
	{ 0x080EDE12, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* MegaMan's AI data's +0x70 in BN4, +0xa0 in BN6: the attack's variables */
	{ 0x080EDE54, THUMB_MOVS, 0, 0, 0xD, 0xA },   /* MegaMan's ready animation, as in GunDelSol at 0x080EEE64 */
	{ 0x080EDE62, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* whose arm (BN4_NAVI_NAVI, BN6_NAVI_SIDE_NAVI) */
	{ 0x080EDEA8, THUMB_MOVS, 1, 0, 0x29, 0x22 },   /* GunDelSol's beam kind at 0x080EEEAE */
	{ 0x080EDF0C, THUMB_MOVS, 1, 0, 0x24, 0x2C },   /* the user's form, BN4_NAVI_FORM and BN6_NAVI_FORM */
	{ 0x080EDF18, THUMB_LDRH, 0, 0, 0x1C, 0x22 },   /* his held keys, BN4_AI_KEYS and BN6's by 0x08012DFC */
	{ 0x080EDF2A, THUMB_MOVS, 1, 0, 0x29, 0x22 },   /* GunDelSol's damage at 0x080EEF20 */
	{ 0x080EDF74, THUMB_LDRB, 3, 2, 0x0, 0x2 },   /* the panel's type in the first column */
	{ 0x080EDF76, THUMB_CMP, 3, 0, 0xB, 0x10 },   /* the Hole cleared in the first column (XPANEL_HOLE) */
	{ 0x080EDFAA, THUMB_LDRB, 3, 2, 0x0, 0x2 },   /* the panel's type in EX's second column */
	{ 0x080EDFAC, THUMB_CMP, 3, 0, 0xB, 0x10 },   /* the Hole cleared in EX's second column (XPANEL_HOLE) */
};
static const XvType gunsol_types[] = {
	{ 4, 0xAB, XV_TYPE_MOVED, 0x48 },   /* BN4's fourth-kind 0x48, moved, the dispatch's 0xab */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite gunsol_sprites[] = {
	{ 3, 0x3C, 3, 0x90, XC4_ROOM_ROW(77), 0x800 },   /* BN4's 3:0x3c, the room's row 77 */
	{ 3, 0x47, 3, 0x91, XC4_ROOM_ROW(78), 0xA00 },   /* BN4's 3:0x47, the room's row 78 */
};
static const XvByte gunsol_bytes[] = {
	{ 0x080E7131, 0x3C, 0x90 },   /* its table's kind 0: list 3 0x3c in BN4, 0x90 in BN6 (copied) */
	{ 0x080E7133, 0x47, 0x91 },   /* its table's kind 1: list 3 0x47 in BN4, 0x91 in BN6 (copied) */
};
static const XvSoundCall gunsol_sound_calls[] = {
	{ 0x080EDE82, 0x292 },   /* its sound 0xd5: BN4's song at the grown table's slot 0x292 */
	{ 0x080E71E6, 0x293 },   /* its sound 0x160: BN4's song at the grown table's slot 0x293 */
};
static const XcSong gunsol_songs[] = { { 0xD5, 0x292 }, { 0x160, 0x293 } };

#define GUNSOL_CODE { .name = "GunSol (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xEC00), \
	.blocks = gunsol_blocks, .nblocks = (int)(sizeof gunsol_blocks / sizeof *gunsol_blocks), \
	.data = gunsol_data, .ndata = (int)(sizeof gunsol_data / sizeof *gunsol_data), \
	.calls = gunsol_calls, .ncalls = (int)(sizeof gunsol_calls / sizeof *gunsol_calls), \
	.words = gunsol_words, .nwords = (int)(sizeof gunsol_words / sizeof *gunsol_words), \
	.imms = gunsol_imms, .nimms = (int)(sizeof gunsol_imms / sizeof *gunsol_imms), \
	.types = gunsol_types, .ntypes = (int)(sizeof gunsol_types / sizeof *gunsol_types), \
	.sound_calls = gunsol_sound_calls, .nsound_calls = (int)(sizeof gunsol_sound_calls / sizeof *gunsol_sound_calls), \
	.sprites = gunsol_sprites, .nsprites = (int)(sizeof gunsol_sprites / sizeof *gunsol_sprites), \
	.bytes = gunsol_bytes, .nbytes = (int)(sizeof gunsol_bytes / sizeof *gunsol_bytes) }
/* ---- WoodManChip: BN4's navi 0x3f (080C9A71) as BN6's 0xbf; its chips 254 (553), 255 (554), 256 (555) ---- */
/* its object, the fourth kind's 0x70 (080E9DDC-080E9EAC), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (WoodMan's object (0x080E9DDC) counts the same frames in ColdMan's states) */
/* his spawner (080C9A70) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080C9A70) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x49 (080C980C-080C9AEC), which his spawner (080C9A70) spawns: moved */
/* his battle sprite 2:0xc (080C9858): woodman's, list 2's 0x4b (seat 11) */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xa2 (080C997C): BN4's song copied into the grown song table's slot 0x243, on BN4's player 30 */
/* its sound 0xb0 (080C988E): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its chip 256 is a dark chip of BN4's (row 555): a battle it is used in costs 20 max HP */

static const XvBlock woodmanchip_blocks[] = {
	{ 0x080C980C, 0x080C9AEC, XC4_CODE + 0xC700, 0x8E8DB933u },
};
static const XvData woodmanchip_data[] = {
	{ 0x080C981E, 0x080C9820, XV_RAW },
	{ 0x080C9820, 0x080C9824, XV_POOL },
	{ 0x080C9824, 0x080C9830, XV_TABLE },
	{ 0x080C98BE, 0x080C98C0, XV_RAW },
	{ 0x080C98C0, 0x080C98C4, XV_POOL },
	{ 0x080C98C4, 0x080C98CC, XV_TABLE },
	{ 0x080C9904, 0x080C9908, XV_POOL },
	{ 0x080C9908, 0x080C991C, XV_TABLE },
	{ 0x080C998A, 0x080C998C, XV_RAW },
	{ 0x080C998C, 0x080C9994, XV_POOL },
	{ 0x080C9A5C, 0x080C9A60, XV_POOL },
	{ 0x080C9A60, 0x080C9A70, XV_RAW },
	{ 0x080C9AEA, 0x080C9AEC, XV_RAW },
};
static const XvPair woodmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x0800BFF4, 0x08010022 },   /* project:project:chips, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080CE074, XN_BN4_CODE + 0xB32C },   /* woodman's copy of BN4's 080CE074 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair woodmanchip_words[] = {
};
static const XvImm woodmanchip_imms[] = {
	{ 0x080C983E, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080C9856, THUMB_MOVS, 2, 0, 0xC, 0x4B },   /* his battle sprite: BN4's list 2 0xc, the moved Navi's 0x4b in BN6 (woodman's) */
	{ 0x080C9A20, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080C9A74, THUMB_MOVS, 0, 0, 0x49, 0xAB },   /* the chip's Navi's type 0x49 (the first kind): moved, the dispatch's 0xab */
	{ 0x080C9A84, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType woodmanchip_types[] = {
	{ 1, 0xAB, XV_TYPE_MOVED, 0x49 },   /* BN4's first-kind 0x49, moved, the dispatch's 0xab */
};
static const XvSoundCall woodmanchip_sound_calls[] = {
	{ 0x080C997C, 0x243 },   /* its sound 0xa2: BN4's song at the grown table's slot 0x243 */
	{ 0x080C988E, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong woodmanchip_songs[] = { { 0xA2, 0x243 }, { 0xB0, 0x1E2 } };

#define WOODMANCHIP_CODE { .name = "WoodManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xF000), \
	.blocks = woodmanchip_blocks, .nblocks = (int)(sizeof woodmanchip_blocks / sizeof *woodmanchip_blocks), \
	.data = woodmanchip_data, .ndata = (int)(sizeof woodmanchip_data / sizeof *woodmanchip_data), \
	.calls = woodmanchip_calls, .ncalls = (int)(sizeof woodmanchip_calls / sizeof *woodmanchip_calls), \
	.words = woodmanchip_words, .nwords = (int)(sizeof woodmanchip_words / sizeof *woodmanchip_words), \
	.imms = woodmanchip_imms, .nimms = (int)(sizeof woodmanchip_imms / sizeof *woodmanchip_imms), \
	.types = woodmanchip_types, .ntypes = (int)(sizeof woodmanchip_types / sizeof *woodmanchip_types), \
	.sound_calls = woodmanchip_sound_calls, .nsound_calls = (int)(sizeof woodmanchip_sound_calls / sizeof *woodmanchip_sound_calls) }
/* ---- TopManChip: BN4's navi 0x1 (080B8749) as BN6's 0x81; its chips 257 (706), 258 (707), 259 (708) ---- */
/* its object, the fourth kind's 0xb (080E2B54-080E2C24), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (TopMan's object (0x080E2B54) counts the same frames in ColdMan's states) */
/* his spawner (080B8748) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080B8748) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0xe (080B8520-080B87AC), which his spawner (080B8748) spawns: moved */
/* his battle sprite 2:0x12 (080B8572): topman's, list 2's 0x4c (seat 12) */
/* his battle sprite 2:0x12 (080D1E14): topman's, list 2's 0x4c (seat 12) */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xa0 (080D1E7C): BN4's song copied into the grown song table's slot 0x209, on BN4's player 29 */
/* its sound 0xa2 (080B86D8): BN4's song copied into the grown song table's slot 0x243, on BN4's player 30 */
/* its sound 0xab (080D1F20): BN4's song copied into the grown song table's slot 0x1df, on BN4's player 28 */
/* its sound 0xac (080B865C): BN4's song copied into the grown song table's slot 0x302, on BN4's player 27 */
/* its sound 0xb0 (080B85B4): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xb6 (080B869A): BN4's song copied into the grown song table's slot 0x20a, on BN4's player 18 */
/* its chip 259 is a dark chip of BN4's (row 708): a battle it is used in costs 20 max HP */

static const XvBlock topmanchip_blocks[] = {
	{ 0x080B8520, 0x080B87AC, XC4_CODE + 0xC9E0, 0xD0AD926Bu },
	{ 0x080D1DD0, 0x080D2000, XC4_CODE + 0xCC70, 0xBE8C6FCDu },
};
static const XvData topmanchip_data[] = {
	{ 0x080B8532, 0x080B8534, XV_RAW },
	{ 0x080B8534, 0x080B8538, XV_POOL },
	{ 0x080B8538, 0x080B8544, XV_TABLE },
	{ 0x080B85D4, 0x080B85D8, XV_POOL },
	{ 0x080B85D8, 0x080B85E8, XV_TABLE },
	{ 0x080B863A, 0x080B863C, XV_RAW },
	{ 0x080B863C, 0x080B8640, XV_POOL },
	{ 0x080B8640, 0x080B8648, XV_RAW },
	{ 0x080B8648, 0x080B8650, XV_POOL },
	{ 0x080B86A8, 0x080B86AC, XV_POOL },
	{ 0x080B86EC, 0x080B86F0, XV_POOL },
	{ 0x080B873C, 0x080B8748, XV_POOL },
	{ 0x080B87A2, 0x080B87A4, XV_RAW },
	{ 0x080B87A4, 0x080B87AC, XV_POOL },
	{ 0x080D1DE2, 0x080D1DE4, XV_RAW },
	{ 0x080D1DE4, 0x080D1DE8, XV_POOL },
	{ 0x080D1DE8, 0x080D1DF4, XV_TABLE },
	{ 0x080D1E8A, 0x080D1E8C, XV_RAW },
	{ 0x080D1E8C, 0x080D1E94, XV_POOL },
	{ 0x080D1F02, 0x080D1F04, XV_RAW },
	{ 0x080D1F04, 0x080D1F08, XV_POOL },
	{ 0x080D1F08, 0x080D1F10, XV_TABLE },
	{ 0x080D1F6E, 0x080D1F70, XV_RAW },
	{ 0x080D1F70, 0x080D1F78, XV_POOL },
	{ 0x080D1FF6, 0x080D1FF8, XV_RAW },
	{ 0x080D1FF8, 0x080D2000, XV_POOL },
};
static const XvPair topmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* TopMan's sprite unpacked (r0 0xB0 at 0x080B8566), handled by the chip's seat */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080B6C7C, XN_BN4_CODE + 0xD9EC },   /* topman's copy of BN4's 080B6C7C (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080B6C90, XN_BN4_CODE + 0xDA00 },   /* topman's copy of BN4's 080B6C90 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair topmanchip_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm topmanchip_imms[] = {
	{ 0x080B8552, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080B8570, THUMB_MOVS, 2, 0, 0x12, 0x4C },   /* his battle sprite: BN4's list 2 0x12, the moved Navi's 0x4c in BN6 (topman's) */
	{ 0x080B874C, THUMB_MOVS, 0, 0, 0xE, 0xAC },   /* the chip's Navi's type 0xe (the first kind): moved, the dispatch's 0xac */
	{ 0x080B875C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080B8798, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D1E10, THUMB_MOVS, 2, 0, 0x12, 0x4C },   /* his battle sprite: BN4's list 2 0x12, the moved Navi's 0x4c in BN6 (topman's) */
	{ 0x080D1EA8, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D1F4C, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D1F8C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber topmanchip_numbers[] = {
	{ 0x080D1FF8, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
};
static const XvType topmanchip_types[] = {
	{ 3, 0x29, XV_TYPE_MOVED4, 0x29 },   /* BN4's third-kind 0x29, moved, the chips' page */
	{ 1, 0xAC, XV_TYPE_MOVED, 0x0E },   /* BN4's first-kind 0xe, moved, the dispatch's 0xac */
};
static const XvSoundCall topmanchip_sound_calls[] = {
	{ 0x080D1E7C, 0x209 },   /* its sound 0xa0: BN4's song at the grown table's slot 0x209 */
	{ 0x080B86D8, 0x243 },   /* its sound 0xa2: BN4's song at the grown table's slot 0x243 */
	{ 0x080D1F20, 0x1DF },   /* its sound 0xab: BN4's song at the grown table's slot 0x1df */
	{ 0x080B865C, 0x302 },   /* its sound 0xac: BN4's song at the grown table's slot 0x302 */
	{ 0x080B85B4, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080B869A, 0x20A },   /* its sound 0xb6: BN4's song at the grown table's slot 0x20a */
};
static const XcSong topmanchip_songs[] = { { 0xA0, 0x209 }, { 0xA2, 0x243 }, { 0xAB, 0x1DF }, { 0xAC, 0x302 }, { 0xB0, 0x1E2 }, { 0xB6, 0x20A } };

#define TOPMANCHIP_CODE { .name = "TopManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xF400), \
	.blocks = topmanchip_blocks, .nblocks = (int)(sizeof topmanchip_blocks / sizeof *topmanchip_blocks), \
	.data = topmanchip_data, .ndata = (int)(sizeof topmanchip_data / sizeof *topmanchip_data), \
	.calls = topmanchip_calls, .ncalls = (int)(sizeof topmanchip_calls / sizeof *topmanchip_calls), \
	.words = topmanchip_words, .nwords = (int)(sizeof topmanchip_words / sizeof *topmanchip_words), \
	.imms = topmanchip_imms, .nimms = (int)(sizeof topmanchip_imms / sizeof *topmanchip_imms), \
	.numbers = topmanchip_numbers, .nnumbers = (int)(sizeof topmanchip_numbers / sizeof *topmanchip_numbers), \
	.types = topmanchip_types, .ntypes = (int)(sizeof topmanchip_types / sizeof *topmanchip_types), \
	.sound_calls = topmanchip_sound_calls, .nsound_calls = (int)(sizeof topmanchip_sound_calls / sizeof *topmanchip_sound_calls) }
/* ---- BurnManChip: BN4's navi 0x8 (080BE329) as BN6's 0x88; its chips 263 (709), 264 (710), 265 (711) ---- */
/* its object, the fourth kind's 0x18 (080E3AE8-080E3BB8), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (BurnerMan's object (0x080E3AE8) counts the same frames in ColdMan's states) */
/* his spawner (080BE328) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080BE328) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x23 (080BE168-080BE34C), which his spawner (080BE328) spawns: moved */
/* his battle sprite 2:0x15 (080BE1BA): burnerman's, list 2's 0x4e (seat 14) */
/* his battle sprite 2:0x15 (080D471C): burnerman's, list 2's 0x4e (seat 14) */
/* its effect 0xf: 0xcd, as WhitWeb moved it */
/* its effect 0xf's sprite 5:0x1 is listed by WhitWeb (5:0xed): installed with it */
/* its effect 0xf: BN6's 0xcd, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xa0 (080BE272): BN4's song copied into the grown song table's slot 0x209, on BN4's player 29 */
/* its sound 0xa8 (080D486A): BN4's song copied into the grown song table's slot 0x285, on BN4's player 9 */
/* its sound 0xb0 (080BE1FC): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0x14c (080BE312): BN4's song copied into the grown song table's slot 0x329, on BN4's player 9 */
/* its chip 265 is a dark chip of BN4's (row 711): a battle it is used in costs 20 max HP */

static const XvBlock burnmanchip_blocks[] = {
	{ 0x080BE168, 0x080BE34C, XC4_CODE + 0xCEA0, 0xAE2BF528u },
	{ 0x080D46DC, 0x080D4914, XC4_CODE + 0xD090, 0x563AA436u },
};
static const XvData burnmanchip_data[] = {
	{ 0x080BE17A, 0x080BE17C, XV_RAW },
	{ 0x080BE17C, 0x080BE180, XV_POOL },
	{ 0x080BE180, 0x080BE18C, XV_TABLE },
	{ 0x080BE21C, 0x080BE220, XV_POOL },
	{ 0x080BE220, 0x080BE228, XV_TABLE },
	{ 0x080BE284, 0x080BE28C, XV_POOL },
	{ 0x080BE29A, 0x080BE29C, XV_RAW },
	{ 0x080BE29C, 0x080BE2A0, XV_POOL },
	{ 0x080BE2A0, 0x080BE2AC, XV_TABLE },
	{ 0x080D46EE, 0x080D46F0, XV_RAW },
	{ 0x080D46F0, 0x080D46F4, XV_POOL },
	{ 0x080D46F4, 0x080D4700, XV_TABLE },
	{ 0x080D479A, 0x080D479C, XV_RAW },
	{ 0x080D479C, 0x080D47A0, XV_POOL },
	{ 0x080D47A0, 0x080D47A8, XV_RAW },
	{ 0x080D47F4, 0x080D47F8, XV_POOL },
	{ 0x080D47F8, 0x080D4800, XV_TABLE },
	{ 0x080D4822, 0x080D4824, XV_RAW },
	{ 0x080D4824, 0x080D4828, XV_POOL },
	{ 0x080D4828, 0x080D4830, XV_TABLE },
	{ 0x080D487C, 0x080D4880, XV_POOL },
	{ 0x080D4880, 0x080D4884, XV_RAW },
	{ 0x080D4884, 0x080D4888, XV_POOL },
	{ 0x080D4888, 0x080D488A, XV_RAW },
	{ 0x080D48B4, 0x080D48B8, XV_POOL },
	{ 0x080D48B8, 0x080D48BC, XV_RAW },
};
static const XvPair burnmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* BurnerMan's sprite unpacked (r0 0xB8 at 0x080BE1AE), handled by the chip's seat */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009EF6, XN_BN4_CODE + 0x10E32 },   /* burnerman's copy of BN4's 08009EF6 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080D3FC8, XN_BN4_CODE + 0x10DA8 },   /* burnerman's copy of BN4's 080D3FC8 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080D4002, XN_BN4_CODE + 0x10DE2 },   /* burnerman's copy of BN4's 080D4002 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair burnmanchip_words[] = {
};
static const XvImm burnmanchip_imms[] = {
	{ 0x080BE19A, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080BE1B8, THUMB_MOVS, 2, 0, 0x15, 0x4E },   /* his battle sprite: BN4's list 2 0x15, the moved Navi's 0x4e in BN6 (burnerman's) */
	{ 0x080BE32C, THUMB_MOVS, 0, 0, 0x23, 0xAD },   /* the chip's Navi's type 0x23 (the first kind): moved, the dispatch's 0xad */
	{ 0x080BE33C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D4718, THUMB_MOVS, 2, 0, 0x15, 0x4E },   /* his battle sprite: BN4's list 2 0x15, the moved Navi's 0x4e in BN6 (burnerman's) */
	{ 0x080D47BC, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D47DE, THUMB_MOVS, 4, 0, 0xF, 0xCD },   /* its effect: 0xf in BN4, 0xcd in BN6 (moved) */
	{ 0x080D47E4, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080D48D0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType burnmanchip_types[] = {
	{ 3, 0x3A, XV_TYPE_MOVED4, 0x3A },   /* BN4's third-kind 0x3a, moved, the chips' page */
	{ 1, 0xAD, XV_TYPE_MOVED, 0x23 },   /* BN4's first-kind 0x23, moved, the dispatch's 0xad */
};
static const XvSoundCall burnmanchip_sound_calls[] = {
	{ 0x080BE272, 0x209 },   /* its sound 0xa0: BN4's song at the grown table's slot 0x209 */
	{ 0x080D486A, 0x285 },   /* its sound 0xa8: BN4's song at the grown table's slot 0x285 */
	{ 0x080BE1FC, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080BE312, 0x329 },   /* its sound 0x14c: BN4's song at the grown table's slot 0x329 */
};
static const XcSong burnmanchip_songs[] = { { 0x70, 0x3A }, { 0xA0, 0x209 }, { 0xA8, 0x285 }, { 0xB0, 0x1E2 }, { 0x14C, 0x329 } };

#define BURNMANCHIP_CODE { .name = "BurnManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xF800), \
	.blocks = burnmanchip_blocks, .nblocks = (int)(sizeof burnmanchip_blocks / sizeof *burnmanchip_blocks), \
	.data = burnmanchip_data, .ndata = (int)(sizeof burnmanchip_data / sizeof *burnmanchip_data), \
	.calls = burnmanchip_calls, .ncalls = (int)(sizeof burnmanchip_calls / sizeof *burnmanchip_calls), \
	.words = burnmanchip_words, .nwords = (int)(sizeof burnmanchip_words / sizeof *burnmanchip_words), \
	.imms = burnmanchip_imms, .nimms = (int)(sizeof burnmanchip_imms / sizeof *burnmanchip_imms), \
	.types = burnmanchip_types, .ntypes = (int)(sizeof burnmanchip_types / sizeof *burnmanchip_types), \
	.sound_calls = burnmanchip_sound_calls, .nsound_calls = (int)(sizeof burnmanchip_sound_calls / sizeof *burnmanchip_sound_calls) }
/* ---- SparkManChip: BN4's navi 0x3 (080B8B95) as BN6's 0x83; its chips 269 (715), 270 (716), 271 (717) ---- */
/* its object, the fourth kind's 0xe (080E2FEC-080E30BC), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (SparkMan's object (0x080E2FEC) counts the same frames in ColdMan's states) */
/* his spawner (080B8B94) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080B8B94) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x10 (080B89C0-080B8BB8), which his spawner (080B8B94) spawns: moved */
/* his battle sprite 2:0x13 (080B8A12): sparkman's, list 2's 0x50 (seat 16) */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xb0 (080B8A52): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xb9 (080B8AA6): BN4's song copied into the grown song table's slot 0x203, on BN4's player 16 */
/* its sound 0xba (080B8B2E): BN4's song copied into the grown song table's slot 0x20b, on BN4's player 15 */
/* its chip 271 is a dark chip of BN4's (row 717): a battle it is used in costs 20 max HP */

static const XvBlock sparkmanchip_blocks[] = {
	{ 0x080B89C0, 0x080B8BB8, XC4_CODE + 0xD2D0, 0x35869468u },
};
static const XvData sparkmanchip_data[] = {
	{ 0x080B89D2, 0x080B89D4, XV_RAW },
	{ 0x080B89D4, 0x080B89D8, XV_POOL },
	{ 0x080B89D8, 0x080B89E4, XV_TABLE },
	{ 0x080B8A72, 0x080B8A74, XV_RAW },
	{ 0x080B8A74, 0x080B8A78, XV_POOL },
	{ 0x080B8A78, 0x080B8A80, XV_TABLE },
	{ 0x080B8AB8, 0x080B8AC0, XV_POOL },
	{ 0x080B8B7C, 0x080B8B80, XV_POOL },
	{ 0x080B8B80, 0x080B8B88, XV_RAW },
	{ 0x080B8B88, 0x080B8B94, XV_POOL },
};
static const XvPair sparkmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* SparkMan's sprite unpacked (r0 0xC0 at 0x080B8A06), handled by the chip's seat */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080D1272, XN_BN4_CODE + 0xF4A2 },   /* sparkman's copy of BN4's 080D1272 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E2B38, 0x080E251C },   /* search, SAME */
};
static const XvPair sparkmanchip_words[] = {
};
static const XvImm sparkmanchip_imms[] = {
	{ 0x080B89F2, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080B8A10, THUMB_MOVS, 2, 0, 0x13, 0x50 },   /* his battle sprite: BN4's list 2 0x13, the moved Navi's 0x50 in BN6 (sparkman's) */
	{ 0x080B8B98, THUMB_MOVS, 0, 0, 0x10, 0xAE },   /* the chip's Navi's type 0x10 (the first kind): moved, the dispatch's 0xae */
	{ 0x080B8BA8, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber sparkmanchip_numbers[] = {
	{ 0x080B8B90, 0x04050301, 0x04050301 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, as 0x04050601 and 0x0405FF01): BN6's own attacks pass the same (its pools at 0x080E4A44 and 0x08101400) */
};
static const XvType sparkmanchip_types[] = {
	{ 1, 0xAE, XV_TYPE_MOVED, 0x10 },   /* BN4's first-kind 0x10, moved, the dispatch's 0xae */
};
static const XvSoundCall sparkmanchip_sound_calls[] = {
	{ 0x080B8A52, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080B8AA6, 0x203 },   /* its sound 0xb9: BN4's song at the grown table's slot 0x203 */
	{ 0x080B8B2E, 0x20B },   /* its sound 0xba: BN4's song at the grown table's slot 0x20b */
};
static const XcSong sparkmanchip_songs[] = { { 0xB0, 0x1E2 }, { 0xB9, 0x203 }, { 0xBA, 0x20B } };

#define SPARKMANCHIP_CODE { .name = "SparkManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0xFC00), \
	.blocks = sparkmanchip_blocks, .nblocks = (int)(sizeof sparkmanchip_blocks / sizeof *sparkmanchip_blocks), \
	.data = sparkmanchip_data, .ndata = (int)(sizeof sparkmanchip_data / sizeof *sparkmanchip_data), \
	.calls = sparkmanchip_calls, .ncalls = (int)(sizeof sparkmanchip_calls / sizeof *sparkmanchip_calls), \
	.words = sparkmanchip_words, .nwords = (int)(sizeof sparkmanchip_words / sizeof *sparkmanchip_words), \
	.imms = sparkmanchip_imms, .nimms = (int)(sizeof sparkmanchip_imms / sizeof *sparkmanchip_imms), \
	.numbers = sparkmanchip_numbers, .nnumbers = (int)(sizeof sparkmanchip_numbers / sizeof *sparkmanchip_numbers), \
	.types = sparkmanchip_types, .ntypes = (int)(sizeof sparkmanchip_types / sizeof *sparkmanchip_types), \
	.sound_calls = sparkmanchip_sound_calls, .nsound_calls = (int)(sizeof sparkmanchip_sound_calls / sizeof *sparkmanchip_sound_calls) }
/* ---- AquaManChip: BN4's navi 0x7 (080BB133) as BN6's 0x87; its chips 251 (550), 252 (551), 253 (552) ---- */
/* its object, the fourth kind's 0x16 (080E3958-080E3A98), not moved: BN6's Navi object in its place */
/* the chip's Navi, the first kind's 0x1a (080BAF88-080BB158), which his spawner (080BB132) spawns: moved */
/* his battle sprite 2:0xb (080BAFB4): aquaman's, list 2's 0x4a (seat 10) */
/* its sprite 4:0x10 (080D3494): BN6's 4:0x88, copied */
/* its effect 0x15: 0xcb, as MokoRus moved it */
/* its effect 0x15's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x15: BN6's 0xcb, moved (no effect of BN6's draws its sprite's bytes) */
/* its sound 0xa0 (080D352C): BN4's song copied into the grown song table's slot 0x209, on BN4's player 29 */
/* its sound 0xa1 (080D361C): BN4's song copied into the grown song table's slot 0x20c, on BN4's player 9 */
/* its sound 0xb0 (080BB03E): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its chip 253 is a dark chip of BN4's (row 552): a battle it is used in costs 20 max HP */

static const XvBlock aquamanchip_blocks[] = {
	{ 0x080BAF88, 0x080BB158, XC4_CODE + 0xD4D0, 0xDAC7D2C2u },
	{ 0x080D3468, 0x080D3748, XC4_CODE + 0xD6A0, 0xC85A01E3u },
};
static const XvData aquamanchip_data[] = {
	{ 0x080BAF9A, 0x080BAF9C, XV_RAW },
	{ 0x080BAF9C, 0x080BAFA0, XV_POOL },
	{ 0x080BAFA0, 0x080BAFAC, XV_TABLE },
	{ 0x080BB00E, 0x080BB010, XV_RAW },
	{ 0x080BB010, 0x080BB014, XV_POOL },
	{ 0x080BB014, 0x080BB024, XV_TABLE },
	{ 0x080BB096, 0x080BB098, XV_RAW },
	{ 0x080BB098, 0x080BB09C, XV_POOL },
	{ 0x080BB09C, 0x080BB0A4, XV_TABLE },
	{ 0x080D347A, 0x080D347C, XV_RAW },
	{ 0x080D347C, 0x080D3480, XV_POOL },
	{ 0x080D3480, 0x080D348C, XV_TABLE },
	{ 0x080D34E6, 0x080D34E8, XV_RAW },
	{ 0x080D34E8, 0x080D34EC, XV_POOL },
	{ 0x080D34EC, 0x080D3504, XV_TABLE },
	{ 0x080D35DE, 0x080D35E0, XV_RAW },
	{ 0x080D35E0, 0x080D35E4, XV_POOL },
	{ 0x080D35E4, 0x080D35F0, XV_TABLE },
	{ 0x080D3638, 0x080D363C, XV_POOL },
	{ 0x080D3688, 0x080D368C, XV_POOL },
	{ 0x080D36AE, 0x080D36B4, XV_RAW },
	{ 0x080D3744, 0x080D3748, XV_POOL },
};
static const XvPair aquamanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x0800BFF4, XC4_AI_OF_SIDE },   /* his user's keys by side at 0x080D359A, as in LaserMan's chip (IMMS) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CCF34, XN_BN4_CODE + 0x3108 },   /* windman's copy of BN4's 080CCF34 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CCF54, XN_BN4_CODE + 0x3128 },   /* windman's copy of BN4's 080CCF54 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvPair aquamanchip_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm aquamanchip_imms[] = {
	{ 0x080BAFB0, THUMB_MOVS, 2, 0, 0xB, 0x4A },   /* his battle sprite: BN4's list 2 0xb, the moved Navi's 0x4a in BN6 (aquaman's) */
	{ 0x080BB0CA, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080BB136, THUMB_MOVS, 0, 0, 0x1A, 0xAF },   /* the chip's Navi's type 0x1a (the first kind): moved, the dispatch's 0xaf */
	{ 0x080BB146, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D3490, THUMB_MOVS, 2, 0, 0x10, 0x88 },   /* its object's sprite: list 4 0x10 in BN4, 0x88 in BN6 (copied) */
	{ 0x080D354C, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D359E, THUMB_LDRH, 0, 0, 0x26, 0x2C },   /* AquaMan's button presses at +0x26, as in MetalMan's chip */
	{ 0x080D360A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D3654, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D36FE, THUMB_MOVS, 4, 0, 0x15, 0xCB },   /* its effect: 0x15 in BN4, 0xcb in BN6 (moved) */
	{ 0x080D3724, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber aquamanchip_numbers[] = {
	{ 0x080D3638, 0x04050201, 0x04050201 },   /* a collision region's spawn word (AquaMan's third kind 0x27's, 0x080D1B60, its r4 to 0x080CD7E2): BN6's own attacks pass the same to its twin (0x080CABAC's to 0x080C6BDA) */
	{ 0x080D3688, 0x04050201, 0x04050201 },   /* a collision region's spawn word (AquaMan's third kind 0x27's, 0x080D1B60, its r4 to 0x080CD7E2): BN6's own attacks pass the same to its twin (0x080CABAC's to 0x080C6BDA) */
};
static const XvType aquamanchip_types[] = {
	{ 3, 0x33, XV_TYPE_MOVED4, 0x33 },   /* BN4's third-kind 0x33, moved, the chips' page */
	{ 1, 0xAF, XV_TYPE_MOVED, 0x1A },   /* BN4's first-kind 0x1a, moved, the dispatch's 0xaf */
};
static const XvSprite aquamanchip_sprites[] = {
	{ 4, 0x10, 4, 0x88, XC4_ROOM_ROW(79), 0x3100 },   /* BN4's 4:0x10, the room's row 79 */
};
static const XvSoundCall aquamanchip_sound_calls[] = {
	{ 0x080D352C, 0x209 },   /* its sound 0xa0: BN4's song at the grown table's slot 0x209 */
	{ 0x080D361C, 0x20C },   /* its sound 0xa1: BN4's song at the grown table's slot 0x20c */
	{ 0x080BB03E, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong aquamanchip_songs[] = { { 0xA0, 0x209 }, { 0xA1, 0x20C }, { 0xB0, 0x1E2 } };

#define AQUAMANCHIP_CODE { .name = "AquaManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x10000), \
	.blocks = aquamanchip_blocks, .nblocks = (int)(sizeof aquamanchip_blocks / sizeof *aquamanchip_blocks), \
	.data = aquamanchip_data, .ndata = (int)(sizeof aquamanchip_data / sizeof *aquamanchip_data), \
	.calls = aquamanchip_calls, .ncalls = (int)(sizeof aquamanchip_calls / sizeof *aquamanchip_calls), \
	.words = aquamanchip_words, .nwords = (int)(sizeof aquamanchip_words / sizeof *aquamanchip_words), \
	.imms = aquamanchip_imms, .nimms = (int)(sizeof aquamanchip_imms / sizeof *aquamanchip_imms), \
	.numbers = aquamanchip_numbers, .nnumbers = (int)(sizeof aquamanchip_numbers / sizeof *aquamanchip_numbers), \
	.types = aquamanchip_types, .ntypes = (int)(sizeof aquamanchip_types / sizeof *aquamanchip_types), \
	.sound_calls = aquamanchip_sound_calls, .nsound_calls = (int)(sizeof aquamanchip_sound_calls / sizeof *aquamanchip_sound_calls), \
	.sprites = aquamanchip_sprites, .nsprites = (int)(sizeof aquamanchip_sprites / sizeof *aquamanchip_sprites) }
/* ---- SearchManChip: BN4's navi 0x20 (080C37D5) as BN6's 0xa0; its chips 230 (547), 231 (548), 232 (549) ---- */
/* its object serves 6 Navis by a table of their spawners: its chips' third parameter 0x0, 080C37D4 */
/* its object, the fourth kind's 0x42 (080E6A18-080E6B44), not moved: BN6's Navi object in its place */
/* its object waits ('0x1e', '0x1e') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit steps MegaMan in at once (MetalMan's object waits 0x1E out of its state 0 as BN6's, calls the Navi the frame after, and on the frame his word is clear goes to its state 8, which steps MegaMan in and waits 0x1E before it ends (0x080E6AF8): BN6's state 0xC's work, with no wait of BN6's state 8 before it) */
/* his spawner (080C37D4) takes his panel as a halfword in r1 and his side in r3, which BN6's Navi object hands apart and not: the unit's entry a wrapper that joins the one and loads the other (R3_SIDE_XY) */
/* the chip's Navi, the first kind's 0x31 (080C355C-080C37F4), which his spawner (080C37D4) spawns: moved */
/* its fourth-kind 0x43 (080E6B44-080E6D74): no BN6 type of its body, moved with him */
/* his battle sprite 2:0x4 (080C3584): searchman's, list 2's 0x43 (seat 3) */
/* its sprite 4:0x22: list 4 0x8b, as CircGun copied it */
/* its sprite 4:0x22 (080E6B6C): BN6's 4:0x8b, copied */
/* its sound 0xb0 (080C3622): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xbb (080C3702): BN4's song copied into the grown song table's slot 0x283, on BN4's player 14 */
/* its sound 0x128 (080E6C0C): BN4's song copied into the grown song table's slot 0x20d, on BN4's player 8 */
/* its sound 0x12f (080E6CDC): BN4's song copied into the grown song table's slot 0x20e, on BN4's player 8 */
/* its chip 232 is a dark chip of BN4's (row 549): a battle it is used in costs 20 max HP */

static const XvBlock searchmanchip_blocks[] = {
	{ 0x080C355C, 0x080C37F4, XC4_CODE + 0xD980, 0x1C380D70u },
	{ 0x080E6B44, 0x080E6D74, XC4_CODE + 0xDC20, 0xB5DDCD29u },
	{ 0x0800C09A, 0x0800C0A6, XC4_CODE + 0xDE52, 0xEE9C0802u },
};
static const XvData searchmanchip_data[] = {
	{ 0x080C356A, 0x080C356C, XV_RAW },
	{ 0x080C356C, 0x080C3578, XV_TABLE },
	{ 0x080C3578, 0x080C357C, XV_POOL },
	{ 0x080C35CA, 0x080C35CC, XV_RAW },
	{ 0x080C35CC, 0x080C35D0, XV_POOL },
	{ 0x080C35E6, 0x080C35E8, XV_RAW },
	{ 0x080C35E8, 0x080C35F4, XV_TABLE },
	{ 0x080C35F4, 0x080C35F8, XV_POOL },
	{ 0x080C3606, 0x080C3608, XV_RAW },
	{ 0x080C3608, 0x080C360C, XV_POOL },
	{ 0x080C360C, 0x080C3614, XV_TABLE },
	{ 0x080C36AC, 0x080C36B0, XV_POOL },
	{ 0x080C36B0, 0x080C36BC, XV_TABLE },
	{ 0x080C37F2, 0x080C37F4, XV_RAW },
	{ 0x080E6B52, 0x080E6B54, XV_RAW },
	{ 0x080E6B54, 0x080E6B58, XV_POOL },
	{ 0x080E6B58, 0x080E6B64, XV_TABLE },
	{ 0x080E6BC8, 0x080E6BCC, XV_POOL },
	{ 0x080E6BE8, 0x080E6BEC, XV_POOL },
	{ 0x080E6BEC, 0x080E6BF8, XV_TABLE },
	{ 0x080E6C76, 0x080E6C78, XV_RAW },
	{ 0x080E6D72, 0x080E6D74, XV_RAW },
};
static const XvPair searchmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800A1E4, 0x0800D190 },   /* search, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x0800BFF4, 0x08010022 },   /* project:project:chips, DIFF (audited) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080406A4, XC_STUBS },   /* flag 0x1187 before his aim input at 0x080E6C96 and 0x080E6CF6, clear as in MetalMan's chip */
	{ 0x080D8854, XN_BN4_CODE + 0x62B4 },   /* searchman's copy of BN4's 080D8854 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
};
static const XvPair searchmanchip_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm searchmanchip_imms[] = {
	{ 0x080C3582, THUMB_MOVS, 2, 0, 0x4, 0x43 },   /* his battle sprite: BN4's list 2 0x4, the moved Navi's 0x43 in BN6 (searchman's) */
	{ 0x080C37D8, THUMB_MOVS, 0, 0, 0x31, 0xB0 },   /* the chip's Navi's type 0x31 (the first kind): moved, the dispatch's 0xb0 */
	{ 0x080E6B68, THUMB_MOVS, 2, 0, 0x22, 0x8B },   /* its object's sprite: list 4 0x22 in BN4, 0x8b in BN6 (copied) */
	{ 0x080E6BA4, THUMB_MOVS, 2, 0, 0x26, 0x2C },   /* SearchMan's sight keeps the address of the user's key presses (0x080E6D18), as MetalMan's +0x26 */
	{ 0x080E6D60, THUMB_MOVS, 0, 0, 0x43, 0xAC },   /* its object's type 0x43: moved, the dispatch's 0xac */
};
static const XvType searchmanchip_types[] = {
	{ 4, 0xAC, XV_TYPE_MOVED, 0x43 },   /* BN4's fourth-kind 0x43, moved, the dispatch's 0xac */
	{ 1, 0xB0, XV_TYPE_MOVED, 0x31 },   /* BN4's first-kind 0x31, moved, the dispatch's 0xb0 */
};
static const XvSoundCall searchmanchip_sound_calls[] = {
	{ 0x080C3622, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080C3702, 0x283 },   /* its sound 0xbb: BN4's song at the grown table's slot 0x283 */
	{ 0x080E6C0C, 0x20D },   /* its sound 0x128: BN4's song at the grown table's slot 0x20d */
	{ 0x080E6CDC, 0x20E },   /* its sound 0x12f: BN4's song at the grown table's slot 0x20e */
};
static const XcSong searchmanchip_songs[] = { { 0xB0, 0x1E2 }, { 0xBB, 0x283 }, { 0x128, 0x20D }, { 0x12F, 0x20E } };

#define SEARCHMANCHIP_CODE { .name = "SearchManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x10400), \
	.blocks = searchmanchip_blocks, .nblocks = (int)(sizeof searchmanchip_blocks / sizeof *searchmanchip_blocks), \
	.data = searchmanchip_data, .ndata = (int)(sizeof searchmanchip_data / sizeof *searchmanchip_data), \
	.calls = searchmanchip_calls, .ncalls = (int)(sizeof searchmanchip_calls / sizeof *searchmanchip_calls), \
	.words = searchmanchip_words, .nwords = (int)(sizeof searchmanchip_words / sizeof *searchmanchip_words), \
	.imms = searchmanchip_imms, .nimms = (int)(sizeof searchmanchip_imms / sizeof *searchmanchip_imms), \
	.types = searchmanchip_types, .ntypes = (int)(sizeof searchmanchip_types / sizeof *searchmanchip_types), \
	.sound_calls = searchmanchip_sound_calls, .nsound_calls = (int)(sizeof searchmanchip_sound_calls / sizeof *searchmanchip_sound_calls) }
/* ---- FireManChip: BN4's navi 0x4 (080B9483) as BN6's 0x84; its chips 233 (544), 234 (545), 235 (546) ---- */
/* its object, the fourth kind's 0xf (080E30BC-080E31E8), not moved: BN6's Navi object in its place */
/* the chip's Navi, the first kind's 0x12 (080B92A2-080B94E4), which his spawner (080B9482) spawns: moved */
/* its third-kind 0x9: Elem's copy, the dispatch's 0x9, shared (its spawner copied) */
/* his battle sprite 2:0x5 (080B92CC): fireman's, list 2's 0x44 (seat 4) */
/* its sound 0xa8 (080B9436): BN4's song copied into the grown song table's slot 0x285, on BN4's player 9 */
/* its sound 0xb0 (080B9380): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its chip 235 is a dark chip of BN4's (row 546): a battle it is used in costs 20 max HP */

static const XvBlock firemanchip_blocks[] = {
	{ 0x080B9298, 0x080B94E4, XC4_CODE + 0xDE60, 0xB1CF1841u },
	{ 0x080CE49C, 0x080CE4D0, XC4_CODE + 0xE0B0, 0xD528564Du },
};
static const XvData firemanchip_data[] = {
	{ 0x080B9298, 0x080B929C, XV_POOL },
	{ 0x080B929C, 0x080B92A2, XV_RAW },
	{ 0x080B92B4, 0x080B92B8, XV_POOL },
	{ 0x080B92B8, 0x080B92C4, XV_TABLE },
	{ 0x080B932E, 0x080B9330, XV_RAW },
	{ 0x080B9330, 0x080B9334, XV_POOL },
	{ 0x080B9334, 0x080B9344, XV_TABLE },
	{ 0x080B944C, 0x080B9454, XV_POOL },
	{ 0x080B94DA, 0x080B94DC, XV_RAW },
	{ 0x080B94DC, 0x080B94E4, XV_POOL },
};
static const XvPair firemanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x0800BFF4, XC4_AI_OF_SIDE },   /* his user's keys by side, read as in LaserMan's chip (IMMS) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080406A4, XC_STUBS },   /* flag 0x1187 before his command at 0x080B9346 and 0x080B93A6, clear as in MetalMan's chip */
	{ 0x080CC5F4, XN_BN4_CODE + 0x47CC },   /* fireman's copy of BN4's 080CC5F4 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CC614, XN_BN4_CODE + 0x47EC },   /* fireman's copy of BN4's 080CC614 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
};
static const XvPair firemanchip_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
};
static const XvImm firemanchip_imms[] = {
	{ 0x080B92C8, THUMB_MOVS, 2, 0, 0x5, 0x44 },   /* his battle sprite: BN4's list 2 0x5, the moved Navi's 0x44 in BN6 (fireman's) */
	{ 0x080B9306, THUMB_MOVS, 0, 0, 0x8, 0xD9 },   /* FireMan's companion at 0x080B930E, sprite list 4 number 8 (r4 0x010810). The moved FireMan's sprite 4:0xD9 in the chips' room, src/emu/xnavi_bn4.c fireman_sprites */
	{ 0x080B9352, THUMB_LDRH, 1, 0, 0x24, 0x2A },   /* FireMan's command while appearing, the user's held keys as in MetalMan's chip */
	{ 0x080B93B2, THUMB_LDRH, 1, 0, 0x24, 0x2A },   /* FireMan's command during the attack, the same held keys */
	{ 0x080B9486, THUMB_MOVS, 0, 0, 0x12, 0xB1 },   /* the chip's Navi's type 0x12 (the first kind): moved, the dispatch's 0xb1 */
	{ 0x080B9496, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE4B0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE4BC, THUMB_STRB, 7, 0, 0xE, 0xF },   /* the flame's spawner (SHARED3's 0x09, FireSoul's copy): the object it spawned: palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element, which BN4's +0x17 store before it set) */
};
static const XvType firemanchip_types[] = {
	{ 1, 0xB1, XV_TYPE_MOVED, 0x12 },   /* BN4's first-kind 0x12, moved, the dispatch's 0xb1 */
	{ 3, 0x09, XV_TYPE_SHARED4, 0x09 },   /* BN4's third-kind 0x9, Elem's copy */
};
static const XvSoundCall firemanchip_sound_calls[] = {
	{ 0x080B9436, 0x285 },   /* its sound 0xa8: BN4's song at the grown table's slot 0x285 */
	{ 0x080B9380, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong firemanchip_songs[] = { { 0xA8, 0x285 }, { 0xB0, 0x1E2 } };

#define FIREMANCHIP_CODE { .name = "FireManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x10800), \
	.blocks = firemanchip_blocks, .nblocks = (int)(sizeof firemanchip_blocks / sizeof *firemanchip_blocks), \
	.data = firemanchip_data, .ndata = (int)(sizeof firemanchip_data / sizeof *firemanchip_data), \
	.calls = firemanchip_calls, .ncalls = (int)(sizeof firemanchip_calls / sizeof *firemanchip_calls), \
	.words = firemanchip_words, .nwords = (int)(sizeof firemanchip_words / sizeof *firemanchip_words), \
	.imms = firemanchip_imms, .nimms = (int)(sizeof firemanchip_imms / sizeof *firemanchip_imms), \
	.types = firemanchip_types, .ntypes = (int)(sizeof firemanchip_types / sizeof *firemanchip_types), \
	.sound_calls = firemanchip_sound_calls, .nsound_calls = (int)(sizeof firemanchip_sound_calls / sizeof *firemanchip_sound_calls) }
/* ---- WindManChip: BN4's navi 0x21 (080C3F8F) as BN6's 0xa1; its chips 227 (541), 228 (542), 229 (543) ---- */
/* its object, the fourth kind's 0x46 (080E6E68-080E6F94), not moved: BN6's Navi object in its place */
/* its object waits ('0x1e', '0x3c', '0x1e') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (WindMan's state 8 (0x080E6F30) waits 0x3C before the step in, the other counts BN6's) */
/* the chip's Navi, the first kind's 0x34 (080C3DA8-080C3FB4), which his spawner (080C3F8E) spawns: moved */
/* his battle sprite 2:0x3 (080C3DD4): windman's, list 2's 0x42 (seat 2) */
/* its sprite 4:0x2f (080DAC90): BN6's 4:0x87, copied */
/* its sound 0xb0 (080C3E62): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0x126 (080DACEC): BN4's song copied into the grown song table's slot 0x303, on BN4's player 16 */
/* its chip 229 is a dark chip of BN4's (row 543): a battle it is used in costs 20 max HP */

static const XvBlock windmanchip_blocks[] = {
	{ 0x080C3DA8, 0x080C3FB4, XC4_CODE + 0xE0F0, 0x9D7BF0EBu },
	{ 0x080DAC54, 0x080DAF54, XC4_CODE + 0xE300, 0x186CA380u },
	{ 0x080DAF54, 0x080DAFBC, XC4_CODE + 0xE600, 0xB62B0212u },
};
static const XvData windmanchip_data[] = {
	{ 0x080C3DBA, 0x080C3DBC, XV_RAW },
	{ 0x080C3DBC, 0x080C3DC0, XV_POOL },
	{ 0x080C3DC0, 0x080C3DCC, XV_TABLE },
	{ 0x080C3E38, 0x080C3E3C, XV_POOL },
	{ 0x080C3E3C, 0x080C3E4C, XV_TABLE },
	{ 0x080C3EB4, 0x080C3EB8, XV_POOL },
	{ 0x080C3EB8, 0x080C3EC8, XV_TABLE },
	{ 0x080DAC66, 0x080DAC68, XV_RAW },
	{ 0x080DAC68, 0x080DAC6C, XV_POOL },
	{ 0x080DAC6C, 0x080DAC78, XV_TABLE },
	{ 0x080DAD3A, 0x080DAD4C, XV_RAW },
	{ 0x080DAD5A, 0x080DAD5C, XV_RAW },
	{ 0x080DAD5C, 0x080DAD60, XV_POOL },
	{ 0x080DAD60, 0x080DAD70, XV_TABLE },
	{ 0x080DAF4E, 0x080DAF50, XV_RAW },
	{ 0x080DAF50, 0x080DAF54, XV_POOL },
	{ 0x080DAF84, 0x080DAF88, XV_POOL },
	{ 0x080DAFB0, 0x080DAFBC, XV_RAW },
};
static const XvPair windmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CCF34, XN_BN4_CODE + 0x3108 },   /* windman's copy of BN4's 080CCF34 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CCF54, XN_BN4_CODE + 0x3128 },   /* windman's copy of BN4's 080CCF54 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
};
static const XvPair windmanchip_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm windmanchip_imms[] = {
	{ 0x080C3DD0, THUMB_MOVS, 2, 0, 0x3, 0x42 },   /* his battle sprite: BN4's list 2 0x3, the moved Navi's 0x42 in BN6 (windman's) */
	{ 0x080C3F16, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080C3F92, THUMB_MOVS, 0, 0, 0x34, 0xB2 },   /* the chip's Navi's type 0x34 (the first kind): moved, the dispatch's 0xb2 */
	{ 0x080C3FA2, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DAC8E, THUMB_MOVS, 2, 0, 0x2F, 0x87 },   /* its object's sprite: list 4 0x2f in BN4, 0x87 in BN6 (copied) */
	{ 0x080DAD08, THUMB_LDR, 0, 2, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DAEFC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DAF24, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080DAF26, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080DAF40, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DAF70, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DAF98, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType windmanchip_types[] = {
	{ 3, 0x6B, XV_TYPE_MOVED4, 0x6B },   /* BN4's third-kind 0x6b, moved, the chips' page */
	{ 3, 0x6C, XV_TYPE_MOVED4, 0x6C },   /* BN4's third-kind 0x6c, moved, the chips' page */
	{ 1, 0xB2, XV_TYPE_MOVED, 0x34 },   /* BN4's first-kind 0x34, moved, the dispatch's 0xb2 */
};
static const XvSprite windmanchip_sprites[] = {
	{ 4, 0x2F, 4, 0x87, XC4_ROOM_ROW(80), 0xA00 },   /* BN4's 4:0x2f, the room's row 80 */
};
static const XvSoundCall windmanchip_sound_calls[] = {
	{ 0x080C3E62, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080DACEC, 0x303 },   /* its sound 0x126: BN4's song at the grown table's slot 0x303 */
};
static const XcSong windmanchip_songs[] = { { 0xB0, 0x1E2 }, { 0x126, 0x303 } };

#define WINDMANCHIP_CODE { .name = "WindManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x10C00), \
	.blocks = windmanchip_blocks, .nblocks = (int)(sizeof windmanchip_blocks / sizeof *windmanchip_blocks), \
	.data = windmanchip_data, .ndata = (int)(sizeof windmanchip_data / sizeof *windmanchip_data), \
	.calls = windmanchip_calls, .ncalls = (int)(sizeof windmanchip_calls / sizeof *windmanchip_calls), \
	.words = windmanchip_words, .nwords = (int)(sizeof windmanchip_words / sizeof *windmanchip_words), \
	.imms = windmanchip_imms, .nimms = (int)(sizeof windmanchip_imms / sizeof *windmanchip_imms), \
	.types = windmanchip_types, .ntypes = (int)(sizeof windmanchip_types / sizeof *windmanchip_types), \
	.sound_calls = windmanchip_sound_calls, .nsound_calls = (int)(sizeof windmanchip_sound_calls / sizeof *windmanchip_sound_calls), \
	.sprites = windmanchip_sprites, .nsprites = (int)(sizeof windmanchip_sprites / sizeof *windmanchip_sprites) }
/* ---- JunkManChip: BN4's navi 0x40 (080C97EF) as BN6's 0xc0; its chips 248 (703), 249 (704), 250 (705) ---- */
/* its object serves 6 Navis by a table of their spawners: its chips' third parameter 0x14, 080C97EE */
/* its object, the fourth kind's 0x42 (080E6A18-080E6B44), not moved: BN6's Navi object in its place */
/* its object waits ('0x1e', '0x1e') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit steps MegaMan in at once (MetalMan's object waits 0x1E out of its state 0 as BN6's, calls the Navi the frame after, and on the frame his word is clear goes to its state 8, which steps MegaMan in and waits 0x1E before it ends (0x080E6AF8): BN6's state 0xC's work, with no wait of BN6's state 8 before it) */
/* his spawner (080C97EE) takes his panel as a halfword in r1 and his side in r3, which BN6's Navi object hands apart and not: the unit's entry a wrapper that joins the one and loads the other (R3_SIDE_XY) */
/* the chip's Navi, the first kind's 0x48 (080C95E8-080C980C), which his spawner (080C97EE) spawns: moved */
/* its fourth-kind 0x73 (080EA13C-080EA2BC): no BN6 type of its body, moved with him */
/* his battle sprite 2:0xa (080C9610): junkman's, list 2's 0x49 (seat 9) */
/* its sound 0xb0 (080C96AE): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its chip 250 is a dark chip of BN4's (row 705): a battle it is used in costs 20 max HP */

static const XvBlock junkmanchip_blocks[] = {
	{ 0x080C95E8, 0x080C980C, XC4_CODE + 0xE670, 0x939B4A44u },
	{ 0x080EA13C, 0x080EA2BC, XC4_CODE + 0xE8A0, 0xFB8A8D1Au },
	{ 0x0800B3E8, 0x0800B422, XC4_CODE + 0xEA20, 0x1AC775A7u },
	{ 0x080DEF1A, 0x080DEFE8, XC4_CODE + 0xEA62, 0x49EDFC6Du },
};
static const XvData junkmanchip_data[] = {
	{ 0x080C95F6, 0x080C95F8, XV_RAW },
	{ 0x080C95F8, 0x080C9604, XV_TABLE },
	{ 0x080C9604, 0x080C9608, XV_POOL },
	{ 0x080C9656, 0x080C9658, XV_RAW },
	{ 0x080C9658, 0x080C965C, XV_POOL },
	{ 0x080C9672, 0x080C9674, XV_RAW },
	{ 0x080C9674, 0x080C9680, XV_TABLE },
	{ 0x080C9680, 0x080C9684, XV_POOL },
	{ 0x080C9692, 0x080C9694, XV_RAW },
	{ 0x080C9694, 0x080C9698, XV_POOL },
	{ 0x080C9698, 0x080C96A0, XV_TABLE },
	{ 0x080C9738, 0x080C973C, XV_POOL },
	{ 0x080C973C, 0x080C9744, XV_TABLE },
	{ 0x080EA14A, 0x080EA14C, XV_RAW },
	{ 0x080EA14C, 0x080EA150, XV_POOL },
	{ 0x080EA150, 0x080EA15C, XV_TABLE },
	{ 0x080EA20A, 0x080EA20C, XV_RAW },
	{ 0x080EA20C, 0x080EA210, XV_POOL },
	{ 0x080EA210, 0x080EA218, XV_TABLE },
	{ 0x080EA2BA, 0x080EA2BC, XV_RAW },
	{ 0x080DEFDC, 0x080DEFE0, XV_POOL },
	{ 0x080DEFE0, 0x080DEFE8, XV_RAW },
};
static const XvPair junkmanchip_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800B2C2, 0x0800F6AC },   /* the obstacle thrown towards r2,r3, its power r6. Both games set +0x1C, +0x1D and +0x2C and the side's struck bit (0x400 or 0x800). BN6 keeps the delay in r4 (30 to 170 frames) at +0x1E as a byte where BN4 uses a halfword at +0x28, AIMED (audited) */
	{ 0x0800B2DC, 0x0800F6C6 },   /* search, SAME */
	{ 0x0800B950, 0x0800FCFC },   /* search, SAME */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
};
static const XvPair junkmanchip_words[] = {
};
static const XvImm junkmanchip_imms[] = {
	{ 0x0800B3EE, THUMB_ADDS, 1, 0, 0x68, 0xA0 },   /* JunkMan's check for remaining obstacles uses the same battle-state slots */
	{ 0x080C960E, THUMB_MOVS, 2, 0, 0xA, 0x49 },   /* his battle sprite: BN4's list 2 0xa, the moved Navi's 0x49 in BN6 (junkman's) */
	{ 0x080C97F2, THUMB_MOVS, 0, 0, 0x48, 0xB3 },   /* the chip's Navi's type 0x48 (the first kind): moved, the dispatch's 0xb3 */
	{ 0x080EA162, THUMB_ADDS, 0, 0, 0x68, 0xA0 },   /* JunkMan's obstacles by side, BN4_BATTLE_OBSTACLES to BN6_BATTLE_OBSTACLES */
	{ 0x080EA298, THUMB_MOVS, 0, 0, 0x73, 0xAD },   /* its object's type 0x73: moved, the dispatch's 0xad */
	{ 0x080EA2A8, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType junkmanchip_types[] = {
	{ 4, 0xAD, XV_TYPE_MOVED, 0x73 },   /* BN4's fourth-kind 0x73, moved, the dispatch's 0xad */
	{ 1, 0xB3, XV_TYPE_MOVED, 0x48 },   /* BN4's first-kind 0x48, moved, the dispatch's 0xb3 */
};
static const XvSoundCall junkmanchip_sound_calls[] = {
	{ 0x080C96AE, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
};
static const XcSong junkmanchip_songs[] = { { 0xB0, 0x1E2 } };

#define JUNKMANCHIP_CODE { .name = "JunkManChip (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x11000), \
	.blocks = junkmanchip_blocks, .nblocks = (int)(sizeof junkmanchip_blocks / sizeof *junkmanchip_blocks), \
	.data = junkmanchip_data, .ndata = (int)(sizeof junkmanchip_data / sizeof *junkmanchip_data), \
	.calls = junkmanchip_calls, .ncalls = (int)(sizeof junkmanchip_calls / sizeof *junkmanchip_calls), \
	.words = junkmanchip_words, .nwords = (int)(sizeof junkmanchip_words / sizeof *junkmanchip_words), \
	.imms = junkmanchip_imms, .nimms = (int)(sizeof junkmanchip_imms / sizeof *junkmanchip_imms), \
	.types = junkmanchip_types, .ntypes = (int)(sizeof junkmanchip_types / sizeof *junkmanchip_types), \
	.sound_calls = junkmanchip_sound_calls, .nsound_calls = (int)(sizeof junkmanchip_sound_calls / sizeof *junkmanchip_sound_calls) }
/* ---- PDriver: BN4's support 0x3e (080E9CD5) as BN6's 0xbe; its chips 345 (623) ---- */
/* its fourth-kind 0x6f (080E9C30-080E9DDC), which its routine (080E9CD4) spawns: moved */
/* its sprite 3:0x46 (080E0344): BN6's 3:0x92, copied */
/* its sprite 3:0x4a (080E04D0): BN6's 3:0x93, copied */
/* its sound 0x161 (080E03BC): BN4's song copied into the grown song table's slot 0x294, on BN4's player 25 */
/* its sound 0x162 (080E054C): BN4's song copied into the grown song table's slot 0x295, on BN4's player 3 */
/* its chip 345 (id 623) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock pdriver_blocks[] = {
	{ 0x080E9C30, 0x080E9DDC, XC4_CODE + 0xEB30, 0x68F6A514u },
	{ 0x080E0318, 0x080E04A4, XC4_CODE + 0xECE0, 0x6CC03000u },
	{ 0x080E04A4, 0x080E05F8, XC4_CODE + 0xEE70, 0x35BA75BDu },
	{ 0x08014446, 0x0801447A, XC4_CODE + 0xEFD2, 0x6AADAE25u },
};
static const XvData pdriver_data[] = {
	{ 0x080E9C3E, 0x080E9C40, XV_RAW },
	{ 0x080E9C40, 0x080E9C44, XV_POOL },
	{ 0x080E9C44, 0x080E9C50, XV_TABLE },
	{ 0x080E9C5E, 0x080E9C60, XV_RAW },
	{ 0x080E9C60, 0x080E9C64, XV_POOL },
	{ 0x080E9C64, 0x080E9C74, XV_TABLE },
	{ 0x080E9D34, 0x080E9D38, XV_POOL },
	{ 0x080E9D38, 0x080E9D40, XV_RAW },
	{ 0x080E9DD8, 0x080E9DDC, XV_POOL },
	{ 0x080E032A, 0x080E032C, XV_RAW },
	{ 0x080E032C, 0x080E0330, XV_POOL },
	{ 0x080E0330, 0x080E033C, XV_TABLE },
	{ 0x080E0398, 0x080E039C, XV_POOL },
	{ 0x080E039C, 0x080E03AC, XV_TABLE },
	{ 0x080E04B6, 0x080E04B8, XV_RAW },
	{ 0x080E04B8, 0x080E04BC, XV_POOL },
	{ 0x080E04BC, 0x080E04C8, XV_TABLE },
	{ 0x080E0552, 0x080E0554, XV_RAW },
	{ 0x080E0554, 0x080E0558, XV_POOL },
	{ 0x080E0558, 0x080E0560, XV_TABLE },
	{ 0x080E05CC, 0x080E05D0, XV_POOL },
	{ 0x080E05F6, 0x080E05F8, XV_RAW },
};
static const XvPair pdriver_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
};
static const XvPair pdriver_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm pdriver_imms[] = {
	{ 0x080E0340, THUMB_MOVS, 2, 0, 0x46, 0x92 },   /* its object's sprite: list 3 0x46 in BN4, 0x92 in BN6 (copied) */
	{ 0x080E0426, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E048C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E04CC, THUMB_MOVS, 2, 0, 0x4A, 0x93 },   /* its object's sprite: list 3 0x4a in BN4, 0x93 in BN6 (copied) */
	{ 0x080E05B0, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E05E4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E9C90, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E9CAC, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E9CD8, THUMB_MOVS, 0, 0, 0x6F, 0xAE },   /* its object's type 0x6f: moved, the dispatch's 0xae */
	{ 0x080E9CE8, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType pdriver_types[] = {
	{ 3, 0x99, XV_TYPE_MOVED4, 0x99 },   /* BN4's third-kind 0x99, moved, the chips' page */
	{ 3, 0x9A, XV_TYPE_MOVED4, 0x9A },   /* BN4's third-kind 0x9a, moved, the chips' page */
	{ 4, 0xAE, XV_TYPE_MOVED, 0x6F },   /* BN4's fourth-kind 0x6f, moved, the dispatch's 0xae */
};
static const XvSprite pdriver_sprites[] = {
	{ 3, 0x46, 3, 0x92, XC4_ROOM_ROW(81), 0x800 },   /* BN4's 3:0x46, the room's row 81 */
	{ 3, 0x4A, 3, 0x93, XC4_ROOM_ROW(82), 0xE00 },   /* BN4's 3:0x4a, the room's row 82 */
};
static const XvSoundCall pdriver_sound_calls[] = {
	{ 0x080E03BC, 0x294 },   /* its sound 0x161: BN4's song at the grown table's slot 0x294 */
	{ 0x080E054C, 0x295 },   /* its sound 0x162: BN4's song at the grown table's slot 0x295 */
};
static const XcSong pdriver_songs[] = { { 0x161, 0x294 }, { 0x162, 0x295 } };

#define PDRIVER_CODE { .name = "PDriver (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x11400), \
	.blocks = pdriver_blocks, .nblocks = (int)(sizeof pdriver_blocks / sizeof *pdriver_blocks), \
	.data = pdriver_data, .ndata = (int)(sizeof pdriver_data / sizeof *pdriver_data), \
	.calls = pdriver_calls, .ncalls = (int)(sizeof pdriver_calls / sizeof *pdriver_calls), \
	.words = pdriver_words, .nwords = (int)(sizeof pdriver_words / sizeof *pdriver_words), \
	.imms = pdriver_imms, .nimms = (int)(sizeof pdriver_imms / sizeof *pdriver_imms), \
	.types = pdriver_types, .ntypes = (int)(sizeof pdriver_types / sizeof *pdriver_types), \
	.sound_calls = pdriver_sound_calls, .nsound_calls = (int)(sizeof pdriver_sound_calls / sizeof *pdriver_sound_calls), \
	.sprites = pdriver_sprites, .nsprites = (int)(sizeof pdriver_sprites / sizeof *pdriver_sprites) }
/* ---- PopUp: BN4's support 0x1e (080E64DB) as BN6's 0x9e; its chips 134 (664) ---- */
/* its fourth-kind 0x3d (080E6470-080E64FC), which its routine (080E64DA) spawns: moved */
/* the user's temporary body (first kind 0x5d, 080CCF5C-080CD180) at 080CD14E */
/* 080CCFA6 loads the user's body by the native sprite lookup (BODY_AIMS) */
/* SearchMan's hide marker 3:0x2d loaded at 4:0xda even with a different battle Navi */
/* its sound 0x109 (080CD13E): BN4's song copied into the grown song table's slot 0x20f, on BN4's player 28 */
/* its sound 0x15c (080CD08E): BN4's song copied into the grown song table's slot 0x260, on BN4's player 29 */

static const XvBlock popup_blocks[] = {
	{ 0x080E6470, 0x080E64FC, XC4_CODE + 0xF010, 0xA91B782Du },
	{ 0x080CCF5C, 0x080CD180, XC4_CODE + 0xF0A0, 0xF87D0216u },
	{ 0x08014446, 0x0801447A, XC4_CODE + 0xF2D2, 0x6AADAE25u },
};
static const XvData popup_data[] = {
	{ 0x080E647E, 0x080E6480, XV_RAW },
	{ 0x080E6480, 0x080E6484, XV_POOL },
	{ 0x080E6484, 0x080E6490, XV_TABLE },
	{ 0x080E649E, 0x080E64A0, XV_RAW },
	{ 0x080E64A0, 0x080E64A4, XV_POOL },
	{ 0x080E64A4, 0x080E64B4, XV_TABLE },
	{ 0x080CCF6A, 0x080CCF6C, XV_RAW },
	{ 0x080CCF6C, 0x080CCF70, XV_POOL },
	{ 0x080CCF70, 0x080CCF7C, XV_TABLE },
	{ 0x080CD030, 0x080CD034, XV_POOL },
	{ 0x080CD034, 0x080CD03C, XV_TABLE },
	{ 0x080CD04A, 0x080CD04C, XV_RAW },
	{ 0x080CD04C, 0x080CD050, XV_POOL },
	{ 0x080CD050, 0x080CD058, XV_TABLE },
};
static const XvPair popup_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E1C, 0x08002DB0 },   /* search, SAME */
	{ 0x08002E44, 0x08002DD8 },   /* search, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08007EFA, 0x0800A9EC },   /* search, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B5DA, XC4_BODY_REMOVE },   /* remove that decoration by the player's kind and number */
	{ 0x0800B812, XC4_BODY_ADD },   /* add the decoration for the native form, its address to the word at r7 */
	{ 0x0800B90A, 0x0800FC9E },   /* the native sprite's list and index from Navi and form as in BN6's 0x080C26BA, AIMED (audited) */
	{ 0x0800BFFE, 0x0801002C },   /* its player's palette as in BN6's 0x080C26E6, AIMED (audited) */
	{ 0x0800C126, 0x080101AE },   /* project:project:searchman, LAYOUT */
	{ 0x0800C13C, 0x080101C4 },   /* project:project:searchman, LAYOUT */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x080E2D56, 0x080E268E },   /* hide the original player (BN6's 0x080C276C), AIMED (audited) */
	{ 0x080E2DCC, 0x080E2718 },   /* restore the original player (BN6's 0x080C27AC), AIMED (audited) */
};
static const XvPair popup_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
};
static const XvImm popup_imms[] = {
	{ 0x080CCF8E, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* PopUp's user's Navi (BN6_NAVI_SIDE_NAVI) */
	{ 0x080CCF96, THUMB_MOVS, 1, 0, 0x24, 0x2C },   /* PopUp's user's form (BN6_NAVI_FORM) */
	{ 0x080CD152, THUMB_MOVS, 0, 0, 0x5D, 0xB4 },   /* the chip's Navi's type 0x5d (the first kind): moved, the dispatch's 0xb4 */
	{ 0x080CD170, THUMB_LSLS, 0, 0, 0x2, 0x4 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080CD172, THUMB_ADDS, 0, 0, 0x44, 0xD0 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080E64DE, THUMB_MOVS, 0, 0, 0x3D, 0xAF },   /* its object's type 0x3d: moved, the dispatch's 0xaf */
	{ 0x080E64EE, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType popup_types[] = {
	{ 4, 0xAF, XV_TYPE_MOVED, 0x3D },   /* BN4's fourth-kind 0x3d, moved, the dispatch's 0xaf */
	{ 1, 0xB4, XV_TYPE_MOVED, 0x5D },   /* BN4's first-kind 0x5d, moved, the dispatch's 0xb4 */
};
static const XvSprite popup_sprites[] = {
	{ 3, 0x2D, 4, 0xDA, XC4_ROOM_ROW(83), 0x500 },   /* BN4's 3:0x2d, the room's row 83 */
};
static const XvSoundCall popup_sound_calls[] = {
	{ 0x080CD13E, 0x20F },   /* its sound 0x109: BN4's song at the grown table's slot 0x20f */
	{ 0x080CD08E, 0x260 },   /* its sound 0x15c: BN4's song at the grown table's slot 0x260 */
};
static const XcSong popup_songs[] = { { 0x109, 0x20F }, { 0x15C, 0x260 } };

#define POPUP_CODE { .name = "PopUp (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x11800), \
	.blocks = popup_blocks, .nblocks = (int)(sizeof popup_blocks / sizeof *popup_blocks), \
	.data = popup_data, .ndata = (int)(sizeof popup_data / sizeof *popup_data), \
	.calls = popup_calls, .ncalls = (int)(sizeof popup_calls / sizeof *popup_calls), \
	.words = popup_words, .nwords = (int)(sizeof popup_words / sizeof *popup_words), \
	.imms = popup_imms, .nimms = (int)(sizeof popup_imms / sizeof *popup_imms), \
	.types = popup_types, .ntypes = (int)(sizeof popup_types / sizeof *popup_types), \
	.sound_calls = popup_sound_calls, .nsound_calls = (int)(sizeof popup_sound_calls / sizeof *popup_sound_calls), \
	.sprites = popup_sprites, .nsprites = (int)(sizeof popup_sprites / sizeof *popup_sprites) }
/* ---- BlakWeap: BN4's support 0x4b (080EAC77) as BN6's 0xcb; its chips 289 (602) ---- */
/* its fourth-kind 0x7e (080EABFC-080EAC98), which its routine (080EAC76) spawns: moved */
/* the user's temporary body (first kind 0x5a, 080CC93C-080CCACC) at 080CCA9C */
/* 080CC982 loads the user's body by the native sprite lookup (BODY_AIMS) */

static const XvBlock blakweap_blocks[] = {
	{ 0x080EABFC, 0x080EAC98, XC4_CODE + 0xF310, 0x29247113u },
	{ 0x080CC93C, 0x080CCACC, XC4_CODE + 0xF3B0, 0x8F1B48F8u },
};
static const XvData blakweap_data[] = {
	{ 0x080EAC0A, 0x080EAC0C, XV_RAW },
	{ 0x080EAC0C, 0x080EAC10, XV_POOL },
	{ 0x080EAC10, 0x080EAC1C, XV_TABLE },
	{ 0x080EAC2A, 0x080EAC2C, XV_RAW },
	{ 0x080EAC2C, 0x080EAC30, XV_POOL },
	{ 0x080EAC30, 0x080EAC40, XV_TABLE },
	{ 0x080CC94E, 0x080CC950, XV_RAW },
	{ 0x080CC950, 0x080CC954, XV_POOL },
	{ 0x080CC954, 0x080CC960, XV_TABLE },
	{ 0x080CCA00, 0x080CCA04, XV_POOL },
	{ 0x080CCA04, 0x080CCA0C, XV_TABLE },
	{ 0x080CCACA, 0x080CCACC, XV_RAW },
};
static const XvPair blakweap_calls[] = {
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B5DA, XC4_BODY_REMOVE },   /* remove that decoration by the player's kind and number */
	{ 0x0800B812, XC4_BODY_ADD },   /* add the decoration for the native form, its address to the word at r7 */
	{ 0x0800B90A, 0x0800FC9E },   /* the native sprite's list and index from Navi and form as in BN6's 0x080C26BA, AIMED (audited) */
	{ 0x0800B990, 0x0800FD44 },   /* the Navi's alternate palette. Both use a table by Navi, 1 for MegaMan, AIMED (audited) */
	{ 0x0800BFFE, 0x0801002C },   /* its player's palette as in BN6's 0x080C26E6, AIMED (audited) */
	{ 0x0800D7AA, XC4_BODY_STAT_SET },   /* the user's battle stats by object. Skip only the automatic attack byte */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080E2D56, 0x080E268E },   /* hide the original player (BN6's 0x080C276C), AIMED (audited) */
	{ 0x080E2DCC, 0x080E2718 },   /* restore the original player (BN6's 0x080C27AC), AIMED (audited) */
};
static const XvPair blakweap_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
};
static const XvImm blakweap_imms[] = {
	{ 0x080CC96A, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* BlakWeap's user's Navi (BN6_NAVI_SIDE_NAVI) */
	{ 0x080CC972, THUMB_MOVS, 1, 0, 0x24, 0x2C },   /* BlakWeap's user's form (BN6_NAVI_FORM) */
	{ 0x080CCA60, THUMB_MOVS, 1, 0, 0xE, 0x18 },   /* the HP bug period (BN4_AI_HP_BUG, BN6_AI_HP_BUG) */
	{ 0x080CCA62, THUMB_MOVS, 2, 0, 0x6, 0x8 },   /* six frames, entry 8 of XC4_HP_BUG_PERIODS */
	{ 0x080CCA70, THUMB_MOVS, 1, 0, 0x7, 0x3 },   /* Charge (BN4's 0x0800BD04, BN6_NS_CHARGE) */
	{ 0x080CCA78, THUMB_MOVS, 1, 0, 0x6, 0x2 },   /* Speed (BN4's 0x0800B5B0, BN6_NS_SPEED) */
	{ 0x080CCAA0, THUMB_MOVS, 0, 0, 0x5A, 0xB5 },   /* the chip's Navi's type 0x5a (the first kind): moved, the dispatch's 0xb5 */
	{ 0x080CCAB0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EAC7A, THUMB_MOVS, 0, 0, 0x7E, 0xB0 },   /* its object's type 0x7e: moved, the dispatch's 0xb0 */
	{ 0x080EAC8A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType blakweap_types[] = {
	{ 4, 0xB0, XV_TYPE_MOVED, 0x7E },   /* BN4's fourth-kind 0x7e, moved, the dispatch's 0xb0 */
	{ 1, 0xB5, XV_TYPE_MOVED, 0x5A },   /* BN4's first-kind 0x5a, moved, the dispatch's 0xb5 */
};

#define BLAKWEAP_CODE { .name = "BlakWeap (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x11C00), \
	.blocks = blakweap_blocks, .nblocks = (int)(sizeof blakweap_blocks / sizeof *blakweap_blocks), \
	.data = blakweap_data, .ndata = (int)(sizeof blakweap_data / sizeof *blakweap_data), \
	.calls = blakweap_calls, .ncalls = (int)(sizeof blakweap_calls / sizeof *blakweap_calls), \
	.words = blakweap_words, .nwords = (int)(sizeof blakweap_words / sizeof *blakweap_words), \
	.imms = blakweap_imms, .nimms = (int)(sizeof blakweap_imms / sizeof *blakweap_imms), \
	.types = blakweap_types, .ntypes = (int)(sizeof blakweap_types / sizeof *blakweap_types) }
/* ---- RedSun: BN4's support 0x2d (080E863B) as BN6's 0xad; its chips 304 (731) ---- */
/* its fourth-kind 0x5a (080E8534-080E865C), which its routine (080E863A) spawns: moved */
/* its fourth-kind 0x11 (080E3328-080E33E8): no BN6 type of its body, moved with him */
/* its sprite 3:0x40 (080DDB60): BN6's 3:0x94, copied */
/* its sprite 3:0x31: list 3 0x71, as ShotStar copied it */
/* its table 080DDDE8's kind 0: sprite 3:0x31 in BN4, 0x71 in BN6 (copied) */
/* its effect 0x6: 0xcf, as ShotStar moved it */
/* its effect 0x6's sprite 5:0xa is listed by ShotStar (5:0xef): installed with it */
/* its effect 0x6: BN6's 0xcf, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x0: 0xc6, as PropBom moved it */
/* its effect 0x0's sprite 5:0x0 is listed by PropBom (5:0xe7): installed with it */
/* its fourth-kind 0x11's effect, its +0x5: 0x0 from its spawns (1 in the unit's code): through a shim that gives r4 0xc6 for 0x0 */
/* its sound 0x70: BN4's song at slot 0x3a, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0xa0 (080DDB8E): BN4's song copied into the grown song table's slot 0x209, on BN4's player 29 */
/* its sound 0x146 (080DDEB4): BN4's song copied into the grown song table's slot 0x1dc, on BN4's player 6 */
/* its sound 0x19e (080DDBD6): BN4's song copied into the grown song table's slot 0x296, on BN4's player 22 */
/* its sound 0x19f (080DDCE8): BN4's song copied into the grown song table's slot 0x297, on BN4's player 21 */

static const XvBlock redsun_blocks[] = {
	{ 0x080E8534, 0x080E865C, XC4_CODE + 0xF540, 0x841BF001u },
	{ 0x080DDB34, 0x080DDDEE, XC4_CODE + 0xF670, 0x9CCF16CDu },
	{ 0x080DDDEE, 0x080DDFEC, XC4_CODE + 0xF932, 0x5510BF4Au },
	{ 0x080E3328, 0x080E33E8, XC4_CODE + 0xFB30, 0xF6B3BF48u },
};
static const XvData redsun_data[] = {
	{ 0x080DDB46, 0x080DDB48, XV_RAW },
	{ 0x080DDB48, 0x080DDB4C, XV_POOL },
	{ 0x080DDB4C, 0x080DDB58, XV_TABLE },
	{ 0x080DDBAA, 0x080DDBAC, XV_RAW },
	{ 0x080DDBAC, 0x080DDBB0, XV_POOL },
	{ 0x080DDBB0, 0x080DDBBC, XV_TABLE },
	{ 0x080DDBFE, 0x080DDC00, XV_RAW },
	{ 0x080DDC00, 0x080DDC04, XV_POOL },
	{ 0x080DDC04, 0x080DDC10, XV_TABLE },
	{ 0x080DDC9E, 0x080DDCA0, XV_RAW },
	{ 0x080DDCA0, 0x080DDCA4, XV_POOL },
	{ 0x080DDCA4, 0x080DDCB0, XV_TABLE },
	{ 0x080DDD7A, 0x080DDD7C, XV_RAW },
	{ 0x080DDD7C, 0x080DDD84, XV_POOL },
	{ 0x080DDD84, 0x080DDD96, XV_RAW },
	{ 0x080DDDE6, 0x080DDDEE, XV_RAW },
	{ 0x080DDDFC, 0x080DDE00, XV_POOL },
	{ 0x080DDE00, 0x080DDE0C, XV_TABLE },
	{ 0x080DDEBE, 0x080DDEC8, XV_RAW },
	{ 0x080DDEC8, 0x080DDECC, XV_POOL },
	{ 0x080DDEEA, 0x080DDEFC, XV_RAW },
	{ 0x080DDEFC, 0x080DDF00, XV_POOL },
	{ 0x080DDF00, 0x080DDF0C, XV_TABLE },
	{ 0x080DDFB4, 0x080DDFB8, XV_POOL },
	{ 0x080DDFEA, 0x080DDFEC, XV_RAW },
	{ 0x080E3336, 0x080E3338, XV_RAW },
	{ 0x080E3338, 0x080E3344, XV_TABLE },
	{ 0x080E3344, 0x080E3348, XV_POOL },
	{ 0x080E3364, 0x080E3368, XV_POOL },
	{ 0x080E3368, 0x080E336C, XV_RAW },
	{ 0x080E337A, 0x080E337C, XV_RAW },
	{ 0x080E337C, 0x080E3380, XV_POOL },
	{ 0x080E3380, 0x080E3384, XV_TABLE },
	{ 0x080E8542, 0x080E8544, XV_RAW },
	{ 0x080E8544, 0x080E8548, XV_POOL },
	{ 0x080E8548, 0x080E8554, XV_TABLE },
	{ 0x080E8562, 0x080E8564, XV_RAW },
	{ 0x080E8564, 0x080E8568, XV_POOL },
	{ 0x080E8568, 0x080E8578, XV_TABLE },
	{ 0x080E8586, 0x080E8588, XV_RAW },
	{ 0x080E8588, 0x080E858C, XV_POOL },
	{ 0x080E858C, 0x080E859C, XV_TABLE },
	{ 0x080E85A4, 0x080E85A6, XV_RAW },
	{ 0x080E8618, 0x080E861A, XV_RAW },
};
static const XvPair redsun_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009BAC, 0x0800C9F8 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E2D26, 0x080E266E },   /* project:project:chips, DIFF (audited) */
};
static const XvPair redsun_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm redsun_imms[] = {
	{ 0x080DDB5C, THUMB_MOVS, 2, 0, 0x40, 0x94 },   /* its object's sprite: list 3 0x40 in BN4, 0x94 in BN6 (copied) */
	{ 0x080DDB86, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DDD08, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DDD46, THUMB_MOVS, 4, 0, 0x6, 0xCF },   /* its effect: 0x6 in BN4, 0xcf in BN6 (moved) */
	{ 0x080DDDCE, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DDF4A, THUMB_MOVS, 4, 0, 0x6, 0xCF },   /* its effect: 0x6 in BN4, 0xcf in BN6 (moved) */
	{ 0x080DDF50, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080DDFE0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E33C0, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's slot 0x3a, a BN4 family's too */
	{ 0x080E33D8, THUMB_MOVS, 0, 0, 0x11, 0xB1 },   /* its object's type 0x11: moved, the dispatch's 0xb1 */
	{ 0x080E85CE, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E863E, THUMB_MOVS, 0, 0, 0x5A, 0xB2 },   /* its object's type 0x5a: moved, the dispatch's 0xb2 */
	{ 0x080E864E, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType redsun_types[] = {
	{ 3, 0x84, XV_TYPE_MOVED4, 0x84 },   /* BN4's third-kind 0x84, moved, the chips' page */
	{ 3, 0x85, XV_TYPE_MOVED4, 0x85 },   /* BN4's third-kind 0x85, moved, the chips' page */
	{ 4, 0xB1, XV_TYPE_MOVED, 0x11 },   /* BN4's fourth-kind 0x11, moved, the dispatch's 0xb1 */
	{ 4, 0xB2, XV_TYPE_MOVED, 0x5A },   /* BN4's fourth-kind 0x5a, moved, the dispatch's 0xb2 */
};
static const XvSprite redsun_sprites[] = {
	{ 3, 0x40, 3, 0x94, XC4_ROOM_ROW(84), 0x1F00 },   /* BN4's 3:0x40, the room's row 84 */
};
static const XvByte redsun_bytes[] = {
	{ 0x080E85A4, 0xA8, 0xE8 },   /* the user's object for BN6's third-kind 0x2D */
	{ 0x080E85A5, 0x7D, 0x6C },   /* the user's object for BN6's third-kind 0x2D */
	{ 0x080E8618, 0xA8, 0xE8 },   /* the user's object for BN6's third-kind 0x2D */
	{ 0x080E8619, 0x7D, 0x6C },   /* the user's object for BN6's third-kind 0x2D */
	{ 0x080DDDE8, 0x31, 0x71 },   /* its table's kind 0: list 3 0x31 in BN4, 0x71 in BN6 (copied) */
};
static const XvSoundCall redsun_sound_calls[] = {
	{ 0x080DDB8E, 0x209 },   /* its sound 0xa0: BN4's song at the grown table's slot 0x209 */
	{ 0x080DDEB4, 0x1DC },   /* its sound 0x146: BN4's song at the grown table's slot 0x1dc */
	{ 0x080DDBD6, 0x296 },   /* its sound 0x19e: BN4's song at the grown table's slot 0x296 */
	{ 0x080DDCE8, 0x297 },   /* its sound 0x19f: BN4's song at the grown table's slot 0x297 */
};
static const XvEffectCall redsun_effect_calls[] = {
	{ 0x080E33B6, 1, { { 0x00, 0xC6 } } },   /* its fourth-kind 0x11's effect, its +0x5: 0x0 from its spawns (1 in the unit's code): 0x0 BN6's 0xc6 */
};
static const XcSong redsun_songs[] = { { 0x70, 0x3A }, { 0xA0, 0x209 }, { 0x146, 0x1DC }, { 0x19E, 0x296 }, { 0x19F, 0x297 } };

#define REDSUN_CODE { .name = "RedSun (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x12000), \
	.blocks = redsun_blocks, .nblocks = (int)(sizeof redsun_blocks / sizeof *redsun_blocks), \
	.data = redsun_data, .ndata = (int)(sizeof redsun_data / sizeof *redsun_data), \
	.calls = redsun_calls, .ncalls = (int)(sizeof redsun_calls / sizeof *redsun_calls), \
	.words = redsun_words, .nwords = (int)(sizeof redsun_words / sizeof *redsun_words), \
	.imms = redsun_imms, .nimms = (int)(sizeof redsun_imms / sizeof *redsun_imms), \
	.types = redsun_types, .ntypes = (int)(sizeof redsun_types / sizeof *redsun_types), \
	.sound_calls = redsun_sound_calls, .nsound_calls = (int)(sizeof redsun_sound_calls / sizeof *redsun_sound_calls), \
	.effect_calls = redsun_effect_calls, .neffect_calls = (int)(sizeof redsun_effect_calls / sizeof *redsun_effect_calls), \
	.sprites = redsun_sprites, .nsprites = (int)(sizeof redsun_sprites / sizeof *redsun_sprites), \
	.bytes = redsun_bytes, .nbytes = (int)(sizeof redsun_bytes / sizeof *redsun_bytes) }
/* ---- BlueMoon: BN4's support 0x2e (080E8761) as BN6's 0xae; its chips 309 (733) ---- */
/* its fourth-kind 0x5b (080E865C-080E8784), which its routine (080E8760) spawns: moved */
/* its sprite 3:0x41 (080DE018): BN6's 3:0x95, copied */
/* its sprite 3:0x4e (080DE190): BN6's 3:0x96, copied */
/* its sound 0xa0 (080DE076): BN4's song copied into the grown song table's slot 0x209, on BN4's player 29 */
/* its sound 0x19e (080DE08C): BN4's song copied into the grown song table's slot 0x296, on BN4's player 22 */
/* its sound 0x1a0 (080DE1C2): BN4's song copied into the grown song table's slot 0x298, on BN4's player 2 */

static const XvBlock bluemoon_blocks[] = {
	{ 0x080E865C, 0x080E8784, XC4_CODE + 0xFBF0, 0x84CB1449u },
	{ 0x080DDFEC, 0x080DE160, XC4_CODE + 0xFD20, 0x34F48F26u },
	{ 0x080DE160, 0x080DE2D0, XC4_CODE + 0xFEA0, 0xB60D623Du },
};
static const XvData bluemoon_data[] = {
	{ 0x080DDFFE, 0x080DE000, XV_RAW },
	{ 0x080DE000, 0x080DE004, XV_POOL },
	{ 0x080DE004, 0x080DE010, XV_TABLE },
	{ 0x080DE060, 0x080DE064, XV_POOL },
	{ 0x080DE064, 0x080DE06C, XV_TABLE },
	{ 0x080DE0B0, 0x080DE0B4, XV_POOL },
	{ 0x080DE0B4, 0x080DE0C0, XV_TABLE },
	{ 0x080DE16E, 0x080DE170, XV_RAW },
	{ 0x080DE170, 0x080DE174, XV_POOL },
	{ 0x080DE174, 0x080DE180, XV_TABLE },
	{ 0x080DE1E2, 0x080DE1E4, XV_RAW },
	{ 0x080DE1E4, 0x080DE1E8, XV_POOL },
	{ 0x080DE1E8, 0x080DE1F0, XV_TABLE },
	{ 0x080DE27C, 0x080DE284, XV_POOL },
	{ 0x080DE284, 0x080DE2A8, XV_RAW },
	{ 0x080DE2CE, 0x080DE2D0, XV_RAW },
	{ 0x080E866A, 0x080E866C, XV_RAW },
	{ 0x080E866C, 0x080E8670, XV_POOL },
	{ 0x080E8670, 0x080E867C, XV_TABLE },
	{ 0x080E868A, 0x080E868C, XV_RAW },
	{ 0x080E868C, 0x080E8690, XV_POOL },
	{ 0x080E8690, 0x080E86A0, XV_TABLE },
	{ 0x080E86AE, 0x080E86B0, XV_RAW },
	{ 0x080E86B0, 0x080E86B4, XV_POOL },
	{ 0x080E86B4, 0x080E86C4, XV_TABLE },
	{ 0x080E86CC, 0x080E86CE, XV_RAW },
	{ 0x080E873E, 0x080E8740, XV_RAW },
	{ 0x080E8782, 0x080E8784, XV_RAW },
};
static const XvPair bluemoon_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E2D26, 0x080E266E },   /* project:project:chips, DIFF (audited) */
};
static const XvPair bluemoon_words[] = {
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm bluemoon_imms[] = {
	{ 0x080DE014, THUMB_MOVS, 2, 0, 0x41, 0x95 },   /* its object's sprite: list 3 0x41 in BN4, 0x95 in BN6 (copied) */
	{ 0x080DE03E, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE0EE, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE148, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE18E, THUMB_MOVS, 2, 0, 0x4E, 0x96 },   /* its object's sprite: list 3 0x4e in BN4, 0x96 in BN6 (copied) */
	{ 0x080DE230, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE2BC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E86F6, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E8764, THUMB_MOVS, 0, 0, 0x5B, 0xB3 },   /* its object's type 0x5b: moved, the dispatch's 0xb3 */
	{ 0x080E8774, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvType bluemoon_types[] = {
	{ 3, 0x86, XV_TYPE_MOVED4, 0x86 },   /* BN4's third-kind 0x86, moved, the chips' page */
	{ 3, 0x87, XV_TYPE_MOVED4, 0x87 },   /* BN4's third-kind 0x87, moved, the chips' page */
	{ 4, 0xB3, XV_TYPE_MOVED, 0x5B },   /* BN4's fourth-kind 0x5b, moved, the dispatch's 0xb3 */
};
static const XvSprite bluemoon_sprites[] = {
	{ 3, 0x41, 3, 0x95, XC4_ROOM_ROW(85), 0x1D00 },   /* BN4's 3:0x41, the room's row 85 */
	{ 3, 0x4E, 3, 0x96, XC4_ROOM_ROW(86), 0xF00 },   /* BN4's 3:0x4e, the room's row 86 */
};
static const XvByte bluemoon_bytes[] = {
	{ 0x080E86CC, 0xA8, 0xE8 },   /* the user's object for BN6's third-kind 0x2D */
	{ 0x080E86CD, 0x7D, 0x6C },   /* the user's object for BN6's third-kind 0x2D */
	{ 0x080E873E, 0xA8, 0xE8 },   /* the user's object for BN6's third-kind 0x2D */
	{ 0x080E873F, 0x7D, 0x6C },   /* the user's object for BN6's third-kind 0x2D */
};
static const XvSoundCall bluemoon_sound_calls[] = {
	{ 0x080DE076, 0x209 },   /* its sound 0xa0: BN4's song at the grown table's slot 0x209 */
	{ 0x080DE08C, 0x296 },   /* its sound 0x19e: BN4's song at the grown table's slot 0x296 */
	{ 0x080DE1C2, 0x298 },   /* its sound 0x1a0: BN4's song at the grown table's slot 0x298 */
};
static const XcSong bluemoon_songs[] = { { 0xA0, 0x209 }, { 0x19E, 0x296 }, { 0x1A0, 0x298 } };

#define BLUEMOON_CODE { .name = "BlueMoon (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x12400), \
	.blocks = bluemoon_blocks, .nblocks = (int)(sizeof bluemoon_blocks / sizeof *bluemoon_blocks), \
	.data = bluemoon_data, .ndata = (int)(sizeof bluemoon_data / sizeof *bluemoon_data), \
	.calls = bluemoon_calls, .ncalls = (int)(sizeof bluemoon_calls / sizeof *bluemoon_calls), \
	.words = bluemoon_words, .nwords = (int)(sizeof bluemoon_words / sizeof *bluemoon_words), \
	.imms = bluemoon_imms, .nimms = (int)(sizeof bluemoon_imms / sizeof *bluemoon_imms), \
	.types = bluemoon_types, .ntypes = (int)(sizeof bluemoon_types / sizeof *bluemoon_types), \
	.sound_calls = bluemoon_sound_calls, .nsound_calls = (int)(sizeof bluemoon_sound_calls / sizeof *bluemoon_sound_calls), \
	.sprites = bluemoon_sprites, .nsprites = (int)(sizeof bluemoon_sprites / sizeof *bluemoon_sprites), \
	.bytes = bluemoon_bytes, .nbytes = (int)(sizeof bluemoon_bytes / sizeof *bluemoon_bytes) }
/* ---- FinalGun: BN4's support 0x4d (080EADD3) as BN6's 0xcd; its chips 290 (729) ---- */
/* its fourth-kind 0x80 (080EAD54-080EADF4), which its routine (080EADD2) spawns: moved */
/* the user's temporary body (first kind 0x5b, 080CCACC-080CCC9C) at 080CCC66 */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* 080CCB12 loads the user's body by the native sprite lookup (BODY_AIMS) */
/* its sound 0x6a (080CCBCC): BN4's song copied into the grown song table's slot 0x2c1, on BN4's player 8 */
/* the operator gives card 290, the Navi fires hidden chip 386 after charging */

static const XvBlock finalgun_blocks[] = {
	{ 0x080EAD54, 0x080EADF4, XC4_CODE + 0x10010, 0x6BB5258Au },
	{ 0x080CCACC, 0x080CCC9C, XC4_CODE + 0x100B0, 0x04512FBBu },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x10280, 0x6FFE1431u },
};
static const XvData finalgun_data[] = {
	{ 0x080EAD62, 0x080EAD64, XV_RAW },
	{ 0x080EAD64, 0x080EAD68, XV_POOL },
	{ 0x080EAD68, 0x080EAD74, XV_TABLE },
	{ 0x080EAD82, 0x080EAD84, XV_RAW },
	{ 0x080EAD84, 0x080EAD88, XV_POOL },
	{ 0x080EAD88, 0x080EAD98, XV_TABLE },
	{ 0x080CCADE, 0x080CCAE0, XV_RAW },
	{ 0x080CCAE0, 0x080CCAE4, XV_POOL },
	{ 0x080CCAE4, 0x080CCAF0, XV_TABLE },
	{ 0x080CCB90, 0x080CCB94, XV_POOL },
	{ 0x080CCB94, 0x080CCBA0, XV_TABLE },
	{ 0x080CCC20, 0x080CCC24, XV_POOL },
	{ 0x080CCC94, 0x080CCC9C, XV_RAW },
};
static const XvPair finalgun_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B5DA, XC_STUBS },   /* the companion ended if set. MegaMan's copy carries none in BN6 */
	{ 0x0800B812, XC_STUBS },   /* the copy's form companion at +0x68. BN6's MegaMan carries his own art (the clone at 0x080BA2AC calls 0x08010DF6 for him, whose entry 0x08010F68 returns immediately). Keep the object's zero at +0x68 */
	{ 0x0800B90A, 0x0800FC9E },   /* the native sprite's list and index from Navi and form as in BN6's 0x080C26BA, AIMED (audited) */
	{ 0x0800BFFE, 0x0801002C },   /* its player's palette as in BN6's 0x080C26E6, AIMED (audited) */
	{ 0x0800C456, XC4_FIRST_ACTOR },   /* the other side's first actor, a virus too, as BugCurse's */
	{ 0x0800D7CA, 0x08013774 },   /* project:project:chips, SAME */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E2D56, 0x080E268E },   /* hide the original player (BN6's 0x080C276C), AIMED (audited) */
	{ 0x080E2DCC, 0x080E2718 },   /* restore the original player (BN6's 0x080C27AC), AIMED (audited) */
};
static const XvPair finalgun_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08008BD9, 0x0800B917 },   /* project:project:chips, DIFF */
	{ 0x08008BF9, 0x0800B94D },   /* project:project:chips, SAME */
	{ 0x08008C2B, 0x0800B9B1 },   /* project:project:chips, DIFF */
	{ 0x08008EB9, 0x0800BC89 },   /* project:project:chips, SAME */
	{ 0x08008EEF, 0x0800BD35 },   /* project:project:chips, DIFF */
};
static const XvImm finalgun_imms[] = {
	{ 0x080CCAFA, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* FinalGun's copy: the user's Navi number */
	{ 0x080CCB02, THUMB_MOVS, 1, 0, 0x24, 0x2C },   /* FinalGun's copy: the user's form */
	{ 0x080CCB2A, THUMB_MOVS, 0, 0, 0xA, 0x10 },   /* FinalGun's copy: MegaMan's animation (2,1,1,2) */
	{ 0x080CCBB4, THUMB_MOVS, 0, 0, 0x12, 0xE },   /* FinalGun's copy: MegaMan's animation (1,2,2,3) */
	{ 0x080CCBE2, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CCBF6, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* FinalGun's arm: the user's Navi number */
	{ 0x080CCC6A, THUMB_MOVS, 0, 0, 0x5B, 0xB6 },   /* the chip's Navi's type 0x5b (the first kind): moved, the dispatch's 0xb6 */
	{ 0x080CCC7A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EADAC, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EADD6, THUMB_MOVS, 0, 0, 0x80, 0xB4 },   /* its object's type 0x80: moved, the dispatch's 0xb4 */
	{ 0x080EADE6, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber finalgun_numbers[] = {
	{ 0x080CCC20, 0x06050501, 0x06050501 },   /* FinalGun's hit word at 0x080CCC20, a number as PropBom's */
};
static const XvType finalgun_types[] = {
	{ 4, 0xB4, XV_TYPE_MOVED, 0x80 },   /* BN4's fourth-kind 0x80, moved, the dispatch's 0xb4 */
	{ 1, 0xB6, XV_TYPE_MOVED, 0x5B },   /* BN4's first-kind 0x5b, moved, the dispatch's 0xb6 */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSoundCall finalgun_sound_calls[] = {
	{ 0x080CCBCC, 0x2C1 },   /* its sound 0x6a: BN4's song at the grown table's slot 0x2c1 */
};
static const XcSong finalgun_songs[] = { { 0x6A, 0x2C1 } };

#define FINALGUN_CODE { .name = "FinalGun (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x12800), \
	.blocks = finalgun_blocks, .nblocks = (int)(sizeof finalgun_blocks / sizeof *finalgun_blocks), \
	.data = finalgun_data, .ndata = (int)(sizeof finalgun_data / sizeof *finalgun_data), \
	.calls = finalgun_calls, .ncalls = (int)(sizeof finalgun_calls / sizeof *finalgun_calls), \
	.words = finalgun_words, .nwords = (int)(sizeof finalgun_words / sizeof *finalgun_words), \
	.imms = finalgun_imms, .nimms = (int)(sizeof finalgun_imms / sizeof *finalgun_imms), \
	.numbers = finalgun_numbers, .nnumbers = (int)(sizeof finalgun_numbers / sizeof *finalgun_numbers), \
	.types = finalgun_types, .ntypes = (int)(sizeof finalgun_types / sizeof *finalgun_types), \
	.sound_calls = finalgun_sound_calls, .nsound_calls = (int)(sizeof finalgun_sound_calls / sizeof *finalgun_sound_calls) }
/* ---- DarkNeo: BN4's navi 0x46 (080CB6E5) as BN6's 0xc6; its chips 320 (605) ---- */
/* its object, the fourth kind's 0x78 (080EA668-080EA7D8), not moved: BN6's Navi object in its place */
/* its object waits ('0xa', '0x14') frames, BN6's Navi object ('0x1e', '0x1e', '0x1e'): the unit's waits (DarkNeo's object waits as ColdMan's (0x080EA6BC, 0x080EA6F6)) */
/* his spawner (080CB6E4) sets a word at BN6's object's +0x18 (SHAPE_WORD): the waits' stubs know the unit by +0x3C */
/* its object hands his spawner (080CB6E4) r3 0, his height (+0x3C) as BN4's spawn sets it, which BN6's Navi object hands its routine's address: the unit's entry a wrapper that sets it (R3_ZERO) */
/* the chip's Navi, the first kind's 0x51 (080CB320-080CB70C), which his spawner (080CB6E4) spawns: moved */
/* its fourth-kind 0x28 (080E4F5C-080E503C): no BN6 type of its body, moved with him */
/* its third-kind 0x2: Spreads's copy, the dispatch's 0x2, shared (its spawner copied) */
/* his battle sprite 2:0x19 (080CB382): bass's, list 2's 0x4d (seat 13) */
/* the copy's sprite by the native Navi and form, r4 at 0x080CB51E from the call at 0x080CB50C */
/* its sprite 3:0x43: list 3 0x81, as Spreads copied it */
/* its sprite 3:0x43 (080E12B8): BN6's 3:0x81, copied */
/* its sprite 3:0x43: list 3 0x81, as Spreads copied it */
/* its effect 0x13: 0xbd, as ColdManChip moved it */
/* its effect 0x13's sprite 5:0xd is listed by MokoRus (5:0xeb): installed with it */
/* its effect 0x13: BN6's 0xbd, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x59: BN6's 0xd9, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x6c's sprite 5:0x5 is listed by Ligtnin (5:0xe5): installed with it */
/* its effect 0x6c: BN6's 0x82, moved (no effect of BN6's draws its sprite's bytes) */
/* its effect 0x6c's sprite 5:0x5, which Ligtnin lists: listed by it too, the same number (5:0xe5), as its effect's row needs its sprite among its own */
/* its sound 0x88 (080E131C): BN4's song copied into the grown song table's slot 0x31c, on BN4's player 9 */
/* its sound 0xb0 (080CB3B4, 080E10A2): BN4's song copied into the grown song table's slot 0x1e2, on BN4's player 23 */
/* its sound 0xfc: BN4's song at slot 0x35, the families' slot for it (FAMILY_SLOTS) */
/* its sound 0x105 (080CB486, 080CB4DC): BN4's song copied into the grown song table's slot 0x280, on BN4's player 15 */
/* its sound 0x127 (080CB5BC): BN4's song copied into the grown song table's slot 0x29a, on BN4's player 9 */
/* its sound 0x139 (080E11BA): BN4's song copied into the grown song table's slot 0x29b, on BN4's player 29 */
/* its chip 320 is a dark chip of BN4's (row 605): a battle it is used in costs 20 max HP */
/* its chip 320 (id 605) is a Program Advance, formed by BN4's recipes (src/core/xchips_pas_bn4.c) */

static const XvBlock darkneo_blocks[] = {
	{ 0x080CB320, 0x080CB70C, XC4_CODE + 0x102B0, 0x6EC1F197u },
	{ 0x080E1028, 0x080E128C, XC4_CODE + 0x106A0, 0x5957A3B9u },
	{ 0x080E128C, 0x080E13FC, XC4_CODE + 0x10910, 0x818403FFu },
	{ 0x080E4F5C, 0x080E503C, XC4_CODE + 0x10A80, 0x12DCA5A7u },
	{ 0x080CD6E0, 0x080CD708, XC4_CODE + 0x10B60, 0x6FFE1431u },
};
static const XvData darkneo_data[] = {
	{ 0x080CB332, 0x080CB334, XV_RAW },
	{ 0x080CB334, 0x080CB338, XV_POOL },
	{ 0x080CB338, 0x080CB344, XV_TABLE },
	{ 0x080CB406, 0x080CB408, XV_RAW },
	{ 0x080CB408, 0x080CB40C, XV_POOL },
	{ 0x080CB40C, 0x080CB418, XV_TABLE },
	{ 0x080CB43A, 0x080CB43C, XV_RAW },
	{ 0x080CB43C, 0x080CB440, XV_POOL },
	{ 0x080CB44E, 0x080CB450, XV_RAW },
	{ 0x080CB450, 0x080CB454, XV_POOL },
	{ 0x080CB454, 0x080CB464, XV_TABLE },
	{ 0x080CB5C6, 0x080CB5C8, XV_RAW },
	{ 0x080CB5C8, 0x080CB5D0, XV_POOL },
	{ 0x080CB638, 0x080CB640, XV_POOL },
	{ 0x080CB640, 0x080CB650, XV_RAW },
	{ 0x080CB6DA, 0x080CB6E0, XV_RAW },
	{ 0x080CB6E0, 0x080CB6E4, XV_POOL },
	{ 0x080CB708, 0x080CB70C, XV_POOL },
	{ 0x080E103A, 0x080E103C, XV_RAW },
	{ 0x080E103C, 0x080E1040, XV_POOL },
	{ 0x080E1040, 0x080E104C, XV_TABLE },
	{ 0x080E10AC, 0x080E10B0, XV_POOL },
	{ 0x080E10B0, 0x080E10CE, XV_RAW },
	{ 0x080E10DC, 0x080E10E0, XV_POOL },
	{ 0x080E10E0, 0x080E10F4, XV_TABLE },
	{ 0x080E1254, 0x080E1258, XV_POOL },
	{ 0x080E1258, 0x080E1264, XV_RAW },
	{ 0x080E128A, 0x080E128C, XV_RAW },
	{ 0x080E129E, 0x080E12A0, XV_RAW },
	{ 0x080E12A0, 0x080E12A4, XV_POOL },
	{ 0x080E12A4, 0x080E12B0, XV_TABLE },
	{ 0x080E1322, 0x080E1324, XV_RAW },
	{ 0x080E1324, 0x080E1328, XV_POOL },
	{ 0x080E137A, 0x080E137C, XV_RAW },
	{ 0x080E137C, 0x080E1380, XV_POOL },
	{ 0x080E1380, 0x080E1384, XV_TABLE },
	{ 0x080E13F2, 0x080E13F4, XV_RAW },
	{ 0x080E13F4, 0x080E13FC, XV_POOL },
	{ 0x080E4F6A, 0x080E4F6C, XV_RAW },
	{ 0x080E4F6C, 0x080E4F70, XV_POOL },
	{ 0x080E4F70, 0x080E4F7C, XV_TABLE },
};
static const XvPair darkneo_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002BA6, XC_STUBS },   /* r0 0xE4, Bass's battle sprite unpacked. BN6 uses his Navi seat */
	{ 0x08002CE6, 0x08002C7A },   /* search, SAME */
	{ 0x08002D3A, 0x08002CCE },   /* clear sprite flags 0xC after blinking, the copy after 0x08002C7A as in BN4, AIMED (audited) */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EAC, 0x08002E52 },   /* search, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x08003010, 0x08002FBE },   /* search, SAME */
	{ 0x08003026, 0x08002FD4 },   /* search, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN4_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E38, 0x0800CC52 },   /* project:project:chips, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800B5DA, XC_STUBS },   /* the companion removed only if it was set, none in +0x60 */
	{ 0x0800B812, XC_STUBS },   /* MegaMan's copy needs no form companion in BN6 (0x08010F68 returns immediately) */
	{ 0x0800B90A, 0x0800FC9E },   /* the native sprite's list and index from Navi and form as in BN6's 0x080C26BA, AIMED (audited) */
	{ 0x0800B990, 0x0800FD44 },   /* the Navi's alternate palette, both use a table by Navi, 1 for MegaMan, AIMED (audited) */
	{ 0x0800D772, 0x080136CC },   /* project:project:chips, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014446, XN_BN4_CODE + 0x5732 },   /* fireman's copy of BN4's 08014446 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080C4A44, XN_BN4_CODE + 0x18410 },   /* bass's copy of BN4's 080C4A44 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CC5F4, XN_BN4_CODE + 0x47CC },   /* fireman's copy of BN4's 080CC5F4 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CC614, XN_BN4_CODE + 0x47EC },   /* fireman's copy of BN4's 080CC614 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD708, XN_BN4_CODE + 0x9BD0 },   /* roll's copy of BN4's 080CD708 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
	{ 0x080CD81E, 0x080C6C16 },   /* project:project:chips, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E7100, XN_BN4_CODE + 0x19E7C },   /* bass's copy of BN4's 080E7100 (src/emu/xnavi_bn4.c): the Navi's own object's code, one copy run by both */
};
static const XvPair darkneo_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvImm darkneo_imms[] = {
	{ 0x080CB352, THUMB_MOVS, 4, 0, 0x13, 0xBD },   /* its effect: 0x13 in BN4, 0xbd in BN6 (moved) */
	{ 0x080CB380, THUMB_MOVS, 2, 0, 0x19, 0x4D },   /* his battle sprite: BN4's list 2 0x19, the moved Navi's 0x4d in BN6 (bass's) */
	{ 0x080CB3C0, THUMB_ADDS, 4, 0, 0x19, 0x4D },   /* DarkNeo's shadow: the battle sprite as the second byte of r4 at 0x080CB3C6 */
	{ 0x080CB4C4, THUMB_MOVS, 2, 0, 0xB, 0x10 },   /* DarkNeo flashing its Hole panel (XPANEL_HOLE) */
	{ 0x080CB4F2, THUMB_MOVS, 2, 0, 0xB, 0x10 },   /* DarkNeo setting its Hole panel (XPANEL_HOLE) */
	{ 0x080CB4FA, THUMB_MOVS, 1, 0, 0x24, 0x2C },   /* DarkNeo's copy: BN4_NAVI_FORM, BN6_NAVI_FORM */
	{ 0x080CB504, THUMB_MOVS, 1, 0, 0x23, 0x29 },   /* DarkNeo's copy: BN4_NAVI_NAVI, BN6_NAVI_SIDE_NAVI */
	{ 0x080CB66E, THUMB_MOVS, 0, 0, 0xFC, 0x35 },   /* its sound 0xfc: BN4's copied into BN6's slot 0x35, a BN4 family's too */
	{ 0x080CB682, THUMB_ADDS, 4, 0, 0x59, 0xD9 },   /* its effect: 0x59 in BN4, 0xd9 in BN6 (moved) */
	{ 0x080CB6E8, THUMB_MOVS, 0, 0, 0x51, 0xB7 },   /* the chip's Navi's type 0x51 (the first kind): moved, the dispatch's 0xb7 */
	{ 0x080CB6F8, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E1210, THUMB_ADDS, 4, 0, 0x6C, 0x82 },   /* its effect: 0x6c in BN4, 0x82 in BN6 (moved) */
	{ 0x080E1278, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E12B4, THUMB_MOVS, 2, 0, 0x43, 0x81 },   /* its object's sprite: list 3 0x43 in BN4, 0x81 in BN6 (copied) */
	{ 0x080E1334, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080E13BC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E13DA, THUMB_MOVS, 1, 0, 0x43, 0x81 },   /* DarkNeo's shot's afterimage, the shot's sprite in the spawn's r4 */
	{ 0x080E5024, THUMB_MOVS, 0, 0, 0x28, 0xB5 },   /* its object's type 0x28: moved, the dispatch's 0xb5 */
};
static const XvType darkneo_types[] = {
	{ 3, 0xA1, XV_TYPE_MOVED4, 0xA1 },   /* BN4's third-kind 0xa1, moved, the chips' page */
	{ 3, 0xA2, XV_TYPE_MOVED4, 0xA2 },   /* BN4's third-kind 0xa2, moved, the chips' page */
	{ 4, 0xB5, XV_TYPE_MOVED, 0x28 },   /* BN4's fourth-kind 0x28, moved, the dispatch's 0xb5 */
	{ 1, 0xB7, XV_TYPE_MOVED, 0x51 },   /* BN4's first-kind 0x51, moved, the dispatch's 0xb7 */
	{ 3, 0x02, XV_TYPE_SHARED4, 0x02 },   /* BN4's third-kind 0x2, Spreads's copy */
};
static const XvSprite darkneo_sprites[] = {
	{ 5, 0x05, 5, 0xE5, XC4_ROOM_ROW(87), 0x5500 },   /* BN4's 5:0x5, the room's row 87 */
};
static const XvId darkneo_effects[] = { { 0x6C, 0x82 } };
static const XvSoundCall darkneo_sound_calls[] = {
	{ 0x080E131C, 0x31C },   /* its sound 0x88: BN4's song at the grown table's slot 0x31c */
	{ 0x080CB3B4, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080E10A2, 0x1E2 },   /* its sound 0xb0: BN4's song at the grown table's slot 0x1e2 */
	{ 0x080CB486, 0x280 },   /* its sound 0x105: BN4's song at the grown table's slot 0x280 */
	{ 0x080CB4DC, 0x280 },   /* its sound 0x105: BN4's song at the grown table's slot 0x280 */
	{ 0x080CB5BC, 0x29A },   /* its sound 0x127: BN4's song at the grown table's slot 0x29a */
	{ 0x080E11BA, 0x29B },   /* its sound 0x139: BN4's song at the grown table's slot 0x29b */
};
static const XcSong darkneo_songs[] = { { 0x88, 0x31C }, { 0xB0, 0x1E2 }, { 0xFC, 0x35 }, { 0x105, 0x280 }, { 0x127, 0x29A }, { 0x139, 0x29B } };

#define DARKNEO_CODE { .name = "DarkNeo (BN4's)", .game = XROM_BN4_RED_SUN_US, \
	.home = XC4_SHIMS_HOME(XC4_HOMES + 0x12C00), \
	.blocks = darkneo_blocks, .nblocks = (int)(sizeof darkneo_blocks / sizeof *darkneo_blocks), \
	.data = darkneo_data, .ndata = (int)(sizeof darkneo_data / sizeof *darkneo_data), \
	.calls = darkneo_calls, .ncalls = (int)(sizeof darkneo_calls / sizeof *darkneo_calls), \
	.words = darkneo_words, .nwords = (int)(sizeof darkneo_words / sizeof *darkneo_words), \
	.imms = darkneo_imms, .nimms = (int)(sizeof darkneo_imms / sizeof *darkneo_imms), \
	.types = darkneo_types, .ntypes = (int)(sizeof darkneo_types / sizeof *darkneo_types), \
	.sound_calls = darkneo_sound_calls, .nsound_calls = (int)(sizeof darkneo_sound_calls / sizeof *darkneo_sound_calls), \
	.sprites = darkneo_sprites, .nsprites = (int)(sizeof darkneo_sprites / sizeof *darkneo_sprites), \
	.effects = darkneo_effects, .neffects = (int)(sizeof darkneo_effects / sizeof *darkneo_effects) }
const XChipUnit xchips_bn4[] = {
	{ XCHIP_SUPPORT, 0x26, 0xA6, 0x080E7A59, XC4_HOMES + 0x0, PANLSHT_CODE, panlsht_songs, (int)(sizeof panlsht_songs / sizeof *panlsht_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x19, 0x99, 0x080E5D79, XC4_HOMES + 0x400, SHOTSTAR_CODE, shotstar_songs, (int)(sizeof shotstar_songs / sizeof *shotstar_songs), 0, 0 },
	{ XCHIP_MISC, 0x0B, 0x8B, 0x0800C721, XC4_HOMES + 0x800, REPAIR_CODE, repair_songs, (int)(sizeof repair_songs / sizeof *repair_songs), 0, 0 },
	{ XCHIP_MISC, 0x00, 0x80, 0x080CFE03, XC4_HOMES + 0xC00, COUNTER_CODE, counter_songs, (int)(sizeof counter_songs / sizeof *counter_songs), 0, 0 },
	{ XCHIP_MISC, 0x08, 0x88, 0x080D4F21, XC4_HOMES + 0x1000, WHITWEB_CODE, whitweb_songs, (int)(sizeof whitweb_songs / sizeof *whitweb_songs), 0, 0 },
	{ XCHIP_MISC, 0x09, 0x89, 0x080D4F2B, XC4_HOMES + 0x1400, { .name = "WhitWeb (BN4's), its subfamily 0x9", .game = XROM_BN4_RED_SUN_US }, NULL, 0, 0, 5 },
	{ XCHIP_MISC, 0x0A, 0x8A, 0x080D4F35, XC4_HOMES + 0x1800, { .name = "WhitWeb (BN4's), its subfamily 0xa", .game = XROM_BN4_RED_SUN_US }, NULL, 0, 0, 5 },
	{ XCHIP_MISC, 0x02, 0x82, 0x080D344F, XC4_HOMES + 0x1C00, BOOMER_CODE, boomer_songs, (int)(sizeof boomer_songs / sizeof *boomer_songs), 0, 0 },
	{ XCHIP_MISC, 0x01, 0x81, 0x080D252B, XC4_HOMES + 0x2000, MOKORUS_CODE, mokorus_songs, (int)(sizeof mokorus_songs / sizeof *mokorus_songs), 0, 0 },
	{ XCHIP_MISC, 0x05, 0x85, 0x080D5DDB, XC4_HOMES + 0x2400, SIDBMBO_CODE, sidbmbo_songs, (int)(sizeof sidbmbo_songs / sizeof *sidbmbo_songs), 0, 0, 0x28 },
	{ XCHIP_ATTACK, 0x1E, 0xD0, 0x080EC761, XC4_HOMES + 0x2800, SPREADS_CODE, spreads_songs, (int)(sizeof spreads_songs / sizeof *spreads_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x22, 0xD1, 0x080ECAAF, XC4_HOMES + 0x2C00, FLMLINE_CODE, flmline_songs, (int)(sizeof flmline_songs / sizeof *flmline_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x26, 0xD6, 0x080ECE15, XC4_HOMES + 0x3000, THUNDER_CODE, thunder_songs, (int)(sizeof thunder_songs / sizeof *thunder_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x34, 0xD3, 0x080ED4C7, XC4_HOMES + 0x3400, TWNFNG_CODE, twnfng_songs, (int)(sizeof twnfng_songs / sizeof *twnfng_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x59, 0xD5, 0x080EE013, XC4_HOMES + 0x3800, MAGBOLT_CODE, magbolt_songs, (int)(sizeof magbolt_songs / sizeof *magbolt_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x62, 0xD4, 0x080EE533, XC4_HOMES + 0x3C00, PROPBOM_CODE, propbom_songs, (int)(sizeof propbom_songs / sizeof *propbom_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x47, 0xD7, 0x080EDC5B, XC4_HOMES + 0x4000, THUNSOUL_CODE, thunsoul_songs, (int)(sizeof thunsoul_songs / sizeof *thunsoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x12, 0xD8, 0x080EBF6B, XC4_HOMES + 0x4400, GUTSSOUL_CODE, gutssoul_songs, (int)(sizeof gutssoul_songs / sizeof *gutssoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x09, 0xD2, 0x080EB3FF, XC4_HOMES + 0x4800, SEEKBOM_CODE, seekbom_songs, (int)(sizeof seekbom_songs / sizeof *seekbom_songs), 0, 0 },
	{ XCHIP_MISC, 0x11, 0x91, 0x080EAE93, XC4_HOMES + 0x4C00, METEORS_CODE, NULL, 0, 0, 0 },
	{ XCHIP_SUPPORT, 0x11, 0x91, 0x080E4CA7, XC4_HOMES + 0x5000, TIMEBOMB_CODE, timebomb_songs, (int)(sizeof timebomb_songs / sizeof *timebomb_songs), 0, 0 },
	{ XCHIP_MISC, 0x0C, 0x8C, 0x080DF98D, XC4_HOMES + 0x5400, LIGTNIN_CODE, ligtnin_songs, (int)(sizeof ligtnin_songs / sizeof *ligtnin_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x0B, 0x8B, 0x080E45F7, XC4_HOMES + 0x5800, HOLE_CODE, hole_songs, (int)(sizeof hole_songs / sizeof *hole_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x3B, 0xBB, 0x080E98BD, XC4_HOMES + 0x5C00, { .name = "Hole (BN4's), its subfamily 0x3b", .game = XROM_BN4_RED_SUN_US }, NULL, 0, 0, 23 },
	{ XCHIP_NAVI, 0x05, 0x85, 0x080B9B1D, XC4_HOMES + 0x6000, GUTSMANCHIP_CODE, gutsmanchip_songs, (int)(sizeof gutsmanchip_songs / sizeof *gutsmanchip_songs), 2, 0 },
	{ XCHIP_ATTACK, 0x1F, 0xFD, 0x080EC843, XC4_HOMES + 0x6400, DRKVULCN_CODE, drkvulcn_songs, (int)(sizeof drkvulcn_songs / sizeof *drkvulcn_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x60, 0xFE, 0x080EE2AF, XC4_HOMES + 0x6800, ELEM_CODE, elem_songs, (int)(sizeof elem_songs / sizeof *elem_songs), 0, 0 },
	{ XCHIP_MISC, 0x0D, 0x8D, 0x080E9A37, XC4_HOMES + 0x6C00, PITRNG_CODE, NULL, 0, 0, 0 },
	{ XCHIP_SUPPORT, 0x4C, 0xCC, 0x080EAD2F, XC4_HOMES + 0x7000, FIREPLUS_CODE, fireplus_songs, (int)(sizeof fireplus_songs / sizeof *fireplus_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x09, 0xFC, 0x080EB3FF, XC4_HOMES + 0x7400, DARKBOMB_CODE, darkbomb_songs, (int)(sizeof darkbomb_songs / sizeof *darkbomb_songs), 0, 0 },
	{ XCHIP_NAVI, 0x36, 0xB6, 0x080C85C3, XC4_HOMES + 0x7800, GUTPNCH_CODE, gutpnch_songs, (int)(sizeof gutpnch_songs / sizeof *gutpnch_songs), 2, 0, 0x00, 0x1E2 },
	{ XCHIP_SUPPORT, 0x2A, 0xAA, 0x080E825F, XC4_HOMES + 0x7C00, BUGCURSE_CODE, bugcurse_songs, (int)(sizeof bugcurse_songs / sizeof *bugcurse_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x27, 0xFB, 0x080ECEAF, XC4_HOMES + 0x8000, AIRHOC_CODE, airhoc_songs, (int)(sizeof airhoc_songs / sizeof *airhoc_songs), 0, 0 },
	{ XCHIP_NAVI, 0x35, 0xB5, 0x080C83D5, XC4_HOMES + 0x8400, ROLLARO_CODE, rollaro_songs, (int)(sizeof rollaro_songs / sizeof *rollaro_songs), 1, 0, 0x00, 0x0, XC4_R3_SIDE },
	{ XCHIP_SUPPORT, 0x10, 0x90, 0x080E4C17, XC4_HOMES + 0x8800, BIGHAMR_CODE, bighamr_songs, (int)(sizeof bighamr_songs / sizeof *bighamr_songs), 0, 0 },
	{ XCHIP_HELPER, 0x00, 0x00, 0x0801949F, XC4_HOMES + 0x8C00, NAVIPOWERS_CODE, NULL, 0, 0, 0 },
	{ XCHIP_ATTACK, 0x10, 0xD9, 0x080EBDC1, XC4_HOMES + 0x9000, GUTSRAPID_CODE, gutsrapid_songs, (int)(sizeof gutsrapid_songs / sizeof *gutsrapid_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x3E, 0xDA, 0x080EDB5D, XC4_HOMES + 0x9400, SRCHSOUL_CODE, srchsoul_songs, (int)(sizeof srchsoul_songs / sizeof *srchsoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x15, 0xDB, 0x080EC165, XC4_HOMES + 0x9800, NUMSOUL_CODE, numsoul_songs, (int)(sizeof numsoul_songs / sizeof *numsoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x19, 0xDC, 0x080EC44B, XC4_HOMES + 0x9C00, FIRESOUL_CODE, firesoul_songs, (int)(sizeof firesoul_songs / sizeof *firesoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x14, 0xDD, 0x080EC0A5, XC4_HOMES + 0xA000, METLSOUL_CODE, metlsoul_songs, (int)(sizeof metlsoul_songs / sizeof *metlsoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x28, 0xDE, 0x080ECF45, XC4_HOMES + 0xA400, WOODSOUL_CODE, woodsoul_songs, (int)(sizeof woodsoul_songs / sizeof *woodsoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x25, 0xDF, 0x080ECCF3, XC4_HOMES + 0xA800, PROTSOUL_CODE, protsoul_songs, (int)(sizeof protsoul_songs / sizeof *protsoul_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x1B, 0xE0, 0x080EC575, XC4_HOMES + 0xAC00, ROLLSOUL_CODE, rollsoul_songs, (int)(sizeof rollsoul_songs / sizeof *rollsoul_songs), 0, 0 },
	{ XCHIP_NAVI, 0x49, 0xC9, 0x080CC2C1, XC4_HOMES + 0xB000, COLDMANCHIP_CODE, coldmanchip_songs, (int)(sizeof coldmanchip_songs / sizeof *coldmanchip_songs), 16, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_NAVI, 0x43, 0xC3, 0x080CAD99, XC4_HOMES + 0xB400, LASERMANCHIP_CODE, lasermanchip_songs, (int)(sizeof lasermanchip_songs / sizeof *lasermanchip_songs), 21, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_NAVI, 0x3C, 0xBC, 0x080C8103, XC4_HOMES + 0xB800, METALMANCHIP_CODE, metalmanchip_songs, (int)(sizeof metalmanchip_songs / sizeof *metalmanchip_songs), 9, 0, 0x00, 0x0, XC4_R3_SIDE_XY, { 0x00, 0x00 }, 1 },
	{ XCHIP_NAVI, 0x37, 0xB7, 0x080C89C1, XC4_HOMES + 0xBC00, KENDOMANCHIP_CODE, kendomanchip_songs, (int)(sizeof kendomanchip_songs / sizeof *kendomanchip_songs), 22, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_NAVI, 0x34, 0xB4, 0x080C7845, XC4_HOMES + 0xC000, VIDEOMANCHIP_CODE, videomanchip_songs, (int)(sizeof videomanchip_songs / sizeof *videomanchip_songs), 23, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_ATTACK, 0x33, 0xFA, 0x080ED413, XC4_HOMES + 0xC400, BREATH_CODE, breath_songs, (int)(sizeof breath_songs / sizeof *breath_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x09, 0xF7, 0x080EB3FF, XC4_HOMES + 0xC800, BINDERBALL_CODE, binderball_songs, (int)(sizeof binderball_songs / sizeof *binderball_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x33, 0xB3, 0x080E8B85, XC4_HOMES + 0xCC00, CIRCGUN_CODE, circgun_songs, (int)(sizeof circgun_songs / sizeof *circgun_songs), 0, 0 },
	{ XCHIP_NAVI, 0x39, 0xB9, 0x080C8C9F, XC4_HOMES + 0xD000, HAWKCUT_CODE, hawkcut_songs, (int)(sizeof hawkcut_songs / sizeof *hawkcut_songs), 7, 0, .sprite = 7 },
	{ XCHIP_NAVI, 0x3A, 0xBA, 0x080C8E99, XC4_HOMES + 0xD400, NUMBRBL_CODE, numbrbl_songs, (int)(sizeof numbrbl_songs / sizeof *numbrbl_songs), 8, 0, .sprite = 8 },
	{ XCHIP_NAVI, 0x23, 0xA3, 0x080C5B65, XC4_HOMES + 0xD800, THUNDERMANCHIP_CODE, thundermanchip_songs, (int)(sizeof thundermanchip_songs / sizeof *thundermanchip_songs), 6, 0, 0x00, 0x0, XC4_R3_SIDE_XY, { 0x00, 0x00 }, 1 },
	{ XCHIP_SUPPORT, 0x22, 0xA2, 0x080E72ED, XC4_HOMES + 0xDC00, METLGER_CODE, metlger_songs, (int)(sizeof metlger_songs / sizeof *metlger_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x1F, 0x9F, 0x080E666D, XC4_HOMES + 0xE000, BUGCHAIN_CODE, bugchain_songs, (int)(sizeof bugchain_songs / sizeof *bugchain_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x2B, 0xAB, 0x080E8473, XC4_HOMES + 0xE400, SIGNLRED_CODE, signlred_songs, (int)(sizeof signlred_songs / sizeof *signlred_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x0B, 0xE4, 0x080EB855, XC4_HOMES + 0xE800, DRKCANON_CODE, drkcanon_songs, (int)(sizeof drkcanon_songs / sizeof *drkcanon_songs), 0, 0 },
	{ XCHIP_ATTACK, 0x58, 0xF9, 0x080EDE0F, XC4_HOMES + 0xEC00, GUNSOL_CODE, gunsol_songs, (int)(sizeof gunsol_songs / sizeof *gunsol_songs), 0, 0 },
	{ XCHIP_NAVI, 0x3F, 0xBF, 0x080C9A71, XC4_HOMES + 0xF000, WOODMANCHIP_CODE, woodmanchip_songs, (int)(sizeof woodmanchip_songs / sizeof *woodmanchip_songs), 12, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_NAVI, 0x01, 0x81, 0x080B8749, XC4_HOMES + 0xF400, TOPMANCHIP_CODE, topmanchip_songs, (int)(sizeof topmanchip_songs / sizeof *topmanchip_songs), 13, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_NAVI, 0x08, 0x88, 0x080BE329, XC4_HOMES + 0xF800, BURNMANCHIP_CODE, burnmanchip_songs, (int)(sizeof burnmanchip_songs / sizeof *burnmanchip_songs), 15, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_NAVI, 0x03, 0x83, 0x080B8B95, XC4_HOMES + 0xFC00, SPARKMANCHIP_CODE, sparkmanchip_songs, (int)(sizeof sparkmanchip_songs / sizeof *sparkmanchip_songs), 17, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
	{ XCHIP_NAVI, 0x07, 0x87, 0x080BB133, XC4_HOMES + 0x10000, AQUAMANCHIP_CODE, aquamanchip_songs, (int)(sizeof aquamanchip_songs / sizeof *aquamanchip_songs), 11, 0 },
	{ XCHIP_NAVI, 0x20, 0xA0, 0x080C37D5, XC4_HOMES + 0x10400, SEARCHMANCHIP_CODE, searchmanchip_songs, (int)(sizeof searchmanchip_songs / sizeof *searchmanchip_songs), 4, 0, 0x00, 0x0, XC4_R3_SIDE_XY, { 0x00, 0x00 }, 1 },
	{ XCHIP_NAVI, 0x04, 0x84, 0x080B9483, XC4_HOMES + 0x10800, FIREMANCHIP_CODE, firemanchip_songs, (int)(sizeof firemanchip_songs / sizeof *firemanchip_songs), 5, 0 },
	{ XCHIP_NAVI, 0x21, 0xA1, 0x080C3F8F, XC4_HOMES + 0x10C00, WINDMANCHIP_CODE, windmanchip_songs, (int)(sizeof windmanchip_songs / sizeof *windmanchip_songs), 3, 0, 0x00, 0x0, 0, { 0x1E, 0x3C, 0x1E } },
	{ XCHIP_NAVI, 0x40, 0xC0, 0x080C97EF, XC4_HOMES + 0x11000, JUNKMANCHIP_CODE, junkmanchip_songs, (int)(sizeof junkmanchip_songs / sizeof *junkmanchip_songs), 10, 0, 0x00, 0x0, XC4_R3_SIDE_XY, { 0x00, 0x00 }, 1 },
	{ XCHIP_SUPPORT, 0x3E, 0xBE, 0x080E9CD5, XC4_HOMES + 0x11400, PDRIVER_CODE, pdriver_songs, (int)(sizeof pdriver_songs / sizeof *pdriver_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x1E, 0x9E, 0x080E64DB, XC4_HOMES + 0x11800, POPUP_CODE, popup_songs, (int)(sizeof popup_songs / sizeof *popup_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x4B, 0xCB, 0x080EAC77, XC4_HOMES + 0x11C00, BLAKWEAP_CODE, NULL, 0, 0, 0 },
	{ XCHIP_SUPPORT, 0x2D, 0xAD, 0x080E863B, XC4_HOMES + 0x12000, REDSUN_CODE, redsun_songs, (int)(sizeof redsun_songs / sizeof *redsun_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x2E, 0xAE, 0x080E8761, XC4_HOMES + 0x12400, BLUEMOON_CODE, bluemoon_songs, (int)(sizeof bluemoon_songs / sizeof *bluemoon_songs), 0, 0 },
	{ XCHIP_SUPPORT, 0x4D, 0xCD, 0x080EADD3, XC4_HOMES + 0x12800, FINALGUN_CODE, finalgun_songs, (int)(sizeof finalgun_songs / sizeof *finalgun_songs), 0, 0 },
	{ XCHIP_NAVI, 0x46, 0xC6, 0x080CB6E5, XC4_HOMES + 0x12C00, DARKNEO_CODE, darkneo_songs, (int)(sizeof darkneo_songs / sizeof *darkneo_songs), 14, 0, 0x00, 0x0, XC4_R3_ZERO, { 0x0A, 0x14 } },
};
const int xchips_bn4_count = (int)(sizeof xchips_bn4 / sizeof *xchips_bn4);

/* (BN4's computed powers by its table's entry: the routine the power unit moved, 0 the stub's) */
const uint32_t xchips_bn4_powers[] = {
	0, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F,
	0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F,
	0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x0801949F, 0x08019519,
	0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519,
	0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519,
	0x08019519, 0x08019519, 0x08019519, 0x08019519, 0x08019519, 0, 0x080195AF, 0x080195CF,
	0x08019607, 0x0801963F, 0,
};
const int xchips_bn4_powers_count = (int)(sizeof xchips_bn4_powers / sizeof *xchips_bn4_powers);

/* (MegaMan's animations the attack units give BN6's art's numbers: the unit's family, BN6's number, BN4's) */
const uint8_t xchips_bn4_anims[][3] = {
	{ 0xD0, 0x0B, 0x0E },
	{ 0xD1, 0x0A, 0x0D },
	{ 0xD1, 0x0D, 0x11 },
	{ 0xD3, 0x0E, 0x12 },
	{ 0xD4, 0x0E, 0x12 },
	{ 0xD5, 0x0A, 0x0D },
	{ 0xD6, 0x0E, 0x12 },
	{ 0xE4, 0x07, 0x08 },
	{ 0xE4, 0x08, 0x09 },
	{ 0xFA, 0x0A, 0x0D },
	{ 0xFB, 0x0C, 0x10 },
	{ 0xFD, 0x0A, 0x0D },
	{ 0xFD, 0x0D, 0x11 },
	{ 0xFE, 0x0A, 0x0D },
};
const int xchips_bn4_anims_count = (int)(sizeof xchips_bn4_anims / sizeof *xchips_bn4_anims);

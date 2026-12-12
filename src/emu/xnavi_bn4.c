/* xnavi_bn4.c: BN4 Red Sun's Navis' recipes, written by tools/xnavirecipe_bn4.py from BN4's and BN6's ROMs
 * (python3 tools/xnavirecipe_bn4.py; --check says whether this is what it writes). Do not edit: change the generator (or
 * tools/bn4_twins.py, its pairs and their audits) and write it again. Numbers alone (docs/multirom/bn4-navis.md): addresses
 * in BN4 Red Sun (USA) and BN6 Cybeast Gregar (USA), counts and CRC32s. The Navis here are the generator's whole ones (no
 * decision open), each a Navi of BN6's Navi object at its seat's numbers (src/emu/xnavi_recipe.h XN_BN4_*), installed where
 * BN4's ROM is read, after BN4's families (their art's and the dispatch's numbers continue past theirs). */
#include "xnavi_bn4.h"

#include "bn4.h"
#include "bn6.h"
#include "rom.h"
#include "xvirus_dispatch.h"

#define OWN(a) { (a), true, 0 }
#define BN6(a) { (a), false, 0 }

/* ---- BN4's GutsMan (its type 0xa there, its enemy ids 132-135), as Navi AI 49 with ids 0x384-0x387 ---- */

static const XvBlock gutsman_blocks[] = {
	{ 0x080B73C8, 0x080B7734, XN_BN4_CODE + 0x0, 0x4A4BF896u },
	{ 0x080CE6E0, 0x080CE840, XN_BN4_CODE + 0x370, 0x5AA41525u },
	{ 0x080D0A74, 0x080D0BBC, XN_BN4_CODE + 0x4D0, 0x97FC157Cu },
	{ 0x080D055C, 0x080D08BC, XN_BN4_CODE + 0x620, 0x6D3880CFu },
	{ 0x080D08BC, 0x080D0A74, XN_BN4_CODE + 0x980, 0xF86F0AAEu },
	{ 0x080B73AC, 0x080B73C8, XN_BN4_CODE + 0xB40, 0x59294829u },
	{ 0x080CE5B0, 0x080CE6E0, XN_BN4_CODE + 0xB60, 0x69329294u },
	{ 0x0800A244, 0x0800A2BE, XN_BN4_CODE + 0xC90, 0x6300CCC3u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0xD12, 0x793106FEu },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0x1122, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0x1140, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0x1150, 0xDCE85B3Du },
	{ 0x0800F734, 0x0800F780, XN_BN4_CODE + 0x1180, 0x0198FB6Eu },
	{ 0x0800FAD0, 0x0800FAF6, XN_BN4_CODE + 0x11D0, 0x04BFF932u },
	{ 0x080F0434, 0x080F0458, XN_BN4_CODE + 0x1200, 0x37712145u },
	{ 0x080F0458, 0x080F04A8, XN_BN4_CODE + 0x1230, 0x92AF7066u },
	{ 0x080F04A8, 0x080F04E6, XN_BN4_CODE + 0x1280, 0x1C2A869Cu },
	{ 0x080F04E6, 0x080F050A, XN_BN4_CODE + 0x12C2, 0x3B530142u },
	{ 0x080F050A, 0x080F052C, XN_BN4_CODE + 0x12F2, 0x657E64A9u },
	{ 0x080F052C, 0x080F0590, XN_BN4_CODE + 0x1320, 0xF1590379u },
	{ 0x080F0590, 0x080F05BA, XN_BN4_CODE + 0x1390, 0x14A942AFu },
	{ 0x080F05BA, 0x080F05E0, XN_BN4_CODE + 0x13C2, 0x982D80C6u },
	{ 0x080F05E0, 0x080F0606, XN_BN4_CODE + 0x13F0, 0x8FFB36E9u },
	{ 0x080F0606, 0x080F066C, XN_BN4_CODE + 0x1422, 0x66A475DDu },
	{ 0x080F066C, 0x080F069A, XN_BN4_CODE + 0x1490, 0x0961ED8Cu },
	{ 0x080F069A, 0x080F06C0, XN_BN4_CODE + 0x14C2, 0x9DBA2C53u },
	{ 0x080F06C0, 0x080F06F4, XN_BN4_CODE + 0x14F0, 0x56FBA242u },
	{ 0x080F06F4, 0x080F0752, XN_BN4_CODE + 0x1530, 0x6B8D505Eu },
	{ 0x080F0752, 0x080F077C, XN_BN4_CODE + 0x1592, 0x218D443Au },
	{ 0x080F077C, 0x080F0782, XN_BN4_CODE + 0x15C0, 0x4A7133B7u },
	{ 0x080F0782, 0x080F07D0, XN_BN4_CODE + 0x15D2, 0xC4311130u },
	{ 0x080F07D0, 0x080F080C, XN_BN4_CODE + 0x1620, 0x858734D8u },
	{ 0x080F080C, 0x080F086C, XN_BN4_CODE + 0x1660, 0xBE16B1F7u },
};
static const XvData gutsman_data[] = {
	{ 0x080B73C8, 0x080B73DA, XV_ZERO },
	{ 0x080B73DA, 0x080B73DC, XV_RAW },
	{ 0x080B73DC, 0x080B7484, XV_ZERO },
	{ 0x080B749A, 0x080B749C, XV_RAW },
	{ 0x080B749C, 0x080B74A0, XV_POOL },
	{ 0x080B74A0, 0x080B74AC, XV_TABLE },
	{ 0x080B74BA, 0x080B74BC, XV_RAW },
	{ 0x080B74BC, 0x080B74C0, XV_POOL },
	{ 0x080B74C0, 0x080B74D0, XV_TABLE },
	{ 0x080B75A2, 0x080B75A4, XV_RAW },
	{ 0x080B75A4, 0x080B75B4, XV_POOL },
	{ 0x080B75B4, 0x080B75BC, XV_RAW },
	{ 0x080B75EE, 0x080B75F0, XV_RAW },
	{ 0x080B75F0, 0x080B75F4, XV_POOL },
	{ 0x080B761C, 0x080B7624, XV_POOL },
	{ 0x080B7638, 0x080B7656, XV_RAW },
	{ 0x080B7658, 0x080B765C, XV_POOL },
	{ 0x080B766A, 0x080B766C, XV_RAW },
	{ 0x080B766C, 0x080B7670, XV_POOL },
	{ 0x080B7670, 0x080B7678, XV_TABLE },
	{ 0x080B76B8, 0x080B76C0, XV_POOL },
	{ 0x080B76CE, 0x080B76D0, XV_RAW },
	{ 0x080B76D0, 0x080B76D4, XV_POOL },
	{ 0x080B76D4, 0x080B76DC, XV_TABLE },
	{ 0x080B7712, 0x080B7714, XV_RAW },
	{ 0x080B7714, 0x080B7718, XV_POOL },
	{ 0x080B7720, 0x080B7734, XV_POOL },
	{ 0x080CE6F2, 0x080CE6F4, XV_RAW },
	{ 0x080CE6F4, 0x080CE6F8, XV_POOL },
	{ 0x080CE6F8, 0x080CE704, XV_TABLE },
	{ 0x080CE828, 0x080CE83C, XV_RAW },
	{ 0x080CE83C, 0x080CE840, XV_POOL },
	{ 0x080D0A82, 0x080D0A84, XV_RAW },
	{ 0x080D0A84, 0x080D0A88, XV_POOL },
	{ 0x080D0A88, 0x080D0A94, XV_TABLE },
	{ 0x080D0B24, 0x080D0B28, XV_POOL },
	{ 0x080D056A, 0x080D056C, XV_RAW },
	{ 0x080D056C, 0x080D0570, XV_POOL },
	{ 0x080D0570, 0x080D057C, XV_TABLE },
	{ 0x080D0640, 0x080D0644, XV_POOL },
	{ 0x080D0644, 0x080D0654, XV_RAW },
	{ 0x080D07B0, 0x080D07B4, XV_POOL },
	{ 0x080D07B4, 0x080D07C4, XV_RAW },
	{ 0x080D0888, 0x080D088C, XV_POOL },
	{ 0x080D088C, 0x080D0894, XV_RAW },
	{ 0x080D08B4, 0x080D08BC, XV_POOL },
	{ 0x080D08CA, 0x080D08CC, XV_RAW },
	{ 0x080D08CC, 0x080D08D0, XV_POOL },
	{ 0x080D08D0, 0x080D08DC, XV_TABLE },
	{ 0x080D0990, 0x080D0994, XV_POOL },
	{ 0x080D0994, 0x080D0998, XV_TABLE },
	{ 0x080D09E4, 0x080D09E8, XV_POOL },
	{ 0x080D0A1C, 0x080D0A20, XV_POOL },
	{ 0x080D0A20, 0x080D0A40, XV_RAW },
	{ 0x080D0A5E, 0x080D0A74, XV_RAW },
	{ 0x080B73AC, 0x080B73C8, XV_RAW },
	{ 0x080CE5B0, 0x080CE6E0, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0800F76C, 0x0800F770, XV_POOL },
	{ 0x0800F770, 0x0800F780, XV_RAW },
	{ 0x080F0448, 0x080F044C, XV_POOL },
	{ 0x080F044C, 0x080F0458, XV_TABLE },
	{ 0x080F051E, 0x080F0520, XV_ZERO },
	{ 0x080F0520, 0x080F0524, XV_POOL },
	{ 0x080F0524, 0x080F052C, XV_TABLE },
	{ 0x080F058A, 0x080F058C, XV_ZERO },
	{ 0x080F058C, 0x080F0590, XV_POOL },
	{ 0x080F05CE, 0x080F05D0, XV_ZERO },
	{ 0x080F05D0, 0x080F05D4, XV_POOL },
	{ 0x080F05D4, 0x080F05E0, XV_TABLE },
	{ 0x080F0668, 0x080F066C, XV_POOL },
	{ 0x080F06AE, 0x080F06B0, XV_ZERO },
	{ 0x080F06B0, 0x080F06B4, XV_POOL },
	{ 0x080F06B4, 0x080F06C0, XV_TABLE },
	{ 0x080F07B8, 0x080F07C0, XV_POOL },
	{ 0x080F07C0, 0x080F07D0, XV_RAW },
	{ 0x080F07F4, 0x080F07FC, XV_POOL },
	{ 0x080F07FC, 0x080F080C, XV_RAW },
};
static const XvPair gutsman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x08001B00, 0x0800151C },   /* project:gutsman, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009E98, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* map:calls+bytes, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800A1AE, 0x0800D086 },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E29F8, 0x080E23C0 },   /* map:bytes, SAME */
};
static const XvImm gutsman_imms[] = {
	{ 0x0800A27A, THUMB_LDRB, 1, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B7488, THUMB_MOVS, 6, 0, 0x64, 0x80 },   /* its AI data's +0x64 in BN4, +0x80 in BN6 (AI_BLOCKS) */
	{ 0x080B748C, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080B7512, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B753E, THUMB_LDRB, 1, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080B759A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080B75E6, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080B7682, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B76B0, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080B76E6, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B770A, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080CE74A, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE79A, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE7D6, THUMB_MOVS, 4, 0, 0x56, 0x99 },   /* its effect: 0x56 in BN4, 0x99 in BN6 (moved) */
	{ 0x080CE812, THUMB_MOVS, 0, 0, 0xB, 0xE6 },   /* its object's type 0xb: moved, the dispatch's 0xe6 */
	{ 0x080D0596, THUMB_MOVS, 0, 0, 0xA2, 0x32 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0x32, on its player 30 */
	{ 0x080D06D2, THUMB_LSLS, 0, 0, 0x2, 0x4 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080D06D4, THUMB_ADDS, 0, 0, 0x44, 0xD0 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080D06E6, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D072A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D079A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D085A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D0874, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D0898, THUMB_MOVS, 0, 0, 0x1C, 0xE7 },   /* its object's type 0x1c: moved, the dispatch's 0xe7 */
	{ 0x080D08A8, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D090A, THUMB_MOVS, 2, 0, 0xE, 0xCC },   /* its object's sprite: list 4 0xe in BN4, list 4 0xcc in BN6 (copied) */
	{ 0x080D0968, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D09D4, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D0A14, THUMB_MOVS, 0, 0, 0xA3, 0x33 },   /* its sound 0xa3: BN4's copied into BN6's empty slot 0x33, on its player 9 */
	{ 0x080D0A44, THUMB_MOVS, 0, 0, 0x1D, 0xE8 },   /* its object's type 0x1d: moved, the dispatch's 0xe8 */
	{ 0x080D0A54, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D0AA0, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080D0AA2, THUMB_MOVS, 2, 0, 0x4, 0xCB },   /* its object's sprite: list 3 0x4 in BN4, list 4 0xcb in BN6 (copied) */
	{ 0x080D0B3C, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D0B5C, THUMB_STRB, 0, 7, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D0B5E, THUMB_STRB, 1, 7, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D0B86, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D0BA2, THUMB_MOVS, 0, 0, 0x1E, 0xE9 },   /* its object's type 0x1e: moved, the dispatch's 0xe9 */
	{ 0x080D0BB4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080F0438, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F050E, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F05BE, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F064C, THUMB_MOVS, 0, 0, 0xA4, 0x63 },   /* its sound 0xa4: BN4's copied into BN6's empty slot 0x63, on its player 9 */
	{ 0x080F069E, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F0712, THUMB_MOVS, 0, 0, 0xA7, 0xE0 },   /* its sound 0xa7: BN4's copied into BN6's empty slot 0xe0, on its player 8 */
};
static const XvNumber gutsman_numbers[] = {
	{ 0x080D08B8, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080F058C, 0x04050601, 0x04050601 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4), as 0x0405FF01: BN6's own attacks pass the same (five of its pools; GutsMan's states, MegaMan's 0x080F052C and 0x080F0606) */
	{ 0x080F0668, 0x04050601, 0x04050601 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4), as 0x0405FF01: BN6's own attacks pass the same (five of its pools; GutsMan's states, MegaMan's 0x080F052C and 0x080F0606) */
};
static const XvPair gutsman_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte gutsman_bytes[] = {
	{ 0x080CE606, 0x15, 0xC8 },   /* its table's kind 5: list 4 0x15 in BN4, 0xc8 copied */
	{ 0x080D0A64, 0xA5, 0xD0 },   /* its table's kind 0: its sound 0xa5, BN4's copied into BN6's slot 0xd0 */
	{ 0x080D0A6A, 0xA6, 0x38 },   /* its table's kind 1: its sound 0xa6, BN4's copied into BN6's slot 0x38 */
	{ 0x080D0A70, 0xA6, 0x38 },   /* its table's kind 2: its sound 0xa6, BN4's copied into BN6's slot 0x38 */
};
static const XvType gutsman_types[] = {
	{ 3, 0xE6, XV_TYPE_MOVED, 0x0B },   /* BN4's third-kind 0xb, moved, the dispatch's 0xe6 */
	{ 3, 0xE7, XV_TYPE_MOVED, 0x1C },   /* BN4's third-kind 0x1c, moved, the dispatch's 0xe7 */
	{ 3, 0xE8, XV_TYPE_MOVED, 0x1D },   /* BN4's third-kind 0x1d, moved, the dispatch's 0xe8 */
	{ 3, 0xE9, XV_TYPE_MOVED, 0x1E },   /* BN4's third-kind 0x1e, moved, the dispatch's 0xe9 */
};
static const XvRef gutsman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080B7485), OWN(0x080F0435), OWN(0x080F050B), OWN(0x080F05BB), OWN(0x080F069B),
};
static const XvSprite gutsman_sprites[] = {
	{ 2, 0x02, 2, 0x41, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 3, 0x04, 4, 0xCB, XN_BN4_ART + 0x0, 0x1000 },
	{ 4, 0x0E, 4, 0xCC, XN_BN4_ART + 0x1000, 0x800 },
};
static const XvId gutsman_effects[] = { { 0x15, 0x90 }, { 0x56, 0x99 } };
static const XvSong gutsman_songs[] = {
	{ 0xA2, 0x32, XN_BN4_ART + 0x1800, 0x22C0 },   /* its sound 0xa2, BN4's song copied */
	{ 0xA3, 0x33, XN_BN4_ART + 0x3AC0, 0x40 },   /* its sound 0xa3, BN4's song copied */
	{ 0xA4, 0x63, XN_BN4_ART + 0x3B00, 0x80 },   /* its sound 0xa4, BN4's song copied */
	{ 0xA5, 0xD0, XN_BN4_ART + 0x3B80, 0x40 },   /* its sound 0xa5, BN4's song copied */
	{ 0xA7, 0xE0, XN_BN4_ART + 0x3BC0, 0x40 },   /* its sound 0xa7, BN4's song copied */
};


static const XNavi bn4_gutsman = {
	.code = {
		.name = "GutsMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x0A,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 49,
		.first_id = XN_BN4_FIRST_ID + 0x4,
		.home = XN_BN4_HOMES + 0x800,
		.blocks = gutsman_blocks, .nblocks = (int)(sizeof gutsman_blocks / sizeof *gutsman_blocks),
		.data = gutsman_data, .ndata = (int)(sizeof gutsman_data / sizeof *gutsman_data),
		.calls = gutsman_calls, .ncalls = (int)(sizeof gutsman_calls / sizeof *gutsman_calls),
		.words = gutsman_words, .nwords = (int)(sizeof gutsman_words / sizeof *gutsman_words),
		.imms = gutsman_imms, .nimms = (int)(sizeof gutsman_imms / sizeof *gutsman_imms),
		.numbers = gutsman_numbers, .nnumbers = (int)(sizeof gutsman_numbers / sizeof *gutsman_numbers),
		.bytes = gutsman_bytes, .nbytes = (int)(sizeof gutsman_bytes / sizeof *gutsman_bytes),
		.types = gutsman_types, .ntypes = (int)(sizeof gutsman_types / sizeof *gutsman_types),
		.states = gutsman_states, .nstates = (int)(sizeof gutsman_states / sizeof *gutsman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08011EB8, .struct2 = 0x08011EB8,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0x84, 0x85, 0x86, 0x87 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = gutsman_sprites, .nsprites = (int)(sizeof gutsman_sprites / sizeof *gutsman_sprites),
		.effects = gutsman_effects, .neffects = (int)(sizeof gutsman_effects / sizeof *gutsman_effects),
		.songs = gutsman_songs, .nsongs = (int)(sizeof gutsman_songs / sizeof *gutsman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.coll_arg = 0x21,   /* (its init's collision setup's r3, BN6's actor init's 0x3: the hit bits its body gives, read alike by both games' pre-steps) */
	.palettes = 0x02000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
};
/* ---- BN4's ThunderMan (its type 0x32 there, its enemy ids 148-151), as Navi AI 53 with ids 0x394-0x397 ---- */

static const XvBlock thunderman_blocks[] = {
	{ 0x080C37F4, 0x080C3AF0, XN_BN4_CODE + 0x16C0, 0xA97DE01Fu },
	{ 0x080C3AF0, 0x080C3DA8, XN_BN4_CODE + 0x19C0, 0x2F11438Du },
	{ 0x080DAA90, 0x080DAC54, XN_BN4_CODE + 0x1C80, 0xDB9F1156u },
	{ 0x080DB284, 0x080DB3F8, XN_BN4_CODE + 0x1E50, 0x7250310Du },
	{ 0x080DB3F8, 0x080DB540, XN_BN4_CODE + 0x1FD0, 0xB6618B09u },
	{ 0x080DB540, 0x080DB6FC, XN_BN4_CODE + 0x2120, 0x802661DEu },
	{ 0x0800AD2A, 0x0800B130, XN_BN4_CODE + 0x22E2, 0x2BC6F75Du },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0x26F2, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0x2710, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0x2720, 0xDCE85B3Du },
	{ 0x0801052C, 0x08010560, XN_BN4_CODE + 0x2750, 0x715C82C0u },
	{ 0x080D97F8, 0x080D9808, XN_BN4_CODE + 0x2790, 0x1F57393Cu },
	{ 0x080F20FC, 0x080F2120, XN_BN4_CODE + 0x27A0, 0x12F68C28u },
	{ 0x080F2120, 0x080F214C, XN_BN4_CODE + 0x27D0, 0xE0023745u },
	{ 0x080F214C, 0x080F218C, XN_BN4_CODE + 0x2800, 0xB8A3860Au },
	{ 0x080F218C, 0x080F21B0, XN_BN4_CODE + 0x2840, 0x34BD01BEu },
	{ 0x080F21B0, 0x080F21DC, XN_BN4_CODE + 0x2870, 0xBA609807u },
	{ 0x080F21DC, 0x080F2206, XN_BN4_CODE + 0x28A0, 0x03F68D75u },
	{ 0x080F2206, 0x080F2244, XN_BN4_CODE + 0x28D2, 0xF918512Eu },
	{ 0x080F2244, 0x080F2268, XN_BN4_CODE + 0x2910, 0x7D0735DEu },
	{ 0x080F2268, 0x080F22D8, XN_BN4_CODE + 0x2940, 0x78C7A916u },
	{ 0x080F22D8, 0x080F22FC, XN_BN4_CODE + 0x29B0, 0xACEFDA6Bu },
	{ 0x080F22FC, 0x080F2334, XN_BN4_CODE + 0x29E0, 0x64A4B97Bu },
	{ 0x080F2334, 0x080F235E, XN_BN4_CODE + 0x2A20, 0x7303363Cu },
	{ 0x080F235E, 0x080F2396, XN_BN4_CODE + 0x2A52, 0x937DF0BBu },
	{ 0x080F2396, 0x080F23DC, XN_BN4_CODE + 0x2A92, 0x676E8A3Bu },
	{ 0x080F23DC, 0x080F2406, XN_BN4_CODE + 0x2AE0, 0xF540705Eu },
	{ 0x080F2406, 0x080F242E, XN_BN4_CODE + 0x2B12, 0x4868B58Fu },
};
static const XvData thunderman_data[] = {
	{ 0x080C37F4, 0x080C3806, XV_ZERO },
	{ 0x080C3806, 0x080C3808, XV_RAW },
	{ 0x080C3808, 0x080C3882, XV_ZERO },
	{ 0x080C3882, 0x080C3884, XV_RAW },
	{ 0x080C3884, 0x080C3888, XV_ZERO },
	{ 0x080C3888, 0x080C388C, XV_RAW },
	{ 0x080C388C, 0x080C389E, XV_ZERO },
	{ 0x080C389E, 0x080C38A0, XV_RAW },
	{ 0x080C38A0, 0x080C38CC, XV_ZERO },
	{ 0x080C38CC, 0x080C38D4, XV_RAW },
	{ 0x080C38E6, 0x080C38E8, XV_RAW },
	{ 0x080C38E8, 0x080C38EC, XV_POOL },
	{ 0x080C38EC, 0x080C38F0, XV_TABLE },
	{ 0x080C3A14, 0x080C3A18, XV_POOL },
	{ 0x080C3A18, 0x080C3A30, XV_RAW },
	{ 0x080C3A30, 0x080C3A34, XV_POOL },
	{ 0x080C3A34, 0x080C3A40, XV_RAW },
	{ 0x080C3A40, 0x080C3A44, XV_POOL },
	{ 0x080C3AA2, 0x080C3AA4, XV_RAW },
	{ 0x080C3AA4, 0x080C3AA8, XV_POOL },
	{ 0x080C3AC4, 0x080C3ACC, XV_POOL },
	{ 0x080C3ACC, 0x080C3AD4, XV_RAW },
	{ 0x080C3AD4, 0x080C3AD8, XV_POOL },
	{ 0x080C3AD8, 0x080C3ADC, XV_RAW },
	{ 0x080C3ADC, 0x080C3AE0, XV_POOL },
	{ 0x080C3AE0, 0x080C3AF0, XV_RAW },
	{ 0x080C3B02, 0x080C3B04, XV_RAW },
	{ 0x080C3B04, 0x080C3B08, XV_POOL },
	{ 0x080C3B08, 0x080C3B14, XV_TABLE },
	{ 0x080C3B9C, 0x080C3BA0, XV_POOL },
	{ 0x080C3BA0, 0x080C3BAC, XV_TABLE },
	{ 0x080C3D34, 0x080C3D38, XV_POOL },
	{ 0x080C3D54, 0x080C3D58, XV_POOL },
	{ 0x080C3D58, 0x080C3D70, XV_RAW },
	{ 0x080C3D70, 0x080C3D74, XV_POOL },
	{ 0x080C3D74, 0x080C3D84, XV_RAW },
	{ 0x080C3DA6, 0x080C3DA8, XV_RAW },
	{ 0x080DAAA2, 0x080DAAA4, XV_RAW },
	{ 0x080DAAA4, 0x080DAAA8, XV_POOL },
	{ 0x080DAAA8, 0x080DAAB4, XV_TABLE },
	{ 0x080DAC08, 0x080DAC0C, XV_POOL },
	{ 0x080DAC0C, 0x080DAC1C, XV_RAW },
	{ 0x080DAC1C, 0x080DAC20, XV_POOL },
	{ 0x080DAC20, 0x080DAC24, XV_RAW },
	{ 0x080DB296, 0x080DB298, XV_RAW },
	{ 0x080DB298, 0x080DB29C, XV_POOL },
	{ 0x080DB29C, 0x080DB2A8, XV_TABLE },
	{ 0x080DB388, 0x080DB38C, XV_POOL },
	{ 0x080DB38C, 0x080DB394, XV_TABLE },
	{ 0x080DB3F4, 0x080DB3F8, XV_POOL },
	{ 0x080DB40A, 0x080DB40C, XV_RAW },
	{ 0x080DB40C, 0x080DB410, XV_POOL },
	{ 0x080DB410, 0x080DB41C, XV_TABLE },
	{ 0x080DB492, 0x080DB494, XV_RAW },
	{ 0x080DB494, 0x080DB498, XV_POOL },
	{ 0x080DB498, 0x080DB49C, XV_TABLE },
	{ 0x080DB520, 0x080DB524, XV_POOL },
	{ 0x080DB552, 0x080DB554, XV_RAW },
	{ 0x080DB554, 0x080DB558, XV_POOL },
	{ 0x080DB558, 0x080DB564, XV_TABLE },
	{ 0x080DB614, 0x080DB618, XV_POOL },
	{ 0x080DB618, 0x080DB620, XV_TABLE },
	{ 0x080DB6F8, 0x080DB6FC, XV_POOL },
	{ 0x0800AD7E, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B130, XV_POOL },
	{ 0x080F2110, 0x080F2114, XV_POOL },
	{ 0x080F2114, 0x080F2120, XV_TABLE },
	{ 0x080F21C4, 0x080F21C8, XV_POOL },
	{ 0x080F21C8, 0x080F21DC, XV_TABLE },
	{ 0x080F22D2, 0x080F22D4, XV_ZERO },
	{ 0x080F22D4, 0x080F22D8, XV_POOL },
	{ 0x080F2310, 0x080F2314, XV_POOL },
	{ 0x080F2314, 0x080F2334, XV_TABLE },
};
static const XvPair thunderman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007990, 0x0800A10C },   /* project:project:thunderman, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, XV_FIGHT_FLAGS },   /* the battle's flags, bit 0 from the fight's second frame: his objects no state runs begin with his first own state, a frame into BN6's fight (FIGHT_GATED) */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009BF0, 0x0800CA8C },   /* project:project:thunderman, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* map:calls+bytes, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080124C8, 0x080198CE },   /* map:calls, LAYOUT */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x0801466A, 0x0801BE28 },   /* map:calls, DIFF (audited) */
	{ 0x080406A4, 0x0800A03C },   /* map:calls, DIFF (audited) */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm thunderman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800AD6A, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD6C, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C3914, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080C3942, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080C395A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C3984, THUMB_MOVS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C3A4E, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C3ABC, THUMB_MOVS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C3D86, THUMB_MOVS, 0, 0, 0x33, 0xE0 },   /* its companion's type 0x33 (the first kind): moved, the dispatch's 0xe0 */
	{ 0x080DAAB8, THUMB_MOVS, 2, 0, 0x2D, 0xCD },   /* its object's sprite: list 4 0x2d in BN4, list 4 0xcd in BN6 (copied) */
	{ 0x080DAAF2, THUMB_STRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DAC28, THUMB_MOVS, 0, 0, 0x6A, 0xEA },   /* its object's type 0x6a: moved, the dispatch's 0xea */
	{ 0x080DB2AC, THUMB_MOVS, 2, 0, 0x11, 0xCE },   /* its object's sprite: list 4 0x11 in BN4, list 4 0xce in BN6 (copied) */
	{ 0x080DB2F0, THUMB_STRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DB342, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DB39C, THUMB_MOVS, 0, 0, 0x49, 0xD0 },   /* its sound 0x148 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080DB39E, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x148 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080DB3B0, THUMB_MOVS, 0, 0, 0xB8, 0x33 },   /* its sound 0xb8: BN4's copied into BN6's empty slot 0x33, on its player 17 */
	{ 0x080DB3D2, THUMB_MOVS, 0, 0, 0x6F, 0xEB },   /* its object's type 0x6f: moved, the dispatch's 0xeb */
	{ 0x080DB420, THUMB_MOVS, 2, 0, 0x2E, 0xCF },   /* its object's sprite: list 4 0x2e in BN4, list 4 0xcf in BN6 (copied) */
	{ 0x080DB4A8, THUMB_MOVS, 0, 0, 0xAD, 0x32 },   /* its sound 0xad: BN4's copied into BN6's empty slot 0x32, on its player 26 */
	{ 0x080DB528, THUMB_MOVS, 0, 0, 0x70, 0xEC },   /* its object's type 0x70: moved, the dispatch's 0xec */
	{ 0x080DB568, THUMB_MOVS, 2, 0, 0x14, 0x9B },   /* its object's sprite: list 5 0x14 in BN4, 0x9b in BN6 (copied) */
	{ 0x080DB59C, THUMB_STRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DB5E2, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DB672, THUMB_MOVS, 0, 0, 0x44, 0x63 },   /* its sound 0x143 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080DB674, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x143 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080DB692, THUMB_MOVS, 4, 0, 0x47, 0x9B },   /* its effect: 0x47 in BN4, 0x9b in BN6 (moved) */
	{ 0x080DB6D2, THUMB_MOVS, 0, 0, 0x71, 0xED },   /* its object's type 0x71: moved, the dispatch's 0xed */
	{ 0x080F2100, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F21B4, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F2300, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
};
static const XvNumber thunderman_numbers[] = {
	{ 0x080C3D34, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080DB520, 0x04050301, 0x04050301 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, as 0x04050601 and 0x0405FF01): BN6's own attacks pass the same (its pools at 0x080E4A44 and 0x08101400) */
};
static const XvPair thunderman_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvType thunderman_types[] = {
	{ 3, 0xEA, XV_TYPE_MOVED, 0x6A },   /* BN4's third-kind 0x6a, moved, the dispatch's 0xea */
	{ 3, 0xEB, XV_TYPE_MOVED, 0x6F },   /* BN4's third-kind 0x6f, moved, the dispatch's 0xeb */
	{ 3, 0xEC, XV_TYPE_MOVED, 0x70 },   /* BN4's third-kind 0x70, moved, the dispatch's 0xec */
	{ 3, 0xED, XV_TYPE_MOVED, 0x71 },   /* BN4's third-kind 0x71, moved, the dispatch's 0xed */
	{ 1, 0xE0, XV_TYPE_MOVED, 0x33 },   /* BN4's first-kind 0x33, moved, the dispatch's 0xe0 */
};
static const XvRef thunderman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C38D5), OWN(0x080F20FD), OWN(0x080F21B1), OWN(0x080F22FD),
};
static const XvSprite thunderman_sprites[] = {
	{ 2, 0x06, 2, 0x45, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 4, 0x2D, 4, 0xCD, XN_BN4_ART + 0x0, 0x2000 },
	{ 4, 0x11, 4, 0xCE, XN_BN4_ART + 0x2000, 0x1000 },
	{ 4, 0x2E, 4, 0xCF, XN_BN4_ART + 0x3000, 0x800 },
	{ 5, 0x14, 5, 0x9B, XN_BN4_ART + 0x3800, 0x700 },
	{ 5, 0x13, 5, 0x9C, XN_BN4_ART + 0x3F00, 0xC00 },
};
static const XvId thunderman_effects[] = { { 0x47, 0x9B } };
static const XvSong thunderman_songs[] = {
	{ 0xAD, 0x32, XN_BN4_ART + 0x4B00, 0xB80 },   /* its sound 0xad, BN4's song copied */
	{ 0xB8, 0x33, XN_BN4_ART + 0x5680, 0x840 },   /* its sound 0xb8, BN4's song copied */
	{ 0x143, 0x63, XN_BN4_ART + 0x5EC0, 0x840 },   /* its sound 0x143, BN4's song copied */
	{ 0x148, 0xD0, XN_BN4_ART + 0x6700, 0x840 },   /* its sound 0x148, BN4's song copied */
};
static const XnSpawn thunderman_spawns[] = {
	{ OWN(0x080C3D85), XN_R4_ANY, 0x080C3888, 0x14, 0x00, 0x00, 0x00 },   /* 080C3874: its first-kind 0x33 */
};
static const XnInit thunderman_init = { thunderman_spawns, 1, false, false, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */


static const XNavi bn4_thunderman = {
	.code = {
		.name = "ThunderMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x32,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 53,
		.first_id = XN_BN4_FIRST_ID + 0x14,
		.home = XN_BN4_HOMES + 0x2800,
		.blocks = thunderman_blocks, .nblocks = (int)(sizeof thunderman_blocks / sizeof *thunderman_blocks),
		.data = thunderman_data, .ndata = (int)(sizeof thunderman_data / sizeof *thunderman_data),
		.calls = thunderman_calls, .ncalls = (int)(sizeof thunderman_calls / sizeof *thunderman_calls),
		.words = thunderman_words, .nwords = (int)(sizeof thunderman_words / sizeof *thunderman_words),
		.imms = thunderman_imms, .nimms = (int)(sizeof thunderman_imms / sizeof *thunderman_imms),
		.numbers = thunderman_numbers, .nnumbers = (int)(sizeof thunderman_numbers / sizeof *thunderman_numbers),
		.types = thunderman_types, .ntypes = (int)(sizeof thunderman_types / sizeof *thunderman_types),
		.states = thunderman_states, .nstates = (int)(sizeof thunderman_states / sizeof *thunderman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08011F78, .struct2 = 0x08011F78,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0x94, 0x95, 0x96, 0x97 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = thunderman_sprites, .nsprites = (int)(sizeof thunderman_sprites / sizeof *thunderman_sprites),
		.effects = thunderman_effects, .neffects = (int)(sizeof thunderman_effects / sizeof *thunderman_effects),
		.songs = thunderman_songs, .nsongs = (int)(sizeof thunderman_songs / sizeof *thunderman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x04000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &thunderman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's WindMan (its type 0x30 there, its enemy ids 136-139), as Navi AI 50 with ids 0x388-0x38b ---- */
/* interim: 080CCDC8: the first kind's 0x5C's state 4, step 0 (WindMan's companions': its sprite drawn again through BN4's tile buffer 0x02037810, a copy of 0x0800087C's and 0x08003578's): its init takes state 4 only where the battle state's +0x32 has no bit 0 (0x08007A8C) and its settings' +6 has 0x20 (0x080CCD1E-0x080CCD2E), else 0 or 8; kept as BN4's bytes, unported (assumed unreached in a plain battle) */

static const XvBlock windman_blocks[] = {
	{ 0x080C3234, 0x080C355C, XN_BN4_CODE + 0x2B40, 0x806DFC0Fu },
	{ 0x080CCC9C, 0x080CCF5C, XN_BN4_CODE + 0x2E70, 0xBEC868D2u },
	{ 0x080DA430, 0x080DA6B4, XN_BN4_CODE + 0x3130, 0x45D32406u },
	{ 0x080D9FA0, 0x080DA220, XN_BN4_CODE + 0x33C0, 0x3A7A5B86u },
	{ 0x080D9C58, 0x080D9DDC, XN_BN4_CODE + 0x3640, 0x7E33F5B9u },
	{ 0x080CCC94, 0x080CCC9C, XN_BN4_CODE + 0x37D0, 0xD258FE18u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x37E2, 0x793106FEu },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0x3BF2, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0x3C10, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0x3C20, 0xDCE85B3Du },
	{ 0x080F0AF8, 0x080F0B1C, XN_BN4_CODE + 0x3C50, 0x7E2518A1u },
	{ 0x080F0B1C, 0x080F0B6C, XN_BN4_CODE + 0x3C80, 0xA36A16DCu },
	{ 0x080F0B6C, 0x080F0BAA, XN_BN4_CODE + 0x3CD0, 0x2E5D6477u },
	{ 0x080F0BAA, 0x080F0BCE, XN_BN4_CODE + 0x3D12, 0xDD30CAB8u },
	{ 0x080F0BCE, 0x080F0BF4, XN_BN4_CODE + 0x3D42, 0xAC8D5279u },
	{ 0x080F0BF4, 0x080F0C1E, XN_BN4_CODE + 0x3D70, 0x3930D66Cu },
	{ 0x080F0C1E, 0x080F0C80, XN_BN4_CODE + 0x3DA2, 0x63E6371Fu },
	{ 0x080F0C80, 0x080F0C9E, XN_BN4_CODE + 0x3E10, 0xC504D80Cu },
	{ 0x080F0C9E, 0x080F0CC8, XN_BN4_CODE + 0x3E32, 0x97105168u },
	{ 0x080F0CC8, 0x080F0D0A, XN_BN4_CODE + 0x3E60, 0x0E84351Du },
	{ 0x080F0D0A, 0x080F0D56, XN_BN4_CODE + 0x3EB2, 0x8335BA75u },
	{ 0x080F0D56, 0x080F0D9E, XN_BN4_CODE + 0x3F02, 0xA353C10Cu },
	{ 0x080F0D9E, 0x080F0DC4, XN_BN4_CODE + 0x3F52, 0x36CD75B4u },
	{ 0x080F0DC4, 0x080F0DEC, XN_BN4_CODE + 0x3F80, 0x2D75A9CCu },
	{ 0x080F0DEC, 0x080F0E1A, XN_BN4_CODE + 0x3FB0, 0x04380CBFu },
	{ 0x080F0E1A, 0x080F0E28, XN_BN4_CODE + 0x3FE2, 0x17E9C5AAu },
	{ 0x080F0E28, 0x080F0E80, XN_BN4_CODE + 0x3FF0, 0xBDB40846u },
	{ 0x080F0E80, 0x080F0EA6, XN_BN4_CODE + 0x4050, 0x3A0A5E3Cu },
	{ 0x080F0EA6, 0x080F0F1C, XN_BN4_CODE + 0x4082, 0xF0515411u },
	{ 0x080F0F1C, 0x080F0F64, XN_BN4_CODE + 0x4100, 0x1EBAB1B9u },
};
static const XvData windman_data[] = {
	{ 0x080C3234, 0x080C3246, XV_ZERO },
	{ 0x080C3246, 0x080C3248, XV_RAW },
	{ 0x080C3248, 0x080C3320, XV_ZERO },
	{ 0x080C337C, 0x080C3380, XV_POOL },
	{ 0x080C3380, 0x080C3390, XV_TABLE },
	{ 0x080C340C, 0x080C3414, XV_POOL },
	{ 0x080C3414, 0x080C341C, XV_RAW },
	{ 0x080C347A, 0x080C347C, XV_RAW },
	{ 0x080C347C, 0x080C3488, XV_POOL },
	{ 0x080C3488, 0x080C3498, XV_RAW },
	{ 0x080C34DC, 0x080C34E8, XV_POOL },
	{ 0x080C34E8, 0x080C34F4, XV_RAW },
	{ 0x080C3538, 0x080C3540, XV_POOL },
	{ 0x080C3540, 0x080C3548, XV_RAW },
	{ 0x080C3548, 0x080C355C, XV_POOL },
	{ 0x080CCCAA, 0x080CCCAC, XV_RAW },
	{ 0x080CCCAC, 0x080CCCB0, XV_POOL },
	{ 0x080CCCB0, 0x080CCCBC, XV_TABLE },
	{ 0x080CCD38, 0x080CCD3C, XV_POOL },
	{ 0x080CCD88, 0x080CCD8C, XV_POOL },
	{ 0x080CCD8C, 0x080CCD98, XV_TABLE },
	{ 0x080CCDB8, 0x080CCDBC, XV_POOL },
	{ 0x080CCDBC, 0x080CCDC8, XV_TABLE },
	{ 0x080CCDC8, 0x080CCE40, XV_RAW },
	{ 0x080CCEB6, 0x080CCEB8, XV_RAW },
	{ 0x080CCEB8, 0x080CCEBC, XV_POOL },
	{ 0x080CCEBC, 0x080CCECC, XV_TABLE },
	{ 0x080CCF54, 0x080CCF5C, XV_RAW },
	{ 0x080DA442, 0x080DA444, XV_RAW },
	{ 0x080DA444, 0x080DA448, XV_POOL },
	{ 0x080DA448, 0x080DA454, XV_TABLE },
	{ 0x080DA50E, 0x080DA510, XV_RAW },
	{ 0x080DA510, 0x080DA514, XV_POOL },
	{ 0x080DA514, 0x080DA524, XV_TABLE },
	{ 0x080DA6B0, 0x080DA6B4, XV_POOL },
	{ 0x080D9FB8, 0x080D9FBC, XV_POOL },
	{ 0x080D9FBC, 0x080D9FC8, XV_TABLE },
	{ 0x080DA09E, 0x080DA0AA, XV_RAW },
	{ 0x080DA0B4, 0x080DA0BC, XV_POOL },
	{ 0x080DA0BC, 0x080DA0CC, XV_TABLE },
	{ 0x080DA21E, 0x080DA220, XV_RAW },
	{ 0x080D9C70, 0x080D9C74, XV_POOL },
	{ 0x080D9C74, 0x080D9C80, XV_TABLE },
	{ 0x080D9D64, 0x080D9D70, XV_RAW },
	{ 0x080D9D7A, 0x080D9D7C, XV_RAW },
	{ 0x080D9D7C, 0x080D9D84, XV_POOL },
	{ 0x080D9D84, 0x080D9D88, XV_TABLE },
	{ 0x080CCC94, 0x080CCC9C, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080F0B0C, 0x080F0B10, XV_POOL },
	{ 0x080F0B10, 0x080F0B1C, XV_TABLE },
	{ 0x080F0BE2, 0x080F0BE4, XV_ZERO },
	{ 0x080F0BE4, 0x080F0BE8, XV_POOL },
	{ 0x080F0BE8, 0x080F0BF4, XV_TABLE },
	{ 0x080F0C7A, 0x080F0C7C, XV_ZERO },
	{ 0x080F0C7C, 0x080F0C80, XV_POOL },
	{ 0x080F0CB2, 0x080F0CB4, XV_ZERO },
	{ 0x080F0CB4, 0x080F0CB8, XV_POOL },
	{ 0x080F0CB8, 0x080F0CC8, XV_TABLE },
	{ 0x080F0DD8, 0x080F0DDC, XV_POOL },
	{ 0x080F0DDC, 0x080F0DEC, XV_TABLE },
	{ 0x080F0EE0, 0x080F0EE8, XV_POOL },
	{ 0x080F0EE8, 0x080F0EF0, XV_POOL },
	{ 0x080F0EF0, 0x080F0F1C, XV_RAW },
	{ 0x080F0F36, 0x080F0F38, XV_ZERO },
	{ 0x080F0F38, 0x080F0F40, XV_POOL },
	{ 0x080F0F40, 0x080F0F48, XV_POOL },
	{ 0x080F0F48, 0x080F0F64, XV_RAW },
};
static const XvPair windman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x080019C0, 0x0800139A },   /* map:calls, LAYOUT */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002DF8, 0x08002D8C },   /* map:bytes, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002F54, 0x08002F02 },   /* project:fireman, SAME */
	{ 0x08002F90, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078A8, 0x08009FF8 },   /* map:bytes, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009E98, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
	{ 0x0800F8AC, 0x08015DF0 },   /* map:bytes, SAME */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
	{ 0x08010F08, 0x080175B8 },   /* BN4's generic Navi state 4, its own state 4's tail: BN6's generic Navi state 4 (paralysed), AIMED (audited) */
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
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E68F8, 0x080E666C },   /* project:windman, DIFF (audited) */
	{ 0x080E69BC, 0x080E6750 },   /* map:bytes, SAME */
};
static const XvImm windman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C335C, THUMB_MOVS, 6, 0, 0x64, 0x80 },   /* its AI data's +0x64 in BN4, +0x80 in BN6 (AI_BLOCKS) */
	{ 0x080C3360, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C3404, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C3430, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C3472, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080C34AC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C34D4, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080C3508, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C3530, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080CCD2E, THUMB_MOVS, 2, 0, 0x4, 0x0 },   /* its companion's mode 4 (its appear through BN4's tile buffer, unported) run as its mode 0 */
	{ 0x080CCF38, THUMB_MOVS, 0, 0, 0x5C, 0xE1 },   /* its companion's type 0x5c (the first kind): moved, the dispatch's 0xe1 */
	{ 0x080D9C84, THUMB_MOVS, 2, 0, 0x2A, 0xD2 },   /* its object's sprite: list 4 0x2a in BN4, list 4 0xd2 in BN6 (copied) */
	{ 0x080D9CC0, THUMB_MOVS, 0, 0, 0xB2, 0x32 },   /* its sound 0xb2: BN4's copied into BN6's empty slot 0x32, on its player 21 */
	{ 0x080D9D1A, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D9D48, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D9D56, THUMB_MOVS, 4, 0, 0x0, 0x9C },   /* its effect: 0x0 in BN4, 0x9c in BN6 (moved) */
	{ 0x080D9D5C, THUMB_MOVS, 0, 0, 0xC8, 0x33 },   /* its sound 0xc8: BN4's copied into BN6's empty slot 0x33, on its player 11 */
	{ 0x080D9DB6, THUMB_MOVS, 0, 0, 0x63, 0xEE },   /* its object's type 0x63: moved, the dispatch's 0xee */
	{ 0x080D9DC8, THUMB_STRB, 2, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9FCC, THUMB_MOVS, 2, 0, 0x2B, 0xD3 },   /* its object's sprite: list 4 0x2b in BN4, list 4 0xd3 in BN6 (copied) */
	{ 0x080DA054, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DA082, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080DA090, THUMB_MOVS, 4, 0, 0x0, 0x9C },   /* its effect: 0x0 in BN4, 0x9c in BN6 (moved) */
	{ 0x080DA096, THUMB_MOVS, 0, 0, 0xC8, 0x33 },   /* its sound 0xc8: BN4's copied into BN6's empty slot 0x33, on its player 11 */
	{ 0x080DA0D4, THUMB_MOVS, 0, 0, 0x34, 0xD0 },   /* its sound 0x133 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080DA0D6, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x133 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080DA1E6, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080DA1FA, THUMB_MOVS, 0, 0, 0x65, 0xEF },   /* its object's type 0x65: moved, the dispatch's 0xef */
	{ 0x080DA20A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DA46A, THUMB_MOVS, 2, 0, 0x2F, 0xD4 },   /* its object's sprite: list 4 0x2f in BN4, list 4 0xd4 in BN6 (copied) */
	{ 0x080DA4A4, THUMB_MOVS, 0, 0, 0x27, 0x63 },   /* its sound 0x126 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080DA4A6, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x126 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080DA4E6, THUMB_LDR, 0, 2, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DA5E0, THUMB_LDRB, 0, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080DA694, THUMB_MOVS, 0, 0, 0x67, 0xF0 },   /* its object's type 0x67: moved, the dispatch's 0xf0 */
	{ 0x080DA6A0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080F0AFC, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F0BD2, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F0CA2, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F0DC8, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
};
static const XvPair windman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte windman_bytes[] = {
	{ 0x080CCC99, 0x28, 0xD0 },   /* its table's kind 2: list 4 0x28 in BN4, 0xd0 copied */
	{ 0x080CCC9B, 0x29, 0xD1 },   /* its table's kind 3: list 4 0x29 in BN4, 0xd1 copied */
};
static const XvType windman_types[] = {
	{ 3, 0xEE, XV_TYPE_MOVED, 0x63 },   /* BN4's third-kind 0x63, moved, the dispatch's 0xee */
	{ 3, 0xEF, XV_TYPE_MOVED, 0x65 },   /* BN4's third-kind 0x65, moved, the dispatch's 0xef */
	{ 3, 0xF0, XV_TYPE_MOVED, 0x67 },   /* BN4's third-kind 0x67, moved, the dispatch's 0xf0 */
	{ 1, 0xE1, XV_TYPE_MOVED, 0x5C },   /* BN4's first-kind 0x5c, moved, the dispatch's 0xe1 */
};
static const XvRef windman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), OWN(0x080C3321), OWN(0x080C333D), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C3359), OWN(0x080F0AF9), OWN(0x080F0BCF), OWN(0x080F0C9F), OWN(0x080F0DC5),
};
static const XvSprite windman_sprites[] = {
	{ 2, 0x03, 2, 0x42, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 4, 0x28, 4, 0xD0, XN_BN4_ART + 0x0, 0x800 },
	{ 4, 0x29, 4, 0xD1, XN_BN4_ART + 0x800, 0x800 },
	{ 4, 0x2A, 4, 0xD2, XN_BN4_ART + 0x1000, 0x800 },
	{ 4, 0x2B, 4, 0xD3, XN_BN4_ART + 0x1800, 0x800 },
	{ 4, 0x2F, 4, 0xD4, XN_BN4_ART + 0x2000, 0x1000 },
	{ 5, 0x00, 5, 0x9D, XN_BN4_ART + 0x3000, 0x1C00 },
};
static const XvId windman_effects[] = { { 0x00, 0x9C }, { 0x15, 0x90 } };
static const XvSong windman_songs[] = {
	{ 0xB2, 0x32, XN_BN4_ART + 0x4C00, 0x1640 },   /* its sound 0xb2, BN4's song copied */
	{ 0xC8, 0x33, XN_BN4_ART + 0x6240, 0xB40 },   /* its sound 0xc8, BN4's song copied */
	{ 0x126, 0x63, XN_BN4_ART + 0x6D80, 0x1F00 },   /* its sound 0x126, BN4's song copied */
	{ 0x133, 0xD0, XN_BN4_ART + 0x8C80, 0x16C0 },   /* its sound 0x133, BN4's song copied */
};
static const XnSpawn windman_spawns[] = {
	{ OWN(0x080CCF35), 0x2, 0x00000000, 0x00, 0x60, 0x60, 0x00 },   /* 080C3292: its first-kind 0x5c */
	{ OWN(0x080CCF35), 0x3, 0x00000000, 0x00, 0x60, 0x60, 0x64 },   /* 080C32A2: its first-kind 0x5c */
};
static const XnInit windman_init = { windman_spawns, 2, true, false, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */


static const XNavi bn4_windman = {
	.code = {
		.name = "WindMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x30,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 50,
		.first_id = XN_BN4_FIRST_ID + 0x8,
		.home = XN_BN4_HOMES + 0x1000,
		.blocks = windman_blocks, .nblocks = (int)(sizeof windman_blocks / sizeof *windman_blocks),
		.data = windman_data, .ndata = (int)(sizeof windman_data / sizeof *windman_data),
		.calls = windman_calls, .ncalls = (int)(sizeof windman_calls / sizeof *windman_calls),
		.words = windman_words, .nwords = (int)(sizeof windman_words / sizeof *windman_words),
		.imms = windman_imms, .nimms = (int)(sizeof windman_imms / sizeof *windman_imms),
		.bytes = windman_bytes, .nbytes = (int)(sizeof windman_bytes / sizeof *windman_bytes),
		.types = windman_types, .ntypes = (int)(sizeof windman_types / sizeof *windman_types),
		.states = windman_states, .nstates = (int)(sizeof windman_states / sizeof *windman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08011EE8, .struct2 = 0x08011EE8,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0x88, 0x89, 0x8A, 0x8B },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x06 },
		.sprites = windman_sprites, .nsprites = (int)(sizeof windman_sprites / sizeof *windman_sprites),
		.effects = windman_effects, .neffects = (int)(sizeof windman_effects / sizeof *windman_effects),
		.songs = windman_songs, .nsongs = (int)(sizeof windman_songs / sizeof *windman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x04000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &windman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's FireMan (its type 0xc there, its enemy ids 144-147), as Navi AI 52 with ids 0x390-0x393 ---- */
/* interim: its sound 0x8f plays 1 of its 2 tracks: BN6's player 30 has 1 where BN4's has 2 (BN6_MPLAYS against BN4_MPLAYS), the rest let go as BN6's MPlayStart starts no more tracks than its player has */

static const XvBlock fireman_blocks[] = {
	{ 0x080B7DB4, 0x080B820C, XN_BN4_CODE + 0x4150, 0x6A76CB41u },
	{ 0x080CC3D8, 0x080CC624, XN_BN4_CODE + 0x45B0, 0xCFB85A08u },
	{ 0x080D0FFC, 0x080D10D0, XN_BN4_CODE + 0x4800, 0xD14BD3EDu },
	{ 0x080CFF80, 0x080D014E, XN_BN4_CODE + 0x48E0, 0x12544EF6u },
	{ 0x080D014E, 0x080D02F8, XN_BN4_CODE + 0x4AB2, 0xEED2A840u },
	{ 0x080CE2D8, 0x080CE4D0, XN_BN4_CODE + 0x4C60, 0x00B1870Eu },
	{ 0x080D0BBC, 0x080D0D64, XN_BN4_CODE + 0x4E60, 0x8906650Cu },
	{ 0x080CE4D0, 0x080CE6E0, XN_BN4_CODE + 0x5010, 0x842E9CE2u },
	{ 0x080B7D98, 0x080B7DB4, XN_BN4_CODE + 0x5220, 0xA9730ED9u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x5242, 0x793106FEu },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0x5652, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0x5670, 0xA9D6138Du },
	{ 0x0800C9FC, 0x0800CA28, XN_BN4_CODE + 0x5680, 0x3A5341C2u },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0x56B0, 0xDCE85B3Du },
	{ 0x0800F734, 0x0800F780, XN_BN4_CODE + 0x56E0, 0x0198FB6Eu },
	{ 0x08014446, 0x0801447A, XN_BN4_CODE + 0x5732, 0x6AADAE25u },
	{ 0x080EDD2E, 0x080EDD54, XN_BN4_CODE + 0x5772, 0xE0FEDFDBu },
	{ 0x080EDD54, 0x080EDDA4, XN_BN4_CODE + 0x57A0, 0x044A19FDu },
	{ 0x080EDDA4, 0x080EDDEA, XN_BN4_CODE + 0x57F0, 0xB569EFE0u },
	{ 0x080EDDEA, 0x080EDE0E, XN_BN4_CODE + 0x5842, 0x8D466920u },
	{ 0x080F077C, 0x080F0782, XN_BN4_CODE + 0x5870, 0x4A7133B7u },
	{ 0x080F1810, 0x080F1834, XN_BN4_CODE + 0x5880, 0x8E543822u },
	{ 0x080F1834, 0x080F1848, XN_BN4_CODE + 0x58B0, 0xE4B8125Au },
	{ 0x080F1848, 0x080F18CA, XN_BN4_CODE + 0x58D0, 0xDD103622u },
	{ 0x080F18CA, 0x080F18F4, XN_BN4_CODE + 0x5962, 0x47D27B46u },
	{ 0x080F18F4, 0x080F1918, XN_BN4_CODE + 0x5990, 0x1E8EC382u },
	{ 0x080F1918, 0x080F1948, XN_BN4_CODE + 0x59C0, 0x61728EEAu },
	{ 0x080F1948, 0x080F19A8, XN_BN4_CODE + 0x59F0, 0x40750D73u },
	{ 0x080F19A8, 0x080F19D6, XN_BN4_CODE + 0x5A50, 0xE1F51CE0u },
	{ 0x080F19D6, 0x080F19FC, XN_BN4_CODE + 0x5A82, 0xA6CAAB71u },
	{ 0x080F19FC, 0x080F1A3A, XN_BN4_CODE + 0x5AB0, 0x7C0EA509u },
	{ 0x080F1A3A, 0x080F1A82, XN_BN4_CODE + 0x5AF2, 0xC0E4B18Bu },
	{ 0x080F1A82, 0x080F1AAC, XN_BN4_CODE + 0x5B42, 0x1725092Fu },
	{ 0x080F1AAC, 0x080F1AD0, XN_BN4_CODE + 0x5B70, 0xA812514Bu },
	{ 0x080F1AD0, 0x080F1AF6, XN_BN4_CODE + 0x5BA0, 0xF7DA1FF7u },
	{ 0x080F1AF6, 0x080F1B3E, XN_BN4_CODE + 0x5BD2, 0xC32FB049u },
	{ 0x080F1B3E, 0x080F1B68, XN_BN4_CODE + 0x5C22, 0x33C1CD7Du },
	{ 0x080F1B68, 0x080F1B70, XN_BN4_CODE + 0x5C50, 0xF4AF7FC1u },
	{ 0x080F1B70, 0x080F1C44, XN_BN4_CODE + 0x5C60, 0x182E2204u },
	{ 0x080F1C44, 0x080F1C50, XN_BN4_CODE + 0x5D40, 0x72B92A5Fu },
	{ 0x080F1C50, 0x080F1C60, XN_BN4_CODE + 0x5D50, 0x0AE0F513u },
	{ 0x080F1C60, 0x080F1CB2, XN_BN4_CODE + 0x5D60, 0xAD6236D8u },
	{ 0x080F1CB2, 0x080F1D4C, XN_BN4_CODE + 0x5DC2, 0x753C82C3u },
	{ 0x080F1D4C, 0x080F1D98, XN_BN4_CODE + 0x5E60, 0x7FE65FDEu },
	{ 0x080F1D98, 0x080F1DC4, XN_BN4_CODE + 0x5EB0, 0xB3CAF049u },
};
static const XvData fireman_data[] = {
	{ 0x080B7DB4, 0x080B7DC2, XV_ZERO },
	{ 0x080B7DC2, 0x080B7DC4, XV_RAW },
	{ 0x080B7DC4, 0x080B7E8C, XV_ZERO },
	{ 0x080B7EDE, 0x080B7EE0, XV_RAW },
	{ 0x080B7EE0, 0x080B7EE4, XV_POOL },
	{ 0x080B7EE4, 0x080B7EF8, XV_TABLE },
	{ 0x080B7FBA, 0x080B7FBC, XV_RAW },
	{ 0x080B7FBC, 0x080B7FC0, XV_POOL },
	{ 0x080B7FCE, 0x080B7FD0, XV_RAW },
	{ 0x080B7FD0, 0x080B7FD4, XV_POOL },
	{ 0x080B7FD4, 0x080B7FDC, XV_TABLE },
	{ 0x080B800C, 0x080B8010, XV_POOL },
	{ 0x080B8030, 0x080B8038, XV_POOL },
	{ 0x080B8046, 0x080B8048, XV_RAW },
	{ 0x080B8048, 0x080B804C, XV_POOL },
	{ 0x080B804C, 0x080B8054, XV_TABLE },
	{ 0x080B8084, 0x080B8088, XV_POOL },
	{ 0x080B80AE, 0x080B80B0, XV_RAW },
	{ 0x080B80B0, 0x080B80BC, XV_POOL },
	{ 0x080B80CA, 0x080B80CC, XV_RAW },
	{ 0x080B80CC, 0x080B80D0, XV_POOL },
	{ 0x080B80D0, 0x080B80D8, XV_TABLE },
	{ 0x080B8106, 0x080B8108, XV_RAW },
	{ 0x080B8108, 0x080B810C, XV_POOL },
	{ 0x080B8128, 0x080B812C, XV_POOL },
	{ 0x080B813A, 0x080B813C, XV_RAW },
	{ 0x080B813C, 0x080B8140, XV_POOL },
	{ 0x080B8140, 0x080B8148, XV_TABLE },
	{ 0x080B8178, 0x080B817C, XV_POOL },
	{ 0x080B819C, 0x080B81A0, XV_POOL },
	{ 0x080B81A8, 0x080B81AC, XV_POOL },
	{ 0x080B81AC, 0x080B81B0, XV_RAW },
	{ 0x080B81C2, 0x080B81C4, XV_RAW },
	{ 0x080B81C4, 0x080B81F8, XV_POOL },
	{ 0x080B81F8, 0x080B820C, XV_RAW },
	{ 0x080CC3E6, 0x080CC3E8, XV_RAW },
	{ 0x080CC3E8, 0x080CC3EC, XV_POOL },
	{ 0x080CC3EC, 0x080CC3F8, XV_TABLE },
	{ 0x080CC4C2, 0x080CC4C4, XV_RAW },
	{ 0x080CC4C4, 0x080CC4C8, XV_POOL },
	{ 0x080CC4C8, 0x080CC4D4, XV_TABLE },
	{ 0x080CC4FC, 0x080CC500, XV_POOL },
	{ 0x080CC500, 0x080CC50C, XV_POOL },
	{ 0x080CC50C, 0x080CC5B4, XV_RAW },
	{ 0x080CC614, 0x080CC61A, XV_RAW },
	{ 0x080D100A, 0x080D100C, XV_RAW },
	{ 0x080D100C, 0x080D1010, XV_POOL },
	{ 0x080D1010, 0x080D101C, XV_TABLE },
	{ 0x080D109C, 0x080D10A0, XV_POOL },
	{ 0x080D10A0, 0x080D10B0, XV_RAW },
	{ 0x080CFF92, 0x080CFF94, XV_RAW },
	{ 0x080CFF94, 0x080CFF98, XV_POOL },
	{ 0x080CFF98, 0x080CFFA4, XV_TABLE },
	{ 0x080D002E, 0x080D0030, XV_RAW },
	{ 0x080D0030, 0x080D0034, XV_POOL },
	{ 0x080D0034, 0x080D0040, XV_TABLE },
	{ 0x080D00D8, 0x080D014E, XV_RAW },
	{ 0x080D0160, 0x080D0164, XV_POOL },
	{ 0x080D0164, 0x080D0170, XV_TABLE },
	{ 0x080D022E, 0x080D0230, XV_RAW },
	{ 0x080D0230, 0x080D0234, XV_POOL },
	{ 0x080D026C, 0x080D0270, XV_POOL },
	{ 0x080D0270, 0x080D0278, XV_TABLE },
	{ 0x080CE2F6, 0x080CE2F8, XV_RAW },
	{ 0x080CE2F8, 0x080CE2FC, XV_POOL },
	{ 0x080CE2FC, 0x080CE308, XV_TABLE },
	{ 0x080CE440, 0x080CE444, XV_POOL },
	{ 0x080CE444, 0x080CE44C, XV_TABLE },
	{ 0x080D0BCE, 0x080D0BD0, XV_RAW },
	{ 0x080D0BD0, 0x080D0BD4, XV_POOL },
	{ 0x080D0BD4, 0x080D0BE0, XV_TABLE },
	{ 0x080D0C90, 0x080D0C94, XV_POOL },
	{ 0x080D0C94, 0x080D0C9C, XV_TABLE },
	{ 0x080D0D5E, 0x080D0D60, XV_RAW },
	{ 0x080D0D60, 0x080D0D64, XV_POOL },
	{ 0x080CE4E2, 0x080CE4E4, XV_RAW },
	{ 0x080CE4E4, 0x080CE4E8, XV_POOL },
	{ 0x080CE4E8, 0x080CE4F4, XV_TABLE },
	{ 0x080CE5AE, 0x080CE6E0, XV_RAW },
	{ 0x080B7D98, 0x080B7DB4, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0800F76C, 0x0800F770, XV_POOL },
	{ 0x0800F770, 0x0800F780, XV_RAW },
	{ 0x080EDD42, 0x080EDD44, XV_ZERO },
	{ 0x080EDD44, 0x080EDD48, XV_POOL },
	{ 0x080EDD48, 0x080EDD54, XV_TABLE },
	{ 0x080F1824, 0x080F1828, XV_POOL },
	{ 0x080F1828, 0x080F1834, XV_TABLE },
	{ 0x080F1908, 0x080F190C, XV_POOL },
	{ 0x080F190C, 0x080F1918, XV_TABLE },
	{ 0x080F19A2, 0x080F19A4, XV_ZERO },
	{ 0x080F19A4, 0x080F19A8, XV_POOL },
	{ 0x080F19EA, 0x080F19EC, XV_ZERO },
	{ 0x080F19EC, 0x080F19F0, XV_POOL },
	{ 0x080F19F0, 0x080F19FC, XV_TABLE },
	{ 0x080F1AC0, 0x080F1AC4, XV_POOL },
	{ 0x080F1AC4, 0x080F1AD0, XV_TABLE },
	{ 0x080F1C1A, 0x080F1C1C, XV_ZERO },
	{ 0x080F1C1C, 0x080F1C24, XV_POOL },
	{ 0x080F1C24, 0x080F1C44, XV_RAW },
	{ 0x080F1D38, 0x080F1D3C, XV_POOL },
	{ 0x080F1D3C, 0x080F1D4C, XV_RAW },
	{ 0x080F1D84, 0x080F1D88, XV_POOL },
	{ 0x080F1D88, 0x080F1D98, XV_RAW },
	{ 0x080F1DAE, 0x080F1DB0, XV_ZERO },
	{ 0x080F1DB0, 0x080F1DB4, XV_POOL },
	{ 0x080F1DB4, 0x080F1DC4, XV_RAW },
};
static const XvPair fireman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001956, 0x08001330 },   /* map:bytes, SAME */
	{ 0x080019C0, 0x0800139A },   /* map:calls, LAYOUT */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002DF8, 0x08002D8C },   /* map:bytes, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002F54, 0x08002F02 },   /* project:fireman, SAME */
	{ 0x08002F90, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* map:calls+bytes, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800A1AE, 0x0800D086 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
	{ 0x08010F08, 0x080175B8 },   /* BN4's generic Navi state 4, its own state 4's tail: BN6's generic Navi state 4 (paralysed), AIMED (audited) */
	{ 0x08010FAE, 0x080178B6 },   /* BN4's generic Navi state 5, its own state 5's tail: BN6's generic Navi state 5 (dragged), AIMED (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x08012886, 0x08019F86 },   /* project:fireman, LAYOUT */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm fireman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA06, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA1E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B7ECC, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080B7ED0, THUMB_ADDS, 6, 0, 0x64, 0x80 },   /* its AI data's +0x64 in BN4, +0x80 in BN6 (AI_BLOCKS) */
	{ 0x080B7F40, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B8004, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B8028, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080B807C, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B80A6, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080B80F8, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B8120, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 set (BN4_SET_ACTION's r0) */
	{ 0x080B8170, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B8194, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080CC464, THUMB_MOVS, 2, 0, 0x4, 0x0 },   /* its companion's mode 4 (its appear through BN4's tile buffer, unported) run as its mode 0 */
	{ 0x080CC5F8, THUMB_MOVS, 0, 0, 0x57, 0xE2 },   /* its companion's type 0x57 (the first kind): moved, the dispatch's 0xe2 */
	{ 0x080CE31C, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080CE31E, THUMB_MOVS, 2, 0, 0xE, 0xD5 },   /* its object's sprite: list 3 0xe in BN4, list 4 0xd5 in BN6 (copied) */
	{ 0x080CE358, THUMB_LDRB, 0, 5, 0xE, 0xF },   /* its palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element) */
	{ 0x080CE3D2, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE47E, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE486, THUMB_LDRB, 7, 5, 0xE, 0xF },   /* its palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element) */
	{ 0x080CE4A0, THUMB_MOVS, 0, 0, 0x9, 0xF1 },   /* its object's type 0x9: moved, the dispatch's 0xf1 */
	{ 0x080CE4B0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE4BC, THUMB_STRB, 7, 0, 0xE, 0xF },   /* the object it spawned: palette: BN4 +0x0E, BN6 +0x0F (its +0x0E the element) */
	{ 0x080CE4F6, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080CE4F8, THUMB_MOVS, 2, 0, 0x11, 0xD6 },   /* its object's sprite: list 3 0x11 in BN4, list 4 0xd6 in BN6 (copied) */
	{ 0x080CE544, THUMB_MOVS, 0, 0, 0xA9, 0x63 },   /* its sound 0xa9: BN4's copied into BN6's empty slot 0x63, on its player 9 */
	{ 0x080CE570, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE592, THUMB_MOVS, 0, 0, 0xA, 0xF2 },   /* its object's type 0xa: moved, the dispatch's 0xf2 */
	{ 0x080CE5A2, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CFFAE, THUMB_MOVS, 2, 0, 0xA, 0xD8 },   /* its object's sprite: list 4 0xa in BN4, list 4 0xd8 in BN6 (copied) */
	{ 0x080CFFF8, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's empty slot 0x36, on its player 9 */
	{ 0x080D0014, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D00BC, THUMB_MOVS, 0, 0, 0x19, 0xF3 },   /* its object's type 0x19: moved, the dispatch's 0xf3 */
	{ 0x080D00CC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D01C2, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D021C, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's empty slot 0x36, on its player 9 */
	{ 0x080D0248, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D02DE, THUMB_MOVS, 0, 0, 0x1A, 0xF4 },   /* its object's type 0x1a: moved, the dispatch's 0xf4 */
	{ 0x080D0BE2, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080D0BE4, THUMB_MOVS, 2, 0, 0x2, 0xD7 },   /* its object's sprite: list 3 0x2 in BN4, list 4 0xd7 in BN6 (copied) */
	{ 0x080D0C64, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D0C80, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D0CE0, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D0D2E, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D0D46, THUMB_MOVS, 0, 0, 0x1F, 0xF5 },   /* its object's type 0x1f: moved, the dispatch's 0xf5 */
	{ 0x080D0D58, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D1036, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's empty slot 0x36, on its player 9 */
	{ 0x080D107E, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D10B4, THUMB_MOVS, 0, 0, 0x21, 0xF6 },   /* its object's type 0x21: moved, the dispatch's 0xf6 */
	{ 0x080D10C4, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EDD32, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F1814, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F18AA, THUMB_MOVS, 0, 0, 0x8F, 0x32 },   /* its sound 0x8f: BN4's copied into BN6's empty slot 0x32, on its player 30 */
	{ 0x080F18F8, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F198E, THUMB_MOVS, 0, 0, 0xA8, 0x33 },   /* its sound 0xa8: BN4's copied into BN6's empty slot 0x33, on its player 9 */
	{ 0x080F19CC, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080F19DA, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F1AB0, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F1B02, THUMB_MOVS, 0, 0, 0xC0, 0xD0 },   /* its sound 0xc0: BN4's copied into BN6's empty slot 0xd0, on its player 27 */
};
static const XvPair fireman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvType fireman_types[] = {
	{ 3, 0xF1, XV_TYPE_MOVED, 0x09 },   /* BN4's third-kind 0x9, moved, the dispatch's 0xf1 */
	{ 3, 0xF2, XV_TYPE_MOVED, 0x0A },   /* BN4's third-kind 0xa, moved, the dispatch's 0xf2 */
	{ 3, 0xF3, XV_TYPE_MOVED, 0x19 },   /* BN4's third-kind 0x19, moved, the dispatch's 0xf3 */
	{ 3, 0xF4, XV_TYPE_MOVED, 0x1A },   /* BN4's third-kind 0x1a, moved, the dispatch's 0xf4 */
	{ 3, 0xF5, XV_TYPE_MOVED, 0x1F },   /* BN4's third-kind 0x1f, moved, the dispatch's 0xf5 */
	{ 3, 0xF6, XV_TYPE_MOVED, 0x21 },   /* BN4's third-kind 0x21, moved, the dispatch's 0xf6 */
	{ 1, 0xE2, XV_TYPE_MOVED, 0x57 },   /* BN4's first-kind 0x57, moved, the dispatch's 0xe2 */
};
static const XvRef fireman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), OWN(0x080B7E8D), OWN(0x080B7EA1), OWN(0x080B7EB5), BN6(0x08017689), BN6(0x08017769), OWN(0x080B7EC9), OWN(0x080EDD2F), OWN(0x080F1811), OWN(0x080F18F5), OWN(0x080F19D7), OWN(0x080F1AAD),
};
static const XvSprite fireman_sprites[] = {
	{ 2, 0x05, 2, 0x44, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 3, 0x0E, 4, 0xD5, XN_BN4_ART + 0x0, 0x1000 },
	{ 3, 0x11, 4, 0xD6, XN_BN4_ART + 0x1000, 0x1000 },
	{ 3, 0x02, 4, 0xD7, XN_BN4_ART + 0x2000, 0x1000 },
	{ 4, 0x0A, 4, 0xD8, XN_BN4_ART + 0x3000, 0x2000 },
	{ 4, 0x08, 4, 0xD9, XN_BN4_ART + 0x5000, 0x1800 },
};
static const XvId fireman_effects[] = { { 0x15, 0x90 } };
static const XvSong fireman_songs[] = {
	{ 0x8F, 0x32, XN_BN4_ART + 0x6800, 0x80 },   /* its sound 0x8f, BN4's song copied */
	{ 0xA8, 0x33, XN_BN4_ART + 0x6880, 0x40 },   /* its sound 0xa8, BN4's song copied */
	{ 0xA9, 0x63, XN_BN4_ART + 0x68C0, 0x40 },   /* its sound 0xa9, BN4's song copied */
	{ 0xC0, 0xD0, XN_BN4_ART + 0x6900, 0x880 },   /* its sound 0xc0, BN4's song copied */
};
static const XnSpawn fireman_spawns[] = {
	{ OWN(0x080CC5F5), 0xD910, 0x00000000, 0x00, 0x00, 0x00, 0x74 },   /* 080B7E16: its first-kind 0x57, BN4 r4 0x810 */
};
static const XnInit fireman_init = { fireman_spawns, 1, true, true, true, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */


static const XNavi bn4_fireman = {
	.code = {
		.name = "FireMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x0C,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 52,
		.first_id = XN_BN4_FIRST_ID + 0x10,
		.home = XN_BN4_HOMES + 0x2000,
		.blocks = fireman_blocks, .nblocks = (int)(sizeof fireman_blocks / sizeof *fireman_blocks),
		.data = fireman_data, .ndata = (int)(sizeof fireman_data / sizeof *fireman_data),
		.calls = fireman_calls, .ncalls = (int)(sizeof fireman_calls / sizeof *fireman_calls),
		.words = fireman_words, .nwords = (int)(sizeof fireman_words / sizeof *fireman_words),
		.imms = fireman_imms, .nimms = (int)(sizeof fireman_imms / sizeof *fireman_imms),
		.types = fireman_types, .ntypes = (int)(sizeof fireman_types / sizeof *fireman_types),
		.states = fireman_states, .nstates = (int)(sizeof fireman_states / sizeof *fireman_states),
		.hooks = { OWN(0x080B81B1), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },   /* (its post hook its update's call after its state runner) */
		.struct1 = 0x08011F48, .struct2 = 0x08011F48,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0x90, 0x91, 0x92, 0x93 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = fireman_sprites, .nsprites = (int)(sizeof fireman_sprites / sizeof *fireman_sprites),
		.effects = fireman_effects, .neffects = (int)(sizeof fireman_effects / sizeof *fireman_effects),
		.songs = fireman_songs, .nsongs = (int)(sizeof fireman_songs / sizeof *fireman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.coll_arg = 0x21,   /* (its init's collision setup's r3, BN6's actor init's 0x3: the hit bits its body gives, read alike by both games' pre-steps) */
	.palettes = 0x02000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &fireman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's SearchMan (its type 0x2b there, its enemy ids 140-143), as Navi AI 51 with ids 0x38c-0x38f ---- */

static const XvBlock searchman_blocks[] = {
	{ 0x080C11F8, 0x080C151C, XN_BN4_CODE + 0x5EE0, 0xCC5717E1u },
	{ 0x080D87B0, 0x080D8878, XN_BN4_CODE + 0x6210, 0xEE768607u },
	{ 0x080D7B64, 0x080D7D94, XN_BN4_CODE + 0x62E0, 0x71045A30u },
	{ 0x080E5588, 0x080E5740, XN_BN4_CODE + 0x6510, 0x008C5168u },
	{ 0x080E589C, 0x080E5B50, XN_BN4_CODE + 0x66D0, 0xE26AEFB0u },
	{ 0x080D95CC, 0x080D9828, XN_BN4_CODE + 0x6990, 0x80642A2Du },
	{ 0x080E64FC, 0x080E65E0, XN_BN4_CODE + 0x6BF0, 0x26BA0CAAu },
	{ 0x0800A2E4, 0x0800A34E, XN_BN4_CODE + 0x6CE0, 0x2EEEEC12u },
	{ 0x0800AD2A, 0x0800B130, XN_BN4_CODE + 0x6D52, 0x2BC6F75Du },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0x7162, 0xFBBA31FBu },
	{ 0x0800C0A6, 0x0800C0DA, XN_BN4_CODE + 0x7182, 0xC1233806u },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0x71C0, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0x71D0, 0xDCE85B3Du },
	{ 0x080DF332, 0x080DF36C, XN_BN4_CODE + 0x7202, 0x060C3CC2u },
	{ 0x080F0F64, 0x080F0F88, XN_BN4_CODE + 0x7240, 0xF15BEE4Bu },
	{ 0x080F0F88, 0x080F0FB2, XN_BN4_CODE + 0x7270, 0xAB725CCEu },
	{ 0x080F0FB2, 0x080F0FF0, XN_BN4_CODE + 0x72A2, 0xBC2BF68Cu },
	{ 0x080F0FF0, 0x080F1030, XN_BN4_CODE + 0x72E0, 0x9B39EAC0u },
	{ 0x080F1030, 0x080F1068, XN_BN4_CODE + 0x7320, 0x98B3FF6Bu },
	{ 0x080F1068, 0x080F1096, XN_BN4_CODE + 0x7360, 0x1BFFD103u },
	{ 0x080F1096, 0x080F10F0, XN_BN4_CODE + 0x7392, 0x95725CEDu },
	{ 0x080F10F0, 0x080F1110, XN_BN4_CODE + 0x73F0, 0xB0175748u },
	{ 0x080F1110, 0x080F1142, XN_BN4_CODE + 0x7410, 0xACE83B61u },
	{ 0x080F1142, 0x080F1178, XN_BN4_CODE + 0x7452, 0x4D9911A4u },
	{ 0x080F1178, 0x080F1244, XN_BN4_CODE + 0x7490, 0x4A890B06u },
	{ 0x080F1244, 0x080F124A, XN_BN4_CODE + 0x7560, 0xBE868227u },
	{ 0x080F124A, 0x080F1262, XN_BN4_CODE + 0x7572, 0x4083D653u },
	{ 0x080F1262, 0x080F1274, XN_BN4_CODE + 0x7592, 0x4ACE48F9u },
	{ 0x080F1274, 0x080F1290, XN_BN4_CODE + 0x75B0, 0x123F8351u },
	{ 0x080F1290, 0x080F12BC, XN_BN4_CODE + 0x75D0, 0x3140D1B0u },
	{ 0x080F12BC, 0x080F12E6, XN_BN4_CODE + 0x7600, 0x179E9893u },
	{ 0x080F12E6, 0x080F1314, XN_BN4_CODE + 0x7632, 0xE1FBF794u },
	{ 0x080F1314, 0x080F133E, XN_BN4_CODE + 0x7660, 0xD34E8B99u },
	{ 0x080F133E, 0x080F137C, XN_BN4_CODE + 0x7692, 0xF79D5787u },
	{ 0x080F137C, 0x080F13AE, XN_BN4_CODE + 0x76D0, 0x9694EB11u },
	{ 0x080F13AE, 0x080F13CC, XN_BN4_CODE + 0x7712, 0xD03724DCu },
	{ 0x080F13CC, 0x080F1416, XN_BN4_CODE + 0x7730, 0xA24EF4A5u },
	{ 0x080F1416, 0x080F1426, XN_BN4_CODE + 0x7782, 0x33B00DC5u },
	{ 0x080F1428, 0x080F1448, XN_BN4_CODE + 0x77A0, 0x91801A37u },
	{ 0x080F1448, 0x080F1480, XN_BN4_CODE + 0x77C0, 0x704BC5EFu },
	{ 0x080F1480, 0x080F14AE, XN_BN4_CODE + 0x7800, 0x1295256Du },
	{ 0x080F14AE, 0x080F1664, XN_BN4_CODE + 0x7832, 0xFE2DE1D7u },
	{ 0x080F1664, 0x080F1674, XN_BN4_CODE + 0x79F0, 0x1D710FF0u },
};
static const XvData searchman_data[] = {
	{ 0x080C11F8, 0x080C120A, XV_ZERO },
	{ 0x080C120A, 0x080C120C, XV_RAW },
	{ 0x080C120C, 0x080C12B8, XV_ZERO },
	{ 0x080C12B8, 0x080C12C0, XV_RAW },
	{ 0x080C12D2, 0x080C12D4, XV_RAW },
	{ 0x080C12D4, 0x080C12D8, XV_POOL },
	{ 0x080C12D8, 0x080C12DC, XV_TABLE },
	{ 0x080C13B8, 0x080C13BC, XV_POOL },
	{ 0x080C13EC, 0x080C13F0, XV_POOL },
	{ 0x080C13F0, 0x080C13F4, XV_RAW },
	{ 0x080C1410, 0x080C141C, XV_POOL },
	{ 0x080C141C, 0x080C1428, XV_RAW },
	{ 0x080C1428, 0x080C142C, XV_POOL },
	{ 0x080C142C, 0x080C1430, XV_RAW },
	{ 0x080C1478, 0x080C147C, XV_POOL },
	{ 0x080C147C, 0x080C148C, XV_RAW },
	{ 0x080C14FC, 0x080C1500, XV_POOL },
	{ 0x080C1500, 0x080C1518, XV_RAW },
	{ 0x080C1518, 0x080C151C, XV_POOL },
	{ 0x080D87BE, 0x080D87C0, XV_RAW },
	{ 0x080D87C0, 0x080D87C4, XV_POOL },
	{ 0x080D87C4, 0x080D87D0, XV_TABLE },
	{ 0x080D7B76, 0x080D7B78, XV_RAW },
	{ 0x080D7B78, 0x080D7B7C, XV_POOL },
	{ 0x080D7B7C, 0x080D7B88, XV_TABLE },
	{ 0x080D7C54, 0x080D7C58, XV_POOL },
	{ 0x080D7C58, 0x080D7C64, XV_TABLE },
	{ 0x080D7CE4, 0x080D7CE8, XV_POOL },
	{ 0x080D7D6C, 0x080D7D70, XV_POOL },
	{ 0x080E55A8, 0x080E55AC, XV_POOL },
	{ 0x080E55AC, 0x080E55B8, XV_TABLE },
	{ 0x080E562E, 0x080E5630, XV_RAW },
	{ 0x080E5630, 0x080E5634, XV_POOL },
	{ 0x080E5634, 0x080E5640, XV_TABLE },
	{ 0x080E5682, 0x080E5684, XV_RAW },
	{ 0x080E5684, 0x080E5688, XV_POOL },
	{ 0x080E5688, 0x080E56A0, XV_RAW },
	{ 0x080E56DC, 0x080E56E0, XV_POOL },
	{ 0x080E56E0, 0x080E56E4, XV_RAW },
	{ 0x080E589C, 0x080E58B4, XV_RAW },
	{ 0x080E58CC, 0x080E58D0, XV_POOL },
	{ 0x080E58D0, 0x080E58DC, XV_TABLE },
	{ 0x080E593C, 0x080E5944, XV_RAW },
	{ 0x080E5944, 0x080E5948, XV_POOL },
	{ 0x080E5948, 0x080E5960, XV_TABLE },
	{ 0x080E5A1C, 0x080E5A24, XV_POOL },
	{ 0x080E5A98, 0x080E5A9C, XV_POOL },
	{ 0x080E5A9C, 0x080E5AA0, XV_RAW },
	{ 0x080E5B44, 0x080E5B4C, XV_RAW },
	{ 0x080E5B4C, 0x080E5B50, XV_POOL },
	{ 0x080D95DE, 0x080D95E0, XV_RAW },
	{ 0x080D95E0, 0x080D95E4, XV_POOL },
	{ 0x080D95E4, 0x080D95F0, XV_TABLE },
	{ 0x080D96A6, 0x080D96AC, XV_RAW },
	{ 0x080D96AC, 0x080D96B0, XV_POOL },
	{ 0x080D96B0, 0x080D96C4, XV_TABLE },
	{ 0x080D9822, 0x080D9824, XV_RAW },
	{ 0x080D9824, 0x080D9828, XV_POOL },
	{ 0x080E650E, 0x080E6510, XV_RAW },
	{ 0x080E6510, 0x080E6514, XV_POOL },
	{ 0x080E6514, 0x080E6520, XV_TABLE },
	{ 0x080E65DA, 0x080E65E0, XV_RAW },
	{ 0x0800AD7E, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B130, XV_POOL },
	{ 0x080DF344, 0x080DF364, XV_ZERO },
	{ 0x080DF364, 0x080DF36C, XV_POOL },
	{ 0x080F0F78, 0x080F0F7C, XV_POOL },
	{ 0x080F0F7C, 0x080F0F88, XV_TABLE },
	{ 0x080F102A, 0x080F102C, XV_ZERO },
	{ 0x080F102C, 0x080F1030, XV_POOL },
	{ 0x080F104E, 0x080F1050, XV_ZERO },
	{ 0x080F1050, 0x080F1054, XV_POOL },
	{ 0x080F1054, 0x080F1068, XV_TABLE },
	{ 0x080F10EA, 0x080F10EC, XV_ZERO },
	{ 0x080F10EC, 0x080F10F0, XV_POOL },
	{ 0x080F10FE, 0x080F1100, XV_ZERO },
	{ 0x080F1100, 0x080F1104, XV_POOL },
	{ 0x080F1104, 0x080F1110, XV_TABLE },
	{ 0x080F1236, 0x080F1238, XV_ZERO },
	{ 0x080F1238, 0x080F123C, XV_POOL },
	{ 0x080F123C, 0x080F1244, XV_RAW },
	{ 0x080F12FA, 0x080F12FC, XV_ZERO },
	{ 0x080F12FC, 0x080F1300, XV_POOL },
	{ 0x080F1300, 0x080F1314, XV_TABLE },
	{ 0x080F1466, 0x080F1468, XV_ZERO },
	{ 0x080F1468, 0x080F146C, XV_POOL },
	{ 0x080F146C, 0x080F1480, XV_TABLE },
	{ 0x080F164E, 0x080F1650, XV_ZERO },
	{ 0x080F1650, 0x080F1654, XV_POOL },
	{ 0x080F1654, 0x080F1664, XV_RAW },
};
static const XvPair searchman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E1C, 0x08002DB0 },   /* map:bytes, SAME */
	{ 0x08002E44, 0x08002DD8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F54, 0x08002F02 },   /* project:fireman, SAME */
	{ 0x08002F90, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x08003058, 0x08003006 },   /* map:bytes, SAME */
	{ 0x0800307C, 0x0800302A },   /* map:bytes, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009E98, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* map:calls+bytes, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800B0CA, 0x0800EB6C },   /* project:project:searchman, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x0800C126, 0x080101AE },   /* project:project:searchman, LAYOUT */
	{ 0x0800C13C, 0x080101C4 },   /* project:project:searchman, LAYOUT */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
	{ 0x0800D772, 0x080136CC },   /* search, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080124C8, 0x080198CE },   /* map:calls, LAYOUT */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801457E, 0x0801BD3C },   /* map:bytes, SAME */
	{ 0x08014620, 0x0801BDDE },   /* map:bytes, SAME */
	{ 0x0801466A, 0x0801BE28 },   /* map:calls, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E65DA, 0x080E60E2 },   /* project:project:searchman, SAME */
};
static const XvImm searchman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800AD6A, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD6C, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C0BC, THUMB_LDR, 0, 4, 0x7C, 0x50 },   /* collision data +0x7c in BN4, +0x50 in BN6 */
	{ 0x0800C0C6, THUMB_STR, 0, 4, 0x7C, 0x50 },   /* collision data +0x7c in BN4, +0x50 in BN6 */
	{ 0x0800C0CA, THUMB_LDR, 0, 4, 0x7C, 0x50 },   /* collision data +0x7c in BN4, +0x50 in BN6 */
	{ 0x0800C0D6, THUMB_STR, 0, 4, 0x7C, 0x50 },   /* collision data +0x7c in BN4, +0x50 in BN6 */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C1306, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080C1336, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080C1370, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080C13AC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C13BE, THUMB_MOVS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C13CA, THUMB_MOVS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C13DE, THUMB_MOVS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C1408, THUMB_MOVS, 2, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080D7B8C, THUMB_MOVS, 2, 0, 0x24, 0xDB },   /* its object's sprite: list 4 0x24 in BN4, list 4 0xdb in BN6 (copied) */
	{ 0x080D7C1A, THUMB_MOVS, 0, 0, 0xC8, 0xD0 },   /* its sound 0xc8: BN4's copied into BN6's empty slot 0xd0, on its player 11 */
	{ 0x080D7D3E, THUMB_MOVS, 2, 0, 0x0, 0x9C },   /* its effect (r2 of 0801457E): 0x0 in BN4, 0x9c in BN6 (moved) */
	{ 0x080D7D52, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D7D60, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080D7D74, THUMB_MOVS, 0, 0, 0x52, 0xF7 },   /* its object's type 0x52: moved, the dispatch's 0xf7 */
	{ 0x080D8820, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D8830, THUMB_MOVS, 4, 0, 0x8, 0x9D },   /* its effect: 0x8 in BN4, 0x9d in BN6 (moved; his shot's hit (the third kind's 0x57): r4 8 ORed with the RNG's bit 1 shifted to bit 9, BN4_SPAWN_EFFECT's flip, the id its low byte) */
	{ 0x080D8858, THUMB_MOVS, 0, 0, 0x57, 0xF8 },   /* its object's type 0x57: moved, the dispatch's 0xf8 */
	{ 0x080D95F4, THUMB_MOVS, 2, 0, 0x1E, 0xDC },   /* its object's sprite: list 4 0x1e in BN4, list 4 0xdc in BN6 (copied) */
	{ 0x080D9634, THUMB_STRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9686, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D970C, THUMB_MOVS, 0, 0, 0x5, 0xE0 },   /* its sound 0x104 (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080D970E, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x104 (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080D980A, THUMB_MOVS, 0, 0, 0x60, 0xF9 },   /* its object's type 0x60: moved, the dispatch's 0xf9 */
	{ 0x080DF33E, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080E55BC, THUMB_MOVS, 2, 0, 0x22, 0xDD },   /* its object's sprite: list 4 0x22 in BN4, list 4 0xdd in BN6 (copied) */
	{ 0x080E572A, THUMB_MOVS, 0, 0, 0x2E, 0xE0 },   /* its object's type 0x2e: moved, the dispatch's 0xe0 */
	{ 0x080E5A30, THUMB_MOVS, 0, 0, 0xC1, 0x63 },   /* its sound 0xc1: BN4's copied into BN6's empty slot 0x63, on its player 8 */
	{ 0x080E5B38, THUMB_MOVS, 0, 0, 0x31, 0xE1 },   /* its object's type 0x31: moved, the dispatch's 0xe1 */
	{ 0x080E652A, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080E652C, THUMB_MOVS, 2, 0, 0x2D, 0xDA },   /* its object's sprite: list 3 0x2d in BN4, list 4 0xda in BN6 (copied) */
	{ 0x080E65C6, THUMB_MOVS, 0, 0, 0x3E, 0xE2 },   /* its object's type 0x3e: moved, the dispatch's 0xe2 */
	{ 0x080F0F68, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F1034, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F1152, THUMB_MOVS, 0, 0, 0x90, 0x32 },   /* its sound 0x90: BN4's copied into BN6's empty slot 0x32, on its player 8 */
	{ 0x080F12EA, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F13DC, THUMB_MOVS, 0, 0, 0xBB, 0x33 },   /* its sound 0xbb: BN4's copied into BN6's empty slot 0x33, on its player 14 */
	{ 0x080F144C, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F166C, THUMB_LDRH, 1, 0, 0x1A, 0x26 },   /* collision data +0x1a in BN4, +0x26 in BN6 */
};
static const XvNumber searchman_numbers[] = {
	{ 0x080D7D6C, 0x0405FF09, 0x0405FF09 },   /* a collision region's spawn word (SearchMan's shot's, 0x080D7D56, r4 of 0x080CD7E2: BN6's 0x080C6BDA), as 0x0405FF01 */
	{ 0x080DF364, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
	{ 0x080DF368, 0x05800000, 0x05800000 },   /* SearchMan's shot's test (0x080DF332): the hits word's bits of a side 0 object's foes (0x0A800000 a side 1 one's), as BN4_COLL_MASKS' and BN6_COLL_MASKS' alliance bits */
};
static const XvPair searchman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x0801056F, 0x08016C9D },   /* project:project:searchman, SAME */
};
static const XvByte searchman_bytes[] = {
	{ 0x080E589D, 0x23, 0xDE },   /* its fourth-kind 0x31's kind 0: list 4 0x23 in BN4, 0xde copied */
	{ 0x080E58A1, 0x1F, 0xDF },   /* its fourth-kind 0x31's kind 1: list 4 0x1f in BN4, 0xdf copied */
	{ 0x080E58A5, 0x21, 0xE0 },   /* its fourth-kind 0x31's kind 2: list 4 0x21 in BN4, 0xe0 copied */
};
static const XvType searchman_types[] = {
	{ 3, 0xF7, XV_TYPE_MOVED, 0x52 },   /* BN4's third-kind 0x52, moved, the dispatch's 0xf7 */
	{ 3, 0xF8, XV_TYPE_MOVED, 0x57 },   /* BN4's third-kind 0x57, moved, the dispatch's 0xf8 */
	{ 3, 0xF9, XV_TYPE_MOVED, 0x60 },   /* BN4's third-kind 0x60, moved, the dispatch's 0xf9 */
	{ 4, 0xE0, XV_TYPE_MOVED, 0x2E },   /* BN4's fourth-kind 0x2e, moved, the dispatch's 0xe0 */
	{ 4, 0xE1, XV_TYPE_MOVED, 0x31 },   /* BN4's fourth-kind 0x31, moved, the dispatch's 0xe1 */
	{ 4, 0xE2, XV_TYPE_MOVED, 0x3E },   /* BN4's fourth-kind 0x3e, moved, the dispatch's 0xe2 */
};
static const XvRef searchman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C12C1), OWN(0x080F0F65), OWN(0x080F1031), OWN(0x080F12E7), OWN(0x080F1449),
};
static const XvSprite searchman_sprites[] = {
	{ 2, 0x04, 2, 0x43, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 3, 0x2D, 4, 0xDA, XN_BN4_ART + 0x0, 0x800 },
	{ 4, 0x24, 4, 0xDB, XN_BN4_ART + 0x800, 0x800 },
	{ 4, 0x1E, 4, 0xDC, XN_BN4_ART + 0x1000, 0x1800 },
	{ 4, 0x22, 4, 0xDD, XN_BN4_ART + 0x2800, 0x800 },
	{ 4, 0x23, 4, 0xDE, XN_BN4_ART + 0x3000, 0x800 },
	{ 4, 0x1F, 4, 0xDF, XN_BN4_ART + 0x3800, 0x1800 },
	{ 4, 0x21, 4, 0xE0, XN_BN4_ART + 0x5000, 0x1000 },
	{ 5, 0x05, 5, 0x9E, XN_BN4_ART + 0x6000, 0x5500 },
	{ 5, 0x00, 5, 0x9D, XN_BN4_ART + 0xB500, 0x1C00 },
};
static const XvId searchman_effects[] = { { 0x08, 0x9D }, { 0x00, 0x9C } };
static const XvSong searchman_songs[] = {
	{ 0x90, 0x32, XN_BN4_ART + 0xD100, 0x40 },   /* its sound 0x90, BN4's song copied */
	{ 0xBB, 0x33, XN_BN4_ART + 0xD140, 0x900 },   /* its sound 0xbb, BN4's song copied */
	{ 0xC1, 0x63, XN_BN4_ART + 0xDA40, 0x80 },   /* its sound 0xc1, BN4's song copied */
	{ 0xC8, 0xD0, XN_BN4_ART + 0xDAC0, 0xB40 },   /* its sound 0xc8, BN4's song copied */
	{ 0x104, 0xE0, XN_BN4_ART + 0xE600, 0x14C0 },   /* its sound 0x104, BN4's song copied */
	{ 0x105, 0x104, XN_BN4_ART + 0xFAC0, 0x1480 },   /* its sound 0x105, BN4's song copied */
	{ 0x109, 0x117, XN_BN4_ART + 0x10F40, 0xF40 },   /* its sound 0x109, BN4's song copied */
	{ 0x128, 0x148, XN_BN4_ART + 0x11E80, 0x40 },   /* its sound 0x128, BN4's song copied */
	{ 0x12F, 0x150, XN_BN4_ART + 0x11EC0, 0x40 },   /* its sound 0x12f, BN4's song copied */
};
static const XvSoundCall searchman_sound_calls[] = {
	{ 0x080D966C, 0x104 },   /* its sound 0x105 (movs and adds #0xff) at the pool's 0x104, past a byte */
	{ 0x080E5678, 0x148 },   /* its sound 0x128 (movs and adds #0xff) at the pool's 0x148, past a byte */
	{ 0x080E56F8, 0x150 },   /* its sound 0x12f (movs and adds #0xff) at the pool's 0x150, past a byte */
	{ 0x080E5976, 0x148 },   /* its sound 0x128 (movs and adds #0xff) at the pool's 0x148, past a byte */
	{ 0x080E5998, 0x150 },   /* its sound 0x12f (movs and adds #0xff) at the pool's 0x150, past a byte */
	{ 0x080F10C4, 0x117 },   /* its sound 0x109 (movs and adds #0xff) at the pool's 0x117, past a byte */
	{ 0x080F14D2, 0x117 },   /* its sound 0x109 (movs and adds #0xff) at the pool's 0x117, past a byte */
};
static const XnInit searchman_init = { NULL, 0, false, false, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */


static const XNavi bn4_searchman = {
	.code = {
		.name = "SearchMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x2B,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 51,
		.first_id = XN_BN4_FIRST_ID + 0xC,
		.home = XN_BN4_HOMES + 0x1800,
		.blocks = searchman_blocks, .nblocks = (int)(sizeof searchman_blocks / sizeof *searchman_blocks),
		.data = searchman_data, .ndata = (int)(sizeof searchman_data / sizeof *searchman_data),
		.calls = searchman_calls, .ncalls = (int)(sizeof searchman_calls / sizeof *searchman_calls),
		.words = searchman_words, .nwords = (int)(sizeof searchman_words / sizeof *searchman_words),
		.imms = searchman_imms, .nimms = (int)(sizeof searchman_imms / sizeof *searchman_imms),
		.numbers = searchman_numbers, .nnumbers = (int)(sizeof searchman_numbers / sizeof *searchman_numbers),
		.bytes = searchman_bytes, .nbytes = (int)(sizeof searchman_bytes / sizeof *searchman_bytes),
		.types = searchman_types, .ntypes = (int)(sizeof searchman_types / sizeof *searchman_types),
		.states = searchman_states, .nstates = (int)(sizeof searchman_states / sizeof *searchman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08011F18, .struct2 = 0x08011F18,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0x8C, 0x8D, 0x8E, 0x8F },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = searchman_sprites, .nsprites = (int)(sizeof searchman_sprites / sizeof *searchman_sprites),
		.effects = searchman_effects, .neffects = (int)(sizeof searchman_effects / sizeof *searchman_effects),
		.songs = searchman_songs, .nsongs = (int)(sizeof searchman_songs / sizeof *searchman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = searchman_sound_calls, .nsound_calls = (int)(sizeof searchman_sound_calls / sizeof *searchman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x04000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &searchman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.hide_step = OWN(0x0800C0A7),   /* (its copy of BN4's hide step before each of its states, as BN4's Navi runner runs it: xnavirecipe_bn4_objects.hide_steps) */
};
/* ---- BN4's AquaMan (its type 0xd there, its enemy ids 168-171), as Navi AI 58 with ids 0x3a8-0x3ab ---- */
/* interim: 080CCDC8: the first kind's 0x5C's state 4, step 0 (WindMan's companions': its sprite drawn again through BN4's tile buffer 0x02037810, a copy of 0x0800087C's and 0x08003578's): its init takes state 4 only where the battle state's +0x32 has no bit 0 (0x08007A8C) and its settings' +6 has 0x20 (0x080CCD1E-0x080CCD2E), else 0 or 8; kept as BN4's bytes, unported (assumed unreached in a plain battle) */

static const XvBlock aquaman_blocks[] = {
	{ 0x080B820C, 0x080B8520, XN_BN4_CODE + 0x7A00, 0xBFB28341u },
	{ 0x080CCC9C, 0x080CCF5C, XN_BN4_CODE + 0x7D20, 0xBEC868D2u },
	{ 0x080D1944, 0x080D1C24, XN_BN4_CODE + 0x7FE0, 0x60EF8AA0u },
	{ 0x080D1448, 0x080D1678, XN_BN4_CODE + 0x82C0, 0xC707CE0Cu },
	{ 0x080D12BC, 0x080D1448, XN_BN4_CODE + 0x84F0, 0x96330CF8u },
	{ 0x080B81F8, 0x080B820C, XN_BN4_CODE + 0x8680, 0x16031ECDu },
	{ 0x080CCC94, 0x080CCC9C, XN_BN4_CODE + 0x86A0, 0xD258FE18u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x86B2, 0x793106FEu },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0x8AC2, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0x8AE0, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0x8AF0, 0xDCE85B3Du },
	{ 0x0800F734, 0x0800F780, XN_BN4_CODE + 0x8B20, 0x0198FB6Eu },
	{ 0x080F077C, 0x080F0782, XN_BN4_CODE + 0x8B70, 0x4A7133B7u },
	{ 0x080F1D4C, 0x080F20FC, XN_BN4_CODE + 0x8B80, 0x21BAD96Bu },
	{ 0x080F4434, 0x080F4458, XN_BN4_CODE + 0x8F30, 0xD1CF0A2Cu },
	{ 0x080F4458, 0x080F44AC, XN_BN4_CODE + 0x8F60, 0xB1754E0Cu },
	{ 0x080F44AC, 0x080F44EA, XN_BN4_CODE + 0x8FC0, 0x010F79DAu },
	{ 0x080F44EA, 0x080F450E, XN_BN4_CODE + 0x9002, 0x100463F8u },
	{ 0x080F450E, 0x080F4534, XN_BN4_CODE + 0x9032, 0xC7D8F46Fu },
	{ 0x080F4534, 0x080F4564, XN_BN4_CODE + 0x9060, 0x3475FF94u },
	{ 0x080F4564, 0x080F45C2, XN_BN4_CODE + 0x9090, 0xADCC312Au },
	{ 0x080F45C2, 0x080F45EC, XN_BN4_CODE + 0x90F2, 0xDC486C48u },
	{ 0x080F45EC, 0x080F460C, XN_BN4_CODE + 0x9120, 0xE25DA5D6u },
	{ 0x080F460C, 0x080F4676, XN_BN4_CODE + 0x9140, 0x6A7D35B1u },
	{ 0x080F4676, 0x080F46A0, XN_BN4_CODE + 0x91B2, 0xAC6A70A8u },
	{ 0x080F46A0, 0x080F46C0, XN_BN4_CODE + 0x91E0, 0xCA0081BFu },
	{ 0x080F46C0, 0x080F4760, XN_BN4_CODE + 0x9200, 0x77546C4Eu },
	{ 0x080F4760, 0x080F478A, XN_BN4_CODE + 0x92A0, 0x11A1E57Fu },
	{ 0x080F478A, 0x080F484C, XN_BN4_CODE + 0x92D2, 0xA57326AAu },
	{ 0x080F484C, 0x080F48C8, XN_BN4_CODE + 0x93A0, 0xD8D80A54u },
	{ 0x080F48C8, 0x080F4960, XN_BN4_CODE + 0x9420, 0xB6692C5Bu },
	{ 0x080F4960, 0x080F4970, XN_BN4_CODE + 0x94C0, 0x9ED15F9Au },
	{ 0x080F4970, 0x080F4986, XN_BN4_CODE + 0x94D0, 0x924767E1u },
};
static const XvData aquaman_data[] = {
	{ 0x080B820C, 0x080B821E, XV_ZERO },
	{ 0x080B821E, 0x080B8220, XV_RAW },
	{ 0x080B8220, 0x080B82D4, XV_ZERO },
	{ 0x080B82EA, 0x080B82EC, XV_RAW },
	{ 0x080B82EC, 0x080B82F0, XV_POOL },
	{ 0x080B82F0, 0x080B82FC, XV_TABLE },
	{ 0x080B83A4, 0x080B83A8, XV_POOL },
	{ 0x080B83B6, 0x080B83B8, XV_RAW },
	{ 0x080B83B8, 0x080B83BC, XV_POOL },
	{ 0x080B83BC, 0x080B83C4, XV_TABLE },
	{ 0x080B83F4, 0x080B83F8, XV_POOL },
	{ 0x080B8426, 0x080B8428, XV_RAW },
	{ 0x080B8428, 0x080B842C, XV_POOL },
	{ 0x080B842C, 0x080B8434, XV_TABLE },
	{ 0x080B8464, 0x080B8468, XV_POOL },
	{ 0x080B849A, 0x080B849C, XV_RAW },
	{ 0x080B849C, 0x080B84A0, XV_POOL },
	{ 0x080B84A0, 0x080B84E0, XV_RAW },
	{ 0x080B84E8, 0x080B84EC, XV_POOL },
	{ 0x080B84EC, 0x080B84F0, XV_RAW },
	{ 0x080B84F0, 0x080B8520, XV_POOL },
	{ 0x080CCCAA, 0x080CCCAC, XV_RAW },
	{ 0x080CCCAC, 0x080CCCB0, XV_POOL },
	{ 0x080CCCB0, 0x080CCCBC, XV_TABLE },
	{ 0x080CCD38, 0x080CCD3C, XV_POOL },
	{ 0x080CCD88, 0x080CCD8C, XV_POOL },
	{ 0x080CCD8C, 0x080CCD98, XV_TABLE },
	{ 0x080CCDB8, 0x080CCDBC, XV_POOL },
	{ 0x080CCDBC, 0x080CCDC8, XV_TABLE },
	{ 0x080CCDC8, 0x080CCE40, XV_RAW },
	{ 0x080CCEB6, 0x080CCEB8, XV_RAW },
	{ 0x080CCEB8, 0x080CCEBC, XV_POOL },
	{ 0x080CCEBC, 0x080CCECC, XV_TABLE },
	{ 0x080CCF54, 0x080CCF5C, XV_RAW },
	{ 0x080D195C, 0x080D1960, XV_POOL },
	{ 0x080D1960, 0x080D196C, XV_TABLE },
	{ 0x080D1A3A, 0x080D1A3C, XV_RAW },
	{ 0x080D1A3C, 0x080D1A40, XV_POOL },
	{ 0x080D1A40, 0x080D1A58, XV_TABLE },
	{ 0x080D1B84, 0x080D1B88, XV_POOL },
	{ 0x080D1C20, 0x080D1C24, XV_POOL },
	{ 0x080D145A, 0x080D145C, XV_RAW },
	{ 0x080D145C, 0x080D1460, XV_POOL },
	{ 0x080D1460, 0x080D146C, XV_TABLE },
	{ 0x080D1504, 0x080D1508, XV_POOL },
	{ 0x080D1508, 0x080D1510, XV_TABLE },
	{ 0x080D15DC, 0x080D15E0, XV_POOL },
	{ 0x080D15E0, 0x080D15E4, XV_RAW },
	{ 0x080D1644, 0x080D1648, XV_POOL },
	{ 0x080D1648, 0x080D1658, XV_RAW },
	{ 0x080D1674, 0x080D1678, XV_POOL },
	{ 0x080D12CE, 0x080D12D0, XV_RAW },
	{ 0x080D12D0, 0x080D12D4, XV_POOL },
	{ 0x080D12D4, 0x080D12E0, XV_TABLE },
	{ 0x080D136A, 0x080D136C, XV_RAW },
	{ 0x080D136C, 0x080D1370, XV_POOL },
	{ 0x080D1370, 0x080D1378, XV_TABLE },
	{ 0x080D140A, 0x080D140C, XV_RAW },
	{ 0x080D140C, 0x080D1410, XV_POOL },
	{ 0x080D1410, 0x080D1414, XV_RAW },
	{ 0x080D1440, 0x080D1448, XV_POOL },
	{ 0x080B81F8, 0x080B820C, XV_RAW },
	{ 0x080CCC94, 0x080CCC9C, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0800F76C, 0x0800F770, XV_POOL },
	{ 0x0800F770, 0x0800F780, XV_RAW },
	{ 0x080F1D84, 0x080F1D88, XV_POOL },
	{ 0x080F1D88, 0x080F1DB0, XV_RAW },
	{ 0x080F1DB0, 0x080F1DB4, XV_POOL },
	{ 0x080F1DB4, 0x080F1E0C, XV_RAW },
	{ 0x080F1E0C, 0x080F1E10, XV_POOL },
	{ 0x080F1E10, 0x080F1E24, XV_POOL },
	{ 0x080F1E24, 0x080F1EE4, XV_RAW },
	{ 0x080F1EE4, 0x080F1EE8, XV_POOL },
	{ 0x080F1EE8, 0x080F1EF0, XV_POOL },
	{ 0x080F1EF0, 0x080F1F48, XV_RAW },
	{ 0x080F1F48, 0x080F1F4C, XV_POOL },
	{ 0x080F1F4C, 0x080F1F5C, XV_RAW },
	{ 0x080F1F5C, 0x080F1F60, XV_POOL },
	{ 0x080F1F60, 0x080F1F68, XV_POOL },
	{ 0x080F1F68, 0x080F1FC8, XV_RAW },
	{ 0x080F1FC8, 0x080F1FD0, XV_POOL },
	{ 0x080F1FD0, 0x080F1FE0, XV_RAW },
	{ 0x080F1FE0, 0x080F1FE4, XV_POOL },
	{ 0x080F1FE4, 0x080F1FEC, XV_POOL },
	{ 0x080F1FEC, 0x080F204C, XV_RAW },
	{ 0x080F204C, 0x080F2050, XV_POOL },
	{ 0x080F2050, 0x080F2058, XV_POOL },
	{ 0x080F2058, 0x080F20C0, XV_RAW },
	{ 0x080F20C0, 0x080F20C4, XV_POOL },
	{ 0x080F20C4, 0x080F20D0, XV_RAW },
	{ 0x080F20D0, 0x080F20D4, XV_POOL },
	{ 0x080F20D4, 0x080F20D8, XV_RAW },
	{ 0x080F20D8, 0x080F20E0, XV_POOL },
	{ 0x080F20E0, 0x080F20E4, XV_RAW },
	{ 0x080F20E4, 0x080F20FC, XV_POOL },
	{ 0x080F4448, 0x080F444C, XV_POOL },
	{ 0x080F444C, 0x080F4458, XV_TABLE },
	{ 0x080F4522, 0x080F4524, XV_ZERO },
	{ 0x080F4524, 0x080F4528, XV_POOL },
	{ 0x080F4528, 0x080F4534, XV_TABLE },
	{ 0x080F4600, 0x080F4604, XV_POOL },
	{ 0x080F4604, 0x080F460C, XV_TABLE },
	{ 0x080F46B4, 0x080F46B8, XV_POOL },
	{ 0x080F46B8, 0x080F46C0, XV_TABLE },
	{ 0x080F4752, 0x080F4754, XV_ZERO },
	{ 0x080F4754, 0x080F4760, XV_POOL },
	{ 0x080F482A, 0x080F482C, XV_ZERO },
	{ 0x080F482C, 0x080F4834, XV_POOL },
	{ 0x080F4834, 0x080F484C, XV_RAW },
	{ 0x080F48B2, 0x080F48B4, XV_ZERO },
	{ 0x080F48B4, 0x080F48B8, XV_POOL },
	{ 0x080F48B8, 0x080F48C8, XV_RAW },
	{ 0x080F4948, 0x080F4950, XV_POOL },
	{ 0x080F4950, 0x080F4960, XV_RAW },
};
static const XvPair aquaman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001956, 0x08001330 },   /* map:bytes, SAME */
	{ 0x080019C0, 0x0800139A },   /* map:calls, LAYOUT */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002DF8, 0x08002D8C },   /* map:bytes, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002F54, 0x08002F02 },   /* project:fireman, SAME */
	{ 0x08002F90, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078A8, 0x08009FF8 },   /* map:bytes, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A1AE, 0x0800D086 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801457E, 0x0801BD3C },   /* map:bytes, SAME */
	{ 0x080406A4, 0x0800A03C },   /* map:calls, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm aquaman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B82D8, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080B82DC, THUMB_ADDS, 6, 0, 0x64, 0x80 },   /* its AI data's +0x64 in BN4, +0x80 in BN6 (AI_BLOCKS) */
	{ 0x080B834A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B839C, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080B83EC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B8410, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080B845C, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080B8492, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080CCD2E, THUMB_MOVS, 2, 0, 0x4, 0x0 },   /* its companion's mode 4 (its appear through BN4's tile buffer, unported) run as its mode 0 */
	{ 0x080CCF38, THUMB_MOVS, 0, 0, 0x5C, 0xE3 },   /* its companion's type 0x5c (the first kind): moved, the dispatch's 0xe3 */
	{ 0x080D12E4, THUMB_MOVS, 2, 0, 0xF, 0xE2 },   /* its object's sprite: list 4 0xf in BN4, list 4 0xe2 in BN6 (copied) */
	{ 0x080D132E, THUMB_MOVS, 0, 0, 0x9E, 0x33 },   /* its sound 0x9e: BN4's copied into BN6's empty slot 0x33, on its player 8 */
	{ 0x080D134A, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D13AA, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D13C8, THUMB_MOVS, 2, 0, 0x25, 0x95 },   /* its effect (r2 of 0801457E): 0x25 in BN4, 0x95 in BN6 (moved) */
	{ 0x080D13DA, THUMB_MOVS, 0, 0, 0x9F, 0x3D },   /* its sound 0x9f: BN4's copied into BN6's empty slot 0x3d, on its player 28 */
	{ 0x080D1424, THUMB_MOVS, 0, 0, 0x23, 0xFA },   /* its object's type 0x23: moved, the dispatch's 0xfa */
	{ 0x080D143A, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D146E, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080D1470, THUMB_MOVS, 2, 0, 0x2, 0xD7 },   /* its object's sprite: list 3 0x2 in BN4, list 4 0xd7 in BN6 (copied) */
	{ 0x080D14D8, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D14F4, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D155C, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D1582, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D159C, THUMB_MOVS, 4, 0, 0x25, 0x95 },   /* its effect: 0x25 in BN4, 0x95 in BN6 (moved) */
	{ 0x080D1618, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D162E, THUMB_MOVS, 2, 0, 0x25, 0x95 },   /* its effect (r2 of 0801457E): 0x25 in BN4, 0x95 in BN6 (moved) */
	{ 0x080D1638, THUMB_MOVS, 0, 0, 0x9F, 0x3D },   /* its sound 0x9f: BN4's copied into BN6's empty slot 0x3d, on its player 28 */
	{ 0x080D165C, THUMB_MOVS, 0, 0, 0x24, 0xFB },   /* its object's type 0x24: moved, the dispatch's 0xfb */
	{ 0x080D166E, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D1970, THUMB_MOVS, 2, 0, 0x10, 0xE3 },   /* its object's sprite: list 4 0x10 in BN4, list 4 0xe3 in BN6 (copied) */
	{ 0x080D1A10, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D1A1E, THUMB_MOVS, 4, 0, 0x0, 0x9C },   /* its effect: 0x0 in BN4, 0x9c in BN6 (moved) */
	{ 0x080D1A24, THUMB_MOVS, 0, 0, 0xC8, 0xE0 },   /* its sound 0xc8: BN4's copied into BN6's empty slot 0xe0, on its player 11 */
	{ 0x080D1A84, THUMB_MOVS, 0, 0, 0xA0, 0x63 },   /* its sound 0xa0: BN4's copied into BN6's empty slot 0x63, on its player 29 */
	{ 0x080D1AAA, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D1B22, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D1B3A, THUMB_MOVS, 0, 0, 0xA1, 0xD0 },   /* its sound 0xa1: BN4's copied into BN6's empty slot 0xd0, on its player 9 */
	{ 0x080D1B5A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D1BE2, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D1BF8, THUMB_MOVS, 0, 0, 0x27, 0xFC },   /* its object's type 0x27: moved, the dispatch's 0xfc */
	{ 0x080D1C08, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080F4438, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F4512, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F45A0, THUMB_ADDS, 4, 0, 0x23, 0x9E },   /* its effect (its side in r4's second byte): 0x23 in BN4, 0x9e in BN6 (moved) */
	{ 0x080F45F0, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F462A, THUMB_MOVS, 0, 0, 0x90, 0x32 },   /* its sound 0x90: BN4's copied into BN6's empty slot 0x32, on its player 8 */
	{ 0x080F46A4, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
};
static const XvNumber aquaman_numbers[] = {
	{ 0x080D1B84, 0x04050201, 0x04050201 },   /* a collision region's spawn word (AquaMan's third kind 0x27's, 0x080D1B60, its r4 to 0x080CD7E2): BN6's own attacks pass the same to its twin (0x080CABAC's to 0x080C6BDA) */
};
static const XvPair aquaman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte aquaman_bytes[] = {
	{ 0x080CCC97, 0x0C, 0xE1 },   /* its table's kind 1: list 4 0xc in BN4, 0xe1 copied */
};
static const XvType aquaman_types[] = {
	{ 3, 0xFA, XV_TYPE_MOVED, 0x23 },   /* BN4's third-kind 0x23, moved, the dispatch's 0xfa */
	{ 3, 0xFB, XV_TYPE_MOVED, 0x24 },   /* BN4's third-kind 0x24, moved, the dispatch's 0xfb */
	{ 3, 0xFC, XV_TYPE_MOVED, 0x27 },   /* BN4's third-kind 0x27, moved, the dispatch's 0xfc */
	{ 1, 0xE3, XV_TYPE_MOVED, 0x5C },   /* BN4's first-kind 0x5c, moved, the dispatch's 0xe3 */
};
static const XvRef aquaman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080B82D5), OWN(0x080F4435), OWN(0x080F450F), OWN(0x080F45ED), OWN(0x080F46A1),
};
static const XvSprite aquaman_sprites[] = {
	{ 2, 0x0B, 2, 0x4A, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 3, 0x02, 4, 0xD7, XN_BN4_ART + 0x4800, 0x1000 },
	{ 4, 0x0C, 4, 0xE1, XN_BN4_ART + 0x0, 0x800 },
	{ 4, 0x0F, 4, 0xE2, XN_BN4_ART + 0x800, 0x800 },
	{ 4, 0x10, 4, 0xE3, XN_BN4_ART + 0x1000, 0x3800 },
	{ 5, 0x00, 5, 0x9D, XN_BN4_ART + 0x5800, 0x1C00 },
};
static const XvId aquaman_effects[] = { { 0x00, 0x9C }, { 0x15, 0x90 }, { 0x25, 0x95 }, { 0x23, 0x9E } };
static const XvSong aquaman_songs[] = {
	{ 0x90, 0x32, XN_BN4_ART + 0x7400, 0x40 },   /* its sound 0x90, BN4's song copied */
	{ 0x9E, 0x33, XN_BN4_ART + 0x7440, 0x40 },   /* its sound 0x9e, BN4's song copied */
	{ 0xA0, 0x63, XN_BN4_ART + 0x7480, 0x900 },   /* its sound 0xa0, BN4's song copied */
	{ 0xA1, 0xD0, XN_BN4_ART + 0x7D80, 0x40 },   /* its sound 0xa1, BN4's song copied */
	{ 0xC8, 0xE0, XN_BN4_ART + 0x7DC0, 0xB40 },   /* its sound 0xc8, BN4's song copied */
};
static const XnSpawn aquaman_spawns[] = {
	{ OWN(0x080CCF35), 0x1, 0x00000000, 0x00, 0x00, 0x00, 0x74 },   /* 080B826A: its first-kind 0x5c */
};
static const XnInit aquaman_init = { aquaman_spawns, 1, true, false, false, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update, its panel at its +6) */


static const XNavi bn4_aquaman = {
	.code = {
		.name = "AquaMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x0D,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 58,
		.first_id = XN_BN4_FIRST_ID + 0x28,
		.home = XN_BN4_HOMES + 0x5000,
		.blocks = aquaman_blocks, .nblocks = (int)(sizeof aquaman_blocks / sizeof *aquaman_blocks),
		.data = aquaman_data, .ndata = (int)(sizeof aquaman_data / sizeof *aquaman_data),
		.calls = aquaman_calls, .ncalls = (int)(sizeof aquaman_calls / sizeof *aquaman_calls),
		.words = aquaman_words, .nwords = (int)(sizeof aquaman_words / sizeof *aquaman_words),
		.imms = aquaman_imms, .nimms = (int)(sizeof aquaman_imms / sizeof *aquaman_imms),
		.numbers = aquaman_numbers, .nnumbers = (int)(sizeof aquaman_numbers / sizeof *aquaman_numbers),
		.bytes = aquaman_bytes, .nbytes = (int)(sizeof aquaman_bytes / sizeof *aquaman_bytes),
		.types = aquaman_types, .ntypes = (int)(sizeof aquaman_types / sizeof *aquaman_types),
		.states = aquaman_states, .nstates = (int)(sizeof aquaman_states / sizeof *aquaman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012068, .struct2 = 0x08012068,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xA8, 0xA9, 0xAA, 0xAB },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = aquaman_sprites, .nsprites = (int)(sizeof aquaman_sprites / sizeof *aquaman_sprites),
		.effects = aquaman_effects, .neffects = (int)(sizeof aquaman_effects / sizeof *aquaman_effects),
		.songs = aquaman_songs, .nsongs = (int)(sizeof aquaman_songs / sizeof *aquaman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.coll_arg = 0x21,   /* (its init's collision setup's r3, BN6's actor init's 0x3: the hit bits its body gives, read alike by both games' pre-steps) */
	.palettes = 0x02000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &aquaman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's Roll (its type 0x1d there, its enemy ids 128-131), as Navi AI 48 with ids 0x380-0x383 ---- */

static const XvBlock roll_blocks[] = {
	{ 0x080BC0E4, 0x080BC3FC, XN_BN4_CODE + 0x95F0, 0x6626EF64u },
	{ 0x080E3A98, 0x080E3AE6, XN_BN4_CODE + 0x9910, 0xFF36B97Eu },
	{ 0x080CE6E0, 0x080CE840, XN_BN4_CODE + 0x9960, 0x5AA41525u },
	{ 0x080CD5F8, 0x080CD728, XN_BN4_CODE + 0x9AC0, 0x0069BF7Du },
	{ 0x080CD524, 0x080CD5F8, XN_BN4_CODE + 0x9BF0, 0x40F51A6Du },
	{ 0x080CE5B0, 0x080CE6E0, XN_BN4_CODE + 0x9CD0, 0x69329294u },
	{ 0x0800A244, 0x0800A2BE, XN_BN4_CODE + 0x9E00, 0x6300CCC3u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x9E82, 0x793106FEu },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0xA292, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0xA2B0, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0xA2C0, 0xDCE85B3Du },
	{ 0x080EF87C, 0x080EF8B4, XN_BN4_CODE + 0xA2F0, 0x909D30CEu },
	{ 0x080EF8B4, 0x080EF90A, XN_BN4_CODE + 0xA330, 0xD447727Cu },
	{ 0x080EF90A, 0x080EF944, XN_BN4_CODE + 0xA392, 0x97D23364u },
	{ 0x080EF944, 0x080EF962, XN_BN4_CODE + 0xA3D0, 0x3F481C11u },
	{ 0x080EF962, 0x080EF990, XN_BN4_CODE + 0xA3F2, 0xC28BAFD0u },
	{ 0x080EF990, 0x080EFA14, XN_BN4_CODE + 0xA420, 0x976788CDu },
	{ 0x080EFA14, 0x080EFA3E, XN_BN4_CODE + 0xA4B0, 0x2375C002u },
	{ 0x080EFA3E, 0x080EFA7C, XN_BN4_CODE + 0xA4E2, 0xFCC783F9u },
	{ 0x080EFA7C, 0x080EFA9A, XN_BN4_CODE + 0xA520, 0xB4138418u },
	{ 0x080EFA9A, 0x080EFAC0, XN_BN4_CODE + 0xA542, 0x597DAEFFu },
	{ 0x080EFAC0, 0x080EFAF0, XN_BN4_CODE + 0xA570, 0xE180FD23u },
	{ 0x080EFAF0, 0x080EFB3E, XN_BN4_CODE + 0xA5A0, 0x7A26BE4Du },
	{ 0x080EFB3E, 0x080EFB60, XN_BN4_CODE + 0xA5F2, 0x246CC93Eu },
	{ 0x080EFB60, 0x080EFB90, XN_BN4_CODE + 0xA620, 0xDACF03A9u },
	{ 0x080EFB90, 0x080EFBD2, XN_BN4_CODE + 0xA650, 0xB6CCB635u },
	{ 0x080EFBD2, 0x080EFC10, XN_BN4_CODE + 0xA6A2, 0x78707E9Fu },
	{ 0x080EFC10, 0x080EFC42, XN_BN4_CODE + 0xA6E0, 0xB0FF32BEu },
	{ 0x080EFC42, 0x080EFC9E, XN_BN4_CODE + 0xA722, 0x5F56DDE2u },
	{ 0x080EFC9E, 0x080EFCE2, XN_BN4_CODE + 0xA782, 0x6F46462Au },
	{ 0x080EFCE2, 0x080EFD06, XN_BN4_CODE + 0xA7D2, 0x74AE3F84u },
	{ 0x080EFD06, 0x080EFD3C, XN_BN4_CODE + 0xA802, 0x485979B8u },
	{ 0x080EFD3C, 0x080EFD72, XN_BN4_CODE + 0xA840, 0xF963E758u },
	{ 0x080EFD72, 0x080EFDB0, XN_BN4_CODE + 0xA882, 0xBA320A81u },
	{ 0x080EFDB0, 0x080EFE00, XN_BN4_CODE + 0xA8C0, 0x58062622u },
	{ 0x080EFE00, 0x080EFE36, XN_BN4_CODE + 0xA910, 0xED4CA13Au },
	{ 0x080EFE36, 0x080EFE62, XN_BN4_CODE + 0xA952, 0x9B23EB05u },
	{ 0x080EFE62, 0x080EFEA4, XN_BN4_CODE + 0xA982, 0x3B90D376u },
	{ 0x080EFEA4, 0x080EFEC8, XN_BN4_CODE + 0xA9D0, 0x81B2DD96u },
	{ 0x080EFEC8, 0x080EFEEC, XN_BN4_CODE + 0xAA00, 0xBAE07B24u },
	{ 0x080EFEEC, 0x080EFF74, XN_BN4_CODE + 0xAA30, 0xB6435623u },
	{ 0x080EFF74, 0x080EFF98, XN_BN4_CODE + 0xAAC0, 0x6540E1D4u },
	{ 0x080EFF98, 0x080F01C0, XN_BN4_CODE + 0xAAF0, 0x1D5C7220u },
};
static const XvData roll_data[] = {
	{ 0x080BC0E4, 0x080BC0F6, XV_ZERO },
	{ 0x080BC0F6, 0x080BC0F8, XV_RAW },
	{ 0x080BC0F8, 0x080BC17E, XV_ZERO },
	{ 0x080BC17E, 0x080BC180, XV_RAW },
	{ 0x080BC180, 0x080BC1B4, XV_ZERO },
	{ 0x080BC1D6, 0x080BC1D8, XV_RAW },
	{ 0x080BC1D8, 0x080BC1DC, XV_POOL },
	{ 0x080BC1DC, 0x080BC1E8, XV_TABLE },
	{ 0x080BC1F6, 0x080BC1F8, XV_RAW },
	{ 0x080BC1F8, 0x080BC1FC, XV_POOL },
	{ 0x080BC1FC, 0x080BC204, XV_TABLE },
	{ 0x080BC282, 0x080BC284, XV_RAW },
	{ 0x080BC284, 0x080BC288, XV_POOL },
	{ 0x080BC288, 0x080BC298, XV_RAW },
	{ 0x080BC2C0, 0x080BC2C8, XV_POOL },
	{ 0x080BC2C8, 0x080BC2D0, XV_RAW },
	{ 0x080BC2F8, 0x080BC300, XV_POOL },
	{ 0x080BC300, 0x080BC308, XV_RAW },
	{ 0x080BC39E, 0x080BC3A0, XV_RAW },
	{ 0x080BC3A0, 0x080BC3A4, XV_POOL },
	{ 0x080BC3A4, 0x080BC3B4, XV_RAW },
	{ 0x080BC3D2, 0x080BC3D4, XV_RAW },
	{ 0x080BC3D4, 0x080BC3D8, XV_POOL },
	{ 0x080BC3D8, 0x080BC3E8, XV_POOL },
	{ 0x080BC3E8, 0x080BC3F8, XV_RAW },
	{ 0x080BC3F8, 0x080BC3FC, XV_POOL },
	{ 0x080CE6F2, 0x080CE6F4, XV_RAW },
	{ 0x080CE6F4, 0x080CE6F8, XV_POOL },
	{ 0x080CE6F8, 0x080CE704, XV_TABLE },
	{ 0x080CE828, 0x080CE83C, XV_RAW },
	{ 0x080CE83C, 0x080CE840, XV_POOL },
	{ 0x080CD606, 0x080CD608, XV_RAW },
	{ 0x080CD608, 0x080CD60C, XV_POOL },
	{ 0x080CD60C, 0x080CD618, XV_TABLE },
	{ 0x080CD708, 0x080CD720, XV_RAW },
	{ 0x080CD720, 0x080CD728, XV_POOL },
	{ 0x080CD524, 0x080CD5F8, XV_RAW },
	{ 0x080CE5B0, 0x080CE6E0, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080EF890, 0x080EF894, XV_POOL },
	{ 0x080EF894, 0x080EF8B4, XV_TABLE },
	{ 0x080EFA08, 0x080EFA10, XV_POOL },
	{ 0x080EFA10, 0x080EFA14, XV_RAW },
	{ 0x080EFAAE, 0x080EFAB0, XV_ZERO },
	{ 0x080EFAB0, 0x080EFAB4, XV_POOL },
	{ 0x080EFAB4, 0x080EFAC0, XV_TABLE },
	{ 0x080EFB74, 0x080EFB78, XV_POOL },
	{ 0x080EFB78, 0x080EFB90, XV_TABLE },
	{ 0x080EFD1A, 0x080EFD1C, XV_ZERO },
	{ 0x080EFD1C, 0x080EFD20, XV_POOL },
	{ 0x080EFD20, 0x080EFD3C, XV_TABLE },
	{ 0x080EFEDC, 0x080EFEE0, XV_POOL },
	{ 0x080EFEE0, 0x080EFEEC, XV_TABLE },
	{ 0x080EFF2C, 0x080EFF34, XV_ZERO },
	{ 0x080F0062, 0x080F0064, XV_ZERO },
	{ 0x080F0064, 0x080F0068, XV_POOL },
	{ 0x080F0068, 0x080F0078, XV_RAW },
	{ 0x080F00E0, 0x080F00E4, XV_POOL },
	{ 0x080F00E4, 0x080F00F4, XV_RAW },
	{ 0x080F00F4, 0x080F01B8, XV_ZERO },
	{ 0x080F01B8, 0x080F01C0, XV_POOL },
};
static const XvPair roll_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FD0, 0x08002F7E },   /* map:bytes, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800A000, 0x0800CEA0 },   /* map:bytes, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
	{ 0x08010D4C, 0x080170C4 },   /* BN4's generic Navi state 2, its own state 2's tail: BN6's generic Navi state 2 (deleted), AIMED (audited) */
	{ 0x08010FA6, 0x08017888 },   /* BN4's generic Navi state 1, its own state 1's tail: BN6's generic Navi state 1 (on to its first state), AIMED (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014620, 0x0801BDDE },   /* map:bytes, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080F00F4, XN_BN4_CODE + 0x94E8 },   /* BN4_SPAWN_ENEMY: the summon's shim (xnavi_init.c), BN6's BN6_SPAWN_ENEMY_1 by the id BN6 numbers it */
};
static const XvImm roll_imms[] = {
	{ 0x0800A27A, THUMB_LDRB, 1, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BC1C4, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080BC1C8, THUMB_ADDS, 6, 0, 0x64, 0x80 },   /* its AI data's +0x64 in BN4, +0x80 in BN6 (AI_BLOCKS) */
	{ 0x080BC210, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080BC228, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 set (BN4_SET_ACTION's r0) */
	{ 0x080BC24A, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080BC2B4, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080BC2EC, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080CD6E4, THUMB_MOVS, 0, 0, 0x2, 0xFD },   /* its object's type 0x2: moved, the dispatch's 0xfd */
	{ 0x080CE74A, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE79A, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE7D6, THUMB_MOVS, 4, 0, 0x56, 0x99 },   /* its effect: 0x56 in BN4, 0x99 in BN6 (moved) */
	{ 0x080CE812, THUMB_MOVS, 0, 0, 0xB, 0xFE },   /* its object's type 0xb: moved, the dispatch's 0xfe */
	{ 0x080E3ABE, THUMB_ADDS, 4, 0, 0x2E, 0x9A },   /* its effect: 0x2e in BN4, 0x9a in BN6 (moved) */
	{ 0x080E3ADC, THUMB_MOVS, 0, 0, 0x17, 0xE3 },   /* its object's type 0x17: moved, the dispatch's 0xe3 */
	{ 0x080EF880, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080EF99A, THUMB_MOVS, 0, 0, 0x32, 0x63 },   /* its sound 0x131 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080EF99C, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x131 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080EFA9E, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080EFB24, THUMB_MOVS, 0, 0, 0x33, 0xD0 },   /* its sound 0x132 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080EFB26, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x132 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080EFB64, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080EFC7E, THUMB_MOVS, 0, 0, 0x96, 0x32 },   /* its sound 0x96: BN4's copied into BN6's empty slot 0x32, on its player 22 */
	{ 0x080EFD0A, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080EFDD6, THUMB_MOVS, 0, 0, 0x96, 0x32 },   /* its sound 0x96: BN4's copied into BN6's empty slot 0x32, on its player 22 */
	{ 0x080EFECC, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
};
static const XvNumber roll_numbers[] = {
	{ 0x080EFA08, 0x04050001, 0x04050001 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, Roll's MegaMan's state 44 at 0x080EF9EC, as 0x04050301): its bytes as 0x04050301's, its third byte 0 */
};
static const XvPair roll_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte roll_bytes[] = {
	{ 0x080CD540, 0x0C, 0x10 },   /* its table's kind 7: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CD541, 0x0F, 0xE4 },   /* its table's kind 7: list 3 0xf in BN4, list 4 0xe4 copied */
	{ 0x080CE615, 0x0C, 0x10 },   /* its table's kind 6: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CE616, 0x10, 0xE5 },   /* its table's kind 6: list 3 0x10 in BN4, list 4 0xe5 copied */
	{ 0x080CE625, 0x0C, 0x10 },   /* its table's kind 7: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CE626, 0x10, 0xE5 },   /* its table's kind 7: list 3 0x10 in BN4, list 4 0xe5 copied */
	{ 0x080CE635, 0x0C, 0x10 },   /* its table's kind 8: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CE636, 0x10, 0xE5 },   /* its table's kind 8: list 3 0x10 in BN4, list 4 0xe5 copied */
	{ 0x080CE645, 0x0C, 0x10 },   /* its table's kind 9: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CE646, 0x10, 0xE5 },   /* its table's kind 9: list 3 0x10 in BN4, list 4 0xe5 copied */
};
static const XvType roll_types[] = {
	{ 3, 0xFD, XV_TYPE_MOVED, 0x02 },   /* BN4's third-kind 0x2, moved, the dispatch's 0xfd */
	{ 3, 0xFE, XV_TYPE_MOVED, 0x0B },   /* BN4's third-kind 0xb, moved, the dispatch's 0xfe */
	{ 4, 0xE3, XV_TYPE_MOVED, 0x17 },   /* BN4's fourth-kind 0x17, moved, the dispatch's 0xe3 */
};
static const XvRef roll_states[] = {
	BN6(0x08016381), OWN(0x080BC1B5), OWN(0x080BC309), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080BC1C1), OWN(0x080EF87D), OWN(0x080EFA9B), OWN(0x080EFB61), OWN(0x080EFD07), OWN(0x080EFEC9),
};
static const XvSprite roll_sprites[] = {
	{ 2, 0x01, 2, 0x40, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 3, 0x0F, 4, 0xE4, XN_BN4_ART + 0x0, 0x1000 },
	{ 3, 0x10, 4, 0xE5, XN_BN4_ART + 0x1000, 0x800 },
};
static const XvId roll_effects[] = { { 0x2E, 0x9A }, { 0x56, 0x99 } };
static const XvSong roll_songs[] = {
	{ 0x96, 0x32, XN_BN4_ART + 0x1800, 0x21C0, 10 },   /* its sound 0x96, BN4's song copied, on BN6's player 10 */
	{ 0xCE, 0x33, XN_BN4_ART + 0x39C0, 0x21C0 },   /* its sound 0xce, BN4's song copied */
	{ 0x131, 0x63, XN_BN4_ART + 0x5B80, 0x740, 10 },   /* its sound 0x131, BN4's song copied, on BN6's player 10 */
	{ 0x132, 0xD0, XN_BN4_ART + 0x62C0, 0xC80 },   /* its sound 0x132, BN4's song copied */
	{ 0x8B, 0xE0, XN_BN4_ART + 0x6F40, 0x40 },   /* its sound 0x8b, BN4's song copied */
	{ 0xC2, 0x104, XN_BN4_ART + 0x6F80, 0x40 },   /* its sound 0xc2, BN4's song copied */
	{ 0xC3, 0x117, XN_BN4_ART + 0x6FC0, 0x40 },   /* its sound 0xc3, BN4's song copied */
};
static const XnInit roll_init = { NULL, 0, false, false, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */
static const XnSummonId roll_summon_ids[] = {
	{ 0x01, 0x2E4 },   /* Mettaur's, moved (its recipe's ids) */
	{ 0x02, 0x2E5 },   /* Mettaur's, moved (its recipe's ids) */
	{ 0x03, 0x2E6 },   /* Mettaur's, moved (its recipe's ids) */
	{ 0x04, 0x2E7 },   /* Mettaur's, moved (its recipe's ids) */
	{ 0x0E, 0x2C1 },   /* Billy's, moved (its recipe's ids) */
	{ 0x0F, 0x2C2 },   /* Billy's, moved (its recipe's ids) */
	{ 0x10, 0x2C3 },   /* Billy's, moved (its recipe's ids) */
	{ 0x39, 0x2EC },   /* Melody's, moved (its recipe's ids) */
};
static const XnSummon roll_summon = { XN_BN4_CODE + 0x94E8, OWN(0x0800A245), { 0x00000010, 0x0F8800A0, 0x00000030, 0x0F880080 }, roll_summon_ids, (int)(sizeof roll_summon_ids / sizeof *roll_summon_ids), 0x33 };   /* (BN4_SPAWN_ENEMY's masks by side, 080F01A8; its sound 0xce) */


static const XNavi bn4_roll = {
	.code = {
		.name = "Roll (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x1D,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 48,
		.first_id = XN_BN4_FIRST_ID + 0x0,
		.home = XN_BN4_HOMES + 0x0,
		.blocks = roll_blocks, .nblocks = (int)(sizeof roll_blocks / sizeof *roll_blocks),
		.data = roll_data, .ndata = (int)(sizeof roll_data / sizeof *roll_data),
		.calls = roll_calls, .ncalls = (int)(sizeof roll_calls / sizeof *roll_calls),
		.words = roll_words, .nwords = (int)(sizeof roll_words / sizeof *roll_words),
		.imms = roll_imms, .nimms = (int)(sizeof roll_imms / sizeof *roll_imms),
		.numbers = roll_numbers, .nnumbers = (int)(sizeof roll_numbers / sizeof *roll_numbers),
		.bytes = roll_bytes, .nbytes = (int)(sizeof roll_bytes / sizeof *roll_bytes),
		.types = roll_types, .ntypes = (int)(sizeof roll_types / sizeof *roll_types),
		.states = roll_states, .nstates = (int)(sizeof roll_states / sizeof *roll_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08011E88, .struct2 = 0x08011E88,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0x80, 0x81, 0x82, 0x83 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x04 },
		.sprites = roll_sprites, .nsprites = (int)(sizeof roll_sprites / sizeof *roll_sprites),
		.effects = roll_effects, .neffects = (int)(sizeof roll_effects / sizeof *roll_effects),
		.songs = roll_songs, .nsongs = (int)(sizeof roll_songs / sizeof *roll_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = OWN(0x080BC341),   /* (its hook A its update's call before its pre-step) */
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x04000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &roll_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.summon = &roll_summon,   /* (its summon: xnavi_init.c) */
};
/* ---- BN4's WoodMan (its type 0x46 there, its enemy ids 172-175), as Navi AI 59 with ids 0x3ac-0x3af ---- */
/* interim: its sound 0x8f plays 1 of its 2 tracks: BN6's player 30 has 1 where BN4's has 2 (BN6_MPLAYS against BN4_MPLAYS), the rest let go as BN6's MPlayStart starts no more tracks than its player has */

static const XvBlock woodman_blocks[] = {
	{ 0x080C8EC0, 0x080C91A8, XN_BN4_CODE + 0xAD20, 0xD063ED2Fu },
	{ 0x080CE6E0, 0x080CE840, XN_BN4_CODE + 0xB010, 0x5AA41525u },
	{ 0x080CDEB8, 0x080CE0A4, XN_BN4_CODE + 0xB170, 0x63D210C7u },
	{ 0x080DF9B0, 0x080DFA78, XN_BN4_CODE + 0xB360, 0xECE00DD1u },
	{ 0x080DFA78, 0x080DFD54, XN_BN4_CODE + 0xB430, 0x8020F70Eu },
	{ 0x080CE5B0, 0x080CE6E0, XN_BN4_CODE + 0xB710, 0x69329294u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0xB842, 0x793106FEu },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0xBC52, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0xBC70, 0xA9D6138Du },
	{ 0x0800C9FC, 0x0800CA28, XN_BN4_CODE + 0xBC80, 0x3A5341C2u },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0xBCB0, 0xDCE85B3Du },
	{ 0x0800CA4A, 0x0800CA60, XN_BN4_CODE + 0xBCE2, 0xC3C68B85u },
	{ 0x0800F734, 0x0800F780, XN_BN4_CODE + 0xBD00, 0x0198FB6Eu },
	{ 0x080EE752, 0x080EE774, XN_BN4_CODE + 0xBD52, 0xFF58F881u },
	{ 0x080F4C00, 0x080F4C24, XN_BN4_CODE + 0xBD80, 0xB875F795u },
	{ 0x080F4C24, 0x080F4C9C, XN_BN4_CODE + 0xBDB0, 0xACCEA440u },
	{ 0x080F4C9C, 0x080F4D7C, XN_BN4_CODE + 0xBE30, 0x26D95F1Cu },
	{ 0x080F4D7C, 0x080F4DA0, XN_BN4_CODE + 0xBF10, 0x05BBE887u },
	{ 0x080F4DA0, 0x080F4DCC, XN_BN4_CODE + 0xBF40, 0x4B3019A4u },
	{ 0x080F4DCC, 0x080F4E4C, XN_BN4_CODE + 0xBF70, 0x5FA17F35u },
	{ 0x080F4E4C, 0x080F4F08, XN_BN4_CODE + 0xBFF0, 0x40C2375Au },
	{ 0x080F4F08, 0x080F4F22, XN_BN4_CODE + 0xC0B0, 0xAF249139u },
	{ 0x080F4F22, 0x080F4F50, XN_BN4_CODE + 0xC0D2, 0x2466B374u },
	{ 0x080F4F50, 0x080F5024, XN_BN4_CODE + 0xC100, 0xE86DB124u },
	{ 0x080F5024, 0x080F5044, XN_BN4_CODE + 0xC1E0, 0x7E56FBFBu },
	{ 0x080F5044, 0x080F507C, XN_BN4_CODE + 0xC200, 0x4A532348u },
	{ 0x080F507C, 0x080F509C, XN_BN4_CODE + 0xC240, 0x82DBF945u },
	{ 0x080F509C, 0x080F50F0, XN_BN4_CODE + 0xC260, 0x5A881F9Bu },
	{ 0x080F50F0, 0x080F5100, XN_BN4_CODE + 0xC2C0, 0x5ABD7887u },
	{ 0x080F5100, 0x080F5124, XN_BN4_CODE + 0xC2D0, 0xD56A24A4u },
};
static const XvData woodman_data[] = {
	{ 0x080C8EC0, 0x080C8ED2, XV_ZERO },
	{ 0x080C8ED2, 0x080C8ED4, XV_RAW },
	{ 0x080C8ED4, 0x080C8F80, XV_ZERO },
	{ 0x080C8F96, 0x080C8F98, XV_RAW },
	{ 0x080C8F98, 0x080C8F9C, XV_POOL },
	{ 0x080C8F9C, 0x080C8FA0, XV_TABLE },
	{ 0x080C8FAE, 0x080C8FB0, XV_RAW },
	{ 0x080C8FB0, 0x080C8FB4, XV_POOL },
	{ 0x080C8FB4, 0x080C8FC0, XV_TABLE },
	{ 0x080C902C, 0x080C9030, XV_POOL },
	{ 0x080C9030, 0x080C9034, XV_RAW },
	{ 0x080C9082, 0x080C9084, XV_RAW },
	{ 0x080C9084, 0x080C9088, XV_POOL },
	{ 0x080C9088, 0x080C908C, XV_RAW },
	{ 0x080C90D4, 0x080C90D8, XV_POOL },
	{ 0x080C90D8, 0x080C90DC, XV_RAW },
	{ 0x080C911A, 0x080C911C, XV_RAW },
	{ 0x080C911C, 0x080C9120, XV_POOL },
	{ 0x080C9164, 0x080C9168, XV_POOL },
	{ 0x080C9168, 0x080C9178, XV_RAW },
	{ 0x080C9190, 0x080C9194, XV_POOL },
	{ 0x080C9194, 0x080C9198, XV_RAW },
	{ 0x080C9198, 0x080C91A8, XV_POOL },
	{ 0x080CE6F2, 0x080CE6F4, XV_RAW },
	{ 0x080CE6F4, 0x080CE6F8, XV_POOL },
	{ 0x080CE6F8, 0x080CE704, XV_TABLE },
	{ 0x080CE828, 0x080CE83C, XV_RAW },
	{ 0x080CE83C, 0x080CE840, XV_POOL },
	{ 0x080CDECA, 0x080CDECC, XV_RAW },
	{ 0x080CDECC, 0x080CDED0, XV_POOL },
	{ 0x080CDED0, 0x080CDEDC, XV_TABLE },
	{ 0x080CDF4E, 0x080CDF50, XV_RAW },
	{ 0x080CDF50, 0x080CDF54, XV_POOL },
	{ 0x080CDF54, 0x080CDF5C, XV_TABLE },
	{ 0x080CDFA8, 0x080CDFAC, XV_POOL },
	{ 0x080CDFBA, 0x080CDFBC, XV_RAW },
	{ 0x080CDFBC, 0x080CDFC0, XV_POOL },
	{ 0x080CDFC0, 0x080CDFCC, XV_TABLE },
	{ 0x080CE074, 0x080CE0A4, XV_RAW },
	{ 0x080DF9C2, 0x080DF9C4, XV_RAW },
	{ 0x080DF9C4, 0x080DF9C8, XV_POOL },
	{ 0x080DF9C8, 0x080DF9D4, XV_TABLE },
	{ 0x080DFA8A, 0x080DFA8C, XV_RAW },
	{ 0x080DFA8C, 0x080DFA90, XV_POOL },
	{ 0x080DFA90, 0x080DFA9C, XV_TABLE },
	{ 0x080DFB32, 0x080DFB34, XV_RAW },
	{ 0x080DFB34, 0x080DFB38, XV_POOL },
	{ 0x080DFB38, 0x080DFB48, XV_RAW },
	{ 0x080DFC0C, 0x080DFC10, XV_POOL },
	{ 0x080DFC10, 0x080DFC18, XV_TABLE },
	{ 0x080DFC18, 0x080DFC1C, XV_POOL },
	{ 0x080DFD0A, 0x080DFD10, XV_RAW },
	{ 0x080DFD10, 0x080DFD14, XV_POOL },
	{ 0x080DFD48, 0x080DFD54, XV_POOL },
	{ 0x080CE5B0, 0x080CE6E0, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0800F76C, 0x0800F770, XV_POOL },
	{ 0x0800F770, 0x0800F780, XV_RAW },
	{ 0x080F4C14, 0x080F4C18, XV_POOL },
	{ 0x080F4C18, 0x080F4C24, XV_TABLE },
	{ 0x080F4C94, 0x080F4C9C, XV_POOL },
	{ 0x080F4D72, 0x080F4D74, XV_ZERO },
	{ 0x080F4D74, 0x080F4D7C, XV_POOL },
	{ 0x080F4DB2, 0x080F4DB4, XV_ZERO },
	{ 0x080F4DB4, 0x080F4DB8, XV_POOL },
	{ 0x080F4DB8, 0x080F4DCC, XV_TABLE },
	{ 0x080F4E44, 0x080F4E4C, XV_POOL },
	{ 0x080F4EFE, 0x080F4F00, XV_ZERO },
	{ 0x080F4F00, 0x080F4F08, XV_POOL },
	{ 0x080F5010, 0x080F5014, XV_POOL },
	{ 0x080F5014, 0x080F5024, XV_RAW },
	{ 0x080F5036, 0x080F5038, XV_ZERO },
	{ 0x080F5038, 0x080F503C, XV_POOL },
	{ 0x080F503C, 0x080F5044, XV_TABLE },
	{ 0x080F508A, 0x080F508C, XV_ZERO },
	{ 0x080F508C, 0x080F5090, XV_POOL },
	{ 0x080F5090, 0x080F509C, XV_TABLE },
	{ 0x080F50E0, 0x080F50E4, XV_POOL },
	{ 0x080F50E4, 0x080F50E8, XV_RAW },
	{ 0x080F50E8, 0x080F50F0, XV_POOL },
};
static const XvPair woodman_calls[] = {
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
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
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
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080406A4, 0x0800A03C },   /* map:calls, DIFF (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm woodman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA06, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA1E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x0800CA4E, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA56, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C8F84, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C8F88, THUMB_ADDS, 6, 0, 0x64, 0x80 },   /* its AI data's +0x64 in BN4, +0x80 in BN6 (AI_BLOCKS) */
	{ 0x080C9020, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080C904A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C9078, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080C90A2, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C90CC, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080C90F2, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C9112, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080CDEDE, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080CDEE0, THUMB_MOVS, 2, 0, 0xB, 0xE6 },   /* its object's sprite: list 3 0xb in BN4, list 4 0xe6 in BN6 (copied) */
	{ 0x080CDF34, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CDFF8, THUMB_MOVS, 0, 0, 0x3F, 0xD0 },   /* its sound 0x13e (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080CDFFA, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x13e (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080CE056, THUMB_MOVS, 0, 0, 0x7, 0xFF },   /* its object's type 0x7: moved, the dispatch's 0xff */
	{ 0x080CE066, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE74A, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE79A, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE7D6, THUMB_MOVS, 4, 0, 0x56, 0x99 },   /* its effect: 0x56 in BN4, 0x99 in BN6 (moved) */
	{ 0x080CE812, THUMB_MOVS, 0, 0, 0xB, 0xCC },   /* its object's type 0xb: moved, the dispatch's 0xcc */
	{ 0x080DFA3C, THUMB_MOVS, 0, 0, 0x94, 0xCD },   /* its object's type 0x94: moved, the dispatch's 0xcd */
	{ 0x080DFA50, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DFA6A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DFAA0, THUMB_MOVS, 2, 0, 0x20, 0xE8 },   /* its object's sprite: list 4 0x20 in BN4, list 4 0xe8 in BN6 (copied) */
	{ 0x080DFB76, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DFBF6, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080DFBFC, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080DFC2C, THUMB_MOVS, 0, 0, 0xC7, 0x63 },   /* its sound 0xc7: BN4's copied into BN6's empty slot 0x63, on its player 9 */
	{ 0x080DFC52, THUMB_MOVS, 0, 0, 0x4C, 0xE0 },   /* its sound 0x14b (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080DFC54, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x14b (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080DFC88, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080DFCA8, THUMB_MOVS, 0, 0, 0x95, 0xCE },   /* its object's type 0x95: moved, the dispatch's 0xce */
	{ 0x080DFCB8, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080EE756, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F4C04, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F4D42, THUMB_MOVS, 0, 0, 0xA2, 0x33 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0x33, on its player 30 */
	{ 0x080F4DA4, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F4EE0, THUMB_MOVS, 0, 0, 0xA2, 0x33 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0x33, on its player 30 */
	{ 0x080F5028, THUMB_ADDS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F50BA, THUMB_MOVS, 0, 0, 0x8F, 0x32 },   /* its sound 0x8f: BN4's copied into BN6's empty slot 0x32, on its player 30 */
};
static const XvNumber woodman_numbers[] = {
	{ 0x080CDFA8, 0x03840000, 0x03840000 },   /* a panel's occupants' bits WoodMan's third kind 0x07 may not stand on (0x080CDF82, its panel's flags by 0x08009A86, BN6's 0x0800C8F8): each game's panel flags OR in their occupants' alliance words' high halves (BN4's collision +0x58 at 0x0800A410, BN6's +0x30 at IWRAM 0x03007974), the same words of both games' collision masks' tables (BN4_COLL_MASKS, BN6_COLL_MASKS: 0x2A80, 0x5584 alike) */
	{ 0x080DFD4C, 0x0C000000, 0x0C000000 },   /* the hits word's bits WoodMan's third kind 0x95 tests (0x080DFB78, its collision's +0x54, BN6's +0x70): the attackers' alliance words ORed in by both games' hit passes (0x08012BE8, BN6's 0x081D7840), as 0x0A800000 */
};
static const XvPair woodman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte woodman_bytes[] = {
	{ 0x080CE6B6, 0x3D, 0xE7 },   /* its table's kind 16: list 4 0x3d in BN4, 0xe7 copied */
	{ 0x080CE6C6, 0x3D, 0xE7 },   /* its table's kind 17: list 4 0x3d in BN4, 0xe7 copied */
	{ 0x080CE6D6, 0x3D, 0xE7 },   /* its table's kind 18: list 4 0x3d in BN4, 0xe7 copied */
};
static const XvType woodman_types[] = {
	{ 3, 0xFF, XV_TYPE_MOVED, 0x07 },   /* BN4's third-kind 0x7, moved, the dispatch's 0xff */
	{ 3, 0xCC, XV_TYPE_MOVED, 0x0B },   /* BN4's third-kind 0xb, moved, the dispatch's 0xcc */
	{ 3, 0xCD, XV_TYPE_MOVED, 0x94 },   /* BN4's third-kind 0x94, moved, the dispatch's 0xcd */
	{ 3, 0xCE, XV_TYPE_MOVED, 0x95 },   /* BN4's third-kind 0x95, moved, the dispatch's 0xce */
};
static const XvRef woodman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C8F81), OWN(0x080EE753), OWN(0x080F4C01), OWN(0x080F4DA1), OWN(0x080F5025),
};
static const XvSprite woodman_sprites[] = {
	{ 2, 0x0C, 2, 0x4B, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 3, 0x0B, 4, 0xE6, XN_BN4_ART + 0x0, 0x1800 },
	{ 4, 0x3D, 4, 0xE7, XN_BN4_ART + 0x1800, 0x800 },
	{ 4, 0x20, 4, 0xE8, XN_BN4_ART + 0x2000, 0x1000 },
};
static const XvId woodman_effects[] = { { 0x0F, 0x97 }, { 0x13, 0x92 }, { 0x56, 0x99 } };
static const XvSong woodman_songs[] = {
	{ 0x8F, 0x32, XN_BN4_ART + 0x3000, 0x80 },   /* its sound 0x8f, BN4's song copied */
	{ 0xA2, 0x33, XN_BN4_ART + 0x3080, 0x22C0 },   /* its sound 0xa2, BN4's song copied */
	{ 0xC7, 0x63, XN_BN4_ART + 0x5340, 0x40 },   /* its sound 0xc7, BN4's song copied */
	{ 0x13E, 0xD0, XN_BN4_ART + 0x5380, 0x40 },   /* its sound 0x13e, BN4's song copied */
	{ 0x14B, 0xE0, XN_BN4_ART + 0x53C0, 0xB40 },   /* its sound 0x14b, BN4's song copied */
};
static const XnInit woodman_init = { NULL, 0, false, true, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */
static const XnFar woodman_fars[] = {
	{ 0x080DFB8E, 0, 7, 0x28, 0x80 },   /* collision data +0x28 in BN4, +0x80 in BN6, past an ldrh's reach: its load and compare with 0 a shim's (its routine 080DFB58 pushes lr) */
};


static const XNavi bn4_woodman = {
	.code = {
		.name = "WoodMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x46,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 59,
		.first_id = XN_BN4_FIRST_ID + 0x2C,
		.home = XN_BN4_HOMES + 0x5800,
		.blocks = woodman_blocks, .nblocks = (int)(sizeof woodman_blocks / sizeof *woodman_blocks),
		.data = woodman_data, .ndata = (int)(sizeof woodman_data / sizeof *woodman_data),
		.calls = woodman_calls, .ncalls = (int)(sizeof woodman_calls / sizeof *woodman_calls),
		.words = woodman_words, .nwords = (int)(sizeof woodman_words / sizeof *woodman_words),
		.imms = woodman_imms, .nimms = (int)(sizeof woodman_imms / sizeof *woodman_imms),
		.numbers = woodman_numbers, .nnumbers = (int)(sizeof woodman_numbers / sizeof *woodman_numbers),
		.bytes = woodman_bytes, .nbytes = (int)(sizeof woodman_bytes / sizeof *woodman_bytes),
		.types = woodman_types, .ntypes = (int)(sizeof woodman_types / sizeof *woodman_types),
		.states = woodman_states, .nstates = (int)(sizeof woodman_states / sizeof *woodman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012098, .struct2 = 0x08012098,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xAC, 0xAD, 0xAE, 0xAF },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = woodman_sprites, .nsprites = (int)(sizeof woodman_sprites / sizeof *woodman_sprites),
		.effects = woodman_effects, .neffects = (int)(sizeof woodman_effects / sizeof *woodman_effects),
		.songs = woodman_songs, .nsongs = (int)(sizeof woodman_songs / sizeof *woodman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x04000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &woodman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.fars = woodman_fars, .nfars = (int)(sizeof woodman_fars / sizeof *woodman_fars),   /* (its loads past an immediate's reach, through shims of its home) */
};
/* ---- BN4's JunkMan (its type 0x47 there, its enemy ids 164-167), as Navi AI 57 with ids 0x3a4-0x3a7 ---- */

static const XvBlock junkman_blocks[] = {
	{ 0x080C91A8, 0x080C95E8, XN_BN4_CODE + 0xC300, 0xAE4BAC9Fu },
	{ 0x080DFD54, 0x080DFF8C, XN_BN4_CODE + 0xC740, 0x20B94FDAu },
	{ 0x080E018C, 0x080E0318, XN_BN4_CODE + 0xC980, 0x377B5C3Fu },
	{ 0x080E05F8, 0x080E06AC, XN_BN4_CODE + 0xCB10, 0xA2BB237Au },
	{ 0x080DFF8C, 0x080E018C, XN_BN4_CODE + 0xCBD0, 0xC72A04F4u },
	{ 0x0800AD2A, 0x0800B130, XN_BN4_CODE + 0xCDD2, 0x2BC6F75Du },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0xD1E2, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0xD200, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0xD210, 0xDCE85B3Du },
	{ 0x080D97F8, 0x080D9808, XN_BN4_CODE + 0xD240, 0x1F57393Cu },
	{ 0x080DF332, 0x080DF36C, XN_BN4_CODE + 0xD252, 0x060C3CC2u },
	{ 0x080F401C, 0x080F4040, XN_BN4_CODE + 0xD290, 0x3399F950u },
	{ 0x080F4040, 0x080F406A, XN_BN4_CODE + 0xD2C0, 0xD7AAF444u },
	{ 0x080F406A, 0x080F40A8, XN_BN4_CODE + 0xD2F2, 0xD9832D73u },
	{ 0x080F40A8, 0x080F40CC, XN_BN4_CODE + 0xD330, 0x6E3C899Au },
	{ 0x080F40CC, 0x080F40F8, XN_BN4_CODE + 0xD360, 0x35AF033Fu },
	{ 0x080F40F8, 0x080F4122, XN_BN4_CODE + 0xD390, 0xF53A9248u },
	{ 0x080F4122, 0x080F4160, XN_BN4_CODE + 0xD3C2, 0xBCBA3418u },
	{ 0x080F4160, 0x080F4188, XN_BN4_CODE + 0xD400, 0x40EEE1EEu },
	{ 0x080F4188, 0x080F41DC, XN_BN4_CODE + 0xD430, 0x9011DE60u },
	{ 0x080F41DC, 0x080F4200, XN_BN4_CODE + 0xD490, 0xADFC0187u },
	{ 0x080F4200, 0x080F422C, XN_BN4_CODE + 0xD4C0, 0x89870123u },
	{ 0x080F422C, 0x080F4256, XN_BN4_CODE + 0xD4F0, 0x1BE9F5D8u },
	{ 0x080F4256, 0x080F428E, XN_BN4_CODE + 0xD522, 0xB859D99Cu },
	{ 0x080F428E, 0x080F42B8, XN_BN4_CODE + 0xD562, 0x0FBA541Fu },
	{ 0x080F42B8, 0x080F42E2, XN_BN4_CODE + 0xD590, 0x3D629CC9u },
	{ 0x080F42E2, 0x080F433C, XN_BN4_CODE + 0xD5C2, 0xCEBF243Fu },
};
static const XvData junkman_data[] = {
	{ 0x080C91A8, 0x080C91BA, XV_ZERO },
	{ 0x080C91BA, 0x080C91BC, XV_RAW },
	{ 0x080C91BC, 0x080C9242, XV_ZERO },
	{ 0x080C9242, 0x080C9244, XV_RAW },
	{ 0x080C9244, 0x080C9270, XV_ZERO },
	{ 0x080C92C0, 0x080C92C4, XV_POOL },
	{ 0x080C92C4, 0x080C92C8, XV_TABLE },
	{ 0x080C9346, 0x080C9348, XV_RAW },
	{ 0x080C9348, 0x080C934C, XV_POOL },
	{ 0x080C942A, 0x080C942C, XV_RAW },
	{ 0x080C942C, 0x080C9430, XV_POOL },
	{ 0x080C9430, 0x080C9434, XV_RAW },
	{ 0x080C9434, 0x080C9438, XV_POOL },
	{ 0x080C956A, 0x080C956C, XV_RAW },
	{ 0x080C956C, 0x080C9570, XV_POOL },
	{ 0x080C9570, 0x080C9574, XV_RAW },
	{ 0x080C9574, 0x080C9578, XV_POOL },
	{ 0x080C9578, 0x080C9588, XV_RAW },
	{ 0x080C95AC, 0x080C95B8, XV_POOL },
	{ 0x080C95B8, 0x080C95C4, XV_RAW },
	{ 0x080C95C4, 0x080C95C8, XV_POOL },
	{ 0x080C95C8, 0x080C95CC, XV_RAW },
	{ 0x080C95CC, 0x080C95D8, XV_POOL },
	{ 0x080C95D8, 0x080C95E8, XV_RAW },
	{ 0x080DFD62, 0x080DFD64, XV_RAW },
	{ 0x080DFD64, 0x080DFD68, XV_POOL },
	{ 0x080DFD68, 0x080DFD74, XV_TABLE },
	{ 0x080DFEAC, 0x080DFEB0, XV_POOL },
	{ 0x080DFEB0, 0x080DFEB8, XV_TABLE },
	{ 0x080DFF30, 0x080DFF34, XV_POOL },
	{ 0x080DFF34, 0x080DFF40, XV_RAW },
	{ 0x080DFF40, 0x080DFF44, XV_POOL },
	{ 0x080DFF54, 0x080DFF58, XV_POOL },
	{ 0x080DFF58, 0x080DFF60, XV_RAW },
	{ 0x080DFF8A, 0x080DFF8C, XV_RAW },
	{ 0x080E019A, 0x080E019C, XV_RAW },
	{ 0x080E019C, 0x080E01A0, XV_POOL },
	{ 0x080E01A0, 0x080E01AC, XV_TABLE },
	{ 0x080E026C, 0x080E0270, XV_POOL },
	{ 0x080E0270, 0x080E0278, XV_TABLE },
	{ 0x080E02E4, 0x080E02E8, XV_POOL },
	{ 0x080E0606, 0x080E0608, XV_RAW },
	{ 0x080E0608, 0x080E060C, XV_POOL },
	{ 0x080E060C, 0x080E0618, XV_TABLE },
	{ 0x080E063A, 0x080E063E, XV_RAW },
	{ 0x080DFF9A, 0x080DFF9C, XV_RAW },
	{ 0x080DFF9C, 0x080DFFA0, XV_POOL },
	{ 0x080DFFA0, 0x080DFFAC, XV_TABLE },
	{ 0x080E009A, 0x080E009C, XV_RAW },
	{ 0x080E009C, 0x080E00A0, XV_POOL },
	{ 0x080E00A0, 0x080E00AC, XV_TABLE },
	{ 0x080E00E2, 0x080E00E4, XV_RAW },
	{ 0x080E00E4, 0x080E00E8, XV_POOL },
	{ 0x080E016A, 0x080E016C, XV_RAW },
	{ 0x080E016C, 0x080E0170, XV_POOL },
	{ 0x0800AD7E, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B130, XV_POOL },
	{ 0x080DF344, 0x080DF364, XV_ZERO },
	{ 0x080DF364, 0x080DF36C, XV_POOL },
	{ 0x080F4030, 0x080F4034, XV_POOL },
	{ 0x080F4034, 0x080F4040, XV_TABLE },
	{ 0x080F40E0, 0x080F40E4, XV_POOL },
	{ 0x080F40E4, 0x080F40F8, XV_TABLE },
	{ 0x080F4214, 0x080F4218, XV_POOL },
	{ 0x080F4218, 0x080F422C, XV_TABLE },
};
static const XvPair junkman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800A030, 0x0800CED0 },   /* map:bytes, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x08010FA6, 0x08017888 },   /* BN4's generic Navi state 1, its own state 1's tail: BN6's generic Navi state 1 (on to its first state), AIMED (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080124C8, 0x080198CE },   /* map:calls, LAYOUT */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801466A, 0x0801BE28 },   /* map:calls, DIFF (audited) */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080406A4, 0x0800A03C },   /* map:calls, DIFF (audited) */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm junkman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800AD6A, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD6C, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C9280, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C92EE, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080C9306, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080C933A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C935C, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C941A, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C958A, THUMB_MOVS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080DF33E, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DFD78, THUMB_MOVS, 2, 0, 0x3C, 0xE9 },   /* its object's sprite: list 4 0x3c in BN4, list 4 0xe9 in BN6 (copied) */
	{ 0x080DFDC0, THUMB_STRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DFE18, THUMB_MOVS, 0, 0, 0xC8, 0xE0 },   /* its sound 0xc8: BN4's copied into BN6's empty slot 0xe0, on its player 11 */
	{ 0x080DFE84, THUMB_MOVS, 4, 0, 0x0, 0x9C },   /* its effect: 0x0 in BN4, 0x9c in BN6 (moved) */
	{ 0x080DFE8A, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080DFE90, THUMB_MOVS, 0, 0, 0xC8, 0xE0 },   /* its sound 0xc8: BN4's copied into BN6's empty slot 0xe0, on its player 11 */
	{ 0x080DFEC4, THUMB_MOVS, 0, 0, 0xA0, 0x32 },   /* its sound 0xa0: BN4's copied into BN6's empty slot 0x32, on its player 29 */
	{ 0x080DFEF8, THUMB_MOVS, 0, 0, 0xBF, 0x63 },   /* its sound 0xbf: BN4's copied into BN6's empty slot 0x63, on its player 9 */
	{ 0x080DFF46, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DFF64, THUMB_MOVS, 0, 0, 0x96, 0xCF },   /* its object's type 0x96: moved, the dispatch's 0xcf */
	{ 0x080DFFB0, THUMB_MOVS, 2, 0, 0x3B, 0xEA },   /* its object's sprite: list 4 0x3b in BN4, list 4 0xea in BN6 (copied) */
	{ 0x080DFFFE, THUMB_STRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E0174, THUMB_MOVS, 0, 0, 0x97, 0xD0 },   /* its object's type 0x97: moved, the dispatch's 0xd0 */
	{ 0x080E01B0, THUMB_MOVS, 2, 0, 0x3A, 0xEB },   /* its object's sprite: list 4 0x3a in BN4, list 4 0xeb in BN6 (copied) */
	{ 0x080E02F8, THUMB_MOVS, 0, 0, 0x98, 0xD1 },   /* its object's type 0x98: moved, the dispatch's 0xd1 */
	{ 0x080E0692, THUMB_MOVS, 0, 0, 0x9B, 0xD2 },   /* its object's type 0x9b: moved, the dispatch's 0xd2 */
	{ 0x080F4020, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F40D0, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F41B8, THUMB_MOVS, 0, 0, 0xC0, 0xD0 },   /* its sound 0xc0: BN4's copied into BN6's empty slot 0xd0, on its player 27 */
	{ 0x080F4204, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F4312, THUMB_MOVS, 0, 0, 0xA2, 0x33 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0x33, on its player 30 */
};
static const XvNumber junkman_numbers[] = {
	{ 0x080DF364, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
	{ 0x080DF368, 0x05800000, 0x05800000 },   /* SearchMan's shot's test (0x080DF332): the hits word's bits of a side 0 object's foes (0x0A800000 a side 1 one's), as BN4_COLL_MASKS' and BN6_COLL_MASKS' alliance bits */
	{ 0x080E02E4, 0x06050A01, 0x06050A01 },   /* a collision region's spawn word (JunkMan's third kind 0x98's, 0x080E02D8, its r4 to 0x080CD7E2): BN6's own attacks pass the same to its twin 0x080C6BDA (seven of its pools, 0x080BD3A0 the first) */
};
static const XvPair junkman_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvType junkman_types[] = {
	{ 3, 0xCF, XV_TYPE_MOVED, 0x96 },   /* BN4's third-kind 0x96, moved, the dispatch's 0xcf */
	{ 3, 0xD0, XV_TYPE_MOVED, 0x97 },   /* BN4's third-kind 0x97, moved, the dispatch's 0xd0 */
	{ 3, 0xD1, XV_TYPE_MOVED, 0x98 },   /* BN4's third-kind 0x98, moved, the dispatch's 0xd1 */
	{ 3, 0xD2, XV_TYPE_MOVED, 0x9B },   /* BN4's third-kind 0x9b, moved, the dispatch's 0xd2 */
};
static const XvRef junkman_states[] = {
	BN6(0x08016381), OWN(0x080C9271), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C92AF), OWN(0x080F401D), OWN(0x080F40CD), OWN(0x080F4201),
};
static const XvSprite junkman_sprites[] = {
	{ 2, 0x0A, 2, 0x49, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 4, 0x3C, 4, 0xE9, XN_BN4_ART + 0x0, 0x800 },
	{ 4, 0x3B, 4, 0xEA, XN_BN4_ART + 0x800, 0x800 },
	{ 4, 0x3A, 4, 0xEB, XN_BN4_ART + 0x1000, 0x1000 },
	{ 5, 0x00, 5, 0x9D, XN_BN4_ART + 0x2000, 0x1C00 },
};
static const XvId junkman_effects[] = { { 0x00, 0x9C } };
static const XvSong junkman_songs[] = {
	{ 0xA0, 0x32, XN_BN4_ART + 0x3C00, 0x900 },   /* its sound 0xa0, BN4's song copied */
	{ 0xA2, 0x33, XN_BN4_ART + 0x4500, 0x22C0 },   /* its sound 0xa2, BN4's song copied */
	{ 0xBF, 0x63, XN_BN4_ART + 0x67C0, 0x40 },   /* its sound 0xbf, BN4's song copied */
	{ 0xC0, 0xD0, XN_BN4_ART + 0x6800, 0x880 },   /* its sound 0xc0, BN4's song copied */
	{ 0xC8, 0xE0, XN_BN4_ART + 0x7080, 0xB40 },   /* its sound 0xc8, BN4's song copied */
	{ 0x14A, 0x104, XN_BN4_ART + 0x7BC0, 0x40 },   /* its sound 0x14a, BN4's song copied */
};
static const XvSoundCall junkman_sound_calls[] = {
	{ 0x080F42C8, 0x104 },   /* its sound 0x14a (movs and adds #0xff) at the pool's 0x104, past a byte */
};
static const XnInit junkman_init = { NULL, 0, false, false, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */
static const XnPreCall junkman_pre[] = {
	{ OWN(0x080C9499), 11 },
	{ OWN(0x080C94AF), XN_R0_ANY },
};


static const XNavi bn4_junkman = {
	.code = {
		.name = "JunkMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x47,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 57,
		.first_id = XN_BN4_FIRST_ID + 0x24,
		.home = XN_BN4_HOMES + 0x4800,
		.blocks = junkman_blocks, .nblocks = (int)(sizeof junkman_blocks / sizeof *junkman_blocks),
		.data = junkman_data, .ndata = (int)(sizeof junkman_data / sizeof *junkman_data),
		.calls = junkman_calls, .ncalls = (int)(sizeof junkman_calls / sizeof *junkman_calls),
		.words = junkman_words, .nwords = (int)(sizeof junkman_words / sizeof *junkman_words),
		.imms = junkman_imms, .nimms = (int)(sizeof junkman_imms / sizeof *junkman_imms),
		.numbers = junkman_numbers, .nnumbers = (int)(sizeof junkman_numbers / sizeof *junkman_numbers),
		.types = junkman_types, .ntypes = (int)(sizeof junkman_types / sizeof *junkman_types),
		.states = junkman_states, .nstates = (int)(sizeof junkman_states / sizeof *junkman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012038, .struct2 = 0x08012038,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xA4, 0xA5, 0xA6, 0xA7 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = false, .palette = 0, .flags = 0x00 },
		.sprites = junkman_sprites, .nsprites = (int)(sizeof junkman_sprites / sizeof *junkman_sprites),
		.effects = junkman_effects, .neffects = (int)(sizeof junkman_effects / sizeof *junkman_effects),
		.songs = junkman_songs, .nsongs = (int)(sizeof junkman_songs / sizeof *junkman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = junkman_sound_calls, .nsound_calls = (int)(sizeof junkman_sound_calls / sizeof *junkman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x04000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &junkman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.pre = junkman_pre, .npre = 2,   /* (its update's calls between its pre-step and its runner, its hook A's shim) */
	.runner_r4 = true,   /* (its states run with r4 its +0 byte, as BN4's Navi runner: xnavirecipe_bn4_objects.RUNNER_R4) */
	.record_list = 1,   /* (its records' sprite list, BN4's preload's alone: its battle sprite its init's) */
};
/* ---- BN4's TopMan (its type 0x9 there, its enemy ids 176-179), as Navi AI 60 with ids 0x3b0-0x3b3 ---- */

static const XvBlock topman_blocks[] = {
	{ 0x080B68B0, 0x080B73C8, XN_BN4_CODE + 0xD620, 0x7BE7F845u },
	{ 0x080D02F8, 0x080D055C, XN_BN4_CODE + 0xE140, 0x7FDE117Au },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0xE3B2, 0x793106FEu },
	{ 0x080B552A, 0x080B5594, XN_BN4_CODE + 0xE7C2, 0x29597AFDu },
	{ 0x080B56A4, 0x080B56E4, XN_BN4_CODE + 0xE830, 0x67EEC233u },
};
static const XvData topman_data[] = {
	{ 0x080B68B0, 0x080B68C2, XV_ZERO },
	{ 0x080B68C2, 0x080B68C4, XV_RAW },
	{ 0x080B68C4, 0x080B6946, XV_ZERO },
	{ 0x080B6946, 0x080B6948, XV_RAW },
	{ 0x080B6948, 0x080B697C, XV_ZERO },
	{ 0x080B69A6, 0x080B69A8, XV_RAW },
	{ 0x080B69A8, 0x080B69AC, XV_POOL },
	{ 0x080B69AC, 0x080B69BC, XV_TABLE },
	{ 0x080B6A60, 0x080B6A64, XV_POOL },
	{ 0x080B6B9A, 0x080B6B9C, XV_RAW },
	{ 0x080B6B9C, 0x080B6BA4, XV_POOL },
	{ 0x080B6C0A, 0x080B6C0C, XV_RAW },
	{ 0x080B6C0C, 0x080B6C10, XV_POOL },
	{ 0x080B6C10, 0x080B6C20, XV_RAW },
	{ 0x080B6C20, 0x080B6C24, XV_POOL },
	{ 0x080B6C24, 0x080B6C2C, XV_RAW },
	{ 0x080B6C6E, 0x080B6C70, XV_RAW },
	{ 0x080B6C70, 0x080B6C7C, XV_POOL },
	{ 0x080B6C8A, 0x080B6C8C, XV_RAW },
	{ 0x080B6C8C, 0x080B6C90, XV_POOL },
	{ 0x080B6D0A, 0x080B6D0C, XV_RAW },
	{ 0x080B6D0C, 0x080B6D14, XV_POOL },
	{ 0x080B6D54, 0x080B6D58, XV_POOL },
	{ 0x080B6D58, 0x080B6D68, XV_TABLE },
	{ 0x080B6E20, 0x080B6E24, XV_POOL },
	{ 0x080B6E24, 0x080B6E30, XV_POOL },
	{ 0x080B6E30, 0x080B6E3C, XV_RAW },
	{ 0x080B6E5E, 0x080B6E60, XV_RAW },
	{ 0x080B6E60, 0x080B6E64, XV_POOL },
	{ 0x080B6E64, 0x080B6E84, XV_TABLE },
	{ 0x080B6ECA, 0x080B6ECC, XV_RAW },
	{ 0x080B6ECC, 0x080B6ED0, XV_POOL },
	{ 0x080B6F82, 0x080B6F84, XV_RAW },
	{ 0x080B6F84, 0x080B6F88, XV_POOL },
	{ 0x080B6F88, 0x080B6F8C, XV_RAW },
	{ 0x080B7008, 0x080B7010, XV_POOL },
	{ 0x080B7088, 0x080B708C, XV_POOL },
	{ 0x080B708C, 0x080B70A0, XV_TABLE },
	{ 0x080B71D4, 0x080B71DC, XV_POOL },
	{ 0x080B7206, 0x080B7208, XV_RAW },
	{ 0x080B7208, 0x080B720C, XV_POOL },
	{ 0x080B720C, 0x080B7234, XV_TABLE },
	{ 0x080B72BA, 0x080B72BC, XV_RAW },
	{ 0x080B72BC, 0x080B72C4, XV_POOL },
	{ 0x080B72C4, 0x080B72CC, XV_RAW },
	{ 0x080B730A, 0x080B730C, XV_RAW },
	{ 0x080B730C, 0x080B7310, XV_POOL },
	{ 0x080B739E, 0x080B73A0, XV_RAW },
	{ 0x080B73A0, 0x080B73AC, XV_POOL },
	{ 0x080B73AC, 0x080B73C8, XV_RAW },
	{ 0x080D030A, 0x080D030C, XV_RAW },
	{ 0x080D030C, 0x080D0310, XV_POOL },
	{ 0x080D0310, 0x080D031C, XV_TABLE },
	{ 0x080D03CE, 0x080D03D0, XV_RAW },
	{ 0x080D03D0, 0x080D03D4, XV_POOL },
	{ 0x080D03D4, 0x080D03D8, XV_RAW },
	{ 0x080D048E, 0x080D0490, XV_RAW },
	{ 0x080D0490, 0x080D0494, XV_POOL },
	{ 0x080D0494, 0x080D049C, XV_TABLE },
	{ 0x080D0520, 0x080D0528, XV_POOL },
	{ 0x080D0556, 0x080D0558, XV_RAW },
	{ 0x080D0558, 0x080D055C, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080B557E, 0x080B5580, XV_ZERO },
	{ 0x080B5580, 0x080B5584, XV_POOL },
	{ 0x080B5584, 0x080B5594, XV_RAW },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
};
static const XvPair topman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EAC, 0x08002E52 },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE30, 0x0800E708 },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm topman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080B69C2, THUMB_LDRH, 1, 3, 0x1E, 0x2E },   /* collision data +0x1e in BN4, +0x2e in BN6 */
	{ 0x080B69C8, THUMB_STRH, 0, 3, 0x1E, 0x2E },   /* collision data +0x1e in BN4, +0x2e in BN6 */
	{ 0x080B69CC, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080B69E0, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B6A2C, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080B6A44, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B6A4E, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 written */
	{ 0x080B6ABA, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B6D26, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080B6D3C, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B6D96, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080B6DAA, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B6DCA, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080B6E46, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B6EC0, THUMB_CMP, 1, 0, 0xB, 0xD },   /* its CurAction 11 compared */
	{ 0x080B6EFC, THUMB_CMP, 1, 0, 0x9, 0xB },   /* its CurAction 9 compared */
	{ 0x080B6F26, THUMB_MOVS, 0, 0, 0xAC, 0xD0 },   /* its sound 0xac: BN4's copied into BN6's empty slot 0xd0, on its player 27 */
	{ 0x080B6F72, THUMB_MOVS, 0, 0, 0xB5, 0xE0 },   /* its sound 0xb5: BN4's copied into BN6's empty slot 0xe0, on its player 19 */
	{ 0x080B702A, THUMB_CMP, 1, 0, 0xB, 0xD },   /* its CurAction 11 compared */
	{ 0x080B7052, THUMB_CMP, 1, 0, 0xB, 0xD },   /* its CurAction 11 compared */
	{ 0x080B7070, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B71EE, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B723E, THUMB_MOVS, 0, 0, 0xAC, 0xD0 },   /* its sound 0xac: BN4's copied into BN6's empty slot 0xd0, on its player 27 */
	{ 0x080B7284, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080B728E, THUMB_STRH, 0, 3, 0x1E, 0x2E },   /* collision data +0x1e in BN4, +0x2e in BN6 */
	{ 0x080B7344, THUMB_MOVS, 4, 0, 0x6, 0x9F },   /* its effect: 0x6 in BN4, 0x9f in BN6 (moved) */
	{ 0x080B7352, THUMB_MOVS, 0, 0, 0xA2, 0x33 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0x33, on its player 30 */
	{ 0x080D0320, THUMB_MOVS, 2, 0, 0x12, 0x4C },   /* its object's sprite: his own battle sprite, list 2 0x12 in BN4, 0x4c in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D03BE, THUMB_MOVS, 0, 0, 0xA0, 0x32 },   /* its sound 0xa0: BN4's copied into BN6's empty slot 0x32, on its player 29 */
	{ 0x080D0418, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D0478, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080D047E, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080D04AA, THUMB_MOVS, 0, 0, 0xAB, 0x63 },   /* its sound 0xab: BN4's copied into BN6's empty slot 0x63, on its player 28 */
	{ 0x080D04FE, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D052C, THUMB_MOVS, 0, 0, 0x1B, 0xD3 },   /* its object's type 0x1b: moved, the dispatch's 0xd3 */
	{ 0x080D053C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber topman_numbers[] = {
	{ 0x080B700C, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
};
static const XvType topman_types[] = {
	{ 3, 0xD3, XV_TYPE_MOVED, 0x1B },   /* BN4's third-kind 0x1b, moved, the dispatch's 0xd3 */
};
static const XvRef topman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), OWN(0x080B697D), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080B6995), OWN(0x080B6D33), OWN(0x080B6D47), OWN(0x080B6E51), OWN(0x080B707B), OWN(0x080B71F9),
};
static const XvSprite topman_sprites[] = {
	{ 2, 0x12, 2, 0x4C, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 5, 0x0A, 5, 0x9F, XN_BN4_ART + 0x0, 0xD00 },
};
static const XvId topman_effects[] = { { 0x06, 0x9F }, { 0x0F, 0x97 }, { 0x13, 0x92 }, { 0x14, 0x93 }, { 0x15, 0x90 } };
static const XvSong topman_songs[] = {
	{ 0xA0, 0x32, XN_BN4_ART + 0xD00, 0x900 },   /* its sound 0xa0, BN4's song copied */
	{ 0xA2, 0x33, XN_BN4_ART + 0x1600, 0x22C0 },   /* its sound 0xa2, BN4's song copied */
	{ 0xAB, 0x63, XN_BN4_ART + 0x38C0, 0x1080 },   /* its sound 0xab, BN4's song copied */
	{ 0xAC, 0xD0, XN_BN4_ART + 0x4940, 0xB40 },   /* its sound 0xac, BN4's song copied */
	{ 0xB5, 0xE0, XN_BN4_ART + 0x5480, 0xF40 },   /* its sound 0xb5, BN4's song copied */
	{ 0xB6, 0x104, XN_BN4_ART + 0x63C0, 0x1A80 },   /* its sound 0xb6, BN4's song copied */
};
static const XvSoundCall topman_sound_calls[] = {
	{ 0x080B7292, 0x104 },   /* its sound 0xb6 at the pool's 0x104, past a byte */
};
static const XnInit topman_init = { NULL, 0, false, true, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */


static const XNavi bn4_topman = {
	.code = {
		.name = "TopMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x09,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 60,
		.first_id = XN_BN4_FIRST_ID + 0x30,
		.home = XN_BN4_HOMES + 0x6000,
		.blocks = topman_blocks, .nblocks = (int)(sizeof topman_blocks / sizeof *topman_blocks),
		.data = topman_data, .ndata = (int)(sizeof topman_data / sizeof *topman_data),
		.calls = topman_calls, .ncalls = (int)(sizeof topman_calls / sizeof *topman_calls),
		.imms = topman_imms, .nimms = (int)(sizeof topman_imms / sizeof *topman_imms),
		.numbers = topman_numbers, .nnumbers = (int)(sizeof topman_numbers / sizeof *topman_numbers),
		.types = topman_types, .ntypes = (int)(sizeof topman_types / sizeof *topman_types),
		.states = topman_states, .nstates = (int)(sizeof topman_states / sizeof *topman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x080120C8, .struct2 = 0x080120C8,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xB0, 0xB1, 0xB2, 0xB3 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = topman_sprites, .nsprites = (int)(sizeof topman_sprites / sizeof *topman_sprites),
		.effects = topman_effects, .neffects = (int)(sizeof topman_effects / sizeof *topman_effects),
		.songs = topman_songs, .nsongs = (int)(sizeof topman_songs / sizeof *topman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = topman_sound_calls, .nsound_calls = (int)(sizeof topman_sound_calls / sizeof *topman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x03000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &topman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's SparkMan (its type 0xb there, its enemy ids 192-195), as Navi AI 64 with ids 0x3c0-0x3c3 ---- */

static const XvBlock sparkman_blocks[] = {
	{ 0x080B7734, 0x080B7DB4, XN_BN4_CODE + 0xE870, 0xFC0BB99Fu },
	{ 0x080D1678, 0x080D173C, XN_BN4_CODE + 0xEEF0, 0x3DA2C11Eu },
	{ 0x080D173C, 0x080D1944, XN_BN4_CODE + 0xEFC0, 0x4D568C7Bu },
	{ 0x080CD5F8, 0x080CD728, XN_BN4_CODE + 0xF1D0, 0x0069BF7Du },
	{ 0x080D10D0, 0x080D12BC, XN_BN4_CODE + 0xF300, 0xB2C2B8C5u },
	{ 0x080D0D64, 0x080D0FFC, XN_BN4_CODE + 0xF4F0, 0x30FB2668u },
	{ 0x080CD524, 0x080CD5F8, XN_BN4_CODE + 0xF790, 0x40F51A6Du },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0xF872, 0x793106FEu },
	{ 0x08014446, 0x0801447A, XN_BN4_CODE + 0xFC82, 0x6AADAE25u },
	{ 0x080B552A, 0x080B5594, XN_BN4_CODE + 0xFCC2, 0x29597AFDu },
};
static const XvData sparkman_data[] = {
	{ 0x080B7734, 0x080B7746, XV_ZERO },
	{ 0x080B7746, 0x080B7748, XV_RAW },
	{ 0x080B7748, 0x080B77F4, XV_ZERO },
	{ 0x080B7806, 0x080B7808, XV_RAW },
	{ 0x080B7808, 0x080B780C, XV_POOL },
	{ 0x080B780C, 0x080B7810, XV_TABLE },
	{ 0x080B781E, 0x080B7820, XV_RAW },
	{ 0x080B7820, 0x080B7824, XV_POOL },
	{ 0x080B7824, 0x080B7828, XV_TABLE },
	{ 0x080B7988, 0x080B7994, XV_POOL },
	{ 0x080B7A14, 0x080B7A18, XV_POOL },
	{ 0x080B7A18, 0x080B7A1C, XV_RAW },
	{ 0x080B7A1C, 0x080B7A28, XV_POOL },
	{ 0x080B7A7A, 0x080B7A7C, XV_RAW },
	{ 0x080B7A7C, 0x080B7A80, XV_POOL },
	{ 0x080B7A80, 0x080B7A8C, XV_TABLE },
	{ 0x080B7AEE, 0x080B7AF0, XV_RAW },
	{ 0x080B7AF0, 0x080B7AF4, XV_POOL },
	{ 0x080B7AF4, 0x080B7AF8, XV_RAW },
	{ 0x080B7B2E, 0x080B7B30, XV_RAW },
	{ 0x080B7B30, 0x080B7B34, XV_POOL },
	{ 0x080B7B34, 0x080B7B40, XV_TABLE },
	{ 0x080B7BAA, 0x080B7BAC, XV_RAW },
	{ 0x080B7BAC, 0x080B7BC8, XV_POOL },
	{ 0x080B7BC8, 0x080B7BCC, XV_RAW },
	{ 0x080B7BDA, 0x080B7BDC, XV_RAW },
	{ 0x080B7BDC, 0x080B7BE0, XV_POOL },
	{ 0x080B7BE0, 0x080B7BF4, XV_TABLE },
	{ 0x080B7CA4, 0x080B7CA8, XV_POOL },
	{ 0x080B7CA8, 0x080B7CAC, XV_RAW },
	{ 0x080B7CCE, 0x080B7CD0, XV_RAW },
	{ 0x080B7CD0, 0x080B7CD4, XV_POOL },
	{ 0x080B7CD4, 0x080B7CE8, XV_TABLE },
	{ 0x080B7D8C, 0x080B7D90, XV_POOL },
	{ 0x080B7D90, 0x080B7D94, XV_RAW },
	{ 0x080B7D94, 0x080B7D98, XV_POOL },
	{ 0x080B7D98, 0x080B7DB4, XV_RAW },
	{ 0x080D168A, 0x080D168C, XV_RAW },
	{ 0x080D168C, 0x080D1690, XV_POOL },
	{ 0x080D1690, 0x080D169C, XV_TABLE },
	{ 0x080D1738, 0x080D173C, XV_POOL },
	{ 0x080D174E, 0x080D1750, XV_RAW },
	{ 0x080D1750, 0x080D1754, XV_POOL },
	{ 0x080D1754, 0x080D1760, XV_TABLE },
	{ 0x080D181E, 0x080D1820, XV_RAW },
	{ 0x080D1820, 0x080D1824, XV_POOL },
	{ 0x080D1824, 0x080D182C, XV_TABLE },
	{ 0x080D1904, 0x080D1908, XV_POOL },
	{ 0x080D1908, 0x080D1918, XV_RAW },
	{ 0x080D1918, 0x080D191C, XV_POOL },
	{ 0x080D191C, 0x080D1920, XV_RAW },
	{ 0x080D193E, 0x080D1940, XV_RAW },
	{ 0x080D1940, 0x080D1944, XV_POOL },
	{ 0x080CD606, 0x080CD608, XV_RAW },
	{ 0x080CD608, 0x080CD60C, XV_POOL },
	{ 0x080CD60C, 0x080CD618, XV_TABLE },
	{ 0x080CD712, 0x080CD720, XV_RAW },
	{ 0x080CD720, 0x080CD728, XV_POOL },
	{ 0x080D10E2, 0x080D10E4, XV_RAW },
	{ 0x080D10E4, 0x080D10E8, XV_POOL },
	{ 0x080D10E8, 0x080D10F4, XV_TABLE },
	{ 0x080D11A6, 0x080D11A8, XV_RAW },
	{ 0x080D11A8, 0x080D11AC, XV_POOL },
	{ 0x080D11AC, 0x080D11B4, XV_RAW },
	{ 0x080D11E8, 0x080D11EC, XV_POOL },
	{ 0x080D11EC, 0x080D11F0, XV_TABLE },
	{ 0x080D1272, 0x080D1286, XV_RAW },
	{ 0x080D12B8, 0x080D12BC, XV_POOL },
	{ 0x080D0D76, 0x080D0D78, XV_RAW },
	{ 0x080D0D78, 0x080D0D7C, XV_POOL },
	{ 0x080D0D7C, 0x080D0D88, XV_TABLE },
	{ 0x080D0E18, 0x080D0E20, XV_POOL },
	{ 0x080D0E86, 0x080D0E88, XV_RAW },
	{ 0x080D0E88, 0x080D0E8C, XV_POOL },
	{ 0x080D0E8C, 0x080D0E98, XV_TABLE },
	{ 0x080D0F0C, 0x080D0F10, XV_POOL },
	{ 0x080D0F10, 0x080D0F1A, XV_RAW },
	{ 0x080D0FB4, 0x080D0FB8, XV_POOL },
	{ 0x080D0FF2, 0x080D0FF4, XV_RAW },
	{ 0x080D0FF4, 0x080D0FFC, XV_POOL },
	{ 0x080CD524, 0x080CD5F8, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080B557E, 0x080B5580, XV_ZERO },
	{ 0x080B5580, 0x080B5584, XV_POOL },
	{ 0x080B5584, 0x080B5594, XV_RAW },
};
static const XvPair sparkman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FD0, 0x08002F7E },   /* map:bytes, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE30, 0x0800E708 },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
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
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E2B38, 0x080E251C },   /* map:bytes, SAME */
};
static const XvImm sparkman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080B7828, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B784A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 kept at its +0x60, its CurAction later */
	{ 0x080B7860, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 kept at its +0x60, its CurAction later */
	{ 0x080B7888, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 kept at its +0x60, its CurAction later */
	{ 0x080B78FE, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 kept at its +0x60, its CurAction later */
	{ 0x080B79B6, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 kept at its +0x60, its CurAction later */
	{ 0x080B7A00, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 kept at its +0x60, its CurAction later */
	{ 0x080B7A0A, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 kept at its +0x60, its CurAction later */
	{ 0x080B7A48, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080B7A9A, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080B7B16, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B7BA2, THUMB_MOVS, 4, 0, 0x1, 0xE0 },   /* its effect: 0x1 in BN4, 0xe0 in BN6 (moved) */
	{ 0x080B7C00, THUMB_MOVS, 0, 0, 0xB9, 0xD0 },   /* its sound 0xb9: BN4's copied into BN6's empty slot 0xd0, on its player 16 */
	{ 0x080B7CB6, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B7D70, THUMB_MOVS, 0, 0, 0xBA, 0xE0 },   /* its sound 0xba: BN4's copied into BN6's empty slot 0xe0, on its player 15 */
	{ 0x080CD6E4, THUMB_MOVS, 0, 0, 0x2, 0xD4 },   /* its object's type 0x2: moved, the dispatch's 0xd4 */
	{ 0x080D0D8C, THUMB_MOVS, 2, 0, 0x2C, 0xEC },   /* its object's sprite: list 4 0x2c in BN4, list 4 0xec in BN6 (copied) */
	{ 0x080D0E04, THUMB_MOVS, 0, 0, 0x8C, 0x32 },   /* its sound 0x8c: BN4's copied into BN6's empty slot 0x32, on its player 18 */
	{ 0x080D0E3E, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D0E70, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080D0E76, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080D0F00, THUMB_MOVS, 0, 0, 0xB8, 0x63 },   /* its sound 0xb8: BN4's copied into BN6's empty slot 0x63, on its player 17 */
	{ 0x080D0F1E, THUMB_MOVS, 0, 0, 0x20, 0xD5 },   /* its object's type 0x20: moved, the dispatch's 0xd5 */
	{ 0x080D0F2E, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D0FC4, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D0FEA, THUMB_MOVS, 4, 0, 0x24, 0xE1 },   /* its effect: 0x24 in BN4, 0xe1 in BN6 (moved) */
	{ 0x080D1124, THUMB_MOVS, 2, 0, 0x13, 0x50 },   /* its object's sprite: his own battle sprite, list 2 0x13 in BN4, 0x50 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D119A, THUMB_MOVS, 0, 0, 0xB8, 0x63 },   /* its sound 0xb8: BN4's copied into BN6's empty slot 0x63, on its player 17 */
	{ 0x080D11C8, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D121C, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D1256, THUMB_MOVS, 0, 0, 0x22, 0xD6 },   /* its object's type 0x22: moved, the dispatch's 0xd6 */
	{ 0x080D1266, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D16E8, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D16F6, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D171E, THUMB_MOVS, 0, 0, 0x25, 0xD7 },   /* its object's type 0x25: moved, the dispatch's 0xd7 */
	{ 0x080D172E, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D1802, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D18D2, THUMB_MOVS, 0, 0, 0x8E, 0x33 },   /* its sound 0x8e: BN4's copied into BN6's empty slot 0x33, on its player 9 */
	{ 0x080D1924, THUMB_MOVS, 0, 0, 0x26, 0xD8 },   /* its object's type 0x26: moved, the dispatch's 0xd8 */
	{ 0x080D1934, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber sparkman_numbers[] = {
	{ 0x080D0FF4, 0x04050301, 0x04050301 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, as 0x04050601 and 0x0405FF01): BN6's own attacks pass the same (its pools at 0x080E4A44 and 0x08101400) */
	{ 0x080D0FF8, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
	{ 0x080D1738, 0x08000000, 0x08000000 },   /* the flags its hits left it, tested for one bit (SparkMan's object, 0x080D16E8-0x080D16EC: its collision data's +0x54, BN6's +0x70): a bit of 0x0A800000 below, a word of both games' collision masks' tables alike */
	{ 0x080D1940, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
};
static const XvPair sparkman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte sparkman_bytes[] = {
	{ 0x080CD530, 0x0C, 0x10 },   /* its table's kind 3: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CD531, 0x00, 0xED },   /* its table's kind 3: list 3 0x0 in BN4, list 4 0xed copied */
	{ 0x080D191C, 0x19, 0xE2 },   /* its effect by version 0: 0x19 in BN4, 0xe2 in BN6 (moved) */
	{ 0x080D191D, 0x17, 0xE3 },   /* its effect by version 1: 0x17 in BN4, 0xe3 in BN6 (moved) */
	{ 0x080D191E, 0x18, 0xE4 },   /* its effect by version 2: 0x18 in BN4, 0xe4 in BN6 (moved) */
	{ 0x080D191F, 0x18, 0xE4 },   /* its effect by version 3: 0x18 in BN4, 0xe4 in BN6 (moved) */
};
static const XvType sparkman_types[] = {
	{ 3, 0xD4, XV_TYPE_MOVED, 0x02 },   /* BN4's third-kind 0x2, moved, the dispatch's 0xd4 */
	{ 3, 0xD5, XV_TYPE_MOVED, 0x20 },   /* BN4's third-kind 0x20, moved, the dispatch's 0xd5 */
	{ 3, 0xD6, XV_TYPE_MOVED, 0x22 },   /* BN4's third-kind 0x22, moved, the dispatch's 0xd6 */
	{ 3, 0xD7, XV_TYPE_MOVED, 0x25 },   /* BN4's third-kind 0x25, moved, the dispatch's 0xd7 */
	{ 3, 0xD8, XV_TYPE_MOVED, 0x26 },   /* BN4's third-kind 0x26, moved, the dispatch's 0xd8 */
};
static const XvRef sparkman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080B77F5), OWN(0x080B7A29), OWN(0x080B7A6D), OWN(0x080B7B21), OWN(0x080B7BCD), OWN(0x080B7CC1),
};
static const XvSprite sparkman_sprites[] = {
	{ 2, 0x13, 2, 0x50, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 4, 0x2C, 4, 0xEC, XN_BN4_ART + 0x0, 0x800 },
	{ 3, 0x00, 4, 0xED, XN_BN4_ART + 0x800, 0x3000 },
	{ 5, 0x02, 5, 0xB0, XN_BN4_ART + 0x3800, 0x1300 },
	{ 3, 0x14, 4, 0xEE, XN_BN4_ART + 0x4B00, 0x2500 },
};
static const XvId sparkman_effects[] = { { 0x01, 0xE0 }, { 0x0F, 0x97 }, { 0x13, 0x92 }, { 0x24, 0xE1 }, { 0x19, 0xE2 }, { 0x17, 0xE3 }, { 0x18, 0xE4 } };
static const XvSong sparkman_songs[] = {
	{ 0x8C, 0x32, XN_BN4_ART + 0x7000, 0x1980 },   /* its sound 0x8c, BN4's song copied */
	{ 0x8E, 0x33, XN_BN4_ART + 0x8980, 0x80 },   /* its sound 0x8e, BN4's song copied */
	{ 0xB8, 0x63, XN_BN4_ART + 0x8A00, 0x840 },   /* its sound 0xb8, BN4's song copied */
	{ 0xB9, 0xD0, XN_BN4_ART + 0x9240, 0xB80 },   /* its sound 0xb9, BN4's song copied */
	{ 0xBA, 0xE0, XN_BN4_ART + 0x9DC0, 0x1E00 },   /* its sound 0xba, BN4's song copied */
};
static const XnInit sparkman_init = { NULL, 0, false, true, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */


static const XNavi bn4_sparkman = {
	.code = {
		.name = "SparkMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x0B,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 64,
		.first_id = XN_BN4_FIRST_ID + 0x40,
		.home = XN_BN4_HOMES + 0x8000,
		.blocks = sparkman_blocks, .nblocks = (int)(sizeof sparkman_blocks / sizeof *sparkman_blocks),
		.data = sparkman_data, .ndata = (int)(sizeof sparkman_data / sizeof *sparkman_data),
		.calls = sparkman_calls, .ncalls = (int)(sizeof sparkman_calls / sizeof *sparkman_calls),
		.words = sparkman_words, .nwords = (int)(sizeof sparkman_words / sizeof *sparkman_words),
		.imms = sparkman_imms, .nimms = (int)(sizeof sparkman_imms / sizeof *sparkman_imms),
		.numbers = sparkman_numbers, .nnumbers = (int)(sizeof sparkman_numbers / sizeof *sparkman_numbers),
		.bytes = sparkman_bytes, .nbytes = (int)(sizeof sparkman_bytes / sizeof *sparkman_bytes),
		.types = sparkman_types, .ntypes = (int)(sizeof sparkman_types / sizeof *sparkman_types),
		.states = sparkman_states, .nstates = (int)(sizeof sparkman_states / sizeof *sparkman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012188, .struct2 = 0x08012188,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xC0, 0xC1, 0xC2, 0xC3 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = sparkman_sprites, .nsprites = (int)(sizeof sparkman_sprites / sizeof *sparkman_sprites),
		.effects = sparkman_effects, .neffects = (int)(sizeof sparkman_effects / sizeof *sparkman_effects),
		.songs = sparkman_songs, .nsongs = (int)(sizeof sparkman_songs / sizeof *sparkman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x03000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &sparkman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's BurnerMan (its type 0x22 there, its enemy ids 184-187), as Navi AI 62 with ids 0x3b8-0x3bb ---- */

static const XvBlock burnerman_blocks[] = {
	{ 0x080BD9C0, 0x080BE168, XN_BN4_CODE + 0xFD30, 0x13E07A05u },
	{ 0x080D4158, 0x080D46DC, XN_BN4_CODE + 0x104E0, 0x1DD0F762u },
	{ 0x080DCC5C, 0x080DCDA8, XN_BN4_CODE + 0x10A70, 0x634EDF1Eu },
	{ 0x080D4050, 0x080D4158, XN_BN4_CODE + 0x10BC0, 0x355DD7FEu },
	{ 0x080D3EF0, 0x080D4050, XN_BN4_CODE + 0x10CD0, 0xBB78C930u },
	{ 0x08009EF6, 0x08009F40, XN_BN4_CODE + 0x10E32, 0xCD4907E6u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x10E82, 0x793106FEu },
	{ 0x080B552A, 0x080B5594, XN_BN4_CODE + 0x11292, 0x29597AFDu },
	{ 0x080B56A4, 0x080B56E4, XN_BN4_CODE + 0x11300, 0x67EEC233u },
};
static const XvData burnerman_data[] = {
	{ 0x080BD9C0, 0x080BD9D2, XV_ZERO },
	{ 0x080BD9D2, 0x080BD9D4, XV_RAW },
	{ 0x080BD9D4, 0x080BDA30, XV_ZERO },
	{ 0x080BDA8A, 0x080BDA8C, XV_RAW },
	{ 0x080BDA8C, 0x080BDA90, XV_POOL },
	{ 0x080BDA90, 0x080BDA98, XV_RAW },
	{ 0x080BDA98, 0x080BDAB6, XV_ZERO },
	{ 0x080BDAB6, 0x080BDAB8, XV_RAW },
	{ 0x080BDAB8, 0x080BDAE8, XV_ZERO },
	{ 0x080BDB30, 0x080BDB34, XV_POOL },
	{ 0x080BDB34, 0x080BDB40, XV_TABLE },
	{ 0x080BDB4E, 0x080BDB50, XV_RAW },
	{ 0x080BDB50, 0x080BDB54, XV_POOL },
	{ 0x080BDB54, 0x080BDB58, XV_TABLE },
	{ 0x080BDBBC, 0x080BDBC0, XV_POOL },
	{ 0x080BDCC8, 0x080BDCCC, XV_POOL },
	{ 0x080BDD20, 0x080BDD2C, XV_POOL },
	{ 0x080BDD52, 0x080BDD54, XV_RAW },
	{ 0x080BDD54, 0x080BDD5C, XV_POOL },
	{ 0x080BDDAC, 0x080BDDB4, XV_POOL },
	{ 0x080BDDD6, 0x080BDDD8, XV_RAW },
	{ 0x080BDDD8, 0x080BDDDC, XV_POOL },
	{ 0x080BDDDC, 0x080BDDEC, XV_TABLE },
	{ 0x080BDEA6, 0x080BDEA8, XV_RAW },
	{ 0x080BDEA8, 0x080BDEAC, XV_POOL },
	{ 0x080BDEAC, 0x080BDEB0, XV_RAW },
	{ 0x080BDED2, 0x080BDED4, XV_RAW },
	{ 0x080BDED4, 0x080BDED8, XV_POOL },
	{ 0x080BDED8, 0x080BDEE8, XV_TABLE },
	{ 0x080BDF5C, 0x080BDF60, XV_POOL },
	{ 0x080BDF60, 0x080BDF64, XV_RAW },
	{ 0x080BDFA2, 0x080BDFA4, XV_RAW },
	{ 0x080BDFA4, 0x080BDFA8, XV_POOL },
	{ 0x080BDFA8, 0x080BDFBC, XV_TABLE },
	{ 0x080BE040, 0x080BE048, XV_POOL },
	{ 0x080BE048, 0x080BE050, XV_RAW },
	{ 0x080BE0D4, 0x080BE0DC, XV_POOL },
	{ 0x080D416A, 0x080D416C, XV_RAW },
	{ 0x080D416C, 0x080D4170, XV_POOL },
	{ 0x080D4170, 0x080D417C, XV_TABLE },
	{ 0x080D424C, 0x080D4254, XV_POOL },
	{ 0x080D4254, 0x080D425C, XV_RAW },
	{ 0x080D425C, 0x080D4264, XV_POOL },
	{ 0x080D42B8, 0x080D42BC, XV_POOL },
	{ 0x080D42BC, 0x080D42D4, XV_TABLE },
	{ 0x080D4322, 0x080D4324, XV_RAW },
	{ 0x080D4324, 0x080D4328, XV_POOL },
	{ 0x080D4418, 0x080D4420, XV_POOL },
	{ 0x080D4420, 0x080D4422, XV_RAW },
	{ 0x080D4430, 0x080D4434, XV_POOL },
	{ 0x080D4434, 0x080D4440, XV_TABLE },
	{ 0x080D44A0, 0x080D44A4, XV_POOL },
	{ 0x080D44A4, 0x080D44A8, XV_RAW },
	{ 0x080D44A8, 0x080D44AC, XV_POOL },
	{ 0x080D44AC, 0x080D44B0, XV_RAW },
	{ 0x080D44F0, 0x080D44F4, XV_POOL },
	{ 0x080D44F4, 0x080D44F8, XV_RAW },
	{ 0x080D44F8, 0x080D44FC, XV_POOL },
	{ 0x080D44FC, 0x080D44FE, XV_RAW },
	{ 0x080D4570, 0x080D4574, XV_POOL },
	{ 0x080D4574, 0x080D4580, XV_TABLE },
	{ 0x080D4634, 0x080D4638, XV_POOL },
	{ 0x080D46CA, 0x080D46CC, XV_RAW },
	{ 0x080D46CC, 0x080D46D4, XV_POOL },
	{ 0x080D46D4, 0x080D46D8, XV_RAW },
	{ 0x080D46D8, 0x080D46DC, XV_POOL },
	{ 0x080DCC6A, 0x080DCC6C, XV_RAW },
	{ 0x080DCC6C, 0x080DCC70, XV_POOL },
	{ 0x080DCC70, 0x080DCC7C, XV_TABLE },
	{ 0x080DCD8E, 0x080DCDA4, XV_RAW },
	{ 0x080DCDA4, 0x080DCDA8, XV_POOL },
	{ 0x080D4062, 0x080D4064, XV_RAW },
	{ 0x080D4064, 0x080D4068, XV_POOL },
	{ 0x080D4068, 0x080D4074, XV_TABLE },
	{ 0x080D4110, 0x080D4114, XV_POOL },
	{ 0x080D4114, 0x080D4118, XV_TABLE },
	{ 0x080D4154, 0x080D4158, XV_POOL },
	{ 0x080D3F02, 0x080D3F04, XV_RAW },
	{ 0x080D3F04, 0x080D3F08, XV_POOL },
	{ 0x080D3F08, 0x080D3F14, XV_TABLE },
	{ 0x080D3FC8, 0x080D3FDC, XV_RAW },
	{ 0x080D402E, 0x080D4030, XV_RAW },
	{ 0x080D4030, 0x080D4034, XV_POOL },
	{ 0x080D404E, 0x080D4050, XV_RAW },
	{ 0x08009F3C, 0x08009F40, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080B557E, 0x080B5580, XV_ZERO },
	{ 0x080B5580, 0x080B5584, XV_POOL },
	{ 0x080B5584, 0x080B5594, XV_RAW },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
};
static const XvPair burnerman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, XV_FIGHT_STOP },   /* the battle's time-stop test, set through the fight's first frame too: his objects no state runs begin with his first own state, a frame into BN6's fight (STOP_GATED) */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800A1AE, 0x0800D086 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE30, 0x0800E708 },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F902, 0x08015E46 },   /* project:research, SAME */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08010D30, 0x08016380 },   /* BN4's generic Navi state 0, its own state 0's tail: BN6's generic Navi state 0 (spawned), AIMED (audited) */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x08013444, 0x0801A4D0 },   /* project:burnerman, DIFF (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080BDA98, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm burnerman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080BDB5E, THUMB_LDRH, 1, 3, 0x1E, 0x2E },   /* collision data +0x1e in BN4, +0x2e in BN6 */
	{ 0x080BDB64, THUMB_STRH, 0, 3, 0x1E, 0x2E },   /* collision data +0x1e in BN4, +0x2e in BN6 */
	{ 0x080BDB68, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080BDC16, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BDC3A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BDC60, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BDC8C, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BDCB2, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080BDDBE, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BDE20, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BDE38, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BDE58, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BDEBA, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BDF6E, THUMB_MOVS, 0, 0, 0x4D, 0x33 },   /* its sound 0x14c (movs and adds #0xff) at the pool's 0x33 */
	{ 0x080BDF70, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x14c (movs and adds #0xff) at the pool's 0x33 */
	{ 0x080BDF8A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BE012, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080BE01C, THUMB_STRH, 0, 3, 0x1E, 0x2E },   /* collision data +0x1e in BN4, +0x2e in BN6 */
	{ 0x080BE028, THUMB_MOVS, 0, 0, 0x4E, 0x63 },   /* its sound 0x14d (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080BE02A, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x14d (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080BE0FE, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BE124, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BE15E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080D3F24, THUMB_MOVS, 2, 0, 0x15, 0x4E },   /* its object's sprite: his own battle sprite, list 2 0x15 in BN4, 0x4e in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D3FB0, THUMB_MOVS, 0, 0, 0x37, 0xD9 },   /* its object's type 0x37: moved, the dispatch's 0xd9 */
	{ 0x080D3FBC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D401E, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D40BE, THUMB_CMP, 0, 0, 0xA, 0xC },   /* its Navi's CurAction 10 compared (through its +0x4c: NAVI_WORDS) */
	{ 0x080D40C4, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D4136, THUMB_MOVS, 0, 0, 0x38, 0xDA },   /* its object's type 0x38: moved, the dispatch's 0xda */
	{ 0x080D4146, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D4192, THUMB_MOVS, 2, 0, 0x15, 0x4E },   /* its object's sprite: his own battle sprite, list 2 0x15 in BN4, 0x4e in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D42A2, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080D42A8, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080D44BA, THUMB_MOVS, 0, 0, 0xA8, 0x32 },   /* its sound 0xa8: BN4's copied into BN6's empty slot 0x32, on its player 9 */
	{ 0x080D463C, THUMB_MOVS, 0, 0, 0x39, 0xDB },   /* its object's type 0x39: moved, the dispatch's 0xdb */
	{ 0x080D464C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DCCF4, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DCD3E, THUMB_MOVS, 0, 0, 0x7C, 0xDC },   /* its object's type 0x7c: moved, the dispatch's 0xdc */
	{ 0x080DCD5C, THUMB_LDRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DCD5E, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber burnerman_numbers[] = {
	{ 0x080D4030, 0x04050101, 0x04050101 },   /* a collision region's spawn word (BurnerMan's flame's: its ldr r4 at 0x080D4006, then its spawner of the third kind 0x7C), the form of 0x04050601 and 0x04050301 */
	{ 0x080D4154, 0x0C000000, 0x0C000000 },   /* the hits word's bits WoodMan's third kind 0x95 tests (0x080DFB78, its collision's +0x54, BN6's +0x70): the attackers' alliance words ORed in by both games' hit passes (0x08012BE8, BN6's 0x081D7840), as 0x0A800000 */
	{ 0x080D4418, 0x0B800000, 0x0B800000 },   /* a panel's flags it may not have (object_checkPanelParameters, BN6's 0x0800CC86 the same body): the support and alliance bits, BN6's own code naming the same mask (0x0800E6D4) */
	{ 0x080D4634, 0x0B800000, 0x0B800000 },   /* a panel's flags it may not have (object_checkPanelParameters, BN6's 0x0800CC86 the same body): the support and alliance bits, BN6's own code naming the same mask (0x0800E6D4) */
};
static const XvPair burnerman_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080125B0, 0x08019B78 },   /* the panels' patterns (24 pointers to lists of signed column and row offsets, 0x7F ending each), 0x08009EF6's and BN6's 0x0800CCD4's: every pattern the same, compared list by list */
};
static const XvByte burnerman_bytes[] = {
	{ 0x080BE034, 0x18, 0x98 },   /* BurnerMan's state's strb r0,[r3,#0x18] of 0 into his collision data's flashing after a hit (BN4_COLL_FLASH, a u16 from 0x78 counted down, its high byte always 0; BN6's +0x24): strh r0,[r3,#0x24] writes the same (its low byte) */
	{ 0x080BE035, 0x76, 0x84 },   /* BurnerMan's state's strb r0,[r3,#0x18] of 0 into his collision data's flashing after a hit (BN4_COLL_FLASH, a u16 from 0x78 counted down, its high byte always 0; BN6's +0x24): strh r0,[r3,#0x24] writes the same (its high byte) */
};
static const XvType burnerman_types[] = {
	{ 3, 0xD9, XV_TYPE_MOVED, 0x37 },   /* BN4's third-kind 0x37, moved, the dispatch's 0xd9 */
	{ 3, 0xDA, XV_TYPE_MOVED, 0x38 },   /* BN4's third-kind 0x38, moved, the dispatch's 0xda */
	{ 3, 0xDB, XV_TYPE_MOVED, 0x39 },   /* BN4's third-kind 0x39, moved, the dispatch's 0xdb */
	{ 3, 0xDC, XV_TYPE_MOVED, 0x7C },   /* BN4's third-kind 0x7c, moved, the dispatch's 0xdc */
};
static const XvRef burnerman_states[] = {
	OWN(0x080BDAE9), BN6(0x08017889), BN6(0x080170C5), OWN(0x080BDB07), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080BDB1F), OWN(0x080BDDB5), OWN(0x080BDDC9), OWN(0x080BDEC5), OWN(0x080BDF95),
};
static const XvSprite burnerman_sprites[] = {
	{ 2, 0x15, 2, 0x4E, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
};
static const XvId burnerman_effects[] = { { 0x0F, 0x97 }, { 0x13, 0x92 }, { 0x14, 0x93 } };
static const XvSong burnerman_songs[] = {
	{ 0xA8, 0x32, XN_BN4_ART + 0x0, 0x40 },   /* its sound 0xa8, BN4's song copied */
	{ 0x14C, 0x33, XN_BN4_ART + 0x40, 0x40 },   /* its sound 0x14c, BN4's song copied */
	{ 0x14D, 0x63, XN_BN4_ART + 0x80, 0x40 },   /* its sound 0x14d, BN4's song copied */
};
static const XnInit burnerman_init = { NULL, 0, false, true, false, true, false, OWN(0x080BDA31), 0x00 };   /* (at its spawn's end, its +0x11, its sprite, its update, its init's tail and its pushes) */
static const XnPreCall burnerman_pre[] = {
	{ OWN(0x080BDD5D), 96 },
	{ OWN(0x080BDD5D), 104 },
};


static const XNavi bn4_burnerman = {
	.code = {
		.name = "BurnerMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x22,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 62,
		.first_id = XN_BN4_FIRST_ID + 0x38,
		.home = XN_BN4_HOMES + 0x7000,
		.blocks = burnerman_blocks, .nblocks = (int)(sizeof burnerman_blocks / sizeof *burnerman_blocks),
		.data = burnerman_data, .ndata = (int)(sizeof burnerman_data / sizeof *burnerman_data),
		.calls = burnerman_calls, .ncalls = (int)(sizeof burnerman_calls / sizeof *burnerman_calls),
		.words = burnerman_words, .nwords = (int)(sizeof burnerman_words / sizeof *burnerman_words),
		.imms = burnerman_imms, .nimms = (int)(sizeof burnerman_imms / sizeof *burnerman_imms),
		.numbers = burnerman_numbers, .nnumbers = (int)(sizeof burnerman_numbers / sizeof *burnerman_numbers),
		.bytes = burnerman_bytes, .nbytes = (int)(sizeof burnerman_bytes / sizeof *burnerman_bytes),
		.types = burnerman_types, .ntypes = (int)(sizeof burnerman_types / sizeof *burnerman_types),
		.states = burnerman_states, .nstates = (int)(sizeof burnerman_states / sizeof *burnerman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012128, .struct2 = 0x08012128,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xB8, 0xB9, 0xBA, 0xBB },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = burnerman_sprites, .nsprites = (int)(sizeof burnerman_sprites / sizeof *burnerman_sprites),
		.effects = burnerman_effects, .neffects = (int)(sizeof burnerman_effects / sizeof *burnerman_effects),
		.songs = burnerman_songs, .nsongs = (int)(sizeof burnerman_songs / sizeof *burnerman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x02000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &burnerman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.pre = burnerman_pre, .npre = 2,   /* (its update's calls between its pre-step and its runner, its hook A's shim) */
};
/* ---- BN4's ColdMan (its type 0x4a there, its enemy ids 188-191), as Navi AI 63 with ids 0x3bc-0x3bf ---- */

static const XvBlock coldman_blocks[] = {
	{ 0x080C9AEC, 0x080CA4C4, XN_BN4_CODE + 0x11340, 0x7F4BA538u },
	{ 0x080E085C, 0x080E0B46, XN_BN4_CODE + 0x11D20, 0x91832F0Bu },
	{ 0x080E9EAC, 0x080EA05C, XN_BN4_CODE + 0x12010, 0x4CED5B2Fu },
	{ 0x080D89C0, 0x080D8BC8, XN_BN4_CODE + 0x121C0, 0x1BBFE2E8u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x123D2, 0x793106FEu },
	{ 0x080BB8A0, 0x080BB8FC, XN_BN4_CODE + 0x127E0, 0x27DDBA43u },
};
static const XvData coldman_data[] = {
	{ 0x080C9AEC, 0x080C9AFE, XV_ZERO },
	{ 0x080C9AFE, 0x080C9B00, XV_RAW },
	{ 0x080C9B00, 0x080C9B60, XV_ZERO },
	{ 0x080C9B78, 0x080C9B8A, XV_ZERO },
	{ 0x080C9B8A, 0x080C9B8C, XV_RAW },
	{ 0x080C9B8C, 0x080C9BC4, XV_ZERO },
	{ 0x080C9C2A, 0x080C9C2C, XV_RAW },
	{ 0x080C9C2C, 0x080C9C30, XV_POOL },
	{ 0x080C9C30, 0x080C9C34, XV_TABLE },
	{ 0x080C9C42, 0x080C9C44, XV_RAW },
	{ 0x080C9C44, 0x080C9C48, XV_POOL },
	{ 0x080C9C48, 0x080C9C54, XV_TABLE },
	{ 0x080C9DA2, 0x080C9DA4, XV_RAW },
	{ 0x080C9DA4, 0x080C9DAC, XV_POOL },
	{ 0x080C9E00, 0x080C9E08, XV_POOL },
	{ 0x080C9E3A, 0x080C9E3C, XV_RAW },
	{ 0x080C9E3C, 0x080C9E40, XV_POOL },
	{ 0x080C9E40, 0x080C9E50, XV_POOL },
	{ 0x080C9E50, 0x080C9E68, XV_RAW },
	{ 0x080C9E68, 0x080C9E70, XV_POOL },
	{ 0x080C9EDA, 0x080C9EDC, XV_RAW },
	{ 0x080C9EDC, 0x080C9EEC, XV_POOL },
	{ 0x080C9F12, 0x080C9F14, XV_RAW },
	{ 0x080C9F14, 0x080C9F18, XV_POOL },
	{ 0x080C9F18, 0x080C9F28, XV_TABLE },
	{ 0x080C9FC0, 0x080C9FC4, XV_POOL },
	{ 0x080C9FC4, 0x080C9FC8, XV_RAW },
	{ 0x080C9FF2, 0x080C9FF4, XV_RAW },
	{ 0x080C9FF4, 0x080C9FF8, XV_POOL },
	{ 0x080C9FF8, 0x080CA018, XV_TABLE },
	{ 0x080CA098, 0x080CA0A0, XV_POOL },
	{ 0x080CA14A, 0x080CA14C, XV_RAW },
	{ 0x080CA14C, 0x080CA154, XV_POOL },
	{ 0x080CA154, 0x080CA158, XV_RAW },
	{ 0x080CA22C, 0x080CA230, XV_POOL },
	{ 0x080CA230, 0x080CA23C, XV_TABLE },
	{ 0x080CA2D4, 0x080CA2D8, XV_POOL },
	{ 0x080CA2D8, 0x080CA2DC, XV_RAW },
	{ 0x080CA2DC, 0x080CA2E0, XV_POOL },
	{ 0x080CA310, 0x080CA314, XV_POOL },
	{ 0x080CA314, 0x080CA31C, XV_TABLE },
	{ 0x080CA34A, 0x080CA34C, XV_RAW },
	{ 0x080CA34C, 0x080CA350, XV_POOL },
	{ 0x080CA350, 0x080CA354, XV_RAW },
	{ 0x080CA372, 0x080CA374, XV_RAW },
	{ 0x080CA374, 0x080CA378, XV_POOL },
	{ 0x080CA378, 0x080CA394, XV_TABLE },
	{ 0x080CA442, 0x080CA444, XV_RAW },
	{ 0x080CA444, 0x080CA448, XV_POOL },
	{ 0x080E086E, 0x080E0870, XV_RAW },
	{ 0x080E0870, 0x080E0874, XV_POOL },
	{ 0x080E0874, 0x080E0880, XV_TABLE },
	{ 0x080E091A, 0x080E091C, XV_RAW },
	{ 0x080E091C, 0x080E0920, XV_POOL },
	{ 0x080E0920, 0x080E0930, XV_RAW },
	{ 0x080E0930, 0x080E0938, XV_POOL },
	{ 0x080E0938, 0x080E093C, XV_RAW },
	{ 0x080E099C, 0x080E09A0, XV_POOL },
	{ 0x080E09A0, 0x080E09AC, XV_TABLE },
	{ 0x080E09D4, 0x080E09D8, XV_POOL },
	{ 0x080E09D8, 0x080E09E0, XV_TABLE },
	{ 0x080E0A56, 0x080E0A58, XV_RAW },
	{ 0x080E0A58, 0x080E0A5C, XV_POOL },
	{ 0x080E0A5C, 0x080E0A64, XV_TABLE },
	{ 0x080E0A9E, 0x080E0AA0, XV_RAW },
	{ 0x080E0AA0, 0x080E0AA4, XV_POOL },
	{ 0x080E0AA4, 0x080E0AAC, XV_RAW },
	{ 0x080E0AAC, 0x080E0AB0, XV_POOL },
	{ 0x080E0AB0, 0x080E0AC0, XV_RAW },
	{ 0x080E0AC0, 0x080E0AC4, XV_POOL },
	{ 0x080E0AC4, 0x080E0AC8, XV_RAW },
	{ 0x080E0B06, 0x080E0B08, XV_RAW },
	{ 0x080E0B08, 0x080E0B0C, XV_POOL },
	{ 0x080E0B0C, 0x080E0B10, XV_RAW },
	{ 0x080E0B10, 0x080E0B18, XV_POOL },
	{ 0x080E0B3E, 0x080E0B40, XV_RAW },
	{ 0x080E0B40, 0x080E0B44, XV_POOL },
	{ 0x080E0B44, 0x080E0B46, XV_RAW },
	{ 0x080E9EBA, 0x080E9EBC, XV_RAW },
	{ 0x080E9EBC, 0x080E9EC0, XV_POOL },
	{ 0x080E9EC0, 0x080E9ECC, XV_TABLE },
	{ 0x080E9EE8, 0x080E9EEC, XV_POOL },
	{ 0x080E9EEC, 0x080E9EFC, XV_TABLE },
	{ 0x080EA058, 0x080EA05C, XV_POOL },
	{ 0x080D89C0, 0x080D89D8, XV_RAW },
	{ 0x080D89E6, 0x080D89E8, XV_RAW },
	{ 0x080D89E8, 0x080D89EC, XV_POOL },
	{ 0x080D89EC, 0x080D89F8, XV_TABLE },
	{ 0x080D8A84, 0x080D8A8C, XV_POOL },
	{ 0x080D8AB6, 0x080D8AB8, XV_RAW },
	{ 0x080D8AB8, 0x080D8ABC, XV_POOL },
	{ 0x080D8ABC, 0x080D8AD8, XV_TABLE },
	{ 0x080D8B1A, 0x080D8B1C, XV_RAW },
	{ 0x080D8B1C, 0x080D8B24, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080BB8E8, 0x080BB8EC, XV_POOL },
	{ 0x080BB8EC, 0x080BB8FC, XV_RAW },
};
static const XvPair coldman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E44, 0x08002DD8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08005AFC, 0x08006270 },   /* map:bytes, SAME */
	{ 0x08005B7C, 0x080062F8 },   /* map:calls+bytes, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A74, 0x0800A2D8 },   /* map:bytes, SAME */
	{ 0x08007A80, 0x0800A2E4 },   /* map:bytes, SAME */
	{ 0x08007EFA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800B230, 0x0800F614 },   /* project:metalman, DIFF (audited) */
	{ 0x0800B272, 0x0800F656 },   /* project:metalman, DIFF (audited) */
	{ 0x0800B28E, 0x0800F672 },   /* project:metalman, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
	{ 0x08010F08, 0x080175B8 },   /* BN4's generic Navi state 4, its own state 4's tail: BN6's generic Navi state 4 (paralysed), AIMED (audited) */
	{ 0x08010FAE, 0x080178B6 },   /* BN4's generic Navi state 5, its own state 5's tail: BN6's generic Navi state 5 (dragged), AIMED (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080139D8, 0x0801AD9E },   /* project:project:coldman, DIFF (audited) */
	{ 0x08013F3E, XN_BN4_ACTOR_RUN },   /* BN4_ACTOR_RUN: BN6's actors' runner through the shared shim that ends an actor an alliance hit strikes as BN4's does, its HP kept (BN6's zeroes it, which the ice cube's break reads: coldman_v1 at t183) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x08014620, 0x0801BDDE },   /* map:bytes, SAME */
	{ 0x08016440, XN_BN4_BANNER_UP },   /* BN4's test of side 0's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x08016454, XN_BN4_BANNER_SHOW0 },   /* BN4's chip-name banner of side 0 (r0 the id): the banner shim, BN6's dispatch 0x0801E792 with r0 0x4C and r3 the id */
	{ 0x080164A4, XN_BN4_BANNER_UP },   /* BN4's test of side 1's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x080164B4, XN_BN4_BANNER_SHOW1 },   /* BN4's chip-name banner of side 1 (r0 the id, r3 0): the banner shim, BN6's dispatch 0x0801E792 with r0 0x50 and r3 the id */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080C9B78, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E621C, 0x080E5AE4 },   /* map:bytes, SAME */
};
static const XvImm coldman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080C9C10, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080C9C6E, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 written */
	{ 0x080C9C88, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
	{ 0x080C9CCE, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080C9D0E, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080C9D4A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C9D92, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C9E7E, THUMB_ADDS, 0, 0, 0x68, 0xA0 },   /* the battle state's obstacles by side: BN4 +0x68, BN6 +0xA0 */
	{ 0x080C9EF6, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C9F54, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C9FD6, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080CA04A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080CA094, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080CA136, THUMB_MOVS, 0, 0, 0xA2, 0x33 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0x33, on its player 30 */
	{ 0x080CA16C, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080CA1F2, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080CA20A, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080CA2A2, THUMB_MOVS, 0, 0, 0xB1, 0xE0 },   /* its sound 0xb1: BN4's copied into BN6's empty slot 0xe0, on its player 22 */
	{ 0x080CA2F4, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080CA356, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080CA3C0, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080CA428, THUMB_MOVS, 7, 0, 0x21, 0x61 },   /* its hit bits 0x21, which push an obstacle in BN4: BN6's push bit 0x40 too (ColdMan's kick (his state 12, 0x080CA40A): a collision region before him with r7 0x21, no damage, which pushes his ice cube there in BN4 (coldman_v1 at t171)) */
	{ 0x080CA4BA, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080D8A06, THUMB_MOVS, 2, 0, 0x2, 0x70 },   /* its object's sprite: list 4 0x2 in BN4, list 4 0x70 in BN6 (copied) */
	{ 0x080D8A36, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D8B10, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D8B4C, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D8B82, THUMB_MOVS, 4, 0, 0x2, 0xE5 },   /* its effect: 0x2 in BN4, 0xe5 in BN6 (moved) */
	{ 0x080D8BA2, THUMB_MOVS, 0, 0, 0x59, 0xDD },   /* its object's type 0x59: moved, the dispatch's 0xdd */
	{ 0x080E0896, THUMB_MOVS, 2, 0, 0xE, 0x4F },   /* its object's sprite: his own battle sprite, list 2 0xe in BN4, 0x4f in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080E0962, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080E0B1C, THUMB_MOVS, 0, 0, 0x9D, 0x1 },   /* its object's type 0x9d: moved, the dispatch's 0x1 */
	{ 0x080E0B2C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E9F7C, THUMB_ADDS, 0, 0, 0x68, 0xA0 },   /* the battle state's obstacles by side: BN4 +0x68, BN6 +0xA0 */
	{ 0x080E9FEC, THUMB_MOVS, 0, 0, 0xAA, 0xD0 },   /* its sound 0xaa: BN4's copied into BN6's empty slot 0xd0, on its player 29 */
	{ 0x080E9FF2, THUMB_MOVS, 0, 0, 0x3C, 0x3D },   /* its wait before a fade down that meets its end, a frame longer as BN4's fade runs (ColdMan's IceCube (the fourth kind's 0x71, moved): its wait of 0x3C frames after its three cubes set out (0x080E9FF2-0x080EA000), then its fade 0x38 (0x080EA014) down from the 0x40 its fade 0x3C left (0x080E9F04) by 4 to 0, which meets its end (tested at 0x080EA020), then the stop's end and its own (0x080EA02E)) */
	{ 0x080EA040, THUMB_MOVS, 0, 0, 0x71, 0xE4 },   /* its object's type 0x71: moved, the dispatch's 0xe4 */
};
static const XvNumber coldman_numbers[] = {
	{ 0x080C9DA8, 0x07800000, 0x07800000 },   /* a panel's flags ColdMan's steps may not find (r3 of object_checkPanelParameters, 0x08009EAC, BN6's 0x0800CC86 the same body, at 0x080C9D7C; and of 0x08009FC4, BN6's 0x0800CE64, at 0x080C9DCA): 0x03800000's bits and the enemy's alliance 0x04000000 (CirKill's 0x04080080); BN6's own code names the same mask (0x080BF7C4, r3 of a panel search) */
	{ 0x080C9E04, 0x07800000, 0x07800000 },   /* a panel's flags ColdMan's steps may not find (r3 of object_checkPanelParameters, 0x08009EAC, BN6's 0x0800CC86 the same body, at 0x080C9D7C; and of 0x08009FC4, BN6's 0x0800CE64, at 0x080C9DCA): 0x03800000's bits and the enemy's alliance 0x04000000 (CirKill's 0x04080080); BN6's own code names the same mask (0x080BF7C4, r3 of a panel search) */
	{ 0x080C9EE4, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080CA2DC, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080CA444, 0x0405FF01, 0x0405FF01 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4: its hit's kinds), which BN6's own attacks pass the same (eight of its pools) */
	{ 0x080D8AB8, 0x080D8ABC, 0x08F27FC0 },   /* its actor's state table: in BN6's layout, at its home's XN_HOME_ACTOR */
	{ 0x080E0B08, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080E0B40, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
	{ 0x080EA058, 0x0000017E, 0x000002E0 },   /* its attack's name, BN4's chip 382, at BN6's id 736 (xreg4_names: a name alone) */
};
static const XvPair coldman_words[] = {
	{ 0x0801013B, 0x080165B9 },   /* project:research, DIFF */
	{ 0x08010277, 0x080166AF },   /* project:research, DIFF */
	{ 0x080104AD, 0x08016B03 },   /* project:research, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x0801143D, 0x08017E27 },   /* project:project:coldman, SAME */
};
static const XvByte coldman_bytes[] = {
	{ 0x080D89C4, 0x95, 0x32 },   /* its table's kind 0: its sound 0x95, BN4's copied into BN6's slot 0x32 */
	{ 0x080D89CA, 0x95, 0x32 },   /* its table's kind 1: its sound 0x95, BN4's copied into BN6's slot 0x32 */
	{ 0x080D89D0, 0x95, 0x32 },   /* its table's kind 2: its sound 0x95, BN4's copied into BN6's slot 0x32 */
	{ 0x080D89D6, 0xA3, 0x63 },   /* its table's kind 3: its sound 0xa3, BN4's copied into BN6's slot 0x63 */
};
static const XvType coldman_types[] = {
	{ 3, 0xDD, XV_TYPE_MOVED, 0x59 },   /* BN4's third-kind 0x59, moved, the dispatch's 0xdd */
	{ 3, 0x01, XV_TYPE_MOVED, 0x9D },   /* BN4's third-kind 0x9d, moved, the dispatch's 0x1 */
	{ 4, 0xE4, XV_TYPE_MOVED, 0x71 },   /* BN4's fourth-kind 0x71, moved, the dispatch's 0xe4 */
};
static const XvRef coldman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), OWN(0x080C9BC5), OWN(0x080C9BD7), OWN(0x080C9BE9), BN6(0x08017689), BN6(0x08017769), OWN(0x080C9C19), OWN(0x080C9EED), OWN(0x080C9F01), OWN(0x080C9FE1), OWN(0x080CA21B), OWN(0x080CA2FF), OWN(0x080CA361),
};
static const XvSprite coldman_sprites[] = {
	{ 2, 0x0E, 2, 0x4F, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 4, 0x02, 4, 0x70, XN_BN4_ART + 0x0, 0x1800 },
	{ 5, 0x02, 5, 0xB0, XN_BN4_ART + 0x1800, 0x1300 },
};
static const XvId coldman_effects[] = { { 0x02, 0xE5 }, { 0x13, 0x92 }, { 0x15, 0x90 } };
static const XvSong coldman_songs[] = {
	{ 0x95, 0x32, XN_BN4_ART + 0x2B00, 0x40 },   /* its sound 0x95, BN4's song copied */
	{ 0xA2, 0x33, XN_BN4_ART + 0x2B40, 0x22C0 },   /* its sound 0xa2, BN4's song copied */
	{ 0xA3, 0x63, XN_BN4_ART + 0x4E00, 0x40 },   /* its sound 0xa3, BN4's song copied */
	{ 0xAA, 0xD0, XN_BN4_ART + 0x4E40, 0x11C0 },   /* its sound 0xaa, BN4's song copied */
	{ 0xB1, 0xE0, XN_BN4_ART + 0x6000, 0xD00, 10 },   /* its sound 0xb1, BN4's song copied, on BN6's player 10 */
	{ 0xC8, 0x104, XN_BN4_ART + 0x6D00, 0xB40 },   /* its sound 0xc8, BN4's song copied */
	{ 0x150, 0x117, XN_BN4_ART + 0x7840, 0x40 },   /* its sound 0x150, BN4's song copied */
};
static const XvSoundCall coldman_sound_calls[] = {
	{ 0x080CA438, 0x117 },   /* its sound 0x150 (movs and adds #0xff) at the pool's 0x117, past a byte */
	{ 0x080E098A, 0x104 },   /* its sound 0xc8 at the pool's 0x104, past a byte */
};
static const XnInit coldman_init = { NULL, 0, false, true, false, true, false, OWN(0x080C9B61), 0x00 };   /* (at its spawn's end, its +0x11, its sprite, its update, its init's tail and its pushes) */
static const XvRef coldman_actor_states[] = {
	OWN(0x080D8AD9), BN6(0x080165B9), OWN(0x080D8B29), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08017E27), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080D8B25),
};


static const XNavi bn4_coldman = {
	.code = {
		.name = "ColdMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x4A,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 63,
		.first_id = XN_BN4_FIRST_ID + 0x3C,
		.home = XN_BN4_HOMES + 0x7800,
		.blocks = coldman_blocks, .nblocks = (int)(sizeof coldman_blocks / sizeof *coldman_blocks),
		.data = coldman_data, .ndata = (int)(sizeof coldman_data / sizeof *coldman_data),
		.calls = coldman_calls, .ncalls = (int)(sizeof coldman_calls / sizeof *coldman_calls),
		.words = coldman_words, .nwords = (int)(sizeof coldman_words / sizeof *coldman_words),
		.imms = coldman_imms, .nimms = (int)(sizeof coldman_imms / sizeof *coldman_imms),
		.numbers = coldman_numbers, .nnumbers = (int)(sizeof coldman_numbers / sizeof *coldman_numbers),
		.bytes = coldman_bytes, .nbytes = (int)(sizeof coldman_bytes / sizeof *coldman_bytes),
		.types = coldman_types, .ntypes = (int)(sizeof coldman_types / sizeof *coldman_types),
		.states = coldman_states, .nstates = (int)(sizeof coldman_states / sizeof *coldman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012158, .struct2 = 0x08012158,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xBC, 0xBD, 0xBE, 0xBF },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = coldman_sprites, .nsprites = (int)(sizeof coldman_sprites / sizeof *coldman_sprites),
		.effects = coldman_effects, .neffects = (int)(sizeof coldman_effects / sizeof *coldman_effects),
		.songs = coldman_songs, .nsongs = (int)(sizeof coldman_songs / sizeof *coldman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = coldman_sound_calls, .nsound_calls = (int)(sizeof coldman_sound_calls / sizeof *coldman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x02000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &coldman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.actor_states = coldman_actor_states, .nactor_states = (int)(sizeof coldman_actor_states / sizeof *coldman_actor_states),   /* (its actor's state table in BN6's layout, at its home's XN_HOME_ACTOR: xnavirecipe_bn4_objects.actors) */
};
/* ---- BN4's MetalMan (its type 0x3f there, its enemy ids 160-163), as Navi AI 56 with ids 0x3a0-0x3a3 ---- */

static const XvBlock metalman_blocks[] = {
	{ 0x080C7868, 0x080C7D44, XN_BN4_CODE + 0x12840, 0xA613513Bu },
	{ 0x080DBD94, 0x080DC048, XN_BN4_CODE + 0x12D20, 0x551D2464u },
	{ 0x080DF36C, 0x080DF4E4, XN_BN4_CODE + 0x12FE0, 0x3A5259D9u },
	{ 0x080D8580, 0x080D87B0, XN_BN4_CODE + 0x13160, 0x5B2A6843u },
	{ 0x080DF128, 0x080DF36C, XN_BN4_CODE + 0x13390, 0x3435954Eu },
	{ 0x080E589C, 0x080E5B50, XN_BN4_CODE + 0x135E0, 0xE26AEFB0u },
	{ 0x080E5E28, 0x080E5EF4, XN_BN4_CODE + 0x138A0, 0x47253CADu },
	{ 0x080E9200, 0x080E93FC, XN_BN4_CODE + 0x13970, 0x6DEA0D64u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x13B72, 0x793106FEu },
	{ 0x0800BDAA, 0x0800BDBC, XN_BN4_CODE + 0x13F82, 0xFBBA31FBu },
	{ 0x0800C9AC, 0x0800C9BA, XN_BN4_CODE + 0x13FA0, 0xA9D6138Du },
	{ 0x0800CA28, 0x0800CA4A, XN_BN4_CODE + 0x13FB0, 0xDCE85B3Du },
	{ 0x080D97F8, 0x080D9808, XN_BN4_CODE + 0x13FE0, 0x1F57393Cu },
	{ 0x080F3A04, 0x080F3A28, XN_BN4_CODE + 0x13FF0, 0x76FC503Cu },
	{ 0x080F3A28, 0x080F3A52, XN_BN4_CODE + 0x14020, 0xA6655DC4u },
	{ 0x080F3A52, 0x080F3A90, XN_BN4_CODE + 0x14052, 0x7BA24B59u },
	{ 0x080F3A90, 0x080F3AB4, XN_BN4_CODE + 0x14090, 0xB301F70Bu },
	{ 0x080F3AB4, 0x080F3ADC, XN_BN4_CODE + 0x140C0, 0x228F7E9Cu },
	{ 0x080F3ADC, 0x080F3B06, XN_BN4_CODE + 0x140F0, 0x3C4A428Fu },
	{ 0x080F3B06, 0x080F3B44, XN_BN4_CODE + 0x14122, 0x89BE7F20u },
	{ 0x080F3B44, 0x080F3B68, XN_BN4_CODE + 0x14160, 0x4816F1FAu },
	{ 0x080F3B68, 0x080F3BAA, XN_BN4_CODE + 0x14190, 0xB1E304CFu },
	{ 0x080F3BAA, 0x080F3BD8, XN_BN4_CODE + 0x141E2, 0xC3199F09u },
	{ 0x080F3BD8, 0x080F3C02, XN_BN4_CODE + 0x14210, 0x26E94823u },
	{ 0x080F3C02, 0x080F3C40, XN_BN4_CODE + 0x14242, 0x3F3F583Fu },
	{ 0x080F3C40, 0x080F3C64, XN_BN4_CODE + 0x14280, 0x4C1F02A9u },
	{ 0x080F3C64, 0x080F3CB0, XN_BN4_CODE + 0x142B0, 0x16CF8590u },
	{ 0x080F3CB0, 0x080F3CE0, XN_BN4_CODE + 0x14300, 0x7A801547u },
	{ 0x080F3CE0, 0x080F3D10, XN_BN4_CODE + 0x14330, 0x939094F6u },
	{ 0x080F3D10, 0x080F3D3A, XN_BN4_CODE + 0x14360, 0x77742BE8u },
	{ 0x080F3D3A, 0x080F3D6E, XN_BN4_CODE + 0x14392, 0xFBCFF0AEu },
	{ 0x080F3D6E, 0x080F3DBC, XN_BN4_CODE + 0x143D2, 0xB7C22CA6u },
	{ 0x080F3DBC, 0x080F3DF0, XN_BN4_CODE + 0x14420, 0x8CA2F47Fu },
	{ 0x080F3DF0, 0x080F3E54, XN_BN4_CODE + 0x14460, 0x0AE74532u },
	{ 0x080F3E54, 0x080F3E78, XN_BN4_CODE + 0x144D0, 0xD9DEB28Fu },
	{ 0x080F3E78, 0x080F3EB6, XN_BN4_CODE + 0x14500, 0x4FDC5884u },
	{ 0x080F3EB6, 0x080F3ED8, XN_BN4_CODE + 0x14542, 0x3498AB38u },
	{ 0x080F3ED8, 0x080F3EE4, XN_BN4_CODE + 0x14570, 0x776B7363u },
	{ 0x080F3EE4, 0x080F3F04, XN_BN4_CODE + 0x14580, 0x8842B125u },
};
static const XvData metalman_data[] = {
	{ 0x080C7868, 0x080C787A, XV_ZERO },
	{ 0x080C787A, 0x080C787C, XV_RAW },
	{ 0x080C787C, 0x080C78E2, XV_ZERO },
	{ 0x080C7902, 0x080C7904, XV_RAW },
	{ 0x080C7904, 0x080C791E, XV_ZERO },
	{ 0x080C791E, 0x080C7920, XV_RAW },
	{ 0x080C7920, 0x080C7954, XV_ZERO },
	{ 0x080C7954, 0x080C795C, XV_RAW },
	{ 0x080C79D6, 0x080C79D8, XV_RAW },
	{ 0x080C79D8, 0x080C79DC, XV_POOL },
	{ 0x080C79DC, 0x080C79E0, XV_TABLE },
	{ 0x080C7AE8, 0x080C7AEC, XV_POOL },
	{ 0x080C7AEC, 0x080C7AF0, XV_RAW },
	{ 0x080C7BCA, 0x080C7BCC, XV_RAW },
	{ 0x080C7BCC, 0x080C7BD0, XV_POOL },
	{ 0x080C7CC8, 0x080C7CCC, XV_POOL },
	{ 0x080C7CCC, 0x080C7CD4, XV_RAW },
	{ 0x080C7CF8, 0x080C7D08, XV_POOL },
	{ 0x080C7D08, 0x080C7D18, XV_RAW },
	{ 0x080C7D18, 0x080C7D1C, XV_POOL },
	{ 0x080C7D1C, 0x080C7D20, XV_RAW },
	{ 0x080C7D20, 0x080C7D24, XV_POOL },
	{ 0x080C7D24, 0x080C7D34, XV_RAW },
	{ 0x080C7D34, 0x080C7D44, XV_POOL },
	{ 0x080DBDA2, 0x080DBDA4, XV_RAW },
	{ 0x080DBDA4, 0x080DBDA8, XV_POOL },
	{ 0x080DBDA8, 0x080DBDB4, XV_TABLE },
	{ 0x080DBED8, 0x080DBEDC, XV_POOL },
	{ 0x080DBEDC, 0x080DBEF8, XV_TABLE },
	{ 0x080DBFF0, 0x080DBFF4, XV_POOL },
	{ 0x080DC042, 0x080DC044, XV_RAW },
	{ 0x080DC044, 0x080DC048, XV_POOL },
	{ 0x080DF37A, 0x080DF37C, XV_RAW },
	{ 0x080DF37C, 0x080DF380, XV_POOL },
	{ 0x080DF380, 0x080DF38C, XV_TABLE },
	{ 0x080DF40E, 0x080DF410, XV_RAW },
	{ 0x080DF410, 0x080DF414, XV_POOL },
	{ 0x080DF414, 0x080DF418, XV_TABLE },
	{ 0x080DF426, 0x080DF428, XV_RAW },
	{ 0x080DF428, 0x080DF42C, XV_POOL },
	{ 0x080DF42C, 0x080DF434, XV_TABLE },
	{ 0x080DF4A0, 0x080DF4A4, XV_POOL },
	{ 0x080DF4A4, 0x080DF4B4, XV_RAW },
	{ 0x080DF4B4, 0x080DF4BC, XV_POOL },
	{ 0x080D8580, 0x080D85AA, XV_RAW },
	{ 0x080D85B8, 0x080D85BC, XV_POOL },
	{ 0x080D85BC, 0x080D85C8, XV_TABLE },
	{ 0x080D866E, 0x080D8670, XV_RAW },
	{ 0x080D8670, 0x080D867C, XV_POOL },
	{ 0x080D869A, 0x080D86AC, XV_RAW },
	{ 0x080D86AC, 0x080D86B0, XV_POOL },
	{ 0x080D86B0, 0x080D86BC, XV_TABLE },
	{ 0x080D8764, 0x080D8768, XV_POOL },
	{ 0x080D879A, 0x080D87B0, XV_RAW },
	{ 0x080DF13A, 0x080DF13C, XV_RAW },
	{ 0x080DF13C, 0x080DF140, XV_POOL },
	{ 0x080DF140, 0x080DF14C, XV_TABLE },
	{ 0x080DF214, 0x080DF218, XV_POOL },
	{ 0x080DF218, 0x080DF220, XV_TABLE },
	{ 0x080DF28A, 0x080DF28C, XV_RAW },
	{ 0x080DF2EE, 0x080DF2F0, XV_RAW },
	{ 0x080DF2F0, 0x080DF2F4, XV_POOL },
	{ 0x080DF2F4, 0x080DF304, XV_RAW },
	{ 0x080DF312, 0x080DF314, XV_RAW },
	{ 0x080DF314, 0x080DF318, XV_POOL },
	{ 0x080DF318, 0x080DF324, XV_POOL },
	{ 0x080DF324, 0x080DF332, XV_RAW },
	{ 0x080DF364, 0x080DF36C, XV_POOL },
	{ 0x080E589C, 0x080E58B4, XV_RAW },
	{ 0x080E58CC, 0x080E58D0, XV_POOL },
	{ 0x080E58D0, 0x080E58DC, XV_TABLE },
	{ 0x080E593C, 0x080E5944, XV_RAW },
	{ 0x080E5944, 0x080E5948, XV_POOL },
	{ 0x080E5948, 0x080E5960, XV_TABLE },
	{ 0x080E5A1C, 0x080E5A24, XV_POOL },
	{ 0x080E5A98, 0x080E5A9C, XV_POOL },
	{ 0x080E5A9C, 0x080E5AA0, XV_RAW },
	{ 0x080E5B44, 0x080E5B4C, XV_RAW },
	{ 0x080E5B4C, 0x080E5B50, XV_POOL },
	{ 0x080E5E28, 0x080E5E38, XV_RAW },
	{ 0x080E5E46, 0x080E5E48, XV_RAW },
	{ 0x080E5E48, 0x080E5E4C, XV_POOL },
	{ 0x080E5E4C, 0x080E5E58, XV_TABLE },
	{ 0x080E5E94, 0x080E5E98, XV_POOL },
	{ 0x080E920E, 0x080E9210, XV_RAW },
	{ 0x080E9210, 0x080E9214, XV_POOL },
	{ 0x080E9214, 0x080E9220, XV_TABLE },
	{ 0x080E923C, 0x080E9240, XV_POOL },
	{ 0x080E9240, 0x080E9250, XV_TABLE },
	{ 0x080E92C6, 0x080E92C8, XV_RAW },
	{ 0x080E92C8, 0x080E92CC, XV_POOL },
	{ 0x080E939E, 0x080E93A0, XV_RAW },
	{ 0x080E93A0, 0x080E93A4, XV_POOL },
	{ 0x080E93A4, 0x080E93B4, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080F3A18, 0x080F3A1C, XV_POOL },
	{ 0x080F3A1C, 0x080F3A28, XV_TABLE },
	{ 0x080F3AC8, 0x080F3ACC, XV_POOL },
	{ 0x080F3ACC, 0x080F3ADC, XV_TABLE },
	{ 0x080F3BBE, 0x080F3BC0, XV_ZERO },
	{ 0x080F3BC0, 0x080F3BC4, XV_POOL },
	{ 0x080F3BC4, 0x080F3BD8, XV_TABLE },
	{ 0x080F3CD8, 0x080F3CDC, XV_POOL },
	{ 0x080F3CDC, 0x080F3CE0, XV_RAW },
	{ 0x080F3CF4, 0x080F3CF8, XV_POOL },
	{ 0x080F3CF8, 0x080F3D10, XV_TABLE },
	{ 0x080F3E50, 0x080F3E54, XV_POOL },
	{ 0x080F3ECA, 0x080F3ECC, XV_ZERO },
	{ 0x080F3ECC, 0x080F3ED0, XV_POOL },
	{ 0x080F3ED0, 0x080F3ED8, XV_TABLE },
};
static const XvPair metalman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F54, 0x08002F02 },   /* project:fireman, SAME */
	{ 0x08002F90, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08005AFC, 0x08006270 },   /* map:bytes, SAME */
	{ 0x08005B7C, 0x080062F8 },   /* map:calls+bytes, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A74, 0x0800A2D8 },   /* map:bytes, SAME */
	{ 0x08007A80, 0x0800A2E4 },   /* map:bytes, SAME */
	{ 0x08007A8C, XV_FIGHT_FLAGS },   /* the battle's flags, bit 0 from the fight's second frame: his objects no state runs begin with his first own state, a frame into BN6's fight (FIGHT_GATED) */
	{ 0x08007EFA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009BAC, 0x0800C9F8 },   /* project:metalman, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009E98, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* map:calls+bytes, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800B230, 0x0800F614 },   /* project:metalman, DIFF (audited) */
	{ 0x0800B272, 0x0800F656 },   /* project:metalman, DIFF (audited) */
	{ 0x0800B28E, 0x0800F672 },   /* project:metalman, DIFF (audited) */
	{ 0x0800BFC0, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x0800F902, 0x08015E46 },   /* project:research, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080124C8, 0x080198CE },   /* map:calls, LAYOUT */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080139A0, 0x0801AD6A },   /* project:project:metalman, DIFF (audited) */
	{ 0x0801427A, XN_BN4_OBSTACLE_RUN },   /* BN4_OBSTACLE_RUN: BN6's obstacles' runner (BN6_OBSTACLE_RUN) through a shim that ends an obstacle an alliance hit strikes as BN4's does, its HP kept (BN6's zeroes it: metalman_v1 at t43, his MetalGear) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x0801466A, 0x0801BE28 },   /* map:calls, DIFF (audited) */
	{ 0x08016440, XN_BN4_BANNER_UP },   /* BN4's test of side 0's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x08016454, XN_BN4_BANNER_SHOW0 },   /* BN4's chip-name banner of side 0 (r0 the id): the banner shim, BN6's dispatch 0x0801E792 with r0 0x4C and r3 the id */
	{ 0x080164A4, XN_BN4_BANNER_UP },   /* BN4's test of side 1's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x080164B4, XN_BN4_BANNER_SHOW1 },   /* BN4's chip-name banner of side 1 (r0 the id, r3 0): the banner shim, BN6's dispatch 0x0801E792 with r0 0x50 and r3 the id */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080406A4, 0x0800A03C },   /* map:calls, DIFF (audited) */
	{ 0x080C7908, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm metalman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x0800C9B4, THUMB_ADDS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x0800CA40, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C78E4, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7962, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7A04, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 set (BN4_SET_ACTION's r0) */
	{ 0x080C7A24, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 set (BN4_SET_ACTION's r0) */
	{ 0x080C7A4A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 set (BN4_SET_ACTION's r0) */
	{ 0x080C7A62, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 set (BN4_SET_ACTION's r0) */
	{ 0x080C7A84, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 set (BN4_SET_ACTION's r0) */
	{ 0x080C7AD6, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7AFC, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7B64, THUMB_MOVS, 0, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7C24, THUMB_MOVS, 3, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7C46, THUMB_MOVS, 2, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7C5A, THUMB_MOVS, 2, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7C7A, THUMB_MOVS, 6, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080C7CD6, THUMB_MOVS, 1, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080D85DE, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (T3_LIST_TABLES) */
	{ 0x080D8702, THUMB_MOVS, 4, 0, 0x6, 0x9F },   /* its effect: 0x6 in BN4, 0x9f in BN6 (moved) */
	{ 0x080D8708, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080D8780, THUMB_MOVS, 0, 0, 0x56, 0x3 },   /* its object's type 0x56: moved, the dispatch's 0x3 */
	{ 0x080D8790, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DBDBA, THUMB_MOVS, 2, 0, 0x33, 0x73 },   /* its object's sprite: list 4 0x33 in BN4, list 4 0x73 in BN6 (copied) */
	{ 0x080DBF1A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080DBF2C, THUMB_MOVS, 4, 0, 0x0, 0x9C },   /* its effect: 0x0 in BN4, 0x9c in BN6 (moved) */
	{ 0x080DBF32, THUMB_MOVS, 0, 0, 0x6F, 0x32 },   /* its sound 0x6f: BN4's copied into BN6's empty slot 0x32, on its player 9 */
	{ 0x080DBFE2, THUMB_STRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080DBFE4, THUMB_STRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080DC00A, THUMB_MOVS, 0, 0, 0x76, 0x6 },   /* its object's type 0x76: moved, the dispatch's 0x6 */
	{ 0x080DC01A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF14E, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080DF150, THUMB_MOVS, 2, 0, 0x9, 0x71 },   /* its object's sprite: list 3 0x9 in BN4, list 4 0x71 in BN6 (copied) */
	{ 0x080DF190, THUMB_STRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DF33E, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DF348, THUMB_MOVS, 0, 0, 0x8F, 0x8 },   /* its object's type 0x8f: moved, the dispatch's 0x8 */
	{ 0x080DF38E, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080DF390, THUMB_MOVS, 2, 0, 0x49, 0x72 },   /* its object's sprite: list 3 0x49 in BN4, list 4 0x72 in BN6 (copied) */
	{ 0x080DF3D6, THUMB_MOVS, 4, 0, 0x1, 0xE0 },   /* its effect: 0x1 in BN4, 0xe0 in BN6 (moved) */
	{ 0x080DF4C0, THUMB_MOVS, 0, 0, 0x90, 0xA },   /* its object's type 0x90: moved, the dispatch's 0xa */
	{ 0x080E5B38, THUMB_MOVS, 0, 0, 0x31, 0xE5 },   /* its object's type 0x31: moved, the dispatch's 0xe5 */
	{ 0x080E5EEC, THUMB_MOVS, 0, 0, 0x35, 0xE6 },   /* its object's type 0x35: moved, the dispatch's 0xe6 */
	{ 0x080E935A, THUMB_MOVS, 0, 0, 0xA0, 0x63 },   /* its sound 0xa0: BN4's copied into BN6's empty slot 0x63, on its player 29 */
	{ 0x080E93E8, THUMB_MOVS, 0, 0, 0x65, 0xE7 },   /* its object's type 0x65: moved, the dispatch's 0xe7 */
	{ 0x080F3A08, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F3AB8, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F3B8A, THUMB_MOVS, 0, 0, 0xAB, 0xE0 },   /* its sound 0xab: BN4's copied into BN6's empty slot 0xe0, on its player 28 */
	{ 0x080F3BAE, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F3C92, THUMB_MOVS, 0, 0, 0x8D, 0x33 },   /* its sound 0x8d: BN4's copied into BN6's empty slot 0x33, on its player 17 */
	{ 0x080F3CE4, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
	{ 0x080F3D7A, THUMB_MOVS, 0, 0, 0xB7, 0x37 },   /* its sound 0xb7: BN4's copied into BN6's empty slot 0x37, on its player 9 */
	{ 0x080F3E2E, THUMB_MOVS, 0, 0, 0xA2, 0xD0 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0xd0, on its player 30 */
	{ 0x080F3E46, THUMB_MOVS, 4, 0, 0x47, 0x9B },   /* its effect: 0x47 in BN4, 0x9b in BN6 (moved; MetalMan's fist's landing (MegaMan's state 105's step, 0x080F3E36): r4 0x47 ORed with his side shifted to the second byte, BN4_SPAWN_EFFECT's flags, the id its low byte) */
	{ 0x080F3EBA, THUMB_MOVS, 7, 0, 0x70, 0xA0 },   /* its AI data's +0x70 in BN4, +0xa0 in BN6 (AI_BLOCKS) */
};
static const XvNumber metalman_numbers[] = {
	{ 0x080DBED8, 0x080DBEDC, 0x08F247C0 },   /* its actor's state table: in BN6's layout, at its home's XN_HOME_ACTOR */
	{ 0x080DBFF0, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080DF364, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
	{ 0x080DF368, 0x05800000, 0x05800000 },   /* SearchMan's shot's test (0x080DF332): the hits word's bits of a side 0 object's foes (0x0A800000 a side 1 one's), as BN4_COLL_MASKS' and BN6_COLL_MASKS' alliance bits */
	{ 0x080E92C8, 0x0000017C, 0x000002E1 },   /* its attack's name, BN4's chip 380, at BN6's id 737 (xreg4_names: a name alone) */
};
static const XvPair metalman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x0801013B, 0x080165B9 },   /* project:research, DIFF */
	{ 0x08010277, 0x080166AF },   /* project:research, DIFF */
	{ 0x080104AD, 0x08016B03 },   /* project:research, DIFF */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080112C5, 0x08017CC1 },   /* project:project:metalman, SAME */
};
static const XvByte metalman_bytes[] = {
	{ 0x080D858C, 0x49, 0x72 },   /* its third-kind 0x56's kind 2: list 3 0x49 in BN4, list 4 0x72 copied */
	{ 0x080D8592, 0x49, 0x72 },   /* its third-kind 0x56's kind 3: list 3 0x49 in BN4, list 4 0x72 copied */
	{ 0x080D8598, 0x49, 0x72 },   /* its third-kind 0x56's kind 4: list 3 0x49 in BN4, list 4 0x72 copied */
	{ 0x080D859E, 0x49, 0x72 },   /* its third-kind 0x56's kind 5: list 3 0x49 in BN4, list 4 0x72 copied */
	{ 0x080E58B1, 0x39, 0x74 },   /* its fourth-kind 0x31's kind 5: list 4 0x39 in BN4, 0x74 copied */
};
static const XvType metalman_types[] = {
	{ 3, 0x03, XV_TYPE_MOVED, 0x56 },   /* BN4's third-kind 0x56, moved, the dispatch's 0x3 */
	{ 3, 0x06, XV_TYPE_MOVED, 0x76 },   /* BN4's third-kind 0x76, moved, the dispatch's 0x6 */
	{ 3, 0x08, XV_TYPE_MOVED, 0x8F },   /* BN4's third-kind 0x8f, moved, the dispatch's 0x8 */
	{ 3, 0x0A, XV_TYPE_MOVED, 0x90 },   /* BN4's third-kind 0x90, moved, the dispatch's 0xa */
	{ 4, 0xE5, XV_TYPE_MOVED, 0x31 },   /* BN4's fourth-kind 0x31, moved, the dispatch's 0xe5 */
	{ 4, 0xE6, XV_TYPE_MOVED, 0x35 },   /* BN4's fourth-kind 0x35, moved, the dispatch's 0xe6 */
	{ 4, 0xE7, XV_TYPE_MOVED, 0x65 },   /* BN4's fourth-kind 0x65, moved, the dispatch's 0xe7 */
};
static const XvRef metalman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C79C5), OWN(0x080F3A05), OWN(0x080F3AB5), OWN(0x080F3BAB), OWN(0x080F3CE1), OWN(0x080F3EB7),
};
static const XvSprite metalman_sprites[] = {
	{ 2, 0x09, 2, 0x48, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },
	{ 3, 0x09, 4, 0x71, XN_BN4_ART + 0x0, 0x1000 },
	{ 3, 0x49, 4, 0x72, XN_BN4_ART + 0x1000, 0x1000 },
	{ 4, 0x33, 4, 0x73, XN_BN4_ART + 0x2000, 0x1000 },
	{ 4, 0x39, 4, 0x74, XN_BN4_ART + 0x3000, 0x800 },
	{ 5, 0x13, 5, 0x9C, XN_BN4_ART + 0x3800, 0xC00 },
	{ 5, 0x00, 5, 0x9D, XN_BN4_ART + 0x4400, 0x1C00 },
	{ 5, 0x02, 5, 0xB0, XN_BN4_ART + 0x6000, 0x1300 },
	{ 5, 0x0A, 5, 0x9F, XN_BN4_ART + 0x7300, 0xD00 },
};
static const XvId metalman_effects[] = { { 0x00, 0x9C }, { 0x01, 0xE0 }, { 0x06, 0x9F }, { 0x47, 0x9B } };
static const XvSong metalman_songs[] = {
	{ 0x6F, 0x32, XN_BN4_ART + 0x8000, 0x40 },   /* its sound 0x6f, BN4's song copied */
	{ 0x8D, 0x33, XN_BN4_ART + 0x8040, 0x1280 },   /* its sound 0x8d, BN4's song copied */
	{ 0xA0, 0x63, XN_BN4_ART + 0x92C0, 0x900 },   /* its sound 0xa0, BN4's song copied */
	{ 0xA2, 0xD0, XN_BN4_ART + 0x9BC0, 0x22C0 },   /* its sound 0xa2, BN4's song copied */
	{ 0xAB, 0xE0, XN_BN4_ART + 0xBE80, 0x1080 },   /* its sound 0xab, BN4's song copied */
	{ 0xC1, 0x104, XN_BN4_ART + 0xCF00, 0x80 },   /* its sound 0xc1, BN4's song copied */
	{ 0x128, 0x117, XN_BN4_ART + 0xCF80, 0x40 },   /* its sound 0x128, BN4's song copied */
	{ 0x12F, 0x148, XN_BN4_ART + 0xCFC0, 0x40 },   /* its sound 0x12f, BN4's song copied */
	{ 0x146, 0x150, XN_BN4_ART + 0xD000, 0x11C0 },   /* its sound 0x146, BN4's song copied */
	{ 0x149, 0x155, XN_BN4_ART + 0xE1C0, 0x1440 },   /* its sound 0x149, BN4's song copied */
};
static const XvSoundCall metalman_sound_calls[] = {
	{ 0x080D86CE, 0x150 },   /* its sound 0x146 (movs and adds #0xff) at the pool's 0x150, past a byte */
	{ 0x080DBF6A, 0x155 },   /* its sound 0x149 (movs and adds #0xff) at the pool's 0x155, past a byte */
	{ 0x080E5976, 0x117 },   /* its sound 0x128 (movs and adds #0xff) at the pool's 0x117, past a byte */
	{ 0x080E5998, 0x148 },   /* its sound 0x12f (movs and adds #0xff) at the pool's 0x148, past a byte */
	{ 0x080E5A32, 0x104 },   /* its sound 0xc1 at the pool's 0x104, past a byte */
};
static const XnInit metalman_init = { NULL, 0, false, false, false, true, false, OWN(0x080C78E3), 0x90 };   /* (at its spawn's end, its +0x11, its sprite, its update, its init's tail and its pushes) */
static const XnPreCall metalman_pre[] = {
	{ OWN(0x080C7C99), XN_R0_ANY },
};
static const XvRef metalman_actor_states[] = {
	OWN(0x080DBEF9), BN6(0x080165B9), OWN(0x080DBF25), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08017CC1), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080DBF5F),
};


static const XNavi bn4_metalman = {
	.code = {
		.name = "MetalMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x3F,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 56,
		.first_id = XN_BN4_FIRST_ID + 0x20,
		.home = XN_BN4_HOMES + 0x4000,
		.blocks = metalman_blocks, .nblocks = (int)(sizeof metalman_blocks / sizeof *metalman_blocks),
		.data = metalman_data, .ndata = (int)(sizeof metalman_data / sizeof *metalman_data),
		.calls = metalman_calls, .ncalls = (int)(sizeof metalman_calls / sizeof *metalman_calls),
		.words = metalman_words, .nwords = (int)(sizeof metalman_words / sizeof *metalman_words),
		.imms = metalman_imms, .nimms = (int)(sizeof metalman_imms / sizeof *metalman_imms),
		.numbers = metalman_numbers, .nnumbers = (int)(sizeof metalman_numbers / sizeof *metalman_numbers),
		.bytes = metalman_bytes, .nbytes = (int)(sizeof metalman_bytes / sizeof *metalman_bytes),
		.types = metalman_types, .ntypes = (int)(sizeof metalman_types / sizeof *metalman_types),
		.states = metalman_states, .nstates = (int)(sizeof metalman_states / sizeof *metalman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012008, .struct2 = 0x08012008,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xA0, 0xA1, 0xA2, 0xA3 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x07 },
		.sprites = metalman_sprites, .nsprites = (int)(sizeof metalman_sprites / sizeof *metalman_sprites),
		.effects = metalman_effects, .neffects = (int)(sizeof metalman_effects / sizeof *metalman_effects),
		.songs = metalman_songs, .nsongs = (int)(sizeof metalman_songs / sizeof *metalman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = metalman_sound_calls, .nsound_calls = (int)(sizeof metalman_sound_calls / sizeof *metalman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x04000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &metalman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.pre = metalman_pre, .npre = 1,   /* (its update's calls between its pre-step and its runner, its hook A's shim) */
	.actor_states = metalman_actor_states, .nactor_states = (int)(sizeof metalman_actor_states / sizeof *metalman_actor_states),   /* (its actor's state table in BN6's layout, at its home's XN_HOME_ACTOR: xnavirecipe_bn4_objects.actors) */
};
/* ---- BN4's LaserMan (its type 0x29 there, its enemy ids 208-211), as Navi AI 68 with ids 0x3d0-0x3d3 ---- */

static const XvBlock laserman_blocks[] = {
	{ 0x080BFAEC, 0x080C03F4, XN_BN4_CODE + 0x145A0, 0xE104190Bu },
	{ 0x080D08BC, 0x080D0A74, XN_BN4_CODE + 0x14EB0, 0xF86F0AAEu },
	{ 0x080D53C0, 0x080D55D8, XN_BN4_CODE + 0x15070, 0x9D6CFA28u },
	{ 0x080D55D8, 0x080D5750, XN_BN4_CODE + 0x15290, 0x5B18F801u },
	{ 0x080E3C94, 0x080E3E04, XN_BN4_CODE + 0x15410, 0xBDDD4976u },
	{ 0x080E3E04, 0x080E3F0C, XN_BN4_CODE + 0x15580, 0x7E612959u },
	{ 0x080D5750, 0x080D58EE, XN_BN4_CODE + 0x15690, 0x01D6BBA8u },
	{ 0x08009EF6, 0x08009F40, XN_BN4_CODE + 0x15832, 0xCD4907E6u },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x15882, 0x793106FEu },
	{ 0x080B56A4, 0x080B56E4, XN_BN4_CODE + 0x15C90, 0x67EEC233u },
	{ 0x080BDD2C, 0x080BDD5C, XN_BN4_CODE + 0x15CD0, 0xCFEDEC34u },
};
static const XvData laserman_data[] = {
	{ 0x080BFAEC, 0x080BFAFE, XV_ZERO },
	{ 0x080BFAFE, 0x080BFB00, XV_RAW },
	{ 0x080BFB00, 0x080BFB8E, XV_ZERO },
	{ 0x080BFB8E, 0x080BFB90, XV_RAW },
	{ 0x080BFB90, 0x080BFBC8, XV_ZERO },
	{ 0x080BFC66, 0x080BFC68, XV_RAW },
	{ 0x080BFC68, 0x080BFC6C, XV_POOL },
	{ 0x080BFC6C, 0x080BFC70, XV_RAW },
	{ 0x080BFCCE, 0x080BFCD0, XV_RAW },
	{ 0x080BFCD0, 0x080BFCD4, XV_POOL },
	{ 0x080BFCD4, 0x080BFCD8, XV_RAW },
	{ 0x080BFCD8, 0x080BFCDC, XV_POOL },
	{ 0x080BFCDC, 0x080BFCE0, XV_RAW },
	{ 0x080BFCE0, 0x080BFCEC, XV_POOL },
	{ 0x080BFCEC, 0x080BFCF8, XV_RAW },
	{ 0x080BFD0A, 0x080BFD0C, XV_RAW },
	{ 0x080BFD0C, 0x080BFD10, XV_POOL },
	{ 0x080BFD10, 0x080BFD18, XV_RAW },
	{ 0x080BFD2A, 0x080BFD2C, XV_RAW },
	{ 0x080BFD2C, 0x080BFD30, XV_POOL },
	{ 0x080BFD30, 0x080BFD44, XV_TABLE },
	{ 0x080BFD52, 0x080BFD54, XV_RAW },
	{ 0x080BFD54, 0x080BFD58, XV_POOL },
	{ 0x080BFD58, 0x080BFD5C, XV_TABLE },
	{ 0x080BFFA8, 0x080BFFB4, XV_POOL },
	{ 0x080BFFDA, 0x080BFFDC, XV_RAW },
	{ 0x080BFFDC, 0x080BFFE0, XV_POOL },
	{ 0x080BFFE0, 0x080BFFF0, XV_TABLE },
	{ 0x080C00C2, 0x080C00C4, XV_RAW },
	{ 0x080C00C4, 0x080C00C8, XV_POOL },
	{ 0x080C00C8, 0x080C00CC, XV_RAW },
	{ 0x080C00CC, 0x080C00D0, XV_POOL },
	{ 0x080C00D0, 0x080C00D8, XV_RAW },
	{ 0x080C00FA, 0x080C00FC, XV_RAW },
	{ 0x080C00FC, 0x080C0100, XV_POOL },
	{ 0x080C0100, 0x080C0110, XV_TABLE },
	{ 0x080C017E, 0x080C0180, XV_RAW },
	{ 0x080C0180, 0x080C0184, XV_POOL },
	{ 0x080C0184, 0x080C0188, XV_RAW },
	{ 0x080C0188, 0x080C018C, XV_POOL },
	{ 0x080C01BE, 0x080C01C0, XV_RAW },
	{ 0x080C01C0, 0x080C01C4, XV_POOL },
	{ 0x080C01C4, 0x080C01D0, XV_TABLE },
	{ 0x080C01FE, 0x080C0200, XV_RAW },
	{ 0x080C0200, 0x080C0204, XV_POOL },
	{ 0x080C0204, 0x080C0208, XV_RAW },
	{ 0x080C0232, 0x080C0234, XV_RAW },
	{ 0x080C0234, 0x080C0238, XV_POOL },
	{ 0x080C0238, 0x080C0248, XV_TABLE },
	{ 0x080C029A, 0x080C029C, XV_RAW },
	{ 0x080C029C, 0x080C02A0, XV_POOL },
	{ 0x080C02A0, 0x080C02A4, XV_RAW },
	{ 0x080C02E4, 0x080C02E8, XV_POOL },
	{ 0x080C02E8, 0x080C02FC, XV_TABLE },
	{ 0x080C03D4, 0x080C03D8, XV_POOL },
	{ 0x080C03D8, 0x080C03E0, XV_RAW },
	{ 0x080C03E0, 0x080C03E4, XV_POOL },
	{ 0x080D08CA, 0x080D08CC, XV_RAW },
	{ 0x080D08CC, 0x080D08D0, XV_POOL },
	{ 0x080D08D0, 0x080D08DC, XV_TABLE },
	{ 0x080D0990, 0x080D0994, XV_POOL },
	{ 0x080D0994, 0x080D0998, XV_TABLE },
	{ 0x080D09E4, 0x080D09E8, XV_POOL },
	{ 0x080D0A1C, 0x080D0A20, XV_POOL },
	{ 0x080D0A20, 0x080D0A40, XV_RAW },
	{ 0x080D0A5E, 0x080D0A74, XV_RAW },
	{ 0x080D53D2, 0x080D53D4, XV_RAW },
	{ 0x080D53D4, 0x080D53D8, XV_POOL },
	{ 0x080D53D8, 0x080D53E4, XV_TABLE },
	{ 0x080D54E0, 0x080D54E4, XV_POOL },
	{ 0x080D54E4, 0x080D54EC, XV_TABLE },
	{ 0x080D5580, 0x080D5584, XV_POOL },
	{ 0x080D55CC, 0x080D55D8, XV_POOL },
	{ 0x080D55EA, 0x080D55EC, XV_RAW },
	{ 0x080D55EC, 0x080D55F0, XV_POOL },
	{ 0x080D55F0, 0x080D55FC, XV_TABLE },
	{ 0x080D56C8, 0x080D56CC, XV_POOL },
	{ 0x080D56CC, 0x080D56D4, XV_TABLE },
	{ 0x080D5744, 0x080D5750, XV_POOL },
	{ 0x080E3CA2, 0x080E3CA4, XV_RAW },
	{ 0x080E3CA4, 0x080E3CA8, XV_POOL },
	{ 0x080E3CA8, 0x080E3CB4, XV_TABLE },
	{ 0x080E3CD4, 0x080E3CD8, XV_POOL },
	{ 0x080E3CD8, 0x080E3CE8, XV_TABLE },
	{ 0x080E3DA2, 0x080E3DA4, XV_RAW },
	{ 0x080E3DA4, 0x080E3DA8, XV_POOL },
	{ 0x080E3DFE, 0x080E3E00, XV_RAW },
	{ 0x080E3E00, 0x080E3E04, XV_POOL },
	{ 0x080E3E12, 0x080E3E14, XV_RAW },
	{ 0x080E3E14, 0x080E3E18, XV_POOL },
	{ 0x080E3E18, 0x080E3E24, XV_TABLE },
	{ 0x080E3E40, 0x080E3E44, XV_POOL },
	{ 0x080E3E44, 0x080E3E50, XV_TABLE },
	{ 0x080E3EB6, 0x080E3EB8, XV_RAW },
	{ 0x080E3EB8, 0x080E3EBC, XV_POOL },
	{ 0x080D5762, 0x080D5764, XV_RAW },
	{ 0x080D5764, 0x080D5768, XV_POOL },
	{ 0x080D5768, 0x080D5774, XV_TABLE },
	{ 0x080D5812, 0x080D581C, XV_RAW },
	{ 0x080D581C, 0x080D5820, XV_POOL },
	{ 0x080D5820, 0x080D5828, XV_TABLE },
	{ 0x080D587C, 0x080D5880, XV_POOL },
	{ 0x080D5880, 0x080D5894, XV_RAW },
	{ 0x080D58E4, 0x080D58EC, XV_POOL },
	{ 0x080D58EC, 0x080D58EE, XV_RAW },
	{ 0x08009F3C, 0x08009F40, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
	{ 0x080BDD52, 0x080BDD54, XV_ZERO },
	{ 0x080BDD54, 0x080BDD5C, XV_POOL },
};
static const XvPair laserman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B00, 0x0800151C },   /* project:gutsman, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08005AFC, 0x08006270 },   /* map:bytes, SAME */
	{ 0x08005B7C, 0x080062F8 },   /* map:calls+bytes, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A74, 0x0800A2D8 },   /* map:bytes, SAME */
	{ 0x08007A80, 0x0800A2E4 },   /* map:bytes, SAME */
	{ 0x08007EFA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009F40, 0x0800CDB4 },   /* project:project:laserman, LAYOUT */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ABBA, 0x0800E2EC },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x08010FAE, 0x080178B6 },   /* BN4's generic Navi state 5, its own state 5's tail: BN6's generic Navi state 5 (dragged), AIMED (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08016440, XN_BN4_BANNER_UP },   /* BN4's test of side 0's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x08016454, XN_BN4_BANNER_SHOW0 },   /* BN4's chip-name banner of side 0 (r0 the id): the banner shim, BN6's dispatch 0x0801E792 with r0 0x4C and r3 the id */
	{ 0x080164A4, XN_BN4_BANNER_UP },   /* BN4's test of side 1's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x080164B4, XN_BN4_BANNER_SHOW1 },   /* BN4's chip-name banner of side 1 (r0 the id, r3 0): the banner shim, BN6's dispatch 0x0801E792 with r0 0x50 and r3 the id */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080CD81E, 0x080C6C16 },   /* map:bytes, SAME */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E29F8, 0x080E23C0 },   /* map:bytes, SAME */
};
static const XvImm laserman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080BFBFE, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BFC32, THUMB_MOVS, 0, 0, 0xB, 0x10 },   /* BN4's panel type 0xb for 08009F40: BN6's 0x10 (PANEL_ARG_TYPES) */
	{ 0x080BFC3C, THUMB_MOVS, 0, 0, 0xB, 0x10 },   /* BN4's panel type 0xb for 08009F40: BN6's 0x10 (PANEL_ARG_TYPES) */
	{ 0x080BFF4A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BFF5A, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BFF6E, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080BFF82, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 written */
	{ 0x080BFF96, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
	{ 0x080BFFC2, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C0020, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C00E2, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C033A, THUMB_ADDS, 4, 0, 0x42, 0xE6 },   /* its effect: 0x42 in BN4, 0xe6 in BN6 (moved) */
	{ 0x080C037C, THUMB_ADDS, 4, 0, 0x43, 0xE7 },   /* its effect: 0x43 in BN4, 0xe7 in BN6 (moved) */
	{ 0x080C03A4, THUMB_ADDS, 4, 0, 0x44, 0xE8 },   /* its effect: 0x44 in BN4, 0xe8 in BN6 (moved) */
	{ 0x080D090A, THUMB_MOVS, 2, 0, 0xE, 0x75 },   /* its object's sprite: list 4 0xe in BN4, list 4 0x75 in BN6 (copied) */
	{ 0x080D0968, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D09D4, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D0A14, THUMB_MOVS, 0, 0, 0xA3, 0x32 },   /* its sound 0xa3: BN4's copied into BN6's empty slot 0x32, on its player 9 */
	{ 0x080D0A44, THUMB_MOVS, 0, 0, 0x1D, 0xF },   /* its object's type 0x1d: moved, the dispatch's 0xf */
	{ 0x080D0A54, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D53FE, THUMB_MOVS, 2, 0, 0x16, 0x54 },   /* its object's sprite: his own battle sprite, list 2 0x16 in BN4, 0x54 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D5492, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D5572, THUMB_MOVS, 2, 0, 0xB, 0x10 },   /* BN4's panel type 0xb for 08009DC4: BN6's 0x10 (PANEL_ARG_TYPES) */
	{ 0x080D559A, THUMB_MOVS, 0, 0, 0x3F, 0x11 },   /* its object's type 0x3f: moved, the dispatch's 0x11 */
	{ 0x080D55B2, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D5616, THUMB_MOVS, 2, 0, 0x16, 0x54 },   /* its object's sprite: his own battle sprite, list 2 0x16 in BN4, 0x54 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D568C, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D5720, THUMB_MOVS, 0, 0, 0x40, 0x13 },   /* its object's type 0x40: moved, the dispatch's 0x13 */
	{ 0x080D5738, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D577C, THUMB_MOVS, 2, 0, 0x16, 0x54 },   /* its object's sprite: his own battle sprite, list 2 0x16 in BN4, 0x54 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D57F6, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D58AA, THUMB_MOVS, 0, 0, 0x41, 0x1A },   /* its object's type 0x41: moved, the dispatch's 0x1a */
	{ 0x080D58BA, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D58D6, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E3D72, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E3D86, THUMB_MOVS, 0, 0, 0x32, 0x33 },   /* its wait before a fade down that meets its end, a frame longer as BN4's fade runs (LaserMan's DarkLase (the fourth kind's 0x1A, moved): its wait of 0x32 frames after his laser set out (0x080E3D86-0x080E3D96), then its fade 0x38 (0x080E3DB0) down from the 0x40 its fade 0x3C left (0x080E3CF0) by 4 to 0, which meets its end, then the stop's end and its own (0x080E3DD0); no spec reaches DarkLase) */
	{ 0x080E3DE2, THUMB_MOVS, 0, 0, 0x1A, 0xE8 },   /* its object's type 0x1a: moved, the dispatch's 0xe8 */
	{ 0x080E3DF2, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E3E86, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E3EF0, THUMB_MOVS, 0, 0, 0x1B, 0xE9 },   /* its object's type 0x1b: moved, the dispatch's 0xe9 */
	{ 0x080E3F00, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber laserman_numbers[] = {
	{ 0x080C0188, 0x00000101, 0x00000033 },   /* its sound 0x101 (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0x33, on its player 7 */
	{ 0x080C03E0, 0x00000104, 0x000000E0 },   /* its sound 0x104 (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0xe0, on its player 4 */
	{ 0x080D5580, 0x00000105, 0x00000104 },   /* its sound 0x105 (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0x104, on its player 15 */
	{ 0x080D58E4, 0x0B05FF08, 0x0B05FF08 },   /* a collision region's spawn word (LaserMan's third kind 0x41's, 0x080D58CE, its r4 to 0x080CD81E), as 0x0405FF09 with its first and last bytes its own */
	{ 0x080E3DA4, 0x00000102, 0x00000063 },   /* its sound 0x102 (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0x63, on its player 6 */
	{ 0x080E3E00, 0x00000170, 0x000002EB },   /* its attack's name, BN4's chip 368, at BN6's id 747 (xreg4_names: a name alone) */
	{ 0x080E3EB8, 0x00000103, 0x000000D0 },   /* its sound 0x103 (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0xd0, on its player 5 */
};
static const XvPair laserman_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x080125B0, 0x08019B78 },   /* the panels' patterns (24 pointers to lists of signed column and row offsets, 0x7F ending each), 0x08009EF6's and BN6's 0x0800CCD4's: every pattern the same, compared list by list */
};
static const XvType laserman_types[] = {
	{ 3, 0x0F, XV_TYPE_MOVED, 0x1D },   /* BN4's third-kind 0x1d, moved, the dispatch's 0xf */
	{ 3, 0x11, XV_TYPE_MOVED, 0x3F },   /* BN4's third-kind 0x3f, moved, the dispatch's 0x11 */
	{ 3, 0x13, XV_TYPE_MOVED, 0x40 },   /* BN4's third-kind 0x40, moved, the dispatch's 0x13 */
	{ 3, 0x1A, XV_TYPE_MOVED, 0x41 },   /* BN4's third-kind 0x41, moved, the dispatch's 0x1a */
	{ 4, 0xE8, XV_TYPE_MOVED, 0x1A },   /* BN4's fourth-kind 0x1a, moved, the dispatch's 0xe8 */
	{ 4, 0xE9, XV_TYPE_MOVED, 0x1B },   /* BN4's fourth-kind 0x1b, moved, the dispatch's 0xe9 */
};
static const XvRef laserman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), OWN(0x080BFBC9), BN6(0x08017689), BN6(0x08017769), OWN(0x080BFD19), OWN(0x080BFFB5), OWN(0x080BFFCD), OWN(0x080C00ED), OWN(0x080C01B1), OWN(0x080C0225), OWN(0x080C02C5),
};
static const XvSprite laserman_sprites[] = {
	{ 2, 0x16, 2, 0x54, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 4, 0x0E, 4, 0x75, XN_BN4_ART + 0x0, 0x800 },
};
static const XvId laserman_effects[] = { { 0x15, 0x90 }, { 0x42, 0xE6 }, { 0x43, 0xE7 }, { 0x44, 0xE8 } };
static const XvSong laserman_songs[] = {
	{ 0xA3, 0x32, XN_BN4_ART + 0x800, 0x40 },   /* its sound 0xa3, BN4's song copied */
	{ 0x101, 0x33, XN_BN4_ART + 0x840, 0x440 },   /* its sound 0x101, BN4's song copied */
	{ 0x102, 0x63, XN_BN4_ART + 0xC80, 0x440 },   /* its sound 0x102, BN4's song copied */
	{ 0x103, 0xD0, XN_BN4_ART + 0x10C0, 0x14C0 },   /* its sound 0x103, BN4's song copied */
	{ 0x104, 0xE0, XN_BN4_ART + 0x2580, 0x14C0 },   /* its sound 0x104, BN4's song copied */
	{ 0x105, 0x104, XN_BN4_ART + 0x3A40, 0x1480 },   /* its sound 0x105, BN4's song copied */
};
static const XvSoundCall laserman_sound_calls[] = {
	{ 0x080C0170, 0x33 },   /* its sound 0x101 (ldr r0 of a pool word) at the pool's 0x33 */
	{ 0x080C0360, 0xE0 },   /* its sound 0x104 (ldr r0 of a pool word) at the pool's 0xe0 */
	{ 0x080D557A, 0x104 },   /* its sound 0x105 (ldr r0 of a pool word) at the pool's 0x104 */
	{ 0x080E3D82, 0x63 },   /* its sound 0x102 (ldr r0 of a pool word) at the pool's 0x63 */
	{ 0x080E3E96, 0xD0 },   /* its sound 0x103 (ldr r0 of a pool word) at the pool's 0xd0 */
};
static const XnInit laserman_init = { NULL, 0, false, true, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */
static const XnPreCall laserman_pre[] = {
	{ BN6(XV_FIGHT_STOP | 1u), XN_R0_GATE },   /* its update's time-stop test (0x08007948), the calls after it skipped while it is set */
	{ OWN(0x080BFC31), XN_R0_ANY },
	{ OWN(0x080BFC71), XN_R0_ANY },
};


static const XNavi bn4_laserman = {
	.code = {
		.name = "LaserMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x29,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 68,
		.first_id = XN_BN4_FIRST_ID + 0x50,
		.home = XN_BN4_HOMES + 0xA000,
		.blocks = laserman_blocks, .nblocks = (int)(sizeof laserman_blocks / sizeof *laserman_blocks),
		.data = laserman_data, .ndata = (int)(sizeof laserman_data / sizeof *laserman_data),
		.calls = laserman_calls, .ncalls = (int)(sizeof laserman_calls / sizeof *laserman_calls),
		.words = laserman_words, .nwords = (int)(sizeof laserman_words / sizeof *laserman_words),
		.imms = laserman_imms, .nimms = (int)(sizeof laserman_imms / sizeof *laserman_imms),
		.numbers = laserman_numbers, .nnumbers = (int)(sizeof laserman_numbers / sizeof *laserman_numbers),
		.types = laserman_types, .ntypes = (int)(sizeof laserman_types / sizeof *laserman_types),
		.states = laserman_states, .nstates = (int)(sizeof laserman_states / sizeof *laserman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012248, .struct2 = 0x08012248,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xD0, 0xD1, 0xD2, 0xD3 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x01 },
		.sprites = laserman_sprites, .nsprites = (int)(sizeof laserman_sprites / sizeof *laserman_sprites),
		.effects = laserman_effects, .neffects = (int)(sizeof laserman_effects / sizeof *laserman_effects),
		.songs = laserman_songs, .nsongs = (int)(sizeof laserman_songs / sizeof *laserman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = laserman_sound_calls, .nsound_calls = (int)(sizeof laserman_sound_calls / sizeof *laserman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x0A000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &laserman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.pre = laserman_pre, .npre = 3,   /* (its update's calls between its pre-step and its runner, its hook A's shim) */
	.pre_r4 = true,   /* (its hook A's calls with r4 its +0 byte, as BN4's object runner leaves it before its pre-step) */
};
/* ---- BN4's Duo (its type 0x2a there, its enemy ids 224-227), as Navi AI 72 with ids 0x3e0-0x3e3 ---- */

static const XvBlock duo_blocks[] = {
	{ 0x080C03F4, 0x080C11F8, XN_BN4_CODE + 0x15D00, 0xA0F7074Cu },
	{ 0x080D9828, 0x080D9AC8, XN_BN4_CODE + 0x16B10, 0x8705C151u },
	{ 0x080CD5F8, 0x080CD728, XN_BN4_CODE + 0x16DB0, 0x0069BF7Du },
	{ 0x080D9DDC, 0x080D9FA0, XN_BN4_CODE + 0x16EE0, 0xFF781D53u },
	{ 0x080DA220, 0x080DA430, XN_BN4_CODE + 0x170B0, 0x8D711C98u },
	{ 0x080D9AC8, 0x080D9C58, XN_BN4_CODE + 0x172C0, 0x0D66DC25u },
	{ 0x080D92D4, 0x080D9480, XN_BN4_CODE + 0x17450, 0x48B06E8Bu },
	{ 0x080D9480, 0x080D95CC, XN_BN4_CODE + 0x17600, 0xB099AB76u },
	{ 0x080DA864, 0x080DAA90, XN_BN4_CODE + 0x17750, 0xBC699C61u },
	{ 0x080DA6B4, 0x080DA864, XN_BN4_CODE + 0x17980, 0x96E3A31Fu },
	{ 0x080CD524, 0x080CD5F8, XN_BN4_CODE + 0x17B30, 0x40F51A6Du },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x17C12, 0x793106FEu },
	{ 0x080C3024, 0x080C305E, XN_BN4_CODE + 0x18020, 0xC98EC2E9u },
};
static const XvData duo_data[] = {
	{ 0x080C03F4, 0x080C0406, XV_ZERO },
	{ 0x080C0406, 0x080C0408, XV_RAW },
	{ 0x080C0408, 0x080C046C, XV_ZERO },
	{ 0x080C04E2, 0x080C0538, XV_ZERO },
	{ 0x080C057A, 0x080C057C, XV_RAW },
	{ 0x080C057C, 0x080C0580, XV_POOL },
	{ 0x080C0580, 0x080C0584, XV_TABLE },
	{ 0x080C0592, 0x080C0594, XV_RAW },
	{ 0x080C0594, 0x080C0598, XV_POOL },
	{ 0x080C0598, 0x080C05A0, XV_TABLE },
	{ 0x080C0692, 0x080C0694, XV_RAW },
	{ 0x080C0694, 0x080C069C, XV_POOL },
	{ 0x080C069C, 0x080C06A4, XV_RAW },
	{ 0x080C06F8, 0x080C06FC, XV_POOL },
	{ 0x080C06FC, 0x080C071C, XV_RAW },
	{ 0x080C071C, 0x080C0720, XV_POOL },
	{ 0x080C0720, 0x080C0740, XV_RAW },
	{ 0x080C07D2, 0x080C07D4, XV_RAW },
	{ 0x080C07D4, 0x080C07D8, XV_POOL },
	{ 0x080C07D8, 0x080C07E0, XV_RAW },
	{ 0x080C0844, 0x080C0848, XV_POOL },
	{ 0x080C0848, 0x080C0856, XV_RAW },
	{ 0x080C0920, 0x080C0924, XV_POOL },
	{ 0x080C0924, 0x080C092C, XV_RAW },
	{ 0x080C0994, 0x080C0998, XV_POOL },
	{ 0x080C0998, 0x080C09AC, XV_TABLE },
	{ 0x080C09E6, 0x080C09E8, XV_RAW },
	{ 0x080C09E8, 0x080C09F0, XV_POOL },
	{ 0x080C0A34, 0x080C0A38, XV_POOL },
	{ 0x080C0AB2, 0x080C0AB4, XV_RAW },
	{ 0x080C0AB4, 0x080C0AB8, XV_POOL },
	{ 0x080C0AB8, 0x080C0ABC, XV_RAW },
	{ 0x080C0ADE, 0x080C0AE4, XV_RAW },
	{ 0x080C0AF2, 0x080C0AF4, XV_RAW },
	{ 0x080C0AF4, 0x080C0AF8, XV_POOL },
	{ 0x080C0AF8, 0x080C0B08, XV_TABLE },
	{ 0x080C0B96, 0x080C0B98, XV_RAW },
	{ 0x080C0B98, 0x080C0B9C, XV_POOL },
	{ 0x080C0B9C, 0x080C0BA4, XV_RAW },
	{ 0x080C0C2A, 0x080C0C2C, XV_RAW },
	{ 0x080C0C2C, 0x080C0C30, XV_POOL },
	{ 0x080C0C30, 0x080C0C3C, XV_TABLE },
	{ 0x080C0D1C, 0x080C0D24, XV_POOL },
	{ 0x080C0D24, 0x080C0D2C, XV_RAW },
	{ 0x080C0D2C, 0x080C0D30, XV_POOL },
	{ 0x080C0D30, 0x080C0D4E, XV_RAW },
	{ 0x080C0DBA, 0x080C0DBC, XV_RAW },
	{ 0x080C0DBC, 0x080C0DC0, XV_POOL },
	{ 0x080C0DC0, 0x080C0DD4, XV_TABLE },
	{ 0x080C0ED6, 0x080C0ED8, XV_RAW },
	{ 0x080C0ED8, 0x080C0EDC, XV_POOL },
	{ 0x080C0EDC, 0x080C0EE4, XV_RAW },
	{ 0x080C0F42, 0x080C0F44, XV_RAW },
	{ 0x080C0F44, 0x080C0F48, XV_POOL },
	{ 0x080C0F48, 0x080C0F58, XV_TABLE },
	{ 0x080C1004, 0x080C1008, XV_POOL },
	{ 0x080C1008, 0x080C1018, XV_TABLE },
	{ 0x080C1064, 0x080C1068, XV_POOL },
	{ 0x080C1068, 0x080C1074, XV_RAW },
	{ 0x080C10E6, 0x080C10E8, XV_RAW },
	{ 0x080C10E8, 0x080C10EC, XV_POOL },
	{ 0x080C10EC, 0x080C10F4, XV_RAW },
	{ 0x080C1114, 0x080C1118, XV_POOL },
	{ 0x080C1118, 0x080C1120, XV_TABLE },
	{ 0x080C117E, 0x080C1180, XV_RAW },
	{ 0x080C1180, 0x080C1184, XV_POOL },
	{ 0x080C1184, 0x080C118C, XV_RAW },
	{ 0x080C11A0, 0x080C11A4, XV_POOL },
	{ 0x080C11A4, 0x080C11B0, XV_TABLE },
	{ 0x080C11F6, 0x080C11F8, XV_RAW },
	{ 0x080D983A, 0x080D983C, XV_RAW },
	{ 0x080D983C, 0x080D9840, XV_POOL },
	{ 0x080D9840, 0x080D984C, XV_TABLE },
	{ 0x080D9916, 0x080D9920, XV_RAW },
	{ 0x080D9920, 0x080D9924, XV_POOL },
	{ 0x080D9924, 0x080D9934, XV_TABLE },
	{ 0x080D99C4, 0x080D99C8, XV_POOL },
	{ 0x080D99C8, 0x080D99D0, XV_TABLE },
	{ 0x080D9A88, 0x080D9A90, XV_POOL },
	{ 0x080D9AB0, 0x080D9AB8, XV_POOL },
	{ 0x080D9AC4, 0x080D9AC8, XV_POOL },
	{ 0x080CD606, 0x080CD608, XV_RAW },
	{ 0x080CD608, 0x080CD60C, XV_POOL },
	{ 0x080CD60C, 0x080CD618, XV_TABLE },
	{ 0x080CD712, 0x080CD720, XV_RAW },
	{ 0x080CD720, 0x080CD728, XV_POOL },
	{ 0x080D9DEE, 0x080D9DF0, XV_RAW },
	{ 0x080D9DF0, 0x080D9DF4, XV_POOL },
	{ 0x080D9DF4, 0x080D9E00, XV_TABLE },
	{ 0x080D9E64, 0x080D9E68, XV_POOL },
	{ 0x080D9E68, 0x080D9E6C, XV_RAW },
	{ 0x080D9E7A, 0x080D9E7C, XV_RAW },
	{ 0x080D9E7C, 0x080D9E80, XV_POOL },
	{ 0x080D9E80, 0x080D9E84, XV_TABLE },
	{ 0x080D9EE2, 0x080D9EE4, XV_RAW },
	{ 0x080D9EE4, 0x080D9EE8, XV_POOL },
	{ 0x080D9F2A, 0x080D9F2C, XV_RAW },
	{ 0x080D9F2C, 0x080D9F3C, XV_POOL },
	{ 0x080D9F3C, 0x080D9F44, XV_RAW },
	{ 0x080D9F44, 0x080D9F4C, XV_POOL },
	{ 0x080D9F7A, 0x080D9F7C, XV_RAW },
	{ 0x080D9F7C, 0x080D9F80, XV_POOL },
	{ 0x080D9F80, 0x080D9F88, XV_POOL },
	{ 0x080D9F88, 0x080D9FA0, XV_RAW },
	{ 0x080DA232, 0x080DA234, XV_RAW },
	{ 0x080DA234, 0x080DA238, XV_POOL },
	{ 0x080DA238, 0x080DA244, XV_TABLE },
	{ 0x080DA2C4, 0x080DA2D0, XV_POOL },
	{ 0x080DA2D0, 0x080DA2D8, XV_RAW },
	{ 0x080DA2D8, 0x080DA2DC, XV_POOL },
	{ 0x080DA2DC, 0x080DA2E4, XV_RAW },
	{ 0x080DA300, 0x080DA304, XV_POOL },
	{ 0x080DA304, 0x080DA30C, XV_TABLE },
	{ 0x080DA38E, 0x080DA390, XV_RAW },
	{ 0x080DA390, 0x080DA394, XV_POOL },
	{ 0x080DA394, 0x080DA39C, XV_RAW },
	{ 0x080DA3F2, 0x080DA40A, XV_RAW },
	{ 0x080DA42C, 0x080DA430, XV_POOL },
	{ 0x080D9ADA, 0x080D9ADC, XV_RAW },
	{ 0x080D9ADC, 0x080D9AE0, XV_POOL },
	{ 0x080D9AE0, 0x080D9AEC, XV_TABLE },
	{ 0x080D9B4C, 0x080D9B58, XV_POOL },
	{ 0x080D9B74, 0x080D9B78, XV_POOL },
	{ 0x080D9B78, 0x080D9B80, XV_TABLE },
	{ 0x080D9BEA, 0x080D9BEC, XV_RAW },
	{ 0x080D9BEC, 0x080D9BF0, XV_POOL },
	{ 0x080D9C52, 0x080D9C54, XV_RAW },
	{ 0x080D9C54, 0x080D9C58, XV_POOL },
	{ 0x080D92E6, 0x080D92E8, XV_RAW },
	{ 0x080D92E8, 0x080D92EC, XV_POOL },
	{ 0x080D92EC, 0x080D92F8, XV_TABLE },
	{ 0x080D93BA, 0x080D93BC, XV_RAW },
	{ 0x080D93BC, 0x080D93C0, XV_POOL },
	{ 0x080D93C0, 0x080D93C8, XV_TABLE },
	{ 0x080D9466, 0x080D9468, XV_RAW },
	{ 0x080D9468, 0x080D946C, XV_POOL },
	{ 0x080D946C, 0x080D9470, XV_RAW },
	{ 0x080D9470, 0x080D9474, XV_POOL },
	{ 0x080D9474, 0x080D947C, XV_RAW },
	{ 0x080D947C, 0x080D9480, XV_POOL },
	{ 0x080D9492, 0x080D9494, XV_RAW },
	{ 0x080D9494, 0x080D9498, XV_POOL },
	{ 0x080D9498, 0x080D94A4, XV_TABLE },
	{ 0x080D9554, 0x080D9558, XV_POOL },
	{ 0x080D9558, 0x080D9560, XV_TABLE },
	{ 0x080D95C6, 0x080D95C8, XV_RAW },
	{ 0x080D95C8, 0x080D95CC, XV_POOL },
	{ 0x080DA876, 0x080DA878, XV_RAW },
	{ 0x080DA878, 0x080DA87C, XV_POOL },
	{ 0x080DA87C, 0x080DA888, XV_TABLE },
	{ 0x080DA930, 0x080DA934, XV_POOL },
	{ 0x080DA934, 0x080DA944, XV_RAW },
	{ 0x080DA944, 0x080DA948, XV_POOL },
	{ 0x080DA948, 0x080DA94C, XV_RAW },
	{ 0x080DA94C, 0x080DA950, XV_POOL },
	{ 0x080DA950, 0x080DA952, XV_RAW },
	{ 0x080DA9B8, 0x080DA9BC, XV_POOL },
	{ 0x080DA9BC, 0x080DA9C4, XV_TABLE },
	{ 0x080DAA4C, 0x080DAA54, XV_POOL },
	{ 0x080DAA54, 0x080DAA6C, XV_RAW },
	{ 0x080DAA8C, 0x080DAA90, XV_POOL },
	{ 0x080DA6C6, 0x080DA6C8, XV_RAW },
	{ 0x080DA6C8, 0x080DA6CC, XV_POOL },
	{ 0x080DA6CC, 0x080DA6D8, XV_TABLE },
	{ 0x080DA764, 0x080DA768, XV_POOL },
	{ 0x080DA7CE, 0x080DA7D0, XV_RAW },
	{ 0x080DA7D0, 0x080DA7D4, XV_POOL },
	{ 0x080DA7D4, 0x080DA7E0, XV_TABLE },
	{ 0x080DA85E, 0x080DA860, XV_RAW },
	{ 0x080DA860, 0x080DA864, XV_POOL },
	{ 0x080CD524, 0x080CD5F8, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
};
static const XvPair duo_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002F54, 0x08002F02 },   /* project:fireman, SAME */
	{ 0x08002F90, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FD0, 0x08002F7E },   /* map:bytes, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E74, 0x0800CE32 },   /* project:duo, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x08010F08, 0x080175B8 },   /* BN4's generic Navi state 4, its own state 4's tail: BN6's generic Navi state 4 (paralysed), AIMED (audited) */
	{ 0x08010FA6, 0x08017888 },   /* BN4's generic Navi state 1, its own state 1's tail: BN6's generic Navi state 1 (on to its first state), AIMED (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014620, 0x0801BDDE },   /* map:bytes, SAME */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x080C04E2, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm duo_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080C055E, THUMB_MOVS, 0, 0, 0xF, 0x11 },   /* CurAction 15 written */
	{ 0x080C05E8, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080C05F2, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080C0606, THUMB_MOVS, 0, 0, 0xD, 0xF },   /* CurAction 13 written */
	{ 0x080C062C, THUMB_MOVS, 0, 0, 0xE, 0x10 },   /* CurAction 14 written */
	{ 0x080C0636, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
	{ 0x080C064A, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 written */
	{ 0x080C0684, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C0884, THUMB_MOVS, 4, 0, 0x2, 0xE5 },   /* its effect: 0x2 in BN4, 0xe5 in BN6 (moved) */
	{ 0x080C0936, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C097C, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C09DC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C0AD4, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C0B26, THUMB_ADDS, 4, 0, 0x4C, 0xE9 },   /* its effect: 0x4c in BN4, 0xe9 in BN6 (moved) */
	{ 0x080C0B40, THUMB_MOVS, 0, 0, 0xA0, 0x33 },   /* its sound 0xa0: BN4's copied into BN6's empty slot 0x33, on its player 29 */
	{ 0x080C0BDC, THUMB_ADDS, 4, 0, 0x4D, 0xEA },   /* its effect: 0x4d in BN4, 0xea in BN6 (moved) */
	{ 0x080C0C12, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C0C8E, THUMB_CMP, 4, 0, 0x50, 0xDB },   /* its effect compared: 0x50 in BN4, 0xdb in BN6 */
	{ 0x080C0D08, THUMB_MOVS, 2, 0, 0x53, 0xEC },   /* its effect (r2 of 080C07E0): 0x53 in BN4, 0xec in BN6 (moved) */
	{ 0x080C0D7C, THUMB_MOVS, 2, 0, 0x54, 0xDF },   /* its effect (r2 of 080C07E0): 0x54 in BN4, 0xdf in BN6 (moved) */
	{ 0x080C0D94, THUMB_MOVS, 2, 0, 0x55, 0xDE },   /* its effect (r2 of 080C07E0): 0x55 in BN4, 0xde in BN6 (moved) */
	{ 0x080C0DA2, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C0F2A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C1156, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080CD6E4, THUMB_MOVS, 0, 0, 0x2, 0x28 },   /* its object's type 0x2: moved, the dispatch's 0x28 */
	{ 0x080D9300, THUMB_MOVS, 2, 0, 0x18, 0x58 },   /* its object's sprite: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D9394, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D9420, THUMB_MOVS, 0, 0, 0x5E, 0x2C },   /* its object's type 0x5e: moved, the dispatch's 0x2c */
	{ 0x080D9430, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D94B2, THUMB_MOVS, 2, 0, 0x18, 0x58 },   /* its object's sprite: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D952E, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D95AC, THUMB_MOVS, 0, 0, 0x5F, 0x2D },   /* its object's type 0x5f: moved, the dispatch's 0x2d */
	{ 0x080D95BC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9854, THUMB_MOVS, 2, 0, 0x18, 0x58 },   /* its object's sprite: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D9A4C, THUMB_MOVS, 0, 0, 0x61, 0x2E },   /* its object's type 0x61: moved, the dispatch's 0x2e */
	{ 0x080D9A5C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9B08, THUMB_MOVS, 2, 0, 0x18, 0x58 },   /* its object's sprite: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D9BA8, THUMB_MOVS, 4, 0, 0x51, 0xEB },   /* its effect: 0x51 in BN4, 0xeb in BN6 (moved) */
	{ 0x080D9BB6, THUMB_MOVS, 0, 0, 0xA2, 0x63 },   /* its sound 0xa2: BN4's copied into BN6's empty slot 0x63, on its player 30 */
	{ 0x080D9C14, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080D9C24, THUMB_MOVS, 0, 0, 0x62, 0x32 },   /* its object's type 0x62: moved, the dispatch's 0x32 */
	{ 0x080D9C34, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9C48, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9E14, THUMB_MOVS, 2, 0, 0x18, 0x58 },   /* its object's sprite: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D9E9E, THUMB_MOVS, 0, 0, 0x64, 0x46 },   /* its object's type 0x64: moved, the dispatch's 0x46 */
	{ 0x080D9EAE, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9ED8, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DA278, THUMB_MOVS, 2, 0, 0x18, 0x58 },   /* its object's sprite: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080DA2B6, THUMB_MOVS, 0, 0, 0x47, 0xE0 },   /* its sound 0x146 (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080DA2B8, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x146 (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080DA342, THUMB_MOVS, 4, 0, 0x6, 0x9F },   /* its effect: 0x6 in BN4, 0x9f in BN6 (moved) */
	{ 0x080DA3D6, THUMB_MOVS, 0, 0, 0x66, 0x47 },   /* its object's type 0x66: moved, the dispatch's 0x47 */
	{ 0x080DA3E6, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DA412, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DA6FC, THUMB_MOVS, 2, 0, 0x18, 0x58 },   /* its object's sprite: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080DA754, THUMB_MOVS, 0, 0, 0xA5, 0xD0 },   /* its sound 0xa5: BN4's copied into BN6's empty slot 0xd0, on its player 9 */
	{ 0x080DA786, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DA7B8, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080DA7BE, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080DA81A, THUMB_MOVS, 0, 0, 0x88, 0x32 },   /* its sound 0x88: BN4's copied into BN6's empty slot 0x32, on its player 9 */
	{ 0x080DA842, THUMB_MOVS, 0, 0, 0x68, 0x48 },   /* its object's type 0x68: moved, the dispatch's 0x48 */
	{ 0x080DA852, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DA8A2, THUMB_MOVS, 2, 0, 0x2C, 0x76 },   /* its object's sprite: list 4 0x2c in BN4, list 4 0x76 in BN6 (copied) */
	{ 0x080DA970, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DA9A2, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080DA9A8, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080DAA70, THUMB_MOVS, 0, 0, 0x69, 0x49 },   /* its object's type 0x69: moved, the dispatch's 0x49 */
	{ 0x080DAA80, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber duo_numbers[] = {
	{ 0x080C0D1C, 0x0B050002, 0x0B050002 },   /* a collision region's spawn word (Duo's state 14's, its ldr r4 at 0x080C0CBA, then bl 0x080CD7E2, object_spawnCollisionRegion, BN6's twin 0x080C6BDA): its region kind 2 as 0x0B180002 (BN6's own attacks, 16 words), +6 5 and +7 0x0B as 0x0B05FF01 (two of BN6's) */
	{ 0x080DA860, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
	{ 0x080DAA8C, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
};
static const XvPair duo_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x08005E18, 0x08006660 },   /* the cosine table (0x80 signed halfwords, BN6's the same 0x200 bytes): Duo's objects' circles (0x080D9EF6) */
	{ 0x08005D98, 0x080065E0 },   /* the sine table (0x80 signed halfwords, BN6's the same 0x200 bytes): Duo's objects' circles (0x080D9EF2, 0x080DAA30) */
};
static const XvByte duo_bytes[] = {
	{ 0x080CD5C9, 0x18, 0x58 },   /* its table's kind 41: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 */
	{ 0x080CD5F1, 0x18, 0x58 },   /* its table's kind 51: his own battle sprite, list 2 0x18 in BN4, 0x58 in BN6 */
	{ 0x080C0D30, 0x4E, 0xDD },   /* its effect of 080C07E0's table, entry 0: 0x4e in BN4, 0xdd in BN6 (moved) */
	{ 0x080C0D36, 0x4E, 0xDD },   /* its effect of 080C07E0's table, entry 1: 0x4e in BN4, 0xdd in BN6 (moved) */
	{ 0x080C0D3C, 0x4F, 0xDC },   /* its effect of 080C07E0's table, entry 2: 0x4f in BN4, 0xdc in BN6 (moved) */
	{ 0x080C0D42, 0x4F, 0xDC },   /* its effect of 080C07E0's table, entry 3: 0x4f in BN4, 0xdc in BN6 (moved) */
	{ 0x080C0D48, 0x50, 0xDB },   /* its effect of 080C07E0's table, entry 4: 0x50 in BN4, 0xdb in BN6 (moved) */
};
static const XvType duo_types[] = {
	{ 3, 0x28, XV_TYPE_MOVED, 0x02 },   /* BN4's third-kind 0x2, moved, the dispatch's 0x28 */
	{ 3, 0x2C, XV_TYPE_MOVED, 0x5E },   /* BN4's third-kind 0x5e, moved, the dispatch's 0x2c */
	{ 3, 0x2D, XV_TYPE_MOVED, 0x5F },   /* BN4's third-kind 0x5f, moved, the dispatch's 0x2d */
	{ 3, 0x2E, XV_TYPE_MOVED, 0x61 },   /* BN4's third-kind 0x61, moved, the dispatch's 0x2e */
	{ 3, 0x32, XV_TYPE_MOVED, 0x62 },   /* BN4's third-kind 0x62, moved, the dispatch's 0x32 */
	{ 3, 0x46, XV_TYPE_MOVED, 0x64 },   /* BN4's third-kind 0x64, moved, the dispatch's 0x46 */
	{ 3, 0x47, XV_TYPE_MOVED, 0x66 },   /* BN4's third-kind 0x66, moved, the dispatch's 0x47 */
	{ 3, 0x48, XV_TYPE_MOVED, 0x68 },   /* BN4's third-kind 0x68, moved, the dispatch's 0x48 */
	{ 3, 0x49, XV_TYPE_MOVED, 0x69 },   /* BN4's third-kind 0x69, moved, the dispatch's 0x49 */
};
static const XvRef duo_states[] = {
	BN6(0x08016381), OWN(0x080C0539), BN6(0x080170C5), BN6(0x080174FF), OWN(0x080C0549), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C0569), OWN(0x080C092D), OWN(0x080C0987), OWN(0x080C1107), OWN(0x080C0AE5), OWN(0x080C0DAD), OWN(0x080C0FF7), OWN(0x080C0F35), OWN(0x080C0C1D), OWN(0x080C0941),
};
static const XvSprite duo_sprites[] = {
	{ 2, 0x18, 2, 0x58, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 4, 0x2C, 4, 0x76, XN_BN4_ART + 0x0, 0x800 },
	{ 5, 0x02, 5, 0xB0, XN_BN4_ART + 0x800, 0x1300 },
	{ 5, 0x0A, 5, 0x9F, XN_BN4_ART + 0x1B00, 0xD00 },
};
static const XvId duo_effects[] = { { 0x02, 0xE5 }, { 0x06, 0x9F }, { 0x0F, 0x97 }, { 0x13, 0x92 }, { 0x4C, 0xE9 }, { 0x4D, 0xEA }, { 0x51, 0xEB }, { 0x53, 0xEC }, { 0x54, 0xDF }, { 0x55, 0xDE }, { 0x4E, 0xDD }, { 0x4F, 0xDC }, { 0x50, 0xDB } };
static const XvSong duo_songs[] = {
	{ 0x88, 0x32, XN_BN4_ART + 0x2800, 0x40 },   /* its sound 0x88, BN4's song copied */
	{ 0xA0, 0x33, XN_BN4_ART + 0x2840, 0x900 },   /* its sound 0xa0, BN4's song copied */
	{ 0xA2, 0x63, XN_BN4_ART + 0x3140, 0x22C0 },   /* its sound 0xa2, BN4's song copied */
	{ 0xA5, 0xD0, XN_BN4_ART + 0x5400, 0x40 },   /* its sound 0xa5, BN4's song copied */
	{ 0x146, 0xE0, XN_BN4_ART + 0x5440, 0x11C0 },   /* its sound 0x146, BN4's song copied */
	{ 0x151, 0x104, XN_BN4_ART + 0x6600, 0x21C0 },   /* its sound 0x151, BN4's song copied */
	{ 0x152, 0x117, XN_BN4_ART + 0x87C0, 0x19C0, 10 },   /* its sound 0x152, BN4's song copied, on BN6's player 10 */
	{ 0x153, 0x148, XN_BN4_ART + 0xA180, 0x14C0 },   /* its sound 0x153, BN4's song copied */
	{ 0x154, 0x150, XN_BN4_ART + 0xB640, 0x80 },   /* its sound 0x154, BN4's song copied */
	{ 0x155, 0x155, XN_BN4_ART + 0xB6C0, 0x80 },   /* its sound 0x155, BN4's song copied */
};
static const XvSoundCall duo_sound_calls[] = {
	{ 0x080C0AA0, 0x104 },   /* its sound 0x151 (movs and adds #0xff) at the pool's 0x104, past a byte */
	{ 0x080C0C50, 0x155 },   /* its sound 0x155 (movs and adds #0xff) at the pool's 0x155, past a byte */
	{ 0x080D936E, 0x148 },   /* its sound 0x153 (movs and adds #0xff) at the pool's 0x148, past a byte */
	{ 0x080D9E56, 0x150 },   /* its sound 0x154 (movs and adds #0xff) at the pool's 0x150, past a byte */
	{ 0x080DA8FE, 0x117 },   /* its sound 0x152 (movs and adds #0xff) at the pool's 0x117, past a byte */
};
static const XnInit duo_init = { NULL, 0, false, true, false, true, false, OWN(0x080C046D), 0x80 };   /* (at its spawn's end, its +0x11, its sprite, its update, its init's tail and its pushes) */


static const XNavi bn4_duo = {
	.code = {
		.name = "Duo (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x2A,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 72,
		.first_id = XN_BN4_FIRST_ID + 0x60,
		.home = XN_BN4_HOMES + 0xC000,
		.blocks = duo_blocks, .nblocks = (int)(sizeof duo_blocks / sizeof *duo_blocks),
		.data = duo_data, .ndata = (int)(sizeof duo_data / sizeof *duo_data),
		.calls = duo_calls, .ncalls = (int)(sizeof duo_calls / sizeof *duo_calls),
		.words = duo_words, .nwords = (int)(sizeof duo_words / sizeof *duo_words),
		.imms = duo_imms, .nimms = (int)(sizeof duo_imms / sizeof *duo_imms),
		.numbers = duo_numbers, .nnumbers = (int)(sizeof duo_numbers / sizeof *duo_numbers),
		.bytes = duo_bytes, .nbytes = (int)(sizeof duo_bytes / sizeof *duo_bytes),
		.types = duo_types, .ntypes = (int)(sizeof duo_types / sizeof *duo_types),
		.states = duo_states, .nstates = (int)(sizeof duo_states / sizeof *duo_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012308, .struct2 = 0x08012308,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xE0, 0xE1, 0xE2, 0xE3 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = false, .palette = 0, .flags = 0x01 },
		.sprites = duo_sprites, .nsprites = (int)(sizeof duo_sprites / sizeof *duo_sprites),
		.effects = duo_effects, .neffects = (int)(sizeof duo_effects / sizeof *duo_effects),
		.songs = duo_songs, .nsongs = (int)(sizeof duo_songs / sizeof *duo_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = duo_sound_calls, .nsound_calls = (int)(sizeof duo_sound_calls / sizeof *duo_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(XN_BN4_PRESTEP_BOSS_ENTRY), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x0A000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &duo_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's Bass (its type 0x36 there, its enemy ids 228-230), as Navi AI 61 with ids 0x3b4-0x3b6 ---- */

static const XvBlock bass_blocks[] = {
	{ 0x080C4694, 0x080C5920, XN_BN4_CODE + 0x18060, 0xEBFF5173u },
	{ 0x080CC3D8, 0x080CC624, XN_BN4_CODE + 0x192F0, 0xCFB85A08u },
	{ 0x080CD5F8, 0x080CD728, XN_BN4_CODE + 0x19540, 0x0069BF7Du },
	{ 0x080DBBEC, 0x080DBCA0, XN_BN4_CODE + 0x19670, 0x97A1EDA9u },
	{ 0x080DB7E8, 0x080DBBEC, XN_BN4_CODE + 0x19730, 0xAC9ACE9Du },
	{ 0x080DB6FC, 0x080DB7E8, XN_BN4_CODE + 0x19B40, 0xA590DBC5u },
	{ 0x080E4F5C, 0x080E503C, XN_BN4_CODE + 0x19C30, 0x12DCA5A7u },
	{ 0x080E6F94, 0x080E7134, XN_BN4_CODE + 0x19D10, 0x712DAF37u },
	{ 0x080E73DC, 0x080E74E0, XN_BN4_CODE + 0x19EB0, 0x83CDF90Fu },
	{ 0x080CD524, 0x080CD5F8, XN_BN4_CODE + 0x19FC0, 0x40F51A6Du },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x1A0A2, 0x793106FEu },
	{ 0x08014446, 0x0801447A, XN_BN4_CODE + 0x1A4B2, 0x6AADAE25u },
	{ 0x080B552A, 0x080B5594, XN_BN4_CODE + 0x1A4F2, 0x29597AFDu },
	{ 0x080B56A4, 0x080B56E4, XN_BN4_CODE + 0x1A560, 0x67EEC233u },
	{ 0x080CB0D0, 0x080CB0FC, XN_BN4_CODE + 0x1A5A0, 0x4481C637u },
};
static const XvData bass_data[] = {
	{ 0x080C4694, 0x080C46A6, XV_ZERO },
	{ 0x080C46A6, 0x080C46A8, XV_RAW },
	{ 0x080C46A8, 0x080C4722, XV_ZERO },
	{ 0x080C4730, 0x080C4746, XV_ZERO },
	{ 0x080C4746, 0x080C4748, XV_RAW },
	{ 0x080C4748, 0x080C4780, XV_ZERO },
	{ 0x080C47C2, 0x080C47C4, XV_RAW },
	{ 0x080C47C4, 0x080C47C8, XV_POOL },
	{ 0x080C47C8, 0x080C47D8, XV_TABLE },
	{ 0x080C47E6, 0x080C47E8, XV_RAW },
	{ 0x080C47E8, 0x080C47EC, XV_POOL },
	{ 0x080C47EC, 0x080C47F4, XV_TABLE },
	{ 0x080C48B2, 0x080C48B4, XV_RAW },
	{ 0x080C48B4, 0x080C48B8, XV_POOL },
	{ 0x080C48B8, 0x080C48C0, XV_RAW },
	{ 0x080C48C0, 0x080C48CC, XV_POOL },
	{ 0x080C4A3A, 0x080C4A3C, XV_RAW },
	{ 0x080C4A3C, 0x080C4A44, XV_POOL },
	{ 0x080C4A74, 0x080C4A78, XV_POOL },
	{ 0x080C4A78, 0x080C4A88, XV_POOL },
	{ 0x080C4A88, 0x080C4AB4, XV_RAW },
	{ 0x080C4B0C, 0x080C4B10, XV_POOL },
	{ 0x080C4B10, 0x080C4B20, XV_RAW },
	{ 0x080C4B20, 0x080C4B24, XV_POOL },
	{ 0x080C4B24, 0x080C4B34, XV_TABLE },
	{ 0x080C4B34, 0x080C4B38, XV_POOL },
	{ 0x080C4B38, 0x080C4B40, XV_RAW },
	{ 0x080C4B76, 0x080C4B78, XV_RAW },
	{ 0x080C4B78, 0x080C4B7C, XV_POOL },
	{ 0x080C4B7C, 0x080C4B88, XV_RAW },
	{ 0x080C4BA0, 0x080C4BAC, XV_POOL },
	{ 0x080C4CE6, 0x080C4CE8, XV_RAW },
	{ 0x080C4CE8, 0x080C4CEC, XV_POOL },
	{ 0x080C4CEC, 0x080C4CF4, XV_RAW },
	{ 0x080C4CF4, 0x080C4CF8, XV_POOL },
	{ 0x080C4D50, 0x080C4D58, XV_POOL },
	{ 0x080C4D58, 0x080C4D5C, XV_RAW },
	{ 0x080C4D5C, 0x080C4D60, XV_POOL },
	{ 0x080C4D60, 0x080C4D68, XV_RAW },
	{ 0x080C4D68, 0x080C4D6C, XV_POOL },
	{ 0x080C4D6C, 0x080C4D74, XV_RAW },
	{ 0x080C4E18, 0x080C4E1C, XV_POOL },
	{ 0x080C4E1C, 0x080C4E24, XV_RAW },
	{ 0x080C4E24, 0x080C4E28, XV_POOL },
	{ 0x080C4ECA, 0x080C4ECC, XV_RAW },
	{ 0x080C4ECC, 0x080C4ED0, XV_POOL },
	{ 0x080C4ED0, 0x080C4EDC, XV_TABLE },
	{ 0x080C4FBC, 0x080C4FC0, XV_POOL },
	{ 0x080C4FC0, 0x080C4FC4, XV_RAW },
	{ 0x080C4FC4, 0x080C4FD0, XV_POOL },
	{ 0x080C5010, 0x080C5014, XV_POOL },
	{ 0x080C5014, 0x080C502C, XV_RAW },
	{ 0x080C5050, 0x080C5054, XV_POOL },
	{ 0x080C5054, 0x080C5064, XV_TABLE },
	{ 0x080C50BC, 0x080C50C0, XV_POOL },
	{ 0x080C50C0, 0x080C50C4, XV_RAW },
	{ 0x080C5104, 0x080C5108, XV_POOL },
	{ 0x080C5108, 0x080C510C, XV_RAW },
	{ 0x080C5142, 0x080C5144, XV_RAW },
	{ 0x080C5144, 0x080C5148, XV_POOL },
	{ 0x080C5148, 0x080C5154, XV_TABLE },
	{ 0x080C520E, 0x080C5210, XV_RAW },
	{ 0x080C5210, 0x080C5214, XV_POOL },
	{ 0x080C5214, 0x080C5228, XV_TABLE },
	{ 0x080C52E6, 0x080C52E8, XV_RAW },
	{ 0x080C52E8, 0x080C52F4, XV_POOL },
	{ 0x080C52F4, 0x080C52F8, XV_RAW },
	{ 0x080C53CA, 0x080C53CC, XV_RAW },
	{ 0x080C53CC, 0x080C53D0, XV_POOL },
	{ 0x080C53D0, 0x080C53D8, XV_RAW },
	{ 0x080C53D8, 0x080C53DC, XV_POOL },
	{ 0x080C54E4, 0x080C54E8, XV_POOL },
	{ 0x080C54E8, 0x080C54EC, XV_RAW },
	{ 0x080C54EC, 0x080C54F8, XV_POOL },
	{ 0x080C5668, 0x080C566C, XV_POOL },
	{ 0x080C566C, 0x080C569C, XV_TABLE },
	{ 0x080C5914, 0x080C5920, XV_POOL },
	{ 0x080CC3E6, 0x080CC3E8, XV_RAW },
	{ 0x080CC3E8, 0x080CC3EC, XV_POOL },
	{ 0x080CC3EC, 0x080CC3F8, XV_TABLE },
	{ 0x080CC4C2, 0x080CC4C4, XV_RAW },
	{ 0x080CC4C4, 0x080CC4C8, XV_POOL },
	{ 0x080CC4C8, 0x080CC4D4, XV_TABLE },
	{ 0x080CC4FC, 0x080CC500, XV_POOL },
	{ 0x080CC500, 0x080CC50C, XV_POOL },
	{ 0x080CC50C, 0x080CC5B4, XV_RAW },
	{ 0x080CC614, 0x080CC624, XV_RAW },
	{ 0x080CD606, 0x080CD608, XV_RAW },
	{ 0x080CD608, 0x080CD60C, XV_POOL },
	{ 0x080CD60C, 0x080CD618, XV_TABLE },
	{ 0x080CD712, 0x080CD720, XV_RAW },
	{ 0x080CD720, 0x080CD728, XV_POOL },
	{ 0x080DBBFA, 0x080DBBFC, XV_RAW },
	{ 0x080DBBFC, 0x080DBC00, XV_POOL },
	{ 0x080DBC00, 0x080DBC0C, XV_TABLE },
	{ 0x080DB7FA, 0x080DB7FC, XV_RAW },
	{ 0x080DB7FC, 0x080DB800, XV_POOL },
	{ 0x080DB800, 0x080DB80C, XV_TABLE },
	{ 0x080DB8C8, 0x080DB8D0, XV_POOL },
	{ 0x080DB934, 0x080DB938, XV_POOL },
	{ 0x080DB938, 0x080DB948, XV_TABLE },
	{ 0x080DBA4C, 0x080DBA60, XV_RAW },
	{ 0x080DBB3C, 0x080DBB40, XV_POOL },
	{ 0x080DBB40, 0x080DBB4C, XV_RAW },
	{ 0x080DBB4C, 0x080DBB50, XV_POOL },
	{ 0x080DBB50, 0x080DBB60, XV_RAW },
	{ 0x080DBB60, 0x080DBB64, XV_POOL },
	{ 0x080DBB64, 0x080DBB70, XV_RAW },
	{ 0x080DBB70, 0x080DBB78, XV_POOL },
	{ 0x080DBB78, 0x080DBB84, XV_RAW },
	{ 0x080DBBBA, 0x080DBBBC, XV_RAW },
	{ 0x080DBBBC, 0x080DBBC4, XV_POOL },
	{ 0x080DBBE8, 0x080DBBEC, XV_POOL },
	{ 0x080DB70E, 0x080DB710, XV_RAW },
	{ 0x080DB710, 0x080DB714, XV_POOL },
	{ 0x080DB714, 0x080DB720, XV_TABLE },
	{ 0x080DB73A, 0x080DB73C, XV_RAW },
	{ 0x080DB73C, 0x080DB740, XV_POOL },
	{ 0x080DB740, 0x080DB742, XV_RAW },
	{ 0x080DB7B0, 0x080DB7B4, XV_POOL },
	{ 0x080DB7D2, 0x080DB7E8, XV_RAW },
	{ 0x080E4F6A, 0x080E4F6C, XV_RAW },
	{ 0x080E4F6C, 0x080E4F70, XV_POOL },
	{ 0x080E4F70, 0x080E4F7C, XV_TABLE },
	{ 0x080E6FA6, 0x080E6FA8, XV_RAW },
	{ 0x080E6FA8, 0x080E6FAC, XV_POOL },
	{ 0x080E6FAC, 0x080E6FB8, XV_TABLE },
	{ 0x080E7040, 0x080E7044, XV_POOL },
	{ 0x080E7044, 0x080E704C, XV_TABLE },
	{ 0x080E7100, 0x080E7134, XV_RAW },
	{ 0x080E73EE, 0x080E73F0, XV_RAW },
	{ 0x080E73F0, 0x080E73F4, XV_POOL },
	{ 0x080E73F4, 0x080E7400, XV_TABLE },
	{ 0x080E74DE, 0x080E74E0, XV_RAW },
	{ 0x080CD524, 0x080CD5F8, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080B557E, 0x080B5580, XV_ZERO },
	{ 0x080B5580, 0x080B5584, XV_POOL },
	{ 0x080B5584, 0x080B5594, XV_RAW },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
};
static const XvPair bass_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000918, 0x080008C0 },   /* map:bytes, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x080019C0, 0x0800139A },   /* map:calls, LAYOUT */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002DF8, 0x08002D8C },   /* map:bytes, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EAC, 0x08002E52 },   /* map:bytes, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002F54, 0x08002F02 },   /* project:fireman, SAME */
	{ 0x08002F90, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FD0, 0x08002F7E },   /* map:bytes, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x08002FF8, 0x08002FA6 },   /* map:bytes, SAME */
	{ 0x08003010, 0x08002FBE },   /* map:bytes, SAME */
	{ 0x08003058, 0x08003006 },   /* map:bytes, SAME */
	{ 0x080032B8, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x080078EC, 0x0800A03C },   /* project:fireman, DIFF (audited) */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08010D4C, 0x080170C4 },   /* BN4's generic Navi state 2, its own state 2's tail: BN6's generic Navi state 2 (deleted), AIMED (audited) */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012DCE, 0x0801A7CC },   /* BN4_BARRIER_SET: BN6_BARRIER_SET, the same work at BN6's places (its kind +6, its HP +0x16, its aura +0x17, its frames +0x1A, its mark +0x14), each kind given BN6's of its row, AIMED (audited) */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x08014620, 0x0801BDDE },   /* map:bytes, SAME */
	{ 0x08025048, 0x0810A952 },   /* BN4's event flag set (r0 << 8 | r1, its bit in the flags at r10's +0x48): Bass's deleted state sets BN4's flag 0x6F where a version past V1 is deleted (0x080C4792), a story flag of BN4's, which BN6's flags of that number are not; dropped, AIMED (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080C4730, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm bass_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080C482A, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
	{ 0x080C484A, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 written */
	{ 0x080C4894, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C48FA, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C4916, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080C4924, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C4954, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C4970, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080C498E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C4D48, THUMB_MOVS, 0, 0, 0x91, 0x32 },   /* its sound 0x91: BN4's copied into BN6's empty slot 0x32, on its player 9 */
	{ 0x080C4E6A, THUMB_LDRB, 0, 3, 0x4, 0x6 },   /* collision data +0x4 in BN4, +0x6 in BN6 */
	{ 0x080C4E70, THUMB_MOVS, 0, 0, 0x20, 0x16 },   /* his barrier's HP read (+0x20 in BN4, a u16 read by its low byte; BN6's u8 at +0x16) */
	{ 0x080C4E90, THUMB_MOVS, 0, 0, 0x4, 0x6 },   /* a barrier's kind: BN4's 4 (150, 0, 65535), BN6's 6 of the same row (BN6_BARRIER_KINDS) */
	{ 0x080C4E9E, THUMB_MOVS, 0, 0, 0x26, 0xD0 },   /* its sound 0x125 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080C4EA0, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x125 (movs and adds #0xff) at the pool's 0xd0 */
	{ 0x080C4EB2, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C4FB2, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C512A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C517C, THUMB_MOVS, 0, 0, 0x6, 0x63 },   /* its sound 0x105 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080C517E, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x105 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080C5296, THUMB_MOVS, 0, 0, 0x6, 0x63 },   /* its sound 0x105 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080C5298, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x105 (movs and adds #0xff) at the pool's 0x63 */
	{ 0x080C52DC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C5366, THUMB_MOVS, 0, 0, 0xFC, 0x35 },   /* its sound 0xfc: BN4's copied into BN6's empty slot 0x35, on its player 19 */
	{ 0x080C537A, THUMB_ADDS, 4, 0, 0x59, 0xD9 },   /* its effect: 0x59 in BN4, 0xd9 in BN6 (moved) */
	{ 0x080C541E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C5532, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080C556C, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C55F0, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080C5632, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C5712, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C5734, THUMB_CMP, 0, 0, 0x7, 0x9 },   /* its CurAction 7 compared */
	{ 0x080C5806, THUMB_CMP, 0, 0, 0x7, 0x9 },   /* its CurAction 7 compared */
	{ 0x080C58E4, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080CB0F4, THUMB_ADDS, 4, 0, 0x6D, 0xD8 },   /* its effect: 0x6d in BN4, 0xd8 in BN6 (moved) */
	{ 0x080CC464, THUMB_MOVS, 2, 0, 0x4, 0x0 },   /* its companion's mode 4 (its appear through BN4's tile buffer, unported) run as its mode 0 */
	{ 0x080CC5F8, THUMB_MOVS, 0, 0, 0x57, 0xE4 },   /* its companion's type 0x57 (the first kind): moved, the dispatch's 0xe4 */
	{ 0x080CD6E4, THUMB_MOVS, 0, 0, 0x2, 0x4B },   /* its object's type 0x2: moved, the dispatch's 0x4b */
	{ 0x080DB780, THUMB_ADDS, 4, 0, 0x57, 0xDA },   /* its effect: 0x57 in BN4, 0xda in BN6 (moved) */
	{ 0x080DB7A4, THUMB_MOVS, 0, 0, 0xBB, 0x33 },   /* its sound 0xbb: BN4's copied into BN6's empty slot 0x33, on its player 14 */
	{ 0x080DB7B8, THUMB_MOVS, 0, 0, 0x72, 0x4C },   /* its object's type 0x72: moved, the dispatch's 0x4c */
	{ 0x080DB7C8, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DB850, THUMB_MOVS, 2, 0, 0x19, 0x4D },   /* its object's sprite: his own battle sprite, list 2 0x19 in BN4, 0x4d in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080DB8BA, THUMB_MOVS, 0, 0, 0x57, 0xE0 },   /* its sound 0x156 (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080DB8BC, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x156 (movs and adds #0xff) at the pool's 0xe0 */
	{ 0x080DB8EA, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DBA30, THUMB_MOVS, 0, 0, 0x73, 0x4E },   /* its object's type 0x73: moved, the dispatch's 0x4e */
	{ 0x080DBA40, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DBC7A, THUMB_MOVS, 0, 0, 0x74, 0x50 },   /* its object's type 0x74: moved, the dispatch's 0x50 */
	{ 0x080E5024, THUMB_MOVS, 0, 0, 0x28, 0xEA },   /* its object's type 0x28: moved, the dispatch's 0xea */
	{ 0x080E6FC2, THUMB_MOVS, 2, 0, 0x19, 0x4D },   /* its object's sprite: his own battle sprite, list 2 0x19 in BN4, 0x4d in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080E70DA, THUMB_MOVS, 0, 0, 0x47, 0xEB },   /* its object's type 0x47: moved, the dispatch's 0xeb */
	{ 0x080E7406, THUMB_MOVS, 2, 0, 0x19, 0x4D },   /* its object's sprite: his own battle sprite, list 2 0x19 in BN4, 0x4d in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080E74B8, THUMB_MOVS, 0, 0, 0x4B, 0xEC },   /* its object's type 0x4b: moved, the dispatch's 0xec */
};
static const XvNumber bass_numbers[] = {
	{ 0x080C4BA8, 0x08000020, 0x08000020 },   /* a panel's flags its free panel pick refuses (r3 to the panel's flags, 0x08009A86, BN6's 0x0800C8F8: Bass's 0x080C4B94): the side bit 0x20 (BN4's panel flags made as BN6's, its side << 5, BN4_PANEL_UPDATE_FLAGS) and 0x08000000, an occupant's bit of 0x0B800000 above, which BN6's own code names */
	{ 0x080C591C, 0x07800000, 0x07800000 },   /* a panel's flags ColdMan's steps may not find (r3 of object_checkPanelParameters, 0x08009EAC, BN6's 0x0800CC86 the same body, at 0x080C9D7C; and of 0x08009FC4, BN6's 0x0800CE64, at 0x080C9DCA): 0x03800000's bits and the enemy's alliance 0x04000000 (CirKill's 0x04080080); BN6's own code names the same mask (0x080BF7C4, r3 of a panel search) */
	{ 0x080DB7B0, 0x0A050001, 0x0A050001 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4: +4 its region kind 1, +5 its hit kind 0, +6 and +7 the collision set-up's 5 and 0x0A), the form of 0x0A050A01 with no hit kind; BN6's ROM holds the word too (0x080D817C). Bass's third kind 0x72 (0x080DB7B0) */
};
static const XvPair bass_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
	{ 0x0801056F, 0x08016C9D },   /* project:project:searchman, SAME */
};
static const XvByte bass_bytes[] = {
	{ 0x080CD59D, 0x19, 0x4D },   /* its table's kind 30: his own battle sprite, list 2 0x19 in BN4, 0x4d in BN6 */
	{ 0x080CD5C5, 0x19, 0x4D },   /* its table's kind 40: his own battle sprite, list 2 0x19 in BN4, 0x4d in BN6 */
	{ 0x080C4D5A, 0x5B, 0xD7 },   /* its effect by version 0: 0x5b in BN4, 0xd7 in BN6 (moved) */
	{ 0x080C4D5B, 0x5C, 0xD6 },   /* its effect by version 1: 0x5c in BN4, 0xd6 in BN6 (moved) */
};
static const XvType bass_types[] = {
	{ 3, 0x4B, XV_TYPE_MOVED, 0x02 },   /* BN4's third-kind 0x2, moved, the dispatch's 0x4b */
	{ 3, 0x4C, XV_TYPE_MOVED, 0x72 },   /* BN4's third-kind 0x72, moved, the dispatch's 0x4c */
	{ 3, 0x4E, XV_TYPE_MOVED, 0x73 },   /* BN4's third-kind 0x73, moved, the dispatch's 0x4e */
	{ 3, 0x50, XV_TYPE_MOVED, 0x74 },   /* BN4's third-kind 0x74, moved, the dispatch's 0x50 */
	{ 4, 0xEA, XV_TYPE_MOVED, 0x28 },   /* BN4's fourth-kind 0x28, moved, the dispatch's 0xea */
	{ 4, 0xEB, XV_TYPE_MOVED, 0x47 },   /* BN4's fourth-kind 0x47, moved, the dispatch's 0xeb */
	{ 4, 0xEC, XV_TYPE_MOVED, 0x4B },   /* BN4's fourth-kind 0x4b, moved, the dispatch's 0xec */
	{ 1, 0xE4, XV_TYPE_MOVED, 0x57 },   /* BN4's first-kind 0x57, moved, the dispatch's 0xe4 */
};
static const XvRef bass_states[] = {
	BN6(0x08016381), BN6(0x08017889), OWN(0x080C4781), OWN(0x080C479D), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C47B1), OWN(0x080C4EA9), OWN(0x080C4EBD), OWN(0x080C5043), OWN(0x080C5135), OWN(0x080C51FD), OWN(0x080C5657),
};
static const XvSprite bass_sprites[] = {
	{ 2, 0x19, 2, 0x4D, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 5, 0x05, 5, 0x9E, XN_BN4_ART + 0x0, 0x5500 },
};
static const XvId bass_effects[] = { { 0x13, 0x92 }, { 0x57, 0xDA }, { 0x59, 0xD9 }, { 0x6D, 0xD8 }, { 0x5B, 0xD7 }, { 0x5C, 0xD6 } };
static const XvSong bass_songs[] = {
	{ 0x91, 0x32, XN_BN4_ART + 0x5500, 0x40 },   /* its sound 0x91, BN4's song copied */
	{ 0xBB, 0x33, XN_BN4_ART + 0x5540, 0x900 },   /* its sound 0xbb, BN4's song copied */
	{ 0x105, 0x63, XN_BN4_ART + 0x5E40, 0x1480 },   /* its sound 0x105, BN4's song copied */
	{ 0x125, 0xD0, XN_BN4_ART + 0x72C0, 0x1580 },   /* its sound 0x125, BN4's song copied */
	{ 0x156, 0xE0, XN_BN4_ART + 0x8840, 0xF80 },   /* its sound 0x156, BN4's song copied */
};
static const XnSpawn bass_spawns[] = {
	{ OWN(0x080CC5F5), 0xE004D08, 0x00000000, 0x00, 0x00, 0x00, 0x7C },   /* 080C471C: its first-kind 0x57, BN4 r4 0xe001908 */
};
static const XnInit bass_init = { bass_spawns, 1, false, true, false, true, false, OWN(0x080C4723), 0x00 };   /* (at its spawn's end, its +0x11, its sprite, its update, its init's tail and its pushes) */


static const XNavi bn4_bass = {
	.code = {
		.name = "Bass (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x36,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 61,
		.first_id = XN_BN4_FIRST_ID + 0x34,
		.home = XN_BN4_HOMES + 0x6800,
		.blocks = bass_blocks, .nblocks = (int)(sizeof bass_blocks / sizeof *bass_blocks),
		.data = bass_data, .ndata = (int)(sizeof bass_data / sizeof *bass_data),
		.calls = bass_calls, .ncalls = (int)(sizeof bass_calls / sizeof *bass_calls),
		.words = bass_words, .nwords = (int)(sizeof bass_words / sizeof *bass_words),
		.imms = bass_imms, .nimms = (int)(sizeof bass_imms / sizeof *bass_imms),
		.numbers = bass_numbers, .nnumbers = (int)(sizeof bass_numbers / sizeof *bass_numbers),
		.bytes = bass_bytes, .nbytes = (int)(sizeof bass_bytes / sizeof *bass_bytes),
		.types = bass_types, .ntypes = (int)(sizeof bass_types / sizeof *bass_types),
		.states = bass_states, .nstates = (int)(sizeof bass_states / sizeof *bass_states),
		.hooks = { OWN(0x080C4E4F), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },   /* (its post hook its update's call after its state runner) */
		.struct1 = 0x08012338, .struct2 = 0x08012338,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xE4, 0xE5, 0xE6 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x04 },
		.sprites = bass_sprites, .nsprites = (int)(sizeof bass_sprites / sizeof *bass_sprites),
		.effects = bass_effects, .neffects = (int)(sizeof bass_effects / sizeof *bass_effects),
		.songs = bass_songs, .nsongs = (int)(sizeof bass_songs / sizeof *bass_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
	},
	.versions = 3,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x07090900,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &bass_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's KendoMan (its type 0x2d there, its enemy ids 212-215), as Navi AI 69 with ids 0x3d4-0x3d7 ---- */

static const XvBlock kendoman_blocks[] = {
	{ 0x080C1B54, 0x080C2790, XN_BN4_CODE + 0x1A5D0, 0xD407A85Au },
	{ 0x080DE994, 0x080DEB70, XN_BN4_CODE + 0x1B210, 0x23565622u },
	{ 0x080CD5F8, 0x080CD728, XN_BN4_CODE + 0x1B3F0, 0x0069BF7Du },
	{ 0x080E4F5C, 0x080E503C, XN_BN4_CODE + 0x1B520, 0x12DCA5A7u },
	{ 0x080E8D14, 0x080E8E7C, XN_BN4_CODE + 0x1B600, 0xA4B9C9E4u },
	{ 0x080E8E7C, 0x080E8FA0, XN_BN4_CODE + 0x1B770, 0xA9C9FE87u },
	{ 0x080CD524, 0x080CD5F8, XN_BN4_CODE + 0x1B8A0, 0x40F51A6Du },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x1B982, 0x793106FEu },
	{ 0x080B56A4, 0x080B56E4, XN_BN4_CODE + 0x1BD90, 0x67EEC233u },
	{ 0x080B5770, 0x080B5780, XN_BN4_CODE + 0x1BDD0, 0xC2DB57B3u },
};
static const XvData kendoman_data[] = {
	{ 0x080C1B54, 0x080C1B66, XV_ZERO },
	{ 0x080C1B66, 0x080C1B68, XV_RAW },
	{ 0x080C1B68, 0x080C1C1C, XV_ZERO },
	{ 0x080C1C68, 0x080C1C6C, XV_POOL },
	{ 0x080C1C6C, 0x080C1C70, XV_TABLE },
	{ 0x080C1C7E, 0x080C1C80, XV_RAW },
	{ 0x080C1C80, 0x080C1C84, XV_POOL },
	{ 0x080C1C84, 0x080C1C8C, XV_TABLE },
	{ 0x080C1D18, 0x080C1D1C, XV_POOL },
	{ 0x080C1D9A, 0x080C1D9C, XV_RAW },
	{ 0x080C1D9C, 0x080C1DB0, XV_POOL },
	{ 0x080C1DB0, 0x080C1DC8, XV_RAW },
	{ 0x080C1DDE, 0x080C1DEA, XV_RAW },
	{ 0x080C1E3E, 0x080C1E40, XV_RAW },
	{ 0x080C1E40, 0x080C1E50, XV_POOL },
	{ 0x080C1E50, 0x080C1E60, XV_RAW },
	{ 0x080C1EBA, 0x080C1EBC, XV_RAW },
	{ 0x080C1EBC, 0x080C1ECC, XV_POOL },
	{ 0x080C1ECC, 0x080C1EDC, XV_RAW },
	{ 0x080C1EDC, 0x080C1EF0, XV_POOL },
	{ 0x080C1F12, 0x080C1F14, XV_RAW },
	{ 0x080C1F14, 0x080C1F18, XV_POOL },
	{ 0x080C1F18, 0x080C1F24, XV_TABLE },
	{ 0x080C1FF0, 0x080C1FF4, XV_POOL },
	{ 0x080C1FF4, 0x080C1FF8, XV_RAW },
	{ 0x080C2006, 0x080C2008, XV_RAW },
	{ 0x080C2008, 0x080C200C, XV_POOL },
	{ 0x080C200C, 0x080C2014, XV_TABLE },
	{ 0x080C2068, 0x080C2070, XV_POOL },
	{ 0x080C20F6, 0x080C20F8, XV_RAW },
	{ 0x080C20F8, 0x080C2100, XV_POOL },
	{ 0x080C210E, 0x080C2110, XV_RAW },
	{ 0x080C2110, 0x080C2114, XV_POOL },
	{ 0x080C2114, 0x080C2124, XV_TABLE },
	{ 0x080C219A, 0x080C219C, XV_RAW },
	{ 0x080C219C, 0x080C21A0, XV_POOL },
	{ 0x080C220A, 0x080C220C, XV_RAW },
	{ 0x080C220C, 0x080C2214, XV_POOL },
	{ 0x080C228A, 0x080C228C, XV_RAW },
	{ 0x080C228C, 0x080C2294, XV_POOL },
	{ 0x080C2294, 0x080C2298, XV_RAW },
	{ 0x080C22EC, 0x080C22F0, XV_POOL },
	{ 0x080C22F0, 0x080C22F8, XV_TABLE },
	{ 0x080C237A, 0x080C237C, XV_RAW },
	{ 0x080C237C, 0x080C2384, XV_POOL },
	{ 0x080C2384, 0x080C2388, XV_RAW },
	{ 0x080C2388, 0x080C238C, XV_POOL },
	{ 0x080C23B8, 0x080C23BC, XV_POOL },
	{ 0x080C23BC, 0x080C23C4, XV_TABLE },
	{ 0x080C246C, 0x080C2470, XV_POOL },
	{ 0x080C24C2, 0x080C24C4, XV_RAW },
	{ 0x080C24C4, 0x080C24C8, XV_POOL },
	{ 0x080C24C8, 0x080C24E0, XV_TABLE },
	{ 0x080C2588, 0x080C258C, XV_POOL },
	{ 0x080C258C, 0x080C2590, XV_RAW },
	{ 0x080C2590, 0x080C2594, XV_POOL },
	{ 0x080C2594, 0x080C2598, XV_RAW },
	{ 0x080C25AA, 0x080C25AC, XV_RAW },
	{ 0x080C25AC, 0x080C25B0, XV_POOL },
	{ 0x080C25B0, 0x080C25BC, XV_TABLE },
	{ 0x080C2610, 0x080C2618, XV_POOL },
	{ 0x080C2618, 0x080C261C, XV_RAW },
	{ 0x080C277E, 0x080C2780, XV_RAW },
	{ 0x080C2780, 0x080C2788, XV_POOL },
	{ 0x080C2788, 0x080C278C, XV_RAW },
	{ 0x080C278C, 0x080C2790, XV_POOL },
	{ 0x080DE9A6, 0x080DE9A8, XV_RAW },
	{ 0x080DE9A8, 0x080DE9AC, XV_POOL },
	{ 0x080DE9AC, 0x080DE9B8, XV_TABLE },
	{ 0x080DEA74, 0x080DEA78, XV_POOL },
	{ 0x080DEA78, 0x080DEA80, XV_TABLE },
	{ 0x080DEAFC, 0x080DEB00, XV_POOL },
	{ 0x080DEB66, 0x080DEB68, XV_RAW },
	{ 0x080DEB68, 0x080DEB70, XV_POOL },
	{ 0x080CD606, 0x080CD608, XV_RAW },
	{ 0x080CD608, 0x080CD60C, XV_POOL },
	{ 0x080CD60C, 0x080CD618, XV_TABLE },
	{ 0x080CD712, 0x080CD720, XV_RAW },
	{ 0x080CD720, 0x080CD728, XV_POOL },
	{ 0x080E4F6A, 0x080E4F6C, XV_RAW },
	{ 0x080E4F6C, 0x080E4F70, XV_POOL },
	{ 0x080E4F70, 0x080E4F7C, XV_TABLE },
	{ 0x080E8D22, 0x080E8D24, XV_RAW },
	{ 0x080E8D24, 0x080E8D28, XV_POOL },
	{ 0x080E8D28, 0x080E8D34, XV_TABLE },
	{ 0x080E8D50, 0x080E8D54, XV_POOL },
	{ 0x080E8D54, 0x080E8D64, XV_TABLE },
	{ 0x080E8DDA, 0x080E8DDC, XV_RAW },
	{ 0x080E8DDC, 0x080E8DE0, XV_POOL },
	{ 0x080E8E2E, 0x080E8E30, XV_RAW },
	{ 0x080E8E30, 0x080E8E34, XV_POOL },
	{ 0x080E8E8A, 0x080E8E8C, XV_RAW },
	{ 0x080E8E8C, 0x080E8E90, XV_POOL },
	{ 0x080E8E90, 0x080E8E9C, XV_TABLE },
	{ 0x080E8F9E, 0x080E8FA0, XV_RAW },
	{ 0x080CD524, 0x080CD5F8, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
};
static const XvPair kendoman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EAC, 0x08002E52 },   /* map:bytes, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FD0, 0x08002F7E },   /* map:bytes, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08005AFC, 0x08006270 },   /* map:bytes, SAME */
	{ 0x08005B7C, 0x080062F8 },   /* map:calls+bytes, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A74, 0x0800A2D8 },   /* map:bytes, SAME */
	{ 0x08007A80, 0x0800A2E4 },   /* map:bytes, SAME */
	{ 0x08007EFA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800C1D6, 0x08010300 },   /* project:project:kendoman, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x0800F902, 0x08015E46 },   /* project:research, SAME */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
	{ 0x08010FAE, 0x080178B6 },   /* BN4's generic Navi state 5, its own state 5's tail: BN6's generic Navi state 5 (dragged), AIMED (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x08016440, XN_BN4_BANNER_UP },   /* BN4's test of side 0's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x08016454, XN_BN4_BANNER_SHOW0 },   /* BN4's chip-name banner of side 0 (r0 the id): the banner shim, BN6's dispatch 0x0801E792 with r0 0x4C and r3 the id */
	{ 0x080164A4, XN_BN4_BANNER_UP },   /* BN4's test of side 1's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x080164B4, XN_BN4_BANNER_SHOW1 },   /* BN4's chip-name banner of side 1 (r0 the id, r3 0): the banner shim, BN6's dispatch 0x0801E792 with r0 0x50 and r3 the id */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm kendoman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080C1C94, THUMB_LDRB, 1, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080C1C9A, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080C1CAE, THUMB_MOVS, 0, 0, 0xD, 0xF },   /* CurAction 13 written */
	{ 0x080C1CDA, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 written */
	{ 0x080C1CEE, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
	{ 0x080C1D02, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080C1D6E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C1D7C, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080C1EFA, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C1F52, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080C1F66, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C1F86, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080C1FC0, THUMB_CMP, 0, 0, 0xD, 0xF },   /* its CurAction 13 compared */
	{ 0x080C1FD4, THUMB_CMP, 0, 0, 0xD, 0xF },   /* its CurAction 13 compared */
	{ 0x080C1FE6, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C205E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C20C6, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C20DC, THUMB_MOVS, 1, 0, 0xD, 0x55 },   /* his own battle sprite packed into a spawn's r4, list 2 0xd in BN4, 0x55 in BN6 (KendoMan's afterimage (the fourth kind's 0x28, spawned by 0x080C20D0: r4 his side, his animation, his sprite's number and list 2's offset, a byte each)) */
	{ 0x080C213A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C217C, THUMB_MOVS, 0, 0, 0xBE, 0xD0 },   /* its sound 0xbe: BN4's copied into BN6's empty slot 0xd0, on its player 9 */
	{ 0x080C2190, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C2200, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C22C0, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080C22D0, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C234E, THUMB_ADDS, 4, 0, 0x17, 0xE3 },   /* its effect: 0x17 in BN4, 0xe3 in BN6 (moved; KendoMan's slash's effect (his state 11, 0x080C2340-0x080C2362): r4 0x20000 ORed with his side << 8, then the id added) */
	{ 0x080C236A, THUMB_MOVS, 0, 0, 0x8E, 0x33 },   /* its sound 0x8e: BN4's copied into BN6's empty slot 0x33, on its player 9 */
	{ 0x080C23A0, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C23DA, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C23F2, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C242C, THUMB_STRB, 0, 3, 0x5, 0x7 },   /* collision data +0x5 in BN4, +0x7 in BN6 */
	{ 0x080C2460, THUMB_MOVS, 0, 0, 0x88, 0x32 },   /* its sound 0x88: BN4's copied into BN6's empty slot 0x32, on its player 9 */
	{ 0x080C24F2, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C2522, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C2558, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080C267E, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C272C, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080CD6E4, THUMB_MOVS, 0, 0, 0x2, 0x52 },   /* its object's type 0x2: moved, the dispatch's 0x52 */
	{ 0x080DE9C4, THUMB_MOVS, 2, 0, 0xD, 0x55 },   /* its object's sprite: his own battle sprite, list 2 0xd in BN4, 0x55 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080DEA52, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DEA8C, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080DEA92, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080DEB28, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080DEB44, THUMB_MOVS, 0, 0, 0x8B, 0x53 },   /* its object's type 0x8b: moved, the dispatch's 0x53 */
	{ 0x080DEB54, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E5024, THUMB_MOVS, 0, 0, 0x28, 0xED },   /* its object's type 0x28: moved, the dispatch's 0xed */
	{ 0x080E8E06, THUMB_MOVS, 0, 0, 0xAA, 0x63 },   /* its sound 0xaa: BN4's copied into BN6's empty slot 0x63, on its player 29 */
	{ 0x080E8E0C, THUMB_MOVS, 0, 0, 0x32, 0x33 },   /* its wait before a fade down that meets its end, a frame longer as BN4's fade runs (KendoMan's banner attack (the fourth kind's 0x61, moved): its wait of 0x32 frames after his statues set out (0x080E8E0C-0x080E8E1C), then its fade 0x38 (0x080E8E3C) down from the 0x40 its fade 0x3C left (0x080E8D6C) by 4 to 0, which meets its end, then the stop's end and its own (0x080E8E56); kendoman_v1 at t797 its statues in play a fight frame longer in BN6 before) */
	{ 0x080E8E68, THUMB_MOVS, 0, 0, 0x61, 0xEE },   /* its object's type 0x61: moved, the dispatch's 0xee */
	{ 0x080E8EAE, THUMB_MOVS, 2, 0, 0xD, 0x55 },   /* its object's sprite: his own battle sprite, list 2 0xd in BN4, 0x55 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080E8F6A, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080E8F7E, THUMB_MOVS, 0, 0, 0x62, 0xEF },   /* its object's type 0x62: moved, the dispatch's 0xef */
};
static const XvNumber kendoman_numbers[] = {
	{ 0x080C1D18, 0x08000000, 0x08000000 },   /* the flags its hits left it, tested for one bit (SparkMan's object, 0x080D16E8-0x080D16EC: its collision data's +0x54, BN6's +0x70): a bit of 0x0A800000 below, a word of both games' collision masks' tables alike */
	{ 0x080C1EE8, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080C228C, 0x04050001, 0x04050001 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, Roll's MegaMan's state 44 at 0x080EF9EC, as 0x04050301): its bytes as 0x04050301's, its third byte 0 */
	{ 0x080C237C, 0x0405FF04, 0x0405FF04 },   /* a collision region's spawn word (KendoMan's slash at 0x080C2334, r4 of 0x080CD7E2: BN6's 0x080C6BDA), the form of 0x0405FF01 */
	{ 0x080C2780, 0x04050501, 0x04050501 },   /* a collision region's spawn word (KendoMan's slashes, 0x080C276E and his third kind 0x8B's 0x080DEADA, r4 of 0x080CD7E2: BN6's 0x080C6BDA), the form of 0x04050301 */
	{ 0x080C278C, 0x00000127, 0x000000E0 },   /* its sound 0x127 (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0xe0, on its player 9 */
	{ 0x080DEAFC, 0x04050501, 0x04050501 },   /* a collision region's spawn word (KendoMan's slashes, 0x080C276E and his third kind 0x8B's 0x080DEADA, r4 of 0x080CD7E2: BN6's 0x080C6BDA), the form of 0x04050301 */
	{ 0x080DEB68, 0x08800000, 0x08800000 },   /* the hits word's bits KendoMan's third kind 0x8B tests (0x080DEA54, its collision's +0x54, BN6's +0x70): the attackers' alliance words ORed in by both games' hit passes, as 0x08000000 (SparkMan's) and 0x0C000000 */
	{ 0x080DEB6C, 0x00000127, 0x000000E0 },   /* its sound 0x127 (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0xe0, on its player 9 */
	{ 0x080E8DDC, 0x0000017B, 0x000002EA },   /* its attack's name, BN4's chip 379, at BN6's id 746 (xreg4_names: a name alone) */
};
static const XvPair kendoman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte kendoman_bytes[] = {
	{ 0x080CD5D9, 0x0D, 0x55 },   /* its table's kind 45: his own battle sprite, list 2 0xd in BN4, 0x55 in BN6 */
};
static const XvType kendoman_types[] = {
	{ 3, 0x52, XV_TYPE_MOVED, 0x02 },   /* BN4's third-kind 0x2, moved, the dispatch's 0x52 */
	{ 3, 0x53, XV_TYPE_MOVED, 0x8B },   /* BN4's third-kind 0x8b, moved, the dispatch's 0x53 */
	{ 4, 0xED, XV_TYPE_MOVED, 0x28 },   /* BN4's fourth-kind 0x28, moved, the dispatch's 0xed */
	{ 4, 0xEE, XV_TYPE_MOVED, 0x61 },   /* BN4's fourth-kind 0x61, moved, the dispatch's 0xee */
	{ 4, 0xEF, XV_TYPE_MOVED, 0x62 },   /* BN4's fourth-kind 0x62, moved, the dispatch's 0xef */
};
static const XvRef kendoman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), OWN(0x080C1C1D), BN6(0x080175B9), OWN(0x080C1C35), BN6(0x08017689), BN6(0x08017769), OWN(0x080C1C57), OWN(0x080C1EF1), OWN(0x080C1F05), OWN(0x080C2101), OWN(0x080C1FF9), OWN(0x080C22DF), OWN(0x080C23AB), OWN(0x080C24B5),
};
static const XvSprite kendoman_sprites[] = {
	{ 2, 0x0D, 2, 0x55, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 3, 0x14, 4, 0xEE, XN_BN4_ART + 0x0, 0x2500 },
};
static const XvId kendoman_effects[] = { { 0x0F, 0x97 }, { 0x13, 0x92 }, { 0x14, 0x93 }, { 0x17, 0xE3 } };
static const XvSong kendoman_songs[] = {
	{ 0x88, 0x32, XN_BN4_ART + 0x2500, 0x40 },   /* its sound 0x88, BN4's song copied */
	{ 0x8E, 0x33, XN_BN4_ART + 0x2540, 0x80 },   /* its sound 0x8e, BN4's song copied */
	{ 0xAA, 0x63, XN_BN4_ART + 0x25C0, 0x11C0 },   /* its sound 0xaa, BN4's song copied */
	{ 0xBE, 0xD0, XN_BN4_ART + 0x3780, 0x40 },   /* its sound 0xbe, BN4's song copied */
	{ 0x127, 0xE0, XN_BN4_ART + 0x37C0, 0x80 },   /* its sound 0x127, BN4's song copied */
};
static const XvSoundCall kendoman_sound_calls[] = {
	{ 0x080C2710, 0xE0 },   /* its sound 0x127 (ldr r0 of a pool word) at the pool's 0xe0 */
	{ 0x080DEAEE, 0xE0 },   /* its sound 0x127 (ldr r0 of a pool word) at the pool's 0xe0 */
};
static const XnInit kendoman_init = { NULL, 0, false, true, false, true };   /* (at its spawn's end, its +0x11, its sprite, its update) */


static const XNavi bn4_kendoman = {
	.code = {
		.name = "KendoMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x2D,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 69,
		.first_id = XN_BN4_FIRST_ID + 0x54,
		.home = XN_BN4_HOMES + 0xA800,
		.blocks = kendoman_blocks, .nblocks = (int)(sizeof kendoman_blocks / sizeof *kendoman_blocks),
		.data = kendoman_data, .ndata = (int)(sizeof kendoman_data / sizeof *kendoman_data),
		.calls = kendoman_calls, .ncalls = (int)(sizeof kendoman_calls / sizeof *kendoman_calls),
		.words = kendoman_words, .nwords = (int)(sizeof kendoman_words / sizeof *kendoman_words),
		.imms = kendoman_imms, .nimms = (int)(sizeof kendoman_imms / sizeof *kendoman_imms),
		.numbers = kendoman_numbers, .nnumbers = (int)(sizeof kendoman_numbers / sizeof *kendoman_numbers),
		.bytes = kendoman_bytes, .nbytes = (int)(sizeof kendoman_bytes / sizeof *kendoman_bytes),
		.types = kendoman_types, .ntypes = (int)(sizeof kendoman_types / sizeof *kendoman_types),
		.states = kendoman_states, .nstates = (int)(sizeof kendoman_states / sizeof *kendoman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x08012278, .struct2 = 0x08012278,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xD4, 0xD5, 0xD6, 0xD7 },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x00 },
		.sprites = kendoman_sprites, .nsprites = (int)(sizeof kendoman_sprites / sizeof *kendoman_sprites),
		.effects = kendoman_effects, .neffects = (int)(sizeof kendoman_effects / sizeof *kendoman_effects),
		.songs = kendoman_songs, .nsongs = (int)(sizeof kendoman_songs / sizeof *kendoman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = kendoman_sound_calls, .nsound_calls = (int)(sizeof kendoman_sound_calls / sizeof *kendoman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x03000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &kendoman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
};
/* ---- BN4's VideoMan (its type 0x2f there, its enemy ids 216-219), as Navi AI 70 with ids 0x3d8-0x3db ---- */

static const XvBlock videoman_blocks[] = {
	{ 0x080C2A9C, 0x080C3234, XN_BN4_CODE + 0x1BDE0, 0xE843EB00u },
	{ 0x080D8CB4, 0x080D8EFC, XN_BN4_CODE + 0x1C580, 0xDC62EC40u },
	{ 0x080CD5F8, 0x080CD728, XN_BN4_CODE + 0x1C7D0, 0x0069BF7Du },
	{ 0x080DE2D0, 0x080DE614, XN_BN4_CODE + 0x1C900, 0x7C863B39u },
	{ 0x080CE088, 0x080CE2D8, XN_BN4_CODE + 0x1CC50, 0x44F4C626u },
	{ 0x080CE4D0, 0x080CE6E0, XN_BN4_CODE + 0x1CEA0, 0x842E9CE2u },
	{ 0x080CF300, 0x080CF420, XN_BN4_CODE + 0x1D0B0, 0x067A9553u },
	{ 0x080D2FDC, 0x080D3234, XN_BN4_CODE + 0x1D1D0, 0x12C9E806u },
	{ 0x080D90C8, 0x080D92D4, XN_BN4_CODE + 0x1D430, 0x01D7E830u },
	{ 0x080E4F5C, 0x080E503C, XN_BN4_CODE + 0x1D640, 0x12DCA5A7u },
	{ 0x080E8284, 0x080E83F8, XN_BN4_CODE + 0x1D720, 0x853721E1u },
	{ 0x080CD524, 0x080CD5F8, XN_BN4_CODE + 0x1D8A0, 0x40F51A6Du },
	{ 0x0800AD2A, 0x0800B12C, XN_BN4_CODE + 0x1D982, 0x793106FEu },
	{ 0x080B552A, 0x080B5594, XN_BN4_CODE + 0x1DD92, 0x29597AFDu },
	{ 0x080B56A4, 0x080B56E4, XN_BN4_CODE + 0x1DE00, 0x67EEC233u },
};
static const XvData videoman_data[] = {
	{ 0x080C2A9C, 0x080C2AAE, XV_ZERO },
	{ 0x080C2AAE, 0x080C2AB0, XV_RAW },
	{ 0x080C2AB0, 0x080C2B12, XV_ZERO },
	{ 0x080C2B34, 0x080C2B4E, XV_ZERO },
	{ 0x080C2B4E, 0x080C2B50, XV_RAW },
	{ 0x080C2B50, 0x080C2B88, XV_ZERO },
	{ 0x080C2BBC, 0x080C2BC0, XV_POOL },
	{ 0x080C2BC0, 0x080C2BC4, XV_TABLE },
	{ 0x080C2BD2, 0x080C2BD4, XV_RAW },
	{ 0x080C2BD4, 0x080C2BD8, XV_POOL },
	{ 0x080C2BD8, 0x080C2BDC, XV_TABLE },
	{ 0x080C2C4A, 0x080C2C4C, XV_RAW },
	{ 0x080C2C4C, 0x080C2C50, XV_POOL },
	{ 0x080C2C50, 0x080C2C52, XV_RAW },
	{ 0x080C2CE8, 0x080C2CF0, XV_POOL },
	{ 0x080C2D76, 0x080C2D78, XV_RAW },
	{ 0x080C2D78, 0x080C2D88, XV_POOL },
	{ 0x080C2E22, 0x080C2E24, XV_RAW },
	{ 0x080C2E24, 0x080C2E28, XV_POOL },
	{ 0x080C2E28, 0x080C2E2C, XV_RAW },
	{ 0x080C2E4E, 0x080C2E50, XV_RAW },
	{ 0x080C2E50, 0x080C2E54, XV_POOL },
	{ 0x080C2E54, 0x080C2E64, XV_TABLE },
	{ 0x080C2EFE, 0x080C2F00, XV_RAW },
	{ 0x080C2F00, 0x080C2F04, XV_POOL },
	{ 0x080C2F04, 0x080C2F08, XV_RAW },
	{ 0x080C2F2E, 0x080C2F30, XV_RAW },
	{ 0x080C2F30, 0x080C2F34, XV_POOL },
	{ 0x080C2F34, 0x080C2F4C, XV_TABLE },
	{ 0x080C2FDE, 0x080C2FE0, XV_RAW },
	{ 0x080C2FE0, 0x080C2FE4, XV_POOL },
	{ 0x080C2FE4, 0x080C2FE8, XV_RAW },
	{ 0x080C306C, 0x080C3070, XV_POOL },
	{ 0x080C3070, 0x080C3084, XV_TABLE },
	{ 0x080C30EC, 0x080C30F0, XV_POOL },
	{ 0x080C30F0, 0x080C30F2, XV_RAW },
	{ 0x080C3104, 0x080C3108, XV_POOL },
	{ 0x080C3108, 0x080C3120, XV_TABLE },
	{ 0x080C3120, 0x080C318C, XV_RAW },
	{ 0x080D8CC6, 0x080D8CC8, XV_RAW },
	{ 0x080D8CC8, 0x080D8CCC, XV_POOL },
	{ 0x080D8CCC, 0x080D8CD8, XV_TABLE },
	{ 0x080D8CF2, 0x080D8CF4, XV_RAW },
	{ 0x080D8CF4, 0x080D8CF8, XV_POOL },
	{ 0x080D8CF8, 0x080D8CFC, XV_RAW },
	{ 0x080D8E32, 0x080D8E34, XV_RAW },
	{ 0x080D8E34, 0x080D8E38, XV_POOL },
	{ 0x080D8E38, 0x080D8E40, XV_TABLE },
	{ 0x080D8EAC, 0x080D8EB0, XV_POOL },
	{ 0x080D8EF0, 0x080D8EFC, XV_POOL },
	{ 0x080CD606, 0x080CD608, XV_RAW },
	{ 0x080CD608, 0x080CD60C, XV_POOL },
	{ 0x080CD60C, 0x080CD618, XV_TABLE },
	{ 0x080CD712, 0x080CD720, XV_RAW },
	{ 0x080CD720, 0x080CD728, XV_POOL },
	{ 0x080DE2E2, 0x080DE2E4, XV_RAW },
	{ 0x080DE2E4, 0x080DE2E8, XV_POOL },
	{ 0x080DE2E8, 0x080DE2F4, XV_TABLE },
	{ 0x080DE378, 0x080DE37C, XV_POOL },
	{ 0x080DE3C4, 0x080DE3C8, XV_POOL },
	{ 0x080DE3C8, 0x080DE3DC, XV_TABLE },
	{ 0x080DE4C0, 0x080DE4C8, XV_POOL },
	{ 0x080DE4C8, 0x080DE4CC, XV_RAW },
	{ 0x080DE52E, 0x080DE530, XV_RAW },
	{ 0x080DE530, 0x080DE538, XV_POOL },
	{ 0x080DE538, 0x080DE53C, XV_RAW },
	{ 0x080DE54A, 0x080DE54C, XV_RAW },
	{ 0x080DE54C, 0x080DE550, XV_POOL },
	{ 0x080DE550, 0x080DE558, XV_TABLE },
	{ 0x080DE5C0, 0x080DE5C4, XV_POOL },
	{ 0x080DE5C4, 0x080DE5C8, XV_RAW },
	{ 0x080DE5EE, 0x080DE5F0, XV_RAW },
	{ 0x080DE60E, 0x080DE610, XV_RAW },
	{ 0x080DE610, 0x080DE614, XV_POOL },
	{ 0x080CE088, 0x080CE0A4, XV_RAW },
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
	{ 0x080D2FEA, 0x080D2FEC, XV_RAW },
	{ 0x080D2FEC, 0x080D2FF8, XV_TABLE },
	{ 0x080D2FF8, 0x080D2FFC, XV_POOL },
	{ 0x080D3152, 0x080D31A4, XV_RAW },
	{ 0x080D31A4, 0x080D31AC, XV_POOL },
	{ 0x080D31AC, 0x080D31BC, XV_POOL },
	{ 0x080D31BC, 0x080D3234, XV_RAW },
	{ 0x080D90DA, 0x080D90DC, XV_RAW },
	{ 0x080D90DC, 0x080D90E0, XV_POOL },
	{ 0x080D90E0, 0x080D90EC, XV_TABLE },
	{ 0x080D9180, 0x080D918C, XV_POOL },
	{ 0x080D91A8, 0x080D91AC, XV_POOL },
	{ 0x080D91AC, 0x080D91B8, XV_TABLE },
	{ 0x080D928A, 0x080D928C, XV_RAW },
	{ 0x080D928C, 0x080D9290, XV_POOL },
	{ 0x080D92BC, 0x080D92D0, XV_RAW },
	{ 0x080D92D0, 0x080D92D4, XV_POOL },
	{ 0x080E4F6A, 0x080E4F6C, XV_RAW },
	{ 0x080E4F6C, 0x080E4F70, XV_POOL },
	{ 0x080E4F70, 0x080E4F7C, XV_TABLE },
	{ 0x080E8292, 0x080E8294, XV_RAW },
	{ 0x080E8294, 0x080E8298, XV_POOL },
	{ 0x080E8298, 0x080E82A4, XV_TABLE },
	{ 0x080E82C0, 0x080E82C4, XV_POOL },
	{ 0x080E82C4, 0x080E82D4, XV_TABLE },
	{ 0x080E8350, 0x080E8354, XV_POOL },
	{ 0x080E8354, 0x080E8358, XV_RAW },
	{ 0x080CD524, 0x080CD5F8, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x080B557E, 0x080B5580, XV_ZERO },
	{ 0x080B5580, 0x080B5584, XV_POOL },
	{ 0x080B5584, 0x080B5594, XV_RAW },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
};
static const XvPair videoman_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002CEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08002D4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E20, 0x08002DB4 },   /* project:fireman, SAME */
	{ 0x08002E34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EAC, 0x08002E52 },   /* map:bytes, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002F2E, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FD0, 0x08002F7E },   /* map:bytes, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08005AFC, 0x08006270 },   /* map:bytes, SAME */
	{ 0x08005B7C, 0x080062F8 },   /* map:calls+bytes, SAME */
	{ 0x08007948, XV_FIGHT_STOP },   /* the battle's time-stop test, set through the fight's first frame too: his objects no state runs begin with his first own state, a frame into BN6's fight (STOP_GATED) */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007A74, 0x0800A2D8 },   /* map:bytes, SAME */
	{ 0x08007A80, 0x0800A2E4 },   /* map:bytes, SAME */
	{ 0x08007A8C, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x08007EFA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009E98, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB14, 0x0800E24C },   /* map:bytes, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ABBA, 0x0800E2EC },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F902, 0x08015E46 },   /* project:research, SAME */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x08010E88, 0x080174FE },   /* BN4's generic Navi state 3, its own state 3's tail: BN6's generic Navi state 3 (flinching), AIMED (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F7A, 0x0801A146 },   /* project:fireman, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080144FE, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x0801457E, 0x0801BD3C },   /* map:bytes, SAME */
	{ 0x0801466A, 0x0801BE28 },   /* map:calls, DIFF (audited) */
	{ 0x08016440, XN_BN4_BANNER_UP },   /* BN4's test of side 0's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x08016454, XN_BN4_BANNER_SHOW0 },   /* BN4's chip-name banner of side 0 (r0 the id): the banner shim, BN6's dispatch 0x0801E792 with r0 0x4C and r3 the id */
	{ 0x080164A4, XN_BN4_BANNER_UP },   /* BN4's test of side 1's banner, still up: BN6's 0x0801E754 (its banner flag 0x8000) */
	{ 0x080164B4, XN_BN4_BANNER_SHOW1 },   /* BN4's chip-name banner of side 1 (r0 the id, r3 0): the banner shim, BN6's dispatch 0x0801E792 with r0 0x50 and r3 the id */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080C2B34, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080CD81E, 0x080C6C16 },   /* map:bytes, SAME */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm videoman_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080C2C2E, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080C2C74, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C2C9A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C2CB4, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
	{ 0x080C2CCE, THUMB_MOVS, 1, 0, 0x17, 0x56 },   /* its object's sprite: his own battle sprite, list 2 0x17 in BN4, 0x56 in BN6 (VideoMan's afterimage (the fourth kind 0x28, by 0x080C2CC2): r4 his side, 0, his battle sprite's number and list 2's offset, a byte each from the top) */
	{ 0x080C2E36, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C2E94, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C2F16, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C301A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C30B8, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C30C4, THUMB_SUBS, 4, 0, 0xA, 0xC },   /* its CurAction less 10, its first own state of the two it tells apart: BN6's 12 */
	{ 0x080C30D4, THUMB_SUBS, 0, 0, 0xA, 0xC },   /* its CurAction less 10, its first own state of the two it tells apart: BN6's 12 */
	{ 0x080C30E2, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C322A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080CD6E4, THUMB_MOVS, 0, 0, 0x2, 0x54 },   /* its object's type 0x2: moved, the dispatch's 0x54 */
	{ 0x080CE0CA, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080CE0CC, THUMB_MOVS, 2, 0, 0x2, 0xD7 },   /* its object's sprite: list 3 0x2 in BN4, list 4 0xd7 in BN6 (copied) */
	{ 0x080CE14E, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE16A, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080CE1E8, THUMB_STRB, 0, 7, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080CE1EA, THUMB_STRB, 1, 7, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080CE20A, THUMB_LDRB, 0, 7, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080CE20C, THUMB_LDRB, 1, 7, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080CE216, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080CE230, THUMB_MOVS, 4, 0, 0x1, 0xE0 },   /* its effect: 0x1 in BN4, 0xe0 in BN6 (moved) */
	{ 0x080CE290, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE2A8, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE2BC, THUMB_MOVS, 0, 0, 0x8, 0x55 },   /* its object's type 0x8: moved, the dispatch's 0x55 */
	{ 0x080CE2CA, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE4F6, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080CE4F8, THUMB_MOVS, 2, 0, 0x11, 0xD6 },   /* its object's sprite: list 3 0x11 in BN4, list 4 0xd6 in BN6 (copied) */
	{ 0x080CE544, THUMB_MOVS, 0, 0, 0xA9, 0xD0 },   /* its sound 0xa9: BN4's copied into BN6's empty slot 0xd0, on its player 9 */
	{ 0x080CE570, THUMB_LDR, 0, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE592, THUMB_MOVS, 0, 0, 0xA, 0x57 },   /* its object's type 0xa: moved, the dispatch's 0x57 */
	{ 0x080CE5A2, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CF328, THUMB_MOVS, 2, 0, 0x12, 0xB1 },   /* its object's sprite: list 5 0x12 in BN4, 0xb1 in BN6 (copied) */
	{ 0x080CF34C, THUMB_MOVS, 0, 0, 0xBD, 0xE0 },   /* its sound 0xbd: BN4's copied into BN6's empty slot 0xe0, on its player 11 */
	{ 0x080CF386, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CF3BC, THUMB_MOVS, 0, 0, 0x11, 0x65 },   /* its object's type 0x11: moved, the dispatch's 0x65 */
	{ 0x080CF3CC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D3010, THUMB_MOVS, 1, 0, 0xC, 0x10 },   /* its object's sprite's list: 3 in BN4, copied into 4 (LIST_MOVES) */
	{ 0x080D3012, THUMB_MOVS, 2, 0, 0x17, 0x77 },   /* its object's sprite: list 3 0x17 in BN4, list 4 0x77 in BN6 (copied) */
	{ 0x080D305A, THUMB_LDRB, 0, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080D305C, THUMB_CMP, 0, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080D30BC, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D3110, THUMB_LDRB, 0, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x080D3112, THUMB_CMP, 0, 0, 0xA, 0xFF },   /* BN4's panel type 0xa, none in BN6: compared with no type of BN6's */
	{ 0x080D3134, THUMB_MOVS, 0, 0, 0x31, 0x67 },   /* its object's type 0x31: moved, the dispatch's 0x67 */
	{ 0x080D3140, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D8D3A, THUMB_MOVS, 2, 0, 0x17, 0x56 },   /* its object's sprite: his own battle sprite, list 2 0x17 in BN4, 0x56 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D8E0A, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D8EB4, THUMB_MOVS, 0, 0, 0x5B, 0x6E },   /* its object's type 0x5b: moved, the dispatch's 0x6e */
	{ 0x080D8EC6, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9116, THUMB_MOVS, 2, 0, 0x17, 0x56 },   /* its object's sprite: his own battle sprite, list 2 0x17 in BN4, 0x56 in BN6 (XNAVI_SPRITE_BN4) */
	{ 0x080D915C, THUMB_MOVS, 0, 0, 0xA0, 0x63 },   /* its sound 0xa0: BN4's copied into BN6's empty slot 0x63, on its player 29 */
	{ 0x080D9250, THUMB_MOVS, 0, 0, 0x5D, 0x76 },   /* its object's type 0x5d: moved, the dispatch's 0x76 */
	{ 0x080D9260, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D9270, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DE490, THUMB_ADDS, 4, 0, 0x17, 0xE3 },   /* its effect: 0x17 in BN4, 0xe3 in BN6 (moved) */
	{ 0x080DE4A2, THUMB_MOVS, 0, 0, 0x8E, 0x32 },   /* its sound 0x8e: BN4's copied into BN6's empty slot 0x32, on its player 9 */
	{ 0x080DE56E, THUMB_MOVS, 0, 0, 0x90, 0x33 },   /* its sound 0x90: BN4's copied into BN6's empty slot 0x33, on its player 8 */
	{ 0x080DE5F4, THUMB_MOVS, 0, 0, 0x88, 0x77 },   /* its object's type 0x88: moved, the dispatch's 0x77 */
	{ 0x080DE604, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E5024, THUMB_MOVS, 0, 0, 0x28, 0xF0 },   /* its object's type 0x28: moved, the dispatch's 0xf0 */
	{ 0x080E8360, THUMB_MOVS, 0, 0, 0x32, 0x33 },   /* its wait before a fade down that meets its end, a frame longer as BN4's fade runs (VideoMan's attacks' banner (the fourth kind's 0x57, moved): its wait of 0x32 frames flashing him (0x080E8360-0x080E83A4), then its fade 0x38 (0x080E83B8) down from the 0x40 its fade 0x3C left (0x080E82DC) by 4 to 0, which meets its end, then the stop's end and its own (0x080E83D2); no spec reaches FastFwd or Rewind) */
	{ 0x080E83E4, THUMB_MOVS, 0, 0, 0x57, 0xF1 },   /* its object's type 0x57: moved, the dispatch's 0xf1 */
};
static const XvNumber videoman_numbers[] = {
	{ 0x080CF3D8, 0x0A05FF01, 0x0A05FF01 },   /* a collision region's spawn word (VideoMan's third kind 0x11's: its ldr r4 at 0x080CF38A, then bl 0x080CD7E2, object_spawnCollisionRegion, BN6's twin 0x080C6BDA), the form of 0x0405FF01; BN6's own attacks pass the same (BigHamr's, 0x080C7DE0 and four more pools) */
	{ 0x080D8EAC, 0x08000000, 0x08000000 },   /* the flags its hits left it, tested for one bit (SparkMan's object, 0x080D16E8-0x080D16EC: its collision data's +0x54, BN6's +0x70): a bit of 0x0A800000 below, a word of both games' collision masks' tables alike */
	{ 0x080D8EF0, 0x08000000, 0x08000000 },   /* the flags its hits left it, tested for one bit (SparkMan's object, 0x080D16E8-0x080D16EC: its collision data's +0x54, BN6's +0x70): a bit of 0x0A800000 below, a word of both games' collision masks' tables alike */
	{ 0x080D928C, 0x04050001, 0x04050001 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4, Roll's MegaMan's state 44 at 0x080EF9EC, as 0x04050301): its bytes as 0x04050301's, its third byte 0 */
	{ 0x080D92D0, 0x0000014F, 0x00000155 },   /* its sound 0x14f (a pool word, past a byte in BN4): BN4's copied into BN6's empty slot 0x155, on its player 15 */
	{ 0x080DE4C0, 0x0705FF04, 0x0705FF04 },   /* a collision region's spawn word (VideoMan's third kind 0x88's: its ldr r4 at 0x080DE474, then bl 0x080CD7E2, object_spawnCollisionRegion, BN6's twin 0x080C6BDA), the form of 0x0405FF08; BN6's own attacks pass the same (0x080C3118 and five more pools) */
};
static const XvPair videoman_words[] = {
	{ 0x080033D5, 0x08003459 },   /* project:research, SAME */
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte videoman_bytes[] = {
	{ 0x080E8354, 0x79, 0xE8 },   /* its attack's name by its +4 0, BN4's chip 377 at BN6's id 744 (xreg4_names: a name alone), its low byte */
	{ 0x080E8355, 0x01, 0x02 },   /* its attack's name by its +4 0, BN4's chip 377 at BN6's id 744 (xreg4_names: a name alone), its high byte */
	{ 0x080E8356, 0x7A, 0xE9 },   /* its attack's name by its +4 1, BN4's chip 378 at BN6's id 745 (xreg4_names: a name alone), its low byte */
	{ 0x080E8357, 0x01, 0x02 },   /* its attack's name by its +4 1, BN4's chip 378 at BN6's id 745 (xreg4_names: a name alone), its high byte */
	{ 0x080C2C50, 0x0A, 0x0C },   /* its CurAction 10 by an index (VideoMan's decision (0x080C2BDC): his attacks FastFwd (10) and Rewind (11) in turn by his +0x83): BN6's 12 */
	{ 0x080C2C51, 0x0B, 0x0D },   /* its CurAction 11 by an index (VideoMan's decision (0x080C2BDC): his attacks FastFwd (10) and Rewind (11) in turn by his +0x83): BN6's 13 */
	{ 0x080CD530, 0x0C, 0x10 },   /* its table's kind 3: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CD531, 0x00, 0x78 },   /* its table's kind 3: list 3 0x0 in BN4, list 4 0x78 copied */
	{ 0x080CD534, 0x0C, 0x10 },   /* its table's kind 4: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CD535, 0x02, 0xD7 },   /* its table's kind 4: list 3 0x2 in BN4, list 4 0xd7 copied */
	{ 0x080CD560, 0x0C, 0x10 },   /* its table's kind 15: its sprite's list 3 in BN4, copied into 4 */
	{ 0x080CD561, 0x16, 0x79 },   /* its table's kind 15: list 3 0x16 in BN4, list 4 0x79 copied */
	{ 0x080CD5D1, 0x17, 0x56 },   /* its table's kind 43: his own battle sprite, list 2 0x17 in BN4, 0x56 in BN6 */
	{ 0x080CE279, 0x00, 0x9C },   /* its effect by version 2: 0x0 in BN4, 0x9c in BN6 (moved) */
};
static const XvType videoman_types[] = {
	{ 3, 0x54, XV_TYPE_MOVED, 0x02 },   /* BN4's third-kind 0x2, moved, the dispatch's 0x54 */
	{ 3, 0x55, XV_TYPE_MOVED, 0x08 },   /* BN4's third-kind 0x8, moved, the dispatch's 0x55 */
	{ 3, 0x57, XV_TYPE_MOVED, 0x0A },   /* BN4's third-kind 0xa, moved, the dispatch's 0x57 */
	{ 3, 0x65, XV_TYPE_MOVED, 0x11 },   /* BN4's third-kind 0x11, moved, the dispatch's 0x65 */
	{ 3, 0x67, XV_TYPE_MOVED, 0x31 },   /* BN4's third-kind 0x31, moved, the dispatch's 0x67 */
	{ 3, 0x6E, XV_TYPE_MOVED, 0x5B },   /* BN4's third-kind 0x5b, moved, the dispatch's 0x6e */
	{ 3, 0x76, XV_TYPE_MOVED, 0x5D },   /* BN4's third-kind 0x5d, moved, the dispatch's 0x76 */
	{ 3, 0x77, XV_TYPE_MOVED, 0x88 },   /* BN4's third-kind 0x88, moved, the dispatch's 0x77 */
	{ 4, 0xF0, XV_TYPE_MOVED, 0x28 },   /* BN4's fourth-kind 0x28, moved, the dispatch's 0xf0 */
	{ 4, 0xF1, XV_TYPE_MOVED, 0x57 },   /* BN4's fourth-kind 0x57, moved, the dispatch's 0xf1 */
};
static const XvRef videoman_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), OWN(0x080C2B89), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), OWN(0x080C2BAB), OWN(0x080C2E2D), OWN(0x080C2E41), OWN(0x080C2F21), OWN(0x080C305F), OWN(0x080C305F), OWN(0x080C30F3),
};
static const XvSprite videoman_sprites[] = {
	{ 2, 0x17, 2, 0x56, XN_BN4_SPRITE, XN_BN4_SPRITE_SIZE },   /* (LZ77 in BN4) */
	{ 3, 0x02, 4, 0xD7, XN_BN4_ART + 0x7800, 0x1000 },
	{ 3, 0x11, 4, 0xD6, XN_BN4_ART + 0x8800, 0x1000 },
	{ 3, 0x17, 4, 0x77, XN_BN4_ART + 0x0, 0x1000 },
	{ 3, 0x00, 4, 0x78, XN_BN4_ART + 0x1000, 0x3000 },
	{ 3, 0x16, 4, 0x79, XN_BN4_ART + 0x4000, 0x2000 },
	{ 5, 0x12, 5, 0xB1, XN_BN4_ART + 0x6000, 0x1800 },
	{ 5, 0x02, 5, 0xB0, XN_BN4_ART + 0x9800, 0x1300 },
	{ 3, 0x14, 4, 0xEE, XN_BN4_ART + 0xAB00, 0x2500 },
	{ 5, 0x00, 5, 0x9D, XN_BN4_ART + 0xD000, 0x1C00 },
};
static const XvId videoman_effects[] = { { 0x01, 0xE0 }, { 0x15, 0x90 }, { 0x17, 0xE3 }, { 0x00, 0x9C } };
static const XvSong videoman_songs[] = {
	{ 0x8E, 0x32, XN_BN4_ART + 0xEC00, 0x80 },   /* its sound 0x8e, BN4's song copied */
	{ 0x90, 0x33, XN_BN4_ART + 0xEC80, 0x40 },   /* its sound 0x90, BN4's song copied */
	{ 0xA0, 0x63, XN_BN4_ART + 0xECC0, 0x900 },   /* its sound 0xa0, BN4's song copied */
	{ 0xA9, 0xD0, XN_BN4_ART + 0xF5C0, 0x40 },   /* its sound 0xa9, BN4's song copied */
	{ 0xBD, 0xE0, XN_BN4_ART + 0xF600, 0x1F40 },   /* its sound 0xbd, BN4's song copied */
	{ 0xC8, 0x104, XN_BN4_ART + 0x11540, 0xB40 },   /* its sound 0xc8, BN4's song copied */
	{ 0xDE, 0x117, XN_BN4_ART + 0x12080, 0x1080 },   /* its sound 0xde, BN4's song copied */
	{ 0xE1, 0x148, XN_BN4_ART + 0x13100, 0x1300 },   /* its sound 0xe1, BN4's song copied */
	{ 0x126, 0x150, XN_BN4_ART + 0x14400, 0x1F00 },   /* its sound 0x126, BN4's song copied */
	{ 0x14F, 0x155, XN_BN4_ART + 0x16300, 0x1080 },   /* its sound 0x14f, BN4's song copied */
};
static const XvSoundCall videoman_sound_calls[] = {
	{ 0x080D3096, 0x150 },   /* its sound 0x126 (movs and adds #0xff) at the pool's 0x150, past a byte */
	{ 0x080D916A, 0x155 },   /* its sound 0x14f (ldr r0 of a pool word) at the pool's 0x155 */
	{ 0x080D91CC, 0x155 },   /* its sound 0x14f (ldr r0 of a pool word) at the pool's 0x155 */
	{ 0x080C31E2, 0x148 },   /* its sound 0xe1 at the pool's 0x148, past a byte */
	{ 0x080D8DB4, 0x117 },   /* its sound 0xde at the pool's 0x117, past a byte */
	{ 0x080D8E24, 0x104 },   /* its sound 0xc8 at the pool's 0x104, past a byte */
};
static const XnInit videoman_init = { NULL, 0, false, true, false, true, false, OWN(0x080C2B13), 0x00 };   /* (at its spawn's end, its +0x11, its sprite, its update, its init's tail and its pushes) */
static const XnPreCall videoman_post[] = {
	{ OWN(0x080C2D89), XN_R0_ANY },
	{ OWN(0x080C2DF5), XN_R0_ANY },
};


static const XNavi bn4_videoman = {
	.code = {
		.name = "VideoMan (BN4's)",
		.game = XROM_BN4_RED_SUN_US,
		.src_ai = 0x2F,   /* (its first-kind type: BN4 has no AI index) */
		.ai = 70,
		.first_id = XN_BN4_FIRST_ID + 0x58,
		.home = XN_BN4_HOMES + 0xB000,
		.blocks = videoman_blocks, .nblocks = (int)(sizeof videoman_blocks / sizeof *videoman_blocks),
		.data = videoman_data, .ndata = (int)(sizeof videoman_data / sizeof *videoman_data),
		.calls = videoman_calls, .ncalls = (int)(sizeof videoman_calls / sizeof *videoman_calls),
		.words = videoman_words, .nwords = (int)(sizeof videoman_words / sizeof *videoman_words),
		.imms = videoman_imms, .nimms = (int)(sizeof videoman_imms / sizeof *videoman_imms),
		.numbers = videoman_numbers, .nnumbers = (int)(sizeof videoman_numbers / sizeof *videoman_numbers),
		.bytes = videoman_bytes, .nbytes = (int)(sizeof videoman_bytes / sizeof *videoman_bytes),
		.types = videoman_types, .ntypes = (int)(sizeof videoman_types / sizeof *videoman_types),
		.states = videoman_states, .nstates = (int)(sizeof videoman_states / sizeof *videoman_states),
		.hooks = { BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9), BN6(0x080F3BE9) },
		.struct1 = 0x080122A8, .struct2 = 0x080122A8,   /* (its V1's enemy record: BN4 has no struct1 or struct2) */
		.names = { 0xD8, 0xD9, 0xDA, 0xDB },
		.ice = 2,
		.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 0, .flags = 0x04 },
		.sprites = videoman_sprites, .nsprites = (int)(sizeof videoman_sprites / sizeof *videoman_sprites),
		.effects = videoman_effects, .neffects = (int)(sizeof videoman_effects / sizeof *videoman_effects),
		.songs = videoman_songs, .nsongs = (int)(sizeof videoman_songs / sizeof *videoman_songs),   /* (its sounds in the pool: xnavi_bn4_sounds.c) */
		.sound_calls = videoman_sound_calls, .nsound_calls = (int)(sizeof videoman_sound_calls / sizeof *videoman_sound_calls),
	},
	.versions = 4,
	.prestep = BN6(0x0801A9B9), .hook_a = BN6(0x080F3BE9),
	.companion = BN6(0x080114D5), .companion_end = BN6(0x080114D5), .hide = BN6(0x080114D5),
	.sprite_of = -1,   /* (its battle sprite its recipe's first: list 2 at its seat's number, XNAVI_SPRITE_BN4) */
	.palettes = 0x05000000,   /* (its palette by version, BN4_NAVI_PALETTE's, a byte each from V1's: set at its spawn's end over BN6's actor init's 0, xnavi_init.c) */
	.init = &videoman_init,   /* (its init's work past BN6's actor init: xnavi_init.c) */
	.post = videoman_post, .npost = 2,   /* (its update's calls after its state runner, its post hook's shim) */
};
const XNavi *const xnavi_bn4[] = { &bn4_gutsman, &bn4_thunderman, &bn4_windman, &bn4_fireman, &bn4_searchman, &bn4_aquaman, &bn4_roll, &bn4_woodman, &bn4_junkman, &bn4_topman, &bn4_sparkman, &bn4_burnerman, &bn4_coldman, &bn4_metalman, &bn4_laserman, &bn4_duo, &bn4_bass, &bn4_kendoman, &bn4_videoman };
const int xnavi_bn4_count = (int)(sizeof xnavi_bn4 / sizeof *xnavi_bn4);

/* held from the install (tools/xnavirecipe_bn4.py HELD): none */
const XNavi *const xnavi_bn4_held[] = { NULL };
const int xnavi_bn4_held_count = 0;

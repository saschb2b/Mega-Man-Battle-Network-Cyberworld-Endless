/* xchips_bn5.c: BN5's chips' code as units for BN6's battle engine, written by tools/xchiprecipe.py from the two ROMs
 * (python3 tools/xchiprecipe.py; --check says whether this is what it writes). Do not edit: change the generator (or
 * tools/bn5_twins.py, its pairs and their audits) and write it again. Numbers alone (docs/multirom/chips-code.md):
 * addresses in BN5 Team Colonel (USA) and BN6 Cybeast Gregar (USA), counts and the CRC32s of the ranges the install copies
 * from the player's ROM; nothing of either game's. The units are the generator's, whole (no decision open), in install
 * order; src/emu/xchips_code.c installs them and src/core/xchips_moved.c names the chips that run them. */
#include "xchips_bn5.h"

#include "bn5.h"
#include "bn6.h"
#include "rom.h"
#include "xchips_code.h"
#include "xnavi_recipe.h"

const XvSprite xchips_otenko = { 3, 0x49, 3, 0xE3, XC_ART + 0x50800, 0x800 };

/* ---- BusterArm: BN5's 080EBB97, a helper (installed once, before the units) ---- */

static const XvBlock busterarm_blocks[] = {
	{ 0x080EBB96, 0x080EBC90, XC_HELPERS + 0x2, 0x61AD6A76u },
};
static const XvData busterarm_data[] = {
	{ 0x080EBC8A, 0x080EBC8C, XV_RAW },
	{ 0x080EBC8C, 0x080EBC90, XV_POOL },
};
static const XvPair busterarm_calls[] = {
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800E0B0, 0x0801032C },   /* map:bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
};
static const XvType busterarm_types[] = { { 1, 0x05, XV_TYPE_SHARED } };

#define BUSTERARM_CODE { .name = "BusterArm (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = busterarm_blocks, .nblocks = (int)(sizeof busterarm_blocks / sizeof *busterarm_blocks), \
	.data = busterarm_data, .ndata = (int)(sizeof busterarm_data / sizeof *busterarm_data), \
	.calls = busterarm_calls, .ncalls = (int)(sizeof busterarm_calls / sizeof *busterarm_calls), \
	.types = busterarm_types, .ntypes = (int)(sizeof busterarm_types / sizeof *busterarm_types) }
/* ---- Shake: BN5's 080D3287, a helper (installed once, before the units) ---- */

static const XvBlock shake_blocks[] = {
	{ 0x080D30E0, 0x080D32AC, XC_HELPERS + 0x100, 0x3354D1A3u },
};
static const XvData shake_data[] = {
	{ 0x080D30F2, 0x080D30F4, XV_RAW },
	{ 0x080D30F4, 0x080D30F8, XV_POOL },
	{ 0x080D30F8, 0x080D3104, XV_TABLE },
	{ 0x080D31B6, 0x080D31B8, XV_RAW },
	{ 0x080D31B8, 0x080D31BC, XV_POOL },
	{ 0x080D31BC, 0x080D31C8, XV_RAW },
	{ 0x080D323C, 0x080D3240, XV_POOL },
	{ 0x080D3240, 0x080D3244, XV_TABLE },
	{ 0x080D32A4, 0x080D32AC, XV_POOL },
};
static const XvPair shake_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08017054, 0x0801A258 },   /* map:bytes, SAME */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800B380, 0x0800CCBE },   /* project:research, DIFF (audited) */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair shake_words[] = {
	{ 0x08005CD0, 0x080065E0 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm shake_imms[] = {
	{ 0x080D310C, THUMB_MOVS, 2, 0, 0x7, 0xFF },   /* its sprite: list 1 0x7 in BN5, 0xff in BN6 (BN5's copied there) */
	{ 0x080D320A, THUMB_LDR, 0, 1, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvSprite shake_sprites[] = {
	{ 1, 0x07, 1, 0xFF, XC_ART + 0x0, 0x1000 },
};
static const XvType shake_types[] = { { 3, 0x68, XV_TYPE_MOVED } };

#define SHAKE_CODE { .name = "Shake (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = shake_blocks, .nblocks = (int)(sizeof shake_blocks / sizeof *shake_blocks), \
	.data = shake_data, .ndata = (int)(sizeof shake_data / sizeof *shake_data), \
	.calls = shake_calls, .ncalls = (int)(sizeof shake_calls / sizeof *shake_calls), \
	.words = shake_words, .nwords = (int)(sizeof shake_words / sizeof *shake_words), \
	.imms = shake_imms, .nimms = (int)(sizeof shake_imms / sizeof *shake_imms), \
	.sprites = shake_sprites, .nsprites = (int)(sizeof shake_sprites / sizeof *shake_sprites), \
	.types = shake_types, .ntypes = (int)(sizeof shake_types / sizeof *shake_types) }
/* ---- PowerCustSwrd: BN5's 0800EA19, a helper (installed once, before the units) ---- */

static const XvBlock powercustswrd_blocks[] = {
	{ 0x0800EA18, 0x0800EC48, XC_HELPERS + 0x2D0, 0xC1592C94u },
};
static const XvData powercustswrd_data[] = {
	{ 0x0800EA70, 0x0800EB90, XV_RAW },
	{ 0x0800EB90, 0x0800EB94, XV_POOL },
	{ 0x0800EB94, 0x0800EC44, XV_RAW },
	{ 0x0800EC44, 0x0800EC48, XV_POOL },
};
static const XvPair powercustswrd_calls[] = {
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0802D4E6, 0x0802E070 },   /* map:bytes, SAME */
	{ 0x0801A8D0, 0x0801DFE4 },   /* map:calls+bytes, SAME */
};

#define POWERCUSTSWRD_CODE { .name = "PowerCustSwrd (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = powercustswrd_blocks, .nblocks = (int)(sizeof powercustswrd_blocks / sizeof *powercustswrd_blocks), \
	.data = powercustswrd_data, .ndata = (int)(sizeof powercustswrd_data / sizeof *powercustswrd_data), \
	.calls = powercustswrd_calls, .ncalls = (int)(sizeof powercustswrd_calls / sizeof *powercustswrd_calls) }
/* ---- PowerCusVolt: BN5's 0800EB07, a helper (installed once, before the units) ---- */

static const XvBlock powercusvolt_blocks[] = {
	{ 0x0800EB06, 0x0800EB50, XC_HELPERS + 0x502, 0x1210F73Au },
};
static const XvPair powercusvolt_calls[] = {
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0802D4E6, 0x0802E070 },   /* map:bytes, SAME */
	{ 0x0801A8D0, 0x0801DFE4 },   /* map:calls+bytes, SAME */
};

#define POWERCUSVOLT_CODE { .name = "PowerCusVolt (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = powercusvolt_blocks, .nblocks = (int)(sizeof powercusvolt_blocks / sizeof *powercusvolt_blocks), \
	.calls = powercusvolt_calls, .ncalls = (int)(sizeof powercusvolt_calls / sizeof *powercusvolt_calls) }
/* ---- PowerSP: BN5's 0800E8D7, a helper (installed once, before the units) ---- */

static const XvBlock powersp_blocks[] = {
	{ 0x0800E8D6, 0x0800EC38, XC_HELPERS + 0x552, 0xB626432Bu },
	{ 0x0801D27A, 0x0801D45E, XC_HELPERS + 0x8C2, 0x106F3F92u },
};
static const XvData powersp_data[] = {
	{ 0x0800E92A, 0x0800E92C, XV_RAW },
	{ 0x0800E92C, 0x0800E934, XV_POOL },
	{ 0x0800E934, 0x0800E95C, XV_RAW },
	{ 0x0800E95C, 0x0800E9E8, XV_RAW },
	{ 0x0800E9E8, 0x0800E9EC, XV_POOL },
	{ 0x0800E9EC, 0x0800EB90, XV_RAW },
	{ 0x0800EB90, 0x0800EB94, XV_POOL },
	{ 0x0800EB94, 0x0800EC28, XV_RAW },
	{ 0x0800EC28, 0x0800EC38, XV_POOL },
	{ 0x0801D27A, 0x0801D45E, XV_RAW },
};
static const XvPair powersp_calls[] = {
	{ 0x0801DF0C, 0x08021AA4 },   /* map:bytes, SAME */
	{ 0x08000CA4, 0x08000D84 },   /* map:bytes, SAME */
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
};
static const XvPair powersp_words[] = {
	{ 0x0203E560, 0x08E00C30 },
};
static const XvNumber powersp_numbers[] = {
	{ 0x0800EC2C, 0x000003E9, 0x00000469 },
};

#define POWERSP_CODE { .name = "PowerSP (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = powersp_blocks, .nblocks = (int)(sizeof powersp_blocks / sizeof *powersp_blocks), \
	.data = powersp_data, .ndata = (int)(sizeof powersp_data / sizeof *powersp_data), \
	.calls = powersp_calls, .ncalls = (int)(sizeof powersp_calls / sizeof *powersp_calls), \
	.words = powersp_words, .nwords = (int)(sizeof powersp_words / sizeof *powersp_words), \
	.numbers = powersp_numbers, .nnumbers = (int)(sizeof powersp_numbers / sizeof *powersp_numbers) }
/* ---- PowerDS: BN5's 0800E9A9, a helper (installed once, before the units) ---- */

static const XvBlock powerds_blocks[] = {
	{ 0x0800E9A8, 0x0800EC44, XC_HELPERS + 0xAB0, 0xF5055B73u },
	{ 0x0801D27A, 0x0801D45E, XC_HELPERS + 0xD52, 0x106F3F92u },
};
static const XvData powerds_data[] = {
	{ 0x0800E9E6, 0x0800E9E8, XV_RAW },
	{ 0x0800E9E8, 0x0800E9EC, XV_POOL },
	{ 0x0800E9EC, 0x0800EB90, XV_RAW },
	{ 0x0800EB90, 0x0800EB94, XV_POOL },
	{ 0x0800EB94, 0x0800EC28, XV_RAW },
	{ 0x0800EC28, 0x0800EC2C, XV_POOL },
	{ 0x0800EC2C, 0x0800EC34, XV_RAW },
	{ 0x0800EC34, 0x0800EC44, XV_POOL },
	{ 0x0801D27A, 0x0801D448, XV_RAW },
	{ 0x0801D448, 0x0801D45E, XV_RAW },
};
static const XvPair powerds_calls[] = {
	{ 0x0801DF0C, 0x08021AA4 },   /* map:bytes, SAME */
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0800931C, 0x0800AB3A },   /* map:calls, DIFF (audited) */
};
static const XvNumber powerds_numbers[] = {
	{ 0x0800EC3C, 0x000003FF, 0x0000047F },
};

#define POWERDS_CODE { .name = "PowerDS (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = powerds_blocks, .nblocks = (int)(sizeof powerds_blocks / sizeof *powerds_blocks), \
	.data = powerds_data, .ndata = (int)(sizeof powerds_data / sizeof *powerds_data), \
	.calls = powerds_calls, .ncalls = (int)(sizeof powerds_calls / sizeof *powerds_calls), \
	.numbers = powerds_numbers, .nnumbers = (int)(sizeof powerds_numbers / sizeof *powerds_numbers) }
/* ---- PowerDjangoSP: BN5's 0800E983, a helper (installed once, before the units) ---- */

static const XvBlock powerdjangosp_blocks[] = {
	{ 0x0800E982, 0x0800EC3C, XC_HELPERS + 0xF42, 0x883F619Eu },
	{ 0x0801D448, 0x0801D45E, XC_HELPERS + 0x1200, 0x4852B008u },
};
static const XvData powerdjangosp_data[] = {
	{ 0x0800E9A8, 0x0800E9E8, XV_RAW },
	{ 0x0800E9E8, 0x0800E9EC, XV_POOL },
	{ 0x0800E9EC, 0x0800EB90, XV_RAW },
	{ 0x0800EB90, 0x0800EB94, XV_POOL },
	{ 0x0800EB94, 0x0800EC38, XV_RAW },
	{ 0x0800EC38, 0x0800EC3C, XV_POOL },
	{ 0x0801D448, 0x0801D45E, XV_RAW },
};
static const XvPair powerdjangosp_calls[] = {
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x08009016, 0x0800A84E },   /* map:bytes, SAME */
};

#define POWERDJANGOSP_CODE { .name = "PowerDjangoSP (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = powerdjangosp_blocks, .nblocks = (int)(sizeof powerdjangosp_blocks / sizeof *powerdjangosp_blocks), \
	.data = powerdjangosp_data, .ndata = (int)(sizeof powerdjangosp_data / sizeof *powerdjangosp_data), \
	.calls = powerdjangosp_calls, .ncalls = (int)(sizeof powerdjangosp_calls / sizeof *powerdjangosp_calls) }
/* ---- CrakOut: BN5's attack 0x1b (080EC885) as BN6's 0x6b ---- */

static const XvBlock crakout_blocks[] = {
	{ 0x080C77EC, 0x080C7850, XC_CODE + 0x0, 0x931475F2u },
	{ 0x080C788C, 0x080C791C, XC_CODE + 0x70, 0x047F6F5Eu },
	{ 0x080EC884, 0x080EC8F4, XC_CODE + 0x100, 0xAA3CC7A6u },
	{ 0x080EC8FC, 0x080EC91A, XC_CODE + 0x170, 0x5D283077u },
};
static const XvData crakout_data[] = {
	{ 0x080C77FE, 0x080C7800, XV_RAW },
	{ 0x080C7800, 0x080C7804, XV_POOL },
	{ 0x080C7804, 0x080C7810, XV_TABLE },
	{ 0x080C78FA, 0x080C78FC, XV_RAW },
	{ 0x080C78FC, 0x080C7900, XV_POOL },
	{ 0x080C7900, 0x080C790C, XV_POOL },
	{ 0x080C790C, 0x080C7914, XV_RAW },
	{ 0x080C7914, 0x080C791C, XV_RAW },
	{ 0x080EC892, 0x080EC894, XV_RAW },
	{ 0x080EC894, 0x080EC898, XV_POOL },
	{ 0x080EC898, 0x080EC8A0, XV_TABLE },
};
static const XvPair crakout_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080C7850, 0x080C8948 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair crakout_words[] = {
	{ 0x080138EB, 0x08016C8B },
	{ 0x080C7851, 0x080C8949 },
};
static const XvImm crakout_imms[] = {
	{ 0x080C7814, THUMB_MOVS, 2, 0, 0xE, 0xFF },   /* its sprite: list 5 0xe in BN5, 0xff in BN6 (BN5's copied there) */
};
static const XvSprite crakout_sprites[] = {
	{ 5, 0x0E, 5, 0xFF, XC_ART + 0x1000, 0x1000 },
};
static const XvType crakout_types[] = { { 3, 0x18, XV_TYPE_MOVED } };

#define CRAKOUT_CODE { .name = "CrakOut (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = crakout_blocks, .nblocks = (int)(sizeof crakout_blocks / sizeof *crakout_blocks), \
	.data = crakout_data, .ndata = (int)(sizeof crakout_data / sizeof *crakout_data), \
	.calls = crakout_calls, .ncalls = (int)(sizeof crakout_calls / sizeof *crakout_calls), \
	.words = crakout_words, .nwords = (int)(sizeof crakout_words / sizeof *crakout_words), \
	.imms = crakout_imms, .nimms = (int)(sizeof crakout_imms / sizeof *crakout_imms), \
	.sprites = crakout_sprites, .nsprites = (int)(sizeof crakout_sprites / sizeof *crakout_sprites), \
	.types = crakout_types, .ntypes = (int)(sizeof crakout_types / sizeof *crakout_types) }
/* ---- HotBody: BN5's attack 0x58 (080F0223) as BN6's 0xa8 ---- */

static const XvBlock hotbody_blocks[] = {
	{ 0x080DA478, 0x080DA5FC, XC_CODE + 0x190, 0x4CC534A3u },
	{ 0x080E6C70, 0x080E6E24, XC_CODE + 0x320, 0x73DEB67Cu },
	{ 0x080F0222, 0x080F0284, XC_CODE + 0x4E2, 0x7380EB94u },
};
static const XvData hotbody_data[] = {
	{ 0x080DA48A, 0x080DA48C, XV_RAW },
	{ 0x080DA48C, 0x080DA490, XV_POOL },
	{ 0x080DA490, 0x080DA49C, XV_TABLE },
	{ 0x080DA4E8, 0x080DA4EC, XV_POOL },
	{ 0x080DA4EC, 0x080DA4F8, XV_TABLE },
	{ 0x080DA5D2, 0x080DA5D4, XV_RAW },
	{ 0x080DA5D4, 0x080DA5DC, XV_POOL },
	{ 0x080DA5DC, 0x080DA5E4, XV_RAW },
	{ 0x080DA5E4, 0x080DA5F4, XV_RAW },
	{ 0x080DA5F4, 0x080DA5FC, XV_POOL },
	{ 0x080E6C7E, 0x080E6C80, XV_RAW },
	{ 0x080E6C80, 0x080E6C84, XV_POOL },
	{ 0x080E6C84, 0x080E6C90, XV_TABLE },
	{ 0x080E6DA4, 0x080E6DAC, XV_POOL },
	{ 0x080E6DAC, 0x080E6DB4, XV_RAW },
	{ 0x080E6DB4, 0x080E6DC4, XV_RAW },
	{ 0x080E6E1E, 0x080E6E20, XV_RAW },
	{ 0x080E6E20, 0x080E6E24, XV_POOL },
	{ 0x080F0230, 0x080F0234, XV_POOL },
	{ 0x080F0234, 0x080F023C, XV_TABLE },
};
static const XvPair hotbody_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08000800, 0x080008E0 },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800085C, 0x0800093C },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
};
static const XvPair hotbody_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x080F0285, 0x080EFF23 },
};
static const XvImm hotbody_imms[] = {
	{ 0x080DA4CE, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvNumber hotbody_numbers[] = {
	{ 0x080DA5F4, 0x00001040, 0x000010FF },
	{ 0x080DA5F8, 0x04050300, 0x04050300 },
};
static const XvSprite hotbody_sprites[] = {
	{ 4, 0x40, 4, 0xFF, XC_ART + 0x2000, 0x2000 },
};
static const XvType hotbody_types[] = { { 3, 0x9D, XV_TYPE_MOVED }, { 4, 0x57, XV_TYPE_MOVED } };

#define HOTBODY_CODE { .name = "HotBody (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = hotbody_blocks, .nblocks = (int)(sizeof hotbody_blocks / sizeof *hotbody_blocks), \
	.data = hotbody_data, .ndata = (int)(sizeof hotbody_data / sizeof *hotbody_data), \
	.calls = hotbody_calls, .ncalls = (int)(sizeof hotbody_calls / sizeof *hotbody_calls), \
	.words = hotbody_words, .nwords = (int)(sizeof hotbody_words / sizeof *hotbody_words), \
	.imms = hotbody_imms, .nimms = (int)(sizeof hotbody_imms / sizeof *hotbody_imms), \
	.numbers = hotbody_numbers, .nnumbers = (int)(sizeof hotbody_numbers / sizeof *hotbody_numbers), \
	.sprites = hotbody_sprites, .nsprites = (int)(sizeof hotbody_sprites / sizeof *hotbody_sprites), \
	.types = hotbody_types, .ntypes = (int)(sizeof hotbody_types / sizeof *hotbody_types) }
/* ---- Jealousy: BN5's support 0x13 (080E4629) as BN6's 0x3d ---- */

static const XvBlock jealousy_blocks[] = {
	{ 0x080E4628, 0x080E464A, XC_CODE + 0x550, 0x26B6A490u },
};
static const XvPair jealousy_calls[] = {
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvType jealousy_types[] = { { 4, 0x36, 0x36 } };

#define JEALOUSY_CODE { .name = "Jealousy (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = jealousy_blocks, .nblocks = (int)(sizeof jealousy_blocks / sizeof *jealousy_blocks), \
	.calls = jealousy_calls, .ncalls = (int)(sizeof jealousy_calls / sizeof *jealousy_calls), \
	.types = jealousy_types, .ntypes = (int)(sizeof jealousy_types / sizeof *jealousy_types) }
/* ---- NrthWind: BN5's support 0x15 (080E493D) as BN6's 0x3f ---- */

static const XvBlock nrthwind_blocks[] = {
	{ 0x080D1314, 0x080D13A2, XC_CODE + 0x580, 0x209CD15Eu },
	{ 0x080D13B4, 0x080D1402, XC_CODE + 0x610, 0x0D5320C1u },
	{ 0x080E48CC, 0x080E49D8, XC_CODE + 0x660, 0xF94916BBu },
	{ 0x080E4A10, 0x080E4A26, XC_CODE + 0x770, 0x552B34D2u },
};
static const XvData nrthwind_data[] = {
	{ 0x080D1322, 0x080D1324, XV_RAW },
	{ 0x080D1324, 0x080D1328, XV_POOL },
	{ 0x080D1328, 0x080D1334, XV_TABLE },
	{ 0x080E48DA, 0x080E48DC, XV_RAW },
	{ 0x080E48DC, 0x080E48E0, XV_POOL },
	{ 0x080E48E0, 0x080E48EC, XV_TABLE },
	{ 0x080E48FA, 0x080E48FC, XV_RAW },
	{ 0x080E48FC, 0x080E4900, XV_POOL },
	{ 0x080E4900, 0x080E4910, XV_TABLE },
	{ 0x080E495E, 0x080E4960, XV_RAW },
	{ 0x080E496E, 0x080E4970, XV_RAW },
	{ 0x080E4970, 0x080E4974, XV_POOL },
	{ 0x080E4974, 0x080E4980, XV_TABLE },
	{ 0x080E49D0, 0x080E49D8, XV_POOL },
};
static const XvPair nrthwind_calls[] = {
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08001490, 0x0800151C },   /* map:calls+bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080E49D8, 0x080E5C00 },   /* map:bytes, SAME */
};
static const XvPair nrthwind_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080D13A3, 0x080D1507 },
	{ 0x080E49D9, 0x080E5C01 },
	{ 0x080E4A09, 0x080E5C31 },
};
static const XvType nrthwind_types[] = { { 3, 0x5A, XV_TYPE_MOVED }, { 4, 0x39, XV_TYPE_MOVED }, { 4, 0x3A, XV_TYPE_MOVED } };

#define NRTHWIND_CODE { .name = "NrthWind (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = nrthwind_blocks, .nblocks = (int)(sizeof nrthwind_blocks / sizeof *nrthwind_blocks), \
	.data = nrthwind_data, .ndata = (int)(sizeof nrthwind_data / sizeof *nrthwind_data), \
	.calls = nrthwind_calls, .ncalls = (int)(sizeof nrthwind_calls / sizeof *nrthwind_calls), \
	.words = nrthwind_words, .nwords = (int)(sizeof nrthwind_words / sizeof *nrthwind_words), \
	.types = nrthwind_types, .ntypes = (int)(sizeof nrthwind_types / sizeof *nrthwind_types) }
/* ---- MetaGel: BN5's support 0x6 (080E2F85) as BN6's 0x30 ---- */

static const XvBlock metagel_blocks[] = {
	{ 0x080CE114, 0x080CE18C, XC_CODE + 0x790, 0x3D5FC9E7u },
	{ 0x080CE2FA, 0x080CE31C, XC_CODE + 0x812, 0x1A5C2F8Fu },
	{ 0x080E2E80, 0x080E2EE4, XC_CODE + 0x840, 0xD70534B7u },
	{ 0x080E2F0C, 0x080E2F5E, XC_CODE + 0x8B0, 0x2070918Au },
	{ 0x080E2F84, 0x080E2FA6, XC_CODE + 0x910, 0xF0583FFDu },
};
static const XvData metagel_data[] = {
	{ 0x080CE122, 0x080CE124, XV_RAW },
	{ 0x080CE124, 0x080CE128, XV_POOL },
	{ 0x080CE128, 0x080CE134, XV_TABLE },
	{ 0x080CE182, 0x080CE184, XV_RAW },
	{ 0x080CE184, 0x080CE18C, XV_POOL },
	{ 0x080E2E8E, 0x080E2E90, XV_RAW },
	{ 0x080E2E90, 0x080E2E94, XV_POOL },
	{ 0x080E2E94, 0x080E2EA0, XV_TABLE },
	{ 0x080E2EAE, 0x080E2EB0, XV_RAW },
	{ 0x080E2EB0, 0x080E2EB4, XV_POOL },
	{ 0x080E2EB4, 0x080E2EC4, XV_TABLE },
	{ 0x080E2ED2, 0x080E2ED4, XV_RAW },
	{ 0x080E2ED4, 0x080E2ED8, XV_POOL },
	{ 0x080E2ED8, 0x080E2EE4, XV_TABLE },
};
static const XvPair metagel_calls[] = {
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080CE18C, 0x080CE328 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800BA2C, 0x0800D4D0 },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair metagel_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080CE18D, 0x080CE329 },
	{ 0x080CE2F3, 0x080CE48F },
	{ 0x080E2EE5, 0x080E3F21 },
	{ 0x080E2F75, 0x080E3FB1 },
};
static const XvImm metagel_imms[] = {
	{ 0x080CE142, THUMB_MOVS, 2, 0, 0x26, 0xFF },   /* its sprite: list 3 0x26 in BN5, 0xff in BN6 (BN5's copied there) */
	{ 0x080CE170, THUMB_MOVS, 0, 0, 0x6, 0x59 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 */
	{ 0x080CE172, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 (its high part) */
};
static const XvSprite metagel_sprites[] = {
	{ 3, 0x26, 3, 0xFF, XC_ART + 0x4000, 0x1800 },
};
static const XvType metagel_types[] = { { 3, 0x45, XV_TYPE_MOVED }, { 4, 0x21, XV_TYPE_MOVED } };
static const XcSong metagel_songs[] = { { 0x105, 0x59 } };

#define METAGEL_CODE { .name = "MetaGel (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = metagel_blocks, .nblocks = (int)(sizeof metagel_blocks / sizeof *metagel_blocks), \
	.data = metagel_data, .ndata = (int)(sizeof metagel_data / sizeof *metagel_data), \
	.calls = metagel_calls, .ncalls = (int)(sizeof metagel_calls / sizeof *metagel_calls), \
	.words = metagel_words, .nwords = (int)(sizeof metagel_words / sizeof *metagel_words), \
	.imms = metagel_imms, .nimms = (int)(sizeof metagel_imms / sizeof *metagel_imms), \
	.sprites = metagel_sprites, .nsprites = (int)(sizeof metagel_sprites / sizeof *metagel_sprites), \
	.types = metagel_types, .ntypes = (int)(sizeof metagel_types / sizeof *metagel_types) }
/* ---- Blinder: BN5's support 0x8 (080E3229) as BN6's 0x32 ---- */

static const XvBlock blinder_blocks[] = {
	{ 0x080E1118, 0x080E125C, XC_CODE + 0x940, 0xD30DB034u },
	{ 0x080E3138, 0x080E3198, XC_CODE + 0xA90, 0x9C08FE6Bu },
	{ 0x080E31C0, 0x080E324A, XC_CODE + 0xAF0, 0x159366D2u },
};
static const XvData blinder_data[] = {
	{ 0x080E1128, 0x080E112C, XV_POOL },
	{ 0x080E112C, 0x080E1134, XV_TABLE },
	{ 0x080E11A2, 0x080E11A4, XV_RAW },
	{ 0x080E11A4, 0x080E11A8, XV_POOL },
	{ 0x080E11A8, 0x080E11B0, XV_RAW },
	{ 0x080E11B0, 0x080E11B8, XV_POOL },
	{ 0x080E1234, 0x080E1240, XV_POOL },
	{ 0x080E3146, 0x080E3148, XV_RAW },
	{ 0x080E3148, 0x080E314C, XV_POOL },
	{ 0x080E314C, 0x080E3158, XV_TABLE },
	{ 0x080E3166, 0x080E3168, XV_RAW },
	{ 0x080E3168, 0x080E316C, XV_POOL },
	{ 0x080E316C, 0x080E317C, XV_TABLE },
	{ 0x080E318A, 0x080E318C, XV_RAW },
	{ 0x080E318C, 0x080E3190, XV_POOL },
	{ 0x080E3190, 0x080E3198, XV_TABLE },
	{ 0x080E3212, 0x080E3214, XV_RAW },
	{ 0x080E3214, 0x080E321C, XV_POOL },
	{ 0x080E321C, 0x080E3224, XV_RAW },
	{ 0x080E3224, 0x080E3228, XV_POOL },
};
static const XvPair blinder_calls[] = {
	{ 0x08008A1C, 0x0800A03C },   /* project:cangard, LAYOUT */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x080022E8, 0x08002378 },   /* map:bytes, SAME */
	{ 0x0800230A, 0x0800239A },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x08002C1C, 0x08002DB0 },   /* map:bytes, SAME */
};
static const XvPair blinder_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080E3199, 0x080E41D5 },
};
static const XvImm blinder_imms[] = {
	{ 0x080E31D2, THUMB_MOVS, 0, 0, 0xBC, 0x55 },   /* its sound 0xbc: BN5's copied to BN6's slot 0x55 */
};
static const XvNumber blinder_numbers[] = {
	{ 0x080E11B4, 0x03003B60, 0x03003B60 },
	{ 0x080E1238, 0x03003B60, 0x03003B60 },
	{ 0x080E123C, 0x03003750, 0x03003750 },
};
static const XvType blinder_types[] = { { 4, 0x0A, XV_TYPE_MOVED }, { 4, 0x23, XV_TYPE_MOVED } };
static const XcSong blinder_songs[] = { { 0xBC, 0x55 } };

#define BLINDER_CODE { .name = "Blinder (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = blinder_blocks, .nblocks = (int)(sizeof blinder_blocks / sizeof *blinder_blocks), \
	.data = blinder_data, .ndata = (int)(sizeof blinder_data / sizeof *blinder_data), \
	.calls = blinder_calls, .ncalls = (int)(sizeof blinder_calls / sizeof *blinder_calls), \
	.words = blinder_words, .nwords = (int)(sizeof blinder_words / sizeof *blinder_words), \
	.imms = blinder_imms, .nimms = (int)(sizeof blinder_imms / sizeof *blinder_imms), \
	.numbers = blinder_numbers, .nnumbers = (int)(sizeof blinder_numbers / sizeof *blinder_numbers), \
	.types = blinder_types, .ntypes = (int)(sizeof blinder_types / sizeof *blinder_types) }
/* ---- Skully: BN5's attack 0x55 (080EFD19) as BN6's 0xa5 ---- */

static const XvBlock skully_blocks[] = {
	{ 0x080D7378, 0x080D750C, XC_CODE + 0xB80, 0x629A4B6Au },
	{ 0x080EFD18, 0x080EFDB8, XC_CODE + 0xD20, 0x1AAC3C6Eu },
};
static const XvData skully_data[] = {
	{ 0x080D738A, 0x080D738C, XV_RAW },
	{ 0x080D738C, 0x080D7390, XV_POOL },
	{ 0x080D7390, 0x080D739C, XV_TABLE },
	{ 0x080D74B6, 0x080D74B8, XV_RAW },
	{ 0x080D74B8, 0x080D74BC, XV_POOL },
	{ 0x080D74BC, 0x080D74C4, XV_RAW },
	{ 0x080D7504, 0x080D750C, XV_POOL },
	{ 0x080EFD26, 0x080EFD28, XV_RAW },
	{ 0x080EFD28, 0x080EFD2C, XV_POOL },
	{ 0x080EFD2C, 0x080EFD34, XV_TABLE },
};
static const XvPair skully_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08017054, 0x0801A258 },   /* map:bytes, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair skully_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm skully_imms[] = {
	{ 0x080D73E8, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080EFD4A, THUMB_MOVS, 0, 0, 0xB7, 0x61 },   /* its sound 0xb7: BN5's copied to BN6's slot 0x61 */
};
static const XvNumber skully_numbers[] = {
	{ 0x080D7504, 0x01001050, 0x010010FE },
	{ 0x080D7508, 0x04050300, 0x04050300 },
};
static const XvSprite skully_sprites[] = {
	{ 4, 0x50, 4, 0xFE, XC_ART + 0x5800, 0x800 },
};
static const XvType skully_types[] = { { 3, 0x88, XV_TYPE_MOVED } };
static const XcSong skully_songs[] = { { 0xB7, 0x61 } };

#define SKULLY_CODE { .name = "Skully (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = skully_blocks, .nblocks = (int)(sizeof skully_blocks / sizeof *skully_blocks), \
	.data = skully_data, .ndata = (int)(sizeof skully_data / sizeof *skully_data), \
	.calls = skully_calls, .ncalls = (int)(sizeof skully_calls / sizeof *skully_calls), \
	.words = skully_words, .nwords = (int)(sizeof skully_words / sizeof *skully_words), \
	.imms = skully_imms, .nimms = (int)(sizeof skully_imms / sizeof *skully_imms), \
	.numbers = skully_numbers, .nnumbers = (int)(sizeof skully_numbers / sizeof *skully_numbers), \
	.sprites = skully_sprites, .nsprites = (int)(sizeof skully_sprites / sizeof *skully_sprites), \
	.types = skully_types, .ntypes = (int)(sizeof skully_types / sizeof *skully_types) }
/* ---- DrilArm: BN5's attack 0x4f (080EF579) as BN6's 0x9f ---- */

static const XvBlock drilarm_blocks[] = {
	{ 0x080D41C8, 0x080D42D2, XC_CODE + 0xDC0, 0xFCA927A0u },
	{ 0x080EF578, 0x080EF652, XC_CODE + 0xED0, 0x717885B5u },
};
static const XvData drilarm_data[] = {
	{ 0x080D41D6, 0x080D41D8, XV_RAW },
	{ 0x080D41D8, 0x080D41DC, XV_POOL },
	{ 0x080D41DC, 0x080D41E8, XV_TABLE },
	{ 0x080EF586, 0x080EF588, XV_RAW },
	{ 0x080EF588, 0x080EF58C, XV_POOL },
	{ 0x080EF58C, 0x080EF598, XV_TABLE },
};
static const XvPair drilarm_calls[] = {
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x080D42E0, 0x080D4430 },   /* map:bytes, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x080172CE, 0x0801A4D0 },   /* map:bytes, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080EA0BA, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
};
static const XvPair drilarm_words[] = {
	{ 0x080138EB, 0x08016C8B },
	{ 0x080EF653, 0x080EE75D },
};
static const XvImm drilarm_imms[] = {
	{ 0x080D426C, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvType drilarm_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0x71, XV_TYPE_MOVED } };

#define DRILARM_CODE { .name = "DrilArm (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = drilarm_blocks, .nblocks = (int)(sizeof drilarm_blocks / sizeof *drilarm_blocks), \
	.data = drilarm_data, .ndata = (int)(sizeof drilarm_data / sizeof *drilarm_data), \
	.calls = drilarm_calls, .ncalls = (int)(sizeof drilarm_calls / sizeof *drilarm_calls), \
	.words = drilarm_words, .nwords = (int)(sizeof drilarm_words / sizeof *drilarm_words), \
	.imms = drilarm_imms, .nimms = (int)(sizeof drilarm_imms / sizeof *drilarm_imms), \
	.types = drilarm_types, .ntypes = (int)(sizeof drilarm_types / sizeof *drilarm_types) }
/* ---- RainyDay: BN5's support 0x3d (080E91EF) as BN6's 0x67 ---- */

static const XvBlock rainyday_blocks[] = {
	{ 0x080D9890, 0x080D9AC0, XC_CODE + 0xFB0, 0xE8DC8FA0u },
	{ 0x080E9174, 0x080E9270, XC_CODE + 0x11E0, 0x20408A31u },
};
static const XvData rainyday_data[] = {
	{ 0x080D98A2, 0x080D98A4, XV_RAW },
	{ 0x080D98A4, 0x080D98A8, XV_POOL },
	{ 0x080D98A8, 0x080D98B4, XV_TABLE },
	{ 0x080D98E6, 0x080D98E8, XV_RAW },
	{ 0x080D98E8, 0x080D98EC, XV_POOL },
	{ 0x080D98EC, 0x080D98FC, XV_TABLE },
	{ 0x080D9AB8, 0x080D9AC0, XV_POOL },
	{ 0x080E9182, 0x080E9184, XV_RAW },
	{ 0x080E9184, 0x080E9188, XV_POOL },
	{ 0x080E9188, 0x080E9194, XV_TABLE },
	{ 0x080E91A2, 0x080E91A4, XV_RAW },
	{ 0x080E91A4, 0x080E91A8, XV_POOL },
	{ 0x080E91A8, 0x080E91B8, XV_TABLE },
	{ 0x080E9264, 0x080E9268, XV_POOL },
	{ 0x080E9268, 0x080E9270, XV_RAW },
};
static const XvPair rainyday_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08018926, 0x0801BE2A },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
};
static const XvPair rainyday_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
};
static const XvImm rainyday_imms[] = {
	{ 0x080D996E, THUMB_MOVS, 4, 0, 0x61, 0xFF },   /* its effect: 0x61 in BN5, 0xff in BN6 */
	{ 0x080D99BC, THUMB_MOVS, 4, 0, 0x29, 0x3B },   /* its effect: 0x29 in BN5, 0x3b in BN6 */
	{ 0x080D9A88, THUMB_CMP, 1, 0, 0xA, 0xE },   /* a panel's type compared with BN5's 0xa: BN6's 0xe */
};
static const XvNumber rainyday_numbers[] = {
	{ 0x080D9AB8, 0x01000C36, 0x01000CFE },
	{ 0x080D9ABC, 0x04050201, 0x04050201 },
};
static const XvSprite rainyday_sprites[] = {
	{ 3, 0x36, 3, 0xFE, XC_ART + 0x6000, 0x1000 },
	{ 3, 0x37, 3, 0xFD, XC_ART + 0x7000, 0x1000 },
};
static const XvId rainyday_effects[] = { { 0x61, 0xFF } };
static const XvType rainyday_types[] = { { 3, 0x97, XV_TYPE_MOVED }, { 4, 0x75, XV_TYPE_MOVED } };

#define RAINYDAY_CODE { .name = "RainyDay (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = rainyday_blocks, .nblocks = (int)(sizeof rainyday_blocks / sizeof *rainyday_blocks), \
	.data = rainyday_data, .ndata = (int)(sizeof rainyday_data / sizeof *rainyday_data), \
	.calls = rainyday_calls, .ncalls = (int)(sizeof rainyday_calls / sizeof *rainyday_calls), \
	.words = rainyday_words, .nwords = (int)(sizeof rainyday_words / sizeof *rainyday_words), \
	.imms = rainyday_imms, .nimms = (int)(sizeof rainyday_imms / sizeof *rainyday_imms), \
	.numbers = rainyday_numbers, .nnumbers = (int)(sizeof rainyday_numbers / sizeof *rainyday_numbers), \
	.sprites = rainyday_sprites, .nsprites = (int)(sizeof rainyday_sprites / sizeof *rainyday_sprites), \
	.effects = rainyday_effects, .neffects = (int)(sizeof rainyday_effects / sizeof *rainyday_effects), \
	.types = rainyday_types, .ntypes = (int)(sizeof rainyday_types / sizeof *rainyday_types) }
/* ---- WoodNos: BN5's attack 0x28 (080ED36F) as BN6's 0x78 ---- */

static const XvBlock woodnos_blocks[] = {
	{ 0x080DB0AC, 0x080DB340, XC_CODE + 0x12E0, 0xC9E8AF0Eu },
	{ 0x080ED36E, 0x080ED410, XC_CODE + 0x1582, 0x9566F586u },
};
static const XvData woodnos_data[] = {
	{ 0x080DB0BE, 0x080DB0C0, XV_RAW },
	{ 0x080DB0C0, 0x080DB0C4, XV_POOL },
	{ 0x080DB0C4, 0x080DB0D0, XV_TABLE },
	{ 0x080DB126, 0x080DB128, XV_RAW },
	{ 0x080DB128, 0x080DB12C, XV_POOL },
	{ 0x080DB12C, 0x080DB130, XV_TABLE },
	{ 0x080DB1E6, 0x080DB1E8, XV_RAW },
	{ 0x080DB1E8, 0x080DB1EC, XV_POOL },
	{ 0x080DB1EC, 0x080DB1F4, XV_RAW },
	{ 0x080DB200, 0x080DB20C, XV_POOL },
	{ 0x080DB21E, 0x080DB220, XV_RAW },
	{ 0x080DB220, 0x080DB224, XV_POOL },
	{ 0x080DB224, 0x080DB230, XV_TABLE },
	{ 0x080DB28C, 0x080DB290, XV_POOL },
	{ 0x080DB290, 0x080DB298, XV_TABLE },
	{ 0x080DB336, 0x080DB338, XV_RAW },
	{ 0x080DB338, 0x080DB340, XV_POOL },
	{ 0x080ED37C, 0x080ED380, XV_POOL },
	{ 0x080ED380, 0x080ED388, XV_TABLE },
};
static const XvPair woodnos_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08016C3A, 0x0801A146 },   /* project:families, DIFF (audited) */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08018926, 0x0801BE2A },   /* map:bytes, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080EBB96, 0x08E00C92 },   /* a helper, HELPER */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair woodnos_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm woodnos_imms[] = {
	{ 0x080DB134, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvNumber woodnos_numbers[] = {
	{ 0x080DB200, 0x01000C54, 0x01000CFC },
	{ 0x080DB204, 0x04050100, 0x04050100 },
	{ 0x080DB338, 0x00001021, 0x0000106C },
	{ 0x080DB33C, 0x04050401, 0x04050401 },
};
static const XvSprite woodnos_sprites[] = {
	{ 3, 0x54, 3, 0xFC, XC_ART + 0x8000, 0x800 },
};
static const XvType woodnos_types[] = { { 3, 0xA6, XV_TYPE_MOVED }, { 3, 0xA7, XV_TYPE_MOVED } };

#define WOODNOS_CODE { .name = "WoodNos (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = woodnos_blocks, .nblocks = (int)(sizeof woodnos_blocks / sizeof *woodnos_blocks), \
	.data = woodnos_data, .ndata = (int)(sizeof woodnos_data / sizeof *woodnos_data), \
	.calls = woodnos_calls, .ncalls = (int)(sizeof woodnos_calls / sizeof *woodnos_calls), \
	.words = woodnos_words, .nwords = (int)(sizeof woodnos_words / sizeof *woodnos_words), \
	.imms = woodnos_imms, .nimms = (int)(sizeof woodnos_imms / sizeof *woodnos_imms), \
	.numbers = woodnos_numbers, .nnumbers = (int)(sizeof woodnos_numbers / sizeof *woodnos_numbers), \
	.sprites = woodnos_sprites, .nsprites = (int)(sizeof woodnos_sprites / sizeof *woodnos_sprites), \
	.types = woodnos_types, .ntypes = (int)(sizeof woodnos_types / sizeof *woodnos_types) }
/* ---- CactBal: BN5's attack 0x48 (080EF1DD) as BN6's 0x98 ---- */

static const XvBlock cactbal_blocks[] = {
	{ 0x080D1B70, 0x080D1E68, XC_CODE + 0x1630, 0xC04F9A8Fu },
	{ 0x080EF1DC, 0x080EF270, XC_CODE + 0x1930, 0x7E59DE88u },
};
static const XvData cactbal_data[] = {
	{ 0x080D1B82, 0x080D1B84, XV_RAW },
	{ 0x080D1B84, 0x080D1B88, XV_POOL },
	{ 0x080D1B88, 0x080D1B94, XV_TABLE },
	{ 0x080D1C30, 0x080D1C34, XV_POOL },
	{ 0x080D1C34, 0x080D1C40, XV_TABLE },
	{ 0x080D1E58, 0x080D1E68, XV_POOL },
	{ 0x080EF1EA, 0x080EF1EC, XV_RAW },
	{ 0x080EF1EC, 0x080EF1F0, XV_POOL },
	{ 0x080EF1F0, 0x080EF1F8, XV_TABLE },
};
static const XvPair cactbal_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016C3A, 0x0801A146 },   /* project:families, DIFF (audited) */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080012CC, 0x08001330 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080EBB96, 0x08E00C92 },   /* a helper, HELPER */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair cactbal_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm cactbal_imms[] = {
	{ 0x080D1BE0, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D1C44, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D1CE8, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D1D9C, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvNumber cactbal_numbers[] = {
	{ 0x080D1E58, 0x00041030, 0x000410FD },
	{ 0x080D1E5C, 0x04050100, 0x04050100 },
};
static const XvSprite cactbal_sprites[] = {
	{ 4, 0x30, 4, 0xFD, XC_ART + 0x8800, 0x1800 },
};
static const XvType cactbal_types[] = { { 3, 0x5E, XV_TYPE_MOVED } };

#define CACTBAL_CODE { .name = "CactBal (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = cactbal_blocks, .nblocks = (int)(sizeof cactbal_blocks / sizeof *cactbal_blocks), \
	.data = cactbal_data, .ndata = (int)(sizeof cactbal_data / sizeof *cactbal_data), \
	.calls = cactbal_calls, .ncalls = (int)(sizeof cactbal_calls / sizeof *cactbal_calls), \
	.words = cactbal_words, .nwords = (int)(sizeof cactbal_words / sizeof *cactbal_words), \
	.imms = cactbal_imms, .nimms = (int)(sizeof cactbal_imms / sizeof *cactbal_imms), \
	.numbers = cactbal_numbers, .nnumbers = (int)(sizeof cactbal_numbers / sizeof *cactbal_numbers), \
	.sprites = cactbal_sprites, .nsprites = (int)(sizeof cactbal_sprites / sizeof *cactbal_sprites), \
	.types = cactbal_types, .ntypes = (int)(sizeof cactbal_types / sizeof *cactbal_types) }
/* ---- SpShake: BN5's attack 0x51 (080EF733) as BN6's 0xa1 ---- */

static const XvBlock spshake_blocks[] = {
	{ 0x080EF732, 0x080EF7CA, XC_CODE + 0x19D2, 0x7779DD86u },
};
static const XvData spshake_data[] = {
	{ 0x080EF740, 0x080EF744, XV_POOL },
	{ 0x080EF744, 0x080EF74C, XV_TABLE },
};
static const XvPair spshake_calls[] = {
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080EBB96, 0x08E00C92 },   /* a helper, HELPER */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080D3286, 0x08E00F36 },   /* a helper, HELPER */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};

#define SPSHAKE_CODE { .name = "SpShake (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = spshake_blocks, .nblocks = (int)(sizeof spshake_blocks / sizeof *spshake_blocks), \
	.data = spshake_data, .ndata = (int)(sizeof spshake_data / sizeof *spshake_data), \
	.calls = spshake_calls, .ncalls = (int)(sizeof spshake_calls / sizeof *spshake_calls) }
/* ---- Pulsar: BN5's attack 0x52 (080EF7CB) as BN6's 0xa2 ---- */

static const XvBlock pulsar_blocks[] = {
	{ 0x080D33B8, 0x080D3570, XC_CODE + 0x1A70, 0xB5B961B7u },
	{ 0x080EF7CA, 0x080EF872, XC_CODE + 0x1C32, 0x043CE56Fu },
};
static const XvData pulsar_data[] = {
	{ 0x080D33CA, 0x080D33CC, XV_RAW },
	{ 0x080D33CC, 0x080D33D0, XV_POOL },
	{ 0x080D33D0, 0x080D33DC, XV_TABLE },
	{ 0x080D34C4, 0x080D34C8, XV_POOL },
	{ 0x080D34C8, 0x080D34D0, XV_TABLE },
	{ 0x080D3548, 0x080D354C, XV_POOL },
	{ 0x080D356C, 0x080D3570, XV_POOL },
	{ 0x080EF7D8, 0x080EF7DC, XV_POOL },
	{ 0x080EF7DC, 0x080EF7E4, XV_TABLE },
	{ 0x080EF83E, 0x080EF840, XV_RAW },
	{ 0x080EF840, 0x080EF844, XV_POOL },
};
static const XvPair pulsar_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08017054, 0x0801A258 },   /* map:bytes, SAME */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800B380, 0x0800CCBE },   /* project:research, DIFF (audited) */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080EBB96, 0x08E00C92 },   /* a helper, HELPER */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair pulsar_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm pulsar_imms[] = {
	{ 0x080D33E4, THUMB_MOVS, 2, 0, 0x3A, 0xFC },   /* its sprite: list 4 0x3a in BN5, 0xfc in BN6 (BN5's copied there) */
	{ 0x080D3476, THUMB_LDR, 0, 1, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D3514, THUMB_ADDS, 4, 0, 0x56, 0xFE },   /* its effect: 0x56 in BN5, 0xfe in BN6 */
};
static const XvNumber pulsar_numbers[] = {
	{ 0x080D3548, 0x0405FF10, 0x0405FF10 },
	{ 0x080D356C, 0x03800000, 0x03800000 },
};
static const XvSprite pulsar_sprites[] = {
	{ 4, 0x3A, 4, 0xFC, XC_ART + 0xA000, 0x800 },
	{ 4, 0x3B, 4, 0xFB, XC_ART + 0xA800, 0x1000 },
};
static const XvId pulsar_effects[] = { { 0x56, 0xFE } };
static const XvType pulsar_types[] = { { 3, 0x6A, XV_TYPE_MOVED } };

#define PULSAR_CODE { .name = "Pulsar (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = pulsar_blocks, .nblocks = (int)(sizeof pulsar_blocks / sizeof *pulsar_blocks), \
	.data = pulsar_data, .ndata = (int)(sizeof pulsar_data / sizeof *pulsar_data), \
	.calls = pulsar_calls, .ncalls = (int)(sizeof pulsar_calls / sizeof *pulsar_calls), \
	.words = pulsar_words, .nwords = (int)(sizeof pulsar_words / sizeof *pulsar_words), \
	.imms = pulsar_imms, .nimms = (int)(sizeof pulsar_imms / sizeof *pulsar_imms), \
	.numbers = pulsar_numbers, .nnumbers = (int)(sizeof pulsar_numbers / sizeof *pulsar_numbers), \
	.sprites = pulsar_sprites, .nsprites = (int)(sizeof pulsar_sprites / sizeof *pulsar_sprites), \
	.effects = pulsar_effects, .neffects = (int)(sizeof pulsar_effects / sizeof *pulsar_effects), \
	.types = pulsar_types, .ntypes = (int)(sizeof pulsar_types / sizeof *pulsar_types) }
/* ---- MrkCan: BN5's attack 0x4e (080EF441) as BN6's 0x9e ---- */

static const XvBlock mrkcan_blocks[] = {
	{ 0x080E5580, 0x080E57B4, XC_CODE + 0x1CE0, 0xD17D0F24u },
	{ 0x080EF440, 0x080EF578, XC_CODE + 0x1F20, 0x35D98A37u },
};
static const XvData mrkcan_data[] = {
	{ 0x080E5592, 0x080E5594, XV_RAW },
	{ 0x080E5594, 0x080E5598, XV_POOL },
	{ 0x080E5598, 0x080E55A4, XV_TABLE },
	{ 0x080E5602, 0x080E5604, XV_RAW },
	{ 0x080E5604, 0x080E5608, XV_POOL },
	{ 0x080E5608, 0x080E5610, XV_RAW },
	{ 0x080E561E, 0x080E5620, XV_RAW },
	{ 0x080E5620, 0x080E5624, XV_POOL },
	{ 0x080E5624, 0x080E562C, XV_TABLE },
	{ 0x080E5792, 0x080E5794, XV_RAW },
	{ 0x080E5794, 0x080E57B4, XV_POOL },
	{ 0x080EF44E, 0x080EF450, XV_RAW },
	{ 0x080EF450, 0x080EF454, XV_POOL },
	{ 0x080EF454, 0x080EF460, XV_TABLE },
	{ 0x080EF518, 0x080EF51C, XV_POOL },
	{ 0x080EF55C, 0x080EF560, XV_POOL },
	{ 0x080EF560, 0x080EF578, XV_RAW },
};
static const XvPair mrkcan_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x08018926, 0x0801BE2A },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800C658, 0x0800E258 },   /* map:bytes, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
};
static const XvPair mrkcan_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x08005CD0, 0x080065E0 },
	{ 0x08005D50, 0x08006660 },
};
static const XvImm mrkcan_imms[] = {
	{ 0x080E56FE, THUMB_MOVS, 0, 0, 0xBD, 0x4F },   /* its sound 0xbd: BN5's copied to BN6's slot 0x4f */
};
static const XvNumber mrkcan_numbers[] = {
	{ 0x080E5794, 0x00001024, 0x000010FA },
	{ 0x080E57AC, 0x0405FF01, 0x0405FF01 },
	{ 0x080EF518, 0x04050701, 0x04050701 },
};
static const XvSprite mrkcan_sprites[] = {
	{ 4, 0x24, 4, 0xFA, XC_ART + 0xB800, 0x800 },
};
static const XvType mrkcan_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 4, 0x44, XV_TYPE_MOVED } };
static const XcSong mrkcan_songs[] = { { 0xBD, 0x4F } };

#define MRKCAN_CODE { .name = "MrkCan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = mrkcan_blocks, .nblocks = (int)(sizeof mrkcan_blocks / sizeof *mrkcan_blocks), \
	.data = mrkcan_data, .ndata = (int)(sizeof mrkcan_data / sizeof *mrkcan_data), \
	.calls = mrkcan_calls, .ncalls = (int)(sizeof mrkcan_calls / sizeof *mrkcan_calls), \
	.words = mrkcan_words, .nwords = (int)(sizeof mrkcan_words / sizeof *mrkcan_words), \
	.imms = mrkcan_imms, .nimms = (int)(sizeof mrkcan_imms / sizeof *mrkcan_imms), \
	.numbers = mrkcan_numbers, .nnumbers = (int)(sizeof mrkcan_numbers / sizeof *mrkcan_numbers), \
	.sprites = mrkcan_sprites, .nsprites = (int)(sizeof mrkcan_sprites / sizeof *mrkcan_sprites), \
	.types = mrkcan_types, .ntypes = (int)(sizeof mrkcan_types / sizeof *mrkcan_types) }
/* ---- SideBub: BN5's attack 0x1c (080EC91B) as BN6's 0x6c ---- */

static const XvBlock sidebub_blocks[] = {
	{ 0x08016B96, 0x08016BBC, XC_CODE + 0x2062, 0xA53A3BEFu },
	{ 0x080C5386, 0x080C53DE, XC_CODE + 0x2092, 0x4A1B50AFu },
	{ 0x080D856C, 0x080D87D0, XC_CODE + 0x20F0, 0x7524551Eu },
	{ 0x080EC91A, 0x080EC9E0, XC_CODE + 0x2362, 0xE2038DC0u },
};
static const XvData sidebub_data[] = {
	{ 0x080D857E, 0x080D8580, XV_RAW },
	{ 0x080D8580, 0x080D8584, XV_POOL },
	{ 0x080D8584, 0x080D8590, XV_TABLE },
	{ 0x080D86F6, 0x080D86F8, XV_RAW },
	{ 0x080D86F8, 0x080D86FC, XV_POOL },
	{ 0x080D86FC, 0x080D8708, XV_TABLE },
	{ 0x080D8796, 0x080D8798, XV_RAW },
	{ 0x080D8798, 0x080D879C, XV_POOL },
	{ 0x080D879C, 0x080D87A2, XV_RAW },
	{ 0x080D87CA, 0x080D87CC, XV_RAW },
	{ 0x080D87CC, 0x080D87D0, XV_POOL },
	{ 0x080EC928, 0x080EC92C, XV_POOL },
	{ 0x080EC92C, 0x080EC934, XV_TABLE },
};
static const XvPair sidebub_calls[] = {
	{ 0x08016BBC, 0x0801A0BA },   /* search, SAME */
	{ 0x080165E4, 0x08019F44 },   /* project:families, DIFF (audited) */
	{ 0x0800CE1E, 0x0800EB9E },   /* map:calls, LAYOUT */
	{ 0x0800C7CC, 0x0800E3BE },   /* map:calls, DIFF (audited) */
	{ 0x08002C44, 0x08002DD8 },   /* map:bytes, SAME */
	{ 0x08002C1C, 0x08002DB0 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080187A2, 0x0801BCA6 },   /* map:bytes, SAME */
	{ 0x080138EA, 0x08016C8A },   /* project:cangard, DIFF (audited) */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x080C5FCE, XN_MORE + 0x82DA },   /* the Navis' copy, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080EBB96, 0x08E00C92 },   /* a helper, HELPER */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvImm sidebub_imms[] = {
	{ 0x080D85AA, THUMB_MOVS, 2, 0, 0x41, 0xBA },   /* its sprite: list 4 0x41 in BN5, 0xba in BN6 (BN5's copied there) */
	{ 0x080D869A, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvType sidebub_types[] = { { 3, 0x8F, XV_TYPE_MOVED } };

#define SIDEBUB_CODE { .name = "SideBub (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = sidebub_blocks, .nblocks = (int)(sizeof sidebub_blocks / sizeof *sidebub_blocks), \
	.data = sidebub_data, .ndata = (int)(sizeof sidebub_data / sizeof *sidebub_data), \
	.calls = sidebub_calls, .ncalls = (int)(sizeof sidebub_calls / sizeof *sidebub_calls), \
	.imms = sidebub_imms, .nimms = (int)(sizeof sidebub_imms / sizeof *sidebub_imms), \
	.types = sidebub_types, .ntypes = (int)(sizeof sidebub_types / sizeof *sidebub_types) }
/* ---- AqWhirl: BN5's attack 0x47 (080EF119) as BN6's 0x97 ---- */

static const XvBlock aqwhirl_blocks[] = {
	{ 0x080C5386, 0x080C53DE, XC_CODE + 0x2432, 0x4A1B50AFu },
	{ 0x080D17C8, 0x080D1B70, XC_CODE + 0x2490, 0xFEB7C3C6u },
	{ 0x080D9FCC, 0x080DA2C8, XC_CODE + 0x2840, 0x25761344u },
	{ 0x080DE9F8, 0x080DEDDC, XC_CODE + 0x2B40, 0xF9535385u },
	{ 0x080EF118, 0x080EF1B8, XC_CODE + 0x2F30, 0x21F7A2E1u },
};
static const XvData aqwhirl_data[] = {
	{ 0x080D17DA, 0x080D17DC, XV_RAW },
	{ 0x080D17DC, 0x080D17E0, XV_POOL },
	{ 0x080D17E0, 0x080D17EC, XV_TABLE },
	{ 0x080D188C, 0x080D1890, XV_POOL },
	{ 0x080D1890, 0x080D18A4, XV_TABLE },
	{ 0x080D1B5A, 0x080D1B5C, XV_RAW },
	{ 0x080D1B5C, 0x080D1B60, XV_POOL },
	{ 0x080D1B60, 0x080D1B68, XV_RAW },
	{ 0x080D1B68, 0x080D1B70, XV_POOL },
	{ 0x080D9FE4, 0x080D9FE8, XV_POOL },
	{ 0x080D9FE8, 0x080D9FF4, XV_TABLE },
	{ 0x080DA0B0, 0x080DA0B4, XV_POOL },
	{ 0x080DA0B4, 0x080DA0C4, XV_TABLE },
	{ 0x080DA27C, 0x080DA28E, XV_RAW },
	{ 0x080DA2B0, 0x080DA2C8, XV_POOL },
	{ 0x080DEA0A, 0x080DEA0C, XV_RAW },
	{ 0x080DEA0C, 0x080DEA10, XV_POOL },
	{ 0x080DEA10, 0x080DEA1C, XV_TABLE },
	{ 0x080DEADC, 0x080DEAE0, XV_POOL },
	{ 0x080DEAE0, 0x080DEAF0, XV_TABLE },
	{ 0x080DECD8, 0x080DECDC, XV_POOL },
	{ 0x080DECDC, 0x080DECEC, XV_RAW },
	{ 0x080DED26, 0x080DED28, XV_RAW },
	{ 0x080DED28, 0x080DED2C, XV_POOL },
	{ 0x080DED2C, 0x080DED34, XV_RAW },
	{ 0x080DEDC6, 0x080DEDC8, XV_RAW },
	{ 0x080DEDC8, 0x080DEDDC, XV_POOL },
	{ 0x080EF126, 0x080EF128, XV_RAW },
	{ 0x080EF128, 0x080EF12C, XV_POOL },
	{ 0x080EF12C, 0x080EF134, XV_TABLE },
	{ 0x080EF19E, 0x080EF1A0, XV_RAW },
	{ 0x080EF1A0, 0x080EF1AC, XV_POOL },
	{ 0x080EF1AC, 0x080EF1B8, XV_TABLE },
};
static const XvPair aqwhirl_calls[] = {
	{ 0x0800CE1E, 0x0800EB9E },   /* map:calls, LAYOUT */
	{ 0x0800C7CC, 0x0800E3BE },   /* map:calls, DIFF (audited) */
	{ 0x08002C44, 0x08002DD8 },   /* map:bytes, SAME */
	{ 0x08002C1C, 0x08002DB0 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x0800CB00, 0x0800E6E8 },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x0802EFFE, 0x0802EF5C },   /* map:bytes, SAME */
	{ 0x0800D586, 0x0800F656 },   /* map:bytes, SAME */
	{ 0x0800C64C, 0x0800E24C },   /* map:bytes, SAME */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x080EA0BA, 0x08E00C00 },   /* a stub, STUB */
	{ 0x0800D544, 0x0800F614 },   /* map:bytes, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800B290, 0x0800CBD8 },   /* map:bytes, SAME */
	{ 0x0800B374, 0x0800CCB2 },   /* map:bytes, SAME */
	{ 0x0800C658, 0x0800E258 },   /* map:bytes, SAME */
	{ 0x0800B6BE, 0x0800D0BC },   /* map:bytes, SAME */
	{ 0x080095E4, 0x0800AE54 },   /* map:bytes, SAME */
	{ 0x08016C56, 0x0801A166 },   /* project:cangard, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
};
static const XvPair aqwhirl_words[] = {
	{ 0x080138EB, 0x08016C8B },
	{ 0x080EF1B9, 0x080EF09D },
};
static const XvImm aqwhirl_imms[] = {
	{ 0x080D183C, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D1852, THUMB_MOVS, 2, 0, 0xA, 0xE },   /* a panel set to BN5's type 0xa: BN6's 0xe */
	{ 0x080DA060, THUMB_MOVS, 0, 0, 0x70, 0x5F },   /* its sound 0x70: BN5's copied to BN6's slot 0x5f */
	{ 0x080DA06A, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DA264, THUMB_MOVS, 4, 0, 0x4F, 0x43 },   /* its effect: 0x4f in BN5, 0x43 in BN6 */
	{ 0x080DEA74, THUMB_LDR, 1, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DEB3C, THUMB_MOVS, 1, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080DEC40, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
};
static const XvNumber aqwhirl_numbers[] = {
	{ 0x080D1B68, 0x01001008, 0x010010F8 },
	{ 0x080D1B6C, 0x04050300, 0x04050300 },
	{ 0x080DA2B0, 0x00000C29, 0x00000CFB },
	{ 0x080DA2C0, 0x0405FF10, 0x0405FF10 },
	{ 0x080DEDC8, 0x0000104F, 0x000010F9 },
	{ 0x080DEDCC, 0x04050100, 0x04050100 },
};
static const XvSprite aqwhirl_sprites[] = {
	{ 3, 0x29, 3, 0xFB, XC_ART + 0xC000, 0x1000 },
	{ 4, 0x4F, 4, 0xF9, XC_ART + 0xD000, 0x1800 },
	{ 4, 0x08, 4, 0xF8, XC_ART + 0xE800, 0x1000 },
};
static const XvType aqwhirl_types[] = { { 3, 0x5D, XV_TYPE_MOVED }, { 3, 0x9B, XV_TYPE_MOVED }, { 3, 0xC0, XV_TYPE_MOVED } };
static const XcSong aqwhirl_songs[] = { { 0x70, 0x5F } };

#define AQWHIRL_CODE { .name = "AqWhirl (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = aqwhirl_blocks, .nblocks = (int)(sizeof aqwhirl_blocks / sizeof *aqwhirl_blocks), \
	.data = aqwhirl_data, .ndata = (int)(sizeof aqwhirl_data / sizeof *aqwhirl_data), \
	.calls = aqwhirl_calls, .ncalls = (int)(sizeof aqwhirl_calls / sizeof *aqwhirl_calls), \
	.words = aqwhirl_words, .nwords = (int)(sizeof aqwhirl_words / sizeof *aqwhirl_words), \
	.imms = aqwhirl_imms, .nimms = (int)(sizeof aqwhirl_imms / sizeof *aqwhirl_imms), \
	.numbers = aqwhirl_numbers, .nnumbers = (int)(sizeof aqwhirl_numbers / sizeof *aqwhirl_numbers), \
	.sprites = aqwhirl_sprites, .nsprites = (int)(sizeof aqwhirl_sprites / sizeof *aqwhirl_sprites), \
	.types = aqwhirl_types, .ntypes = (int)(sizeof aqwhirl_types / sizeof *aqwhirl_types) }
/* ---- ZSaver: BN5's attack 0x34 (080EE113) as BN6's 0x84 ---- */

static const XvBlock zsaver_blocks[] = {
	{ 0x08012530, 0x08012704, XC_CODE + 0x2FD0, 0x2030EB14u },
	{ 0x080D0F2C, 0x080D102C, XC_CODE + 0x31B0, 0xA9630854u },
	{ 0x080D1052, 0x080D1068, XC_CODE + 0x32B2, 0x7A72073Bu },
	{ 0x080E36DC, 0x080E36F8, XC_CODE + 0x32D0, 0x5F51E73Au },
	{ 0x080EC120, 0x080EC1AC, XC_CODE + 0x32F0, 0x2FBBA38Cu },
	{ 0x080EE112, 0x080EE444, XC_CODE + 0x3382, 0x223BD6DEu },
};
static const XvData zsaver_data[] = {
	{ 0x080125B0, 0x080125B8, XV_POOL },
	{ 0x080125B8, 0x080125C0, XV_RAW },
	{ 0x080125C0, 0x080125CC, XV_RAW },
	{ 0x080126C0, 0x080126C8, XV_POOL },
	{ 0x080126C8, 0x080126D0, XV_RAW },
	{ 0x080126D0, 0x080126FC, XV_RAW },
	{ 0x080126FC, 0x08012704, XV_POOL },
	{ 0x080D0F3A, 0x080D0F3C, XV_RAW },
	{ 0x080D0F3C, 0x080D0F40, XV_POOL },
	{ 0x080D0F40, 0x080D0F4C, XV_TABLE },
	{ 0x080D0FD8, 0x080D0FDC, XV_POOL },
	{ 0x080D0FDC, 0x080D0FE4, XV_RAW },
	{ 0x080D1028, 0x080D102C, XV_POOL },
	{ 0x080EE120, 0x080EE124, XV_POOL },
	{ 0x080EE124, 0x080EE138, XV_TABLE },
	{ 0x080EE1E8, 0x080EE1F0, XV_RAW },
	{ 0x080EE1F0, 0x080EE1F8, XV_POOL },
	{ 0x080EE3B8, 0x080EE3C0, XV_POOL },
	{ 0x080EE3C0, 0x080EE3CC, XV_RAW },
	{ 0x080EE3CC, 0x080EE3D8, XV_POOL },
	{ 0x080EE3D8, 0x080EE3DC, XV_RAW },
};
static const XvPair zsaver_calls[] = {
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800E140, 0x080103BC },   /* project:cangard, SAME */
	{ 0x08008A1C, 0x0800A03C },   /* project:cangard, LAYOUT */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x0800DD78, 0x08010018 },   /* map:calls+bytes, SAME */
	{ 0x0801DF0C, 0x08021AA4 },   /* map:bytes, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x080D102C, 0x080D1168 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800CA7C, 0x0800E5FC },   /* map:bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ 0x0800D1C6, 0x0800F2AA },   /* map:bytes, SAME */
	{ 0x0800DA6A, 0x0800FCE4 },   /* map:bytes, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800D1E2, 0x0800F2C6 },   /* map:bytes, SAME */
	{ 0x0801A514, 0x0801DBD4 },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080101EA, 0x0801299C },   /* map:bytes, SAME */
	{ 0x080101A4, 0x08012956 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080B9CD6, XN_OBJECTS + 0x27A },   /* the moved objects, SAME */
	{ 0x0800F114, 0x08011450 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x080B9CE0, XN_OBJECTS + 0x284 },   /* the moved objects, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair zsaver_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm zsaver_imms[] = {
	{ 0x0801261C, THUMB_CMP, 1, 0, 0x8, 0xD },   /* a panel's type compared with BN5's 0x8: BN6's 0xd */
	{ 0x080D0F62, THUMB_MOVS, 2, 0, 0x14, 0xFA },   /* its sprite: list 3 0x14 in BN5, 0xfa in BN6 (BN5's copied there) */
	{ 0x080D0FF4, THUMB_LDR, 0, 2, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvSprite zsaver_sprites[] = {
	{ 3, 0x14, 3, 0xFA, XC_ART + 0xF800, 0x2800 },
};
static const XvId zsaver_effects[] = { { 0x39, 0xFD }, { 0x3A, 0xFC }, { 0x3B, 0xFB }, { 0x33, 0xED } };
static const XvByte zsaver_bytes[] = {
	{ 0x080EE3D8, 0x39, 0xFD },   /* 080EE3D8's row 0: its effect 0x39 in BN5, 0xfd in BN6 */
	{ 0x080EE3D9, 0x3A, 0xFC },   /* 080EE3D8's row 1: its effect 0x3a in BN5, 0xfc in BN6 */
	{ 0x080EE3DA, 0x3B, 0xFB },   /* 080EE3D8's row 2: its effect 0x3b in BN5, 0xfb in BN6 */
};
static const XvType zsaver_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0x58, XV_TYPE_MOVED }, { 4, 0x28, XV_TYPE_SHARED } };

#define ZSAVER_CODE { .name = "ZSaver (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = zsaver_blocks, .nblocks = (int)(sizeof zsaver_blocks / sizeof *zsaver_blocks), \
	.data = zsaver_data, .ndata = (int)(sizeof zsaver_data / sizeof *zsaver_data), \
	.calls = zsaver_calls, .ncalls = (int)(sizeof zsaver_calls / sizeof *zsaver_calls), \
	.words = zsaver_words, .nwords = (int)(sizeof zsaver_words / sizeof *zsaver_words), \
	.imms = zsaver_imms, .nimms = (int)(sizeof zsaver_imms / sizeof *zsaver_imms), \
	.sprites = zsaver_sprites, .nsprites = (int)(sizeof zsaver_sprites / sizeof *zsaver_sprites), \
	.effects = zsaver_effects, .neffects = (int)(sizeof zsaver_effects / sizeof *zsaver_effects), \
	.types = zsaver_types, .ntypes = (int)(sizeof zsaver_types / sizeof *zsaver_types), \
	.bytes = zsaver_bytes, .nbytes = (int)(sizeof zsaver_bytes / sizeof *zsaver_bytes) }
/* ---- Katana: BN5's attack 0x54 (080EFA73) as BN6's 0xa4 ---- */

static const XvBlock katana_blocks[] = {
	{ 0x08012530, 0x08012704, XC_CODE + 0x36C0, 0x2030EB14u },
	{ 0x080E36DC, 0x080E36F8, XC_CODE + 0x38A0, 0x5F51E73Au },
	{ 0x080EC120, 0x080EC1AC, XC_CODE + 0x38C0, 0x2FBBA38Cu },
	{ 0x080EFA72, 0x080EFD08, XC_CODE + 0x3952, 0xBFFFFFC8u },
};
static const XvData katana_data[] = {
	{ 0x080125B0, 0x080125B8, XV_POOL },
	{ 0x080125B8, 0x080125C0, XV_RAW },
	{ 0x080125C0, 0x080125CC, XV_RAW },
	{ 0x080126C0, 0x080126C8, XV_POOL },
	{ 0x080126C8, 0x080126D0, XV_RAW },
	{ 0x080126D0, 0x080126FC, XV_RAW },
	{ 0x080126FC, 0x08012704, XV_POOL },
	{ 0x080EFA80, 0x080EFA84, XV_POOL },
	{ 0x080EFA84, 0x080EFA98, XV_TABLE },
	{ 0x080EFB42, 0x080EFB4C, XV_RAW },
	{ 0x080EFB4C, 0x080EFB54, XV_POOL },
	{ 0x080EFCA2, 0x080EFCA4, XV_RAW },
	{ 0x080EFCA4, 0x080EFCAC, XV_POOL },
	{ 0x080EFCAC, 0x080EFCBC, XV_RAW },
	{ 0x080EFCBC, 0x080EFCC8, XV_POOL },
	{ 0x080EFCC8, 0x080EFCCC, XV_RAW },
};
static const XvPair katana_calls[] = {
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800E140, 0x080103BC },   /* project:cangard, SAME */
	{ 0x08008A1C, 0x0800A03C },   /* project:cangard, LAYOUT */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x0800DD78, 0x08010018 },   /* map:calls+bytes, SAME */
	{ 0x0801DF0C, 0x08021AA4 },   /* map:bytes, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800CA7C, 0x0800E5FC },   /* map:bytes, SAME */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x0800D1C6, 0x0800F2AA },   /* map:bytes, SAME */
	{ 0x0800DA6A, 0x0800FCE4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800D1E2, 0x0800F2C6 },   /* map:bytes, SAME */
	{ 0x0801A514, 0x0801DBD4 },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800F114, 0x08011450 },   /* map:bytes, SAME */
	{ 0x080B9CD6, XN_OBJECTS + 0x27A },   /* the moved objects, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x080B9CE0, XN_OBJECTS + 0x284 },   /* the moved objects, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
};
static const XvPair katana_words[] = {
	{ 0x080EFD09, 0x080EF67B },
};
static const XvImm katana_imms[] = {
	{ 0x0801261C, THUMB_CMP, 1, 0, 0x8, 0xD },   /* a panel's type compared with BN5's 0x8: BN6's 0xd */
};
static const XvType katana_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 4, 0x28, XV_TYPE_SHARED } };

#define KATANA_CODE { .name = "Katana (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = katana_blocks, .nblocks = (int)(sizeof katana_blocks / sizeof *katana_blocks), \
	.data = katana_data, .ndata = (int)(sizeof katana_data / sizeof *katana_data), \
	.calls = katana_calls, .ncalls = (int)(sizeof katana_calls / sizeof *katana_calls), \
	.words = katana_words, .nwords = (int)(sizeof katana_words / sizeof *katana_words), \
	.imms = katana_imms, .nimms = (int)(sizeof katana_imms / sizeof *katana_imms), \
	.types = katana_types, .ntypes = (int)(sizeof katana_types / sizeof *katana_types) }
/* ---- ElcReel: BN5's attack 0x23 (080ECF35) as BN6's 0x73 ---- */

static const XvBlock elcreel_blocks[] = {
	{ 0x080DACA4, 0x080DAEA4, XC_CODE + 0x3BF0, 0xAD7987AAu },
	{ 0x080ECF34, 0x080ECFE6, XC_CODE + 0x3DF0, 0x13F258A9u },
};
static const XvData elcreel_data[] = {
	{ 0x080DACB6, 0x080DACB8, XV_RAW },
	{ 0x080DACB8, 0x080DACBC, XV_POOL },
	{ 0x080DACBC, 0x080DACC8, XV_TABLE },
	{ 0x080DAD10, 0x080DAD14, XV_POOL },
	{ 0x080DAD14, 0x080DAD20, XV_TABLE },
	{ 0x080DAE62, 0x080DAE64, XV_RAW },
	{ 0x080DAE64, 0x080DAE6C, XV_POOL },
	{ 0x080DAE6C, 0x080DAE74, XV_RAW },
	{ 0x080DAE74, 0x080DAE80, XV_RAW },
	{ 0x080DAE92, 0x080DAE94, XV_RAW },
	{ 0x080DAE94, 0x080DAEA4, XV_POOL },
	{ 0x080ECF42, 0x080ECF44, XV_RAW },
	{ 0x080ECF44, 0x080ECF48, XV_POOL },
	{ 0x080ECF48, 0x080ECF50, XV_TABLE },
};
static const XvPair elcreel_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08016C3A, 0x0801A146 },   /* project:families, DIFF (audited) */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair elcreel_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm elcreel_imms[] = {
	{ 0x080DAD24, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DAD98, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080ECF78, THUMB_MOVS, 0, 0, 0xBA, 0x60 },   /* its sound 0xba: BN5's copied to BN6's slot 0x60 */
};
static const XvNumber elcreel_numbers[] = {
	{ 0x080DAE94, 0x0002103E, 0x000210F7 },
	{ 0x080DAE98, 0x0A050100, 0x0A050100 },
	{ 0x080DAEA0, 0x0A050301, 0x0A050301 },
};
static const XvSprite elcreel_sprites[] = {
	{ 4, 0x3E, 4, 0xF7, XC_ART + 0x12000, 0x1000 },
};
static const XvId elcreel_effects[] = { { 0x64, 0xFA }, { 0x65, 0xF9 } };
static const XvByte elcreel_bytes[] = {
	{ 0x080DAE76, 0x64, 0xFA },   /* 080DAE74's row 0: its effect 0x64 in BN5, 0xfa in BN6 */
	{ 0x080DAE79, 0x65, 0xF9 },   /* 080DAE74's row 1: its effect 0x65 in BN5, 0xf9 in BN6 */
	{ 0x080DAE7C, 0x64, 0xFA },   /* 080DAE74's row 2: its effect 0x64 in BN5, 0xfa in BN6 */
	{ 0x080DAE7F, 0x65, 0xF9 },   /* 080DAE74's row 3: its effect 0x65 in BN5, 0xf9 in BN6 */
};
static const XvType elcreel_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0xA4, XV_TYPE_MOVED } };
static const XcSong elcreel_songs[] = { { 0xBA, 0x60 } };

#define ELCREEL_CODE { .name = "ElcReel (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = elcreel_blocks, .nblocks = (int)(sizeof elcreel_blocks / sizeof *elcreel_blocks), \
	.data = elcreel_data, .ndata = (int)(sizeof elcreel_data / sizeof *elcreel_data), \
	.calls = elcreel_calls, .ncalls = (int)(sizeof elcreel_calls / sizeof *elcreel_calls), \
	.words = elcreel_words, .nwords = (int)(sizeof elcreel_words / sizeof *elcreel_words), \
	.imms = elcreel_imms, .nimms = (int)(sizeof elcreel_imms / sizeof *elcreel_imms), \
	.numbers = elcreel_numbers, .nnumbers = (int)(sizeof elcreel_numbers / sizeof *elcreel_numbers), \
	.sprites = elcreel_sprites, .nsprites = (int)(sizeof elcreel_sprites / sizeof *elcreel_sprites), \
	.effects = elcreel_effects, .neffects = (int)(sizeof elcreel_effects / sizeof *elcreel_effects), \
	.types = elcreel_types, .ntypes = (int)(sizeof elcreel_types / sizeof *elcreel_types), \
	.bytes = elcreel_bytes, .nbytes = (int)(sizeof elcreel_bytes / sizeof *elcreel_bytes) }
/* ---- BoyBomb: BN5's support 0x3a (080E816F) as BN6's 0x64 ---- */

static const XvBlock boybomb_blocks[] = {
	{ 0x080CCEDC, 0x080CCEFC, XC_CODE + 0x3EB0, 0x60DBE9DAu },
	{ 0x080CCF0E, 0x080CCFD0, XC_CODE + 0x3ED2, 0xD30E7093u },
	{ 0x080CD1C8, 0x080CD200, XC_CODE + 0x3FA0, 0x36DE3168u },
	{ 0x080E80F0, 0x080E8190, XC_CODE + 0x3FE0, 0xEB27C392u },
};
static const XvData boybomb_data[] = {
	{ 0x080CCEEA, 0x080CCEEC, XV_RAW },
	{ 0x080CCEEC, 0x080CCEF0, XV_POOL },
	{ 0x080CCEF0, 0x080CCEFC, XV_TABLE },
	{ 0x080E80FE, 0x080E8100, XV_RAW },
	{ 0x080E8100, 0x080E8104, XV_POOL },
	{ 0x080E8104, 0x080E8110, XV_TABLE },
	{ 0x080E811E, 0x080E8120, XV_RAW },
	{ 0x080E8120, 0x080E8124, XV_POOL },
	{ 0x080E8124, 0x080E8134, XV_TABLE },
};
static const XvPair boybomb_calls[] = {
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08002AE6, 0x08002C7A },   /* map:calls+bytes, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800D544, 0x0800F614 },   /* map:bytes, SAME */
	{ 0x080E8190, 0x080E91A4 },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair boybomb_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080CCEFD, 0x080CD3D5 },
	{ 0x080CCFD1, 0x080CD4A9 },
};
static const XvImm boybomb_imms[] = {
	{ 0x080CCF16, THUMB_MOVS, 2, 0, 0x36, 0xF6 },   /* its sprite: list 4 0x36 in BN5, 0xf6 in BN6 (BN5's copied there) */
};
static const XvSprite boybomb_sprites[] = {
	{ 4, 0x36, 4, 0xF6, XC_ART + 0x13000, 0x800 },
};
static const XvType boybomb_types[] = { { 3, 0x3E, XV_TYPE_MOVED }, { 4, 0x67, XV_TYPE_MOVED } };

#define BOYBOMB_CODE { .name = "BoyBomb (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = boybomb_blocks, .nblocks = (int)(sizeof boybomb_blocks / sizeof *boybomb_blocks), \
	.data = boybomb_data, .ndata = (int)(sizeof boybomb_data / sizeof *boybomb_data), \
	.calls = boybomb_calls, .ncalls = (int)(sizeof boybomb_calls / sizeof *boybomb_calls), \
	.words = boybomb_words, .nwords = (int)(sizeof boybomb_words / sizeof *boybomb_words), \
	.imms = boybomb_imms, .nimms = (int)(sizeof boybomb_imms / sizeof *boybomb_imms), \
	.sprites = boybomb_sprites, .nsprites = (int)(sizeof boybomb_sprites / sizeof *boybomb_sprites), \
	.types = boybomb_types, .ntypes = (int)(sizeof boybomb_types / sizeof *boybomb_types) }
/* ---- Guard: BN5's attack 0x1f (080ECBCF) as BN6's 0x6f ---- */

static const XvBlock guard_blocks[] = {
	{ 0x08016B96, 0x08016BBC, XC_CODE + 0x4082, 0xA53A3BEFu },
	{ 0x080C4ABC, 0x080C4AD2, XC_CODE + 0x40B0, 0x4AE98B93u },
	{ 0x080C7448, 0x080C762C, XC_CODE + 0x40D0, 0x3C691250u },
	{ 0x080CA2D8, 0x080CA480, XC_CODE + 0x42C0, 0x83E20487u },
	{ 0x080DB340, 0x080DB4A0, XC_CODE + 0x4470, 0x2787CEBCu },
	{ 0x080ECBCE, 0x080ECCEC, XC_CODE + 0x45D2, 0xDFB8E09Cu },
	{ 0x080ECCF8, 0x080ECCFC, XC_CODE + 0x46F0, 0xFDC9DE79u },
};
static const XvData guard_data[] = {
	{ 0x080C7448, 0x080C7484, XV_RAW },
	{ 0x080C7496, 0x080C7498, XV_RAW },
	{ 0x080C7498, 0x080C749C, XV_POOL },
	{ 0x080C749C, 0x080C74A8, XV_TABLE },
	{ 0x080C754E, 0x080C7550, XV_RAW },
	{ 0x080C7550, 0x080C7554, XV_POOL },
	{ 0x080C7594, 0x080C7598, XV_POOL },
	{ 0x080C7598, 0x080C75A0, XV_TABLE },
	{ 0x080CA2D8, 0x080CA314, XV_RAW },
	{ 0x080CA32C, 0x080CA330, XV_POOL },
	{ 0x080CA330, 0x080CA33C, XV_TABLE },
	{ 0x080CA3DA, 0x080CA3DC, XV_RAW },
	{ 0x080CA3DC, 0x080CA3E0, XV_POOL },
	{ 0x080CA3E0, 0x080CA3E8, XV_TABLE },
	{ 0x080CA478, 0x080CA480, XV_POOL },
	{ 0x080DB352, 0x080DB354, XV_RAW },
	{ 0x080DB354, 0x080DB358, XV_POOL },
	{ 0x080DB358, 0x080DB364, XV_TABLE },
	{ 0x080DB3EC, 0x080DB3F0, XV_POOL },
	{ 0x080DB3F0, 0x080DB3FC, XV_TABLE },
	{ 0x080DB496, 0x080DB498, XV_RAW },
	{ 0x080DB498, 0x080DB4A0, XV_POOL },
	{ 0x080ECBDC, 0x080ECBE0, XV_POOL },
	{ 0x080ECBE0, 0x080ECBE4, XV_TABLE },
	{ 0x080ECCE0, 0x080ECCE4, XV_RAW },
	{ 0x080ECCE4, 0x080ECCEC, XV_POOL },
	{ 0x080ECCF8, 0x080ECCFC, XV_RAW },
};
static const XvPair guard_calls[] = {
	{ 0x08016BBC, 0x0801A0BA },   /* search, SAME */
	{ 0x080165E4, 0x08019F44 },   /* project:families, DIFF (audited) */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x080C762C, 0x080C856C },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800B380, 0x0800CCBE },   /* project:research, DIFF (audited) */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080EA08C, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800CDEC, 0x0800EB6C },   /* map:bytes, SAME */
	{ 0x0800E0B0, 0x0801032C },   /* map:bytes, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x080172CE, 0x0801A4D0 },   /* map:bytes, SAME */
	{ 0x0800C658, 0x0800E258 },   /* map:bytes, SAME */
	{ 0x08015140, 0x08018810 },   /* map:calls, DIFF (audited) */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0802D4A8, 0x0802E032 },   /* map:bytes, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair guard_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm guard_imms[] = {
	{ 0x080C753C, THUMB_MOVS, 0, 0, 0xA6, 0x51 },   /* its sound 0xa6: BN5's copied to BN6's slot 0x51 */
	{ 0x080C7576, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DB400, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080ECC4C, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvNumber guard_numbers[] = {
	{ 0x080DB498, 0x01010405, 0x010104FE },
};
static const XvSprite guard_sprites[] = {
	{ 4, 0x04, 4, 0xF5, XC_ART + 0x13800, 0x1800 },
	{ 1, 0x05, 1, 0xFE, XC_ART + 0x15000, 0x1800 },
	{ 2, 0x01, 2, 0xFF, XC_ART + 0x16800, 0x9800 },
};
static const XvByte guard_bytes[] = {
	{ 0x080C7448, 0x04, 0xF5 },   /* 080C7448's row 0: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C744C, 0x04, 0xF5 },   /* 080C7448's row 1: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7450, 0x04, 0xF5 },   /* 080C7448's row 2: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7454, 0x04, 0xF5 },   /* 080C7448's row 3: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7458, 0x04, 0xF5 },   /* 080C7448's row 4: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C745C, 0x04, 0xF5 },   /* 080C7448's row 5: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7460, 0x04, 0xF5 },   /* 080C7448's row 6: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7464, 0x04, 0xF5 },   /* 080C7448's row 7: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7468, 0x04, 0xF5 },   /* 080C7448's row 8: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C746C, 0x04, 0xF5 },   /* 080C7448's row 9: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7470, 0x04, 0xF5 },   /* 080C7448's row 10: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7474, 0x04, 0xF5 },   /* 080C7448's row 11: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7478, 0x04, 0xF5 },   /* 080C7448's row 12: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C747C, 0x04, 0xF5 },   /* 080C7448's row 13: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080C7480, 0x04, 0xF5 },   /* 080C7448's row 14: its sprite list 4 0x4 in BN5, 0xf5 in BN6 (BN5's copied there) */
	{ 0x080CA2EB, 0x01, 0xFF },   /* 080CA2D8's row 3: its sprite list 2 0x1 in BN5, 0xff in BN6 (BN5's copied there) */
	{ 0x080CA2F1, 0x05, 0xFE },   /* 080CA2D8's row 4: its sprite list 1 0x5 in BN5, 0xfe in BN6 (BN5's copied there) */
	{ 0x080CA2F7, 0x05, 0xFE },   /* 080CA2D8's row 5: its sprite list 1 0x5 in BN5, 0xfe in BN6 (BN5's copied there) */
	{ 0x080CA2FD, 0x05, 0xFE },   /* 080CA2D8's row 6: its sprite list 1 0x5 in BN5, 0xfe in BN6 (BN5's copied there) */
};
static const XvType guard_types[] = { { 3, 0x00, XV_TYPE_SHARED }, { 3, 0x16, XV_TYPE_MOVED }, { 3, 0x2B, XV_TYPE_MOVED }, { 3, 0xA8, XV_TYPE_MOVED } };
static const XcSong guard_songs[] = { { 0xA6, 0x51 } };

#define GUARD_CODE { .name = "Guard (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = guard_blocks, .nblocks = (int)(sizeof guard_blocks / sizeof *guard_blocks), \
	.data = guard_data, .ndata = (int)(sizeof guard_data / sizeof *guard_data), \
	.calls = guard_calls, .ncalls = (int)(sizeof guard_calls / sizeof *guard_calls), \
	.words = guard_words, .nwords = (int)(sizeof guard_words / sizeof *guard_words), \
	.imms = guard_imms, .nimms = (int)(sizeof guard_imms / sizeof *guard_imms), \
	.numbers = guard_numbers, .nnumbers = (int)(sizeof guard_numbers / sizeof *guard_numbers), \
	.sprites = guard_sprites, .nsprites = (int)(sizeof guard_sprites / sizeof *guard_sprites), \
	.types = guard_types, .ntypes = (int)(sizeof guard_types / sizeof *guard_types), \
	.bytes = guard_bytes, .nbytes = (int)(sizeof guard_bytes / sizeof *guard_bytes) }
/* ---- MoonBld: BN5's attack 0x53 (080EF873) as BN6's 0xa3 ---- */

static const XvBlock moonbld_blocks[] = {
	{ 0x08012530, 0x08012704, XC_CODE + 0x4700, 0x2030EB14u },
	{ 0x080D32AC, 0x080D332C, XC_CODE + 0x48E0, 0x16780E8Fu },
	{ 0x080D3340, 0x080D33B8, XC_CODE + 0x4960, 0x11680FB5u },
	{ 0x080E36DC, 0x080E36F8, XC_CODE + 0x49E0, 0x5F51E73Au },
	{ 0x080EF872, 0x080EFA72, XC_CODE + 0x4A02, 0x53AE5D7Cu },
};
static const XvData moonbld_data[] = {
	{ 0x080125B0, 0x080125B8, XV_POOL },
	{ 0x080125B8, 0x080125C0, XV_RAW },
	{ 0x080125C0, 0x080125CC, XV_RAW },
	{ 0x080126C0, 0x080126C8, XV_POOL },
	{ 0x080126C8, 0x080126D0, XV_RAW },
	{ 0x080126D0, 0x080126FC, XV_RAW },
	{ 0x080126FC, 0x08012704, XV_POOL },
	{ 0x080D32BE, 0x080D32C0, XV_RAW },
	{ 0x080D32C0, 0x080D32C4, XV_POOL },
	{ 0x080D32C4, 0x080D32D0, XV_TABLE },
	{ 0x080D3382, 0x080D3384, XV_RAW },
	{ 0x080D3384, 0x080D3388, XV_POOL },
	{ 0x080D3388, 0x080D3398, XV_RAW },
	{ 0x080D33AE, 0x080D33B0, XV_RAW },
	{ 0x080D33B0, 0x080D33B8, XV_POOL },
	{ 0x080EF880, 0x080EF884, XV_POOL },
	{ 0x080EF884, 0x080EF898, XV_TABLE },
	{ 0x080EF948, 0x080EF950, XV_RAW },
	{ 0x080EF950, 0x080EF958, XV_POOL },
	{ 0x080EFA14, 0x080EFA1C, XV_POOL },
	{ 0x080EFA1C, 0x080EFA20, XV_RAW },
};
static const XvPair moonbld_calls[] = {
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800E140, 0x080103BC },   /* project:cangard, SAME */
	{ 0x08008A1C, 0x0800A03C },   /* project:cangard, LAYOUT */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x0800DD78, 0x08010018 },   /* map:calls+bytes, SAME */
	{ 0x0801DF0C, 0x08021AA4 },   /* map:bytes, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x080D332C, 0x080D7538 },   /* map:bytes, SAME */
	{ 0x0800B290, 0x0800CBD8 },   /* map:bytes, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800CA7C, 0x0800E5FC },   /* map:bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ 0x0800D1C6, 0x0800F2AA },   /* map:bytes, SAME */
	{ 0x0800DA6A, 0x0800FCE4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800D1E2, 0x0800F2C6 },   /* map:bytes, SAME */
	{ 0x0801A514, 0x0801DBD4 },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair moonbld_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm moonbld_imms[] = {
	{ 0x0801261C, THUMB_CMP, 1, 0, 0x8, 0xD },   /* a panel's type compared with BN5's 0x8: BN6's 0xd */
	{ 0x080D32D6, THUMB_MOVS, 2, 0, 0x38, 0xF4 },   /* its sprite: list 4 0x38 in BN5, 0xf4 in BN6 (BN5's copied there) */
};
static const XvNumber moonbld_numbers[] = {
	{ 0x080D33B0, 0x0705FF01, 0x0705FF01 },
	{ 0x080D33B4, 0x01180003, 0x00180003 },
};
static const XvSprite moonbld_sprites[] = {
	{ 4, 0x38, 4, 0xF4, XC_ART + 0x20000, 0x2000 },
};
static const XvType moonbld_types[] = { { 3, 0x69, XV_TYPE_MOVED }, { 4, 0x28, XV_TYPE_SHARED } };

#define MOONBLD_CODE { .name = "MoonBld (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = moonbld_blocks, .nblocks = (int)(sizeof moonbld_blocks / sizeof *moonbld_blocks), \
	.data = moonbld_data, .ndata = (int)(sizeof moonbld_data / sizeof *moonbld_data), \
	.calls = moonbld_calls, .ncalls = (int)(sizeof moonbld_calls / sizeof *moonbld_calls), \
	.words = moonbld_words, .nwords = (int)(sizeof moonbld_words / sizeof *moonbld_words), \
	.imms = moonbld_imms, .nimms = (int)(sizeof moonbld_imms / sizeof *moonbld_imms), \
	.numbers = moonbld_numbers, .nnumbers = (int)(sizeof moonbld_numbers / sizeof *moonbld_numbers), \
	.sprites = moonbld_sprites, .nsprites = (int)(sizeof moonbld_sprites / sizeof *moonbld_sprites), \
	.types = moonbld_types, .ntypes = (int)(sizeof moonbld_types / sizeof *moonbld_types) }
/* ---- CusVolt: BN5's attack 0x27 (080ED28B) as BN6's 0x77 ---- */

static const XvBlock cusvolt_blocks[] = {
	{ 0x080DD4B8, 0x080DD5B4, XC_CODE + 0x4C10, 0x62FEA406u },
	{ 0x080ED28A, 0x080ED36E, XC_CODE + 0x4D12, 0x80BF1385u },
};
static const XvData cusvolt_data[] = {
	{ 0x080DD4CA, 0x080DD4CC, XV_RAW },
	{ 0x080DD4CC, 0x080DD4D0, XV_POOL },
	{ 0x080DD4D0, 0x080DD4DC, XV_TABLE },
	{ 0x080DD5AC, 0x080DD5B4, XV_POOL },
	{ 0x080ED298, 0x080ED29C, XV_POOL },
	{ 0x080ED29C, 0x080ED2A4, XV_TABLE },
	{ 0x080ED332, 0x080ED338, XV_RAW },
	{ 0x080ED338, 0x080ED33C, XV_POOL },
};
static const XvPair cusvolt_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800B392, 0x0800CCD4 },   /* map:bytes, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08015140, 0x08018810 },   /* map:calls, DIFF (audited) */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08008CA0, 0x0800A2F0 },   /* map:bytes, SAME */
	{ 0x0802B3E0, 0x0802D234 },   /* map:calls+bytes, SAME */
	{ 0x0802B3F2, 0x0802D246 },   /* map:calls+bytes, SAME */
	{ 0x0801A8BC, 0x0801DFD0 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair cusvolt_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm cusvolt_imms[] = {
	{ 0x080DD50A, THUMB_LDR, 1, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DD588, THUMB_MOVS, 1, 0, 0x1A, 0x1B },   /* MegaMan's point 0x1a: CusVolt's volt's place (0x080DD58E, at his centre, 18 up, 40 pixels ahead): BN5's 0x1A (0, 18) on every row of his; BN6's 0x1A another (28, 25), no BN6 code asking for it, its 0x1B the centre (2, 18), as every point of his BN6 put 2 pixels further right (0x00 (2, 0) against (0, 0)) */
	{ 0x080ED2F2, THUMB_MOVS, 0, 0, 0xC6, 0x50 },   /* its sound 0xc6: BN5's copied to BN6's slot 0x50 */
};
static const XvNumber cusvolt_numbers[] = {
	{ 0x080DD5AC, 0x00000C40, 0x00000CF9 },
	{ 0x080DD5B0, 0x0A050300, 0x0A050300 },
};
static const XvSprite cusvolt_sprites[] = {
	{ 3, 0x40, 3, 0xF9, XC_ART + 0x22000, 0x1000 },
};
static const XvType cusvolt_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0xB8, XV_TYPE_MOVED } };
static const XcSong cusvolt_songs[] = { { 0xC6, 0x50 } };

#define CUSVOLT_CODE { .name = "CusVolt (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = cusvolt_blocks, .nblocks = (int)(sizeof cusvolt_blocks / sizeof *cusvolt_blocks), \
	.data = cusvolt_data, .ndata = (int)(sizeof cusvolt_data / sizeof *cusvolt_data), \
	.calls = cusvolt_calls, .ncalls = (int)(sizeof cusvolt_calls / sizeof *cusvolt_calls), \
	.words = cusvolt_words, .nwords = (int)(sizeof cusvolt_words / sizeof *cusvolt_words), \
	.imms = cusvolt_imms, .nimms = (int)(sizeof cusvolt_imms / sizeof *cusvolt_imms), \
	.numbers = cusvolt_numbers, .nnumbers = (int)(sizeof cusvolt_numbers / sizeof *cusvolt_numbers), \
	.sprites = cusvolt_sprites, .nsprites = (int)(sizeof cusvolt_sprites / sizeof *cusvolt_sprites), \
	.types = cusvolt_types, .ntypes = (int)(sizeof cusvolt_types / sizeof *cusvolt_types) }
/* ---- CustSwrd: BN5's attack 0x13 (080EBDC7) as BN6's 0x63 ---- */

static const XvBlock custswrd_blocks[] = {
	{ 0x08012530, 0x08012704, XC_CODE + 0x4E00, 0x2030EB14u },
	{ 0x080E36DC, 0x080E36F8, XC_CODE + 0x4FE0, 0x5F51E73Au },
	{ 0x080EBDC6, 0x080EBEAC, XC_CODE + 0x5002, 0xB3DC1986u },
	{ 0x080EBEC2, 0x080EC0F4, XC_CODE + 0x50F2, 0xB3695FD3u },
	{ 0x080EC110, 0x080EC234, XC_CODE + 0x5330, 0xD6930760u },
};
static const XvData custswrd_data[] = {
	{ 0x080125B0, 0x080125B8, XV_POOL },
	{ 0x080125B8, 0x080125C0, XV_RAW },
	{ 0x080125C0, 0x080125CC, XV_RAW },
	{ 0x080126C0, 0x080126C8, XV_POOL },
	{ 0x080126C8, 0x080126D0, XV_RAW },
	{ 0x080126D0, 0x080126FC, XV_RAW },
	{ 0x080126FC, 0x08012704, XV_POOL },
	{ 0x080EBDD4, 0x080EBDD8, XV_POOL },
	{ 0x080EBDD8, 0x080EBDEC, XV_TABLE },
	{ 0x080EBE9C, 0x080EBEA4, XV_RAW },
	{ 0x080EBEA4, 0x080EBEAC, XV_POOL },
	{ 0x080EC04E, 0x080EC050, XV_RAW },
	{ 0x080EC050, 0x080EC05C, XV_POOL },
	{ 0x080EC05C, 0x080EC074, XV_POOL },
	{ 0x080EC074, 0x080EC0A8, XV_RAW },
	{ 0x080EC0A8, 0x080EC0DC, XV_RAW },
	{ 0x080EC0DC, 0x080EC0F4, XV_RAW },
	{ 0x080EC110, 0x080EC120, XV_RAW },
};
static const XvPair custswrd_calls[] = {
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800E140, 0x080103BC },   /* project:cangard, SAME */
	{ 0x08008A1C, 0x0800A03C },   /* project:cangard, LAYOUT */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x0800DD78, 0x08010018 },   /* map:calls+bytes, SAME */
	{ 0x0801DF0C, 0x08021AA4 },   /* map:bytes, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800CA7C, 0x0800E5FC },   /* map:bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x0800D1C6, 0x0800F2AA },   /* map:bytes, SAME */
	{ 0x0800DA6A, 0x0800FCE4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800D1E2, 0x0800F2C6 },   /* map:bytes, SAME */
	{ 0x0801A514, 0x0801DBD4 },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800F114, 0x08011450 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x080EA0BA, 0x08E00C00 },   /* a stub, STUB */
	{ 0x080B9CE0, XN_OBJECTS + 0x284 },   /* the moved objects, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair custswrd_words[] = {
	{ 0x080EBEAD, 0x080ECB8D },
};
static const XvImm custswrd_imms[] = {
	{ 0x0801261C, THUMB_CMP, 1, 0, 0x8, 0xD },   /* a panel's type compared with BN5's 0x8: BN6's 0xd */
};
static const XvNumber custswrd_numbers[] = {
	{ 0x080EC064, 0x0705FF01, 0x0705FF01 },
};
static const XvSprite custswrd_sprites[] = {
	{ 3, 0x15, 3, 0xF8, XC_ART + 0x23000, 0x1800 },
};
static const XvId custswrd_effects[] = { { 0x28, 0xF8 } };
static const XvByte custswrd_bytes[] = {
	{ 0x080EC117, 0x28, 0xF8 },   /* 080EC110's row 7: its effect 0x28 in BN5, 0xf8 in BN6 */
};
static const XvType custswrd_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 4, 0x28, XV_TYPE_SHARED } };

#define CUSTSWRD_CODE { .name = "CustSwrd (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = custswrd_blocks, .nblocks = (int)(sizeof custswrd_blocks / sizeof *custswrd_blocks), \
	.data = custswrd_data, .ndata = (int)(sizeof custswrd_data / sizeof *custswrd_data), \
	.calls = custswrd_calls, .ncalls = (int)(sizeof custswrd_calls / sizeof *custswrd_calls), \
	.words = custswrd_words, .nwords = (int)(sizeof custswrd_words / sizeof *custswrd_words), \
	.imms = custswrd_imms, .nimms = (int)(sizeof custswrd_imms / sizeof *custswrd_imms), \
	.numbers = custswrd_numbers, .nnumbers = (int)(sizeof custswrd_numbers / sizeof *custswrd_numbers), \
	.sprites = custswrd_sprites, .nsprites = (int)(sizeof custswrd_sprites / sizeof *custswrd_sprites), \
	.effects = custswrd_effects, .neffects = (int)(sizeof custswrd_effects / sizeof *custswrd_effects), \
	.types = custswrd_types, .ntypes = (int)(sizeof custswrd_types / sizeof *custswrd_types), \
	.bytes = custswrd_bytes, .nbytes = (int)(sizeof custswrd_bytes / sizeof *custswrd_bytes) }
/* ---- Anti: BN5's support 0xc (080E380B) as BN6's 0x36 ---- */

static const XvBlock anti_blocks[] = {
	{ 0x080093A2, 0x080093C6, XC_CODE + 0x5462, 0xE16DEFCEu },
	{ 0x080CF678, 0x080CF804, XC_CODE + 0x5490, 0x197E34B7u },
	{ 0x080E32EC, 0x080E3340, XC_CODE + 0x5620, 0x5A064D24u },
	{ 0x080E378C, 0x080E3872, XC_CODE + 0x5680, 0x3737D999u },
	{ 0x080E3878, 0x080E39FC, XC_CODE + 0x5770, 0x65D8045Fu },
};
static const XvData anti_data[] = {
	{ 0x080CF686, 0x080CF688, XV_RAW },
	{ 0x080CF688, 0x080CF68C, XV_POOL },
	{ 0x080CF68C, 0x080CF698, XV_TABLE },
	{ 0x080CF720, 0x080CF724, XV_POOL },
	{ 0x080CF724, 0x080CF72C, XV_TABLE },
	{ 0x080CF7C2, 0x080CF7C4, XV_RAW },
	{ 0x080CF7C4, 0x080CF7C8, XV_POOL },
	{ 0x080CF7C8, 0x080CF7D8, XV_RAW },
	{ 0x080CF800, 0x080CF804, XV_POOL },
	{ 0x080E3338, 0x080E3340, XV_POOL },
	{ 0x080E379A, 0x080E379C, XV_RAW },
	{ 0x080E379C, 0x080E37A0, XV_POOL },
	{ 0x080E37A0, 0x080E37AC, XV_TABLE },
	{ 0x080E37BA, 0x080E37BC, XV_RAW },
	{ 0x080E37BC, 0x080E37C0, XV_POOL },
	{ 0x080E37C0, 0x080E37D0, XV_TABLE },
	{ 0x080E383C, 0x080E3840, XV_POOL },
	{ 0x080E3840, 0x080E3860, XV_TABLE },
	{ 0x080E3886, 0x080E3888, XV_RAW },
	{ 0x080E3888, 0x080E388C, XV_POOL },
	{ 0x080E388C, 0x080E3898, XV_TABLE },
	{ 0x080E38A6, 0x080E38A8, XV_RAW },
	{ 0x080E38A8, 0x080E38AC, XV_POOL },
	{ 0x080E38AC, 0x080E38BC, XV_TABLE },
	{ 0x080E39A2, 0x080E39A4, XV_RAW },
	{ 0x080E39A4, 0x080E39B8, XV_POOL },
	{ 0x080E39B8, 0x080E39C0, XV_RAW },
	{ 0x080E39C0, 0x080E39E8, XV_RAW },
	{ 0x080E39E8, 0x080E39F2, XV_RAW },
	{ 0x080E39F2, 0x080E39FC, XV_RAW },
};
static const XvPair anti_calls[] = {
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08029A16, 0x0802CEA6 },   /* map:bytes, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016162, 0x080198CE },   /* map:calls, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x0800A50A, 0x0800BF16 },   /* map:bytes, SAME */
	{ 0x0800B4D0, 0x0800CEA0 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800B494, 0x0800CE64 },   /* map:bytes, SAME */
	{ 0x080F625A, 0x0800D3FE },   /* map:bytes, SAME */
	{ 0x080299FA, 0x0802CE8A },   /* map:bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
};
static const XvPair anti_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A211, 0x0800BBA9 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x0801631C, 0x08019C34 },
	{ 0x080E3873, 0x080E48DF },
};
static const XvImm anti_imms[] = {
	{ 0x080093B8, THUMB_ADDS, 4, 0, 0x2B, 0xF7 },   /* its effect: 0x2b in BN5, 0xf7 in BN6 */
	{ 0x080CF6CC, THUMB_ADDS, 0, 0, 0x7C, 0x84 },   /* collision data +0x7c in BN5, +0x84 in BN6: the Anti chips' trap (the third kind's 0x4D): the struck's damage by element, a halfword each from Fire on, BN5's +0x7C + 2 x its kind (0x080CF6C8-0x080CF6D2), BN6's from +0x84 (its own trap's 0x080CF844, from Fire) */
	{ 0x080E3920, THUMB_LDR, 1, 0, 0x18, 0x14 },   /* a panel's +0x18 in BN5, +0x14 in BN6 (legit.json, layouts, panel) */
};
static const XvSprite anti_sprites[] = {
	{ 5, 0x05, 5, 0xFE, XC_ART + 0x24800, 0x5800 },
};
static const XvId anti_effects[] = { { 0x2B, 0xF7 } };
static const XvByte anti_bytes[] = {
	{ 0x080E39EE, 0x2E, 0x52 },   /* 080E39E8's row 3: its sound 0x12e, BN5's copied to BN6's slot 0x52 */
	{ 0x080E39EF, 0x01, 0x00 },   /* 080E39E8's row 3: its sound 0x12e, BN5's copied to BN6's slot 0x52 (its high byte) */
};
static const XvType anti_types[] = { { 3, 0x4D, XV_TYPE_MOVED }, { 4, 0x24, 0x24 }, { 4, 0x2A, XV_TYPE_MOVED }, { 4, 0x2B, XV_TYPE_MOVED } };
static const XcSong anti_songs[] = { { 0x12E, 0x52 } };

#define ANTI_CODE { .name = "Anti (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = anti_blocks, .nblocks = (int)(sizeof anti_blocks / sizeof *anti_blocks), \
	.data = anti_data, .ndata = (int)(sizeof anti_data / sizeof *anti_data), \
	.calls = anti_calls, .ncalls = (int)(sizeof anti_calls / sizeof *anti_calls), \
	.words = anti_words, .nwords = (int)(sizeof anti_words / sizeof *anti_words), \
	.imms = anti_imms, .nimms = (int)(sizeof anti_imms / sizeof *anti_imms), \
	.sprites = anti_sprites, .nsprites = (int)(sizeof anti_sprites / sizeof *anti_sprites), \
	.effects = anti_effects, .neffects = (int)(sizeof anti_effects / sizeof *anti_effects), \
	.types = anti_types, .ntypes = (int)(sizeof anti_types / sizeof *anti_types), \
	.bytes = anti_bytes, .nbytes = (int)(sizeof anti_bytes / sizeof *anti_bytes) }
/* ---- Reaction49: BN5's attack 0x49 (080EF271) as BN6's 0x99 ---- */

static const XvBlock reaction49_blocks[] = {
	{ 0x080BA804, 0x080BA978, XC_CODE + 0x5900, 0x0061F28Du },
	{ 0x080EF270, 0x080EF2CC, XC_CODE + 0x5A80, 0x5F8B19D4u },
};
static const XvData reaction49_data[] = {
	{ 0x080BA816, 0x080BA818, XV_RAW },
	{ 0x080BA818, 0x080BA81C, XV_POOL },
	{ 0x080BA81C, 0x080BA828, XV_TABLE },
	{ 0x080BA8B6, 0x080BA8B8, XV_RAW },
	{ 0x080BA8B8, 0x080BA8BC, XV_POOL },
	{ 0x080BA8BC, 0x080BA8C8, XV_TABLE },
	{ 0x080BA974, 0x080BA978, XV_POOL },
	{ 0x080EF2BE, 0x080EF2C0, XV_RAW },
	{ 0x080EF2C0, 0x080EF2CC, XV_POOL },
};
static const XvPair reaction49_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800D1B8, 0x0800F29C },   /* map:bytes, SAME */
	{ 0x08010D64, 0x080136CC },   /* map:calls+bytes, SAME */
	{ 0x0800DA32, 0x0800FC9E },   /* map:calls, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x0800DE7A, 0x080100D6 },   /* near, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800ED06, 0x08010DF6 },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08002C1C, 0x08002DB0 },   /* map:bytes, SAME */
	{ 0x0800E0A0, 0x0801031C },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x08016C4C, 0x0801A15C },   /* project:cangard, SAME */
	{ 0x0800DD4E, 0x0800FFEE },   /* map:bytes, SAME */
	{ 0x0801742A, 0x0801A66C },   /* project:chips, LAYOUT */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair reaction49_words[] = {
	{ 0x08000000, 0x08000000 },
	{ 0x0800325D, 0x08003459 },
};
static const XvImm reaction49_imms[] = {
	{ 0x080EF2A2, THUMB_MOVS, 0, 0, 0x8E, 0x4C },   /* its sound 0x8e: BN5's copied to BN6's slot 0x4c */
};
static const XvType reaction49_types[] = { { 1, 0x0A, XV_TYPE_MOVED } };
static const XcSong reaction49_songs[] = { { 0x8E, 0x4C } };

#define REACTION49_CODE { .name = "Reaction49 (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = reaction49_blocks, .nblocks = (int)(sizeof reaction49_blocks / sizeof *reaction49_blocks), \
	.data = reaction49_data, .ndata = (int)(sizeof reaction49_data / sizeof *reaction49_data), \
	.calls = reaction49_calls, .ncalls = (int)(sizeof reaction49_calls / sizeof *reaction49_calls), \
	.words = reaction49_words, .nwords = (int)(sizeof reaction49_words / sizeof *reaction49_words), \
	.imms = reaction49_imms, .nimms = (int)(sizeof reaction49_imms / sizeof *reaction49_imms), \
	.types = reaction49_types, .ntypes = (int)(sizeof reaction49_types / sizeof *reaction49_types) }
/* ---- Slasher: BN5's attack 0x29 (080ED411) as BN6's 0x79 ---- */

static const XvBlock slasher_blocks[] = {
	{ 0x080EC120, 0x080EC1AC, XC_CODE + 0x5AE0, 0x2FBBA38Cu },
	{ 0x080ED410, 0x080ED58A, XC_CODE + 0x5B70, 0x7982E3D7u },
};
static const XvData slasher_data[] = {
	{ 0x080ED448, 0x080ED454, XV_POOL },
	{ 0x080ED454, 0x080ED464, XV_TABLE },
	{ 0x080ED4B2, 0x080ED4B4, XV_RAW },
	{ 0x080ED4B4, 0x080ED4B8, XV_POOL },
	{ 0x080ED55A, 0x080ED55C, XV_RAW },
	{ 0x080ED55C, 0x080ED560, XV_POOL },
};
static const XvPair slasher_calls[] = {
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800DD5E, 0x0800FFFE },   /* map:calls+bytes, SAME */
	{ 0x0800E2C2, 0x0801056A },   /* map:calls, DIFF (audited) */
	{ 0x0800CD92, 0x0800EB08 },   /* map:calls, LAYOUT */
	{ 0x0800F200, 0x08011680 },   /* project:cangard, DIFF (audited) */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800FEBC, 0x0801273E },   /* map:bytes, SAME */
	{ 0x0800CD84, 0x0800EAFA },   /* map:calls, LAYOUT */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x080091EA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x0801B3AC, 0x0801EB18 },   /* map:bytes, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
};
static const XvImm slasher_imms[] = {
	{ 0x080ED43C, THUMB_MOVS, 0, 0, 0x49, 0x99 },   /* setAttack0 with BN5's family 0x49: its unit's BN6 number 0x99 */
};
static const XvNumber slasher_numbers[] = {
	{ 0x080ED55C, 0x0705FF04, 0x0705FF04 },
};
static const XvType slasher_types[] = { { 1, 0x05, XV_TYPE_SHARED } };

#define SLASHER_CODE { .name = "Slasher (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = slasher_blocks, .nblocks = (int)(sizeof slasher_blocks / sizeof *slasher_blocks), \
	.data = slasher_data, .ndata = (int)(sizeof slasher_data / sizeof *slasher_data), \
	.calls = slasher_calls, .ncalls = (int)(sizeof slasher_calls / sizeof *slasher_calls), \
	.imms = slasher_imms, .nimms = (int)(sizeof slasher_imms / sizeof *slasher_imms), \
	.numbers = slasher_numbers, .nnumbers = (int)(sizeof slasher_numbers / sizeof *slasher_numbers), \
	.types = slasher_types, .ntypes = (int)(sizeof slasher_types / sizeof *slasher_types) }
/* ---- ElemRage: BN5's attack 0x56 (080EFDB9) as BN6's 0xa6 ---- */

static const XvBlock elemrage_blocks[] = {
	{ 0x080D9AC0, 0x080D9D02, XC_CODE + 0x5CF0, 0x08A9CF90u },
	{ 0x080E2A34, 0x080E2CEA, XC_CODE + 0x5F40, 0xD1828CADu },
	{ 0x080E2DCE, 0x080E2DEA, XC_CODE + 0x6202, 0x1C4F15C8u },
	{ 0x080EFDB8, 0x080EFEE4, XC_CODE + 0x6220, 0x7D3AEAF6u },
};
static const XvData elemrage_data[] = {
	{ 0x080D9ADE, 0x080D9AE0, XV_RAW },
	{ 0x080D9AE0, 0x080D9AE4, XV_POOL },
	{ 0x080D9AE4, 0x080D9AF0, XV_TABLE },
	{ 0x080D9C2A, 0x080D9C2C, XV_RAW },
	{ 0x080D9C2C, 0x080D9C30, XV_POOL },
	{ 0x080D9C30, 0x080D9C38, XV_TABLE },
	{ 0x080E2A34, 0x080E2BC4, XV_RAW },
	{ 0x080E2BD2, 0x080E2BD4, XV_RAW },
	{ 0x080E2BD4, 0x080E2BD8, XV_POOL },
	{ 0x080E2BD8, 0x080E2BE4, XV_TABLE },
	{ 0x080E2C18, 0x080E2C20, XV_POOL },
	{ 0x080E2C20, 0x080E2C30, XV_TABLE },
	{ 0x080EFDC6, 0x080EFDC8, XV_RAW },
	{ 0x080EFDC8, 0x080EFDCC, XV_POOL },
	{ 0x080EFDCC, 0x080EFDD4, XV_TABLE },
	{ 0x080EFEC6, 0x080EFEC8, XV_RAW },
	{ 0x080EFEC8, 0x080EFECC, XV_POOL },
	{ 0x080EFECC, 0x080EFEE4, XV_RAW },
};
static const XvPair elemrage_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C3A, 0x0801A146 },   /* project:families, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x0801662E, 0x08019F86 },   /* map:bytes, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x0800B290, 0x0800CBD8 },   /* map:bytes, SAME */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x0800B314, 0x0800CC52 },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800D188, 0x0800F26C },   /* map:bytes, SAME */
	{ 0x08015164, 0x08E00C10 },   /* a stub, STUB */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
};
static const XvPair elemrage_words[] = {
	{ 0x080138EB, 0x08016C8B },
	{ 0x080E2CEB, 0x080E3D27 },
	{ 0x080E2CFD, 0x080E3D39 },
	{ 0x080E2D35, 0x080E3D71 },
	{ 0x080E2D69, 0x080E3DA5 },
	{ 0x080E2D9F, 0x080E3DDB },
	{ 0x080EFEE5, 0x080EF5B5 },
};
static const XvImm elemrage_imms[] = {
	{ 0x080D9B06, THUMB_MOVS, 2, 0, 0xE, 0xF7 },   /* its sprite: list 3 0xe in BN5, 0xf7 in BN6 (BN5's copied there) */
	{ 0x080D9BBC, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvSprite elemrage_sprites[] = {
	{ 3, 0x0E, 3, 0xF7, XC_ART + 0x2A000, 0x800 },
};
static const XvByte elemrage_bytes[] = {
	{ 0x080E2A48, 0x08, 0x0D },   /* 080E2A34's row 1: a panel set to BN5's type 0x8: BN6's 0xd */
	{ 0x080E2A98, 0x0A, 0x0E },   /* 080E2A34's row 5: a panel set to BN5's type 0xa: BN6's 0xe */
	{ 0x080E2AAC, 0x09, 0x05 },   /* 080E2A34's row 6: a panel set to BN5's type 0x9: BN6's 0x5 */
	{ 0x080E2AC0, 0x09, 0x05 },   /* 080E2A34's row 7: a panel set to BN5's type 0x9: BN6's 0x5 */
	{ 0x080EFECC, 0x08, 0x0D },   /* ElemRage's element by MegaMan's panel (0x080EFEA2: its type against each row's till 0xFF): row 0, BN5's type 0x8 BN6's 0xd */
	{ 0x080EFED0, 0x0A, 0x0E },   /* ElemRage's element by MegaMan's panel (0x080EFEA2: its type against each row's till 0xFF): row 1, BN5's type 0xa BN6's 0xe */
	{ 0x080EFEDC, 0x05, 0xFE },   /* ElemRage's element by MegaMan's panel (0x080EFEA2: its type against each row's till 0xFF): row 4, BN5's type 0x5 (the magnet panel), which BN6 lacks: none */
};
static const XvType elemrage_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0x98, XV_TYPE_MOVED }, { 4, 0x1F, XV_TYPE_MOVED } };

#define ELEMRAGE_CODE { .name = "ElemRage (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = elemrage_blocks, .nblocks = (int)(sizeof elemrage_blocks / sizeof *elemrage_blocks), \
	.data = elemrage_data, .ndata = (int)(sizeof elemrage_data / sizeof *elemrage_data), \
	.calls = elemrage_calls, .ncalls = (int)(sizeof elemrage_calls / sizeof *elemrage_calls), \
	.words = elemrage_words, .nwords = (int)(sizeof elemrage_words / sizeof *elemrage_words), \
	.imms = elemrage_imms, .nimms = (int)(sizeof elemrage_imms / sizeof *elemrage_imms), \
	.sprites = elemrage_sprites, .nsprites = (int)(sizeof elemrage_sprites / sizeof *elemrage_sprites), \
	.types = elemrage_types, .ntypes = (int)(sizeof elemrage_types / sizeof *elemrage_types), \
	.bytes = elemrage_bytes, .nbytes = (int)(sizeof elemrage_bytes / sizeof *elemrage_bytes) }
/* ---- Bombs: BN5's attack 0x12 (080EBC91) as BN6's 0x62 ---- */

static const XvBlock bombs_blocks[] = {
	{ 0x080C928C, 0x080C9518, XC_CODE + 0x6350, 0xFF0FF08Au },
	{ 0x080CB6B0, 0x080CB8E0, XC_CODE + 0x65E0, 0xFFA9A750u },
	{ 0x080CDA78, 0x080CDCBC, XC_CODE + 0x6810, 0x4B4968FEu },
	{ 0x080CDCD2, 0x080CDDDE, XC_CODE + 0x6A62, 0xBD548CF1u },
	{ 0x080CECEC, 0x080CEFCC, XC_CODE + 0x6B70, 0x2A4F2B31u },
	{ 0x080CFEF4, 0x080D0190, XC_CODE + 0x6E50, 0x11D067B4u },
	{ 0x080EBC90, 0x080EBDA8, XC_CODE + 0x70F0, 0xDC94F556u },
};
static const XvData bombs_data[] = {
	{ 0x080C929E, 0x080C92A0, XV_RAW },
	{ 0x080C92A0, 0x080C92A4, XV_POOL },
	{ 0x080C92A4, 0x080C92B0, XV_TABLE },
	{ 0x080C931A, 0x080C931C, XV_RAW },
	{ 0x080C931C, 0x080C9320, XV_POOL },
	{ 0x080C9320, 0x080C9328, XV_TABLE },
	{ 0x080C940E, 0x080C9410, XV_RAW },
	{ 0x080C9410, 0x080C9414, XV_POOL },
	{ 0x080C9414, 0x080C9418, XV_RAW },
	{ 0x080C94A8, 0x080C94B0, XV_POOL },
	{ 0x080C94B0, 0x080C94D0, XV_RAW },
	{ 0x080C94D0, 0x080C94D4, XV_RAW },
	{ 0x080C950E, 0x080C9510, XV_RAW },
	{ 0x080C9510, 0x080C9518, XV_POOL },
	{ 0x080CB6C2, 0x080CB6C4, XV_RAW },
	{ 0x080CB6C4, 0x080CB6C8, XV_POOL },
	{ 0x080CB6C8, 0x080CB6D4, XV_TABLE },
	{ 0x080CB780, 0x080CB78C, XV_RAW },
	{ 0x080CB796, 0x080CB798, XV_RAW },
	{ 0x080CB798, 0x080CB79C, XV_POOL },
	{ 0x080CB79C, 0x080CB7A4, XV_TABLE },
	{ 0x080CB882, 0x080CB884, XV_RAW },
	{ 0x080CB884, 0x080CB888, XV_POOL },
	{ 0x080CB888, 0x080CB88C, XV_RAW },
	{ 0x080CB8DC, 0x080CB8E0, XV_POOL },
	{ 0x080CDA78, 0x080CDA7A, XV_RAW },
	{ 0x080CDA8C, 0x080CDA90, XV_POOL },
	{ 0x080CDA90, 0x080CDA9C, XV_TABLE },
	{ 0x080CDB38, 0x080CDB44, XV_POOL },
	{ 0x080CDB80, 0x080CDB84, XV_POOL },
	{ 0x080CDB84, 0x080CDB94, XV_TABLE },
	{ 0x080CDC5A, 0x080CDC5C, XV_RAW },
	{ 0x080CDC5C, 0x080CDC64, XV_POOL },
	{ 0x080CDC98, 0x080CDC9C, XV_RAW },
	{ 0x080CDD12, 0x080CDD14, XV_RAW },
	{ 0x080CDDA6, 0x080CDDA8, XV_RAW },
	{ 0x080CDDA8, 0x080CDDB0, XV_POOL },
	{ 0x080CDDB0, 0x080CDDC0, XV_RAW },
	{ 0x080CECFE, 0x080CED00, XV_RAW },
	{ 0x080CED00, 0x080CED04, XV_POOL },
	{ 0x080CED04, 0x080CED10, XV_TABLE },
	{ 0x080CED44, 0x080CED48, XV_POOL },
	{ 0x080CED48, 0x080CED4C, XV_RAW },
	{ 0x080CED92, 0x080CED94, XV_RAW },
	{ 0x080CED94, 0x080CED98, XV_POOL },
	{ 0x080CED98, 0x080CEDA0, XV_TABLE },
	{ 0x080CEE42, 0x080CEE44, XV_RAW },
	{ 0x080CEE44, 0x080CEE5C, XV_RAW },
	{ 0x080CEEA4, 0x080CEEB0, XV_POOL },
	{ 0x080CEEB0, 0x080CEEB8, XV_RAW },
	{ 0x080CEEB8, 0x080CEEBC, XV_RAW },
	{ 0x080CEEBC, 0x080CEEC0, XV_RAW },
	{ 0x080CEFB4, 0x080CEFCC, XV_POOL },
	{ 0x080CFF02, 0x080CFF04, XV_RAW },
	{ 0x080CFF04, 0x080CFF08, XV_POOL },
	{ 0x080CFF08, 0x080CFF14, XV_TABLE },
	{ 0x080CFFA6, 0x080CFFA8, XV_RAW },
	{ 0x080CFFA8, 0x080CFFAC, XV_POOL },
	{ 0x080CFFAC, 0x080CFFC0, XV_TABLE },
	{ 0x080D00C8, 0x080D00CC, XV_POOL },
	{ 0x080D00CC, 0x080D00D0, XV_RAW },
	{ 0x080D0144, 0x080D0148, XV_POOL },
	{ 0x080D0148, 0x080D014C, XV_RAW },
	{ 0x080D0182, 0x080D0184, XV_RAW },
	{ 0x080D0184, 0x080D0190, XV_POOL },
	{ 0x080EBC9E, 0x080EBCA0, XV_RAW },
	{ 0x080EBCA0, 0x080EBCA4, XV_POOL },
	{ 0x080EBCA4, 0x080EBCAC, XV_TABLE },
	{ 0x080EBD42, 0x080EBD44, XV_RAW },
	{ 0x080EBD44, 0x080EBD4C, XV_POOL },
	{ 0x080EBD4C, 0x080EBD88, XV_TABLE },
	{ 0x080EBD88, 0x080EBDA8, XV_RAW },
};
static const XvPair bombs_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080012CC, 0x08001330 },   /* map:bytes, SAME */
	{ 0x080EA0BA, 0x08E00C00 },   /* a stub, STUB */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B290, 0x0800CBD8 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08018838, 0x0801BD3C },   /* map:bytes, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800AFF0, 0x0800C938 },   /* map:calls, DIFF (audited) */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x0800B144, 0x0800CA8C },   /* map:calls, DIFF (audited) */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x08001118, 0x0800117C },   /* map:bytes, SAME */
	{ 0x0800113C, 0x080011A0 },   /* map:bytes, SAME */
	{ 0x080011AA, 0x0800120E },   /* map:bytes, SAME */
	{ 0x0800C64C, 0x0800E24C },   /* map:bytes, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ 0x08000B92, 0x08000C72 },   /* map:calls+bytes, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x0800C6C2, 0x0800E2C2 },   /* map:calls+bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x080EA08C, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
};
static const XvPair bombs_words[] = {
	{ 0x080138EB, 0x08016C8B },
	{ 0x0801629C, 0x08019B78 },
	{ 0x0801631C, 0x08019C34 },
	{ 0x080C57C5, 0x08E00C05 },
	{ 0x080CA48B, 0x08E00C05 },
	{ 0x080CDCBD, 0x080CB535 },
	{ 0x080CE7EF, 0x08E00C05 },
	{ 0x080D5199, 0x08E00C05 },
	{ 0x080D5A0F, 0x08E00C05 },
	{ 0x080EBDA9, 0x080ECA99 },
};
static const XvImm bombs_imms[] = {
	{ 0x080C92B4, THUMB_MOVS, 2, 0, 0x2, 0xF3 },   /* its sprite: list 3 0x2 in BN5, 0xf3 in BN6 (BN5's copied there) */
	{ 0x080CB6D8, THUMB_MOVS, 2, 0, 0x2, 0xF3 },   /* its sprite: list 3 0x2 in BN5, 0xf3 in BN6 (BN5's copied there) */
	{ 0x080CB756, THUMB_LDR, 0, 1, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080CB82E, THUMB_MOVS, 0, 0, 0x70, 0x5F },   /* its sound 0x70: BN5's copied to BN6's slot 0x5f */
	{ 0x080CDB66, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080CEE66, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080CFF22, THUMB_MOVS, 2, 0, 0x2, 0xF3 },   /* its sprite: list 3 0x2 in BN5, 0xf3 in BN6 (BN5's copied there) */
	{ 0x080D0088, THUMB_MOVS, 2, 0, 0x2, 0xFD },   /* its sprite: list 1 0x2 in BN5, 0xfd in BN6 (BN5's copied there) */
	{ 0x080D00FE, THUMB_MOVS, 0, 0, 0xC0, 0x62 },   /* its sound 0xc0: BN5's copied to BN6's slot 0x62 */
};
static const XvNumber bombs_numbers[] = {
	{ 0x080C9514, 0x0A05FF04, 0x0A05FF04 },
	{ 0x080CDC60, 0x04050201, 0x04050201 },
	{ 0x080CDDAC, 0x04050201, 0x04050201 },
	{ 0x080CEFB4, 0x01090C02, 0x01090CF3 },
	{ 0x080CEFB8, 0x04050000, 0x04050000 },
};
static const XvSprite bombs_sprites[] = {
	{ 1, 0x02, 1, 0xFD, XC_ART + 0x2A800, 0x2000 },
	{ 5, 0x18, 5, 0xFD, XC_ART + 0x2C800, 0x1000 },
	{ 3, 0x13, 3, 0xF6, XC_ART + 0x2D800, 0x1000 },
};
static const XvId bombs_effects[] = { { 0x50, 0xF6 }, { 0x51, 0xF5 }, { 0x52, 0xF4 }, { 0x53, 0xF3 }, { 0x55, 0xF2 } };
static const XvByte bombs_bytes[] = {
	{ 0x080CDA79, 0x02, 0xF3 },   /* 080CDA78's row 0: its sprite list 3 0x2 in BN5, 0xf3 in BN6 (BN5's copied there) */
	{ 0x080C94D0, 0x50, 0xF6 },   /* 080C94D0's row 0: its effect 0x50 in BN5, 0xf6 in BN6 */
	{ 0x080C94D1, 0x51, 0xF5 },   /* 080C94D0's row 1: its effect 0x51 in BN5, 0xf5 in BN6 */
	{ 0x080C94D2, 0x52, 0xF4 },   /* 080C94D0's row 2: its effect 0x52 in BN5, 0xf4 in BN6 */
	{ 0x080C94D3, 0x53, 0xF3 },   /* 080C94D0's row 3: its effect 0x53 in BN5, 0xf3 in BN6 */
	{ 0x080CEEBC, 0x29, 0x3B },   /* 080CEEBC's row 0: its effect 0x29 in BN5, 0x3b in BN6 */
	{ 0x080CEEBD, 0x29, 0x3B },   /* 080CEEBC's row 1: its effect 0x29 in BN5, 0x3b in BN6 */
	{ 0x080CEEBE, 0x54, 0x3C },   /* 080CEEBC's row 2: its effect 0x54 in BN5, 0x3c in BN6 */
	{ 0x080CEEBF, 0x55, 0xF2 },   /* 080CEEBC's row 3: its effect 0x55 in BN5, 0xf2 in BN6 */
	{ 0x080CEEB9, 0x0A, 0x0E },   /* 080CEEB8's row 1: a panel set to BN5's type 0xa: BN6's 0xe */
	{ 0x080CEEBB, 0x08, 0x0D },   /* 080CEEB8's row 3: a panel set to BN5's type 0x8: BN6's 0xd */
	{ 0x080CEEB2, 0xE1, 0x5B },   /* 080CEEB0's row 1: its sound 0xe1, BN5's copied to BN6's slot 0x5b */
	{ 0x080C9414, 0x70, 0x5F },   /* 080C9414's row 0: its sound 0x70, BN5's copied to BN6's slot 0x5f */
};
static const XvType bombs_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0x24, XV_TYPE_MOVED }, { 3, 0x35, XV_TYPE_MOVED }, { 3, 0x42, XV_TYPE_MOVED }, { 3, 0x43, XV_TYPE_MOVED }, { 3, 0x4A, XV_TYPE_MOVED }, { 3, 0x51, XV_TYPE_MOVED } };
static const XcSong bombs_songs[] = { { 0x70, 0x5F }, { 0xC0, 0x62 }, { 0xE1, 0x5B }, { 0x70, 0x5F } };

#define BOMBS_CODE { .name = "Bombs (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = bombs_blocks, .nblocks = (int)(sizeof bombs_blocks / sizeof *bombs_blocks), \
	.data = bombs_data, .ndata = (int)(sizeof bombs_data / sizeof *bombs_data), \
	.calls = bombs_calls, .ncalls = (int)(sizeof bombs_calls / sizeof *bombs_calls), \
	.words = bombs_words, .nwords = (int)(sizeof bombs_words / sizeof *bombs_words), \
	.imms = bombs_imms, .nimms = (int)(sizeof bombs_imms / sizeof *bombs_imms), \
	.numbers = bombs_numbers, .nnumbers = (int)(sizeof bombs_numbers / sizeof *bombs_numbers), \
	.sprites = bombs_sprites, .nsprites = (int)(sizeof bombs_sprites / sizeof *bombs_sprites), \
	.effects = bombs_effects, .neffects = (int)(sizeof bombs_effects / sizeof *bombs_effects), \
	.types = bombs_types, .ntypes = (int)(sizeof bombs_types / sizeof *bombs_types), \
	.bytes = bombs_bytes, .nbytes = (int)(sizeof bombs_bytes / sizeof *bombs_bytes) }
/* ---- Misc: BN5's attack 0x1a (080EC7DF) as BN6's 0x6a ---- */

static const XvBlock misc_blocks[] = {
	{ 0x0800E190, 0x0800E238, XC_CODE + 0x7210, 0x4872FD2Eu },
	{ 0x080127E0, 0x080127FA, XC_CODE + 0x72C0, 0x46E9AEDFu },
	{ 0x080C5386, 0x080C53DE, XC_CODE + 0x72E2, 0x4A1B50AFu },
	{ 0x080D0C0C, 0x080D0D20, XC_CODE + 0x7340, 0xCF20A9B0u },
	{ 0x080D0E2C, 0x080D0E4A, XC_CODE + 0x7460, 0x293B728Bu },
	{ 0x080D1404, 0x080D14C6, XC_CODE + 0x7480, 0x1D76E83Au },
	{ 0x080D1508, 0x080D151E, XC_CODE + 0x7550, 0xA68513DEu },
	{ 0x080D8014, 0x080D8430, XC_CODE + 0x7570, 0xADA72B75u },
	{ 0x080D87D0, 0x080D8A44, XC_CODE + 0x7990, 0xFEF2C880u },
	{ 0x080D8BD8, 0x080D8CD8, XC_CODE + 0x7C10, 0x86E15D59u },
	{ 0x080DAEA4, 0x080DB0AC, XC_CODE + 0x7D10, 0xEBC4ABA5u },
	{ 0x080DC6F4, 0x080DC968, XC_CODE + 0x7F20, 0xB6CD8D83u },
	{ 0x080E1EF4, 0x080E1F50, XC_CODE + 0x81A0, 0x5E72FAC5u },
	{ 0x080E1F76, 0x080E1F82, XC_CODE + 0x8202, 0x7AEA3B0Cu },
	{ 0x080E5970, 0x080E5A52, XC_CODE + 0x8210, 0x6CBB2A8Fu },
	{ 0x080E5A9E, 0x080E5B28, XC_CODE + 0x8302, 0x2E153CAAu },
	{ 0x080E7DC8, 0x080E80EE, XC_CODE + 0x8390, 0x1BF22DEBu },
	{ 0x080EC7DE, 0x080EC884, XC_CODE + 0x86C2, 0x92C75B5Du },
};
static const XvData misc_data[] = {
	{ 0x0800E234, 0x0800E238, XV_POOL },
	{ 0x080D0C0C, 0x080D0C30, XV_RAW },
	{ 0x080D0C3E, 0x080D0C40, XV_RAW },
	{ 0x080D0C40, 0x080D0C44, XV_POOL },
	{ 0x080D0C44, 0x080D0C50, XV_TABLE },
	{ 0x080D0D12, 0x080D0D14, XV_RAW },
	{ 0x080D0D14, 0x080D0D20, XV_POOL },
	{ 0x080D1416, 0x080D1418, XV_RAW },
	{ 0x080D1418, 0x080D141C, XV_POOL },
	{ 0x080D141C, 0x080D1428, XV_TABLE },
	{ 0x080D147E, 0x080D1480, XV_RAW },
	{ 0x080D1480, 0x080D1484, XV_POOL },
	{ 0x080D1484, 0x080D148C, XV_TABLE },
	{ 0x080D8026, 0x080D8028, XV_RAW },
	{ 0x080D8028, 0x080D802C, XV_POOL },
	{ 0x080D802C, 0x080D8038, XV_TABLE },
	{ 0x080D80EA, 0x080D80EC, XV_RAW },
	{ 0x080D80EC, 0x080D80F0, XV_POOL },
	{ 0x080D80F0, 0x080D80FC, XV_TABLE },
	{ 0x080D81EE, 0x080D81F0, XV_RAW },
	{ 0x080D81F0, 0x080D81F4, XV_POOL },
	{ 0x080D81F4, 0x080D8200, XV_TABLE },
	{ 0x080D8364, 0x080D8368, XV_POOL },
	{ 0x080D8368, 0x080D8374, XV_RAW },
	{ 0x080D83F6, 0x080D83F8, XV_RAW },
	{ 0x080D83F8, 0x080D83FC, XV_POOL },
	{ 0x080D83FC, 0x080D8418, XV_RAW },
	{ 0x080D8418, 0x080D8430, XV_POOL },
	{ 0x080D87E2, 0x080D87E4, XV_RAW },
	{ 0x080D87E4, 0x080D87E8, XV_POOL },
	{ 0x080D87E8, 0x080D87F4, XV_TABLE },
	{ 0x080D88A6, 0x080D88A8, XV_RAW },
	{ 0x080D88A8, 0x080D88AC, XV_POOL },
	{ 0x080D88AC, 0x080D88BC, XV_TABLE },
	{ 0x080D8A28, 0x080D8A2C, XV_POOL },
	{ 0x080D8A2C, 0x080D8A34, XV_RAW },
	{ 0x080D8A34, 0x080D8A44, XV_POOL },
	{ 0x080D8BEA, 0x080D8BEC, XV_RAW },
	{ 0x080D8BEC, 0x080D8BF0, XV_POOL },
	{ 0x080D8BF0, 0x080D8BFC, XV_TABLE },
	{ 0x080D8CC4, 0x080D8CC8, XV_POOL },
	{ 0x080D8CC8, 0x080D8CD0, XV_RAW },
	{ 0x080D8CD0, 0x080D8CD8, XV_POOL },
	{ 0x080DAEB6, 0x080DAEB8, XV_RAW },
	{ 0x080DAEB8, 0x080DAEBC, XV_POOL },
	{ 0x080DAEBC, 0x080DAEC8, XV_TABLE },
	{ 0x080DAF6E, 0x080DAF70, XV_RAW },
	{ 0x080DAF70, 0x080DAF74, XV_POOL },
	{ 0x080DAF74, 0x080DAF80, XV_TABLE },
	{ 0x080DB082, 0x080DB084, XV_RAW },
	{ 0x080DB084, 0x080DB088, XV_POOL },
	{ 0x080DB088, 0x080DB0A0, XV_RAW },
	{ 0x080DB0A0, 0x080DB0AC, XV_POOL },
	{ 0x080DC706, 0x080DC708, XV_RAW },
	{ 0x080DC708, 0x080DC70C, XV_POOL },
	{ 0x080DC70C, 0x080DC718, XV_TABLE },
	{ 0x080DC788, 0x080DC78C, XV_POOL },
	{ 0x080DC78C, 0x080DC794, XV_TABLE },
	{ 0x080DC93E, 0x080DC940, XV_RAW },
	{ 0x080DC940, 0x080DC948, XV_POOL },
	{ 0x080DC948, 0x080DC950, XV_RAW },
	{ 0x080DC950, 0x080DC954, XV_RAW },
	{ 0x080DC954, 0x080DC968, XV_POOL },
	{ 0x080E1F02, 0x080E1F04, XV_RAW },
	{ 0x080E1F04, 0x080E1F08, XV_POOL },
	{ 0x080E1F08, 0x080E1F14, XV_TABLE },
	{ 0x080E597E, 0x080E5980, XV_RAW },
	{ 0x080E5980, 0x080E5984, XV_POOL },
	{ 0x080E5984, 0x080E5990, XV_TABLE },
	{ 0x080E5B10, 0x080E5B18, XV_POOL },
	{ 0x080E5B18, 0x080E5B20, XV_RAW },
	{ 0x080E5B20, 0x080E5B28, XV_RAW },
	{ 0x080E7DD6, 0x080E7DD8, XV_RAW },
	{ 0x080E7DD8, 0x080E7DDC, XV_POOL },
	{ 0x080E7DDC, 0x080E7DE8, XV_TABLE },
	{ 0x080E7E46, 0x080E7E48, XV_RAW },
	{ 0x080E7E48, 0x080E7E4C, XV_POOL },
	{ 0x080E7E4C, 0x080E7E50, XV_RAW },
	{ 0x080E7EEC, 0x080E7EF0, XV_POOL },
	{ 0x080E7EF0, 0x080E7EF8, XV_RAW },
	{ 0x080E7F06, 0x080E7F08, XV_RAW },
	{ 0x080E7F08, 0x080E7F0C, XV_POOL },
	{ 0x080E7F0C, 0x080E7F18, XV_TABLE },
	{ 0x080E8032, 0x080E8034, XV_RAW },
	{ 0x080E8034, 0x080E803C, XV_POOL },
	{ 0x080E803C, 0x080E8044, XV_RAW },
	{ 0x080E8044, 0x080E8048, XV_RAW },
	{ 0x080E8056, 0x080E8058, XV_RAW },
	{ 0x080E8058, 0x080E805C, XV_POOL },
	{ 0x080E805C, 0x080E8068, XV_TABLE },
	{ 0x080E80BE, 0x080E80C0, XV_RAW },
	{ 0x080E80C0, 0x080E80C4, XV_POOL },
	{ 0x080E80C4, 0x080E80C8, XV_RAW },
	{ 0x080EC812, 0x080EC814, XV_RAW },
	{ 0x080EC814, 0x080EC818, XV_POOL },
	{ 0x080EC818, 0x080EC884, XV_TABLE },
};
static const XvPair misc_calls[] = {
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0800DD78, 0x08010018 },   /* map:calls+bytes, SAME */
	{ 0x0801DF0C, 0x08021AA4 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x0800C6C0, 0x0800E2C0 },   /* map:calls+bytes, SAME */
	{ 0x0802D4E6, 0x0802E070 },   /* map:bytes, SAME */
	{ 0x08010D18, 0x08013682 },   /* map:calls, DIFF (audited) */
	{ 0x0800CE1E, 0x0800EB9E },   /* map:calls, LAYOUT */
	{ 0x0800C7CC, 0x0800E3BE },   /* map:calls, DIFF (audited) */
	{ 0x08002C44, 0x08002DD8 },   /* map:bytes, SAME */
	{ 0x08002C1C, 0x08002DB0 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C3A, 0x0801A146 },   /* project:families, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x080172CE, 0x0801A4D0 },   /* map:bytes, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080E450E, 0x080E5736 },   /* map:bytes, SAME */
	{ 0x080EA08C, 0x08E00C00 },   /* a stub, STUB */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800B290, 0x0800CBD8 },   /* map:bytes, SAME */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08002D10, 0x08002EAC },   /* map:bytes, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x0802EFFE, 0x0802EF5C },   /* map:bytes, SAME */
	{ 0x0800D586, 0x0800F656 },   /* map:bytes, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x080138EA, 0x08016C8A },   /* project:cangard, DIFF (audited) */
	{ 0x0800C768, 0x0800E2FC },   /* project:chips, DIFF (audited) */
	{ 0x0800CD84, 0x0800EAFA },   /* map:calls, LAYOUT */
	{ 0x08012704, 0x08015B54 },   /* map:calls, DIFF (audited) */
	{ 0x080127CE, 0x08015BEC },   /* map:calls, DIFF (audited) */
	{ 0x0800D544, 0x0800F614 },   /* map:bytes, SAME */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
	{ 0x0800B5A8, 0x0800CFA6 },   /* map:bytes, SAME */
	{ 0x0800B614, 0x0800D012 },   /* map:bytes, SAME */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x0800B4D0, 0x0800CEA0 },   /* map:bytes, SAME */
	{ 0x08002E0A, 0x08002FA6 },   /* map:bytes, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x080EA0BA, 0x08E00C00 },   /* a stub, STUB */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x080012CC, 0x08001330 },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x080E1F50, 0x080E3094 },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080E5A52, 0x080E6DCA },   /* map:bytes, SAME */
	{ 0x0800931C, 0x0800AB3A },   /* map:calls, DIFF (audited) */
	{ 0x080D3286, 0x08E00F36 },   /* a helper, HELPER */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair misc_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080096C5, 0x08E00C05 },
	{ 0x0800E17D, 0x08E00C05 },
	{ 0x0800E239, 0x08E00C05 },
	{ 0x0800E265, 0x08E00C05 },
	{ 0x0800E5AB, 0x08E00C05 },
	{ 0x080124C9, 0x08E00C05 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x0802D62F, 0x08E00C05 },
	{ 0x0802D669, 0x08E00C05 },
	{ 0x0802D679, 0x08E00C05 },
	{ 0x080CA485, 0x08E00C05 },
	{ 0x080CB29B, 0x08E00C05 },
	{ 0x080CECB1, 0x08E00C05 },
	{ 0x080CFA79, 0x08E00C05 },
	{ 0x080D0D21, 0x080D0CF9 },
	{ 0x080D14C7, 0x080D1621 },
	{ 0x080D151F, 0x08E00C05 },
	{ 0x080DC03D, 0x08E00C05 },
	{ 0x080E1F51, 0x080E3095 },
	{ 0x080E1F6F, 0x080E30B3 },
	{ 0x080E6CF5, 0x08E00C05 },
	{ 0x080E86EF, 0x08E00C05 },
	{ 0x080E9E8B, 0x08E00C05 },
	{ 0x080EA961, 0x08E00C05 },
};
static const XvImm misc_imms[] = {
	{ 0x080D80AA, THUMB_MOVS, 0, 0, 0x70, 0x5F },   /* its sound 0x70: BN5's copied to BN6's slot 0x5f */
	{ 0x080D837A, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D8862, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D892A, THUMB_MOVS, 0, 0, 0xBA, 0x60 },   /* its sound 0xba: BN5's copied to BN6's slot 0x60 */
	{ 0x080D8C30, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DAF44, THUMB_LDR, 0, 1, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DC762, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DC7A6, THUMB_MOVS, 0, 0, 0x6, 0x59 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 */
	{ 0x080DC7A8, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 (its high part) */
	{ 0x080E1F22, THUMB_MOVS, 2, 0, 0x2, 0xA2 },   /* its sprite: list 5 0x2 in BN5, 0xa2 in BN6 (BN5's copied there) */
};
static const XvNumber misc_numbers[] = {
	{ 0x080D8418, 0x00000C4E, 0x00000CF4 },
	{ 0x080D8A38, 0x01000417, 0x010004FC },
	{ 0x080D8A3C, 0x0A050300, 0x0A050300 },
	{ 0x080D8CD0, 0x00001011, 0x000010B8 },
	{ 0x080D8CD4, 0x0A050300, 0x0A050300 },
	{ 0x080DB0A0, 0x00000C3A, 0x00000CF5 },
	{ 0x080DB0A4, 0x04050300, 0x04050300 },
	{ 0x080DC958, 0x01041030, 0x010410FD },
	{ 0x080DC95C, 0x0A050100, 0x0A050100 },
};
static const XvSprite misc_sprites[] = {
	{ 3, 0x3A, 3, 0xF5, XC_ART + 0x2E800, 0x1000 },
	{ 3, 0x4E, 3, 0xF4, XC_ART + 0x2F800, 0x800 },
	{ 3, 0x31, 3, 0xF2, XC_ART + 0x30000, 0x800 },
	{ 1, 0x17, 1, 0xFC, XC_ART + 0x30800, 0x1000 },
};
static const XvByte misc_bytes[] = {
	{ 0x080D0C0C, 0x31, 0xF2 },   /* 080D0C0C's row 0: its sprite list 3 0x31 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080D0C12, 0x31, 0xF2 },   /* 080D0C0C's row 1: its sprite list 3 0x31 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080D0C18, 0x31, 0xF2 },   /* 080D0C0C's row 2: its sprite list 3 0x31 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080D0C1E, 0x31, 0xF2 },   /* 080D0C0C's row 3: its sprite list 3 0x31 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080D0C24, 0x31, 0xF2 },   /* 080D0C0C's row 4: its sprite list 3 0x31 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080D0C2A, 0x31, 0xF2 },   /* 080D0C0C's row 5: its sprite list 3 0x31 in BN5, 0xf2 in BN6 (BN5's copied there) */
};
static const XvType misc_types[] = { { 3, 0x56, XV_TYPE_MOVED }, { 3, 0x5B, XV_TYPE_MOVED }, { 3, 0x8D, XV_TYPE_MOVED }, { 3, 0x90, XV_TYPE_MOVED }, { 3, 0x92, XV_TYPE_MOVED }, { 3, 0xA5, XV_TYPE_MOVED }, { 3, 0xB1, XV_TYPE_MOVED }, { 4, 0x14, XV_TYPE_MOVED }, { 4, 0x46, XV_TYPE_MOVED }, { 4, 0x64, XV_TYPE_MOVED }, { 4, 0x65, XV_TYPE_MOVED }, { 4, 0x66, XV_TYPE_MOVED } };
static const XcSong misc_songs[] = { { 0x70, 0x5F }, { 0xBA, 0x60 }, { 0x105, 0x59 } };

#define MISC_CODE { .name = "Misc (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = misc_blocks, .nblocks = (int)(sizeof misc_blocks / sizeof *misc_blocks), \
	.data = misc_data, .ndata = (int)(sizeof misc_data / sizeof *misc_data), \
	.calls = misc_calls, .ncalls = (int)(sizeof misc_calls / sizeof *misc_calls), \
	.words = misc_words, .nwords = (int)(sizeof misc_words / sizeof *misc_words), \
	.imms = misc_imms, .nimms = (int)(sizeof misc_imms / sizeof *misc_imms), \
	.numbers = misc_numbers, .nnumbers = (int)(sizeof misc_numbers / sizeof *misc_numbers), \
	.sprites = misc_sprites, .nsprites = (int)(sizeof misc_sprites / sizeof *misc_sprites), \
	.types = misc_types, .ntypes = (int)(sizeof misc_types / sizeof *misc_types), \
	.bytes = misc_bytes, .nbytes = (int)(sizeof misc_bytes / sizeof *misc_bytes) }
/* ---- Vulcan: BN5's attack 0x19 (080EC6B9) as BN6's 0x69 ---- */

static const XvBlock vulcan_blocks[] = {
	{ 0x08016634, 0x0801663C, XC_CODE + 0x8770, 0xB384251Bu },
	{ 0x08016B96, 0x08016BBC, XC_CODE + 0x8782, 0xA53A3BEFu },
	{ 0x080C6C08, 0x080C6E28, XC_CODE + 0x87B0, 0xFFCD61DDu },
	{ 0x080EC6B8, 0x080EC7DE, XC_CODE + 0x89D0, 0x755A6368u },
};
static const XvData vulcan_data[] = {
	{ 0x080C6C08, 0x080C6C80, XV_RAW },
	{ 0x080C6C8E, 0x080C6C90, XV_RAW },
	{ 0x080C6C90, 0x080C6C94, XV_POOL },
	{ 0x080C6C94, 0x080C6CA0, XV_TABLE },
	{ 0x080C6D24, 0x080C6D38, XV_RAW },
	{ 0x080C6D38, 0x080C6D3C, XV_POOL },
	{ 0x080C6D3C, 0x080C6D44, XV_TABLE },
	{ 0x080C6D7E, 0x080C6D80, XV_RAW },
	{ 0x080C6D80, 0x080C6D84, XV_POOL },
	{ 0x080C6D84, 0x080C6D8C, XV_TABLE },
	{ 0x080C6E24, 0x080C6E28, XV_POOL },
	{ 0x080EC6C6, 0x080EC6C8, XV_RAW },
	{ 0x080EC6C8, 0x080EC6CC, XV_POOL },
	{ 0x080EC6CC, 0x080EC6D8, XV_TABLE },
	{ 0x080EC794, 0x080EC79C, XV_POOL },
	{ 0x080EC79C, 0x080EC7A2, XV_RAW },
};
static const XvPair vulcan_calls[] = {
	{ 0x08016BBC, 0x0801A0BA },   /* search, SAME */
	{ 0x080165E4, 0x08019F44 },   /* project:families, DIFF (audited) */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C56, 0x0801A166 },   /* project:cangard, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08018838, 0x0801BD3C },   /* map:bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair vulcan_words[] = {
	{ 0x080138EB, 0x08016C8B },
	{ 0x080EC7A9, 0x080ED335 },
};
static const XvImm vulcan_imms[] = {
	{ 0x080C6CF4, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvSprite vulcan_sprites[] = {
	{ 5, 0x0F, 5, 0xFC, XC_ART + 0x31800, 0x1800 },
	{ 5, 0x04, 5, 0xFB, XC_ART + 0x33000, 0x1000 },
};
static const XvId vulcan_effects[] = { { 0x3E, 0xF1 }, { 0x38, 0xF0 }, { 0x3D, 0xEF }, { 0x58, 0xEE } };
static const XvByte vulcan_bytes[] = {
	{ 0x080C6C5E, 0x3E, 0xF1 },   /* 080C6C08's row 14: its effect 0x3e in BN5, 0xf1 in BN6 */
	{ 0x080C6C64, 0x38, 0xF0 },   /* 080C6C08's row 15: its effect 0x38 in BN5, 0xf0 in BN6 */
	{ 0x080C6C6A, 0x3D, 0xEF },   /* 080C6C08's row 16: its effect 0x3d in BN5, 0xef in BN6 */
	{ 0x080C6C70, 0x58, 0xEE },   /* 080C6C08's row 17: its effect 0x58 in BN5, 0xee in BN6 */
	{ 0x080C6C76, 0x58, 0xEE },   /* 080C6C08's row 18: its effect 0x58 in BN5, 0xee in BN6 */
	{ 0x080C6C7C, 0x58, 0xEE },   /* 080C6C08's row 19: its effect 0x58 in BN5, 0xee in BN6 */
	{ 0x080C6C52, 0x20, 0xC0 },   /* the obstacle strike's shot's effect (the table 0x080C6C08's row 12, +2: the parameter the strike spawns the third kind's 0x12 with, BN5 0x080CAB40; the chips' Vulcan shots their own rows): BN5's 0x20, whose sprite BN6 has none of by its bytes, copied by the Souls at their 0xC0 (tools/xsoul.py's EFFECT_ORDER; their 0x03 the Navis' since DarkProto) */
};
static const XvType vulcan_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0x12, XV_TYPE_MOVED } };

#define VULCAN_CODE { .name = "Vulcan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = vulcan_blocks, .nblocks = (int)(sizeof vulcan_blocks / sizeof *vulcan_blocks), \
	.data = vulcan_data, .ndata = (int)(sizeof vulcan_data / sizeof *vulcan_data), \
	.calls = vulcan_calls, .ncalls = (int)(sizeof vulcan_calls / sizeof *vulcan_calls), \
	.words = vulcan_words, .nwords = (int)(sizeof vulcan_words / sizeof *vulcan_words), \
	.imms = vulcan_imms, .nimms = (int)(sizeof vulcan_imms / sizeof *vulcan_imms), \
	.sprites = vulcan_sprites, .nsprites = (int)(sizeof vulcan_sprites / sizeof *vulcan_sprites), \
	.effects = vulcan_effects, .neffects = (int)(sizeof vulcan_effects / sizeof *vulcan_effects), \
	.types = vulcan_types, .ntypes = (int)(sizeof vulcan_types / sizeof *vulcan_types), \
	.bytes = vulcan_bytes, .nbytes = (int)(sizeof vulcan_bytes / sizeof *vulcan_bytes) }
/* ---- Spreads: BN5's attack 0x25 (080ED093) as BN6's 0x75 ---- */

static const XvBlock spreads_blocks[] = {
	{ 0x080CC878, 0x080CC89C, XC_CODE + 0x8B00, 0xBED8190Eu },
	{ 0x080CC8B0, 0x080CCA04, XC_CODE + 0x8B30, 0xA5A768A0u },
	{ 0x080CCA62, 0x080CCACC, XC_CODE + 0x8C92, 0x52845C15u },
	{ 0x080E36DC, 0x080E36F8, XC_CODE + 0x8D00, 0x5F51E73Au },
	{ 0x080ED092, 0x080ED180, XC_CODE + 0x8D22, 0x79BE7235u },
};
static const XvData spreads_data[] = {
	{ 0x080CC88A, 0x080CC88C, XV_RAW },
	{ 0x080CC88C, 0x080CC890, XV_POOL },
	{ 0x080CC890, 0x080CC89C, XV_TABLE },
	{ 0x080CC964, 0x080CC968, XV_POOL },
	{ 0x080CC968, 0x080CC990, XV_RAW },
	{ 0x080CC9FA, 0x080CC9FC, XV_RAW },
	{ 0x080CC9FC, 0x080CCA00, XV_POOL },
	{ 0x080CCA00, 0x080CCA04, XV_TABLE },
	{ 0x080CCAC2, 0x080CCAC4, XV_RAW },
	{ 0x080CCAC4, 0x080CCACC, XV_POOL },
	{ 0x080ED0A0, 0x080ED0A4, XV_POOL },
	{ 0x080ED0A4, 0x080ED0B0, XV_TABLE },
	{ 0x080ED0EC, 0x080ED0F0, XV_POOL },
	{ 0x080ED0F0, 0x080ED0F4, XV_RAW },
	{ 0x080ED146, 0x080ED148, XV_RAW },
	{ 0x080ED148, 0x080ED14C, XV_POOL },
	{ 0x080ED14C, 0x080ED150, XV_RAW },
};
static const XvPair spreads_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080172CE, 0x0801A4D0 },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair spreads_words[] = {
	{ 0x080CC89D, 0x080CCD31 },
	{ 0x080CCA05, 0x080CCE99 },
};
static const XvImm spreads_imms[] = {
	{ 0x080CC8B4, THUMB_MOVS, 2, 0, 0x1D, 0xF3 },   /* its sprite: list 4 0x1d in BN5, 0xf3 in BN6 (BN5's copied there) */
	{ 0x080CC9A4, THUMB_LDR, 0, 1, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvNumber spreads_numbers[] = {
	{ 0x080CCAC4, 0x00011D10, 0x0001F310 },
};
static const XvSprite spreads_sprites[] = {
	{ 4, 0x1D, 4, 0xF3, XC_ART + 0x34000, 0x1000 },
};
static const XvType spreads_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0x3B, XV_TYPE_MOVED }, { 4, 0x28, XV_TYPE_SHARED } };

#define SPREADS_CODE { .name = "Spreads (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = spreads_blocks, .nblocks = (int)(sizeof spreads_blocks / sizeof *spreads_blocks), \
	.data = spreads_data, .ndata = (int)(sizeof spreads_data / sizeof *spreads_data), \
	.calls = spreads_calls, .ncalls = (int)(sizeof spreads_calls / sizeof *spreads_calls), \
	.words = spreads_words, .nwords = (int)(sizeof spreads_words / sizeof *spreads_words), \
	.imms = spreads_imms, .nimms = (int)(sizeof spreads_imms / sizeof *spreads_imms), \
	.numbers = spreads_numbers, .nnumbers = (int)(sizeof spreads_numbers / sizeof *spreads_numbers), \
	.sprites = spreads_sprites, .nsprites = (int)(sizeof spreads_sprites / sizeof *spreads_sprites), \
	.types = spreads_types, .ntypes = (int)(sizeof spreads_types / sizeof *spreads_types) }
/* ---- DarkCirc: BN5's support 0x2a (080E75DD) as BN6's 0x54 ---- */

static const XvBlock darkcirc_blocks[] = {
	{ 0x080D750C, 0x080D77FA, XC_CODE + 0x8E10, 0x5A1AAF5Fu },
	{ 0x080D7880, 0x080D78AC, XC_CODE + 0x9100, 0x744C637Bu },
	{ 0x080E7544, 0x080E75FE, XC_CODE + 0x9130, 0x5E71E8A7u },
};
static const XvData darkcirc_data[] = {
	{ 0x080D751E, 0x080D7520, XV_RAW },
	{ 0x080D7520, 0x080D7524, XV_POOL },
	{ 0x080D7524, 0x080D7530, XV_TABLE },
	{ 0x080D759E, 0x080D75A0, XV_RAW },
	{ 0x080D75A0, 0x080D75A4, XV_POOL },
	{ 0x080D75A4, 0x080D75AC, XV_TABLE },
	{ 0x080D7638, 0x080D763C, XV_POOL },
	{ 0x080D763C, 0x080D7644, XV_TABLE },
	{ 0x080D7718, 0x080D771C, XV_POOL },
	{ 0x080D771C, 0x080D772C, XV_RAW },
	{ 0x080D7782, 0x080D7784, XV_RAW },
	{ 0x080D7784, 0x080D7788, XV_POOL },
	{ 0x080D779A, 0x080D779C, XV_RAW },
	{ 0x080D779C, 0x080D77A0, XV_POOL },
	{ 0x080D77A0, 0x080D77AC, XV_TABLE },
	{ 0x080E7552, 0x080E7554, XV_RAW },
	{ 0x080E7554, 0x080E7558, XV_POOL },
	{ 0x080E7558, 0x080E7564, XV_TABLE },
	{ 0x080E7572, 0x080E7574, XV_RAW },
	{ 0x080E7574, 0x080E7578, XV_POOL },
	{ 0x080E7578, 0x080E7588, XV_TABLE },
	{ 0x080E75D4, 0x080E75D8, XV_POOL },
	{ 0x080E75D8, 0x080E75DC, XV_RAW },
};
static const XvPair darkcirc_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800E140, 0x080103BC },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800BB4C, 0x0800D5F0 },   /* map:bytes, SAME */
	{ 0x0800B5DE, 0x0800CFDC },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080D77FA, 0x080D80CA },   /* search, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair darkcirc_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x080D77FB, 0x080D80CB },
};
static const XvImm darkcirc_imms[] = {
	{ 0x080D7534, THUMB_MOVS, 2, 0, 0x22, 0xF2 },   /* its sprite: list 4 0x22 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080D75EC, THUMB_MOVS, 0, 0, 0xF, 0x4E },   /* its sound 0x10e: BN5's copied to BN6's slot 0x4e */
	{ 0x080D75EE, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x10e: BN5's copied to BN6's slot 0x4e (its high part) */
	{ 0x080D77B0, THUMB_MOVS, 2, 0, 0x22, 0xF2 },   /* its sprite: list 4 0x22 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080D77EA, THUMB_MOVS, 0, 0, 0xBD, 0x4F },   /* its sound 0xbd: BN5's copied to BN6's slot 0x4f */
};
static const XvSprite darkcirc_sprites[] = {
	{ 4, 0x22, 4, 0xF2, XC_ART + 0x35000, 0x800 },
};
static const XvType darkcirc_types[] = { { 3, 0x89, XV_TYPE_MOVED }, { 3, 0x8A, XV_TYPE_MOVED }, { 4, 0x5E, XV_TYPE_MOVED } };
static const XcSong darkcirc_songs[] = { { 0xBD, 0x4F }, { 0x10E, 0x4E } };

#define DARKCIRC_CODE { .name = "DarkCirc (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = darkcirc_blocks, .nblocks = (int)(sizeof darkcirc_blocks / sizeof *darkcirc_blocks), \
	.data = darkcirc_data, .ndata = (int)(sizeof darkcirc_data / sizeof *darkcirc_data), \
	.calls = darkcirc_calls, .ncalls = (int)(sizeof darkcirc_calls / sizeof *darkcirc_calls), \
	.words = darkcirc_words, .nwords = (int)(sizeof darkcirc_words / sizeof *darkcirc_words), \
	.imms = darkcirc_imms, .nimms = (int)(sizeof darkcirc_imms / sizeof *darkcirc_imms), \
	.sprites = darkcirc_sprites, .nsprites = (int)(sizeof darkcirc_sprites / sizeof *darkcirc_sprites), \
	.types = darkcirc_types, .ntypes = (int)(sizeof darkcirc_types / sizeof *darkcirc_types) }
/* ---- DrkSonic: BN5's support 0x1b (080E5F31) as BN6's 0x45 ---- */

static const XvBlock drksonic_blocks[] = {
	{ 0x080D5240, 0x080D53A0, XC_CODE + 0x91F0, 0xF78416AFu },
	{ 0x080D53B0, 0x080D53F0, XC_CODE + 0x9350, 0x75186ED8u },
	{ 0x080D540A, 0x080D5634, XC_CODE + 0x9392, 0x358997F9u },
	{ 0x080E5E88, 0x080E5F52, XC_CODE + 0x95C0, 0x831E5B08u },
};
static const XvData drksonic_data[] = {
	{ 0x080D5240, 0x080D5254, XV_RAW },
	{ 0x080D5262, 0x080D5264, XV_RAW },
	{ 0x080D5264, 0x080D5268, XV_POOL },
	{ 0x080D5268, 0x080D5274, XV_TABLE },
	{ 0x080D52FE, 0x080D5300, XV_RAW },
	{ 0x080D5300, 0x080D530C, XV_POOL },
	{ 0x080D530C, 0x080D5314, XV_RAW },
	{ 0x080D533A, 0x080D533C, XV_RAW },
	{ 0x080D533C, 0x080D5340, XV_POOL },
	{ 0x080D5340, 0x080D5360, XV_TABLE },
	{ 0x080D5394, 0x080D5398, XV_POOL },
	{ 0x080D5398, 0x080D53A0, XV_TABLE },
	{ 0x080D53DA, 0x080D53DC, XV_RAW },
	{ 0x080D53DC, 0x080D53E0, XV_POOL },
	{ 0x080D53E0, 0x080D53F0, XV_TABLE },
	{ 0x080D5456, 0x080D5458, XV_RAW },
	{ 0x080D5458, 0x080D5460, XV_POOL },
	{ 0x080D5460, 0x080D5474, XV_TABLE },
	{ 0x080D5474, 0x080D547E, XV_RAW },
	{ 0x080D5492, 0x080D5494, XV_RAW },
	{ 0x080D5494, 0x080D5498, XV_POOL },
	{ 0x080D5498, 0x080D54A0, XV_RAW },
	{ 0x080D555E, 0x080D5560, XV_RAW },
	{ 0x080D5560, 0x080D5564, XV_POOL },
	{ 0x080D5564, 0x080D556C, XV_RAW },
	{ 0x080D558E, 0x080D5590, XV_RAW },
	{ 0x080D5590, 0x080D5594, XV_POOL },
	{ 0x080D55AE, 0x080D55B0, XV_RAW },
	{ 0x080D55B0, 0x080D55B4, XV_POOL },
	{ 0x080D5626, 0x080D5628, XV_RAW },
	{ 0x080D5628, 0x080D5634, XV_POOL },
	{ 0x080E5E96, 0x080E5E98, XV_RAW },
	{ 0x080E5E98, 0x080E5E9C, XV_POOL },
	{ 0x080E5E9C, 0x080E5EA8, XV_TABLE },
	{ 0x080E5EB6, 0x080E5EB8, XV_RAW },
	{ 0x080E5EB8, 0x080E5EBC, XV_POOL },
	{ 0x080E5EBC, 0x080E5ECC, XV_TABLE },
	{ 0x080E5F1C, 0x080E5F20, XV_POOL },
	{ 0x080E5F20, 0x080E5F30, XV_RAW },
};
static const XvPair drksonic_calls[] = {
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08002C44, 0x08002DD8 },   /* map:bytes, SAME */
	{ 0x0801797C, 0x0801ADFA },   /* map:bytes, SAME */
	{ 0x0800D5A2, 0x0800F672 },   /* map:bytes, SAME */
	{ 0x08017FCC, 0x0801B394 },   /* map:calls, DIFF (audited) */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08016C70, 0x0801A180 },   /* map:bytes, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x0802EFFE, 0x0802EF5C },   /* map:bytes, SAME */
	{ 0x0800D586, 0x0800F656 },   /* map:bytes, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
	{ 0x0800CD84, 0x0800EAFA },   /* map:calls, LAYOUT */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800D544, 0x0800F614 },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair drksonic_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080133C5, 0x080165B9 },
	{ 0x080134A1, 0x080166AF },
	{ 0x08013825, 0x08016B03 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x08014709, 0x08017CC1 },
	{ 0x080D53A1, 0x080D5A49 },
	{ 0x080D53F1, 0x080D5A99 },
};
static const XvImm drksonic_imms[] = {
	{ 0x080D5282, THUMB_MOVS, 2, 0, 0x8, 0xFB },   /* its sprite: list 1 0x8 in BN5, 0xfb in BN6 (BN5's copied there) */
	{ 0x080D54DC, THUMB_MOVS, 0, 0, 0x70, 0x5F },   /* its sound 0x70: BN5's copied to BN6's slot 0x5f */
};
static const XvNumber drksonic_numbers[] = {
	{ 0x080D562C, 0x0605FF01, 0x0605FF01 },
};
static const XvSprite drksonic_sprites[] = {
	{ 1, 0x08, 1, 0xFB, XC_ART + 0x35800, 0x2000 },
};
static const XvType drksonic_types[] = { { 3, 0x78, XV_TYPE_MOVED }, { 4, 0x4A, XV_TYPE_MOVED } };
static const XcSong drksonic_songs[] = { { 0x70, 0x5F } };

#define DRKSONIC_CODE { .name = "DrkSonic (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = drksonic_blocks, .nblocks = (int)(sizeof drksonic_blocks / sizeof *drksonic_blocks), \
	.data = drksonic_data, .ndata = (int)(sizeof drksonic_data / sizeof *drksonic_data), \
	.calls = drksonic_calls, .ncalls = (int)(sizeof drksonic_calls / sizeof *drksonic_calls), \
	.words = drksonic_words, .nwords = (int)(sizeof drksonic_words / sizeof *drksonic_words), \
	.imms = drksonic_imms, .nimms = (int)(sizeof drksonic_imms / sizeof *drksonic_imms), \
	.numbers = drksonic_numbers, .nnumbers = (int)(sizeof drksonic_numbers / sizeof *drksonic_numbers), \
	.sprites = drksonic_sprites, .nsprites = (int)(sizeof drksonic_sprites / sizeof *drksonic_sprites), \
	.types = drksonic_types, .ntypes = (int)(sizeof drksonic_types / sizeof *drksonic_types) }
/* ---- NumbrMan: BN5's navi 0x0 (080BB629) as BN6's 0x1d ---- */

static const XvBlock numbrman_blocks[] = {
	{ 0x080BB434, 0x080BB64E, XC_CODE + 0x9690, 0x1FA0548Cu },
	{ 0x080C4214, 0x080C43CE, XC_CODE + 0x98B0, 0x5C6519A0u },
	{ 0x080C5346, 0x080C5386, XC_CODE + 0x9A72, 0xCBC3BA1Eu },
};
static const XvData numbrman_data[] = {
	{ 0x080BB446, 0x080BB448, XV_RAW },
	{ 0x080BB448, 0x080BB44C, XV_POOL },
	{ 0x080BB44C, 0x080BB458, XV_TABLE },
	{ 0x080BB4BA, 0x080BB4BC, XV_RAW },
	{ 0x080BB4BC, 0x080BB4C0, XV_POOL },
	{ 0x080BB4C0, 0x080BB4D0, XV_TABLE },
	{ 0x080BB542, 0x080BB544, XV_RAW },
	{ 0x080BB544, 0x080BB548, XV_POOL },
	{ 0x080BB548, 0x080BB550, XV_TABLE },
	{ 0x080BB5B6, 0x080BB5B8, XV_RAW },
	{ 0x080BB5B8, 0x080BB5C0, XV_POOL },
	{ 0x080BB5C0, 0x080BB5D0, XV_RAW },
	{ 0x080C4214, 0x080C4216, XV_RAW },
	{ 0x080C4224, 0x080C4228, XV_POOL },
	{ 0x080C4228, 0x080C4234, XV_TABLE },
	{ 0x080C4280, 0x080C4284, XV_POOL },
	{ 0x080C42D0, 0x080C42D4, XV_POOL },
	{ 0x080C42D4, 0x080C42DC, XV_TABLE },
	{ 0x080C432C, 0x080C4330, XV_POOL },
	{ 0x080C4330, 0x080C4340, XV_TABLE },
};
static const XvPair numbrman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x08002BF8, 0x08002D8C },   /* map:bytes, SAME */
	{ 0x08002D40, 0x08002EDC },   /* map:bytes, SAME */
	{ 0x08002D34, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x08002C34, 0x08002DC8 },   /* map:bytes, SAME */
	{ 0x08002C20, 0x08002DB4 },   /* near, SAME */
	{ 0x08002DA2, 0x08002F3E },   /* map:bytes, SAME */
	{ 0x08002D66, 0x08002F02 },   /* near, SAME */
	{ 0x08002B4C, 0x08002CE0 },   /* map:bytes, SAME */
	{ 0x08002AEA, 0x08002C7E },   /* map:bytes, SAME */
	{ 0x08001336, 0x0800139A },   /* map:bytes, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair numbrman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm numbrman_imms[] = {
	{ 0x080BB45C, THUMB_MOVS, 2, 0, 0x9, 0x22 },   /* BN5's Navi 9's battle sprite: list 2 0x9 in BN5, 0x22 in BN6 (the Navis') */
};
static const XvByte numbrman_bytes[] = {
	{ 0x080C4215, 0x06, 0xAC },   /* 080C4214's row 0: its sprite list 4 0x6 in BN5, 0xac in BN6 (BN5's copied there) */
};
static const XvType numbrman_types[] = { { 1, 0x0F, XV_TYPE_MOVED }, { 1, 0x5C, XV_TYPE_MOVED }, { 3, 0x05, XV_TYPE_SHARED } };

#define NUMBRMAN_CODE { .name = "NumbrMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = numbrman_blocks, .nblocks = (int)(sizeof numbrman_blocks / sizeof *numbrman_blocks), \
	.data = numbrman_data, .ndata = (int)(sizeof numbrman_data / sizeof *numbrman_data), \
	.calls = numbrman_calls, .ncalls = (int)(sizeof numbrman_calls / sizeof *numbrman_calls), \
	.words = numbrman_words, .nwords = (int)(sizeof numbrman_words / sizeof *numbrman_words), \
	.imms = numbrman_imms, .nimms = (int)(sizeof numbrman_imms / sizeof *numbrman_imms), \
	.types = numbrman_types, .ntypes = (int)(sizeof numbrman_types / sizeof *numbrman_types), \
	.bytes = numbrman_bytes, .nbytes = (int)(sizeof numbrman_bytes / sizeof *numbrman_bytes) }
/* ---- KnightMan: BN5's navi 0x5 (080B9F4D) as BN6's 0x22 ---- */

static const XvBlock knightman_blocks[] = {
	{ 0x080B9D10, 0x080B9F80, XC_CODE + 0x9AC0, 0x2E1E0154u },
	{ 0x080C7772, 0x080C77AC, XC_CODE + 0x9D32, 0x473CBAC8u },
};
static const XvData knightman_data[] = {
	{ 0x080B9D22, 0x080B9D24, XV_RAW },
	{ 0x080B9D24, 0x080B9D28, XV_POOL },
	{ 0x080B9D28, 0x080B9D34, XV_TABLE },
	{ 0x080B9DA6, 0x080B9DA8, XV_RAW },
	{ 0x080B9DA8, 0x080B9DAC, XV_POOL },
	{ 0x080B9DAC, 0x080B9DBC, XV_TABLE },
	{ 0x080B9E66, 0x080B9E68, XV_RAW },
	{ 0x080B9E68, 0x080B9E6C, XV_POOL },
	{ 0x080B9E6C, 0x080B9E74, XV_TABLE },
	{ 0x080B9EF8, 0x080B9EFC, XV_POOL },
	{ 0x080B9EFC, 0x080B9F04, XV_TABLE },
	{ 0x080B9F72, 0x080B9F74, XV_RAW },
	{ 0x080B9F74, 0x080B9F80, XV_POOL },
};
static const XvPair knightman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800ED06, 0x08010DF6 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080C3856, 0x080C5D6A },   /* map:bytes, SAME */
	{ 0x080C3840, 0x080C5D54 },   /* map:bytes, SAME */
	{ 0x080C386C, 0x080C5D80 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair knightman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm knightman_imms[] = {
	{ 0x080B9D38, THUMB_MOVS, 2, 0, 0xB, 0x24 },   /* BN5's Navi 11's battle sprite: list 2 0xb in BN5, 0x24 in BN6 (the Navis') */
	{ 0x080B9D82, THUMB_MOVS, 1, 0, 0xB, 0x24 },   /* a Navi's companion begun by its AI (the triple 0x0800ED1C's second table, BN6's twin 0x08010DF6 reading BN6_NAVI_COMPANION_REF's, grown by the Navis: KnightMan's overlay, its kind BN6's 23): BN5's AI index 0xb, BN6's 0x24 */
	{ 0x080B9DF6, THUMB_MOVS, 1, 0, 0xB, 0x24 },   /* a Navi's companion ended by its AI (the triple 0x0800EECC's second table, BN6's twin 0x08011044 reading BN6_NAVI_COMPANION_END_REF's, grown by the Navis): BN5's AI index 0xb, BN6's 0x24 */
	{ 0x080B9E1E, THUMB_MOVS, 0, 0, 0xC0, 0x62 },   /* its sound 0xc0: BN5's copied to BN6's slot 0x62 */
	{ 0x080B9F3E, THUMB_MOVS, 1, 0, 0xB, 0x24 },   /* a Navi's companion ended by its AI (the triple 0x0800EECC's second table, BN6's twin 0x08011044 reading BN6_NAVI_COMPANION_END_REF's, grown by the Navis): BN5's AI index 0xb, BN6's 0x24 */
};
static const XvType knightman_types[] = { { 1, 0x06, XV_TYPE_MOVED }, { 3, 0x17, XV_TYPE_SHARED } };
static const XcSong knightman_songs[] = { { 0xC0, 0x62 } };

#define KNIGHTMAN_CODE { .name = "KnightMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = knightman_blocks, .nblocks = (int)(sizeof knightman_blocks / sizeof *knightman_blocks), \
	.data = knightman_data, .ndata = (int)(sizeof knightman_data / sizeof *knightman_data), \
	.calls = knightman_calls, .ncalls = (int)(sizeof knightman_calls / sizeof *knightman_calls), \
	.words = knightman_words, .nwords = (int)(sizeof knightman_words / sizeof *knightman_words), \
	.imms = knightman_imms, .nimms = (int)(sizeof knightman_imms / sizeof *knightman_imms), \
	.types = knightman_types, .ntypes = (int)(sizeof knightman_types / sizeof *knightman_types) }
/* ---- Colonel: BN5's navi 0xa (080BA5F1) as BN6's 0x27 ---- */

static const XvBlock colonel_blocks[] = {
	{ 0x080BA368, 0x080BA6A8, XC_CODE + 0x9D70, 0xF4D02C86u },
	{ 0x080E1118, 0x080E125C, XC_CODE + 0xA0B0, 0xD30DB034u },
};
static const XvData colonel_data[] = {
	{ 0x080BA37A, 0x080BA37C, XV_RAW },
	{ 0x080BA37C, 0x080BA380, XV_POOL },
	{ 0x080BA380, 0x080BA38C, XV_TABLE },
	{ 0x080BA3F2, 0x080BA3F4, XV_RAW },
	{ 0x080BA3F4, 0x080BA3F8, XV_POOL },
	{ 0x080BA3F8, 0x080BA408, XV_TABLE },
	{ 0x080BA4AC, 0x080BA4B0, XV_POOL },
	{ 0x080BA4B0, 0x080BA4B8, XV_TABLE },
	{ 0x080BA57A, 0x080BA57C, XV_RAW },
	{ 0x080BA57C, 0x080BA584, XV_POOL },
	{ 0x080BA584, 0x080BA590, XV_RAW },
	{ 0x080BA590, 0x080BA594, XV_RAW },
	{ 0x080BA694, 0x080BA698, XV_POOL },
	{ 0x080BA698, 0x080BA6A0, XV_RAW },
	{ 0x080BA6A0, 0x080BA6A8, XV_POOL },
	{ 0x080E1128, 0x080E112C, XV_POOL },
	{ 0x080E112C, 0x080E1134, XV_TABLE },
	{ 0x080E11A2, 0x080E11A4, XV_RAW },
	{ 0x080E11A4, 0x080E11A8, XV_POOL },
	{ 0x080E11A8, 0x080E11B0, XV_RAW },
	{ 0x080E11B0, 0x080E11B8, XV_POOL },
	{ 0x080E1234, 0x080E1240, XV_POOL },
};
static const XvPair colonel_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800ED06, 0x08010DF6 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08008A1C, 0x0800A03C },   /* project:cangard, LAYOUT */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x080022E8, 0x08002378 },   /* map:bytes, SAME */
	{ 0x0800230A, 0x0800239A },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair colonel_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm colonel_imms[] = {
	{ 0x080BA390, THUMB_MOVS, 2, 0, 0x7, 0x20 },   /* BN5's Navi 7's battle sprite: list 2 0x7 in BN5, 0x20 in BN6 (the Navis') */
	{ 0x080BA3D4, THUMB_MOVS, 0, 0, 0x2, 0x1 },   /* a Navi's companion begun by its AI (the triple 0x0800ED1C's second table, BN6's twin 0x08010DF6 reading BN6_NAVI_COMPANION_REF's, grown by the Navis: KnightMan's overlay, its kind BN6's 23): its table 2, the same as 1 in both games, 1 in BN6 (the Navis' grown, NAVI_TRIPLES) */
	{ 0x080BA3D6, THUMB_MOVS, 1, 0, 0x7, 0x20 },   /* a Navi's companion begun by its AI (the triple 0x0800ED1C's second table, BN6's twin 0x08010DF6 reading BN6_NAVI_COMPANION_REF's, grown by the Navis: KnightMan's overlay, its kind BN6's 23): BN5's AI index 0x7, BN6's 0x20 */
	{ 0x080BA526, THUMB_ADDS, 0, 0, 0x48, 0xA8 },   /* its effects 0x48-0x4a in BN5, 0xa8-0xaa in BN6: Colonel's soldiers' bursts: 0x48 + its +5 (0x080BA524-0x080BA528), list 4's 0x1F, its animations 0-2 */
	{ 0x080BA5DC, THUMB_MOVS, 0, 0, 0x2, 0x1 },   /* a Navi's companion ended by its AI (the triple 0x0800EECC's second table, BN6's twin 0x08011044 reading BN6_NAVI_COMPANION_END_REF's, grown by the Navis): its table 2, the same as 1 in both games, 1 in BN6 (the Navis' grown, NAVI_TRIPLES) */
	{ 0x080BA5DE, THUMB_MOVS, 1, 0, 0x7, 0x20 },   /* a Navi's companion ended by its AI (the triple 0x0800EECC's second table, BN6's twin 0x08011044 reading BN6_NAVI_COMPANION_END_REF's, grown by the Navis): BN5's AI index 0x7, BN6's 0x20 */
};
static const XvNumber colonel_numbers[] = {
	{ 0x080E11B4, 0x03003B60, 0x03003B60 },
	{ 0x080E1238, 0x03003B60, 0x03003B60 },
	{ 0x080E123C, 0x03003750, 0x03003750 },
};
static const XvType colonel_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 1, 0x08, XV_TYPE_MOVED }, { 4, 0x0A, XV_TYPE_MOVED } };

#define COLONEL_CODE { .name = "Colonel (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = colonel_blocks, .nblocks = (int)(sizeof colonel_blocks / sizeof *colonel_blocks), \
	.data = colonel_data, .ndata = (int)(sizeof colonel_data / sizeof *colonel_data), \
	.calls = colonel_calls, .ncalls = (int)(sizeof colonel_calls / sizeof *colonel_calls), \
	.words = colonel_words, .nwords = (int)(sizeof colonel_words / sizeof *colonel_words), \
	.imms = colonel_imms, .nimms = (int)(sizeof colonel_imms / sizeof *colonel_imms), \
	.numbers = colonel_numbers, .nnumbers = (int)(sizeof colonel_numbers / sizeof *colonel_numbers), \
	.types = colonel_types, .ntypes = (int)(sizeof colonel_types / sizeof *colonel_types) }
/* ---- ShadowMan: BN5's navi 0xb (080BA343) as BN6's 0x28 ---- */

static const XvBlock shadowman_blocks[] = {
	{ 0x080B9F80, 0x080BA368, XC_CODE + 0xA200, 0x927DF3A0u },
	{ 0x080D15D8, 0x080D16E2, XC_CODE + 0xA5F0, 0xCC11F0DEu },
	{ 0x080D1794, 0x080D17C2, XC_CODE + 0xA700, 0xDE422133u },
};
static const XvData shadowman_data[] = {
	{ 0x080B9F9E, 0x080B9FA0, XV_RAW },
	{ 0x080B9FA0, 0x080B9FA4, XV_POOL },
	{ 0x080B9FA4, 0x080B9FB0, XV_TABLE },
	{ 0x080BA000, 0x080BA004, XV_POOL },
	{ 0x080BA004, 0x080BA014, XV_TABLE },
	{ 0x080BA07A, 0x080BA07C, XV_RAW },
	{ 0x080BA07C, 0x080BA080, XV_POOL },
	{ 0x080BA080, 0x080BA090, XV_TABLE },
	{ 0x080BA23A, 0x080BA23C, XV_RAW },
	{ 0x080BA23C, 0x080BA240, XV_POOL },
	{ 0x080BA240, 0x080BA250, XV_RAW },
	{ 0x080D15E6, 0x080D15E8, XV_RAW },
	{ 0x080D15E8, 0x080D15EC, XV_POOL },
	{ 0x080D15EC, 0x080D15F8, XV_TABLE },
	{ 0x080D16AE, 0x080D16B0, XV_RAW },
	{ 0x080D16B0, 0x080D16B4, XV_POOL },
	{ 0x080D16B4, 0x080D16C4, XV_TABLE },
};
static const XvPair shadowman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B6BE, 0x0800D0BC },   /* map:bytes, SAME */
	{ 0x0800C6CE, 0x0800E2CE },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x080EA08C, 0x08E00C00 },   /* a stub, STUB */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair shadowman_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x080D16E3, 0x080D182D },
	{ 0x080D174D, 0x080D1897 },
	{ 0x080D176B, 0x080D18B5 },
};
static const XvImm shadowman_imms[] = {
	{ 0x080B9FB4, THUMB_MOVS, 2, 0, 0x8, 0x21 },   /* BN5's Navi 8's battle sprite: list 2 0x8 in BN5, 0x21 in BN6 (the Navis') */
	{ 0x080BA0FA, THUMB_MOVS, 0, 0, 0xB7, 0x61 },   /* its sound 0xb7: BN5's copied to BN6's slot 0x61 */
	{ 0x080D167E, THUMB_LDR, 0, 1, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvType shadowman_types[] = { { 1, 0x07, XV_TYPE_MOVED }, { 3, 0x5C, XV_TYPE_MOVED } };
static const XcSong shadowman_songs[] = { { 0xB7, 0x61 } };

#define SHADOWMAN_CODE { .name = "ShadowMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = shadowman_blocks, .nblocks = (int)(sizeof shadowman_blocks / sizeof *shadowman_blocks), \
	.data = shadowman_data, .ndata = (int)(sizeof shadowman_data / sizeof *shadowman_data), \
	.calls = shadowman_calls, .ncalls = (int)(sizeof shadowman_calls / sizeof *shadowman_calls), \
	.words = shadowman_words, .nwords = (int)(sizeof shadowman_words / sizeof *shadowman_words), \
	.imms = shadowman_imms, .nimms = (int)(sizeof shadowman_imms / sizeof *shadowman_imms), \
	.types = shadowman_types, .ntypes = (int)(sizeof shadowman_types / sizeof *shadowman_types) }
/* ---- TomahawkMan: BN5's navi 0xc (080BC199) as BN6's 0x29 ---- */

static const XvBlock tomahawkman_blocks[] = {
	{ 0x080BBFB8, 0x080BC1C2, XC_CODE + 0xA730, 0x08BBE9BCu },
};
static const XvData tomahawkman_data[] = {
	{ 0x080BBFCA, 0x080BBFCC, XV_RAW },
	{ 0x080BBFCC, 0x080BBFD0, XV_POOL },
	{ 0x080BBFD0, 0x080BBFDC, XV_TABLE },
	{ 0x080BC030, 0x080BC034, XV_POOL },
	{ 0x080BC034, 0x080BC048, XV_TABLE },
	{ 0x080BC164, 0x080BC168, XV_POOL },
};
static const XvPair tomahawkman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
};
static const XvPair tomahawkman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm tomahawkman_imms[] = {
	{ 0x080BBFE8, THUMB_MOVS, 2, 0, 0xA, 0x23 },   /* BN5's Navi 10's battle sprite: list 2 0xa in BN5, 0x23 in BN6 (the Navis') */
	{ 0x080BC144, THUMB_MOVS, 0, 0, 0x45, 0xA6 },   /* its effects 0x45-0x45 in BN5, 0xa6-0xa6 in BN6: TomahawkMan's swing's: 0x45 (0x080BC144-0x080BC146, added to the side's high bytes) */
};
static const XvNumber tomahawkman_numbers[] = {
	{ 0x080BC164, 0x0700FF11, 0x0700FF11 },
};
static const XvType tomahawkman_types[] = { { 1, 0x13, XV_TYPE_MOVED } };

#define TOMAHAWKMAN_CODE { .name = "TomahawkMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = tomahawkman_blocks, .nblocks = (int)(sizeof tomahawkman_blocks / sizeof *tomahawkman_blocks), \
	.data = tomahawkman_data, .ndata = (int)(sizeof tomahawkman_data / sizeof *tomahawkman_data), \
	.calls = tomahawkman_calls, .ncalls = (int)(sizeof tomahawkman_calls / sizeof *tomahawkman_calls), \
	.words = tomahawkman_words, .nwords = (int)(sizeof tomahawkman_words / sizeof *tomahawkman_words), \
	.imms = tomahawkman_imms, .nimms = (int)(sizeof tomahawkman_imms / sizeof *tomahawkman_imms), \
	.numbers = tomahawkman_numbers, .nnumbers = (int)(sizeof tomahawkman_numbers / sizeof *tomahawkman_numbers), \
	.types = tomahawkman_types, .ntypes = (int)(sizeof tomahawkman_types / sizeof *tomahawkman_types) }
/* ---- ToadMan: BN5's navi 0xd (080BC9EF) as BN6's 0x2a ---- */

static const XvBlock toadman_blocks[] = {
	{ 0x080BC830, 0x080BCAC4, XC_CODE + 0xA940, 0x24D516FEu },
};
static const XvData toadman_data[] = {
	{ 0x080BC842, 0x080BC844, XV_RAW },
	{ 0x080BC844, 0x080BC848, XV_POOL },
	{ 0x080BC848, 0x080BC854, XV_TABLE },
	{ 0x080BC8A8, 0x080BC8AC, XV_POOL },
	{ 0x080BC8AC, 0x080BC8BC, XV_TABLE },
	{ 0x080BC92A, 0x080BC92C, XV_RAW },
	{ 0x080BC92C, 0x080BC930, XV_POOL },
	{ 0x080BC930, 0x080BC93C, XV_TABLE },
	{ 0x080BCABE, 0x080BCAC0, XV_RAW },
	{ 0x080BCAC0, 0x080BCAC4, XV_POOL },
};
static const XvPair toadman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080D688E, XN_CODE + 0x14206 },   /* the Navis' copy, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
};
static const XvPair toadman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm toadman_imms[] = {
	{ 0x080BC858, THUMB_MOVS, 2, 0, 0xC, 0x25 },   /* BN5's Navi 12's battle sprite: list 2 0xc in BN5, 0x25 in BN6 (the Navis') */
	{ 0x080BC986, THUMB_MOVS, 0, 0, 0x18, 0x5E },   /* its sound 0x117: BN5's copied to BN6's slot 0x5e */
	{ 0x080BC988, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x117: BN5's copied to BN6's slot 0x5e (its high part) */
};
static const XvType toadman_types[] = { { 1, 0x17, XV_TYPE_MOVED } };
static const XcSong toadman_songs[] = { { 0x117, 0x5E } };

#define TOADMAN_CODE { .name = "ToadMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = toadman_blocks, .nblocks = (int)(sizeof toadman_blocks / sizeof *toadman_blocks), \
	.data = toadman_data, .ndata = (int)(sizeof toadman_data / sizeof *toadman_data), \
	.calls = toadman_calls, .ncalls = (int)(sizeof toadman_calls / sizeof *toadman_calls), \
	.words = toadman_words, .nwords = (int)(sizeof toadman_words / sizeof *toadman_words), \
	.imms = toadman_imms, .nimms = (int)(sizeof toadman_imms / sizeof *toadman_imms), \
	.types = toadman_types, .ntypes = (int)(sizeof toadman_types / sizeof *toadman_types) }
/* ---- BlakWing: BN5's support 0x20 (080E6AB5) as BN6's 0x4a ---- */

static const XvBlock blakwing_blocks[] = {
	{ 0x080D6318, 0x080D6420, XC_CODE + 0xABE0, 0xAB852129u },
	{ 0x080D6426, 0x080D661C, XC_CODE + 0xACF2, 0x3C8438DEu },
	{ 0x080E6A08, 0x080E6A92, XC_CODE + 0xAEF0, 0xA383C7EDu },
	{ 0x080E6AB4, 0x080E6BB0, XC_CODE + 0xAF80, 0x275F2251u },
};
static const XvData blakwing_data[] = {
	{ 0x080D6326, 0x080D6328, XV_RAW },
	{ 0x080D6328, 0x080D632C, XV_POOL },
	{ 0x080D632C, 0x080D6338, XV_TABLE },
	{ 0x080D648A, 0x080D648C, XV_RAW },
	{ 0x080D648C, 0x080D6494, XV_POOL },
	{ 0x080D6494, 0x080D64A4, XV_RAW },
	{ 0x080D64A4, 0x080D64A6, XV_RAW },
	{ 0x080D64D2, 0x080D64D4, XV_RAW },
	{ 0x080D64E2, 0x080D64E4, XV_RAW },
	{ 0x080D64E4, 0x080D64E8, XV_POOL },
	{ 0x080D64E8, 0x080D64F4, XV_TABLE },
	{ 0x080D6562, 0x080D6564, XV_RAW },
	{ 0x080D6564, 0x080D6568, XV_POOL },
	{ 0x080D65A4, 0x080D65A8, XV_POOL },
	{ 0x080D65A8, 0x080D65AC, XV_TABLE },
	{ 0x080E6A16, 0x080E6A18, XV_RAW },
	{ 0x080E6A18, 0x080E6A1C, XV_POOL },
	{ 0x080E6A1C, 0x080E6A28, XV_TABLE },
	{ 0x080E6A36, 0x080E6A38, XV_RAW },
	{ 0x080E6A38, 0x080E6A3C, XV_POOL },
	{ 0x080E6A3C, 0x080E6A4C, XV_TABLE },
	{ 0x080E6A5A, 0x080E6A5C, XV_RAW },
	{ 0x080E6A5C, 0x080E6A60, XV_POOL },
	{ 0x080E6A60, 0x080E6A68, XV_TABLE },
	{ 0x080E6AD6, 0x080E6AD8, XV_RAW },
	{ 0x080E6AE6, 0x080E6AE8, XV_RAW },
	{ 0x080E6AE8, 0x080E6AEC, XV_POOL },
	{ 0x080E6AEC, 0x080E6AF8, XV_TABLE },
	{ 0x080E6B42, 0x080E6B44, XV_RAW },
	{ 0x080E6B44, 0x080E6B48, XV_POOL },
	{ 0x080E6B48, 0x080E6B54, XV_TABLE },
};
static const XvPair blakwing_calls[] = {
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x080138EA, 0x08016C8A },   /* project:cangard, DIFF (audited) */
	{ 0x0800B5DE, 0x0800CFDC },   /* map:bytes, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08002C44, 0x08002DD8 },   /* map:bytes, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x08002C56, 0x08002DEA },   /* project:cangard, SAME */
};
static const XvPair blakwing_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x080E6A93, 0x080E4095 },
};
static const XvImm blakwing_imms[] = {
	{ 0x080D6506, THUMB_MOVS, 2, 0, 0x42, 0xF1 },   /* its sprite: list 3 0x42 in BN5, 0xf1 in BN6 (BN5's copied there) */
	{ 0x080D6578, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080E6B06, THUMB_MOVS, 2, 0, 0x42, 0xF1 },   /* its sprite: list 3 0x42 in BN5, 0xf1 in BN6 (BN5's copied there) */
};
static const XvSprite blakwing_sprites[] = {
	{ 3, 0x42, 3, 0xF1, XC_ART + 0x37800, 0x1000 },
};
static const XvType blakwing_types[] = { { 3, 0x7E, XV_TYPE_MOVED }, { 3, 0x7F, XV_TYPE_MOVED }, { 4, 0x54, XV_TYPE_MOVED }, { 4, 0x55, XV_TYPE_MOVED } };

#define BLAKWING_CODE { .name = "BlakWing (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = blakwing_blocks, .nblocks = (int)(sizeof blakwing_blocks / sizeof *blakwing_blocks), \
	.data = blakwing_data, .ndata = (int)(sizeof blakwing_data / sizeof *blakwing_data), \
	.calls = blakwing_calls, .ncalls = (int)(sizeof blakwing_calls / sizeof *blakwing_calls), \
	.words = blakwing_words, .nwords = (int)(sizeof blakwing_words / sizeof *blakwing_words), \
	.imms = blakwing_imms, .nimms = (int)(sizeof blakwing_imms / sizeof *blakwing_imms), \
	.sprites = blakwing_sprites, .nsprites = (int)(sizeof blakwing_sprites / sizeof *blakwing_sprites), \
	.types = blakwing_types, .ntypes = (int)(sizeof blakwing_types / sizeof *blakwing_types) }
/* ---- Tornado: BN5's attack 0x22 (080ECE2F) as BN6's 0x72 ---- */

static const XvBlock tornado_blocks[] = {
	{ 0x080CAD48, 0x080CAE78, XC_CODE + 0xB080, 0x42510F87u },
	{ 0x080CAEAA, 0x080CAFFC, XC_CODE + 0xB1B2, 0x7D9A5615u },
	{ 0x080ECE2E, 0x080ECF34, XC_CODE + 0xB312, 0x0492D9DBu },
};
static const XvData tornado_data[] = {
	{ 0x080CAD56, 0x080CAD58, XV_RAW },
	{ 0x080CAD58, 0x080CAD64, XV_TABLE },
	{ 0x080CAD64, 0x080CAD68, XV_POOL },
	{ 0x080CAE28, 0x080CAE2C, XV_POOL },
	{ 0x080CAE2C, 0x080CAE3C, XV_RAW },
	{ 0x080CAF1E, 0x080CAF20, XV_RAW },
	{ 0x080CAF20, 0x080CAF28, XV_POOL },
	{ 0x080CAF28, 0x080CAF38, XV_POOL },
	{ 0x080CAF38, 0x080CAF48, XV_RAW },
	{ 0x080CAF48, 0x080CAF50, XV_RAW },
	{ 0x080CAF50, 0x080CAF66, XV_RAW },
	{ 0x080CAFB8, 0x080CAFC0, XV_POOL },
	{ 0x080CAFC0, 0x080CAFD0, XV_POOL },
	{ 0x080CAFD0, 0x080CAFE0, XV_RAW },
	{ 0x080CAFE0, 0x080CAFE8, XV_RAW },
	{ 0x080CAFE8, 0x080CAFFC, XV_RAW },
	{ 0x080ECE3C, 0x080ECE40, XV_POOL },
	{ 0x080ECE40, 0x080ECE48, XV_TABLE },
};
static const XvPair tornado_calls[] = {
	{ 0x080CAFFC, 0x080CBAA4 },   /* search, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C3A, 0x0801A146 },   /* project:families, DIFF (audited) */
	{ 0x08017054, 0x0801A258 },   /* map:bytes, SAME */
	{ 0x080172CE, 0x0801A4D0 },   /* map:bytes, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x080CAE78, 0x080CB920 },   /* map:bytes, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800DC0C, 0x0800FE52 },   /* project:chips, DIFF (audited) */
	{ 0x0800931C, 0x0800AB3A },   /* map:calls, DIFF (audited) */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
};
static const XvPair tornado_words[] = {
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm tornado_imms[] = {
	{ 0x080CAE4E, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvType tornado_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 3, 0x31, XV_TYPE_MOVED } };

#define TORNADO_CODE { .name = "Tornado (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = tornado_blocks, .nblocks = (int)(sizeof tornado_blocks / sizeof *tornado_blocks), \
	.data = tornado_data, .ndata = (int)(sizeof tornado_data / sizeof *tornado_data), \
	.calls = tornado_calls, .ncalls = (int)(sizeof tornado_calls / sizeof *tornado_calls), \
	.words = tornado_words, .nwords = (int)(sizeof tornado_words / sizeof *tornado_words), \
	.imms = tornado_imms, .nimms = (int)(sizeof tornado_imms / sizeof *tornado_imms), \
	.types = tornado_types, .ntypes = (int)(sizeof tornado_types / sizeof *tornado_types) }
/* ---- HolyDrem: BN5's support 0x23 (080E6F61) as BN6's 0x4d ---- */

static const XvBlock holydrem_blocks[] = {
	{ 0x080BD810, 0x080BD902, XC_CODE + 0xB420, 0xA86C18D4u },
	{ 0x080BD90E, 0x080BDA92, XC_CODE + 0xB522, 0xF946811Eu },
	{ 0x080D6B48, 0x080D6C90, XC_CODE + 0xB6B0, 0x15B603D3u },
	{ 0x080E1534, 0x080E1678, XC_CODE + 0xB800, 0x94DC8D54u },
	{ 0x080E6EE4, 0x080E6F82, XC_CODE + 0xB950, 0xE24A1962u },
};
static const XvData holydrem_data[] = {
	{ 0x080BD822, 0x080BD824, XV_RAW },
	{ 0x080BD824, 0x080BD828, XV_POOL },
	{ 0x080BD828, 0x080BD834, XV_TABLE },
	{ 0x080BD91C, 0x080BD920, XV_POOL },
	{ 0x080BD920, 0x080BD924, XV_TABLE },
	{ 0x080BD932, 0x080BD934, XV_RAW },
	{ 0x080BD934, 0x080BD938, XV_POOL },
	{ 0x080BD938, 0x080BD944, XV_TABLE },
	{ 0x080D6B5A, 0x080D6B5C, XV_RAW },
	{ 0x080D6B5C, 0x080D6B60, XV_POOL },
	{ 0x080D6B60, 0x080D6B6C, XV_TABLE },
	{ 0x080D6C10, 0x080D6C14, XV_POOL },
	{ 0x080D6C14, 0x080D6C1C, XV_TABLE },
	{ 0x080D6C8A, 0x080D6C8C, XV_RAW },
	{ 0x080D6C8C, 0x080D6C90, XV_POOL },
	{ 0x080E1670, 0x080E1678, XV_POOL },
	{ 0x080E6EF2, 0x080E6EF4, XV_RAW },
	{ 0x080E6EF4, 0x080E6EF8, XV_POOL },
	{ 0x080E6EF8, 0x080E6F04, XV_TABLE },
	{ 0x080E6F12, 0x080E6F14, XV_RAW },
	{ 0x080E6F14, 0x080E6F18, XV_POOL },
	{ 0x080E6F18, 0x080E6F28, XV_TABLE },
};
static const XvPair holydrem_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800D1B8, 0x0800F29C },   /* map:bytes, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800DA32, 0x0800FC9E },   /* map:calls, SAME */
	{ 0x0800D188, 0x0800F26C },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800DD8C, 0x0801002C },   /* map:calls, DIFF (audited) */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800F0E4, 0x08011420 },   /* map:calls+bytes, SAME */
	{ 0x080E14AA, 0x080E268E },   /* map:bytes, SAME */
	{ 0x080EBBA6, 0x08E00CA2 },   /* a helper, HELPER */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x0800B2A6, 0x0800CC0A },   /* map:calls, DIFF (audited) */
	{ 0x08015140, 0x08E00C18 },   /* a stub, STUB */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08016C56, 0x0801A166 },   /* project:cangard, SAME */
	{ 0x0800CDEC, 0x0800EB6C },   /* map:bytes, SAME */
	{ 0x0800E0A0, 0x0801031C },   /* map:bytes, SAME */
	{ 0x080E0E02, 0x080E210C },   /* map:calls, SAME */
	{ 0x080091EA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x0801A390, 0x0801DA48 },   /* map:bytes, SAME */
	{ 0x080E0F86, 0x080E2264 },   /* search, SAME */
	{ 0x080C47F6, 0x080C64BC },   /* search, by place, SAME */
	{ 0x080E0DFC, 0x080E2106 },   /* map:calls+bytes, SAME */
	{ 0x0801A410, 0x0801DACC },   /* project:chips, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair holydrem_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm holydrem_imms[] = {
	{ 0x080BD994, THUMB_MOVS, 4, 0, 0x29, 0x3B },   /* its effect: 0x29 in BN5, 0x3b in BN6 */
	{ 0x080BDA6C, THUMB_CMP, 0, 0, 0x9, 0x5 },   /* a panel's type compared with BN5's 0x9: BN6's 0x5 */
	{ 0x080D6B70, THUMB_MOVS, 2, 0, 0x3E, 0xF0 },   /* its sprite: list 3 0x3e in BN5, 0xf0 in BN6 (BN5's copied there) */
	{ 0x080D6BE8, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvSprite holydrem_sprites[] = {
	{ 3, 0x3E, 3, 0xF0, XC_ART + 0x38800, 0x800 },
};
static const XvType holydrem_types[] = { { 1, 0x1C, XV_TYPE_MOVED }, { 3, 0x83, XV_TYPE_MOVED }, { 4, 0x59, XV_TYPE_MOVED } };

#define HOLYDREM_CODE { .name = "HolyDrem (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = holydrem_blocks, .nblocks = (int)(sizeof holydrem_blocks / sizeof *holydrem_blocks), \
	.data = holydrem_data, .ndata = (int)(sizeof holydrem_data / sizeof *holydrem_data), \
	.calls = holydrem_calls, .ncalls = (int)(sizeof holydrem_calls / sizeof *holydrem_calls), \
	.words = holydrem_words, .nwords = (int)(sizeof holydrem_words / sizeof *holydrem_words), \
	.imms = holydrem_imms, .nimms = (int)(sizeof holydrem_imms / sizeof *holydrem_imms), \
	.sprites = holydrem_sprites, .nsprites = (int)(sizeof holydrem_sprites / sizeof *holydrem_sprites), \
	.types = holydrem_types, .ntypes = (int)(sizeof holydrem_types / sizeof *holydrem_types) }
/* ---- Poltrgst: BN5's support 0x31 (080E8DC3) as BN6's 0x5b ---- */

static const XvBlock poltrgst_blocks[] = {
	{ 0x080C39D0, 0x080C3AA6, XC_CODE + 0xB9F0, 0xA176B248u },
	{ 0x080C3AB2, 0x080C3B26, XC_CODE + 0xBAD2, 0x3F070B5Au },
	{ 0x080E1534, 0x080E1678, XC_CODE + 0xBB50, 0x94DC8D54u },
	{ 0x080E8D04, 0x080E9038, XC_CODE + 0xBCA0, 0x45C6DE3Cu },
};
static const XvData poltrgst_data[] = {
	{ 0x080C39E2, 0x080C39E4, XV_RAW },
	{ 0x080C39E4, 0x080C39E8, XV_POOL },
	{ 0x080C39E8, 0x080C39F4, XV_TABLE },
	{ 0x080E1670, 0x080E1678, XV_POOL },
	{ 0x080E8D12, 0x080E8D14, XV_RAW },
	{ 0x080E8D14, 0x080E8D18, XV_POOL },
	{ 0x080E8D18, 0x080E8D24, XV_TABLE },
	{ 0x080E8D32, 0x080E8D34, XV_RAW },
	{ 0x080E8D34, 0x080E8D38, XV_POOL },
	{ 0x080E8D38, 0x080E8D48, XV_TABLE },
	{ 0x080E8DF2, 0x080E8DF4, XV_RAW },
	{ 0x080E8DF4, 0x080E8DF8, XV_POOL },
	{ 0x080E8DF8, 0x080E8E04, XV_TABLE },
	{ 0x080E8EB2, 0x080E8EB4, XV_RAW },
	{ 0x080E8EB4, 0x080E8EB8, XV_POOL },
	{ 0x080E8EB8, 0x080E8EC0, XV_TABLE },
	{ 0x080E8F62, 0x080E8F64, XV_RAW },
	{ 0x080E902A, 0x080E902C, XV_RAW },
	{ 0x080E902C, 0x080E9030, XV_POOL },
	{ 0x080E9030, 0x080E9038, XV_RAW },
};
static const XvPair poltrgst_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800D1B8, 0x0800F29C },   /* map:bytes, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800DA32, 0x0800FC9E },   /* map:calls, SAME */
	{ 0x0800D188, 0x0800F26C },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800DD8C, 0x0801002C },   /* map:calls, DIFF (audited) */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800F0E4, 0x08011420 },   /* map:calls+bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x080E14AA, 0x080E268E },   /* map:bytes, SAME */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08016C56, 0x0801A166 },   /* project:cangard, SAME */
	{ 0x0800CDEC, 0x0800EB6C },   /* map:bytes, SAME */
	{ 0x0800E0A0, 0x0801031C },   /* map:bytes, SAME */
	{ 0x080E0E02, 0x080E210C },   /* map:calls, SAME */
	{ 0x080091EA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x0801A390, 0x0801DA48 },   /* map:bytes, SAME */
	{ 0x080E0F86, 0x080E2264 },   /* search, SAME */
	{ 0x080C47F6, 0x080C64BC },   /* search, by place, SAME */
	{ 0x080E0DFC, 0x080E2106 },   /* map:calls+bytes, SAME */
	{ 0x0801A410, 0x0801DACC },   /* project:chips, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800D5F6, 0x0800F6C6 },   /* map:bytes, SAME */
	{ 0x0800D5DC, 0x0800F6AC },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x0800B494, 0x0800CE64 },   /* map:bytes, SAME */
};
static const XvPair poltrgst_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
};
static const XvType poltrgst_types[] = { { 1, 0x58, XV_TYPE_MOVED }, { 4, 0x72, XV_TYPE_MOVED }, { 4, 0x73, XV_TYPE_MOVED } };

#define POLTRGST_CODE { .name = "Poltrgst (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = poltrgst_blocks, .nblocks = (int)(sizeof poltrgst_blocks / sizeof *poltrgst_blocks), \
	.data = poltrgst_data, .ndata = (int)(sizeof poltrgst_data / sizeof *poltrgst_data), \
	.calls = poltrgst_calls, .ncalls = (int)(sizeof poltrgst_calls / sizeof *poltrgst_calls), \
	.words = poltrgst_words, .nwords = (int)(sizeof poltrgst_words / sizeof *poltrgst_words), \
	.types = poltrgst_types, .ntypes = (int)(sizeof poltrgst_types / sizeof *poltrgst_types) }
/* ---- DarkInvs: BN5's support 0x3b (080E2421) as BN6's 0x65 ---- */

static const XvBlock darkinvs_blocks[] = {
	{ 0x080BA6A8, 0x080BA804, XC_CODE + 0xBFE0, 0x1889BD41u },
	{ 0x080E1534, 0x080E1678, XC_CODE + 0xC140, 0x94DC8D54u },
	{ 0x080E2390, 0x080E244C, XC_CODE + 0xC290, 0xB49D749Du },
};
static const XvData darkinvs_data[] = {
	{ 0x080BA6BA, 0x080BA6BC, XV_RAW },
	{ 0x080BA6BC, 0x080BA6C0, XV_POOL },
	{ 0x080BA6C0, 0x080BA6CC, XV_TABLE },
	{ 0x080E1670, 0x080E1678, XV_POOL },
	{ 0x080E239E, 0x080E23A0, XV_RAW },
	{ 0x080E23A0, 0x080E23A4, XV_POOL },
	{ 0x080E23A4, 0x080E23B0, XV_TABLE },
	{ 0x080E23BE, 0x080E23C0, XV_RAW },
	{ 0x080E23C0, 0x080E23C4, XV_POOL },
	{ 0x080E23C4, 0x080E23D4, XV_TABLE },
	{ 0x080E2442, 0x080E2444, XV_RAW },
	{ 0x080E2444, 0x080E244C, XV_POOL },
};
static const XvPair darkinvs_calls[] = {
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800D1B8, 0x0800F29C },   /* map:bytes, SAME */
	{ 0x08010D64, 0x080136CC },   /* map:calls+bytes, SAME */
	{ 0x0800DA32, 0x0800FC9E },   /* map:calls, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800DD8C, 0x0801002C },   /* map:calls, DIFF (audited) */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800F0E4, 0x08011420 },   /* map:calls+bytes, SAME */
	{ 0x080E14AA, 0x080E268E },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x0800DE7A, 0x080100D6 },   /* near, SAME */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08016C56, 0x0801A166 },   /* project:cangard, SAME */
	{ 0x0800CDEC, 0x0800EB6C },   /* map:bytes, SAME */
	{ 0x0800E0A0, 0x0801031C },   /* map:bytes, SAME */
	{ 0x080E0E02, 0x080E210C },   /* map:calls, SAME */
	{ 0x080091EA, 0x0800A9EC },   /* map:bytes, SAME */
	{ 0x0801A390, 0x0801DA48 },   /* map:bytes, SAME */
	{ 0x080E0F86, 0x080E2264 },   /* search, SAME */
	{ 0x080C47F6, 0x080C64BC },   /* search, by place, SAME */
	{ 0x080E0DFC, 0x080E2106 },   /* map:calls+bytes, SAME */
	{ 0x0801A410, 0x0801DACC },   /* project:chips, SAME */
	{ 0x0802C03E, 0x08E00C24 },   /* a stub, STUB */
	{ 0x0802C114, 0x08E00C28 },   /* a stub, STUB */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08017060, 0x08E00C2C },   /* a stub, STUB */
	{ 0x08011A8C, 0x080143A6 },   /* forced, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair darkinvs_words[] = {
	{ 0x08000000, 0x08000000 },
	{ 0x0800325D, 0x08003459 },
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
};
static const XvType darkinvs_types[] = { { 1, 0x09, XV_TYPE_MOVED }, { 4, 0x18, XV_TYPE_MOVED } };

#define DARKINVS_CODE { .name = "DarkInvs (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = darkinvs_blocks, .nblocks = (int)(sizeof darkinvs_blocks / sizeof *darkinvs_blocks), \
	.data = darkinvs_data, .ndata = (int)(sizeof darkinvs_data / sizeof *darkinvs_data), \
	.calls = darkinvs_calls, .ncalls = (int)(sizeof darkinvs_calls / sizeof *darkinvs_calls), \
	.words = darkinvs_words, .nwords = (int)(sizeof darkinvs_words / sizeof *darkinvs_words), \
	.types = darkinvs_types, .ntypes = (int)(sizeof darkinvs_types / sizeof *darkinvs_types) }
/* ---- ShadeMan: BN5's navi 0x1 (080BD371) as BN6's 0x1e ---- */

static const XvBlock shademan_blocks[] = {
	{ 0x080BD1D0, 0x080BD3E8, XC_CODE + 0xC350, 0xE4729992u },
	{ 0x080CB594, 0x080CB6B0, XC_CODE + 0xC570, 0xFF4AD7D5u },
};
static const XvData shademan_data[] = {
	{ 0x080BD1E2, 0x080BD1E4, XV_RAW },
	{ 0x080BD1E4, 0x080BD1E8, XV_POOL },
	{ 0x080BD1E8, 0x080BD1F4, XV_TABLE },
	{ 0x080BD276, 0x080BD278, XV_RAW },
	{ 0x080BD278, 0x080BD27C, XV_POOL },
	{ 0x080BD27C, 0x080BD284, XV_RAW },
	{ 0x080BD284, 0x080BD288, XV_POOL },
	{ 0x080BD288, 0x080BD290, XV_RAW },
	{ 0x080BD290, 0x080BD294, XV_POOL },
	{ 0x080BD294, 0x080BD298, XV_RAW },
	{ 0x080BD2A6, 0x080BD2A8, XV_RAW },
	{ 0x080BD2A8, 0x080BD2AC, XV_POOL },
	{ 0x080BD2AC, 0x080BD2BC, XV_TABLE },
	{ 0x080BD3E0, 0x080BD3E8, XV_POOL },
	{ 0x080CB5A6, 0x080CB5A8, XV_RAW },
	{ 0x080CB5A8, 0x080CB5AC, XV_POOL },
	{ 0x080CB5AC, 0x080CB5B8, XV_TABLE },
	{ 0x080CB6AA, 0x080CB6AC, XV_RAW },
	{ 0x080CB6AC, 0x080CB6B0, XV_POOL },
};
static const XvPair shademan_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x0800B392, 0x0800CCD4 },   /* map:bytes, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
};
static const XvPair shademan_words[] = {
	{ 0x080138EB, 0x08016C8B },
	{ 0x0B05FF00, 0x0B05FF00 },
};
static const XvImm shademan_imms[] = {
	{ 0x080BD210, THUMB_MOVS, 2, 0, 0xD, 0x27 },   /* BN5's Navi 13's battle sprite: list 2 0xd in BN5, 0x27 in BN6 (the Navis') */
	{ 0x080CB5BC, THUMB_MOVS, 2, 0, 0xD, 0x27 },   /* BN5's Navi 13's battle sprite: list 2 0xd in BN5, 0x27 in BN6 (the Navis') */
};
static const XvType shademan_types[] = { { 1, 0x19, XV_TYPE_MOVED }, { 3, 0x34, XV_TYPE_MOVED } };

#define SHADEMAN_CODE { .name = "ShadeMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = shademan_blocks, .nblocks = (int)(sizeof shademan_blocks / sizeof *shademan_blocks), \
	.data = shademan_data, .ndata = (int)(sizeof shademan_data / sizeof *shademan_data), \
	.calls = shademan_calls, .ncalls = (int)(sizeof shademan_calls / sizeof *shademan_calls), \
	.words = shademan_words, .nwords = (int)(sizeof shademan_words / sizeof *shademan_words), \
	.imms = shademan_imms, .nimms = (int)(sizeof shademan_imms / sizeof *shademan_imms), \
	.types = shademan_types, .ntypes = (int)(sizeof shademan_types / sizeof *shademan_types) }
/* ---- BlizzardMan: BN5's navi 0xe (080BC39F) as BN6's 0x2b ---- */

static const XvBlock blizzardman_blocks[] = {
	{ 0x0800D7B8, 0x0800D7E0, XC_CODE + 0xC690, 0x94ABB890u },
	{ 0x080BC1E8, 0x080BC2DE, XC_CODE + 0xC6C0, 0x2DFB13ABu },
	{ 0x080BC2EC, 0x080BC3C8, XC_CODE + 0xC7C0, 0xE653662Du },
	{ 0x080DC968, 0x080DCAF8, XC_CODE + 0xC8A0, 0x8E374B23u },
	{ 0x080DD31C, 0x080DD472, XC_CODE + 0xCA30, 0x919B41DEu },
};
static const XvData blizzardman_data[] = {
	{ 0x0800D7CC, 0x0800D7DC, XV_RAW },
	{ 0x0800D7DC, 0x0800D7E0, XV_POOL },
	{ 0x080BC1FA, 0x080BC1FC, XV_RAW },
	{ 0x080BC1FC, 0x080BC200, XV_POOL },
	{ 0x080BC200, 0x080BC20C, XV_TABLE },
	{ 0x080BC25A, 0x080BC25C, XV_RAW },
	{ 0x080BC25C, 0x080BC260, XV_POOL },
	{ 0x080BC260, 0x080BC268, XV_RAW },
	{ 0x080BC276, 0x080BC278, XV_RAW },
	{ 0x080BC278, 0x080BC27C, XV_POOL },
	{ 0x080BC27C, 0x080BC28C, XV_TABLE },
	{ 0x080DC97A, 0x080DC97C, XV_RAW },
	{ 0x080DC97C, 0x080DC980, XV_POOL },
	{ 0x080DC980, 0x080DC98C, XV_TABLE },
	{ 0x080DCA28, 0x080DCA34, XV_RAW },
	{ 0x080DCA34, 0x080DCA38, XV_POOL },
	{ 0x080DCA38, 0x080DCA3C, XV_TABLE },
	{ 0x080DCAB2, 0x080DCABC, XV_RAW },
	{ 0x080DCABC, 0x080DCAC0, XV_POOL },
	{ 0x080DCAC0, 0x080DCAC4, XV_RAW },
	{ 0x080DCAF2, 0x080DCAF4, XV_RAW },
	{ 0x080DCAF4, 0x080DCAF8, XV_POOL },
	{ 0x080DD32E, 0x080DD330, XV_RAW },
	{ 0x080DD330, 0x080DD334, XV_POOL },
	{ 0x080DD334, 0x080DD340, XV_TABLE },
	{ 0x080DD3C6, 0x080DD3C8, XV_RAW },
	{ 0x080DD3C8, 0x080DD3CC, XV_POOL },
	{ 0x080DD3CC, 0x080DD3D0, XV_TABLE },
};
static const XvPair blizzardman_calls[] = {
	{ 0x08016C5C, 0x0801A16C },   /* map:bytes, SAME */
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x080DD472, 0x080DDC22 },   /* map:bytes, SAME */
};
static const XvPair blizzardman_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm blizzardman_imms[] = {
	{ 0x080BC220, THUMB_MOVS, 2, 0, 0xE, 0x28 },   /* BN5's Navi 14's battle sprite: list 2 0xe in BN5, 0x28 in BN6 (the Navis') */
	{ 0x080DC994, THUMB_MOVS, 2, 0, 0xE, 0x28 },   /* BN5's Navi 14's battle sprite: list 2 0xe in BN5, 0x28 in BN6 (the Navis') */
	{ 0x080DCA42, THUMB_LDR, 0, 4, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080DD3DA, THUMB_LDR, 6, 4, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvType blizzardman_types[] = { { 1, 0x14, XV_TYPE_MOVED }, { 3, 0xB2, XV_TYPE_MOVED }, { 3, 0xB7, XV_TYPE_MOVED } };

#define BLIZZARDMAN_CODE { .name = "BlizzardMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = blizzardman_blocks, .nblocks = (int)(sizeof blizzardman_blocks / sizeof *blizzardman_blocks), \
	.data = blizzardman_data, .ndata = (int)(sizeof blizzardman_data / sizeof *blizzardman_data), \
	.calls = blizzardman_calls, .ncalls = (int)(sizeof blizzardman_calls / sizeof *blizzardman_calls), \
	.words = blizzardman_words, .nwords = (int)(sizeof blizzardman_words / sizeof *blizzardman_words), \
	.imms = blizzardman_imms, .nimms = (int)(sizeof blizzardman_imms / sizeof *blizzardman_imms), \
	.types = blizzardman_types, .ntypes = (int)(sizeof blizzardman_types / sizeof *blizzardman_types) }
/* ---- GridMan: BN5's navi 0x12 (080BE23D) as BN6's 0x2f ---- */

static const XvBlock gridman_blocks[] = {
	{ 0x080BDF44, 0x080BE2B0, XC_CODE + 0xCB90, 0xCDF91F18u },
	{ 0x080E6EB8, 0x080E6EE4, XC_CODE + 0xCF00, 0x27F9647Fu },
};
static const XvData gridman_data[] = {
	{ 0x080BDF56, 0x080BDF58, XV_RAW },
	{ 0x080BDF58, 0x080BDF5C, XV_POOL },
	{ 0x080BDF5C, 0x080BDF68, XV_TABLE },
	{ 0x080BDFF0, 0x080BDFF4, XV_POOL },
	{ 0x080BDFF4, 0x080BDFFC, XV_RAW },
	{ 0x080BE01E, 0x080BE020, XV_RAW },
	{ 0x080BE020, 0x080BE024, XV_POOL },
	{ 0x080BE024, 0x080BE038, XV_TABLE },
	{ 0x080BE1EC, 0x080BE1F0, XV_POOL },
	{ 0x080BE1F0, 0x080BE1F8, XV_RAW },
	{ 0x080BE1F8, 0x080BE1FC, XV_POOL },
	{ 0x080BE1FC, 0x080BE204, XV_RAW },
	{ 0x080BE204, 0x080BE208, XV_POOL },
	{ 0x080BE2A2, 0x080BE2A4, XV_RAW },
	{ 0x080BE2A4, 0x080BE2B0, XV_POOL },
};
static const XvPair gridman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x0800CB20, 0x0800E708 },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x08018838, 0x0801BD3C },   /* map:bytes, SAME */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair gridman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm gridman_imms[] = {
	{ 0x080BDF7C, THUMB_MOVS, 2, 0, 0x12, 0x32 },   /* BN5's Navi 18's battle sprite: list 2 0x12 in BN5, 0x32 in BN6 (the Navis') */
	{ 0x080BE0D8, THUMB_MOVS, 0, 0, 0xE4, 0x53 },   /* its sound 0xe4: BN5's copied to BN6's slot 0x53 */
	{ 0x080BE1B2, THUMB_MOVS, 0, 0, 0x70, 0x5F },   /* its sound 0x70: BN5's copied to BN6's slot 0x5f */
};
static const XvType gridman_types[] = { { 1, 0x1F, XV_TYPE_MOVED }, { 4, 0x58, XV_TYPE_SHARED } };
static const XcSong gridman_songs[] = { { 0x70, 0x5F }, { 0xE4, 0x53 } };

#define GRIDMAN_CODE { .name = "GridMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = gridman_blocks, .nblocks = (int)(sizeof gridman_blocks / sizeof *gridman_blocks), \
	.data = gridman_data, .ndata = (int)(sizeof gridman_data / sizeof *gridman_data), \
	.calls = gridman_calls, .ncalls = (int)(sizeof gridman_calls / sizeof *gridman_calls), \
	.words = gridman_words, .nwords = (int)(sizeof gridman_words / sizeof *gridman_words), \
	.imms = gridman_imms, .nimms = (int)(sizeof gridman_imms / sizeof *gridman_imms), \
	.types = gridman_types, .ntypes = (int)(sizeof gridman_types / sizeof *gridman_types) }
/* ---- CloudMan: BN5's navi 0xf (080BC58F) as BN6's 0x2c ---- */

static const XvBlock cloudman_blocks[] = {
	{ 0x080BC3EC, 0x080BC5B8, XC_CODE + 0xCF30, 0x61BC69F2u },
	{ 0x080BC65C, 0x080BC6EC, XC_CODE + 0xD100, 0x3BAB3C96u },
	{ 0x080DCAF8, 0x080DCC7E, XC_CODE + 0xD190, 0xE40701DBu },
};
static const XvData cloudman_data[] = {
	{ 0x080BC3FE, 0x080BC400, XV_RAW },
	{ 0x080BC400, 0x080BC404, XV_POOL },
	{ 0x080BC404, 0x080BC410, XV_TABLE },
	{ 0x080BC45E, 0x080BC460, XV_RAW },
	{ 0x080BC460, 0x080BC464, XV_POOL },
	{ 0x080BC464, 0x080BC46C, XV_RAW },
	{ 0x080BC47A, 0x080BC47C, XV_RAW },
	{ 0x080BC47C, 0x080BC480, XV_POOL },
	{ 0x080BC480, 0x080BC494, XV_TABLE },
	{ 0x080BC6DC, 0x080BC6E0, XV_POOL },
	{ 0x080BC6E0, 0x080BC6E4, XV_RAW },
	{ 0x080BC6E4, 0x080BC6EC, XV_POOL },
	{ 0x080DCB0A, 0x080DCB0C, XV_RAW },
	{ 0x080DCB0C, 0x080DCB10, XV_POOL },
	{ 0x080DCB10, 0x080DCB1C, XV_TABLE },
	{ 0x080DCB76, 0x080DCB78, XV_RAW },
	{ 0x080DCB78, 0x080DCB7C, XV_POOL },
	{ 0x080DCB7C, 0x080DCB8C, XV_TABLE },
};
static const XvPair cloudman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800CE54, 0x0800EBD4 },   /* map:bytes, SAME */
	{ 0x0800C6CE, 0x0800E2CE },   /* map:bytes, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080C5FE8, XN_MORE + 0x82F4 },   /* the Navis' copy, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair cloudman_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm cloudman_imms[] = {
	{ 0x080BC424, THUMB_MOVS, 2, 0, 0xF, 0xFE },   /* its sprite: list 2 0xf in BN5, 0xfe in BN6 (BN5's copied there) */
	{ 0x080DCB28, THUMB_MOVS, 2, 0, 0xF, 0xFE },   /* its sprite: list 2 0xf in BN5, 0xfe in BN6 (BN5's copied there) */
	{ 0x080DCBF2, THUMB_MOVS, 0, 0, 0xBA, 0x60 },   /* its sound 0xba: BN5's copied to BN6's slot 0x60 */
};
static const XvSprite cloudman_sprites[] = {
	{ 2, 0x0F, 2, 0xFE, XC_ART + 0x39000, 0xC800 },
};
static const XvType cloudman_types[] = { { 1, 0x15, XV_TYPE_MOVED }, { 3, 0xB3, XV_TYPE_MOVED } };
static const XcSong cloudman_songs[] = { { 0xBA, 0x60 } };

#define CLOUDMAN_CODE { .name = "CloudMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = cloudman_blocks, .nblocks = (int)(sizeof cloudman_blocks / sizeof *cloudman_blocks), \
	.data = cloudman_data, .ndata = (int)(sizeof cloudman_data / sizeof *cloudman_data), \
	.calls = cloudman_calls, .ncalls = (int)(sizeof cloudman_calls / sizeof *cloudman_calls), \
	.words = cloudman_words, .nwords = (int)(sizeof cloudman_words / sizeof *cloudman_words), \
	.imms = cloudman_imms, .nimms = (int)(sizeof cloudman_imms / sizeof *cloudman_imms), \
	.sprites = cloudman_sprites, .nsprites = (int)(sizeof cloudman_sprites / sizeof *cloudman_sprites), \
	.types = cloudman_types, .ntypes = (int)(sizeof cloudman_types / sizeof *cloudman_types) }
/* ---- LarkMan: BN5's navi 0x11 (080BDE89) as BN6's 0x2e ---- */

static const XvBlock larkman_blocks[] = {
	{ 0x080BDCE4, 0x080BDEB2, XC_CODE + 0xD320, 0x6C94B0D3u },
	{ 0x080BDEDC, 0x080BDF44, XC_CODE + 0xD4F0, 0x9610DD7Au },
	{ 0x080DDB48, 0x080DDB7C, XC_CODE + 0xD560, 0x34844F72u },
};
static const XvData larkman_data[] = {
	{ 0x080BDCF6, 0x080BDCF8, XV_RAW },
	{ 0x080BDCF8, 0x080BDCFC, XV_POOL },
	{ 0x080BDCFC, 0x080BDD08, XV_TABLE },
	{ 0x080BDD5E, 0x080BDD60, XV_RAW },
	{ 0x080BDD60, 0x080BDD64, XV_POOL },
	{ 0x080BDD64, 0x080BDD6C, XV_RAW },
	{ 0x080BDD7A, 0x080BDD7C, XV_RAW },
	{ 0x080BDD7C, 0x080BDD80, XV_POOL },
	{ 0x080BDD80, 0x080BDD90, XV_TABLE },
	{ 0x080BDF38, 0x080BDF3C, XV_POOL },
	{ 0x080BDF3C, 0x080BDF44, XV_RAW },
};
static const XvPair larkman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair larkman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm larkman_imms[] = {
	{ 0x080BDD1C, THUMB_MOVS, 2, 0, 0x11, 0x31 },   /* BN5's Navi 17's battle sprite: list 2 0x11 in BN5, 0x31 in BN6 (the Navis') */
};
static const XvType larkman_types[] = { { 1, 0x1E, XV_TYPE_MOVED }, { 3, 0xBA, XV_TYPE_SHARED } };

#define LARKMAN_CODE { .name = "LarkMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = larkman_blocks, .nblocks = (int)(sizeof larkman_blocks / sizeof *larkman_blocks), \
	.data = larkman_data, .ndata = (int)(sizeof larkman_data / sizeof *larkman_data), \
	.calls = larkman_calls, .ncalls = (int)(sizeof larkman_calls / sizeof *larkman_calls), \
	.words = larkman_words, .nwords = (int)(sizeof larkman_words / sizeof *larkman_words), \
	.imms = larkman_imms, .nimms = (int)(sizeof larkman_imms / sizeof *larkman_imms), \
	.types = larkman_types, .ntypes = (int)(sizeof larkman_types / sizeof *larkman_types) }
/* ---- Django: BN5's navi 0x13 (080BF605) as BN6's 0x30 ---- */

static const XvBlock django_blocks[] = {
	{ 0x080BF2FC, 0x080BF710, XC_CODE + 0xD5A0, 0xD6BBF5F2u },
	{ 0x080DE138, 0x080DE1C8, XC_CODE + 0xD9C0, 0xCFE65763u },
	{ 0x080E98E0, 0x080E99B0, XC_CODE + 0xDA50, 0x221714D2u },
	{ 0x080E9A50, 0x080E9BB4, XC_CODE + 0xDB20, 0x10032921u },
	{ 0x080EA0E8, 0x080EA1D4, XC_CODE + 0xDC90, 0x6E688781u },
};
static const XvData django_data[] = {
	{ 0x080BF30E, 0x080BF310, XV_RAW },
	{ 0x080BF310, 0x080BF314, XV_POOL },
	{ 0x080BF314, 0x080BF320, XV_TABLE },
	{ 0x080BF372, 0x080BF374, XV_RAW },
	{ 0x080BF374, 0x080BF378, XV_POOL },
	{ 0x080BF378, 0x080BF380, XV_RAW },
	{ 0x080BF38E, 0x080BF390, XV_RAW },
	{ 0x080BF390, 0x080BF394, XV_POOL },
	{ 0x080BF394, 0x080BF3A4, XV_TABLE },
	{ 0x080BF44C, 0x080BF450, XV_POOL },
	{ 0x080BF450, 0x080BF464, XV_TABLE },
	{ 0x080BF588, 0x080BF58C, XV_POOL },
	{ 0x080BF58C, 0x080BF594, XV_RAW },
	{ 0x080BF676, 0x080BF678, XV_RAW },
	{ 0x080BF678, 0x080BF67C, XV_POOL },
	{ 0x080BF67C, 0x080BF684, XV_RAW },
	{ 0x080BF6EC, 0x080BF6F0, XV_POOL },
	{ 0x080BF6F0, 0x080BF6F8, XV_RAW },
	{ 0x080BF6F8, 0x080BF710, XV_POOL },
	{ 0x080DE14A, 0x080DE14C, XV_RAW },
	{ 0x080DE14C, 0x080DE150, XV_POOL },
	{ 0x080DE150, 0x080DE15C, XV_TABLE },
	{ 0x080DE1C2, 0x080DE1C4, XV_RAW },
	{ 0x080DE1C4, 0x080DE1C8, XV_POOL },
	{ 0x080E98F2, 0x080E98F4, XV_RAW },
	{ 0x080E98F4, 0x080E98F8, XV_POOL },
	{ 0x080E98F8, 0x080E9904, XV_TABLE },
	{ 0x080E9954, 0x080E9958, XV_POOL },
	{ 0x080E9958, 0x080E9960, XV_TABLE },
	{ 0x080E99A4, 0x080E99B0, XV_POOL },
	{ 0x080E9A62, 0x080E9A64, XV_RAW },
	{ 0x080E9A64, 0x080E9A68, XV_POOL },
	{ 0x080E9A68, 0x080E9A74, XV_TABLE },
	{ 0x080E9ACC, 0x080E9AD0, XV_POOL },
	{ 0x080E9AD0, 0x080E9AD4, XV_TABLE },
	{ 0x080E9B44, 0x080E9B48, XV_POOL },
	{ 0x080E9B48, 0x080E9B4C, XV_RAW },
	{ 0x080E9B9E, 0x080E9BA0, XV_RAW },
	{ 0x080E9BA0, 0x080E9BB4, XV_POOL },
	{ 0x080EA0FA, 0x080EA0FC, XV_RAW },
	{ 0x080EA0FC, 0x080EA100, XV_POOL },
	{ 0x080EA100, 0x080EA10C, XV_TABLE },
	{ 0x080EA150, 0x080EA154, XV_POOL },
	{ 0x080EA154, 0x080EA15C, XV_TABLE },
	{ 0x080EA1C8, 0x080EA1D4, XV_POOL },
};
static const XvPair django_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08018926, 0x0801BE2A },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x080095E4, 0x0800AE54 },   /* map:bytes, SAME */
	{ 0x080E1644, 0x080E2828 },   /* search, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x080E165A, 0x080E283E },   /* search, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
};
static const XvPair django_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x08005CD0, 0x080065E0 },
	{ 0x08005D50, 0x08006660 },
};
static const XvNumber django_numbers[] = {
	{ 0x080BF6F8, 0x01010C41, 0x01010CEF },
	{ 0x080DE1C4, 0x00000C45, 0x00000CE7 },
	{ 0x080E99A4, 0x00000C44, 0x00000CE8 },
	{ 0x080E9BA0, 0x00020C44, 0x00020CE8 },
	{ 0x080EA1CC, 0x0101100E, 0x010110A4 },
};
static const XvSprite django_sprites[] = {
	{ 3, 0x41, 3, 0xEF, XC_ART + 0x45800, 0x2000 },
	{ 3, 0x44, 3, 0xE8, XC_ART + 0x47800, 0x1000 },
	{ 3, 0x45, 3, 0xE7, XC_ART + 0x48800, 0x800 },
};
static const XvType django_types[] = { { 1, 0x24, XV_TYPE_MOVED }, { 3, 0xBC, XV_TYPE_MOVED }, { 4, 0x7B, XV_TYPE_MOVED }, { 4, 0x7D, XV_TYPE_MOVED }, { 4, 0x84, XV_TYPE_MOVED } };

#define DJANGO_CODE { .name = "Django (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = django_blocks, .nblocks = (int)(sizeof django_blocks / sizeof *django_blocks), \
	.data = django_data, .ndata = (int)(sizeof django_data / sizeof *django_data), \
	.calls = django_calls, .ncalls = (int)(sizeof django_calls / sizeof *django_calls), \
	.words = django_words, .nwords = (int)(sizeof django_words / sizeof *django_words), \
	.numbers = django_numbers, .nnumbers = (int)(sizeof django_numbers / sizeof *django_numbers), \
	.sprites = django_sprites, .nsprites = (int)(sizeof django_sprites / sizeof *django_sprites), \
	.types = django_types, .ntypes = (int)(sizeof django_types / sizeof *django_types) }
/* ---- CosmoMan: BN5's navi 0x10 (080BDC5F) as BN6's 0x2d ---- */

static const XvBlock cosmoman_blocks[] = {
	{ 0x0800D7B8, 0x0800D7E0, XC_CODE + 0xDD80, 0x94ABB890u },
	{ 0x080BDA94, 0x080BDC34, XC_CODE + 0xDDB0, 0xAC09E2D8u },
	{ 0x080BDC5E, 0x080BDCE2, XC_CODE + 0xDF52, 0xACAA3362u },
	{ 0x080DE7F0, 0x080DE9F8, XC_CODE + 0xDFE0, 0x146D811Cu },
	{ 0x080EA2A4, 0x080EA514, XC_CODE + 0xE1F0, 0xAF504F3Eu },
};
static const XvData cosmoman_data[] = {
	{ 0x0800D7CC, 0x0800D7DC, XV_RAW },
	{ 0x0800D7DC, 0x0800D7E0, XV_POOL },
	{ 0x080BDAA6, 0x080BDAA8, XV_RAW },
	{ 0x080BDAA8, 0x080BDAAC, XV_POOL },
	{ 0x080BDAAC, 0x080BDAB8, XV_TABLE },
	{ 0x080BDB04, 0x080BDB08, XV_POOL },
	{ 0x080BDB08, 0x080BDB10, XV_RAW },
	{ 0x080BDB32, 0x080BDB34, XV_RAW },
	{ 0x080BDB34, 0x080BDB38, XV_POOL },
	{ 0x080BDB38, 0x080BDB4C, XV_TABLE },
	{ 0x080BDC08, 0x080BDC0C, XV_POOL },
	{ 0x080BDC0C, 0x080BDC10, XV_RAW },
	{ 0x080DE802, 0x080DE804, XV_RAW },
	{ 0x080DE804, 0x080DE808, XV_POOL },
	{ 0x080DE808, 0x080DE814, XV_TABLE },
	{ 0x080DE91A, 0x080DE91C, XV_RAW },
	{ 0x080DE91C, 0x080DE920, XV_POOL },
	{ 0x080DE920, 0x080DE928, XV_TABLE },
	{ 0x080DE976, 0x080DE978, XV_RAW },
	{ 0x080DE978, 0x080DE97C, XV_POOL },
	{ 0x080DE9B8, 0x080DE9BC, XV_POOL },
	{ 0x080DE9EA, 0x080DE9EC, XV_RAW },
	{ 0x080DE9EC, 0x080DE9F8, XV_POOL },
	{ 0x080EA2B6, 0x080EA2B8, XV_RAW },
	{ 0x080EA2B8, 0x080EA2BC, XV_POOL },
	{ 0x080EA2BC, 0x080EA2C8, XV_TABLE },
	{ 0x080EA336, 0x080EA338, XV_RAW },
	{ 0x080EA338, 0x080EA33C, XV_POOL },
	{ 0x080EA33C, 0x080EA348, XV_TABLE },
	{ 0x080EA498, 0x080EA49C, XV_POOL },
	{ 0x080EA49C, 0x080EA4A4, XV_RAW },
	{ 0x080EA510, 0x080EA514, XV_POOL },
};
static const XvPair cosmoman_calls[] = {
	{ 0x08016C5C, 0x0801A16C },   /* map:bytes, SAME */
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800D36A, 0x0800F486 },   /* map:calls, DIFF (audited) */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800D188, 0x0800F26C },   /* map:bytes, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C6C0, 0x0800E2C0 },   /* map:calls+bytes, SAME */
	{ 0x08002D10, 0x08002EAC },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800CE54, 0x0800EBD4 },   /* map:bytes, SAME */
};
static const XvPair cosmoman_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x080BDC35, 0x080BB1E1 },
};
static const XvImm cosmoman_imms[] = {
	{ 0x080BDACC, THUMB_MOVS, 2, 0, 0x10, 0x2A },   /* BN5's Navi 16's battle sprite: list 2 0x10 in BN5, 0x2a in BN6 (the Navis') */
	{ 0x080DE81C, THUMB_MOVS, 0, 0, 0x10, 0x2A },   /* BN5's Navi 16's battle sprite, off the stack: list 2 0x10 in BN5, 0x2a in BN6 (the Navis') */
	{ 0x080DE9AC, THUMB_MOVS, 0, 0, 0x70, 0x5F },   /* its sound 0x70: BN5's copied to BN6's slot 0x5f */
	{ 0x080EA2D4, THUMB_MOVS, 2, 0, 0x10, 0x2A },   /* BN5's Navi 16's battle sprite: list 2 0x10 in BN5, 0x2a in BN6 (the Navis') */
};
static const XvNumber cosmoman_numbers[] = {
	{ 0x080DE9B8, 0x0A050701, 0x0A050701 },
};
static const XvType cosmoman_types[] = { { 1, 0x1D, XV_TYPE_MOVED }, { 3, 0xBF, XV_TYPE_MOVED }, { 4, 0x86, XV_TYPE_MOVED } };
static const XcSong cosmoman_songs[] = { { 0x70, 0x5F } };

#define COSMOMAN_CODE { .name = "CosmoMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = cosmoman_blocks, .nblocks = (int)(sizeof cosmoman_blocks / sizeof *cosmoman_blocks), \
	.data = cosmoman_data, .ndata = (int)(sizeof cosmoman_data / sizeof *cosmoman_data), \
	.calls = cosmoman_calls, .ncalls = (int)(sizeof cosmoman_calls / sizeof *cosmoman_calls), \
	.words = cosmoman_words, .nwords = (int)(sizeof cosmoman_words / sizeof *cosmoman_words), \
	.imms = cosmoman_imms, .nimms = (int)(sizeof cosmoman_imms / sizeof *cosmoman_imms), \
	.numbers = cosmoman_numbers, .nnumbers = (int)(sizeof cosmoman_numbers / sizeof *cosmoman_numbers), \
	.types = cosmoman_types, .ntypes = (int)(sizeof cosmoman_types / sizeof *cosmoman_types) }
/* ---- BigNoise: BN5's navi 0x14 (080BD7EB) as BN6's 0x31 ---- */

static const XvBlock bignoise_blocks[] = {
	{ 0x080BD5F8, 0x080BD810, XC_CODE + 0xE460, 0x17D0BF99u },
	{ 0x080C4EC8, 0x080C5014, XC_CODE + 0xE680, 0xBC6F20A9u },
};
static const XvData bignoise_data[] = {
	{ 0x080BD60A, 0x080BD60C, XV_RAW },
	{ 0x080BD60C, 0x080BD610, XV_POOL },
	{ 0x080BD610, 0x080BD61C, XV_TABLE },
	{ 0x080BD66E, 0x080BD670, XV_RAW },
	{ 0x080BD670, 0x080BD674, XV_POOL },
	{ 0x080BD674, 0x080BD684, XV_TABLE },
	{ 0x080BD6E8, 0x080BD6EC, XV_POOL },
	{ 0x080BD6EC, 0x080BD700, XV_TABLE },
	{ 0x080C4EDA, 0x080C4EDC, XV_RAW },
	{ 0x080C4EDC, 0x080C4EE0, XV_POOL },
	{ 0x080C4EE0, 0x080C4EEC, XV_TABLE },
	{ 0x080C4FF8, 0x080C4FFC, XV_POOL },
	{ 0x080C4FFC, 0x080C5008, XV_RAW },
	{ 0x080C5008, 0x080C5014, XV_POOL },
};
static const XvPair bignoise_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0802B3E0, 0x0802D234 },   /* map:calls+bytes, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x08017054, 0x0801A258 },   /* map:bytes, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x0800B392, 0x0800CCD4 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
};
static const XvPair bignoise_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm bignoise_imms[] = {
	{ 0x080BD628, THUMB_MOVS, 2, 0, 0xD, 0x27 },   /* BN5's Navi 13's battle sprite: list 2 0xd in BN5, 0x27 in BN6 (the Navis') */
	{ 0x080C4F5A, THUMB_LDR, 0, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvNumber bignoise_numbers[] = {
	{ 0x080C5008, 0x0B050300, 0x0B050300 },
	{ 0x080C500C, 0x04050300, 0x04050300 },
	{ 0x080C5010, 0x000C080D, 0x000C0827 },
};
static const XvType bignoise_types[] = { { 1, 0x1B, XV_TYPE_MOVED }, { 3, 0x04, XV_TYPE_MOVED } };

#define BIGNOISE_CODE { .name = "BigNoise (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = bignoise_blocks, .nblocks = (int)(sizeof bignoise_blocks / sizeof *bignoise_blocks), \
	.data = bignoise_data, .ndata = (int)(sizeof bignoise_data / sizeof *bignoise_data), \
	.calls = bignoise_calls, .ncalls = (int)(sizeof bignoise_calls / sizeof *bignoise_calls), \
	.words = bignoise_words, .nwords = (int)(sizeof bignoise_words / sizeof *bignoise_words), \
	.imms = bignoise_imms, .nimms = (int)(sizeof bignoise_imms / sizeof *bignoise_imms), \
	.numbers = bignoise_numbers, .nnumbers = (int)(sizeof bignoise_numbers / sizeof *bignoise_numbers), \
	.types = bignoise_types, .ntypes = (int)(sizeof bignoise_types / sizeof *bignoise_types) }
/* ---- CsmoPris: BN5's navi 0x16 (080BFB33) as BN6's 0x33 ---- */

static const XvBlock csmopris_blocks[] = {
	{ 0x080BF8FC, 0x080BFB58, XC_CODE + 0xE7D0, 0xF0245694u },
	{ 0x080D4BAC, 0x080D4BDE, XC_CODE + 0xEA30, 0x9A82F432u },
};
static const XvData csmopris_data[] = {
	{ 0x080BF90E, 0x080BF910, XV_RAW },
	{ 0x080BF910, 0x080BF914, XV_POOL },
	{ 0x080BF914, 0x080BF920, XV_TABLE },
	{ 0x080BF990, 0x080BF994, XV_POOL },
	{ 0x080BF994, 0x080BF9AC, XV_TABLE },
};
static const XvPair csmopris_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair csmopris_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm csmopris_imms[] = {
	{ 0x080BF934, THUMB_MOVS, 2, 0, 0x10, 0x2A },   /* BN5's Navi 16's battle sprite: list 2 0x10 in BN5, 0x2a in BN6 (the Navis') */
};
static const XvType csmopris_types[] = { { 1, 0x26, XV_TYPE_MOVED }, { 3, 0x74, XV_TYPE_SHARED } };

#define CSMOPRIS_CODE { .name = "CsmoPris (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = csmopris_blocks, .nblocks = (int)(sizeof csmopris_blocks / sizeof *csmopris_blocks), \
	.data = csmopris_data, .ndata = (int)(sizeof csmopris_data / sizeof *csmopris_data), \
	.calls = csmopris_calls, .ncalls = (int)(sizeof csmopris_calls / sizeof *csmopris_calls), \
	.words = csmopris_words, .nwords = (int)(sizeof csmopris_words / sizeof *csmopris_words), \
	.imms = csmopris_imms, .nimms = (int)(sizeof csmopris_imms / sizeof *csmopris_imms), \
	.types = csmopris_types, .ntypes = (int)(sizeof csmopris_types / sizeof *csmopris_types) }
/* ---- WildBird: BN5's navi 0x17 (080BDEB3) as BN6's 0x34 ---- */

static const XvBlock wildbird_blocks[] = {
	{ 0x080BDEB2, 0x080BDEDC, XC_CODE + 0xEA72, 0xD4AE25C8u },
};
static const XvPair wildbird_calls[] = {
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
};
static const XvType wildbird_types[] = { { 1, 0x1E, XV_TYPE_SHARED } };

#define WILDBIRD_CODE { .name = "WildBird (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = wildbird_blocks, .nblocks = (int)(sizeof wildbird_blocks / sizeof *wildbird_blocks), \
	.calls = wildbird_calls, .ncalls = (int)(sizeof wildbird_calls / sizeof *wildbird_calls), \
	.types = wildbird_types, .ntypes = (int)(sizeof wildbird_types / sizeof *wildbird_types) }
/* ---- Football: BN5's navi 0x18 (080BF8D5) as BN6's 0x35 ---- */

static const XvBlock football_blocks[] = {
	{ 0x080BF710, 0x080BF8FA, XC_CODE + 0xEAA0, 0xB942FE7Cu },
	{ 0x080D95BC, 0x080D95F6, XC_CODE + 0xEC90, 0x53D2D265u },
};
static const XvData football_data[] = {
	{ 0x080BF722, 0x080BF724, XV_RAW },
	{ 0x080BF724, 0x080BF728, XV_POOL },
	{ 0x080BF728, 0x080BF734, XV_TABLE },
	{ 0x080BF7A4, 0x080BF7A8, XV_POOL },
	{ 0x080BF7A8, 0x080BF7B8, XV_TABLE },
};
static const XvPair football_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair football_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm football_imms[] = {
	{ 0x080BF748, THUMB_MOVS, 2, 0, 0x12, 0x32 },   /* BN5's Navi 18's battle sprite: list 2 0x12 in BN5, 0x32 in BN6 (the Navis') */
};
static const XvType football_types[] = { { 1, 0x25, XV_TYPE_MOVED }, { 3, 0x95, XV_TYPE_SHARED } };

#define FOOTBALL_CODE { .name = "Football (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = football_blocks, .nblocks = (int)(sizeof football_blocks / sizeof *football_blocks), \
	.data = football_data, .ndata = (int)(sizeof football_data / sizeof *football_data), \
	.calls = football_calls, .ncalls = (int)(sizeof football_calls / sizeof *football_calls), \
	.words = football_words, .nwords = (int)(sizeof football_words / sizeof *football_words), \
	.imms = football_imms, .nimms = (int)(sizeof football_imms / sizeof *football_imms), \
	.types = football_types, .ntypes = (int)(sizeof football_types / sizeof *football_types) }
/* ---- PileDrvr: BN5's support 0x2f (080E8995) as BN6's 0x59 ---- */

static const XvBlock piledrvr_blocks[] = {
	{ 0x080D9D04, 0x080D9DBE, XC_CODE + 0xECD0, 0x411E78FEu },
	{ 0x080D9DF2, 0x080D9E32, XC_CODE + 0xED92, 0x1665D742u },
	{ 0x080D9E5A, 0x080D9F08, XC_CODE + 0xEDE2, 0xF73FA1D5u },
	{ 0x080D9FA4, 0x080D9FCA, XC_CODE + 0xEE90, 0x0EC80FAAu },
	{ 0x080E88E8, 0x080E89B6, XC_CODE + 0xEEC0, 0xBCE50EB0u },
};
static const XvData piledrvr_data[] = {
	{ 0x080D9D16, 0x080D9D18, XV_RAW },
	{ 0x080D9D18, 0x080D9D1C, XV_POOL },
	{ 0x080D9D1C, 0x080D9D28, XV_TABLE },
	{ 0x080D9D80, 0x080D9D84, XV_POOL },
	{ 0x080D9D84, 0x080D9D94, XV_TABLE },
	{ 0x080D9E86, 0x080D9E88, XV_RAW },
	{ 0x080D9E9A, 0x080D9E9C, XV_RAW },
	{ 0x080D9E9C, 0x080D9EA0, XV_POOL },
	{ 0x080D9EA0, 0x080D9EAC, XV_TABLE },
	{ 0x080E88F6, 0x080E88F8, XV_RAW },
	{ 0x080E88F8, 0x080E88FC, XV_POOL },
	{ 0x080E88FC, 0x080E8908, XV_TABLE },
	{ 0x080E8916, 0x080E8918, XV_RAW },
	{ 0x080E8918, 0x080E891C, XV_POOL },
	{ 0x080E891C, 0x080E892C, XV_TABLE },
};
static const XvPair piledrvr_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080D9F08, 0x080DA08C },   /* map:bytes, SAME */
	{ 0x080E8A00, 0x080E9810 },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair piledrvr_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080138EB, 0x08016C8B },
	{ 0x080D9DBF, 0x080D9F43 },
	{ 0x080D9E33, 0x080D9FB7 },
	{ 0x080D9F09, 0x080DA08D },
};
static const XvImm piledrvr_imms[] = {
	{ 0x080D9D2C, THUMB_MOVS, 2, 0, 0x46, 0xE6 },   /* its sprite: list 3 0x46 in BN5, 0xe6 in BN6 (BN5's copied there) */
	{ 0x080D9DA0, THUMB_MOVS, 0, 0, 0x49, 0x4B },   /* its sound 0x148: BN5's copied to BN6's slot 0x4b */
	{ 0x080D9DA2, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x148: BN5's copied to BN6's slot 0x4b (its high part) */
	{ 0x080D9EB0, THUMB_MOVS, 2, 0, 0x4A, 0xE5 },   /* its sprite: list 3 0x4a in BN5, 0xe5 in BN6 (BN5's copied there) */
};
static const XvSprite piledrvr_sprites[] = {
	{ 3, 0x46, 3, 0xE6, XC_ART + 0x49000, 0x800 },
	{ 3, 0x4A, 3, 0xE5, XC_ART + 0x49800, 0x1000 },
};
static const XvType piledrvr_types[] = { { 3, 0x99, XV_TYPE_MOVED }, { 3, 0x9A, XV_TYPE_MOVED }, { 4, 0x6F, XV_TYPE_MOVED } };
static const XcSong piledrvr_songs[] = { { 0x148, 0x4B } };

#define PILEDRVR_CODE { .name = "PileDrvr (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = piledrvr_blocks, .nblocks = (int)(sizeof piledrvr_blocks / sizeof *piledrvr_blocks), \
	.data = piledrvr_data, .ndata = (int)(sizeof piledrvr_data / sizeof *piledrvr_data), \
	.calls = piledrvr_calls, .ncalls = (int)(sizeof piledrvr_calls / sizeof *piledrvr_calls), \
	.words = piledrvr_words, .nwords = (int)(sizeof piledrvr_words / sizeof *piledrvr_words), \
	.imms = piledrvr_imms, .nimms = (int)(sizeof piledrvr_imms / sizeof *piledrvr_imms), \
	.sprites = piledrvr_sprites, .nsprites = (int)(sizeof piledrvr_sprites / sizeof *piledrvr_sprites), \
	.types = piledrvr_types, .ntypes = (int)(sizeof piledrvr_types / sizeof *piledrvr_types) }
/* ---- GyroMan: BN5's navi 0x6 (080BAF49) as BN6's 0x23 ---- */

static const XvBlock gyroman_blocks[] = {
	{ 0x080BAB68, 0x080BB014, XC_CODE + 0xEF90, 0x7BBCC3B3u },
	{ 0x080C7F5A, 0x080C7F86, XC_CODE + 0xF442, 0x62814D44u },
};
static const XvData gyroman_data[] = {
	{ 0x080BAB7A, 0x080BAB7C, XV_RAW },
	{ 0x080BAB7C, 0x080BAB80, XV_POOL },
	{ 0x080BAB80, 0x080BAB8C, XV_TABLE },
	{ 0x080BAC18, 0x080BAC1C, XV_POOL },
	{ 0x080BAC1C, 0x080BAC38, XV_TABLE },
	{ 0x080BADCE, 0x080BADD0, XV_RAW },
	{ 0x080BADD0, 0x080BADD4, XV_POOL },
	{ 0x080BADD4, 0x080BADDC, XV_RAW },
	{ 0x080BADEA, 0x080BADEC, XV_RAW },
	{ 0x080BADEC, 0x080BADF0, XV_POOL },
	{ 0x080BADF0, 0x080BADFC, XV_TABLE },
	{ 0x080BAE56, 0x080BAE58, XV_RAW },
	{ 0x080BAE58, 0x080BAE5C, XV_POOL },
	{ 0x080BAE5C, 0x080BAE64, XV_RAW },
	{ 0x080BAFC6, 0x080BAFC8, XV_RAW },
	{ 0x080BAFC8, 0x080BAFCC, XV_POOL },
	{ 0x080BAFCC, 0x080BAFDC, XV_RAW },
	{ 0x080BB008, 0x080BB014, XV_POOL },
};
static const XvPair gyroman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800ED06, 0x08010DF6 },   /* map:bytes, SAME */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x0800CB20, 0x0800E708 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair gyroman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm gyroman_imms[] = {
	{ 0x080BAB98, THUMB_MOVS, 2, 0, 0x2, 0x2C },   /* BN5's Navi 2's battle sprite: list 2 0x2 in BN5, 0x2c in BN6 (the Navis') */
	{ 0x080BABCA, THUMB_MOVS, 1, 0, 0x2, 0x1B },   /* a Navi's companion begun by its AI (the triple 0x0800ED1C's second table, BN6's twin 0x08010DF6 reading BN6_NAVI_COMPANION_REF's, grown by the Navis: KnightMan's overlay, its kind BN6's 23): BN5's AI index 0x2, BN6's 0x1b */
	{ 0x080BAD3E, THUMB_MOVS, 0, 0, 0x5, 0x44 },   /* its sound 0x104: BN5's copied to BN6's slot 0x44 */
	{ 0x080BAD40, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x104: BN5's copied to BN6's slot 0x44 (its high part) */
	{ 0x080BAD50, THUMB_MOVS, 0, 0, 0x5, 0x44 },   /* its sound 0x104: BN5's copied to BN6's slot 0x44 */
	{ 0x080BAD52, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x104: BN5's copied to BN6's slot 0x44 (its high part) */
	{ 0x080BADA6, THUMB_MOVS, 0, 0, 0x6, 0x59 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 */
	{ 0x080BADA8, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 (its high part) */
	{ 0x080BAE8A, THUMB_MOVS, 0, 0, 0x6, 0x59 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 */
	{ 0x080BAE8C, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x105: BN5's copied to BN6's slot 0x59 (its high part) */
	{ 0x080BAF20, THUMB_MOVS, 1, 0, 0x2, 0x1B },   /* a Navi's companion ended by its AI (the triple 0x0800EECC's second table, BN6's twin 0x08011044 reading BN6_NAVI_COMPANION_END_REF's, grown by the Navis): BN5's AI index 0x2, BN6's 0x1b */
};
static const XvType gyroman_types[] = { { 1, 0x0C, XV_TYPE_MOVED }, { 3, 0x1B, XV_TYPE_SHARED } };
static const XcSong gyroman_songs[] = { { 0x104, 0x44 }, { 0x105, 0x59 } };

#define GYROMAN_CODE { .name = "GyroMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = gyroman_blocks, .nblocks = (int)(sizeof gyroman_blocks / sizeof *gyroman_blocks), \
	.data = gyroman_data, .ndata = (int)(sizeof gyroman_data / sizeof *gyroman_data), \
	.calls = gyroman_calls, .ncalls = (int)(sizeof gyroman_calls / sizeof *gyroman_calls), \
	.words = gyroman_words, .nwords = (int)(sizeof gyroman_words / sizeof *gyroman_words), \
	.imms = gyroman_imms, .nimms = (int)(sizeof gyroman_imms / sizeof *gyroman_imms), \
	.types = gyroman_types, .ntypes = (int)(sizeof gyroman_types / sizeof *gyroman_types) }
/* ---- NapalmMan: BN5's navi 0x7 (080BB40D) as BN6's 0x24 ---- */

static const XvBlock napalmman_blocks[] = {
	{ 0x080BB1F4, 0x080BB432, XC_CODE + 0xF470, 0x6EB8DA29u },
	{ 0x080CC7E6, 0x080CC844, XC_CODE + 0xF6B2, 0xE98DAB50u },
};
static const XvData napalmman_data[] = {
	{ 0x080BB206, 0x080BB208, XV_RAW },
	{ 0x080BB208, 0x080BB20C, XV_POOL },
	{ 0x080BB20C, 0x080BB218, XV_TABLE },
	{ 0x080BB280, 0x080BB284, XV_POOL },
	{ 0x080BB284, 0x080BB290, XV_TABLE },
	{ 0x080BB30A, 0x080BB30C, XV_RAW },
	{ 0x080BB30C, 0x080BB310, XV_POOL },
	{ 0x080BB310, 0x080BB31C, XV_TABLE },
};
static const XvPair napalmman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800ED06, 0x08010DF6 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x0800EEB6, 0x08011044 },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080F625A, 0x0800D3FE },   /* map:bytes, SAME */
	{ 0x08000BC6, 0x08000CA6 },   /* project:navis, SAME */
};
static const XvPair napalmman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm napalmman_imms[] = {
	{ 0x080BB21C, THUMB_MOVS, 2, 0, 0x4, 0x2E },   /* BN5's Navi 4's battle sprite: list 2 0x4 in BN5, 0x2e in BN6 (the Navis') */
	{ 0x080BB256, THUMB_MOVS, 1, 0, 0x4, 0x1D },   /* a Navi's companion begun by its AI (the triple 0x0800ED1C's second table, BN6's twin 0x08010DF6 reading BN6_NAVI_COMPANION_REF's, grown by the Navis: KnightMan's overlay, its kind BN6's 23): BN5's AI index 0x4, BN6's 0x1d */
	{ 0x080BB2EE, THUMB_MOVS, 1, 0, 0x4, 0x1D },   /* a Navi's companion ended by its AI (the triple 0x0800EECC's second table, BN6's twin 0x08011044 reading BN6_NAVI_COMPANION_END_REF's, grown by the Navis): BN5's AI index 0x4, BN6's 0x1d */
	{ 0x080BB3FE, THUMB_MOVS, 1, 0, 0x4, 0x1D },   /* a Navi's companion ended by its AI (the triple 0x0800EECC's second table, BN6's twin 0x08011044 reading BN6_NAVI_COMPANION_END_REF's, grown by the Navis): BN5's AI index 0x4, BN6's 0x1d */
};
static const XvType napalmman_types[] = { { 1, 0x0E, XV_TYPE_MOVED }, { 3, 0x3A, XV_TYPE_SHARED } };

#define NAPALMMAN_CODE { .name = "NapalmMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = napalmman_blocks, .nblocks = (int)(sizeof napalmman_blocks / sizeof *napalmman_blocks), \
	.data = napalmman_data, .ndata = (int)(sizeof napalmman_data / sizeof *napalmman_data), \
	.calls = napalmman_calls, .ncalls = (int)(sizeof napalmman_calls / sizeof *napalmman_calls), \
	.words = napalmman_words, .nwords = (int)(sizeof napalmman_words / sizeof *napalmman_words), \
	.imms = napalmman_imms, .nimms = (int)(sizeof napalmman_imms / sizeof *napalmman_imms), \
	.types = napalmman_types, .ntypes = (int)(sizeof napalmman_types / sizeof *napalmman_types) }
/* ---- SearchMan: BN5's navi 0x2 (080C1541) as BN6's 0x1f ---- */

static const XvBlock searchman_blocks[] = {
	{ 0x080C12C0, 0x080C1566, XC_CODE + 0xF710, 0x87E3CD25u },
	{ 0x080D0E60, 0x080D0F2A, XC_CODE + 0xF9C0, 0x5502574Du },
	{ 0x080E52F0, 0x080E557E, XC_CODE + 0xFA90, 0xF1BC92D2u },
};
static const XvData searchman_data[] = {
	{ 0x080C12CE, 0x080C12D0, XV_RAW },
	{ 0x080C12D0, 0x080C12DC, XV_TABLE },
	{ 0x080C12DC, 0x080C12E0, XV_POOL },
	{ 0x080C1334, 0x080C1338, XV_POOL },
	{ 0x080C134E, 0x080C1350, XV_RAW },
	{ 0x080C1350, 0x080C135C, XV_TABLE },
	{ 0x080C135C, 0x080C1360, XV_POOL },
	{ 0x080C136E, 0x080C1370, XV_RAW },
	{ 0x080C1370, 0x080C1374, XV_POOL },
	{ 0x080C1374, 0x080C137C, XV_TABLE },
	{ 0x080C1414, 0x080C1418, XV_POOL },
	{ 0x080C1418, 0x080C1424, XV_TABLE },
	{ 0x080D0E6E, 0x080D0E70, XV_RAW },
	{ 0x080D0E70, 0x080D0E74, XV_POOL },
	{ 0x080D0E74, 0x080D0E80, XV_TABLE },
	{ 0x080E52FE, 0x080E5300, XV_RAW },
	{ 0x080E5300, 0x080E5304, XV_POOL },
	{ 0x080E5304, 0x080E5310, XV_TABLE },
	{ 0x080E537A, 0x080E537C, XV_RAW },
	{ 0x080E537C, 0x080E5380, XV_POOL },
	{ 0x080E539C, 0x080E53A0, XV_POOL },
	{ 0x080E53A0, 0x080E53AC, XV_TABLE },
	{ 0x080E542A, 0x080E542C, XV_RAW },
};
static const XvPair searchman_calls[] = {
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08002D34, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x080188DA, 0x0801BDDE },   /* map:bytes, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016162, 0x080198CE },   /* map:calls, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800BB4C, 0x0800D5F0 },   /* map:bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair searchman_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm searchman_imms[] = {
	{ 0x080C12E6, THUMB_MOVS, 2, 0, 0x3, 0x2D },   /* BN5's Navi 3's battle sprite: list 2 0x3 in BN5, 0x2d in BN6 (the Navis') */
	{ 0x080D0ED2, THUMB_LDR, 0, 7, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080E531C, THUMB_MOVS, 2, 0, 0x22, 0xF2 },   /* its sprite: list 4 0x22 in BN5, 0xf2 in BN6 (BN5's copied there) */
	{ 0x080E53BC, THUMB_MOVS, 0, 0, 0xF, 0x4E },   /* its sound 0x10e: BN5's copied to BN6's slot 0x4e */
	{ 0x080E53BE, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x10e: BN5's copied to BN6's slot 0x4e (its high part) */
	{ 0x080E548C, THUMB_MOVS, 0, 0, 0xBD, 0x4F },   /* its sound 0xbd: BN5's copied to BN6's slot 0x4f */
};
static const XvType searchman_types[] = { { 1, 0x31, XV_TYPE_MOVED }, { 3, 0x57, XV_TYPE_MOVED }, { 4, 0x43, XV_TYPE_MOVED } };
static const XcSong searchman_songs[] = { { 0xBD, 0x4F }, { 0x10E, 0x4E } };

#define SEARCHMAN_CODE { .name = "SearchMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = searchman_blocks, .nblocks = (int)(sizeof searchman_blocks / sizeof *searchman_blocks), \
	.data = searchman_data, .ndata = (int)(sizeof searchman_data / sizeof *searchman_data), \
	.calls = searchman_calls, .ncalls = (int)(sizeof searchman_calls / sizeof *searchman_calls), \
	.words = searchman_words, .nwords = (int)(sizeof searchman_words / sizeof *searchman_words), \
	.imms = searchman_imms, .nimms = (int)(sizeof searchman_imms / sizeof *searchman_imms), \
	.types = searchman_types, .ntypes = (int)(sizeof searchman_types / sizeof *searchman_types) }
/* ---- MagnetMan: BN5's navi 0x8 (080BB1A3) as BN6's 0x25 ---- */

static const XvBlock magnetman_blocks[] = {
	{ 0x080BB014, 0x080BB1F4, XC_CODE + 0xFD20, 0x6A327B1Bu },
	{ 0x080D2DA2, 0x080D30E0, XC_CODE + 0xFF02, 0x5830A59Bu },
};
static const XvData magnetman_data[] = {
	{ 0x080BB026, 0x080BB028, XV_RAW },
	{ 0x080BB028, 0x080BB02C, XV_POOL },
	{ 0x080BB02C, 0x080BB038, XV_TABLE },
	{ 0x080BB09E, 0x080BB0A0, XV_RAW },
	{ 0x080BB0A0, 0x080BB0A8, XV_POOL },
	{ 0x080BB0B6, 0x080BB0B8, XV_RAW },
	{ 0x080BB0B8, 0x080BB0BC, XV_POOL },
	{ 0x080BB0BC, 0x080BB0CC, XV_TABLE },
	{ 0x080BB1E4, 0x080BB1E8, XV_POOL },
	{ 0x080BB1E8, 0x080BB1F0, XV_RAW },
	{ 0x080BB1F0, 0x080BB1F4, XV_POOL },
	{ 0x080D2DD2, 0x080D2DD4, XV_RAW },
	{ 0x080D2DF8, 0x080D2DFC, XV_POOL },
	{ 0x080D2DFC, 0x080D2E08, XV_TABLE },
	{ 0x080D2EC4, 0x080D2EC8, XV_POOL },
	{ 0x080D2EC8, 0x080D2ED0, XV_RAW },
	{ 0x080D2ED0, 0x080D2ED4, XV_POOL },
	{ 0x080D2ED4, 0x080D2EDC, XV_RAW },
	{ 0x080D2F1C, 0x080D2F20, XV_POOL },
	{ 0x080D2F20, 0x080D2F30, XV_TABLE },
	{ 0x080D2F30, 0x080D2F34, XV_POOL },
	{ 0x080D302A, 0x080D302C, XV_RAW },
	{ 0x080D302C, 0x080D3030, XV_POOL },
	{ 0x080D30D2, 0x080D30D4, XV_RAW },
	{ 0x080D30D4, 0x080D30E0, XV_POOL },
};
static const XvPair magnetman_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800B6BE, 0x0800D0BC },   /* map:bytes, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08016126, 0x08019892 },   /* project:cangard, DIFF (audited) */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08016760, 0x08019FB4 },   /* project:cangard, DIFF (audited) */
	{ 0x08016C34, 0x0801A140 },   /* project:cangard, SAME */
	{ 0x08017054, 0x0801A258 },   /* map:bytes, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x08016C04, 0x0801A0D4 },   /* project:cangard, DIFF (audited) */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x08016B90, 0x0801A07C },   /* project:cangard, SAME */
	{ 0x0800CB20, 0x0800E708 },   /* map:bytes, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x0800B328, 0x0800CC66 },   /* project:cangard, SAME */
	{ 0x080138EA, 0x08016C8A },   /* project:cangard, DIFF (audited) */
};
static const XvPair magnetman_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm magnetman_imms[] = {
	{ 0x080D2E18, THUMB_MOVS, 2, 0, 0x5, 0x2F },   /* BN5's Navi 5's battle sprite: list 2 0x5 in BN5, 0x2f in BN6 (the Navis') */
	{ 0x080D2EE8, THUMB_LDR, 0, 1, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D2FB0, THUMB_LDR, 0, 4, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
	{ 0x080D303C, THUMB_MOVS, 0, 0, 0x1, 0x47 },   /* its sound 0x100: BN5's copied to BN6's slot 0x47 */
	{ 0x080D303E, THUMB_ADDS, 0, 0, 0xFF, 0x0 },   /* its sound 0x100: BN5's copied to BN6's slot 0x47 (its high part) */
};
static const XvNumber magnetman_numbers[] = {
	{ 0x080BB0A0, 0x0405FF01, 0x0405FF01 },
	{ 0x080D2F30, 0x0C000000, 0x0C000000 },
	{ 0x080D302C, 0x0C000000, 0x0C000000 },
};
static const XvType magnetman_types[] = { { 1, 0x0D, XV_TYPE_MOVED }, { 3, 0x66, XV_TYPE_SHARED }, { 3, 0x67, XV_TYPE_MOVED } };
static const XcSong magnetman_songs[] = { { 0x100, 0x47 } };

#define MAGNETMAN_CODE { .name = "MagnetMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = magnetman_blocks, .nblocks = (int)(sizeof magnetman_blocks / sizeof *magnetman_blocks), \
	.data = magnetman_data, .ndata = (int)(sizeof magnetman_data / sizeof *magnetman_data), \
	.calls = magnetman_calls, .ncalls = (int)(sizeof magnetman_calls / sizeof *magnetman_calls), \
	.words = magnetman_words, .nwords = (int)(sizeof magnetman_words / sizeof *magnetman_words), \
	.imms = magnetman_imms, .nimms = (int)(sizeof magnetman_imms / sizeof *magnetman_imms), \
	.numbers = magnetman_numbers, .nnumbers = (int)(sizeof magnetman_numbers / sizeof *magnetman_numbers), \
	.types = magnetman_types, .ntypes = (int)(sizeof magnetman_types / sizeof *magnetman_types) }
/* ---- Meddy: BN5's navi 0x9 (080BBD45) as BN6's 0x26 ---- */

static const XvBlock meddy_blocks[] = {
	{ 0x080BBB88, 0x080BBFB8, XC_CODE + 0x10240, 0x8ACF35AEu },
	{ 0x080C63C0, 0x080C63EE, XC_CODE + 0x10670, 0x71B35F27u },
};
static const XvData meddy_data[] = {
	{ 0x080BBB9A, 0x080BBB9C, XV_RAW },
	{ 0x080BBB9C, 0x080BBBA0, XV_POOL },
	{ 0x080BBBA0, 0x080BBBAC, XV_TABLE },
	{ 0x080BBC0E, 0x080BBC10, XV_RAW },
	{ 0x080BBC10, 0x080BBC14, XV_POOL },
	{ 0x080BBC14, 0x080BBC24, XV_TABLE },
	{ 0x080BBF56, 0x080BBF58, XV_RAW },
	{ 0x080BBF58, 0x080BBF5C, XV_POOL },
	{ 0x080BBF5C, 0x080BBF6C, XV_RAW },
	{ 0x080BBF6C, 0x080BBF70, XV_POOL },
	{ 0x080BBF70, 0x080BBF80, XV_RAW },
	{ 0x080BBF80, 0x080BBF84, XV_POOL },
	{ 0x080BBF84, 0x080BBF94, XV_RAW },
	{ 0x080BBF94, 0x080BBF98, XV_POOL },
	{ 0x080BBF98, 0x080BBFA0, XV_RAW },
	{ 0x080BBFA0, 0x080BBFA4, XV_POOL },
	{ 0x080BBFA4, 0x080BBFB4, XV_RAW },
	{ 0x080BBFB4, 0x080BBFB8, XV_POOL },
};
static const XvPair meddy_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x08018654, 0x0801BB1C },   /* map:calls, DIFF (audited) */
	{ 0x0800B494, 0x0800CE64 },   /* map:bytes, SAME */
	{ 0x08000B92, 0x08000C72 },   /* map:calls+bytes, SAME */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x08018676, 0x0801BB46 },   /* map:calls, LAYOUT */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
};
static const XvPair meddy_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm meddy_imms[] = {
	{ 0x080BBBC6, THUMB_MOVS, 2, 0, 0x6, 0x30 },   /* BN5's Navi 6's battle sprite: list 2 0x6 in BN5, 0x30 in BN6 (the Navis') */
};
static const XvType meddy_types[] = { { 1, 0x12, XV_TYPE_MOVED }, { 3, 0x0C, XV_TYPE_SHARED } };

#define MEDDY_CODE { .name = "Meddy (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = meddy_blocks, .nblocks = (int)(sizeof meddy_blocks / sizeof *meddy_blocks), \
	.data = meddy_data, .ndata = (int)(sizeof meddy_data / sizeof *meddy_data), \
	.calls = meddy_calls, .ncalls = (int)(sizeof meddy_calls / sizeof *meddy_calls), \
	.words = meddy_words, .nwords = (int)(sizeof meddy_words / sizeof *meddy_words), \
	.imms = meddy_imms, .nimms = (int)(sizeof meddy_imms / sizeof *meddy_imms), \
	.types = meddy_types, .ntypes = (int)(sizeof meddy_types / sizeof *meddy_types) }
/* ---- ProtoMan: BN5's navi 0x3 (080C1AE9) as BN6's 0x20 ---- */

static const XvBlock protoman_blocks[] = {
	{ 0x080C1780, 0x080C182C, XC_CODE + 0x106A0, 0x6C915B43u },
	{ 0x080C18E8, 0x080C190C, XC_CODE + 0x10750, 0x43FEFE25u },
	{ 0x080C1A00, 0x080C1A98, XC_CODE + 0x10780, 0x3051AF7Au },
	{ 0x080C1AE8, 0x080C1B0E, XC_CODE + 0x10820, 0x9BECF67Eu },
};
static const XvData protoman_data[] = {
	{ 0x080C178E, 0x080C1790, XV_RAW },
	{ 0x080C1790, 0x080C179C, XV_TABLE },
	{ 0x080C179C, 0x080C17A0, XV_POOL },
	{ 0x080C17F4, 0x080C17FC, XV_POOL },
	{ 0x080C17FC, 0x080C1804, XV_RAW },
	{ 0x080C181A, 0x080C181C, XV_RAW },
	{ 0x080C181C, 0x080C1828, XV_TABLE },
	{ 0x080C1828, 0x080C182C, XV_POOL },
	{ 0x080C18F6, 0x080C18F8, XV_RAW },
	{ 0x080C18F8, 0x080C18FC, XV_POOL },
	{ 0x080C18FC, 0x080C190C, XV_TABLE },
	{ 0x080C1A7A, 0x080C1A7C, XV_RAW },
	{ 0x080C1A7C, 0x080C1A84, XV_POOL },
	{ 0x080C1A84, 0x080C1A98, XV_RAW },
};
static const XvPair protoman_calls[] = {
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x08002D34, 0x08002ED0 },   /* map:bytes, SAME */
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x080C1AD6, 0x080C42AA },   /* search, by place, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
};
static const XvPair protoman_words[] = {
	{ 0x080C182D, 0x080C4009 },
	{ 0x080C190D, 0x080C40E9 },
	{ 0x080C19A1, 0x080C417D },
	{ 0x080C19C9, 0x080C41A5 },
	{ 0x080C1A99, 0x080C426D },
	{ 0x080C1AC9, 0x080C429D },
};
static const XvImm protoman_imms[] = {
	{ 0x080C17A6, THUMB_MOVS, 2, 0, 0x1, 0x2B },   /* BN5's Navi 1's battle sprite: list 2 0x1 in BN5, 0x2b in BN6 (the Navis') */
	{ 0x080C1A64, THUMB_MOVS, 0, 0, 0x33, 0xED },   /* its effect: 0x33 in BN5, 0xed in BN6 */
};
static const XvNumber protoman_numbers[] = {
	{ 0x080C1A7C, 0x0705FF04, 0x0705FF04 },
};
static const XvType protoman_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 1, 0x3C, XV_TYPE_MOVED } };

#define PROTOMAN_CODE { .name = "ProtoMan (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = protoman_blocks, .nblocks = (int)(sizeof protoman_blocks / sizeof *protoman_blocks), \
	.data = protoman_data, .ndata = (int)(sizeof protoman_data / sizeof *protoman_data), \
	.calls = protoman_calls, .ncalls = (int)(sizeof protoman_calls / sizeof *protoman_calls), \
	.words = protoman_words, .nwords = (int)(sizeof protoman_words / sizeof *protoman_words), \
	.imms = protoman_imms, .nimms = (int)(sizeof protoman_imms / sizeof *protoman_imms), \
	.numbers = protoman_numbers, .nnumbers = (int)(sizeof protoman_numbers / sizeof *protoman_numbers), \
	.types = protoman_types, .ntypes = (int)(sizeof protoman_types / sizeof *protoman_types) }
/* ---- OmegaRkt: BN5's support 0x3e (080E972B) as BN6's 0x68 ---- */

static const XvBlock omegarkt_blocks[] = {
	{ 0x080DD5B4, 0x080DD820, XC_CODE + 0x10850, 0xEFB451B0u },
	{ 0x080E1240, 0x080E125C, XC_CODE + 0x10AC0, 0x5DA9105Fu },
	{ 0x080E96A4, 0x080E974C, XC_CODE + 0x10AE0, 0x30ABEC1Du },
};
static const XvData omegarkt_data[] = {
	{ 0x080DD5C2, 0x080DD5C4, XV_RAW },
	{ 0x080DD5C4, 0x080DD5C8, XV_POOL },
	{ 0x080DD5C8, 0x080DD5D4, XV_TABLE },
	{ 0x080DD63E, 0x080DD640, XV_RAW },
	{ 0x080DD640, 0x080DD644, XV_POOL },
	{ 0x080DD644, 0x080DD650, XV_TABLE },
	{ 0x080DD7F8, 0x080DD7FC, XV_POOL },
	{ 0x080DD7FC, 0x080DD810, XV_RAW },
	{ 0x080DD810, 0x080DD820, XV_POOL },
	{ 0x080E96B2, 0x080E96B4, XV_RAW },
	{ 0x080E96B4, 0x080E96B8, XV_POOL },
	{ 0x080E96B8, 0x080E96C4, XV_TABLE },
	{ 0x080E96D2, 0x080E96D4, XV_RAW },
	{ 0x080E96D4, 0x080E96D8, XV_POOL },
	{ 0x080E96D8, 0x080E96E8, XV_TABLE },
};
static const XvPair omegarkt_calls[] = {
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800F198, 0x08011504 },   /* map:bytes, SAME */
	{ 0x08016B1A, 0x0801A018 },   /* project:cangard, DIFF (audited) */
	{ 0x080167B0, 0x0801A00E },   /* project:cangard, DIFF (audited) */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08016B88, 0x0801A074 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C6AC, 0x0800E2AC },   /* project:cangard, SAME */
	{ 0x08016B60, 0x0801A04C },   /* project:cangard, SAME */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x0800F1EE, 0x0801155A },   /* map:bytes, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair omegarkt_words[] = {
	{ 0x08009FB3, 0x0800B917 },
	{ 0x08009FE9, 0x0800B94D },
	{ 0x0800A01B, 0x0800B9B1 },
	{ 0x0800A2F1, 0x0800BC89 },
	{ 0x0800A327, 0x0800BD35 },
	{ 0x080138EB, 0x08016C8B },
};
static const XvImm omegarkt_imms[] = {
	{ 0x080DD604, THUMB_LDR, 1, 0, 0x68, 0x70 },   /* collision data +0x68 in BN5, +0x70 in BN6 */
};
static const XvNumber omegarkt_numbers[] = {
	{ 0x080DD810, 0x01000C51, 0x01000CE4 },
	{ 0x080DD814, 0x06050300, 0x06050300 },
	{ 0x080DD818, 0x0405FF04, 0x0405FF04 },
	{ 0x080DD81C, 0x0405FF0F, 0x0405FF0F },
};
static const XvSprite omegarkt_sprites[] = {
	{ 3, 0x51, 3, 0xE4, XC_ART + 0x4A800, 0x800 },
};
static const XvType omegarkt_types[] = { { 3, 0xB9, XV_TYPE_MOVED }, { 4, 0x0A, XV_TYPE_SHARED }, { 4, 0x79, XV_TYPE_MOVED } };

#define OMEGARKT_CODE { .name = "OmegaRkt (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = omegarkt_blocks, .nblocks = (int)(sizeof omegarkt_blocks / sizeof *omegarkt_blocks), \
	.data = omegarkt_data, .ndata = (int)(sizeof omegarkt_data / sizeof *omegarkt_data), \
	.calls = omegarkt_calls, .ncalls = (int)(sizeof omegarkt_calls / sizeof *omegarkt_calls), \
	.words = omegarkt_words, .nwords = (int)(sizeof omegarkt_words / sizeof *omegarkt_words), \
	.imms = omegarkt_imms, .nimms = (int)(sizeof omegarkt_imms / sizeof *omegarkt_imms), \
	.numbers = omegarkt_numbers, .nnumbers = (int)(sizeof omegarkt_numbers / sizeof *omegarkt_numbers), \
	.sprites = omegarkt_sprites, .nsprites = (int)(sizeof omegarkt_sprites / sizeof *omegarkt_sprites), \
	.types = omegarkt_types, .ntypes = (int)(sizeof omegarkt_types / sizeof *omegarkt_types) }
/* ---- LeaderR: BN5's navi 0x15 (080BE53F) as BN6's 0x32 ---- */

static const XvBlock leaderr_blocks[] = {
	{ 0x080BE2B0, 0x080BE6C4, XC_CODE + 0x10B90, 0x1280DAA5u },
	{ 0x080BEBD8, 0x080BEEE4, XC_CODE + 0x10FB0, 0xEAD6068Au },
	{ 0x080E1240, 0x080E125C, XC_CODE + 0x112C0, 0x5DA9105Fu },
	{ 0x080EA1D4, 0x080EA2A4, XC_CODE + 0x112E0, 0x1E0BD4FDu },
};
static const XvData leaderr_data[] = {
	{ 0x080BE2C2, 0x080BE2C4, XV_RAW },
	{ 0x080BE2C4, 0x080BE2C8, XV_POOL },
	{ 0x080BE2C8, 0x080BE2D4, XV_TABLE },
	{ 0x080BE33C, 0x080BE340, XV_POOL },
	{ 0x080BE340, 0x080BE354, XV_TABLE },
	{ 0x080BE3EC, 0x080BE3F0, XV_POOL },
	{ 0x080BE3F0, 0x080BE400, XV_TABLE },
	{ 0x080BE5CA, 0x080BE5CC, XV_RAW },
	{ 0x080BE5CC, 0x080BE5D0, XV_POOL },
	{ 0x080BE5D0, 0x080BE5D8, XV_RAW },
	{ 0x080BE644, 0x080BE648, XV_POOL },
	{ 0x080BE648, 0x080BE650, XV_RAW },
	{ 0x080BE678, 0x080BE67C, XV_POOL },
	{ 0x080BE67C, 0x080BE684, XV_RAW },
	{ 0x080BE69E, 0x080BE6A0, XV_RAW },
	{ 0x080BE6A0, 0x080BE6A4, XV_POOL },
	{ 0x080BE6A4, 0x080BE6AC, XV_RAW },
	{ 0x080BE6AC, 0x080BE6C4, XV_POOL },
	{ 0x080BEBEA, 0x080BEBEC, XV_RAW },
	{ 0x080BEBEC, 0x080BEBF0, XV_POOL },
	{ 0x080BEBF0, 0x080BEBFC, XV_TABLE },
	{ 0x080BEC5A, 0x080BEC5C, XV_RAW },
	{ 0x080BEC5C, 0x080BEC60, XV_POOL },
	{ 0x080BEC60, 0x080BEC74, XV_TABLE },
	{ 0x080BECF8, 0x080BECFC, XV_POOL },
	{ 0x080BECFC, 0x080BED04, XV_TABLE },
	{ 0x080BEDA8, 0x080BEDAC, XV_POOL },
	{ 0x080BEDAC, 0x080BEDB8, XV_RAW },
	{ 0x080BEEB8, 0x080BEEC0, XV_POOL },
	{ 0x080BEEC0, 0x080BEEC8, XV_RAW },
	{ 0x080BEEC8, 0x080BEED0, XV_RAW },
	{ 0x080BEED0, 0x080BEEE4, XV_POOL },
	{ 0x080EA1E6, 0x080EA1E8, XV_RAW },
	{ 0x080EA1E8, 0x080EA1EC, XV_POOL },
	{ 0x080EA1EC, 0x080EA1F8, XV_TABLE },
	{ 0x080EA242, 0x080EA244, XV_RAW },
	{ 0x080EA244, 0x080EA248, XV_POOL },
	{ 0x080EA248, 0x080EA250, XV_TABLE },
	{ 0x080EA298, 0x080EA2A0, XV_RAW },
	{ 0x080EA2A0, 0x080EA2A4, XV_POOL },
};
static const XvPair leaderr_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x08018926, 0x0801BE2A },   /* map:bytes, SAME */
	{ 0x0800DA82, 0x0800FCFC },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800B368, 0x0800CCA6 },   /* map:calls+bytes, SAME */
	{ 0x080EA298, 0x080EAF40 },   /* search, by place, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x080C4EAE, 0x080C6C16 },   /* map:calls+bytes, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x08030E1C, 0x080302A8 },   /* map:calls, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x0800F0E4, 0x08010DF6 },   /* Colonel companion, LAYOUT */
	{ 0x0800F0FC, 0x08011044 },   /* Colonel companion, LAYOUT */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ 0x08015140, 0x08018810 },   /* map:calls, DIFF (audited) */
};
static const XvPair leaderr_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm leaderr_imms[] = {
	{ 0x080BEC34, THUMB_MOVS, 0, 0, 0x7, 0x1 },   /* LeaderR uses the installed Colonel companion */
	{ 0x080BEC36, THUMB_MOVS, 1, 0, 0x0, 0x20 },   /* LeaderR uses the installed Colonel companion */
	{ 0x080BED62, THUMB_ADDS, 0, 0, 0x48, 0xA8 },   /* its effects 0x48-0x4a in BN5, 0xa8-0xaa in BN6: LeaderR uses the same three shots as Colonel, effect 0x48 plus object byte 5 */
	{ 0x080BEE00, THUMB_MOVS, 0, 0, 0x7, 0x1 },   /* LeaderR uses the installed Colonel companion */
	{ 0x080BEE02, THUMB_MOVS, 1, 0, 0x0, 0x20 },   /* LeaderR uses the installed Colonel companion */
	{ 0x080EA222, THUMB_MOVS, 1, 0, 0x0, 0x0 },   /* MegaMan's point 0x0: LeaderR uses the foot of the sprite, x two pixels further right in Gregar as for point 0x1A */
};
static const XvNumber leaderr_numbers[] = {
	{ 0x080BE6AC, 0x01030801, 0x0103082B },
	{ 0x080BE6BC, 0x0705FF04, 0x0705FF04 },
	{ 0x080BEED0, 0x01030807, 0x01030820 },
	{ 0x080EA2A0, 0x00001408, 0x000014FA },
};
static const XvSprite leaderr_sprites[] = {
	{ 5, 0x08, 5, 0xFA, XC_ART + 0x4B000, 0x3800 },
};
static const XvType leaderr_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 1, 0x20, XV_TYPE_MOVED }, { 1, 0x22, XV_TYPE_MOVED }, { 4, 0x0A, XV_TYPE_SHARED }, { 4, 0x85, XV_TYPE_MOVED } };

#define LEADERR_CODE { .name = "LeaderR (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = leaderr_blocks, .nblocks = (int)(sizeof leaderr_blocks / sizeof *leaderr_blocks), \
	.data = leaderr_data, .ndata = (int)(sizeof leaderr_data / sizeof *leaderr_data), \
	.calls = leaderr_calls, .ncalls = (int)(sizeof leaderr_calls / sizeof *leaderr_calls), \
	.words = leaderr_words, .nwords = (int)(sizeof leaderr_words / sizeof *leaderr_words), \
	.imms = leaderr_imms, .nimms = (int)(sizeof leaderr_imms / sizeof *leaderr_imms), \
	.numbers = leaderr_numbers, .nnumbers = (int)(sizeof leaderr_numbers / sizeof *leaderr_numbers), \
	.sprites = leaderr_sprites, .nsprites = (int)(sizeof leaderr_sprites / sizeof *leaderr_sprites), \
	.types = leaderr_types, .ntypes = (int)(sizeof leaderr_types / sizeof *leaderr_types) }
/* ---- ChaosL: BN5's navi 0x1d (080C3367) as BN6's 0x3a ---- */

static const XvBlock chaosl_blocks[] = {
	{ 0x080C2FA0, 0x080C33A6, XC_CODE + 0x113B0, 0x8C51FDCDu },
	{ 0x080C399E, 0x080C39BE, XC_CODE + 0x117C2, 0x94C16A2Eu },
	{ 0x080D6AB0, 0x080D6AE2, XC_CODE + 0x117F0, 0x6F0489AEu },
	{ 0x080E5B28, 0x080E5CB2, XC_CODE + 0x11830, 0x96E84C57u },
	{ 0x080E6098, 0x080E60CE, XC_CODE + 0x119C0, 0xA1AF9740u },
};
static const XvData chaosl_data[] = {
	{ 0x080C2FB2, 0x080C2FB4, XV_RAW },
	{ 0x080C2FB4, 0x080C2FB8, XV_POOL },
	{ 0x080C2FB8, 0x080C2FC4, XV_TABLE },
	{ 0x080C30DE, 0x080C30E0, XV_RAW },
	{ 0x080C30E0, 0x080C30E4, XV_POOL },
	{ 0x080C30E4, 0x080C30F4, XV_RAW },
	{ 0x080C30F4, 0x080C30FC, XV_POOL },
	{ 0x080C310A, 0x080C310C, XV_RAW },
	{ 0x080C310C, 0x080C3110, XV_POOL },
	{ 0x080C3110, 0x080C3124, XV_TABLE },
	{ 0x080C31A2, 0x080C31A4, XV_RAW },
	{ 0x080C31A4, 0x080C31A8, XV_POOL },
	{ 0x080C31A8, 0x080C31C8, XV_RAW },
	{ 0x080C3268, 0x080C326C, XV_POOL },
	{ 0x080C3310, 0x080C3318, XV_POOL },
	{ 0x080E5B36, 0x080E5B38, XV_RAW },
	{ 0x080E5B38, 0x080E5B3C, XV_POOL },
	{ 0x080E5B3C, 0x080E5B48, XV_TABLE },
	{ 0x080E5B9A, 0x080E5B9C, XV_RAW },
	{ 0x080E5B9C, 0x080E5BA0, XV_POOL },
	{ 0x080E5BA0, 0x080E5BAC, XV_TABLE },
};
static const XvPair chaosl_calls[] = {
	{ 0x080186F0, 0x0801BBF4 },   /* map:bytes, SAME */
	{ 0x080DFFD2, 0x080E1932 },   /* project:cangard, SAME */
	{ 0x080C39BE, 0x080C5F20 },   /* search, by place, SAME */
	{ 0x0800325C, 0x08003458 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0810567C, 0x0810AA2A },   /* project:handi, SAME */
	{ 0x08012C1E, 0x08015E46 },   /* map:bytes, SAME */
	{ 0x080029B8, 0x08E00C00 },   /* a stub, STUB */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800C676, 0x0800E276 },   /* project:cangard, SAME */
	{ 0x0800C69C, 0x0800E29C },   /* project:cangard, SAME */
	{ 0x08002650, 0x080026E4 },   /* project:cangard, SAME */
	{ 0x08002DF4, 0x08002F90 },   /* project:cangard, SAME */
	{ 0x08002C10, 0x08002DA4 },   /* project:cangard, SAME */
	{ 0x08002610, 0x080026A4 },   /* project:cangard, SAME */
	{ 0x08002CA8, 0x08002E3C },   /* map:bytes, SAME */
	{ 0x08002E22, 0x08002FBE },   /* map:bytes, SAME */
	{ 0x08002BEC, 0x08002D80 },   /* project:cangard, SAME */
	{ 0x0800C88E, 0x0800E456 },   /* project:cangard, SAME */
	{ 0x08002DC0, 0x08002F5C },   /* project:cangard, SAME */
	{ 0x08002D34, 0x08002ED0 },   /* map:bytes, SAME */
	{ BN5_SPAWN_1, XV_SPAWN_1 },   /* the dispatch's spawner */
	{ BN5_SPAWN_3, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08002630, 0x080026C4 },   /* map:calls+bytes, SAME */
	{ 0x08002D5A, 0x08002EF6 },   /* map:bytes, SAME */
	{ 0x08002AE6, 0x08002C7A },   /* map:calls+bytes, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
};
static const XvPair chaosl_words[] = {
	{ 0x0800325D, 0x08003459 },
};
static const XvImm chaosl_imms[] = {
	{ 0x080C31D4, THUMB_MOVS, 2, 0, 0x1C, 0xF9 },   /* its sprite: list 5 0x1c in BN5, 0xf9 in BN6 (BN5's copied there) */
	{ 0x080C3206, THUMB_MOVS, 2, 0, 0x13, 0x33 },   /* BN5's Navi 19's battle sprite: list 2 0x13 in BN5, 0x33 in BN6 (the Navis') */
	{ 0x080E5B4E, THUMB_MOVS, 2, 0, 0x14, 0x35 },   /* BN5's Navi 20's battle sprite: list 2 0x14 in BN5, 0x35 in BN6 (the Navis') */
};
static const XvSprite chaosl_sprites[] = {
	{ 5, 0x1C, 5, 0xF9, XC_ART + 0x4E800, 0x2000 },
};
static const XvType chaosl_types[] = { { 1, 0x51, XV_TYPE_MOVED }, { 1, 0x57, XV_TYPE_SHARED }, { 3, 0x82, XV_TYPE_SHARED }, { 4, 0x47, XV_TYPE_MOVED }, { 4, 0x4B, XV_TYPE_SHARED } };

#define CHAOSL_CODE { .name = "ChaosL (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = chaosl_blocks, .nblocks = (int)(sizeof chaosl_blocks / sizeof *chaosl_blocks), \
	.data = chaosl_data, .ndata = (int)(sizeof chaosl_data / sizeof *chaosl_data), \
	.calls = chaosl_calls, .ncalls = (int)(sizeof chaosl_calls / sizeof *chaosl_calls), \
	.words = chaosl_words, .nwords = (int)(sizeof chaosl_words / sizeof *chaosl_words), \
	.imms = chaosl_imms, .nimms = (int)(sizeof chaosl_imms / sizeof *chaosl_imms), \
	.sprites = chaosl_sprites, .nsprites = (int)(sizeof chaosl_sprites / sizeof *chaosl_sprites), \
	.types = chaosl_types, .ntypes = (int)(sizeof chaosl_types / sizeof *chaosl_types) }
/* ---- GunDelEX: BN5's attack 0x2f (080EDDA1) as BN6's 0x7f ---- */

static const XvBlock gundelex_blocks[] = {
	{ 0x080E5CB8, 0x080E5CD8, XC_CODE + 0x11A00, 0x4236A9FBu },
	{ 0x080E5D2C, 0x080E5DC4, XC_CODE + 0x11A20, 0x7F1E2EAAu },
	{ 0x080EDDA0, 0x080EDF8C, XC_CODE + 0x11AC0, 0x17C17095u },
};
static const XvData gundelex_data[] = {
	{ 0x080E5CC6, 0x080E5CC8, XV_RAW },
	{ 0x080E5CC8, 0x080E5CCC, XV_POOL },
	{ 0x080E5CCC, 0x080E5CD8, XV_TABLE },
	{ 0x080EDDC0, 0x080EDDC8, XV_POOL },
	{ 0x080EDDC8, 0x080EDDD4, XV_TABLE },
	{ 0x080EDE92, 0x080EDE94, XV_RAW },
	{ 0x080EDE94, 0x080EDEA0, XV_POOL },
	{ 0x080EDEA0, 0x080EDEB0, XV_RAW },
	{ 0x080EDEB0, 0x080EDEB4, XV_RAW },
	{ 0x080EDF7E, 0x080EDF80, XV_RAW },
	{ 0x080EDF80, 0x080EDF8C, XV_POOL },
};
static const XvPair gundelex_calls[] = {
	{ 0x08008A78, 0x0800A098 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800C6C0, 0x0800E2C0 },   /* map:calls+bytes, SAME */
	{ 0x080186A8, 0x0801BBAC },   /* project:cangard, SAME */
	{ BN5_SPAWN_4, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x0800DD5E, 0x0800FFFE },   /* map:calls+bytes, SAME */
	{ 0x0800E2C2, 0x0801056A },   /* map:calls, DIFF (audited) */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x0800DB3C, 0x0800FDB6 },   /* map:calls+bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0800E0B0, 0x0801032C },   /* map:bytes, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x08008B6E, 0x0800A18E },   /* project:cangard, SAME */
	{ 0x080C4E72, 0x080C6BDA },   /* map:bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x080E5DC4, 0x080E707E },   /* search, by place, SAME */
};
static const XvPair gundelex_words[] = {
	{ 0x0800325D, 0x08003459 },
	{ 0x080E5CD9, 0x080E6F8D },
	{ 0x080EDF8D, 0x080EEFB9 },
};
static const XvType gundelex_types[] = { { 1, 0x05, XV_TYPE_SHARED }, { 4, 0x48, XV_TYPE_MOVED } };

#define GUNDELEX_CODE { .name = "GunDelEX (BN5's)", .game = XROM_BN5_DS_US, \
	.blocks = gundelex_blocks, .nblocks = (int)(sizeof gundelex_blocks / sizeof *gundelex_blocks), \
	.data = gundelex_data, .ndata = (int)(sizeof gundelex_data / sizeof *gundelex_data), \
	.calls = gundelex_calls, .ncalls = (int)(sizeof gundelex_calls / sizeof *gundelex_calls), \
	.words = gundelex_words, .nwords = (int)(sizeof gundelex_words / sizeof *gundelex_words), \
	.types = gundelex_types, .ntypes = (int)(sizeof gundelex_types / sizeof *gundelex_types) }
const XChipUnit xchips_bn5[] = {
	{ XCHIP_HELPER, 0x00, 0x00, 0x080EBB97, XC_HOMES + 0x0, BUSTERARM_CODE, NULL, 0, 0x00 },
	{ XCHIP_HELPER, 0x00, 0x00, 0x080D3287, XC_HOMES + 0x400, SHAKE_CODE, NULL, 0, 0x00 },
	{ XCHIP_HELPER, 0x00, 0x00, 0x0800EA19, XC_HOMES + 0x800, POWERCUSTSWRD_CODE, NULL, 0, 0x00 },
	{ XCHIP_HELPER, 0x00, 0x00, 0x0800EB07, XC_HOMES + 0xC00, POWERCUSVOLT_CODE, NULL, 0, 0x00 },
	{ XCHIP_HELPER, 0x00, 0x00, 0x0800E8D7, XC_HOMES + 0x1000, POWERSP_CODE, NULL, 0, 0x00 },
	{ XCHIP_HELPER, 0x00, 0x00, 0x0800E9A9, XC_HOMES + 0x1400, POWERDS_CODE, NULL, 0, 0x00 },
	{ XCHIP_HELPER, 0x00, 0x00, 0x0800E983, XC_HOMES + 0x1800, POWERDJANGOSP_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x1B, 0x6B, 0x080EC885, XC_HOMES + 0x1C00, CRAKOUT_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x58, 0xA8, 0x080F0223, XC_HOMES + 0x2000, HOTBODY_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x13, 0x3D, 0x080E4629, XC_HOMES + 0x2400, JEALOUSY_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x15, 0x3F, 0x080E493D, XC_HOMES + 0x2800, NRTHWIND_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x06, 0x30, 0x080E2F85, XC_HOMES + 0x2C00, METAGEL_CODE, metagel_songs, (int)(sizeof metagel_songs / sizeof *metagel_songs), 0x00 },
	{ XCHIP_SUPPORT, 0x08, 0x32, 0x080E3229, XC_HOMES + 0x3000, BLINDER_CODE, blinder_songs, (int)(sizeof blinder_songs / sizeof *blinder_songs), 0x00 },
	{ XCHIP_ATTACK, 0x55, 0xA5, 0x080EFD19, XC_HOMES + 0x3400, SKULLY_CODE, skully_songs, (int)(sizeof skully_songs / sizeof *skully_songs), 0x00 },
	{ XCHIP_ATTACK, 0x4F, 0x9F, 0x080EF579, XC_HOMES + 0x3800, DRILARM_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x3D, 0x67, 0x080E91EF, XC_HOMES + 0x3C00, RAINYDAY_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x28, 0x78, 0x080ED36F, XC_HOMES + 0x4000, WOODNOS_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x48, 0x98, 0x080EF1DD, XC_HOMES + 0x4400, CACTBAL_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x51, 0xA1, 0x080EF733, XC_HOMES + 0x4800, SPSHAKE_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x52, 0xA2, 0x080EF7CB, XC_HOMES + 0x4C00, PULSAR_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x4E, 0x9E, 0x080EF441, XC_HOMES + 0x5000, MRKCAN_CODE, mrkcan_songs, (int)(sizeof mrkcan_songs / sizeof *mrkcan_songs), 0x00 },
	{ XCHIP_ATTACK, 0x1C, 0x6C, 0x080EC91B, XC_HOMES + 0x5400, SIDEBUB_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x47, 0x97, 0x080EF119, XC_HOMES + 0x5800, AQWHIRL_CODE, aqwhirl_songs, (int)(sizeof aqwhirl_songs / sizeof *aqwhirl_songs), 0x00 },
	{ XCHIP_ATTACK, 0x34, 0x84, 0x080EE113, XC_HOMES + 0x5C00, ZSAVER_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x54, 0xA4, 0x080EFA73, XC_HOMES + 0x6000, KATANA_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x23, 0x73, 0x080ECF35, XC_HOMES + 0x6400, ELCREEL_CODE, elcreel_songs, (int)(sizeof elcreel_songs / sizeof *elcreel_songs), 0x00 },
	{ XCHIP_SUPPORT, 0x3A, 0x64, 0x080E816F, XC_HOMES + 0x6800, BOYBOMB_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x1F, 0x6F, 0x080ECBCF, XC_HOMES + 0x6C00, GUARD_CODE, guard_songs, (int)(sizeof guard_songs / sizeof *guard_songs), 0x00 },
	{ XCHIP_ATTACK, 0x53, 0xA3, 0x080EF873, XC_HOMES + 0x7000, MOONBLD_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x27, 0x77, 0x080ED28B, XC_HOMES + 0x7400, CUSVOLT_CODE, cusvolt_songs, (int)(sizeof cusvolt_songs / sizeof *cusvolt_songs), 0x00 },
	{ XCHIP_ATTACK, 0x13, 0x63, 0x080EBDC7, XC_HOMES + 0x7800, CUSTSWRD_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x0C, 0x36, 0x080E380B, XC_HOMES + 0x7C00, ANTI_CODE, anti_songs, (int)(sizeof anti_songs / sizeof *anti_songs), 0x00 },
	{ XCHIP_ATTACK, 0x49, 0x99, 0x080EF271, XC_HOMES + 0x8000, REACTION49_CODE, reaction49_songs, (int)(sizeof reaction49_songs / sizeof *reaction49_songs), 0x00 },
	{ XCHIP_ATTACK, 0x29, 0x79, 0x080ED411, XC_HOMES + 0x8400, SLASHER_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x56, 0xA6, 0x080EFDB9, XC_HOMES + 0x8800, ELEMRAGE_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x12, 0x62, 0x080EBC91, XC_HOMES + 0x8C00, BOMBS_CODE, bombs_songs, (int)(sizeof bombs_songs / sizeof *bombs_songs), 0x00 },
	{ XCHIP_ATTACK, 0x1A, 0x6A, 0x080EC7DF, XC_HOMES + 0x9000, MISC_CODE, misc_songs, (int)(sizeof misc_songs / sizeof *misc_songs), 0x00 },
	{ XCHIP_ATTACK, 0x19, 0x69, 0x080EC6B9, XC_HOMES + 0x9400, VULCAN_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x25, 0x75, 0x080ED093, XC_HOMES + 0x9800, SPREADS_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x2A, 0x54, 0x080E75DD, XC_HOMES + 0x9C00, DARKCIRC_CODE, darkcirc_songs, (int)(sizeof darkcirc_songs / sizeof *darkcirc_songs), 0x00 },
	{ XCHIP_SUPPORT, 0x1B, 0x45, 0x080E5F31, XC_HOMES + 0xA000, DRKSONIC_CODE, drksonic_songs, (int)(sizeof drksonic_songs / sizeof *drksonic_songs), 0x00 },
	{ XCHIP_NAVI, 0x00, 0x1D, 0x080BB629, XC_HOMES + 0xA400, NUMBRMAN_CODE, NULL, 0, 0x04 },
	{ XCHIP_NAVI, 0x05, 0x22, 0x080B9F4D, XC_HOMES + 0xA800, KNIGHTMAN_CODE, knightman_songs, (int)(sizeof knightman_songs / sizeof *knightman_songs), 0x10 },
	{ XCHIP_NAVI, 0x0A, 0x27, 0x080BA5F1, XC_HOMES + 0xAC00, COLONEL_CODE, NULL, 0, 0x01 },
	{ XCHIP_NAVI, 0x0B, 0x28, 0x080BA343, XC_HOMES + 0xB000, SHADOWMAN_CODE, shadowman_songs, (int)(sizeof shadowman_songs / sizeof *shadowman_songs), 0x02 },
	{ XCHIP_NAVI, 0x0C, 0x29, 0x080BC199, XC_HOMES + 0xB400, TOMAHAWKMAN_CODE, NULL, 0, 0x08 },
	{ XCHIP_NAVI, 0x0D, 0x2A, 0x080BC9EF, XC_HOMES + 0xB800, TOADMAN_CODE, toadman_songs, (int)(sizeof toadman_songs / sizeof *toadman_songs), 0x20 },
	{ XCHIP_SUPPORT, 0x20, 0x4A, 0x080E6AB5, XC_HOMES + 0xBC00, BLAKWING_CODE, NULL, 0, 0x00 },
	{ XCHIP_ATTACK, 0x22, 0x72, 0x080ECE2F, XC_HOMES + 0xC000, TORNADO_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x23, 0x4D, 0x080E6F61, XC_HOMES + 0xC400, HOLYDREM_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x31, 0x5B, 0x080E8DC3, XC_HOMES + 0xC800, POLTRGST_CODE, NULL, 0, 0x00 },
	{ XCHIP_SUPPORT, 0x3B, 0x65, 0x080E2421, XC_HOMES + 0xCC00, DARKINVS_CODE, NULL, 0, 0x00 },
	{ XCHIP_NAVI, 0x01, 0x1E, 0x080BD371, XC_HOMES + 0xD000, SHADEMAN_CODE, NULL, 0, 0x80 },
	{ XCHIP_NAVI, 0x0E, 0x2B, 0x080BC39F, XC_HOMES + 0xD400, BLIZZARDMAN_CODE, NULL, 0, 0x100 },
	{ XCHIP_NAVI, 0x12, 0x2F, 0x080BE23D, XC_HOMES + 0xD800, GRIDMAN_CODE, gridman_songs, (int)(sizeof gridman_songs / sizeof *gridman_songs), 0x40000 },
	{ XCHIP_NAVI, 0x0F, 0x2C, 0x080BC58F, XC_HOMES + 0xDC00, CLOUDMAN_CODE, cloudman_songs, (int)(sizeof cloudman_songs / sizeof *cloudman_songs), 0x00 },
	{ XCHIP_NAVI, 0x11, 0x2E, 0x080BDE89, XC_HOMES + 0xE000, LARKMAN_CODE, NULL, 0, 0x20000 },
	{ XCHIP_NAVI, 0x13, 0x30, 0x080BF605, XC_HOMES + 0xE400, DJANGO_CODE, NULL, 0, 0x00 },
	{ XCHIP_NAVI, 0x10, 0x2D, 0x080BDC5F, XC_HOMES + 0xE800, COSMOMAN_CODE, cosmoman_songs, (int)(sizeof cosmoman_songs / sizeof *cosmoman_songs), 0x400 },
	{ XCHIP_NAVI, 0x14, 0x31, 0x080BD7EB, XC_HOMES + 0xEC00, BIGNOISE_CODE, NULL, 0, 0x80 },
	{ XCHIP_NAVI, 0x16, 0x33, 0x080BFB33, XC_HOMES + 0xF000, CSMOPRIS_CODE, NULL, 0, 0x400 },
	{ XCHIP_NAVI, 0x17, 0x34, 0x080BDEB3, XC_HOMES + 0xF400, WILDBIRD_CODE, NULL, 0, 0x00 },
	{ XCHIP_NAVI, 0x18, 0x35, 0x080BF8D5, XC_HOMES + 0xF800, FOOTBALL_CODE, NULL, 0, 0x40000 },
	{ XCHIP_SUPPORT, 0x2F, 0x59, 0x080E8995, XC_HOMES + 0xFC00, PILEDRVR_CODE, piledrvr_songs, (int)(sizeof piledrvr_songs / sizeof *piledrvr_songs), 0x00 },
	{ XCHIP_NAVI, 0x06, 0x23, 0x080BAF49, XC_HOMES + 0x10000, GYROMAN_CODE, gyroman_songs, (int)(sizeof gyroman_songs / sizeof *gyroman_songs), 0x1000 },
	{ XCHIP_NAVI, 0x07, 0x24, 0x080BB40D, XC_HOMES + 0x10400, NAPALMMAN_CODE, NULL, 0, 0x4000 },
	{ XCHIP_NAVI, 0x02, 0x1F, 0x080C1541, XC_HOMES + 0x10800, SEARCHMAN_CODE, searchman_songs, (int)(sizeof searchman_songs / sizeof *searchman_songs), 0x2000 },
	{ XCHIP_NAVI, 0x08, 0x25, 0x080BB1A3, XC_HOMES + 0x10C00, MAGNETMAN_CODE, magnetman_songs, (int)(sizeof magnetman_songs / sizeof *magnetman_songs), 0x8000 },
	{ XCHIP_NAVI, 0x09, 0x26, 0x080BBD45, XC_HOMES + 0x11000, MEDDY_CODE, NULL, 0, 0x10000 },
	{ XCHIP_NAVI, 0x03, 0x20, 0x080C1AE9, XC_HOMES + 0x11400, PROTOMAN_CODE, NULL, 0, 0x800 },
	{ XCHIP_SUPPORT, 0x3E, 0x68, 0x080E972B, XC_HOMES + 0x11800, OMEGARKT_CODE, NULL, 0, 0x00 },
	{ XCHIP_NAVI, 0x15, 0x32, 0x080BE53F, XC_HOMES + 0x11C00, LEADERR_CODE, NULL, 0, 0x801 },
	{ XCHIP_NAVI, 0x1D, 0x3A, 0x080C3367, XC_HOMES + 0x12000, CHAOSL_CODE, NULL, 0, 0x280000 },
	{ XCHIP_ATTACK, 0x2F, 0x7F, 0x080EDDA1, XC_HOMES + 0x12400, GUNDELEX_CODE, NULL, 0, 0x00 },
};
const int xchips_bn5_count = (int)(sizeof xchips_bn5 / sizeof *xchips_bn5);

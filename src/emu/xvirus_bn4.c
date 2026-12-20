/* xvirus_bn4.c: BN4 Red Sun's virus families' recipes, written by tools/xrecipe_bn4.py from BN4's and BN6's ROMs
 * (python3 tools/xrecipe_bn4.py; --check says whether this is what it writes). Do not edit: change the generator (or
 * tools/bn4_twins.py, its pairs and their audits) and write it again. Numbers alone (docs/multirom/families.md): addresses
 * in BN4 Red Sun (USA) and BN6 Cybeast Gregar (USA), counts and CRC32s. The families here are the generator's whole ones
 * (no decision open; its interims named over each), installed wherever BN4's ROM is read, as the nets' visitors
 * (docs/multirom/bn4.md); what stays open is in its report (.build/xrecipe/bn4_report.md). First, BN6's own types copied for
 * them with a number BN4's (tools/xrecipe_bn4_copy.py; xvirus_bn4_copy.h installs them before the families). */
#include "xvirus_bn4.h"

#include "bn4.h"
#include "bn6.h"
#include "rom.h"
#include "xchips_bn4.h"

#define OWN(a) { (a), true, 0 }
#define BN6(a) { (a), false, 0 }
#define ENTERED(a) { (a), true, 0, true }
#define COLLISION(a) { (a), true, 0, true, true }

/* ---- BN6's third-kind 0x2a copied for BN4's families (bn4_twins.COPIED6; docs/rom/bn4.md, The thunder's copy): run as the dispatch's 0x2a, its own number (no BN5 track names it) ---- */
static const XvBlock bn6copy_blocks[] = {
	{ 0x080CAC3C, 0x080CAF10, XV_CODE + 0x14000, 0xE83405D1u },
};
static const XvData bn6copy_data[] = {
	{ 0x080CAC4E, 0x080CAC50, XV_RAW },
	{ 0x080CAC50, 0x080CAC54, XV_POOL },
	{ 0x080CAC54, 0x080CAC60, XV_TABLE },
	{ 0x080CAD6E, 0x080CAD70, XV_RAW },
	{ 0x080CAD70, 0x080CAD74, XV_POOL },
	{ 0x080CAD74, 0x080CAD78, XV_TABLE },
	{ 0x080CAD78, 0x080CAD7C, XV_POOL },
	{ 0x080CAE4A, 0x080CAE4C, XV_RAW },
	{ 0x080CAE4C, 0x080CAE5C, XV_POOL },
	{ 0x080CAECC, 0x080CAED4, XV_POOL },
	{ 0x080CAED4, 0x080CAF10, XV_RAW },
};
static const XvPair bn6copy_calls[] = {
	{ 0x080005CC, 0x080005CC },   /* BN6's own */
	{ 0x080026A4, 0x080026A4 },   /* BN6's own */
	{ 0x080026E4, 0x080026E4 },   /* BN6's own */
	{ 0x08002D80, 0x08002D80 },   /* BN6's own */
	{ 0x08002DA4, 0x08002DA4 },   /* BN6's own */
	{ 0x08002DEA, 0x08002DEA },   /* BN6's own */
	{ 0x08002F5C, 0x08002F5C },   /* BN6's own */
	{ 0x08002F90, 0x08002F90 },   /* BN6's own */
	{ 0x08003358, XV_SPAWN_3 },   /* BN6's spawner: the dispatch's */
	{ 0x08003458, 0x08003458 },   /* BN6's own */
	{ 0x0800A18E, 0x0800A18E },   /* BN6's own */
	{ 0x0800C8F8, 0x0800C8F8 },   /* BN6's own */
	{ 0x0800CC66, 0x0800CC66 },   /* BN6's own */
	{ 0x0800CCBE, 0x0800CCBE },   /* BN6's own */
	{ 0x0800E29C, 0x0800E29C },   /* BN6's own */
	{ 0x0800E2AC, 0x0800E2AC },   /* BN6's own */
	{ 0x0800E2CA, 0x0800E2CA },   /* BN6's own */
	{ 0x0800E456, 0x0800E456 },   /* BN6's own */
	{ 0x08016C8A, 0x08016C8A },   /* BN6's own */
	{ 0x08019892, 0x08019892 },   /* BN6's own */
	{ 0x08019FB4, 0x08019FB4 },   /* BN6's own */
	{ 0x0801A00E, 0x0801A00E },   /* BN6's own */
	{ 0x0801A018, 0x0801A018 },   /* BN6's own */
	{ 0x0801A04C, 0x0801A04C },   /* BN6's own */
	{ 0x0801A074, 0x0801A074 },   /* BN6's own */
	{ 0x0801A0D4, 0x0801A0D4 },   /* BN6's own */
	{ 0x0801A140, 0x0801A140 },   /* BN6's own */
	{ 0x0801A258, 0x0801A258 },   /* BN6's own */
	{ 0x0801A4D0, 0x0801A4D0 },   /* BN6's own */
	{ 0x0801BBAC, 0x0801BBAC },   /* BN6's own */
};
static const XvImm bn6copy_imms[] = {
	{ 0x080CACD6, THUMB_MOVS, 3, 0, 0x1, 0x0 },   /* its collision set up (0x08019FB4) with r3 0, as BN4's init (0x080D208C) passes, where BN6's passes 1 */
};
static const XvNumber bn6copy_numbers[] = {
	{ 0x080CAECC, 0x04000000, 0x04000000 },   /* a mask of BN6's own code, kept */
	{ 0x080CAED0, 0x08000000, 0x08000000 },   /* a mask of BN6's own code, kept */
};
static const XvType bn6copy_types[] = {
	{ 3, 0x2A, XV_TYPE_MOVED, 0x2A },   /* BN6's third-kind 0x2a, copied, the dispatch's 0x2a */
};
const XVirusFamily xvirus_bn4_bn6copy = {
	.name = "BN6's third-kind 0x2a for BN4's families",
	.game = XV_GAME_BN6,
	.blocks = bn6copy_blocks, .nblocks = (int)(sizeof bn6copy_blocks / sizeof *bn6copy_blocks),
	.data = bn6copy_data, .ndata = (int)(sizeof bn6copy_data / sizeof *bn6copy_data),
	.calls = bn6copy_calls, .ncalls = (int)(sizeof bn6copy_calls / sizeof *bn6copy_calls),
	.imms = bn6copy_imms, .nimms = (int)(sizeof bn6copy_imms / sizeof *bn6copy_imms),
	.numbers = bn6copy_numbers, .nnumbers = (int)(sizeof bn6copy_numbers / sizeof *bn6copy_numbers),
	.types = bn6copy_types, .ntypes = (int)(sizeof bn6copy_types / sizeof *bn6copy_types),
};
const uint32_t xvirus_bn4_bn6copy_veneers = XV_CODE + 0x142D4;
const int xvirus_bn4_bn6copy_nveneers = 30;

/* ---- BN4's Billy (its type 0x13 there, its enemy ids 13-18), as AI 64 with ids 0x2c0-0x2c5 ---- */

static const XvBlock billy_blocks[] = {
	{ 0x080B94E4, 0x080B999C, XV_CODE + 0x14440, 0xBBE06B34u },
	{ 0x0800AD2A, 0x0800B12C, XV_CODE + 0x14902, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x14D12, 0x7631C49Cu },
	{ 0x080B52E4, 0x080B52EC, XV_CODE + 0x14D80, 0xF6607FB0u },
	{ 0x080B54D0, 0x080B54F4, XV_CODE + 0x14D90, 0xB6A58CE9u },
};
static const XvData billy_data[] = {
	{ 0x080B94E4, 0x080B94F6, XV_ZERO },
	{ 0x080B94F6, 0x080B94F8, XV_RAW },
	{ 0x080B94F8, 0x080B9562, XV_ZERO },
	{ 0x080B9562, 0x080B9564, XV_RAW },
	{ 0x080B9564, 0x080B957A, XV_ZERO },
	{ 0x080B957A, 0x080B957C, XV_RAW },
	{ 0x080B957C, 0x080B95A8, XV_ZERO },
	{ 0x080B95CA, 0x080B95CC, XV_RAW },
	{ 0x080B95CC, 0x080B95D0, XV_POOL },
	{ 0x080B95D0, 0x080B95DC, XV_TABLE },
	{ 0x080B95EA, 0x080B95EC, XV_RAW },
	{ 0x080B95EC, 0x080B95F0, XV_POOL },
	{ 0x080B95F0, 0x080B95F8, XV_TABLE },
	{ 0x080B96B2, 0x080B96B4, XV_RAW },
	{ 0x080B96B4, 0x080B96B8, XV_POOL },
	{ 0x080B96B8, 0x080B96C4, XV_RAW },
	{ 0x080B96C4, 0x080B96C8, XV_POOL },
	{ 0x080B96C8, 0x080B96D8, XV_RAW },
	{ 0x080B96D8, 0x080B96DC, XV_POOL },
	{ 0x080B9796, 0x080B9798, XV_RAW },
	{ 0x080B9798, 0x080B979C, XV_POOL },
	{ 0x080B97BE, 0x080B97C0, XV_RAW },
	{ 0x080B97C0, 0x080B97C4, XV_POOL },
	{ 0x080B97C4, 0x080B97D4, XV_TABLE },
	{ 0x080B9884, 0x080B9888, XV_POOL },
	{ 0x080B9888, 0x080B988E, XV_RAW },
	{ 0x080B98B4, 0x080B98B8, XV_POOL },
	{ 0x080B98B8, 0x080B98C4, XV_TABLE },
	{ 0x080B9950, 0x080B9954, XV_POOL },
	{ 0x080B9954, 0x080B995C, XV_RAW },
	{ 0x080B995C, 0x080B9960, XV_POOL },
	{ 0x080B9960, 0x080B9968, XV_RAW },
	{ 0x080B9968, 0x080B996C, XV_POOL },
	{ 0x080B996C, 0x080B9984, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair billy_calls[] = {
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007BE4, 0x0800A704 },   /* project:research, SAME */
	{ 0x08007C20, 0x0800A754 },   /* project:research, SAME */
	{ 0x080090B8, 0x0800BF16 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080BE634, 0x0810A952 },   /* project:billy, DIFF (audited) */
	{ 0x080D2156, XV_CODE + 0x14180 },   /* BN6's 080CADBC as copied for BN4's families: its third-kind 0x2a run as the dispatch's 0x2a (bn4_twins.COPIED6; project:billy, DIFF, audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E514E, 0x0810A952 },   /* project:billy, DIFF (audited) */
};
static const XvImm billy_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080B9600, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B9650, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B967A, THUMB_CMP, 2, 0, 0x9, 0xB },   /* another of its family's (its NameID range's) CurAction 9 compared */
	{ 0x080B968E, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B9730, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B97A6, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B97FE, THUMB_MOVS, 4, 0, 0x16, 0x91 },   /* its effect: 0x16 in BN4, 0x91 in BN6 (moved) */
	{ 0x080B9816, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B984A, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080B989C, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B9992, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
};
static const XvRange billy_ranges[] = {
	{ 0x080B966C, 0x2C0, 0x2C5 },   /* BN4's ids 0xd-0x12, its own */
};
static const XvRef billy_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080B95A9), OWN(0x080B979D), OWN(0x080B97B1), OWN(0x080B98A7),
};
static const XvSprite billy_sprites[] = {
	{ 1, 0x03, 1, 0xC0, XV_ART + 0x60000, 0x3000 },
	{ 5, 0x0D, 5, 0x98, XV_ART + 0x63000, 0x2300 },
};
static const XvId billy_effects[] = { { 0x15, 0x90 }, { 0x16, 0x91 } };

static const XVirusFamily bn4_billy = {
	.name = "Billy (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x13,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 64,
	.first_id = XV_FIRST_ID + 0xC0,
	.home = XV_HOMES + 0x10000,
	.blocks = billy_blocks, .nblocks = (int)(sizeof billy_blocks / sizeof *billy_blocks),
	.data = billy_data, .ndata = (int)(sizeof billy_data / sizeof *billy_data),
	.calls = billy_calls, .ncalls = (int)(sizeof billy_calls / sizeof *billy_calls),
	.imms = billy_imms, .nimms = (int)(sizeof billy_imms / sizeof *billy_imms),
	.ranges = billy_ranges, .nranges = (int)(sizeof billy_ranges / sizeof *billy_ranges),
	.states = billy_states, .nstates = (int)(sizeof billy_states / sizeof *billy_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x08011924, .struct2 = 0x08011924,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 2, .flags = 0x08 },
	.sprites = billy_sprites, .nsprites = (int)(sizeof billy_sprites / sizeof *billy_sprites),
	.effects = billy_effects, .neffects = (int)(sizeof billy_effects / sizeof *billy_effects),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Spikey (its type 0x17 there, its enemy ids 25-30), as AI 65 with ids 0x2c6-0x2cb ---- */

static const XvBlock spikey_blocks[] = {
	{ 0x080BA404, 0x080BA7F4, XV_CODE + 0x14DC0, 0x7BA719BAu },
	{ 0x080D2DE8, 0x080D2FDC, XV_CODE + 0x151B0, 0x6EDE0007u },
	{ 0x0800AD2A, 0x0800B12C, XV_CODE + 0x153B2, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x157C2, 0x7631C49Cu },
	{ 0x080B552A, 0x080B5594, XV_CODE + 0x15832, 0x29597AFDu },
	{ 0x080B56A4, 0x080B56E4, XV_CODE + 0x158A0, 0x67EEC233u },
};
static const XvData spikey_data[] = {
	{ 0x080BA404, 0x080BA416, XV_ZERO },
	{ 0x080BA416, 0x080BA418, XV_RAW },
	{ 0x080BA418, 0x080BA48A, XV_ZERO },
	{ 0x080BA4A0, 0x080BA4CC, XV_ZERO },
	{ 0x080BA4DE, 0x080BA4E0, XV_RAW },
	{ 0x080BA4E0, 0x080BA4E4, XV_POOL },
	{ 0x080BA4E4, 0x080BA4E8, XV_TABLE },
	{ 0x080BA4F6, 0x080BA4F8, XV_RAW },
	{ 0x080BA4F8, 0x080BA4FC, XV_POOL },
	{ 0x080BA4FC, 0x080BA500, XV_TABLE },
	{ 0x080BA5B6, 0x080BA5B8, XV_RAW },
	{ 0x080BA5B8, 0x080BA5BC, XV_POOL },
	{ 0x080BA61C, 0x080BA624, XV_POOL },
	{ 0x080BA646, 0x080BA648, XV_RAW },
	{ 0x080BA648, 0x080BA64C, XV_POOL },
	{ 0x080BA64C, 0x080BA65C, XV_TABLE },
	{ 0x080BA718, 0x080BA71C, XV_POOL },
	{ 0x080BA71C, 0x080BA728, XV_POOL },
	{ 0x080BA728, 0x080BA73A, XV_RAW },
	{ 0x080BA75C, 0x080BA760, XV_POOL },
	{ 0x080BA760, 0x080BA770, XV_TABLE },
	{ 0x080BA7E8, 0x080BA7EC, XV_POOL },
	{ 0x080BA7EC, 0x080BA7F4, XV_RAW },
	{ 0x080D2DFA, 0x080D2DFC, XV_RAW },
	{ 0x080D2DFC, 0x080D2E00, XV_POOL },
	{ 0x080D2E00, 0x080D2E0C, XV_TABLE },
	{ 0x080D2E90, 0x080D2E94, XV_POOL },
	{ 0x080D2E94, 0x080D2EAC, XV_RAW },
	{ 0x080D2EAC, 0x080D2EB0, XV_POOL },
	{ 0x080D2EB0, 0x080D2EB6, XV_RAW },
	{ 0x080D2F34, 0x080D2F38, XV_POOL },
	{ 0x080D2F38, 0x080D2F3C, XV_TABLE },
	{ 0x080D2F3C, 0x080D2F40, XV_POOL },
	{ 0x080D2F40, 0x080D2F4C, XV_POOL },
	{ 0x080D2F4C, 0x080D2F5C, XV_RAW },
	{ 0x080D2FD4, 0x080D2FDC, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
	{ 0x080B557E, 0x080B5580, XV_ZERO },
	{ 0x080B5580, 0x080B5584, XV_POOL },
	{ 0x080B5584, 0x080B5594, XV_RAW },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
};
static const XvPair spikey_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm spikey_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080BA53A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BA5A4, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BA62E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BA68A, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BA69E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BA6BE, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BA744, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BA7DA, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D2E18, THUMB_MOVS, 2, 0, 0x13, 0xC0 },   /* its object's sprite: list 4 0x13 in BN4, list 4 0xc0 in BN6 (copied) */
	{ 0x080D2E84, THUMB_MOVS, 0, 0, 0xC4, 0x3E },   /* its sound 0xc4: BN4's copied into BN6's empty slot 0x3e, on its player 9 */
	{ 0x080D2ECA, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D2EFC, THUMB_MOVS, 4, 0, 0x2A, 0x94 },   /* its effect: 0x2a in BN4, 0x94 in BN6 (moved) */
	{ 0x080D2F24, THUMB_MOVS, 0, 0, 0xBC, 0x3F },   /* its sound 0xbc: BN4's copied into BN6's empty slot 0x3f, on its player 9 */
	{ 0x080D2F74, THUMB_MOVS, 0, 0, 0x30, 0xE0 },   /* its object's type 0x30: moved, the dispatch's 0xe0 */
	{ 0x080D2F84, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D2FA6, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D2FCC, THUMB_MOVS, 4, 0, 0x2A, 0x94 },   /* its effect: 0x2a in BN4, 0x94 in BN6 (moved) */
};
static const XvNumber spikey_numbers[] = {
	{ 0x080D2FD4, 0x0405FF01, 0x0405FF01 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4: its hit's kinds), which BN6's own attacks pass the same (eight of its pools) */
	{ 0x080D2FD8, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
};
static const XvType spikey_types[] = {
	{ 3, 0xE0, XV_TYPE_MOVED, 0x30 },   /* BN4's third-kind 0x30, moved, the dispatch's 0xe0 */
};
static const XvRef spikey_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BA4CD), OWN(0x080BA625), OWN(0x080BA639), OWN(0x080BA74F),
};
static const XvSprite spikey_sprites[] = {
	{ 1, 0x05, 1, 0xC1, XV_ART + 0x65300, 0x3000 },   /* (LZ77 in BN4) */
	{ 4, 0x13, 4, 0xC0, XV_ART + 0x68300, 0x800 },
	{ 5, 0x11, 5, 0x99, XV_ART + 0x68B00, 0x2F00 },
};
static const XvId spikey_effects[] = { { 0x13, 0x92 }, { 0x14, 0x93 }, { 0x2A, 0x94 } };
static const XvSong spikey_songs[] = {
	{ 0xBC, 0x3F, XV_ART + 0x5B000, 0x40 },   /* its sound 0xbc, BN4's song copied */
	{ 0xC4, 0x3E, XV_ART + 0x5B040, 0x40 },   /* its sound 0xc4, BN4's song copied */
};

static const XVirusFamily bn4_spikey = {
	.name = "Spikey (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x17,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 65,
	.first_id = XV_FIRST_ID + 0xC6,
	.home = XV_HOMES + 0x10800,
	.blocks = spikey_blocks, .nblocks = (int)(sizeof spikey_blocks / sizeof *spikey_blocks),
	.data = spikey_data, .ndata = (int)(sizeof spikey_data / sizeof *spikey_data),
	.calls = spikey_calls, .ncalls = (int)(sizeof spikey_calls / sizeof *spikey_calls),
	.imms = spikey_imms, .nimms = (int)(sizeof spikey_imms / sizeof *spikey_imms),
	.numbers = spikey_numbers, .nnumbers = (int)(sizeof spikey_numbers / sizeof *spikey_numbers),
	.types = spikey_types, .ntypes = (int)(sizeof spikey_types / sizeof *spikey_types),
	.states = spikey_states, .nstates = (int)(sizeof spikey_states / sizeof *spikey_states),
	.hooks = { ENTERED(0x080BA48B), BN6(BN6_FAMILY_NULLSUB), OWN(0x080BA5BD), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 3: Spikey's update past its pre-step, state and present (BN6's dispatcher runs each): its animation 2 back to 0 at its last frame */
	.struct1 = 0x080119B4, .struct2 = 0x080119B4,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = false, .palette = 1, .flags = 0x00 },
	.sprites = spikey_sprites, .nsprites = (int)(sizeof spikey_sprites / sizeof *spikey_sprites),
	.effects = spikey_effects, .neffects = (int)(sizeof spikey_effects / sizeof *spikey_effects),
	.songs = spikey_songs, .nsongs = (int)(sizeof spikey_songs / sizeof *spikey_songs),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Shrimpy (its type 0x16 there, its enemy ids 31-36), as AI 66 with ids 0x2cc-0x2d1 ---- */

static const XvBlock shrimpy_blocks[] = {
	{ 0x080BA0AC, 0x080BA404, XV_CODE + 0x158E0, 0x9599E33Fu },
	{ 0x080D2B28, 0x080D2DE8, XV_CODE + 0x15C40, 0xAAC60F82u },
	{ 0x0800AD2A, 0x0800B12C, XV_CODE + 0x15F02, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x16312, 0x7631C49Cu },
};
static const XvData shrimpy_data[] = {
	{ 0x080BA0AC, 0x080BA0BE, XV_ZERO },
	{ 0x080BA0BE, 0x080BA0C0, XV_RAW },
	{ 0x080BA0C0, 0x080BA11A, XV_ZERO },
	{ 0x080BA12E, 0x080BA13E, XV_ZERO },
	{ 0x080BA154, 0x080BA180, XV_ZERO },
	{ 0x080BA192, 0x080BA194, XV_RAW },
	{ 0x080BA194, 0x080BA198, XV_POOL },
	{ 0x080BA198, 0x080BA19C, XV_TABLE },
	{ 0x080BA1AA, 0x080BA1AC, XV_RAW },
	{ 0x080BA1AC, 0x080BA1B0, XV_POOL },
	{ 0x080BA1B0, 0x080BA1B4, XV_TABLE },
	{ 0x080BA1E2, 0x080BA1E4, XV_RAW },
	{ 0x080BA1E4, 0x080BA1E8, XV_POOL },
	{ 0x080BA1E8, 0x080BA21E, XV_RAW },
	{ 0x080BA288, 0x080BA294, XV_POOL },
	{ 0x080BA2C6, 0x080BA2C8, XV_RAW },
	{ 0x080BA2C8, 0x080BA2CC, XV_POOL },
	{ 0x080BA2CC, 0x080BA2D4, XV_TABLE },
	{ 0x080BA322, 0x080BA324, XV_RAW },
	{ 0x080BA324, 0x080BA328, XV_POOL },
	{ 0x080BA328, 0x080BA340, XV_RAW },
	{ 0x080BA340, 0x080BA344, XV_POOL },
	{ 0x080BA344, 0x080BA34A, XV_RAW },
	{ 0x080BA39E, 0x080BA3A0, XV_RAW },
	{ 0x080BA3A0, 0x080BA3A4, XV_POOL },
	{ 0x080BA3A4, 0x080BA3AC, XV_TABLE },
	{ 0x080BA3E4, 0x080BA3E8, XV_POOL },
	{ 0x080BA3E8, 0x080BA3EE, XV_RAW },
	{ 0x080BA402, 0x080BA404, XV_RAW },
	{ 0x080D2B3A, 0x080D2B3C, XV_RAW },
	{ 0x080D2B3C, 0x080D2B40, XV_POOL },
	{ 0x080D2B40, 0x080D2B4C, XV_TABLE },
	{ 0x080D2BF6, 0x080D2BF8, XV_RAW },
	{ 0x080D2BF8, 0x080D2BFC, XV_POOL },
	{ 0x080D2BFC, 0x080D2C14, XV_RAW },
	{ 0x080D2C14, 0x080D2C18, XV_POOL },
	{ 0x080D2C18, 0x080D2C1E, XV_RAW },
	{ 0x080D2C9C, 0x080D2CA0, XV_POOL },
	{ 0x080D2CA0, 0x080D2CA8, XV_TABLE },
	{ 0x080D2CA8, 0x080D2CAC, XV_POOL },
	{ 0x080D2CAC, 0x080D2CB8, XV_POOL },
	{ 0x080D2CB8, 0x080D2CC8, XV_RAW },
	{ 0x080D2D36, 0x080D2D38, XV_RAW },
	{ 0x080D2D38, 0x080D2D3C, XV_POOL },
	{ 0x080D2D3C, 0x080D2D54, XV_RAW },
	{ 0x080D2D54, 0x080D2D58, XV_POOL },
	{ 0x080D2DBE, 0x080D2DC0, XV_RAW },
	{ 0x080D2DC0, 0x080D2DC4, XV_POOL },
	{ 0x080D2DE4, 0x080D2DE8, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair shrimpy_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080BA12E, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm shrimpy_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080BA24C, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BA25A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BA29A, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BA2AE, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BA318, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BA386, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BA3F8, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D2B6E, THUMB_MOVS, 2, 0, 0xB, 0xC1 },   /* its object's sprite: list 4 0xb in BN4, list 4 0xc1 in BN6 (copied) */
	{ 0x080D2BEA, THUMB_MOVS, 0, 0, 0xC9, 0x3C },   /* its sound 0xc9: BN4's copied into BN6's empty slot 0x3c, on its player 8 */
	{ 0x080D2C32, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D2C52, THUMB_MOVS, 0, 0, 0x9F, 0x3D },   /* its sound 0x9f: BN4's copied into BN6's empty slot 0x3d, on its player 28 */
	{ 0x080D2C6A, THUMB_MOVS, 4, 0, 0x25, 0x95 },   /* its effect: 0x25 in BN4, 0x95 in BN6 (moved) */
	{ 0x080D2D24, THUMB_MOVS, 0, 0, 0xCA, 0x3B },   /* its sound 0xca: BN4's copied into BN6's empty slot 0x3b, on its player 8 */
	{ 0x080D2D5C, THUMB_MOVS, 0, 0, 0x2F, 0xE1 },   /* its object's type 0x2f: moved, the dispatch's 0xe1 */
	{ 0x080D2D6C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D2D90, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D2DB6, THUMB_MOVS, 4, 0, 0x25, 0x95 },   /* its effect: 0x25 in BN4, 0x95 in BN6 (moved) */
};
static const XvNumber shrimpy_numbers[] = {
	{ 0x080D2DC0, 0x0405FF01, 0x0405FF01 },   /* a collision region's spawn word (object_spawnCollisionRegion's r4: its hit's kinds), which BN6's own attacks pass the same (eight of its pools) */
	{ 0x080D2DE4, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
};
static const XvType shrimpy_types[] = {
	{ 3, 0xE1, XV_TYPE_MOVED, 0x2F },   /* BN4's third-kind 0x2f, moved, the dispatch's 0xe1 */
};
static const XvRef shrimpy_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BA181), OWN(0x080BA2A5), OWN(0x080BA2B9), OWN(0x080BA391),
};
static const XvSprite shrimpy_sprites[] = {
	{ 1, 0x06, 1, 0xC2, XV_ART + 0x6BA00, 0x2000 },   /* (LZ77 in BN4) */
	{ 4, 0x0B, 4, 0xC1, XV_ART + 0x6DA00, 0x1000 },
	{ 3, 0x1A, 4, 0xC2, XV_ART + 0x6EA00, 0x1100 },
};
static const XvId shrimpy_effects[] = { { 0x25, 0x95 } };
static const XvSong shrimpy_songs[] = {
	{ 0x9F, 0x3D, XV_ART + 0x5B080, 0x1CC0 },   /* its sound 0x9f, BN4's song copied */
	{ 0xC9, 0x3C, XV_ART + 0x5CD40, 0x40 },   /* its sound 0xc9, BN4's song copied */
	{ 0xCA, 0x3B, XV_ART + 0x5CD80, 0x40 },   /* its sound 0xca, BN4's song copied */
};

static const XVirusFamily bn4_shrimpy = {
	.name = "Shrimpy (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x16,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 66,
	.first_id = XV_FIRST_ID + 0xCC,
	.home = XV_HOMES + 0x11000,
	.blocks = shrimpy_blocks, .nblocks = (int)(sizeof shrimpy_blocks / sizeof *shrimpy_blocks),
	.data = shrimpy_data, .ndata = (int)(sizeof shrimpy_data / sizeof *shrimpy_data),
	.calls = shrimpy_calls, .ncalls = (int)(sizeof shrimpy_calls / sizeof *shrimpy_calls),
	.imms = shrimpy_imms, .nimms = (int)(sizeof shrimpy_imms / sizeof *shrimpy_imms),
	.numbers = shrimpy_numbers, .nnumbers = (int)(sizeof shrimpy_numbers / sizeof *shrimpy_numbers),
	.types = shrimpy_types, .ntypes = (int)(sizeof shrimpy_types / sizeof *shrimpy_types),
	.states = shrimpy_states, .nstates = (int)(sizeof shrimpy_states / sizeof *shrimpy_states),
	.hooks = { ENTERED(0x080BA13F), BN6(BN6_FAMILY_NULLSUB), ENTERED(0x080BA11B), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 3: Shrimpy's update past its pre-step, state and present (BN6's dispatcher runs each): its animation 1 back to 0 at its last frame */
	/* hook 5: Shrimpy's init past BN6's virus init's work (its sprite, its collision and its float, struct2's flag 4): its first way, up or down, at random (+7), then +8 4, as BN6's init sets it after, and its update's call (a nullsub: its tail is hook 3) */
	.struct1 = 0x080119FC, .struct2 = 0x080119FC,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x04 },
	.sprites = shrimpy_sprites, .nsprites = (int)(sizeof shrimpy_sprites / sizeof *shrimpy_sprites),
	.effects = shrimpy_effects, .neffects = (int)(sizeof shrimpy_effects / sizeof *shrimpy_effects),
	.songs = shrimpy_songs, .nsongs = (int)(sizeof shrimpy_songs / sizeof *shrimpy_songs),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Walla (its type 0x25 there, its enemy ids 103-108), as AI 67 with ids 0x2d2-0x2d7 ---- */

static const XvBlock walla_blocks[] = {
	{ 0x080BE888, 0x080BEB68, XV_CODE + 0x16380, 0xD185211Eu },
	{ 0x080D4B04, 0x080D4D30, XV_CODE + 0x16660, 0xDA54AE1Cu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x16892, 0x7631C49Cu },
	{ 0x080B52E4, 0x080B52EC, XV_CODE + 0x16900, 0xF6607FB0u },
	{ 0x080B54D0, 0x080B54F4, XV_CODE + 0x16910, 0xB6A58CE9u },
};
static const XvData walla_data[] = {
	{ 0x080BE888, 0x080BE89A, XV_ZERO },
	{ 0x080BE89A, 0x080BE89C, XV_RAW },
	{ 0x080BE89C, 0x080BE934, XV_ZERO },
	{ 0x080BE946, 0x080BE948, XV_RAW },
	{ 0x080BE948, 0x080BE94C, XV_POOL },
	{ 0x080BE94C, 0x080BE958, XV_TABLE },
	{ 0x080BE966, 0x080BE968, XV_RAW },
	{ 0x080BE968, 0x080BE96C, XV_POOL },
	{ 0x080BE96C, 0x080BE970, XV_TABLE },
	{ 0x080BE998, 0x080BE99C, XV_POOL },
	{ 0x080BEAAE, 0x080BEAB0, XV_RAW },
	{ 0x080BEAB0, 0x080BEAB8, XV_POOL },
	{ 0x080BEAC6, 0x080BEAC8, XV_RAW },
	{ 0x080BEAC8, 0x080BEACC, XV_POOL },
	{ 0x080BEACC, 0x080BEAD4, XV_TABLE },
	{ 0x080BEB3A, 0x080BEB3C, XV_RAW },
	{ 0x080BEB3C, 0x080BEB40, XV_POOL },
	{ 0x080BEB40, 0x080BEB46, XV_RAW },
	{ 0x080D4B16, 0x080D4B18, XV_RAW },
	{ 0x080D4B18, 0x080D4B1C, XV_POOL },
	{ 0x080D4B1C, 0x080D4B28, XV_TABLE },
	{ 0x080D4BC4, 0x080D4BCC, XV_POOL },
	{ 0x080D4BCC, 0x080D4BDC, XV_RAW },
	{ 0x080D4BDC, 0x080D4BE4, XV_POOL },
	{ 0x080D4C4A, 0x080D4C4C, XV_RAW },
	{ 0x080D4C4C, 0x080D4C50, XV_POOL },
	{ 0x080D4C50, 0x080D4C5C, XV_TABLE },
	{ 0x080D4CBA, 0x080D4CBC, XV_RAW },
	{ 0x080D4CBC, 0x080D4CC0, XV_POOL },
	{ 0x080D4CC0, 0x080D4CD8, XV_RAW },
	{ 0x080D4D2C, 0x080D4D30, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair walla_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007BE4, 0x0800A704 },   /* project:research, SAME */
	{ 0x08007C20, 0x0800A754 },   /* project:research, SAME */
	{ 0x080090B8, 0x0800BF16 },   /* project:research, SAME */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ABCA, 0x0810A952 },   /* project:families-2, DIFF (audited) */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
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
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080164B4, 0x0810A952 },   /* project:families-2, DIFF (audited) */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x080BE634, 0x0810A952 },   /* project:billy, DIFF (audited) */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E407A, 0x0810A952 },   /* project:families-2, DIFF (audited) */
};
static const XvImm walla_imms[] = {
	{ 0x080BE98E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BE9E4, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BEA82, THUMB_MOVS, 4, 0, 0x7, 0x96 },   /* its effect: 0x7 in BN4, 0x96 in BN6 (moved) */
	{ 0x080BEA88, THUMB_MOVS, 0, 0, 0x9A, 0x39 },   /* its sound 0x9a: BN4's copied into BN6's empty slot 0x39, on its player 8 */
	{ 0x080BEAE8, THUMB_MOVS, 0, 0, 0xB7, 0x37 },   /* its sound 0xb7: BN4's copied into BN6's empty slot 0x37, on its player 9 */
	{ 0x080BEB5E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D4B2C, THUMB_MOVS, 2, 0, 0x27, 0xC3 },   /* its object's sprite: list 4 0x27 in BN4, list 4 0xc3 in BN6 (copied) */
	{ 0x080D4C02, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D4C34, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080D4C3A, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080D4CE2, THUMB_MOVS, 0, 0, 0xA6, 0x38 },   /* its sound 0xa6: BN4's copied into BN6's empty slot 0x38, on its player 9 */
	{ 0x080D4D0A, THUMB_MOVS, 0, 0, 0x3C, 0xE2 },   /* its object's type 0x3c: moved, the dispatch's 0xe2 */
	{ 0x080D4D1A, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvNumber walla_numbers[] = {
	{ 0x080D4D2C, 0x0A800000, 0x0A800000 },   /* the flags its hits left it, tested (BN4_COLL_FROM_COLLISION): BN6's bits at FlagsFromCollision (+0x70), where the thunder's update tests the same mask, 0xFF800000, in both games */
};
static const XvPair walla_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvType walla_types[] = {
	{ 3, 0xE2, XV_TYPE_MOVED, 0x3C },   /* BN4's third-kind 0x3c, moved, the dispatch's 0xe2 */
};
static const XvRef walla_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BE935), OWN(0x080BEAB9),
};
static const XvSprite walla_sprites[] = {
	{ 1, 0x12, 1, 0xC3, XV_ART + 0x6FB00, 0x2000 },   /* (LZ77 in BN4) */
	{ 4, 0x27, 4, 0xC3, XV_ART + 0x71B00, 0x800 },
	{ 3, 0x12, 4, 0xC4, XV_ART + 0x72300, 0x1300 },
	{ 5, 0x01, 5, 0x9A, XV_ART + 0x73600, 0x1800 },
};
static const XvId walla_effects[] = { { 0x07, 0x96 }, { 0x0F, 0x97 } };
static const XvSong walla_songs[] = {
	{ 0x70, 0x3A, XV_ART + 0x5CDC0, 0x40 },   /* its sound 0x70, BN4's song copied */
	{ 0x9A, 0x39, XV_ART + 0x5CE00, 0x80 },   /* its sound 0x9a, BN4's song copied */
	{ 0xA6, 0x38, XV_ART + 0x5CE80, 0x40 },   /* its sound 0xa6, BN4's song copied */
	{ 0xB7, 0x37, XV_ART + 0x5CEC0, 0x40 },   /* its sound 0xb7, BN4's song copied */
};

static const XVirusFamily bn4_walla = {
	.name = "Walla (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x25,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 67,
	.first_id = XV_FIRST_ID + 0xD2,
	.home = XV_HOMES + 0x11800,
	.blocks = walla_blocks, .nblocks = (int)(sizeof walla_blocks / sizeof *walla_blocks),
	.data = walla_data, .ndata = (int)(sizeof walla_data / sizeof *walla_data),
	.calls = walla_calls, .ncalls = (int)(sizeof walla_calls / sizeof *walla_calls),
	.words = walla_words, .nwords = (int)(sizeof walla_words / sizeof *walla_words),
	.imms = walla_imms, .nimms = (int)(sizeof walla_imms / sizeof *walla_imms),
	.numbers = walla_numbers, .nnumbers = (int)(sizeof walla_numbers / sizeof *walla_numbers),
	.types = walla_types, .ntypes = (int)(sizeof walla_types / sizeof *walla_types),
	.states = walla_states, .nstates = (int)(sizeof walla_states / sizeof *walla_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x08011D5C, .struct2 = 0x08011D5C,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x00 },
	.sprites = walla_sprites, .nsprites = (int)(sizeof walla_sprites / sizeof *walla_sprites),
	.effects = walla_effects, .neffects = (int)(sizeof walla_effects / sizeof *walla_effects),
	.songs = walla_songs, .nsongs = (int)(sizeof walla_songs / sizeof *walla_songs),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Elmperor (its type 0x2e there, its enemy ids 109-114), as AI 68 with ids 0x2d8-0x2dd ---- */
/* interim: its panel types 8 and 0xA (its attack's, 0x080DC780: 6, 7, 8, 4, 0xA, set by BN6's object_setPanelType) and the panel flags 0x1000 and 0x200 it reads its element by (0x080C2948: 0x400, 0x800, 0x1000, 0x100, 0x200) kept as BN4's numbers: 8 is BN6's volcano (an eruption every 140 frames) by its number and its word (0x11010), which is BN5's lava's too, and which of them BN4's 8 is stays unread; 0xA is BN4's holding panel, none in BN6 (bn4_twins.PANEL4TO6), where BN6's 0xA is a conveyor and its flag 0x200 the conveyors' (0x10210): the attack's fifth panel pushes in BN6, and Elmperor standing on a conveyor reads that element. 6, 7 and 4 (grass, ice, poison) and their flags 0x400, 0x800 and 0x100 are BN6's own numbers and words (BN4_PANEL_FLAGS_OF against BN6_PANEL_FLAGS_OF), decided */
/* interim: a panel its attack changes keeps its new type: BN4 gives it 0xBE frames (+0x12) to change back, which BN6's panels count for its conveyors alone */
/* interim: its aura (the fourth kind's 0x4C, its sprite drawn again in its element's colours through BN4's tile buffer 0x02037810) not drawn: its spawn answered 0 (bn4_twins.AUDITS); its HP's return goes on */

static const XvBlock elmperor_blocks[] = {
	{ 0x080C2790, 0x080C2A9C, XV_CODE + 0x16940, 0x1AD67A9Bu },
	{ 0x080DC678, 0x080DC7AC, XV_CODE + 0x16C50, 0x10B8694Cu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x16D92, 0x7631C49Cu },
};
static const XvData elmperor_data[] = {
	{ 0x080C2790, 0x080C27A2, XV_ZERO },
	{ 0x080C27A2, 0x080C27A4, XV_RAW },
	{ 0x080C27A4, 0x080C280E, XV_ZERO },
	{ 0x080C2824, 0x080C2828, XV_POOL },
	{ 0x080C2828, 0x080C2850, XV_ZERO },
	{ 0x080C2892, 0x080C2894, XV_RAW },
	{ 0x080C2894, 0x080C2898, XV_POOL },
	{ 0x080C2898, 0x080C289E, XV_RAW },
	{ 0x080C28B0, 0x080C28B4, XV_POOL },
	{ 0x080C28B4, 0x080C28B8, XV_TABLE },
	{ 0x080C28C6, 0x080C28C8, XV_RAW },
	{ 0x080C28C8, 0x080C28CC, XV_POOL },
	{ 0x080C28CC, 0x080C28D4, XV_TABLE },
	{ 0x080C2942, 0x080C2944, XV_RAW },
	{ 0x080C2944, 0x080C2948, XV_POOL },
	{ 0x080C2948, 0x080C2952, XV_RAW },
	{ 0x080C298A, 0x080C298C, XV_RAW },
	{ 0x080C298C, 0x080C2990, XV_POOL },
	{ 0x080C2990, 0x080C2998, XV_TABLE },
	{ 0x080C2A24, 0x080C2A2C, XV_POOL },
	{ 0x080C2A2C, 0x080C2A38, XV_RAW },
	{ 0x080C2A46, 0x080C2A48, XV_RAW },
	{ 0x080C2A48, 0x080C2A4C, XV_POOL },
	{ 0x080C2A4C, 0x080C2A50, XV_TABLE },
	{ 0x080C2A90, 0x080C2A94, XV_POOL },
	{ 0x080C2A94, 0x080C2A9C, XV_RAW },
	{ 0x080DC68A, 0x080DC68C, XV_RAW },
	{ 0x080DC68C, 0x080DC690, XV_POOL },
	{ 0x080DC690, 0x080DC69C, XV_TABLE },
	{ 0x080DC744, 0x080DC748, XV_POOL },
	{ 0x080DC748, 0x080DC74C, XV_TABLE },
	{ 0x080DC77A, 0x080DC77C, XV_RAW },
	{ 0x080DC77C, 0x080DC780, XV_POOL },
	{ 0x080DC780, 0x080DC78A, XV_RAW },
	{ 0x080DC7A8, 0x080DC7AC, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair elmperor_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009DC4, 0x0800CC0A },   /* project:families-2, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800ABBA, 0x0800E2EC },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0801014C, 0x080165C2 },   /* project:families-2, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080E76EA, 0x080011EC },   /* project:families-2, DIFF (audited) */
	{ 0x080E770C, 0x0810A952 },   /* project:families-2, DIFF (audited) */
};
static const XvImm elmperor_imms[] = {
	{ 0x080C2872, THUMB_STRB, 0, 3, 0x6, 0x8 },   /* collision data +0x6 in BN4, +0x8 in BN6 */
	{ 0x080C28DC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C28FE, THUMB_CMP, 1, 0, 0x8, 0xA },   /* another of its family's (its NameID range's) CurAction 8 compared */
	{ 0x080C2908, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080C2916, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C2960, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080C2972, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080C2A1A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080C2A7C, THUMB_MOVS, 0, 0, 0xFC, 0x35 },   /* its sound 0xfc: BN4's copied into BN6's empty slot 0x35, on its player 19 */
	{ 0x080C2A86, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080DC6AA, THUMB_MOVS, 2, 0, 0x38, 0xC5 },   /* its object's sprite: list 4 0x38 in BN4, list 4 0xc5 in BN6 (copied) */
	{ 0x080DC6FE, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's empty slot 0x36, on its player 9 */
	{ 0x080DC71E, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DC78E, THUMB_MOVS, 0, 0, 0x79, 0xE3 },   /* its object's type 0x79: moved, the dispatch's 0xe3 */
	{ 0x080DC79E, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvRange elmperor_ranges[] = {
	{ 0x080C28F0, 0x2D8, 0x2DD },   /* BN4's ids 0x6d-0x72, its own */
};
static const XvNumber elmperor_numbers[] = {
	{ 0x080C2824, 0x080C2828, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
};
static const XvPair elmperor_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvType elmperor_types[] = {
	{ 3, 0xE3, XV_TYPE_MOVED, 0x79 },   /* BN4's third-kind 0x79, moved, the dispatch's 0xe3 */
};
static const XvRef elmperor_states[] = {
	BN6(0x08016381), BN6(0x080165B9), OWN(0x080C2851), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080C289F), OWN(0x080C2953), OWN(0x080C297D), OWN(0x080C2A39),
};
static const XvSprite elmperor_sprites[] = {
	{ 1, 0x13, 1, 0xC4, XV_ART + 0x74E00, 0x2000 },   /* (LZ77 in BN4) */
	{ 4, 0x38, 4, 0xC5, XV_ART + 0x76E00, 0x1800 },
};
static const XvSong elmperor_songs[] = {
	{ 0x9D, 0x36, XV_ART + 0x5CF00, 0x80 },   /* its sound 0x9d, BN4's song copied */
	{ 0xFC, 0x35, XV_ART + 0x5CF80, 0x1AC0 },   /* its sound 0xfc, BN4's song copied */
};

static const XVirusFamily bn4_elmperor = {
	.name = "Elmperor (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x2E,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 68,
	.first_id = XV_FIRST_ID + 0xD8,
	.home = XV_HOMES + 0x12000,
	.blocks = elmperor_blocks, .nblocks = (int)(sizeof elmperor_blocks / sizeof *elmperor_blocks),
	.data = elmperor_data, .ndata = (int)(sizeof elmperor_data / sizeof *elmperor_data),
	.calls = elmperor_calls, .ncalls = (int)(sizeof elmperor_calls / sizeof *elmperor_calls),
	.words = elmperor_words, .nwords = (int)(sizeof elmperor_words / sizeof *elmperor_words),
	.imms = elmperor_imms, .nimms = (int)(sizeof elmperor_imms / sizeof *elmperor_imms),
	.ranges = elmperor_ranges, .nranges = (int)(sizeof elmperor_ranges / sizeof *elmperor_ranges),
	.numbers = elmperor_numbers, .nnumbers = (int)(sizeof elmperor_numbers / sizeof *elmperor_numbers),
	.types = elmperor_types, .ntypes = (int)(sizeof elmperor_types / sizeof *elmperor_types),
	.states = elmperor_states, .nstates = (int)(sizeof elmperor_states / sizeof *elmperor_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x08011DA4, .struct2 = 0x08011DA4,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x04 },
	.sprites = elmperor_sprites, .nsprites = (int)(sizeof elmperor_sprites / sizeof *elmperor_sprites),
	.songs = elmperor_songs, .nsongs = (int)(sizeof elmperor_songs / sizeof *elmperor_songs),
	.prestep = 0x080C280E,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's CirKill (its type 0x20 there, its enemy ids 91-96), as AI 69 with ids 0x2de-0x2e3 ---- */
/* interim: its sound 0xf9 plays 1 of its 2 tracks: BN6's player 29 has 1 where BN4's has 2 (BN6_MPLAYS against BN4_MPLAYS), the rest let go as BN6's MPlayStart starts no more tracks than its player has */

static const XvBlock cirkill_blocks[] = {
	{ 0x080BD094, 0x080BD4B0, XV_CODE + 0x16E00, 0xB6638170u },
	{ 0x080CE6E0, 0x080CE840, XV_CODE + 0x17220, 0x5AA41525u },
	{ 0x080CE5B0, 0x080CE6E0, XV_CODE + 0x17380, 0x69329294u },
	{ 0x0800AD2A, 0x0800B12C, XV_CODE + 0x174B2, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x178C2, 0x7631C49Cu },
};
static const XvData cirkill_data[] = {
	{ 0x080BD094, 0x080BD0A6, XV_ZERO },
	{ 0x080BD0A6, 0x080BD0A8, XV_RAW },
	{ 0x080BD0A8, 0x080BD112, XV_ZERO },
	{ 0x080BD136, 0x080BD138, XV_RAW },
	{ 0x080BD138, 0x080BD13C, XV_POOL },
	{ 0x080BD13C, 0x080BD15C, XV_ZERO },
	{ 0x080BD172, 0x080BD174, XV_RAW },
	{ 0x080BD174, 0x080BD178, XV_POOL },
	{ 0x080BD178, 0x080BD17C, XV_TABLE },
	{ 0x080BD18A, 0x080BD18C, XV_RAW },
	{ 0x080BD18C, 0x080BD190, XV_POOL },
	{ 0x080BD190, 0x080BD194, XV_TABLE },
	{ 0x080BD20E, 0x080BD210, XV_RAW },
	{ 0x080BD210, 0x080BD214, XV_POOL },
	{ 0x080BD214, 0x080BD224, XV_RAW },
	{ 0x080BD224, 0x080BD230, XV_POOL },
	{ 0x080BD242, 0x080BD244, XV_RAW },
	{ 0x080BD244, 0x080BD248, XV_POOL },
	{ 0x080BD248, 0x080BD250, XV_TABLE },
	{ 0x080BD2B0, 0x080BD2B4, XV_POOL },
	{ 0x080BD2B4, 0x080BD2CC, XV_RAW },
	{ 0x080BD2CC, 0x080BD2D0, XV_POOL },
	{ 0x080BD2D0, 0x080BD2E8, XV_RAW },
	{ 0x080BD2E8, 0x080BD2EC, XV_POOL },
	{ 0x080BD2EC, 0x080BD2F2, XV_RAW },
	{ 0x080BD37E, 0x080BD380, XV_RAW },
	{ 0x080BD380, 0x080BD384, XV_POOL },
	{ 0x080BD392, 0x080BD394, XV_RAW },
	{ 0x080BD394, 0x080BD398, XV_POOL },
	{ 0x080BD398, 0x080BD3A4, XV_TABLE },
	{ 0x080BD43E, 0x080BD440, XV_RAW },
	{ 0x080BD440, 0x080BD448, XV_POOL },
	{ 0x080BD448, 0x080BD44E, XV_RAW },
	{ 0x080BD4AA, 0x080BD4AC, XV_RAW },
	{ 0x080BD4AC, 0x080BD4B0, XV_ZERO },
	{ 0x080CE6F2, 0x080CE6F4, XV_RAW },
	{ 0x080CE6F4, 0x080CE6F8, XV_POOL },
	{ 0x080CE6F8, 0x080CE704, XV_TABLE },
	{ 0x080CE828, 0x080CE83C, XV_RAW },
	{ 0x080CE83C, 0x080CE840, XV_POOL },
	{ 0x080CE5B0, 0x080CE6E0, XV_RAW },
	{ 0x0800AD54, 0x0800AF90, XV_ZERO },
	{ 0x0800AFBC, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair cirkill_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE10, 0x0800E6E8 },   /* project:families-2, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DB2, 0x0801A066 },   /* project:families-2, LAYOUT */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm cirkill_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x0800AFB8, THUMB_STRB, 0, 1, 0xA, 0xC },   /* collision data +0xa in BN4, +0xc in BN6 */
	{ 0x080BD1FE, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BD2A6, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BD374, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BD422, THUMB_MOVS, 4, 0, 0x46, 0x98 },   /* its effect: 0x46 in BN4, 0x98 in BN6 (moved) */
	{ 0x080BD42E, THUMB_MOVS, 0, 0, 0xF9, 0x34 },   /* its sound 0xf9: BN4's copied into BN6's empty slot 0x34, on its player 29 */
	{ 0x080CE74A, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080CE79A, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CE7D6, THUMB_MOVS, 4, 0, 0x56, 0x99 },   /* its effect: 0x56 in BN4, 0x99 in BN6 (moved) */
	{ 0x080CE812, THUMB_MOVS, 0, 0, 0xB, 0xE4 },   /* its object's type 0xb: moved, the dispatch's 0xe4 */
};
static const XvRange cirkill_ranges[] = {
	{ 0x080BD480, 0x2DE, 0x2E3 },   /* BN4's ids 0x5b-0x60, its own */
};
static const uint32_t cirkill_sides[] = {
	0x0800AFB2,   /* its call to 0800AF90 (bn4_twins.SIDED): its left and right by the object's side, BN6's way */
};
static const XvNumber cirkill_numbers[] = {
	{ 0x080BD138, 0x080BD13C, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
	{ 0x080BD228, 0x0B800000, 0x0B800000 },   /* a panel's flags it may not have (object_checkPanelParameters, BN6's 0x0800CC86 the same body): the support and alliance bits, BN6's own code naming the same mask (0x0800E6D4) */
	{ 0x080BD22C, 0x04080080, 0x04080080 },   /* a panel's flags (its panel's, 0x08009A86, BN6's 0x0800C8F8) CirKill waits on: 0x04000000 the enemy's alliance, 0x00080000 and 0x80 as bn6f's PanelData flags have them (an occupant's, a panel struck) */
};
static const XvPair cirkill_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte cirkill_bytes[] = {
	{ 0x080CE656, 0x0D, 0xC6 },   /* its table's kind 10: list 4 0xd in BN4, 0xc6 copied */
	{ 0x080CE666, 0x0D, 0xC6 },   /* its table's kind 11: list 4 0xd in BN4, 0xc6 copied */
	{ 0x080CE676, 0x0D, 0xC6 },   /* its table's kind 12: list 4 0xd in BN4, 0xc6 copied */
};
static const XvType cirkill_types[] = {
	{ 3, 0xE4, XV_TYPE_MOVED, 0x0B },   /* BN4's third-kind 0xb, moved, the dispatch's 0xe4 */
};
static const XvRef cirkill_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BD15D), OWN(0x080BD231),
};
static const XvSprite cirkill_sprites[] = {
	{ 1, 0x10, 1, 0xC5, XV_ART + 0x78600, 0x2000 },   /* (LZ77 in BN4) */
	{ 4, 0x0D, 4, 0xC6, XV_ART + 0x7A600, 0x800 },
	{ 4, 0x25, 4, 0xC7, XV_ART + 0x7AE00, 0x400 },
	{ 4, 0x15, 4, 0xC8, XV_ART + 0x7B200, 0x800 },
};
static const XvId cirkill_effects[] = { { 0x46, 0x98 }, { 0x56, 0x99 } };
static const XvSong cirkill_songs[] = {
	{ 0xF9, 0x34, XV_ART + 0x5EA40, 0x80 },   /* its sound 0xf9, BN4's song copied */
};

static const XVirusFamily bn4_cirkill = {
	.name = "CirKill (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x20,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 69,
	.first_id = XV_FIRST_ID + 0xDE,
	.home = XV_HOMES + 0x12800,
	.blocks = cirkill_blocks, .nblocks = (int)(sizeof cirkill_blocks / sizeof *cirkill_blocks),
	.data = cirkill_data, .ndata = (int)(sizeof cirkill_data / sizeof *cirkill_data),
	.calls = cirkill_calls, .ncalls = (int)(sizeof cirkill_calls / sizeof *cirkill_calls),
	.words = cirkill_words, .nwords = (int)(sizeof cirkill_words / sizeof *cirkill_words),
	.imms = cirkill_imms, .nimms = (int)(sizeof cirkill_imms / sizeof *cirkill_imms),
	.ranges = cirkill_ranges, .nranges = (int)(sizeof cirkill_ranges / sizeof *cirkill_ranges),
	.sides = cirkill_sides, .nsides = (int)(sizeof cirkill_sides / sizeof *cirkill_sides),
	.numbers = cirkill_numbers, .nnumbers = (int)(sizeof cirkill_numbers / sizeof *cirkill_numbers),
	.bytes = cirkill_bytes, .nbytes = (int)(sizeof cirkill_bytes / sizeof *cirkill_bytes),
	.types = cirkill_types, .ntypes = (int)(sizeof cirkill_types / sizeof *cirkill_types),
	.states = cirkill_states, .nstates = (int)(sizeof cirkill_states / sizeof *cirkill_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x08011CCC, .struct2 = 0x08011CCC,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x08 },
	.sprites = cirkill_sprites, .nsprites = (int)(sizeof cirkill_sprites / sizeof *cirkill_sprites),
	.effects = cirkill_effects, .neffects = (int)(sizeof cirkill_effects / sizeof *cirkill_effects),
	.songs = cirkill_songs, .nsongs = (int)(sizeof cirkill_songs / sizeof *cirkill_songs),
	.prestep = 0x080BD112,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Mettaur (its type 0x2 there, its enemy ids 1-6), as AI 70 with ids 0x2e4-0x2e9 ---- */

static const XvBlock mettaur_blocks[] = {
	{ 0x080B3594, 0x080B3C44, XV_CODE + 0x11000, 0xE3BE1138u },
	{ 0x0800FCAC, 0x0800FCDE, XV_CODE + 0x116B0, 0xADF5FC45u },
	{ 0x0801002A, 0x0801013A, XV_CODE + 0x116F2, 0x66328F22u },
	{ 0x080CFBB0, 0x080CFD48, XV_CODE + 0x11810, 0xBDC5644Eu },
	{ 0x080CFB8C, 0x080CFBB0, XV_CODE + 0x119B0, 0x2D6E2192u },
	{ 0x0800AD2A, 0x0800B12C, XV_CODE + 0x119E2, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x11DF2, 0x7631C49Cu },
	{ 0x080B54D0, 0x080B54F4, XV_CODE + 0x11E60, 0xB6A58CE9u },
};
static const XvData mettaur_data[] = {
	{ 0x080B3594, 0x080B35A6, XV_ZERO },
	{ 0x080B35A6, 0x080B35A8, XV_RAW },
	{ 0x080B35A8, 0x080B3626, XV_ZERO },
	{ 0x080B3626, 0x080B3628, XV_RAW },
	{ 0x080B3628, 0x080B3658, XV_ZERO },
	{ 0x080B36D6, 0x080B36D8, XV_RAW },
	{ 0x080B36D8, 0x080B36DC, XV_POOL },
	{ 0x080B36DC, 0x080B36E8, XV_TABLE },
	{ 0x080B3752, 0x080B3754, XV_RAW },
	{ 0x080B3754, 0x080B3758, XV_POOL },
	{ 0x080B3794, 0x080B3798, XV_POOL },
	{ 0x080B3798, 0x080B37A0, XV_TABLE },
	{ 0x080B385A, 0x080B385C, XV_RAW },
	{ 0x080B385C, 0x080B3860, XV_POOL },
	{ 0x080B3860, 0x080B3870, XV_RAW },
	{ 0x080B3870, 0x080B3874, XV_POOL },
	{ 0x080B3874, 0x080B3878, XV_RAW },
	{ 0x080B3886, 0x080B3888, XV_RAW },
	{ 0x080B38BE, 0x080B38C0, XV_RAW },
	{ 0x080B38C0, 0x080B38C4, XV_POOL },
	{ 0x080B38C4, 0x080B38D4, XV_TABLE },
	{ 0x080B3966, 0x080B3968, XV_RAW },
	{ 0x080B3968, 0x080B396C, XV_POOL },
	{ 0x080B396C, 0x080B3972, XV_RAW },
	{ 0x080B3998, 0x080B399C, XV_POOL },
	{ 0x080B399C, 0x080B39AC, XV_TABLE },
	{ 0x080B3A66, 0x080B3A68, XV_RAW },
	{ 0x080B3A68, 0x080B3A6C, XV_POOL },
	{ 0x080B3AEC, 0x080B3AF0, XV_POOL },
	{ 0x080B3AF0, 0x080B3AF8, XV_RAW },
	{ 0x080B3AF8, 0x080B3AFC, XV_POOL },
	{ 0x080B3AFC, 0x080B3B02, XV_RAW },
	{ 0x080B3B40, 0x080B3B44, XV_POOL },
	{ 0x080B3B44, 0x080B3B50, XV_TABLE },
	{ 0x080B3C42, 0x080B3C44, XV_RAW },
	{ 0x08010038, 0x0801003C, XV_POOL },
	{ 0x0801003C, 0x08010048, XV_TABLE },
	{ 0x080100BA, 0x080100BC, XV_RAW },
	{ 0x080100BC, 0x080100C0, XV_POOL },
	{ 0x080CFBC2, 0x080CFBC4, XV_RAW },
	{ 0x080CFBC4, 0x080CFBC8, XV_POOL },
	{ 0x080CFBC8, 0x080CFBD4, XV_TABLE },
	{ 0x080CFC7E, 0x080CFC80, XV_RAW },
	{ 0x080CFC80, 0x080CFC84, XV_POOL },
	{ 0x080CFCC4, 0x080CFCC8, XV_POOL },
	{ 0x080CFCC8, 0x080CFCD0, XV_TABLE },
	{ 0x080CFD46, 0x080CFD48, XV_RAW },
	{ 0x080CFB8C, 0x080CFBB0, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair mettaur_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002F3A, 0x08002EE8 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007BE4, 0x0800A704 },   /* project:research, SAME */
	{ 0x08007E46, 0x080011EC },   /* project:mettaur, DIFF (audited) */
	{ 0x08007F04, 0x0800AA06 },   /* project:mettaur, DIFF (audited) */
	{ 0x08007F1C, 0x0800AA1A },   /* project:mettaur, DIFF (audited) */
	{ 0x08007F46, 0x0800AA40 },   /* project:mettaur, DIFF (audited) */
	{ 0x080090B8, 0x0800BF16 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ABCA, 0x0810A952 },   /* project:families-2, DIFF (audited) */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800B018, 0x0800EAFA },   /* project:mettaur, LAYOUT (audited) */
	{ 0x0800B026, 0x0800EB08 },   /* project:mettaur, LAYOUT (audited) */
	{ 0x0800FCDE, 0x08016396 },   /* project:mettaur, SAME (audited) */
	{ 0x0800FE00, 0x08016396 },   /* project:mettaur, SAME (audited) */
	{ 0x0800FF26, 0x080164A0 },   /* project:mettaur, SAME (audited) */
	{ 0x0801013A, 0x080165B8 },   /* project:research, DIFF (audited) */
	{ 0x0801014C, 0x080165C2 },   /* project:families-2, DIFF (audited) */
	{ 0x080104AC, 0x08016B02 },   /* project:research, DIFF (audited) */
	{ 0x080105BC, 0x08016CE8 },   /* project:research, SAME */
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
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x08015ABC, 0x0801DC7C },   /* project:mettaur, DIFF (audited) */
	{ 0x080164B4, 0x0810A952 },   /* project:families-2, DIFF (audited) */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080BE634, 0x0810A952 },   /* project:billy, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E45F6, 0x0810A952 },   /* project:mettaur, DIFF (audited) */
	{ 0x080E8ADA, 0x0810A952 },   /* project:mettaur, DIFF (audited) */
};
static const XvImm mettaur_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080100A0, THUMB_ADDS, 4, 0, 0x2E, 0x9A },   /* its effect: 0x2e in BN4, 0x9a in BN6 (moved) */
	{ 0x080100D8, THUMB_ADDS, 4, 0, 0x2E, 0x9A },   /* its effect: 0x2e in BN4, 0x9a in BN6 (moved) */
	{ 0x080B3688, THUMB_CMP, 0, 0, 0x6, 0x8 },   /* its CurAction 6 compared */
	{ 0x080B36F8, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080B370E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B3748, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B3762, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B3770, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B37AE, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B37D8, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B38A6, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B38FE, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080B390E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B3980, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B39FA, THUMB_MOVS, 4, 0, 0x7, 0x96 },   /* its effect: 0x7 in BN4, 0x96 in BN6 (moved) */
	{ 0x080B3A08, THUMB_MOVS, 0, 0, 0x9A, 0x39 },   /* its sound 0x9a: BN4's copied into BN6's empty slot 0x39, on its player 8 */
	{ 0x080B3B28, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B3BA4, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080CFC6C, THUMB_MOVS, 0, 0, 0x8B, 0xE0 },   /* its sound 0x8b: at Roll's pool slot 0xe0, her songs' (her battles alone) */
	{ 0x080CFCA6, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080CFD2E, THUMB_MOVS, 0, 0, 0x16, 0xE5 },   /* its object's type 0x16: moved, the dispatch's 0xe5 */
};
static const XvSoundCall mettaur_sound_calls[] = {
	{ 0x080B36EA, 0x0 },   /* its call to 08007F04: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3B7E, 0x0 },   /* its call to 08007F04: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3660, 0x0 },   /* its call to 08007F1C: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3696, 0x0 },   /* its call to 08007F1C: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B389C, 0x0 },   /* its call to 08007F1C: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3B1E, 0x0 },   /* its call to 08007F1C: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3676, 0x0 },   /* its call to 08007F46: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3692, 0x0 },   /* its call to 08007F46: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3898, 0x0 },   /* its call to 08007F46: BN6's twin of queue 0 (bn4_twins.QUEUED) */
	{ 0x080B3B1A, 0x0 },   /* its call to 08007F46: BN6's twin of queue 0 (bn4_twins.QUEUED) */
};
static const XvPair mettaur_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte mettaur_bytes[] = {
	{ 0x080CFB8C, 0x04, 0xC9 },   /* its table's kind 0: list 4 0x4 in BN4, 0xc9 copied */
	{ 0x080CFB90, 0x04, 0xC9 },   /* its table's kind 1: list 4 0x4 in BN4, 0xc9 copied */
	{ 0x080CFB94, 0x04, 0xC9 },   /* its table's kind 2: list 4 0x4 in BN4, 0xc9 copied */
	{ 0x080CFB98, 0x04, 0xC9 },   /* its table's kind 3: list 4 0x4 in BN4, 0xc9 copied */
	{ 0x080CFB9C, 0x04, 0xC9 },   /* its table's kind 4: list 4 0x4 in BN4, 0xc9 copied */
	{ 0x080CFBA0, 0x04, 0xC9 },   /* its table's kind 5: list 4 0x4 in BN4, 0xc9 copied */
};
static const XvType mettaur_types[] = {
	{ 3, 0xE5, XV_TYPE_MOVED, 0x16 },   /* BN4's third-kind 0x16, moved, the dispatch's 0xe5 */
};
static const XvRef mettaur_states[] = {
	OWN(0x0800FCAD), OWN(0x080B3659), OWN(0x080B366F), BN6(0x080166AF), OWN(0x080B3681), OWN(0x080B36A3), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080B36B5), OWN(0x080B3889), OWN(0x080B38B1), OWN(0x080B398B), OWN(0x080B3B33),
};
static const XvSprite mettaur_sprites[] = {
	{ 1, 0x01, 1, 0xC6, XV_ART + 0x54000, 0x3000 },
	{ 4, 0x04, 4, 0xC9, XV_ART + 0x57000, 0x1800 },
	{ 4, 0x17, 4, 0xCA, XV_ART + 0x58800, 0x800 },
};
static const XvId mettaur_effects[] = { { 0x07, 0x96 }, { 0x15, 0x90 }, { 0x2E, 0x9A } };

static const XVirusFamily bn4_mettaur = {
	.name = "Mettaur (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x02,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 70,
	.first_id = XV_FIRST_ID + 0xE4,
	.home = XV_HOMES + 0x13000,
	.blocks = mettaur_blocks, .nblocks = (int)(sizeof mettaur_blocks / sizeof *mettaur_blocks),
	.data = mettaur_data, .ndata = (int)(sizeof mettaur_data / sizeof *mettaur_data),
	.calls = mettaur_calls, .ncalls = (int)(sizeof mettaur_calls / sizeof *mettaur_calls),
	.words = mettaur_words, .nwords = (int)(sizeof mettaur_words / sizeof *mettaur_words),
	.imms = mettaur_imms, .nimms = (int)(sizeof mettaur_imms / sizeof *mettaur_imms),
	.sound_calls = mettaur_sound_calls, .nsound_calls = (int)(sizeof mettaur_sound_calls / sizeof *mettaur_sound_calls),
	.bytes = mettaur_bytes, .nbytes = (int)(sizeof mettaur_bytes / sizeof *mettaur_bytes),
	.types = mettaur_types, .ntypes = (int)(sizeof mettaur_types / sizeof *mettaur_types),
	.states = mettaur_states, .nstates = (int)(sizeof mettaur_states / sizeof *mettaur_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x08011894, .struct2 = 0x08011894,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x08 },
	.sprites = mettaur_sprites, .nsprites = (int)(sizeof mettaur_sprites / sizeof *mettaur_sprites),
	.effects = mettaur_effects, .neffects = (int)(sizeof mettaur_effects / sizeof *mettaur_effects),
	.summoned = true,   /* (moved for Roll's summon alone: no kin of its net's, no visitor) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Melody (its type 0x11 there, its enemy ids 55-60), as AI 71 with ids 0x2ea-0x2ef ---- */

static const XvBlock melody_blocks[] = {
	{ 0x080B8BB8, 0x080B92A2, XV_CODE + 0x11E90, 0x74EF157Cu },
	{ 0x0800FCAC, 0x0800FCDE, XV_CODE + 0x12580, 0xADF5FC45u },
	{ 0x0801002A, 0x0801013A, XV_CODE + 0x125C2, 0x66328F22u },
	{ 0x0800AD2A, 0x0800B12C, XV_CODE + 0x126E2, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x12AF2, 0x7631C49Cu },
	{ 0x080B552A, 0x080B5594, XV_CODE + 0x12B62, 0x29597AFDu },
};
static const XvData melody_data[] = {
	{ 0x080B8BB8, 0x080B8BCA, XV_ZERO },
	{ 0x080B8BCA, 0x080B8BCC, XV_RAW },
	{ 0x080B8BCC, 0x080B8C08, XV_ZERO },
	{ 0x080B8C32, 0x080B8C34, XV_RAW },
	{ 0x080B8C34, 0x080B8C38, XV_POOL },
	{ 0x080B8C38, 0x080B8C3E, XV_RAW },
	{ 0x080B8C3E, 0x080B8C44, XV_ZERO },
	{ 0x080B8C66, 0x080B8C68, XV_RAW },
	{ 0x080B8C68, 0x080B8C6C, XV_POOL },
	{ 0x080B8C6C, 0x080B8C94, XV_ZERO },
	{ 0x080B8C94, 0x080B8C98, XV_POOL },
	{ 0x080B8CBA, 0x080B8CBC, XV_RAW },
	{ 0x080B8CBC, 0x080B8CC0, XV_POOL },
	{ 0x080B8CC0, 0x080B8CCC, XV_TABLE },
	{ 0x080B8CDA, 0x080B8CDC, XV_RAW },
	{ 0x080B8CDC, 0x080B8CE0, XV_POOL },
	{ 0x080B8CE0, 0x080B8CE8, XV_TABLE },
	{ 0x080B8D0C, 0x080B8D10, XV_POOL },
	{ 0x080B8D10, 0x080B8D16, XV_RAW },
	{ 0x080B8DAC, 0x080B8DB0, XV_POOL },
	{ 0x080B8DB0, 0x080B8DC0, XV_TABLE },
	{ 0x080B8E1E, 0x080B8E20, XV_RAW },
	{ 0x080B8E20, 0x080B8E24, XV_POOL },
	{ 0x080B8EA4, 0x080B8EAC, XV_POOL },
	{ 0x080B8EAC, 0x080B8EB4, XV_RAW },
	{ 0x080B8EB4, 0x080B8EB8, XV_POOL },
	{ 0x080B8EB8, 0x080B8EBE, XV_RAW },
	{ 0x080B8F12, 0x080B8F14, XV_RAW },
	{ 0x080B8F14, 0x080B8F18, XV_POOL },
	{ 0x080B8F18, 0x080B8F20, XV_TABLE },
	{ 0x080B8F58, 0x080B8F5C, XV_POOL },
	{ 0x080B8F5C, 0x080B8F62, XV_RAW },
	{ 0x080B90C0, 0x080B90C4, XV_POOL },
	{ 0x080B90C4, 0x080B90CC, XV_TABLE },
	{ 0x080B9156, 0x080B9158, XV_RAW },
	{ 0x080B9158, 0x080B915C, XV_POOL },
	{ 0x080B915C, 0x080B9164, XV_RAW },
	{ 0x080B9164, 0x080B916C, XV_POOL },
	{ 0x080B91B6, 0x080B91B8, XV_RAW },
	{ 0x080B91B8, 0x080B91BC, XV_POOL },
	{ 0x080B91BC, 0x080B91C4, XV_RAW },
	{ 0x080B91C4, 0x080B91C8, XV_POOL },
	{ 0x080B91C8, 0x080B91D0, XV_RAW },
	{ 0x080B91D0, 0x080B91D4, XV_POOL },
	{ 0x080B91D4, 0x080B91D6, XV_RAW },
	{ 0x080B925E, 0x080B9260, XV_RAW },
	{ 0x080B9260, 0x080B9264, XV_POOL },
	{ 0x080B9264, 0x080B9274, XV_RAW },
	{ 0x080B9296, 0x080B9298, XV_RAW },
	{ 0x080B9298, 0x080B929C, XV_POOL },
	{ 0x080B929C, 0x080B92A2, XV_RAW },
	{ 0x08010038, 0x0801003C, XV_POOL },
	{ 0x0801003C, 0x08010048, XV_TABLE },
	{ 0x080100BA, 0x080100BC, XV_RAW },
	{ 0x080100BC, 0x080100C0, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
	{ 0x080B557E, 0x080B5580, XV_ZERO },
	{ 0x080B5580, 0x080B5584, XV_POOL },
	{ 0x080B5584, 0x080B5594, XV_RAW },
};
static const XvPair melody_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002F3A, 0x08002EE8 },   /* search, SAME */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007E46, 0x080011EC },   /* project:mettaur, DIFF (audited) */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0A2, 0x0800CFA6 },   /* project:spikey, SAME */
	{ 0x0800A10E, 0x0800D012 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800B018, 0x0800EAFA },   /* project:mettaur, LAYOUT (audited) */
	{ 0x0800B026, 0x0800EB08 },   /* project:mettaur, LAYOUT (audited) */
	{ 0x0800FCDE, 0x08016396 },   /* project:mettaur, SAME (audited) */
	{ 0x0800FE00, 0x08016396 },   /* project:mettaur, SAME (audited) */
	{ 0x0800FF26, 0x080164A0 },   /* project:mettaur, SAME (audited) */
	{ 0x08012496, 0x0801A074 },   /* its collision data as BN6's init took it: BN6's 0x0801A074 gives back its +0x54 and clears its +1, which BN6's set-up after it writes 1 again (0x08019FD6), AIMED (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012ED0, 0x0801A082 },   /* project:melody, DIFF (audited) */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x08014620, 0x0801BDDE },   /* search, SAME */
	{ 0x08015ABC, 0x0801DC7C },   /* project:mettaur, DIFF (audited) */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080B8C3E, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm melody_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080100A0, THUMB_ADDS, 4, 0, 0x2E, 0x9A },   /* its effect: 0x2e in BN4, 0x9a in BN6 (moved) */
	{ 0x080100D8, THUMB_ADDS, 4, 0, 0x2E, 0x9A },   /* its effect: 0x2e in BN4, 0x9a in BN6 (moved) */
	{ 0x080B8C4A, THUMB_LDR, 0, 3, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080B8D02, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B8D88, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B8DE8, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B8E5E, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B8E96, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B8EFA, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B8F9C, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B8FE6, THUMB_CMP, 0, 0, 0x8, 0xA },   /* its CurAction 8 compared */
	{ 0x080B90A2, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B90D8, THUMB_CMP, 0, 0, 0x7, 0x9 },   /* its CurAction 7 compared */
	{ 0x080B9120, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
};
static const XvRange melody_ranges[] = {
	{ 0x080B8D30, 0x2EA, 0x2EF },   /* BN4's ids 0x37-0x3c, its own */
};
static const XvSoundCall melody_sound_calls[] = {
	{ 0x080B8FEC, 0x104 },   /* its sound 0xc2 at Roll's pool slot 0x104, past a byte */
	{ 0x080B90E8, 0x117 },   /* its sound 0xc3 at Roll's pool slot 0x117, past a byte */
};
static const XvNumber melody_numbers[] = {
	{ 0x080B8C68, 0x080B8C6C, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
};
static const XvRef melody_states[] = {
	OWN(0x0800FCAD), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080B8C99), OWN(0x080B8EBF), OWN(0x080B8F05), OWN(0x080B90B3),
};
static const XvSprite melody_sprites[] = {
	{ 1, 0x0A, 1, 0xC7, XV_ART + 0x59000, 0x2000 },
};
static const XvId melody_effects[] = { { 0x13, 0x92 }, { 0x2E, 0x9A } };

static const XVirusFamily bn4_melody = {
	.name = "Melody (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x11,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 71,
	.first_id = XV_FIRST_ID + 0xEA,
	.home = XV_HOMES + 0x13800,
	.blocks = melody_blocks, .nblocks = (int)(sizeof melody_blocks / sizeof *melody_blocks),
	.data = melody_data, .ndata = (int)(sizeof melody_data / sizeof *melody_data),
	.calls = melody_calls, .ncalls = (int)(sizeof melody_calls / sizeof *melody_calls),
	.imms = melody_imms, .nimms = (int)(sizeof melody_imms / sizeof *melody_imms),
	.ranges = melody_ranges, .nranges = (int)(sizeof melody_ranges / sizeof *melody_ranges),
	.sound_calls = melody_sound_calls, .nsound_calls = (int)(sizeof melody_sound_calls / sizeof *melody_sound_calls),
	.numbers = melody_numbers, .nnumbers = (int)(sizeof melody_numbers / sizeof *melody_numbers),
	.states = melody_states, .nstates = (int)(sizeof melody_states / sizeof *melody_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), ENTERED(0x080B8C09), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 5: Melody's init from its own step on (INIT_AGAIN): its +0x2E by its version (0x080B8C38's byte, 30 each), its collision data, its set-up with region 0x35, +8 4 and its update's call (a nullsub: its update runs as its pre-step) */
	.struct1 = 0x08011B1C, .struct2 = 0x08011B1C,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x00 },
	.sprites = melody_sprites, .nsprites = (int)(sizeof melody_sprites / sizeof *melody_sprites),
	.effects = melody_effects, .neffects = (int)(sizeof melody_effects / sizeof *melody_effects),
	.prestep = 0x080B8C44,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.summoned = true,   /* (moved for Roll's summon alone: no kin of its net's, no visitor) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's VolGear (its type 0x8 there, its enemy ids 7-12), as AI 72 with ids 0x2f0-0x2f5 ---- */

static const XvBlock volgear_blocks[] = {
	{ 0x080B6208, 0x080B68B0, XV_CODE + 0x12BD0, 0x79976DDAu },
	{ 0x080CFF80, 0x080D014E, XV_CODE + 0x13280, 0x12544EF6u },
	{ 0x080D014E, 0x080D02F8, XV_CODE + 0x13452, 0xEED2A840u },
	{ 0x0800AD2A, 0x0800B12C, XV_CODE + 0x13602, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_CODE + 0x13A12, 0x7631C49Cu },
	{ 0x080B52E4, 0x080B52EC, XV_CODE + 0x13A80, 0xF6607FB0u },
	{ 0x080B54D0, 0x080B54F4, XV_CODE + 0x13A90, 0xB6A58CE9u },
};
static const XvData volgear_data[] = {
	{ 0x080B6208, 0x080B621A, XV_ZERO },
	{ 0x080B621A, 0x080B621C, XV_RAW },
	{ 0x080B621C, 0x080B6296, XV_ZERO },
	{ 0x080B6296, 0x080B6298, XV_RAW },
	{ 0x080B6298, 0x080B62C8, XV_ZERO },
	{ 0x080B62EA, 0x080B62EC, XV_RAW },
	{ 0x080B62EC, 0x080B62F0, XV_POOL },
	{ 0x080B62F0, 0x080B62FC, XV_TABLE },
	{ 0x080B640C, 0x080B6410, XV_POOL },
	{ 0x080B64E6, 0x080B64E8, XV_RAW },
	{ 0x080B64E8, 0x080B64EC, XV_POOL },
	{ 0x080B64EC, 0x080B64FC, XV_RAW },
	{ 0x080B654E, 0x080B6550, XV_RAW },
	{ 0x080B6550, 0x080B6554, XV_POOL },
	{ 0x080B6554, 0x080B6564, XV_RAW },
	{ 0x080B6564, 0x080B6568, XV_POOL },
	{ 0x080B6568, 0x080B6594, XV_RAW },
	{ 0x080B65B6, 0x080B65B8, XV_RAW },
	{ 0x080B65B8, 0x080B65BC, XV_POOL },
	{ 0x080B65BC, 0x080B65D0, XV_TABLE },
	{ 0x080B65E0, 0x080B65E4, XV_POOL },
	{ 0x080B65E4, 0x080B65EA, XV_RAW },
	{ 0x080B6656, 0x080B6658, XV_RAW },
	{ 0x080B6658, 0x080B665C, XV_POOL },
	{ 0x080B66C4, 0x080B66C8, XV_POOL },
	{ 0x080B66C8, 0x080B66CE, XV_RAW },
	{ 0x080B66F0, 0x080B66F4, XV_POOL },
	{ 0x080B66F4, 0x080B6708, XV_TABLE },
	{ 0x080B6806, 0x080B6808, XV_RAW },
	{ 0x080B6808, 0x080B680C, XV_POOL },
	{ 0x080B680C, 0x080B6814, XV_TABLE },
	{ 0x080B6814, 0x080B6818, XV_RAW },
	{ 0x080B6818, 0x080B6820, XV_POOL },
	{ 0x080B6890, 0x080B6898, XV_POOL },
	{ 0x080B6898, 0x080B68A0, XV_RAW },
	{ 0x080B68A0, 0x080B68A4, XV_POOL },
	{ 0x080B68A4, 0x080B68B0, XV_RAW },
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
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair volgear_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007BE4, 0x0800A704 },   /* project:research, SAME */
	{ 0x08007C20, 0x0800A754 },   /* project:research, SAME */
	{ 0x080090B8, 0x0800BF16 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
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
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080B3C1A, 0x0810A952 },   /* project:volgear, DIFF (audited) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080B9704, 0x0810A952 },   /* project:volgear, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E50AE, 0x0810A952 },   /* project:volgear, DIFF (audited) */
};
static const XvImm volgear_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080B6314, THUMB_CMP, 2, 0, 0x9, 0xB },   /* another of its family's (its NameID range's) CurAction 9 compared */
	{ 0x080B6318, THUMB_CMP, 2, 0, 0xA, 0xC },   /* another of its family's (its NameID range's) CurAction 10 compared */
	{ 0x080B6342, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B6418, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B6422, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080B659E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B664C, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B6672, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080B66D8, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B67A8, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's empty slot 0x36, on its player 9 */
	{ 0x080B67EE, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B6850, THUMB_LSLS, 0, 0, 0x2, 0x4 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080B6852, THUMB_ADDS, 0, 0, 0x44, 0xD0 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080CFFAE, THUMB_MOVS, 2, 0, 0xA, 0xBF },   /* its object's sprite: list 4 0xa in BN4, list 4 0xbf in BN6 (copied) */
	{ 0x080CFFF8, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's empty slot 0x36, on its player 9 */
	{ 0x080D0014, THUMB_LDR, 1, 0, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D00BC, THUMB_MOVS, 0, 0, 0x19, 0xDF },   /* its object's type 0x19: moved, the dispatch's 0xdf */
	{ 0x080D00CC, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D01C2, THUMB_STRB, 0, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D021C, THUMB_MOVS, 0, 0, 0x9D, 0x36 },   /* its sound 0x9d: BN4's copied into BN6's empty slot 0x36, on its player 9 */
	{ 0x080D0248, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D02DE, THUMB_MOVS, 0, 0, 0x1A, 0xDE },   /* its object's type 0x1a: moved, the dispatch's 0xde */
};
static const XvRange volgear_ranges[] = {
	{ 0x080B6306, 0x2F0, 0x2F5 },   /* BN4's ids 0x7-0xc, its own */
};
static const XvPair volgear_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvByte volgear_bytes[] = {
	{ 0x080D013C, 0x0A, 0xBF },   /* its table's kind 0: list 4 0xa in BN4, 0xbf copied */
	{ 0x080D0142, 0x0A, 0xBF },   /* its table's kind 1: list 4 0xa in BN4, 0xbf copied */
	{ 0x080D0148, 0x0A, 0xBF },   /* its table's kind 2: list 4 0xa in BN4, 0xbf copied */
};
static const XvType volgear_types[] = {
	{ 3, 0xDF, XV_TYPE_MOVED, 0x19 },   /* BN4's third-kind 0x19, moved, the dispatch's 0xdf */
	{ 3, 0xDE, XV_TYPE_MOVED, 0x1A },   /* BN4's third-kind 0x1a, moved, the dispatch's 0xde */
};
static const XvRef volgear_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080B62C9), OWN(0x080B6595), OWN(0x080B65A9), OWN(0x080B67F9), OWN(0x080B66E3),
};
static const XvSprite volgear_sprites[] = {
	{ 1, 0x02, 1, 0xC8, XV_LATE_ART + 0x0, 0x3000 },
	{ 4, 0x0A, 4, 0xBF, XV_LATE_ART + 0x3000, 0x2000 },
};
static const XvId volgear_effects[] = { { 0x15, 0x90 } };

static const XVirusFamily bn4_volgear = {
	.name = "VolGear (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x08,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 72,
	.first_id = XV_FIRST_ID + 0xF0,
	.home = XV_HOMES + 0x14000,
	.blocks = volgear_blocks, .nblocks = (int)(sizeof volgear_blocks / sizeof *volgear_blocks),
	.data = volgear_data, .ndata = (int)(sizeof volgear_data / sizeof *volgear_data),
	.calls = volgear_calls, .ncalls = (int)(sizeof volgear_calls / sizeof *volgear_calls),
	.words = volgear_words, .nwords = (int)(sizeof volgear_words / sizeof *volgear_words),
	.imms = volgear_imms, .nimms = (int)(sizeof volgear_imms / sizeof *volgear_imms),
	.ranges = volgear_ranges, .nranges = (int)(sizeof volgear_ranges / sizeof *volgear_ranges),
	.bytes = volgear_bytes, .nbytes = (int)(sizeof volgear_bytes / sizeof *volgear_bytes),
	.types = volgear_types, .ntypes = (int)(sizeof volgear_types / sizeof *volgear_types),
	.states = volgear_states, .nstates = (int)(sizeof volgear_states / sizeof *volgear_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x080118DC, .struct2 = 0x080118DC,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x04 },
	.sprites = volgear_sprites, .nsprites = (int)(sizeof volgear_sprites / sizeof *volgear_sprites),
	.effects = volgear_effects, .neffects = (int)(sizeof volgear_effects / sizeof *volgear_effects),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Kilby (its type 0x1e there, its enemy ids 67-72), as AI 73 with ids 0x2f6-0x2fb ---- */

static const XvBlock kilby_blocks[] = {
	{ 0x080BC3FC, 0x080BCA20, XV_LATE_CODE + 0x0, 0x6A958AF2u },
	{ 0x0800AD2A, 0x0800B12C, XV_LATE_CODE + 0x632, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0xA42, 0x7631C49Cu },
	{ 0x080B56A4, 0x080B56E4, XV_LATE_CODE + 0xAB0, 0x67EEC233u },
};
static const XvData kilby_data[] = {
	{ 0x080BC3FC, 0x080BC40E, XV_ZERO },
	{ 0x080BC40E, 0x080BC410, XV_RAW },
	{ 0x080BC410, 0x080BC48A, XV_ZERO },
	{ 0x080BC48A, 0x080BC48C, XV_RAW },
	{ 0x080BC48C, 0x080BC4B8, XV_ZERO },
	{ 0x080BC4CA, 0x080BC4CC, XV_RAW },
	{ 0x080BC4CC, 0x080BC4D0, XV_POOL },
	{ 0x080BC4D0, 0x080BC4D4, XV_TABLE },
	{ 0x080BC4E2, 0x080BC4E4, XV_RAW },
	{ 0x080BC4E4, 0x080BC4E8, XV_POOL },
	{ 0x080BC4E8, 0x080BC4F0, XV_TABLE },
	{ 0x080BC5B2, 0x080BC5B4, XV_RAW },
	{ 0x080BC5B4, 0x080BC5B8, XV_POOL },
	{ 0x080BC5B8, 0x080BC5BE, XV_RAW },
	{ 0x080BC5F0, 0x080BC5F8, XV_POOL },
	{ 0x080BC5F8, 0x080BC604, XV_RAW },
	{ 0x080BC604, 0x080BC60C, XV_POOL },
	{ 0x080BC634, 0x080BC63C, XV_POOL },
	{ 0x080BC672, 0x080BC674, XV_RAW },
	{ 0x080BC674, 0x080BC678, XV_POOL },
	{ 0x080BC678, 0x080BC690, XV_RAW },
	{ 0x080BC690, 0x080BC694, XV_POOL },
	{ 0x080BC694, 0x080BC6AC, XV_RAW },
	{ 0x080BC6CE, 0x080BC6D0, XV_RAW },
	{ 0x080BC6D0, 0x080BC6D4, XV_POOL },
	{ 0x080BC6D4, 0x080BC6DC, XV_TABLE },
	{ 0x080BC73C, 0x080BC740, XV_POOL },
	{ 0x080BC740, 0x080BC758, XV_RAW },
	{ 0x080BC758, 0x080BC75C, XV_POOL },
	{ 0x080BC75C, 0x080BC774, XV_RAW },
	{ 0x080BC774, 0x080BC778, XV_POOL },
	{ 0x080BC778, 0x080BC77E, XV_RAW },
	{ 0x080BC7EE, 0x080BC7F0, XV_RAW },
	{ 0x080BC7F0, 0x080BC7F4, XV_POOL },
	{ 0x080BC7F4, 0x080BC810, XV_TABLE },
	{ 0x080BC880, 0x080BC884, XV_POOL },
	{ 0x080BC8DA, 0x080BC8DC, XV_RAW },
	{ 0x080BC8DC, 0x080BC8E0, XV_POOL },
	{ 0x080BC8E0, 0x080BC8E6, XV_RAW },
	{ 0x080BC972, 0x080BC974, XV_RAW },
	{ 0x080BC974, 0x080BC97C, XV_POOL },
	{ 0x080BC97C, 0x080BC982, XV_RAW },
	{ 0x0800AD54, 0x0800AF90, XV_ZERO },
	{ 0x0800AFBC, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
	{ 0x080B56D0, 0x080B56D4, XV_POOL },
	{ 0x080B56D4, 0x080B56E4, XV_RAW },
};
static const XvPair kilby_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DB2, 0x0801A066 },   /* project:families-2, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm kilby_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x0800AFB8, THUMB_STRB, 0, 1, 0xA, 0xC },   /* collision data +0xa in BN4, +0xc in BN6 */
	{ 0x080BC51C, THUMB_CMP, 2, 0, 0x9, 0xB },   /* another of its family's (its NameID range's) CurAction 9 compared */
	{ 0x080BC532, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BC578, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BC58A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BC6B6, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BC732, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BC7D6, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BC85E, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BC89A, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BC8BC, THUMB_ADDS, 4, 0, 0x2D, 0x8F },   /* its effect: 0x2d in BN4, 0x8f in BN6 (moved) */
	{ 0x080BC8F4, THUMB_ADDS, 4, 0, 0x2D, 0x8F },   /* its effect: 0x2d in BN4, 0x8f in BN6 (moved) */
	{ 0x080BC9B0, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BC9E4, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BCA16, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
};
static const XvRange kilby_ranges[] = {
	{ 0x080BC50E, 0x2F6, 0x2FB },   /* BN4's ids 0x43-0x48, its own */
};
static const uint32_t kilby_sides[] = {
	0x0800AFB2,   /* its call to 0800AF90 (bn4_twins.SIDED): its left and right by the object's side, BN6's way */
};
static const XvSoundCall kilby_sound_calls[] = {
	{ 0x080BC90E, 0x380 },   /* its sound 0xcd at the grown song table's slot 0x380, past a byte */
};
static const XvNumber kilby_numbers[] = {
	{ 0x080BC974, 0x04050401, 0x04050401 },   /* a collision region's spawn word (Kilby's: its ldr r4 at 0x080BC946, then bl 0x080CD7E2, object_spawnCollisionRegion, whose twin BN6's 0x080C6BDA takes r4 the same), the form of 0x04050601 and 0x0405FF01; BN6's ROM holds the word too (0x080E4A4C) */
};
static const XvRef kilby_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BC4B9), OWN(0x080BC6AD), OWN(0x080BC6C1), OWN(0x080BC7E1),
};
static const XvSprite kilby_sprites[] = {
	{ 1, 0x0C, 1, 0xC9, XV_LATE_ART + 0x5000, 0x4000 },
	{ 4, 0x16, 4, 0xBE, XV_LATE_ART + 0x9000, 0x300 },
};
static const XvId kilby_effects[] = { { 0x13, 0x92 }, { 0x14, 0x93 }, { 0x2D, 0x8F } };
static const XvSong kilby_songs[] = {
	{ 0xCD, 0x380, XV_LATE_ART + 0x9300, 0x40 },   /* its sound 0xcd, BN4's song copied (the grown song table's slot) */
};

static const XVirusFamily bn4_kilby = {
	.name = "Kilby (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x1E,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 73,
	.first_id = XV_FIRST_ID + 0xF6,
	.home = XV_HOMES + 0x14800,
	.blocks = kilby_blocks, .nblocks = (int)(sizeof kilby_blocks / sizeof *kilby_blocks),
	.data = kilby_data, .ndata = (int)(sizeof kilby_data / sizeof *kilby_data),
	.calls = kilby_calls, .ncalls = (int)(sizeof kilby_calls / sizeof *kilby_calls),
	.imms = kilby_imms, .nimms = (int)(sizeof kilby_imms / sizeof *kilby_imms),
	.ranges = kilby_ranges, .nranges = (int)(sizeof kilby_ranges / sizeof *kilby_ranges),
	.sides = kilby_sides, .nsides = (int)(sizeof kilby_sides / sizeof *kilby_sides),
	.sound_calls = kilby_sound_calls, .nsound_calls = (int)(sizeof kilby_sound_calls / sizeof *kilby_sound_calls),
	.numbers = kilby_numbers, .nnumbers = (int)(sizeof kilby_numbers / sizeof *kilby_numbers),
	.states = kilby_states, .nstates = (int)(sizeof kilby_states / sizeof *kilby_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x08011BAC, .struct2 = 0x08011BAC,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x43, 0x44, 0x45, 0x46, 0x47, 0x48 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = false, .palette = 1, .flags = 0x08 },
	.sprites = kilby_sprites, .nsprites = (int)(sizeof kilby_sprites / sizeof *kilby_sprites),
	.effects = kilby_effects, .neffects = (int)(sizeof kilby_effects / sizeof *kilby_effects),
	.songs = kilby_songs, .nsongs = (int)(sizeof kilby_songs / sizeof *kilby_songs),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's MagTect (its type 0x26 there, its enemy ids 49-54), as AI 74 with ids 0x2fc-0x301 ---- */

static const XvBlock magtect_blocks[] = {
	{ 0x080BEB68, 0x080BF0E0, XV_LATE_CODE + 0xAF0, 0x403A68CCu },
	{ 0x0800AD2A, 0x0800B134, XV_LATE_CODE + 0x1072, 0x24DE8062u },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0x1482, 0x7631C49Cu },
};
static const XvData magtect_data[] = {
	{ 0x080BEB68, 0x080BEB7A, XV_ZERO },
	{ 0x080BEB7A, 0x080BEB7C, XV_RAW },
	{ 0x080BEB7C, 0x080BEBF6, XV_ZERO },
	{ 0x080BEBFC, 0x080BEC28, XV_ZERO },
	{ 0x080BEC3A, 0x080BEC3C, XV_RAW },
	{ 0x080BEC3C, 0x080BEC40, XV_POOL },
	{ 0x080BEC40, 0x080BEC44, XV_TABLE },
	{ 0x080BEC52, 0x080BEC54, XV_RAW },
	{ 0x080BEC54, 0x080BEC58, XV_POOL },
	{ 0x080BEC58, 0x080BEC5C, XV_TABLE },
	{ 0x080BECFC, 0x080BED04, XV_POOL },
	{ 0x080BED5C, 0x080BED64, XV_POOL },
	{ 0x080BED64, 0x080BED68, XV_RAW },
	{ 0x080BED92, 0x080BED94, XV_RAW },
	{ 0x080BED94, 0x080BED98, XV_POOL },
	{ 0x080BED98, 0x080BEDA0, XV_TABLE },
	{ 0x080BEDE2, 0x080BEDE4, XV_RAW },
	{ 0x080BEDE4, 0x080BEDE8, XV_POOL },
	{ 0x080BEE58, 0x080BEE64, XV_POOL },
	{ 0x080BEE64, 0x080BEE6A, XV_RAW },
	{ 0x080BEE96, 0x080BEE98, XV_RAW },
	{ 0x080BEE98, 0x080BEE9C, XV_POOL },
	{ 0x080BEE9C, 0x080BEEB4, XV_TABLE },
	{ 0x080BEEB4, 0x080BEEB8, XV_POOL },
	{ 0x080BEFDC, 0x080BEFE4, XV_POOL },
	{ 0x080BEFE4, 0x080BEFEA, XV_RAW },
	{ 0x080BF060, 0x080BF064, XV_POOL },
	{ 0x080BF0AA, 0x080BF0AC, XV_RAW },
	{ 0x080BF0AC, 0x080BF0B0, XV_POOL },
	{ 0x080BF0B0, 0x080BF0D0, XV_RAW },
	{ 0x080BF0DE, 0x080BF0E0, XV_RAW },
	{ 0x0800AD54, 0x0800AD7E, XV_ZERO },
	{ 0x0800ADA8, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0800B12C, 0x0800B130, XV_ZERO },
	{ 0x0800B130, 0x0800B134, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair magtect_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800A1AE, 0x0800D086 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm magtect_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x0800AD94, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD96, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080BEC7A, THUMB_CMP, 1, 0, 0x9, 0xB },   /* another of its family's (its NameID range's) CurAction 9 compared */
	{ 0x080BECA8, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BECBC, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BED1C, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BED72, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BEDD8, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BEE4E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BEEE6, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BEF16, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BEFCC, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BF000, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BF040, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
};
static const XvRange magtect_ranges[] = {
	{ 0x080BEC6C, 0x2FC, 0x301 },   /* BN4's ids 0x31-0x36, its own */
};
static const XvSoundCall magtect_sound_calls[] = {
	{ 0x080BEFAC, 0x381 },   /* its sound 0xb8 at the grown song table's slot 0x381, past a byte */
	{ 0x080BEF36, 0x202 },   /* its sound 0xf8 at the grown song table's slot 0x202, past a byte */
};
static const XvNumber magtect_numbers[] = {
	{ 0x080BEFDC, 0x04050301, 0x04050301 },   /* a collision region's spawn word (MagTect's: its ldr r4 at 0x080BEF94, then bl 0x080CD7E2, object_spawnCollisionRegion, whose twin BN6's 0x080C6BDA takes r4 the same), the form of 0x04050601; BN6's ROM holds the word too (0x080E4A44, 0x08101400) */
	{ 0x080BF060, 0x0405FF08, 0x0405FF08 },   /* a collision region's spawn word (MagTect's: its ldr r4 at 0x080BF052, then bl 0x080CD7E2, object_spawnCollisionRegion, BN6's twin 0x080C6BDA), the form of 0x0405FF01 */
};
static const XvRef magtect_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BEC29), OWN(0x080BED69), OWN(0x080BED85), OWN(0x080BEE6B),
};
static const XvSprite magtect_sprites[] = {
	{ 1, 0x09, 1, 0xCA, XV_LATE_ART + 0x9340, 0x3000 },   /* (LZ77 in BN4) */
};
static const XvId magtect_effects[] = { { 0x13, 0x92 }, { 0x14, 0x93 } };
static const XvSong magtect_songs[] = {
	{ 0xB8, 0x381, XV_LATE_ART + 0xC340, 0x840 },   /* its sound 0xb8, BN4's song copied (the grown song table's slot) */
	{ 0xF8, 0x202, XV_LATE_ART + 0xCB80, 0x40 },   /* its sound 0xf8, BN4's song copied (the grown song table's slot) */
};

static const XVirusFamily bn4_magtect = {
	.name = "MagTect (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x26,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 74,
	.first_id = XV_FIRST_ID + 0xFC,
	.home = XV_HOMES + 0x15000,
	.blocks = magtect_blocks, .nblocks = (int)(sizeof magtect_blocks / sizeof *magtect_blocks),
	.data = magtect_data, .ndata = (int)(sizeof magtect_data / sizeof *magtect_data),
	.calls = magtect_calls, .ncalls = (int)(sizeof magtect_calls / sizeof *magtect_calls),
	.imms = magtect_imms, .nimms = (int)(sizeof magtect_imms / sizeof *magtect_imms),
	.ranges = magtect_ranges, .nranges = (int)(sizeof magtect_ranges / sizeof *magtect_ranges),
	.sound_calls = magtect_sound_calls, .nsound_calls = (int)(sizeof magtect_sound_calls / sizeof *magtect_sound_calls),
	.numbers = magtect_numbers, .nnumbers = (int)(sizeof magtect_numbers / sizeof *magtect_numbers),
	.states = magtect_states, .nstates = (int)(sizeof magtect_states / sizeof *magtect_states),
	.hooks = { ENTERED(0x080BEBF7), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 3: MagTect's update past its pre-step, state and present (BN6's dispatcher runs each): its shake (0x080BF064): unless the battle is paused (0x08007948) or the can-move check says not (0x0800AD7E, copied), every fourth frame of its +0x20 its sprite's offsets +0x36 and +0x3E moved to a random pair of its table's signed bytes, kept at +0x64 and +0x68 */
	.struct1 = 0x08011AD4, .struct2 = 0x08011AD4,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x31, 0x32, 0x33, 0x34, 0x35, 0x36 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x06 },
	.sprites = magtect_sprites, .nsprites = (int)(sizeof magtect_sprites / sizeof *magtect_sprites),
	.effects = magtect_effects, .neffects = (int)(sizeof magtect_effects / sizeof *magtect_effects),
	.songs = magtect_songs, .nsongs = (int)(sizeof magtect_songs / sizeof *magtect_songs),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Spidy (its type 0x27 there, its enemy ids 79-84), as AI 75 with ids 0x302-0x307 ---- */

static const XvBlock spidy_blocks[] = {
	{ 0x080BF0E0, 0x080BF658, XV_LATE_CODE + 0x14F0, 0xB2609644u },
	{ 0x080D4D30, 0x080D4F40, XV_LATE_CODE + 0x1A70, 0x86F46E82u },
	{ 0x0800AD2A, 0x0800B12C, XV_LATE_CODE + 0x1C82, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0x2092, 0x7631C49Cu },
};
static const XvData spidy_data[] = {
	{ 0x080BF0E0, 0x080BF0F2, XV_ZERO },
	{ 0x080BF0F2, 0x080BF0F4, XV_RAW },
	{ 0x080BF0F4, 0x080BF13E, XV_ZERO },
	{ 0x080BF162, 0x080BF168, XV_ZERO },
	{ 0x080BF178, 0x080BF17C, XV_POOL },
	{ 0x080BF17C, 0x080BF1A0, XV_ZERO },
	{ 0x080BF1A0, 0x080BF1A4, XV_RAW },
	{ 0x080BF1B6, 0x080BF1B8, XV_RAW },
	{ 0x080BF1B8, 0x080BF1BC, XV_POOL },
	{ 0x080BF1BC, 0x080BF1C0, XV_TABLE },
	{ 0x080BF1CE, 0x080BF1D0, XV_RAW },
	{ 0x080BF1D0, 0x080BF1D4, XV_POOL },
	{ 0x080BF1D4, 0x080BF1DC, XV_TABLE },
	{ 0x080BF25A, 0x080BF25C, XV_RAW },
	{ 0x080BF25C, 0x080BF264, XV_POOL },
	{ 0x080BF286, 0x080BF288, XV_RAW },
	{ 0x080BF288, 0x080BF28C, XV_POOL },
	{ 0x080BF28C, 0x080BF2A4, XV_TABLE },
	{ 0x080BF40A, 0x080BF40C, XV_RAW },
	{ 0x080BF40C, 0x080BF410, XV_POOL },
	{ 0x080BF410, 0x080BF418, XV_TABLE },
	{ 0x080BF4AC, 0x080BF4B0, XV_POOL },
	{ 0x080BF4B0, 0x080BF4C8, XV_RAW },
	{ 0x080BF4C8, 0x080BF4D0, XV_POOL },
	{ 0x080BF4D0, 0x080BF4DC, XV_RAW },
	{ 0x080BF4DC, 0x080BF4E0, XV_POOL },
	{ 0x080BF4E0, 0x080BF4E8, XV_RAW },
	{ 0x080BF4E8, 0x080BF4F0, XV_POOL },
	{ 0x080BF4F0, 0x080BF4F4, XV_RAW },
	{ 0x080BF544, 0x080BF548, XV_POOL },
	{ 0x080BF5C6, 0x080BF5C8, XV_RAW },
	{ 0x080BF5C8, 0x080BF5CC, XV_POOL },
	{ 0x080BF5CC, 0x080BF5D2, XV_RAW },
	{ 0x080BF5E6, 0x080BF5E8, XV_RAW },
	{ 0x080BF5E8, 0x080BF5EC, XV_POOL },
	{ 0x080BF5EC, 0x080BF5F0, XV_RAW },
	{ 0x080BF5F0, 0x080BF5F4, XV_POOL },
	{ 0x080BF5F4, 0x080BF5F8, XV_RAW },
	{ 0x080BF64A, 0x080BF64C, XV_RAW },
	{ 0x080BF64C, 0x080BF650, XV_POOL },
	{ 0x080BF650, 0x080BF658, XV_RAW },
	{ 0x080D4D42, 0x080D4D44, XV_RAW },
	{ 0x080D4D44, 0x080D4D48, XV_POOL },
	{ 0x080D4D48, 0x080D4D54, XV_TABLE },
	{ 0x080D4E5E, 0x080D4E60, XV_RAW },
	{ 0x080D4E60, 0x080D4E68, XV_POOL },
	{ 0x080D4E68, 0x080D4E6C, XV_TABLE },
	{ 0x080D4E6C, 0x080D4E74, XV_RAW },
	{ 0x080D4EC4, 0x080D4F0C, XV_RAW },
	{ 0x080D4F0C, 0x080D4F10, XV_POOL },
	{ 0x080D4F10, 0x080D4F40, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair spidy_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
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
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080167C0, 0x0810A952 },   /* BN4's note of the enemy in one of three slots (0x0203BE40, its enemy record's +8 and +9 as an offset): BN6's virus init keeps its own (Billy's code audit took BN6's init whole) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080BF162, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CDCE4, 0x0801156A },   /* project:families-2, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm spidy_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080BF210, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BF23A, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BF26E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BF2D2, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BF2EC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BF30C, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BF37C, THUMB_MOVS, 4, 0, 0x14, 0x93 },   /* its effect: 0x14 in BN4, 0x93 in BN6 (moved) */
	{ 0x080BF3A2, THUMB_MOVS, 4, 0, 0x13, 0x92 },   /* its effect: 0x13 in BN4, 0x92 in BN6 (moved) */
	{ 0x080BF3EE, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080D4D70, THUMB_MOVS, 2, 0, 0x1C, 0xBD },   /* its object's sprite: list 4 0x1c in BN4, list 4 0xbd in BN6 (copied) */
	{ 0x080D4E18, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D4E48, THUMB_MOVS, 4, 0, 0xF, 0x97 },   /* its effect: 0xf in BN4, 0x97 in BN6 (moved) */
	{ 0x080D4E4E, THUMB_MOVS, 0, 0, 0x70, 0x3A },   /* its sound 0x70: BN4's copied into BN6's empty slot 0x3a, on its player 9 */
	{ 0x080D4EA0, THUMB_MOVS, 0, 0, 0x3D, 0xC9 },   /* its object's type 0x3d: moved, the dispatch's 0xc9 */
	{ 0x080D4EB0, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvRange spidy_ranges[] = {
	{ 0x080BF608, 0x302, 0x307 },   /* BN4's ids 0x4f-0x54, its own */
	{ 0x080BF1EA, 0x302, 0x307 },   /* BN4's ids 0x4f-0x54, its own */
};
static const XvSoundCall spidy_sound_calls[] = {
	{ 0x080BF2DA, 0x382 },   /* its sound 0xf6 at the grown song table's slot 0x382, past a byte */
	{ 0x080D4DF0, 0x1DE },   /* its sound 0xf7 at the grown song table's slot 0x1de, past a byte */
};
static const XvNumber spidy_numbers[] = {
	{ 0x080BF178, 0x080BF17C, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
	{ 0x080BF4EC, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
};
static const XvType spidy_types[] = {
	{ 3, 0xC9, XV_TYPE_MOVED, 0x3D },   /* BN4's third-kind 0x3d, moved, the dispatch's 0xc9 */
};
static const XvRef spidy_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BF1A5), OWN(0x080BF265), OWN(0x080BF279),
};
static const XvSprite spidy_sprites[] = {
	{ 1, 0x0E, 1, 0xCB, XV_LATE_ART + 0xCBC0, 0x3000 },   /* (LZ77 in BN4) */
	{ 4, 0x1C, 4, 0xBD, XV_LATE_ART + 0xFBC0, 0x800 },
};
static const XvId spidy_effects[] = { { 0x0F, 0x97 }, { 0x13, 0x92 }, { 0x14, 0x93 } };
static const XvSong spidy_songs[] = {
	{ 0xF6, 0x382, XV_LATE_ART + 0x103C0, 0xC40 },   /* its sound 0xf6, BN4's song copied (the grown song table's slot) */
	{ 0xF7, 0x1DE, XV_LATE_ART + 0x11000, 0xD00, 30 },   /* its sound 0xf7, BN4's song copied (the grown song table's slot), on BN6's player 30 */
};

static const XVirusFamily bn4_spidy = {
	.name = "Spidy (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x27,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 75,
	.first_id = XV_FIRST_ID + 0x102,
	.home = XV_HOMES + 0x15800,
	.blocks = spidy_blocks, .nblocks = (int)(sizeof spidy_blocks / sizeof *spidy_blocks),
	.data = spidy_data, .ndata = (int)(sizeof spidy_data / sizeof *spidy_data),
	.calls = spidy_calls, .ncalls = (int)(sizeof spidy_calls / sizeof *spidy_calls),
	.imms = spidy_imms, .nimms = (int)(sizeof spidy_imms / sizeof *spidy_imms),
	.ranges = spidy_ranges, .nranges = (int)(sizeof spidy_ranges / sizeof *spidy_ranges),
	.sound_calls = spidy_sound_calls, .nsound_calls = (int)(sizeof spidy_sound_calls / sizeof *spidy_sound_calls),
	.numbers = spidy_numbers, .nnumbers = (int)(sizeof spidy_numbers / sizeof *spidy_numbers),
	.types = spidy_types, .ntypes = (int)(sizeof spidy_types / sizeof *spidy_types),
	.states = spidy_states, .nstates = (int)(sizeof spidy_states / sizeof *spidy_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), COLLISION(0x080BF13F), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 5: Spidy's collision set-up with the existing collision in r0 (INIT_AGAIN), with its region 0x39, and its movement flags */
	.struct1 = 0x08011C3C, .struct2 = 0x08011C3C,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x06 },
	.sprites = spidy_sprites, .nsprites = (int)(sizeof spidy_sprites / sizeof *spidy_sprites),
	.effects = spidy_effects, .neffects = (int)(sizeof spidy_effects / sizeof *spidy_effects),
	.songs = spidy_songs, .nsongs = (int)(sizeof spidy_songs / sizeof *spidy_songs),
	.prestep = 0x080BF168,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Boomer (its type 0x18 there, its enemy ids 37-42), as AI 76 with ids 0x308-0x30d ---- */

static const XvBlock boomer_blocks[] = {
	{ 0x080BA7F4, 0x080BAD70, XV_LATE_CODE + 0x2100, 0xBD3EEDAEu },
	{ 0x080D3234, 0x080D3468, XV_LATE_CODE + 0x2680, 0x5EBC617Fu },
	{ 0x080D31EC, 0x080D3234, XV_LATE_CODE + 0x28C0, 0x9FE81DFDu },
	{ 0x0800AD2A, 0x0800B12C, XV_LATE_CODE + 0x2912, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0x2D22, 0x7631C49Cu },
	{ 0x080B52E4, 0x080B52EC, XV_LATE_CODE + 0x2D90, 0xF6607FB0u },
};
static const XvData boomer_data[] = {
	{ 0x080BA7F4, 0x080BA806, XV_ZERO },
	{ 0x080BA806, 0x080BA808, XV_RAW },
	{ 0x080BA808, 0x080BA86A, XV_ZERO },
	{ 0x080BA88E, 0x080BA894, XV_ZERO },
	{ 0x080BA8AE, 0x080BA8B0, XV_RAW },
	{ 0x080BA8B0, 0x080BA8B4, XV_POOL },
	{ 0x080BA8B4, 0x080BA8DC, XV_ZERO },
	{ 0x080BA95C, 0x080BA960, XV_POOL },
	{ 0x080BA960, 0x080BA968, XV_TABLE },
	{ 0x080BA976, 0x080BA978, XV_RAW },
	{ 0x080BA978, 0x080BA97C, XV_POOL },
	{ 0x080BA97C, 0x080BA984, XV_TABLE },
	{ 0x080BA9F6, 0x080BA9F8, XV_RAW },
	{ 0x080BA9F8, 0x080BA9FC, XV_POOL },
	{ 0x080BAA62, 0x080BAA64, XV_RAW },
	{ 0x080BAA64, 0x080BAA68, XV_POOL },
	{ 0x080BAA68, 0x080BAA78, XV_RAW },
	{ 0x080BAB02, 0x080BAB04, XV_RAW },
	{ 0x080BAB04, 0x080BAB08, XV_POOL },
	{ 0x080BAB2A, 0x080BAB2C, XV_RAW },
	{ 0x080BAB2C, 0x080BAB30, XV_POOL },
	{ 0x080BAB30, 0x080BAB38, XV_TABLE },
	{ 0x080BAB92, 0x080BAB94, XV_RAW },
	{ 0x080BAB94, 0x080BAB98, XV_POOL },
	{ 0x080BAB98, 0x080BABC8, XV_RAW },
	{ 0x080BABC8, 0x080BABCC, XV_POOL },
	{ 0x080BABCC, 0x080BABD8, XV_RAW },
	{ 0x080BAC42, 0x080BAC44, XV_RAW },
	{ 0x080BAC44, 0x080BAC48, XV_POOL },
	{ 0x080BAC56, 0x080BAC58, XV_RAW },
	{ 0x080BAC58, 0x080BAC5C, XV_POOL },
	{ 0x080BAC5C, 0x080BAC68, XV_TABLE },
	{ 0x080BACCC, 0x080BACD0, XV_POOL },
	{ 0x080BACD0, 0x080BACD8, XV_RAW },
	{ 0x080BACD8, 0x080BACDC, XV_POOL },
	{ 0x080BACDC, 0x080BACE8, XV_RAW },
	{ 0x080BAD64, 0x080BAD68, XV_POOL },
	{ 0x080BAD68, 0x080BAD70, XV_RAW },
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
	{ 0x080D344E, 0x080D3464, XV_RAW },
	{ 0x080D3464, 0x080D3468, XV_POOL },
	{ 0x080D31EC, 0x080D3234, XV_RAW },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair boomer_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007BE4, 0x0800A704 },   /* project:research, SAME */
	{ 0x08007C20, 0x0800A754 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009EE4, 0x0800CCBE },   /* project:thunder, DIFF (audited) */
	{ 0x0800A17A, 0x0800D048 },   /* project:spikey, DIFF (audited) */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800AB8A, 0x0800E2C2 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x08010560, 0x080D0B94 },   /* project:spikey, SAME */
	{ 0x080105BC, 0x08016CE8 },   /* project:research, SAME */
	{ 0x08010F08, 0x080175B8 },   /* project:windman, DIFF (audited) */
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
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080167C0, 0x0810A952 },   /* BN4's note of the enemy in one of three slots (0x0203BE40, its enemy record's +8 and +9 as an offset): BN6's virus init keeps its own (Billy's code audit took BN6's init whole) */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080B54B4, 0x0810A952 },   /* project:held chip, DIFF (audited) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080BA88E, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
};
static const XvImm boomer_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080BA902, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BA910, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BA930, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BAA50, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BAA7E, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BAB12, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BAB88, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BAC38, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BAD50, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BAD5A, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D3264, THUMB_MOVS, 2, 0, 0x14, 0xBC },   /* its object's sprite: list 4 0x14 in BN4, list 4 0xbc in BN6 (copied) */
	{ 0x080D3318, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D3434, THUMB_MOVS, 0, 0, 0x32, 0xC5 },   /* its object's type 0x32: moved, the dispatch's 0xc5 */
	{ 0x080D3444, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvRange boomer_ranges[] = {
	{ 0x080BA994, 0x308, 0x30D },   /* BN4's ids 0x25-0x2a, its own */
};
static const XvSoundCall boomer_sound_calls[] = {
	{ 0x080D32F4, 0x1DF },   /* its sound 0xab at the grown song table's slot 0x1df, past a byte */
};
static const XvNumber boomer_numbers[] = {
	{ 0x080BA8B0, 0x080BA8B4, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
};
static const XvType boomer_types[] = {
	{ 3, 0xC5, XV_TYPE_MOVED, 0x32 },   /* BN4's third-kind 0x32, moved, the dispatch's 0xc5 */
};
static const XvRef boomer_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), OWN(0x080BA91B), OWN(0x080BA8DD), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BA93B), OWN(0x080BAB09), OWN(0x080BAB1D), OWN(0x080BAC49),
};
static const XvSprite boomer_sprites[] = {
	{ 1, 0x07, 1, 0xCC, XV_LATE_ART + 0x11D00, 0x2000 },
	{ 4, 0x14, 4, 0xBC, XV_LATE_ART + 0x13D00, 0x1000 },
};
static const XvSong boomer_songs[] = {
	{ 0xAB, 0x1DF, XV_LATE_ART + 0x14D00, 0x1080 },   /* its sound 0xab, BN4's song copied (the grown song table's slot) */
};

static const XVirusFamily bn4_boomer = {
	.name = "Boomer (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x18,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 76,
	.first_id = XV_FIRST_ID + 0x108,
	.home = XV_HOMES + 0x16000,
	.blocks = boomer_blocks, .nblocks = (int)(sizeof boomer_blocks / sizeof *boomer_blocks),
	.data = boomer_data, .ndata = (int)(sizeof boomer_data / sizeof *boomer_data),
	.calls = boomer_calls, .ncalls = (int)(sizeof boomer_calls / sizeof *boomer_calls),
	.imms = boomer_imms, .nimms = (int)(sizeof boomer_imms / sizeof *boomer_imms),
	.ranges = boomer_ranges, .nranges = (int)(sizeof boomer_ranges / sizeof *boomer_ranges),
	.sound_calls = boomer_sound_calls, .nsound_calls = (int)(sizeof boomer_sound_calls / sizeof *boomer_sound_calls),
	.numbers = boomer_numbers, .nnumbers = (int)(sizeof boomer_numbers / sizeof *boomer_numbers),
	.types = boomer_types, .ntypes = (int)(sizeof boomer_types / sizeof *boomer_types),
	.states = boomer_states, .nstates = (int)(sizeof boomer_states / sizeof *boomer_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), ENTERED(0x080BA86B), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 5: Boomer's flag 1, initial direction in +7 from the starting row, and timer 120 at +0x22 */
	.struct1 = 0x08011A44, .struct2 = 0x08011A44,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 2, .flags = 0x06 },
	.sprites = boomer_sprites, .nsprites = (int)(sizeof boomer_sprites / sizeof *boomer_sprites),
	.songs = boomer_songs, .nsongs = (int)(sizeof boomer_songs / sizeof *boomer_songs),
	.prestep = 0x080BA894,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Dharma (its type 0x15 there, its enemy ids 61-66), as AI 77 with ids 0x30e-0x313 ---- */

static const XvBlock dharma_blocks[] = {
	{ 0x080B9B44, 0x080BA0AC, XV_LATE_CODE + 0x2DA0, 0x36AAD0C8u },
	{ 0x080D2788, 0x080D2B28, XV_LATE_CODE + 0x3310, 0x54BA89C5u },
	{ 0x080E4F5C, 0x080E503C, XV_LATE_CODE + 0x36B0, 0x12DCA5A7u },
	{ 0x080D2768, 0x080D2786, XV_LATE_CODE + 0x3790, 0x2393F975u },
	{ 0x0800AD2A, 0x0800B12C, XV_LATE_CODE + 0x37B2, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0x3BC2, 0x7631C49Cu },
	{ 0x080B52E4, 0x080B52EC, XV_LATE_CODE + 0x3C30, 0xF6607FB0u },
	{ 0x080B54D0, 0x080B54F4, XV_LATE_CODE + 0x3C40, 0xB6A58CE9u },
};
static const XvData dharma_data[] = {
	{ 0x080B9B44, 0x080B9B56, XV_ZERO },
	{ 0x080B9B56, 0x080B9B58, XV_RAW },
	{ 0x080B9B58, 0x080B9BCA, XV_ZERO },
	{ 0x080B9BE4, 0x080B9BE8, XV_POOL },
	{ 0x080B9BE8, 0x080B9C10, XV_ZERO },
	{ 0x080B9C52, 0x080B9C54, XV_RAW },
	{ 0x080B9C54, 0x080B9C58, XV_POOL },
	{ 0x080B9C58, 0x080B9C68, XV_TABLE },
	{ 0x080B9C76, 0x080B9C78, XV_RAW },
	{ 0x080B9C78, 0x080B9C7C, XV_POOL },
	{ 0x080B9C7C, 0x080B9C80, XV_TABLE },
	{ 0x080B9D80, 0x080B9D84, XV_POOL },
	{ 0x080B9DF2, 0x080B9DF4, XV_RAW },
	{ 0x080B9DF4, 0x080B9DFC, XV_POOL },
	{ 0x080B9E64, 0x080B9E78, XV_POOL },
	{ 0x080B9E78, 0x080B9EA0, XV_RAW },
	{ 0x080B9EA0, 0x080B9EA8, XV_POOL },
	{ 0x080B9ECA, 0x080B9ECC, XV_RAW },
	{ 0x080B9ECC, 0x080B9ED0, XV_POOL },
	{ 0x080B9ED0, 0x080B9ED8, XV_TABLE },
	{ 0x080B9F34, 0x080B9F38, XV_POOL },
	{ 0x080B9F38, 0x080B9F50, XV_RAW },
	{ 0x080B9F50, 0x080B9F54, XV_POOL },
	{ 0x080B9F54, 0x080B9F6C, XV_RAW },
	{ 0x080B9F6C, 0x080B9F70, XV_POOL },
	{ 0x080B9F70, 0x080B9F76, XV_RAW },
	{ 0x080B9FE2, 0x080B9FE4, XV_RAW },
	{ 0x080B9FE4, 0x080B9FE8, XV_POOL },
	{ 0x080B9FE8, 0x080B9FF4, XV_TABLE },
	{ 0x080BA080, 0x080BA084, XV_POOL },
	{ 0x080BA084, 0x080BA08C, XV_RAW },
	{ 0x080BA08C, 0x080BA090, XV_POOL },
	{ 0x080BA090, 0x080BA096, XV_RAW },
	{ 0x080BA0AA, 0x080BA0AC, XV_RAW },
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
	{ 0x0800AD54, 0x0800AF90, XV_ZERO },
	{ 0x0800AFBC, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
};
static const XvPair dharma_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002EAC, 0x08002E52 },   /* search, SAME */
	{ 0x08002F22, 0x08002ED0 },   /* search, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x08002FE2, 0x08002F90 },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x08003344, XV_SPAWN_4 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007BE4, 0x0800A704 },   /* project:research, SAME */
	{ 0x08007C20, 0x0800A754 },   /* project:research, SAME */
	{ 0x080090B8, 0x0800BF16 },   /* project:research, SAME */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009E98, 0x0800CC72 },   /* search, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009ED8, 0x0800CCB2 },   /* search, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F83C, 0x08015D80 },   /* project:research, SAME */
	{ 0x080104AC, 0x08016B02 },   /* project:research, DIFF (audited) */
	{ 0x080105BC, 0x08016CE8 },   /* project:research, SAME */
	{ 0x08012496, 0x08019892 },   /* project:research, DIFF (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x080129FC, 0x0801A00E },   /* project:thunder, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DB2, 0x0801A066 },   /* project:families-2, LAYOUT */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F74, 0x0801A140 },   /* project:thunder, LAYOUT */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x080B3C1A, 0x0810A952 },   /* project:volgear, DIFF (audited) */
	{ 0x080B54B4, 0x0810A952 },   /* project:held chip, DIFF (audited) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E50AE, 0x0810A952 },   /* project:volgear, DIFF (audited) */
};
static const XvCallIn dharma_calls_in[] = {
	{ 0x080D288C, 0x68806D68, XC4_COLL_PANEL_WORD },
};
static const XvImm dharma_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x0800AFB8, THUMB_STRB, 0, 1, 0xA, 0xC },   /* collision data +0xa in BN4, +0xc in BN6 */
	{ 0x080B9CC0, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080B9D52, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B9D6E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B9EB2, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B9F2A, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B9FCA, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BA0A0, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D27B0, THUMB_MOVS, 2, 0, 0x12, 0xBB },   /* its object's sprite: list 4 0x12 in BN4, list 4 0xbb in BN6 (copied) */
	{ 0x080D2854, THUMB_LDR, 0, 4, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D285E, THUMB_LDRH, 4, 4, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2872, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2874, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D287A, THUMB_LDRB, 1, 0, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080D28A0, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D28A2, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D28B0, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D2922, THUMB_STRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2924, THUMB_STRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D2990, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D2992, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D299C, THUMB_LDRB, 0, 2, 0x8, 0xA },   /* collision data +0x8 in BN4, +0xa in BN6 */
	{ 0x080D299E, THUMB_LDRB, 1, 2, 0x9, 0xB },   /* collision data +0x9 in BN4, +0xb in BN6 */
	{ 0x080D29AC, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D2A54, THUMB_LDRB, 1, 4, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080D2A72, THUMB_LDRB, 1, 4, 0x1, 0x3 },   /* a panel's side: BN4 +0x1, BN6 +0x3 */
	{ 0x080D2B0C, THUMB_MOVS, 0, 0, 0x2E, 0xC4 },   /* its object's type 0x2e: moved, the dispatch's 0xc4 */
	{ 0x080D2B1C, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080E5024, THUMB_MOVS, 0, 0, 0x28, 0xFF },   /* its object's type 0x28: moved, the dispatch's 0xff */
};
static const XvRange dharma_ranges[] = {
	{ 0x080B9CA8, 0x30E, 0x313 },   /* BN4's ids 0x3d-0x42, its own */
};
static const uint32_t dharma_sides[] = {
	0x0800AFB2,   /* its call to 0800AF90 (bn4_twins.SIDED): its left and right by the object's side, BN6's way */
};
static const XvSoundCall dharma_sound_calls[] = {
	{ 0x080D282C, 0x289 },   /* its sound 0xc0 at the grown song table's slot 0x289, past a byte */
	{ 0x080BA05C, 0x383 },   /* its sound 0xcb at the grown song table's slot 0x383, past a byte */
	{ 0x080D29CE, 0x28A },   /* its sound 0xcc at the grown song table's slot 0x28a, past a byte */
	{ 0x080D29E6, 0x28A },   /* its sound 0xcc at the grown song table's slot 0x28a, past a byte */
	{ 0x080D29F8, 0x28A },   /* its sound 0xcc at the grown song table's slot 0x28a, past a byte */
	{ 0x080D2A20, 0x28A },   /* its sound 0xcc at the grown song table's slot 0x28a, past a byte */
	{ 0x080D2A34, 0x28A },   /* its sound 0xcc at the grown song table's slot 0x28a, past a byte */
	{ 0x080D2A80, 0x28A },   /* its sound 0xcc at the grown song table's slot 0x28a, past a byte */
};
static const XvNumber dharma_numbers[] = {
	{ 0x080B9BE4, 0x080B9BE8, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
	{ 0x080D2B04, 0x00001210, 0x0000BB10 },   /* the puck sprite in its trail */
};
static const XvPair dharma_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvType dharma_types[] = {
	{ 3, 0xC4, XV_TYPE_MOVED, 0x2E },   /* BN4's third-kind 0x2e, moved, the dispatch's 0xc4 */
	{ 4, 0xFF, XV_TYPE_MOVED, 0x28 },   /* BN4's fourth-kind 0x28, moved, the dispatch's 0xff */
};
static const XvRef dharma_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), OWN(0x080B9C29), OWN(0x080B9C11), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080B9C41), OWN(0x080B9EA9), OWN(0x080B9EBD), OWN(0x080B9FD5),
};
static const XvSprite dharma_sprites[] = {
	{ 1, 0x0B, 1, 0xCD, XV_LATE_ART + 0x15D80, 0x3000 },   /* (LZ77 in BN4) */
	{ 4, 0x12, 4, 0xBB, XV_LATE_ART + 0x18D80, 0x800 },
};
static const XvId dharma_effects[] = { { 0x15, 0x90 } };
static const XvSong dharma_songs[] = {
	{ 0xC0, 0x289, XV_LATE_ART + 0x19580, 0x880 },   /* its sound 0xc0, BN4's song copied (the grown song table's slot) */
	{ 0xCB, 0x383, XV_LATE_ART + 0x19E00, 0xC80 },   /* its sound 0xcb, BN4's song copied (the grown song table's slot) */
	{ 0xCC, 0x28A, XV_LATE_ART + 0x1AA80, 0xC80 },   /* its sound 0xcc, BN4's song copied (the grown song table's slot) */
};

static const XVirusFamily bn4_dharma = {
	.name = "Dharma (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x15,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 77,
	.first_id = XV_FIRST_ID + 0x10E,
	.home = XV_HOMES + 0x16800,
	.blocks = dharma_blocks, .nblocks = (int)(sizeof dharma_blocks / sizeof *dharma_blocks),
	.data = dharma_data, .ndata = (int)(sizeof dharma_data / sizeof *dharma_data),
	.calls = dharma_calls, .ncalls = (int)(sizeof dharma_calls / sizeof *dharma_calls),
	.words = dharma_words, .nwords = (int)(sizeof dharma_words / sizeof *dharma_words),
	.calls_in = dharma_calls_in, .ncalls_in = (int)(sizeof dharma_calls_in / sizeof *dharma_calls_in),
	.imms = dharma_imms, .nimms = (int)(sizeof dharma_imms / sizeof *dharma_imms),
	.ranges = dharma_ranges, .nranges = (int)(sizeof dharma_ranges / sizeof *dharma_ranges),
	.sides = dharma_sides, .nsides = (int)(sizeof dharma_sides / sizeof *dharma_sides),
	.sound_calls = dharma_sound_calls, .nsound_calls = (int)(sizeof dharma_sound_calls / sizeof *dharma_sound_calls),
	.numbers = dharma_numbers, .nnumbers = (int)(sizeof dharma_numbers / sizeof *dharma_numbers),
	.types = dharma_types, .ntypes = (int)(sizeof dharma_types / sizeof *dharma_types),
	.states = dharma_states, .nstates = (int)(sizeof dharma_states / sizeof *dharma_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	.struct1 = 0x08011B64, .struct2 = 0x08011B64,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x08 },
	.sprites = dharma_sprites, .nsprites = (int)(sizeof dharma_sprites / sizeof *dharma_sprites),
	.effects = dharma_effects, .neffects = (int)(sizeof dharma_effects / sizeof *dharma_effects),
	.songs = dharma_songs, .nsongs = (int)(sizeof dharma_songs / sizeof *dharma_songs),
	.prestep = 0x080B9BCA,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Weather (its type 0x1f there, its enemy ids 73-78), as AI 78 with ids 0x314-0x319 ---- */

static const XvBlock weather_blocks[] = {
	{ 0x080BCA20, 0x080BD094, XV_LATE_CODE + 0x3C70, 0x805CCD91u },
	{ 0x08009EF6, 0x08009F40, XV_LATE_CODE + 0x42F2, 0xCD4907E6u },
	{ 0x0800AD2A, 0x0800B12C, XV_LATE_CODE + 0x4342, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0x4752, 0x7631C49Cu },
	{ 0x080B450C, 0x080B4566, XV_LATE_CODE + 0x47C0, 0xA3479A29u },
};
static const XvData weather_data[] = {
	{ 0x080BCA20, 0x080BCA32, XV_ZERO },
	{ 0x080BCA32, 0x080BCA34, XV_RAW },
	{ 0x080BCA34, 0x080BCA46, XV_ZERO },
	{ 0x080BCAA4, 0x080BCAAA, XV_ZERO },
	{ 0x080BCB06, 0x080BCB08, XV_RAW },
	{ 0x080BCB08, 0x080BCB0C, XV_POOL },
	{ 0x080BCB0C, 0x080BCB40, XV_ZERO },
	{ 0x080BCB52, 0x080BCB54, XV_RAW },
	{ 0x080BCB54, 0x080BCB58, XV_POOL },
	{ 0x080BCB58, 0x080BCB5C, XV_TABLE },
	{ 0x080BCB6A, 0x080BCB6C, XV_RAW },
	{ 0x080BCB6C, 0x080BCB70, XV_POOL },
	{ 0x080BCB70, 0x080BCB7C, XV_TABLE },
	{ 0x080BCB9C, 0x080BCBA0, XV_POOL },
	{ 0x080BCBA0, 0x080BCBA6, XV_RAW },
	{ 0x080BCC5A, 0x080BCC5C, XV_RAW },
	{ 0x080BCC5C, 0x080BCC60, XV_POOL },
	{ 0x080BCCF8, 0x080BCD00, XV_POOL },
	{ 0x080BCDD2, 0x080BCDD4, XV_RAW },
	{ 0x080BCDD4, 0x080BCDD8, XV_POOL },
	{ 0x080BCDD8, 0x080BCDDC, XV_RAW },
	{ 0x080BCE0E, 0x080BCE10, XV_RAW },
	{ 0x080BCE10, 0x080BCE14, XV_POOL },
	{ 0x080BCE14, 0x080BCE1C, XV_TABLE },
	{ 0x080BCEE2, 0x080BCEE4, XV_RAW },
	{ 0x080BCEE4, 0x080BCEE8, XV_POOL },
	{ 0x080BCEE8, 0x080BCEEE, XV_RAW },
	{ 0x080BCEFC, 0x080BCF00, XV_POOL },
	{ 0x080BCF00, 0x080BCF08, XV_TABLE },
	{ 0x080BCF6E, 0x080BCF70, XV_RAW },
	{ 0x080BCF70, 0x080BCF74, XV_POOL },
	{ 0x080BCF74, 0x080BCF80, XV_TABLE },
	{ 0x080BD02E, 0x080BD030, XV_RAW },
	{ 0x080BD030, 0x080BD034, XV_POOL },
	{ 0x080BD034, 0x080BD03C, XV_RAW },
	{ 0x080BD03C, 0x080BD040, XV_POOL },
	{ 0x080BD040, 0x080BD058, XV_POOL },
	{ 0x080BD058, 0x080BD072, XV_RAW },
	{ 0x08009F3C, 0x08009F40, XV_POOL },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
	{ 0x080B455E, 0x080B4560, XV_ZERO },
	{ 0x080B4560, 0x080B4564, XV_POOL },
	{ 0x080B4564, 0x080B4566, XV_RAW },
};
static const XvPair weather_calls[] = {
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x0810A952 },   /* BN6 has loaded Weather's sprite already, AIMED (audited) */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009DA0, 0x0800CBD8 },   /* project:families-2, DIFF (audited) */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800F902, 0x08015E46 },   /* project:research, SAME */
	{ 0x08012496, 0x0801A074 },   /* the collision BN6 already allocated, as Melody's, AIMED (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x08015ABC, 0x0801DC7C },   /* project:mettaur, DIFF (audited) */
	{ 0x08015AF4, 0x0801DD34 },   /* project:weather, DIFF (audited) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080BCAA4, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080D3B42, XC4_CODE + 0xA176 },   /* the breaths' spawner (third kind 0x36), installed by the chips */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvImm weather_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x080BCAAC, THUMB_CMP, 0, 0, 0x6, 0x8 },   /* its CurAction 6 compared */
	{ 0x080BCBB8, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
	{ 0x080BCBE0, THUMB_CMP, 1, 0, 0x9, 0xB },   /* another of its family's (its NameID range's) CurAction 9 compared */
	{ 0x080BCBE4, THUMB_CMP, 1, 0, 0xB, 0xD },   /* another of its family's (its NameID range's) CurAction 11 compared */
	{ 0x080BCC0E, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BCC4C, THUMB_MOVS, 0, 0, 0xB, 0xD },   /* CurAction 11 written */
	{ 0x080BCD10, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BCD60, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080BCD76, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BCDBA, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BCE24, THUMB_CMP, 0, 0, 0x7, 0x9 },   /* its CurAction 7 compared */
	{ 0x080BCE80, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BCED8, THUMB_MOVS, 0, 0, 0xA, 0xC },   /* CurAction 10 written */
	{ 0x080BCF2C, THUMB_CMP, 2, 0, 0x7, 0x9 },   /* its CurAction 7 compared */
	{ 0x080BCF52, THUMB_CMP, 0, 0, 0xA, 0xC },   /* its CurAction 10 compared */
	{ 0x080BCF56, THUMB_MOVS, 0, 0, 0x9, 0xB },   /* CurAction 9 written */
	{ 0x080BCFCA, THUMB_MOVS, 4, 0, 0x2F, 0x8E },   /* its effect: 0x2f in BN4, 0x8e in BN6 (moved) */
	{ 0x080BD08A, THUMB_MOVS, 0, 0, 0xC, 0xE },   /* CurAction 12 written */
};
static const XvRange weather_ranges[] = {
	{ 0x080BCBD2, 0x314, 0x319 },   /* BN4's ids 0x49-0x4e, its own */
};
static const XvNumber weather_numbers[] = {
	{ 0x080BCB08, 0x080BCB0C, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
	{ 0x080BCDD4, 0x08000000, 0x08000000 },   /* the flags its hits left it, tested for one bit (SparkMan's object, 0x080D16E8-0x080D16EC: its collision data's +0x54, BN6's +0x70): a bit of 0x0A800000 below, a word of both games' collision masks' tables alike */
};
static const XvPair weather_words[] = {
	{ 0x080125B0, 0x08019B78 },   /* the panels' patterns (24 pointers to lists of signed column and row offsets, 0x7F ending each), 0x08009EF6's and BN6's 0x0800CCD4's: every pattern the same, compared list by list */
};
static const XvRef weather_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BCB41), OWN(0x080BCD1B), OWN(0x080BCE01), OWN(0x080BCF61), OWN(0x080BCD81), OWN(0x080BCEEF), OWN(0x080BCDDD),
};
static const XvSprite weather_sprites[] = {
	{ 1, 0x0D, 1, 0xCE, XV_LATE_ART + 0x1B700, 0x3000 },   /* (LZ77 in BN4) */
	{ 4, 0x1B, 5, 0x97, XV_LATE_ART + 0x1E700, 0x1900 },
};
static const XvId weather_effects[] = { { 0x15, 0x90 }, { 0x2F, 0x8E }, { 0x30, 0x78 }, { 0x31, 0x79 }, { 0x32, 0x7A }, { 0x33, 0x7B }, { 0x34, 0x7C }, { 0x35, 0x7D }, { 0x36, 0x7E }, { 0x37, 0x7F } };

static const XVirusFamily bn4_weather = {
	.name = "Weather (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x1F,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 78,
	.first_id = XV_FIRST_ID + 0x114,
	.home = XV_HOMES + 0x17000,
	.blocks = weather_blocks, .nblocks = (int)(sizeof weather_blocks / sizeof *weather_blocks),
	.data = weather_data, .ndata = (int)(sizeof weather_data / sizeof *weather_data),
	.calls = weather_calls, .ncalls = (int)(sizeof weather_calls / sizeof *weather_calls),
	.words = weather_words, .nwords = (int)(sizeof weather_words / sizeof *weather_words),
	.imms = weather_imms, .nimms = (int)(sizeof weather_imms / sizeof *weather_imms),
	.ranges = weather_ranges, .nranges = (int)(sizeof weather_ranges / sizeof *weather_ranges),
	.numbers = weather_numbers, .nnumbers = (int)(sizeof weather_numbers / sizeof *weather_numbers),
	.states = weather_states, .nstates = (int)(sizeof weather_states / sizeof *weather_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), ENTERED(0x080BCA47), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 5: Weather's height at +0x3c, 180 above the ground at entry */
	.struct1 = 0x08011BF4, .struct2 = 0x08011BF4,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x06 },
	.sprites = weather_sprites, .nsprites = (int)(sizeof weather_sprites / sizeof *weather_sprites),
	.effects = weather_effects, .neffects = (int)(sizeof weather_effects / sizeof *weather_effects),
	.prestep = 0x080BCAAA,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Moloko (its type 0x7 there, its enemy ids 97-102), as AI 79 with ids 0x31a-0x31f ---- */

static const XvBlock moloko_blocks[] = {
	{ 0x080B5C84, 0x080B6208, XV_LATE_CODE + 0x4820, 0x591E4729u },
	{ 0x0800AD2A, 0x0800B12C, XV_LATE_CODE + 0x4DB2, 0x793106FEu },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0x51C2, 0x7631C49Cu },
	{ 0x08013234, 0x08013464, XV_LATE_CODE + 0x5230, 0x70D007D9u },
};
static const XvData moloko_data[] = {
	{ 0x080B5C84, 0x080B5CC8, XV_ZERO },
	{ 0x080B5D1A, 0x080B5D1C, XV_RAW },
	{ 0x080B5D1C, 0x080B5D20, XV_POOL },
	{ 0x080B5D20, 0x080B5D26, XV_RAW },
	{ 0x080B5D26, 0x080B5D2C, XV_ZERO },
	{ 0x080B5D40, 0x080B5D44, XV_POOL },
	{ 0x080B5D44, 0x080B5D68, XV_ZERO },
	{ 0x080B5D68, 0x080B5D6C, XV_RAW },
	{ 0x080B5D94, 0x080B5D98, XV_POOL },
	{ 0x080B5D98, 0x080B5D9C, XV_TABLE },
	{ 0x080B5DC4, 0x080B5DC8, XV_POOL },
	{ 0x080B5DC8, 0x080B5DCE, XV_RAW },
	{ 0x080B5E5C, 0x080B5E64, XV_POOL },
	{ 0x080B5E72, 0x080B5E74, XV_RAW },
	{ 0x080B5E74, 0x080B5E78, XV_POOL },
	{ 0x080B5E78, 0x080B5E88, XV_TABLE },
	{ 0x080B5EF0, 0x080B5EF4, XV_POOL },
	{ 0x080B5EF4, 0x080B5F0C, XV_RAW },
	{ 0x080B5FF0, 0x080B5FF8, XV_RAW },
	{ 0x080B5FF8, 0x080B5FFC, XV_POOL },
	{ 0x080B609A, 0x080B609C, XV_RAW },
	{ 0x080B609C, 0x080B60A8, XV_POOL },
	{ 0x080B60F2, 0x080B60F4, XV_RAW },
	{ 0x080B60F4, 0x080B60F8, XV_POOL },
	{ 0x080B60F8, 0x080B6108, XV_TABLE },
	{ 0x0800AD54, 0x0800B128, XV_ZERO },
	{ 0x0800B128, 0x0800B12C, XV_POOL },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
	{ 0x0801324A, 0x08013460, XV_ZERO },
	{ 0x08013460, 0x08013464, XV_POOL },
};
static const XvPair moloko_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08001B16, 0x08001532 },   /* project:research, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009ABC, 0x0800C90A },   /* project:billy, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009EAC, 0x0800CC86 },   /* project:research, SAME */
	{ 0x0800A0D8, 0x0800CFDC },   /* project:research, SAME */
	{ 0x0800A192, 0x0800D06A },   /* project:research, SAME */
	{ 0x0800AB20, 0x0800E258 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB74, 0x0800E2AC },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AE30, 0x0800E708 },   /* project:research, SAME */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800AFDA, 0x0800E9FA },   /* project:moloko, DIFF (audited) */
	{ 0x080105BC, 0x08016CE8 },   /* project:research, SAME */
	{ 0x08012496, 0x0801A074 },   /* the collision BN6 already allocated, as Melody's, AIMED (audited) */
	{ 0x080129AC, 0x08019FB4 },   /* project:research, DIFF (audited) */
	{ 0x08012D62, 0x0801A018 },   /* project:research, DIFF (audited) */
	{ 0x08012D9A, 0x0801A04C },   /* project:research, DIFF (audited) */
	{ 0x08012DC0, 0x0801A074 },   /* project:research, SAME */
	{ 0x08012DC8, 0x0801A07C },   /* project:research, SAME */
	{ 0x08012F44, 0x0801A0D4 },   /* project:research, DIFF (audited) */
	{ 0x08012F82, 0x0801A152 },   /* project:research, LAYOUT */
	{ 0x08012F8C, 0x0801A15C },   /* project:research, LAYOUT */
	{ 0x08012F96, 0x0801A166 },   /* project:research, LAYOUT */
	{ 0x08012FA6, 0x0801A176 },   /* project:moloko, LAYOUT (audited) */
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013C48, 0x08148864 },   /* its pre-step's way on: a bx r0 of BN6's, r0 BN6's state step, AIMED (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080B5D26, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
};
static const XvCallIn moloko_calls_in[] = {
	{ 0x080B5E04, 0x29008D19, XV_DAMAGE_COMPARE },
};
static const XvImm moloko_imms[] = {
	{ 0x0800AD40, THUMB_LDRB, 1, 0, 0x0, 0x2 },   /* a panel's type: BN4 +0, BN6 +2 */
	{ 0x0800AD42, THUMB_CMP, 1, 0, 0xA, 0x11 },   /* BN4's panel type 0xa, BN6's 0x11 */
	{ 0x08013246, THUMB_STRH, 0, 3, 0x10, 0x1C },   /* collision data +0x10 in BN4, +0x1c in BN6 */
	{ 0x080B5D78, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B5D9E, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080B5F46, THUMB_MOVS, 4, 0, 0x1, 0x80 },   /* its effect: 0x1 in BN4, 0x80 in BN6 (moved) */
	{ 0x080B5FAC, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B6036, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080B60DA, THUMB_MOVS, 4, 0, 0x1, 0x80 },   /* its effect: 0x1 in BN4, 0x80 in BN6 (moved) */
	{ 0x080B6148, THUMB_MOVS, 4, 0, 0x16, 0x91 },   /* its effect: 0x16 in BN4, 0x91 in BN6 (moved) */
	{ 0x080B615E, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080B617E, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080B61C4, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
};
static const XvRange moloko_ranges[] = {
	{ 0x080B61D8, 0x31A, 0x31F },   /* BN4's ids 0x61-0x66, its own */
};
static const XvSoundCall moloko_sound_calls[] = {
	{ 0x080B5E22, 0x385 },   /* its sound 0xc5 at the grown song table's slot 0x385, past a byte */
	{ 0x080B5EB2, 0x384 },   /* its sound 0xc6 at the grown song table's slot 0x384, past a byte */
	{ 0x080B5ED6, 0x1E0 },   /* its sound 0xc7 at the grown song table's slot 0x1e0, past a byte */
	{ 0x080B6078, 0x1E0 },   /* its sound 0xc7 at the grown song table's slot 0x1e0, past a byte */
};
static const XvNumber moloko_numbers[] = {
	{ 0x080B5D40, 0x080B5D44, 0x0810A349 },   /* its pre-step's way on: BN6's state step, not its state table */
	{ 0x080B60A0, 0x03800000, 0x03800000 },   /* a panel's flags it may not have (object_checkPanelParameters' r3, BN6's 0x0800CC86 the same body): 0x0B800000's bits but 0x08000000 (GutsMan's objects, 0x080D07C4) */
	{ 0x080B60A4, 0x04000000, 0x04000000 },   /* the panel alliance bit tested by Moloko at 0x080B605C */
};
static const XvRef moloko_states[] = {
	BN6(0x08016381), BN6(0x080165B9), BN6(0x080165C3), BN6(0x080166AF), BN6(0x08016B03), OWN(0x080B5D6D), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080B5D83), OWN(0x080B5E65), OWN(0x080B60E5),
};
static const XvSprite moloko_sprites[] = {
	{ 1, 0x11, 1, 0xCF, XV_LATE_ART + 0x20000, 0x4000 },
	{ 5, 0x02, 5, 0x96, XV_LATE_ART + 0x24000, 0x1300 },
};
static const XvId moloko_effects[] = { { 0x01, 0x80 }, { 0x15, 0x90 }, { 0x16, 0x91 } };
static const XvSong moloko_songs[] = {
	{ 0xC5, 0x385, XV_LATE_ART + 0x25300, 0x40 },   /* its sound 0xc5, BN4's song copied (the grown song table's slot) */
	{ 0xC6, 0x384, XV_LATE_ART + 0x25340, 0x40 },   /* its sound 0xc6, BN4's song copied (the grown song table's slot) */
	{ 0xC7, 0x1E0, XV_LATE_ART + 0x25380, 0x40 },   /* its sound 0xc7, BN4's song copied (the grown song table's slot) */
};

static const XVirusFamily bn4_moloko = {
	.name = "Moloko (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x07,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 79,
	.first_id = XV_FIRST_ID + 0x11A,
	.home = XV_HOMES + 0x17800,
	.blocks = moloko_blocks, .nblocks = (int)(sizeof moloko_blocks / sizeof *moloko_blocks),
	.data = moloko_data, .ndata = (int)(sizeof moloko_data / sizeof *moloko_data),
	.calls = moloko_calls, .ncalls = (int)(sizeof moloko_calls / sizeof *moloko_calls),
	.calls_in = moloko_calls_in, .ncalls_in = (int)(sizeof moloko_calls_in / sizeof *moloko_calls_in),
	.imms = moloko_imms, .nimms = (int)(sizeof moloko_imms / sizeof *moloko_imms),
	.ranges = moloko_ranges, .nranges = (int)(sizeof moloko_ranges / sizeof *moloko_ranges),
	.sound_calls = moloko_sound_calls, .nsound_calls = (int)(sizeof moloko_sound_calls / sizeof *moloko_sound_calls),
	.numbers = moloko_numbers, .nnumbers = (int)(sizeof moloko_numbers / sizeof *moloko_numbers),
	.states = moloko_states, .nstates = (int)(sizeof moloko_states / sizeof *moloko_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), ENTERED(0x080B5CC9), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 5: Moloko sets +0x2E, then its collision, guard, animation and flag 0x40 */
	.struct1 = 0x08011D14, .struct2 = 0x08011D14,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x61, 0x62, 0x63, 0x64, 0x65, 0x66 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 1, .flags = 0x00 },
	.sprites = moloko_sprites, .nsprites = (int)(sizeof moloko_sprites / sizeof *moloko_sprites),
	.effects = moloko_effects, .neffects = (int)(sizeof moloko_effects / sizeof *moloko_effects),
	.songs = moloko_songs, .nsongs = (int)(sizeof moloko_songs / sizeof *moloko_songs),
	.prestep = 0x080B5D2C,   /* its update's own work on, run as its pre-step (bn4_twins.PRESTEP) */
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
/* ---- BN4's Gaia (its type 0x1b there, its enemy ids 19-24), as AI 80 with ids 0x320-0x325 ---- */

static const XvBlock gaia_blocks[] = {
	{ 0x080BB158, 0x080BB62C, XV_LATE_CODE + 0x5460, 0x5CCB6F0Au },
	{ 0x080DCC5C, 0x080DCDA8, XV_LATE_CODE + 0x5940, 0x634EDF1Eu },
	{ 0x080D08BC, 0x080D0A74, XV_LATE_CODE + 0x5A90, 0xF86F0AAEu },
	{ 0x08010736, 0x0801079C, XV_LATE_CODE + 0x5C52, 0x7631C49Cu },
	{ 0x080B52E4, 0x080B52EC, XV_LATE_CODE + 0x5CC0, 0xF6607FB0u },
	{ 0x080B54D0, 0x080B54F4, XV_LATE_CODE + 0x5CD0, 0xB6A58CE9u },
	{ 0x080D06BE, 0x080D07C4, XV_LATE_CODE + 0x5D02, 0x158FD9F4u },
};
static const XvData gaia_data[] = {
	{ 0x080BB158, 0x080BB16A, XV_ZERO },
	{ 0x080BB16A, 0x080BB16C, XV_RAW },
	{ 0x080BB16C, 0x080BB18C, XV_ZERO },
	{ 0x080BB1D6, 0x080BB210, XV_ZERO },
	{ 0x080BB24A, 0x080BB24C, XV_RAW },
	{ 0x080BB24C, 0x080BB250, XV_POOL },
	{ 0x080BB250, 0x080BB264, XV_TABLE },
	{ 0x080BB272, 0x080BB274, XV_RAW },
	{ 0x080BB274, 0x080BB278, XV_POOL },
	{ 0x080BB278, 0x080BB27C, XV_TABLE },
	{ 0x080BB3D6, 0x080BB3D8, XV_RAW },
	{ 0x080BB3D8, 0x080BB3E0, XV_POOL },
	{ 0x080BB420, 0x080BB424, XV_POOL },
	{ 0x080BB424, 0x080BB42A, XV_RAW },
	{ 0x080BB438, 0x080BB43C, XV_POOL },
	{ 0x080BB43C, 0x080BB44C, XV_TABLE },
	{ 0x080BB584, 0x080BB588, XV_POOL },
	{ 0x080BB588, 0x080BB590, XV_RAW },
	{ 0x080BB590, 0x080BB594, XV_POOL },
	{ 0x080BB594, 0x080BB59C, XV_RAW },
	{ 0x080BB59C, 0x080BB5A8, XV_POOL },
	{ 0x080BB60A, 0x080BB60C, XV_RAW },
	{ 0x080BB60C, 0x080BB610, XV_POOL },
	{ 0x080BB610, 0x080BB618, XV_RAW },
	{ 0x080BB618, 0x080BB61C, XV_POOL },
	{ 0x080BB61C, 0x080BB62C, XV_RAW },
	{ 0x080DCC6A, 0x080DCC6C, XV_RAW },
	{ 0x080DCC6C, 0x080DCC70, XV_POOL },
	{ 0x080DCC70, 0x080DCC7C, XV_TABLE },
	{ 0x080DCD8E, 0x080DCDA4, XV_RAW },
	{ 0x080DCDA4, 0x080DCDA8, XV_POOL },
	{ 0x080D08CA, 0x080D08CC, XV_RAW },
	{ 0x080D08CC, 0x080D08D0, XV_POOL },
	{ 0x080D08D0, 0x080D08DC, XV_TABLE },
	{ 0x080D0990, 0x080D0994, XV_POOL },
	{ 0x080D0994, 0x080D0998, XV_TABLE },
	{ 0x080D09E4, 0x080D09E8, XV_POOL },
	{ 0x080D0A1C, 0x080D0A20, XV_POOL },
	{ 0x080D0A20, 0x080D0A40, XV_RAW },
	{ 0x080D0A5E, 0x080D0A74, XV_RAW },
	{ 0x0801077A, 0x08010798, XV_ZERO },
	{ 0x08010798, 0x0801079C, XV_POOL },
	{ 0x080D07B0, 0x080D07B4, XV_POOL },
	{ 0x080D07B4, 0x080D07C4, XV_RAW },
};
static const XvPair gaia_calls[] = {
	{ 0x08000560, 0x080005CC },   /* project:research, SAME */
	{ 0x08000AAA, 0x08000C72 },   /* project:research, SAME */
	{ 0x08001B00, 0x0800151C },   /* project:gutsman, SAME */
	{ 0x0800283C, 0x080026A4 },   /* project:research, SAME */
	{ 0x0800285C, 0x080026C4 },   /* project:after-state, SAME */
	{ 0x0800287C, 0x080026E4 },   /* project:research, SAME */
	{ 0x08002DEC, 0x08002D80 },   /* project:research, SAME */
	{ 0x08002E10, 0x08002DA4 },   /* project:research, SAME */
	{ 0x08002E56, 0x08002DEA },   /* project:research, SAME */
	{ 0x08002E96, 0x08002E3C },   /* project:research, SAME */
	{ 0x08002FAE, 0x08002F5C },   /* project:research, SAME */
	{ 0x080032F0, XV_SPAWN_3 },   /* the dispatch's spawner */
	{ 0x080033D4, 0x08003458 },   /* project:research, SAME */
	{ 0x08007948, 0x0800A098 },   /* project:research, SAME */
	{ 0x08007A12, 0x0800A18E },   /* project:research, SAME */
	{ 0x08007BE4, 0x0800A704 },   /* project:research, SAME */
	{ 0x08007C20, 0x0800A754 },   /* project:research, SAME */
	{ 0x080090B8, 0x0800BF16 },   /* project:research, SAME */
	{ 0x08009A86, 0x0800C8F8 },   /* project:research, LAYOUT */
	{ 0x08009AEC, 0x0800C938 },   /* project:gutsman, DIFF (audited) */
	{ 0x08009E8C, 0x0800CC66 },   /* project:research, SAME */
	{ 0x08009ECC, 0x0800CCA6 },   /* project:gutsman, SAME */
	{ 0x08009FC4, 0x0800CE64 },   /* project:research, SAME */
	{ 0x0800AB3E, 0x0800E276 },   /* project:research, SAME */
	{ 0x0800AB64, 0x0800E29C },   /* project:research, SAME */
	{ 0x0800AB88, 0x0800E2C0 },   /* project:research, SAME */
	{ 0x0800ACA6, 0x0800E456 },   /* project:research, DIFF (audited) */
	{ 0x0800AFBC, 0x0800E9DC },   /* project:billy, DIFF (audited) */
	{ 0x0800C456, 0x080103BC },   /* project:gutsman, DIFF (audited) */
	{ 0x0801014C, 0x080165C2 },   /* project:families-2, DIFF (audited) */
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
	{ 0x08012FB0, 0x0801A180 },   /* project:after-state, LAYOUT */
	{ 0x08013212, 0x0801A258 },   /* project:gutsman, LAYOUT */
	{ 0x08013444, 0x0801A4D0 },   /* project:burnerman, DIFF (audited) */
	{ 0x080143A8, 0x0801BB1C },   /* project:billy, DIFF (audited) */
	{ 0x080143CA, 0x0801BB46 },   /* project:research, LAYOUT */
	{ 0x080143FC, 0x0801BBAC },   /* project:thunder, DIFF (audited) */
	{ 0x080167C0, 0x0810A952 },   /* BN4's note of the enemy in one of three slots (0x0203BE40, its enemy record's +8 and +9 as an offset): BN6's virus init keeps its own (Billy's code audit took BN6's init whole) */
	{ 0x080190D0, 0x08021AA4 },   /* project:billy, SAME */
	{ 0x0802608C, 0x080302A8 },   /* project:research, SAME */
	{ 0x08044AEC, 0x080011EC },   /* project:billy, DIFF (audited) */
	{ 0x080B3878, 0x0800EC48 },   /* project:research, SAME */
	{ 0x080B54B4, 0x0810A952 },   /* project:held chip, DIFF (audited) */
	{ 0x080B6568, 0x0800EBD4 },   /* project:billy, DIFF (audited) */
	{ 0x080BB1D6, 0x0810A952 },   /* its update: BN6's dispatcher runs its state and present, its own step is hook 3 */
	{ 0x080CD7E2, 0x080C6BDA },   /* project:research, DIFF (audited) */
	{ 0x080E18EE, 0x080E1932 },   /* project:research, SAME */
	{ 0x080E29F8, 0x080E23C0 },   /* search, SAME */
	{ 0x080E3FE4, 0x0810A952 },   /* project:held chip, DIFF (audited) */
	{ 0x080E407A, 0x0810A952 },   /* project:families-2, DIFF (audited) */
	{ 0x080E4CA6, 0x0810A952 },   /* project:held chip, DIFF (audited) */
};
static const XvCallIn gaia_calls_in[] = {
	{ 0x080BB1AA, 0xF974F757, XV_REUSE_COLLISION },
	{ 0x080D06E4, 0x7DEA9E08, XV_GAIA_ROCK },
};
static const XvImm gaia_imms[] = {
	{ 0x080BB286, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BB2AC, THUMB_CMP, 2, 0, 0x8, 0xA },   /* another of its family's (its NameID range's) CurAction 8 compared */
	{ 0x080BB2B6, THUMB_MOVS, 0, 0, 0x8, 0xA },   /* CurAction 8 written */
	{ 0x080BB2EC, THUMB_MOVS, 0, 0, 0x7, 0x9 },   /* CurAction 7 written */
	{ 0x080BB416, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080BB568, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080BB5B4, THUMB_MOVS, 0, 0, 0x6, 0x8 },   /* CurAction 6 written */
	{ 0x080D06D2, THUMB_LSLS, 0, 0, 0x2, 0x4 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080D06D4, THUMB_ADDS, 0, 0, 0x44, 0xD0 },   /* a side's player read from the battle state: BN4 +0x44 a word each, BN6 +0xD0 0x10 bytes each */
	{ 0x080D06E6, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D072A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D079A, THUMB_LDRB, 2, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080D090A, THUMB_MOVS, 2, 0, 0xE, 0x7F },   /* its object's sprite: list 4 0xe in BN4, list 4 0x7f in BN6 (copied) */
	{ 0x080D0968, THUMB_LDR, 0, 1, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080D09D4, THUMB_MOVS, 4, 0, 0x15, 0x90 },   /* its effect: 0x15 in BN4, 0x90 in BN6 (moved) */
	{ 0x080D0A44, THUMB_MOVS, 0, 0, 0x1D, 0xC3 },   /* its object's type 0x1d: moved, the dispatch's 0xc3 */
	{ 0x080D0A54, THUMB_STRB, 3, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DCCF4, THUMB_LDR, 0, 7, 0x54, 0x70 },   /* collision data +0x54 in BN4, +0x70 in BN6 */
	{ 0x080DCD3E, THUMB_MOVS, 0, 0, 0x7C, 0xC2 },   /* its object's type 0x7c: moved, the dispatch's 0xc2 */
	{ 0x080DCD5C, THUMB_LDRB, 1, 5, 0x17, 0xE },   /* its element: BN4 +0x17, BN6 +0x0E */
	{ 0x080DCD5E, THUMB_STRB, 1, 0, 0x17, 0xE },   /* the object it spawned: element: BN4 +0x17, BN6 +0x0E */
};
static const XvRange gaia_ranges[] = {
	{ 0x080BB29E, 0x320, 0x325 },   /* BN4's ids 0x13-0x18, its own */
};
static const XvSoundCall gaia_sound_calls[] = {
	{ 0x080BB518, 0x243 },   /* its sound 0xa2 at the grown song table's slot 0x243, past a byte */
	{ 0x080D0A16, 0x312 },   /* its sound 0xa3 at the grown song table's slot 0x312, past a byte */
	{ 0x080BB4A4, 0x244 },   /* its sound 0x122 at the grown song table's slot 0x244, past a byte */
};
static const XvPair gaia_words[] = {
	{ 0x08010561, 0x080D0B95 },   /* project:spikey, SAME */
};
static const XvType gaia_types[] = {
	{ 3, 0xC3, XV_TYPE_MOVED, 0x1D },   /* BN4's third-kind 0x1d, moved, the dispatch's 0xc3 */
	{ 3, 0xC2, XV_TYPE_MOVED, 0x7C },   /* BN4's third-kind 0x7c, moved, the dispatch's 0xc2 */
};
static const XvRef gaia_states[] = {
	BN6(0x08016381), BN6(0x080165B9), OWN(0x080BB211), BN6(0x080166AF), BN6(0x08016B03), BN6(0x08016CE9), BN6(0x08016B37), BN6(0x08016B73), OWN(0x080BB229), OWN(0x080BB3E1), OWN(0x080BB42B),
};
static const XvSprite gaia_sprites[] = {
	{ 1, 0x04, 1, 0xD0, XV_LATE_ART + 0x253C0, 0x3000 },
	{ 4, 0x0E, 4, 0x7F, XV_LATE_ART + 0x283C0, 0x800 },
};
static const XvId gaia_effects[] = { { 0x15, 0x90 } };
static const XvSong gaia_songs[] = {
	{ 0xA2, 0x243, XV_LATE_ART + 0x28BC0, 0x22C0 },   /* its sound 0xa2, BN4's song copied (the grown song table's slot) */
	{ 0xA3, 0x312, XV_LATE_ART + 0x2AE80, 0x40 },   /* its sound 0xa3, BN4's song copied (the grown song table's slot) */
	{ 0x122, 0x244, XV_LATE_ART + 0x2AEC0, 0x80 },   /* its sound 0x122, BN4's song copied (the grown song table's slot) */
};

static const XVirusFamily bn4_gaia = {
	.name = "Gaia (BN4's)",
	.game = XROM_BN4_RED_SUN_US,
	.src_ai = 0x1B,   /* (its first-kind type: BN4 has no AI index) */
	.ai = 80,
	.first_id = XV_FIRST_ID + 0x120,
	.home = XV_HOMES + 0x18000,
	.blocks = gaia_blocks, .nblocks = (int)(sizeof gaia_blocks / sizeof *gaia_blocks),
	.data = gaia_data, .ndata = (int)(sizeof gaia_data / sizeof *gaia_data),
	.calls = gaia_calls, .ncalls = (int)(sizeof gaia_calls / sizeof *gaia_calls),
	.words = gaia_words, .nwords = (int)(sizeof gaia_words / sizeof *gaia_words),
	.calls_in = gaia_calls_in, .ncalls_in = (int)(sizeof gaia_calls_in / sizeof *gaia_calls_in),
	.imms = gaia_imms, .nimms = (int)(sizeof gaia_imms / sizeof *gaia_imms),
	.ranges = gaia_ranges, .nranges = (int)(sizeof gaia_ranges / sizeof *gaia_ranges),
	.sound_calls = gaia_sound_calls, .nsound_calls = (int)(sizeof gaia_sound_calls / sizeof *gaia_sound_calls),
	.types = gaia_types, .ntypes = (int)(sizeof gaia_types / sizeof *gaia_types),
	.states = gaia_states, .nstates = (int)(sizeof gaia_states / sizeof *gaia_states),
	.hooks = { BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), ENTERED(0x080BB18D), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB), BN6(BN6_FAMILY_NULLSUB) },
	/* hook 5: Gaia's animation 1, its palette and collision and flag 1 before its update */
	.struct1 = 0x0801196C, .struct2 = 0x0801196C,   /* (its first version's enemy record: BN4 has no struct1 or struct2) */
	.names = { 0x13, 0x14, 0x15, 0x16, 0x17, 0x18 },
	.ice = 0,
	.traits = { .laid = true, .mode = 0x00, .element = 0, .weakness = 0, .shadow = true, .palette = 2, .flags = 0x00 },
	.sprites = gaia_sprites, .nsprites = (int)(sizeof gaia_sprites / sizeof *gaia_sprites),
	.effects = gaia_effects, .neffects = (int)(sizeof gaia_effects / sizeof *gaia_effects),
	.songs = gaia_songs, .nsongs = (int)(sizeof gaia_songs / sizeof *gaia_songs),
	.present = 0x08010736,   /* its after-state, copied: run after its state 0 and its hook 5 while BN6's battle is paused */
};
const XVirusFamily *const xvirus_bn4[] = { &bn4_billy, &bn4_spikey, &bn4_shrimpy, &bn4_walla, &bn4_elmperor, &bn4_cirkill, &bn4_mettaur, &bn4_melody, &bn4_volgear, &bn4_kilby, &bn4_magtect, &bn4_spidy, &bn4_boomer, &bn4_dharma, &bn4_weather, &bn4_moloko, &bn4_gaia };
const int xvirus_bn4_count = (int)(sizeof xvirus_bn4 / sizeof *xvirus_bn4);

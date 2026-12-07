/* xnavi_darkmega.c: BN5's DarkMegaMan's recipe, written by tools/xdarkmega.py from the two ROMs (python3
 * tools/xdarkmega.py; --check says whether this is what it writes). Do not edit: change the generator and write it again.
 * Numbers alone (docs/multirom/navis.md, DarkMegaMan): addresses in BN5 Team Colonel (USA) and BN6 Cybeast Gregar (USA),
 * counts and the CRC32s of the ranges the install copies from the player's ROM; nothing of either game's. */
#include "xnavi_player.h"

#include "bn5.h"
#include "bn6.h"
#include "rom.h"
#include "xvirus_dispatch.h"

#define OWN(a) { (a), true, 0 }
#define BN6(a) { (a), false, 0 }

static const XvBlock darkmega_blocks[] = {
	{ 0x080F1E38, 0x080F2310, XN_PLAYER_CODE + 0x0, 0x1BD70F1Cu },
	{ 0x0800F22C, 0x0800F256, XN_PLAYER_CODE + 0x500, 0x6663B4ACu },
	{ 0x0800F51A, 0x0800F604, XN_PLAYER_CODE + 0x602, 0x57F41666u },
	{ 0x08012C30, 0x08012CB6, XN_PLAYER_CODE + 0x700, 0xCB0294BCu },
	{ 0x08022AF0, 0x08022C58, XN_PLAYER_CODE + 0x800, 0x499C338Du },
	{ 0x08029B40, 0x08029D8E, XN_PLAYER_CODE + 0xA00, 0xA6657004u },
	{ 0x08029DA4, 0x0802AE70, XN_PLAYER_CODE + 0xD00, 0xCC08916Fu },
	{ 0x0802B804, 0x0802BA16, XN_PLAYER_CODE + 0x1E00, 0x7FB3A7B8u },
	{ 0x0802BD96, 0x0802BE1E, XN_PLAYER_CODE + 0x2102, 0x313B55A7u },
	{ 0x0802BE52, 0x0802C1D4, XN_PLAYER_CODE + 0x2202, 0xD5B6D4E7u },
	{ 0x080EBA9A, 0x080EBC90, XN_PLAYER_CODE + 0x2602, 0x8459358Bu },
};
static const XvData darkmega_data[] = {
	{ 0x080F1E38, 0x080F1EA0, XV_RAW },
	{ 0x080F1EA0, 0x080F1EAA, XV_RAW },
	{ 0x080F1EAA, 0x080F1EB4, XV_RAW },
	{ 0x080F1EB4, 0x080F1EBE, XV_RAW },
	{ 0x080F1EBE, 0x080F1EC2, XV_RAW },
	{ 0x080F1EC2, 0x080F1EC6, XV_RAW },
	{ 0x080F1EC6, 0x080F1ECA, XV_RAW },
	{ 0x080F1EDE, 0x080F1EE0, XV_RAW },
	{ 0x080F1EE0, 0x080F1EE4, XV_POOL },
	{ 0x080F1EE4, 0x080F1EFC, XV_TABLE },
	{ 0x080F1F88, 0x080F1F90, XV_POOL },
	{ 0x080F1F90, 0x080F1F94, XV_RAW },
	{ 0x080F1F94, 0x080F1F98, XV_POOL },
	{ 0x080F1F98, 0x080F1F9C, XV_RAW },
	{ 0x080F1F9C, 0x080F1FA0, XV_POOL },
	{ 0x080F1FA0, 0x080F1FB0, XV_RAW },
	{ 0x080F1FFE, 0x080F2000, XV_RAW },
	{ 0x080F2000, 0x080F2004, XV_POOL },
	{ 0x080F2004, 0x080F2014, XV_RAW },
	{ 0x080F2064, 0x080F2068, XV_POOL },
	{ 0x080F2068, 0x080F2078, XV_RAW },
	{ 0x080F2086, 0x080F2088, XV_RAW },
	{ 0x080F2088, 0x080F208C, XV_POOL },
	{ 0x080F208C, 0x080F2094, XV_TABLE },
	{ 0x080F22D6, 0x080F22D8, XV_RAW },
	{ 0x080F22D8, 0x080F22E0, XV_POOL },
	{ 0x080F22E0, 0x080F22E4, XV_RAW },
	{ 0x080F22E4, 0x080F22E8, XV_RAW },
	{ 0x080F22E8, 0x080F2310, XV_POOL },
	{ 0x0800F59E, 0x0800F5A0, XV_RAW },
	{ 0x0800F5A0, 0x0800F5A4, XV_POOL },
	{ 0x0800F5A4, 0x0800F5B4, XV_RAW },
	{ 0x08012C42, 0x08012C44, XV_RAW },
	{ 0x08012C44, 0x08012C48, XV_POOL },
	{ 0x08022AF8, 0x08022B54, XV_POOL },
	{ 0x08022B54, 0x08022B5D, XV_RAW },
	{ 0x08022B5D, 0x08022B60, XV_RAW },
	{ 0x08022B60, 0x08022B67, XV_RAW },
	{ 0x08022B67, 0x08022B6E, XV_RAW },
	{ 0x08022B6E, 0x08022B71, XV_RAW },
	{ 0x08022B71, 0x08022B7C, XV_RAW },
	{ 0x08022B7C, 0x08022B7F, XV_RAW },
	{ 0x08022B7F, 0x08022B86, XV_RAW },
	{ 0x08022B86, 0x08022B8B, XV_RAW },
	{ 0x08022B8B, 0x08022B92, XV_RAW },
	{ 0x08022B92, 0x08022B9F, XV_RAW },
	{ 0x08022B9F, 0x08022BB2, XV_RAW },
	{ 0x08022BB2, 0x08022BBB, XV_RAW },
	{ 0x08022BBB, 0x08022BC8, XV_RAW },
	{ 0x08022BC8, 0x08022BD9, XV_RAW },
	{ 0x08022BD9, 0x08022BE4, XV_RAW },
	{ 0x08022BE4, 0x08022BEF, XV_RAW },
	{ 0x08022BEF, 0x08022BF4, XV_RAW },
	{ 0x08022BF4, 0x08022BFF, XV_RAW },
	{ 0x08022BFF, 0x08022C10, XV_RAW },
	{ 0x08022C10, 0x08022C23, XV_RAW },
	{ 0x08022C23, 0x08022C34, XV_RAW },
	{ 0x08022C34, 0x08022C54, XV_RAW },
	{ 0x08022C54, 0x08022C58, XV_POOL },
	{ 0x08029B68, 0x08029B6C, XV_POOL },
	{ 0x08029B6C, 0x08029BF0, XV_TABLE },
	{ 0x08029C5A, 0x08029CB6, XV_RAW },
	{ 0x08029CF6, 0x08029CF8, XV_RAW },
	{ 0x08029CF8, 0x08029CFC, XV_POOL },
	{ 0x08029CFC, 0x08029D00, XV_RAW },
	{ 0x08029D0E, 0x08029D10, XV_RAW },
	{ 0x08029D10, 0x08029D14, XV_POOL },
	{ 0x08029D14, 0x08029D1C, XV_TABLE },
	{ 0x08029DB2, 0x08029DB4, XV_RAW },
	{ 0x08029DB4, 0x08029DB8, XV_POOL },
	{ 0x08029DB8, 0x08029DC0, XV_TABLE },
	{ 0x08029E80, 0x08029E84, XV_POOL },
	{ 0x08029E84, 0x08029E8C, XV_TABLE },
	{ 0x08029EC6, 0x08029EC8, XV_RAW },
	{ 0x08029EC8, 0x08029ECC, XV_POOL },
	{ 0x08029EDA, 0x08029EDC, XV_RAW },
	{ 0x08029EDC, 0x08029EE0, XV_POOL },
	{ 0x08029EE0, 0x08029EE8, XV_TABLE },
	{ 0x08029FBA, 0x08029FBC, XV_RAW },
	{ 0x08029FCA, 0x08029FCC, XV_RAW },
	{ 0x08029FCC, 0x08029FD0, XV_POOL },
	{ 0x08029FD0, 0x08029FD8, XV_TABLE },
	{ 0x0802A046, 0x0802A048, XV_RAW },
	{ 0x0802A048, 0x0802A04C, XV_POOL },
	{ 0x0802A04C, 0x0802A054, XV_TABLE },
	{ 0x0802A112, 0x0802A114, XV_RAW },
	{ 0x0802A114, 0x0802A118, XV_POOL },
	{ 0x0802A118, 0x0802A120, XV_RAW },
	{ 0x0802A12E, 0x0802A130, XV_RAW },
	{ 0x0802A130, 0x0802A134, XV_POOL },
	{ 0x0802A134, 0x0802A13C, XV_TABLE },
	{ 0x0802A1FE, 0x0802A200, XV_RAW },
	{ 0x0802A200, 0x0802A204, XV_POOL },
	{ 0x0802A204, 0x0802A20C, XV_RAW },
	{ 0x0802A2A2, 0x0802A2A4, XV_RAW },
	{ 0x0802A2BE, 0x0802A2C0, XV_RAW },
	{ 0x0802A2C0, 0x0802A2C4, XV_POOL },
	{ 0x0802A2C4, 0x0802A2CC, XV_TABLE },
	{ 0x0802A312, 0x0802A314, XV_RAW },
	{ 0x0802A322, 0x0802A324, XV_RAW },
	{ 0x0802A324, 0x0802A328, XV_POOL },
	{ 0x0802A328, 0x0802A334, XV_TABLE },
	{ 0x0802A3C8, 0x0802A3CC, XV_POOL },
	{ 0x0802A3CC, 0x0802A3D8, XV_RAW },
	{ 0x0802A3E6, 0x0802A3E8, XV_RAW },
	{ 0x0802A3E8, 0x0802A3EC, XV_POOL },
	{ 0x0802A3EC, 0x0802A3F4, XV_TABLE },
	{ 0x0802A414, 0x0802A418, XV_RAW },
	{ 0x0802A446, 0x0802A448, XV_RAW },
	{ 0x0802A448, 0x0802A44C, XV_POOL },
	{ 0x0802A44C, 0x0802A45C, XV_RAW },
	{ 0x0802A46A, 0x0802A46C, XV_RAW },
	{ 0x0802A46C, 0x0802A470, XV_POOL },
	{ 0x0802A470, 0x0802A478, XV_TABLE },
	{ 0x0802A48A, 0x0802A48C, XV_RAW },
	{ 0x0802A49A, 0x0802A49C, XV_RAW },
	{ 0x0802A49C, 0x0802A4A0, XV_POOL },
	{ 0x0802A4A0, 0x0802A4A8, XV_TABLE },
	{ 0x0802A560, 0x0802A564, XV_POOL },
	{ 0x0802A564, 0x0802A56C, XV_RAW },
	{ 0x0802A5B2, 0x0802A5B4, XV_RAW },
	{ 0x0802A5B4, 0x0802A5B8, XV_POOL },
	{ 0x0802A5B8, 0x0802A5C0, XV_TABLE },
	{ 0x0802A608, 0x0802A60C, XV_POOL },
	{ 0x0802A60C, 0x0802A61C, XV_RAW },
	{ 0x0802A62A, 0x0802A62C, XV_RAW },
	{ 0x0802A62C, 0x0802A630, XV_POOL },
	{ 0x0802A630, 0x0802A638, XV_TABLE },
	{ 0x0802A6EE, 0x0802A6F0, XV_RAW },
	{ 0x0802A6F0, 0x0802A6F4, XV_POOL },
	{ 0x0802A744, 0x0802A748, XV_POOL },
	{ 0x0802A748, 0x0802A758, XV_RAW },
	{ 0x0802A78E, 0x0802A790, XV_RAW },
	{ 0x0802A790, 0x0802A794, XV_POOL },
	{ 0x0802A794, 0x0802A7A0, XV_RAW },
	{ 0x0802A89E, 0x0802A8A0, XV_RAW },
	{ 0x0802A8F2, 0x0802A8F4, XV_RAW },
	{ 0x0802A902, 0x0802A904, XV_RAW },
	{ 0x0802A904, 0x0802A908, XV_POOL },
	{ 0x0802A908, 0x0802A910, XV_TABLE },
	{ 0x0802A9B6, 0x0802A9B8, XV_RAW },
	{ 0x0802AA36, 0x0802AA38, XV_RAW },
	{ 0x0802AA76, 0x0802AA78, XV_RAW },
	{ 0x0802AADE, 0x0802AAE0, XV_RAW },
	{ 0x0802AAE0, 0x0802AAE4, XV_POOL },
	{ 0x0802AAE4, 0x0802AAEC, XV_TABLE },
	{ 0x0802ABDE, 0x0802ABE0, XV_RAW },
	{ 0x0802ABE0, 0x0802ABE4, XV_POOL },
	{ 0x0802ABE4, 0x0802ABEC, XV_RAW },
	{ 0x0802ABFA, 0x0802ABFC, XV_RAW },
	{ 0x0802ABFC, 0x0802AC00, XV_POOL },
	{ 0x0802AC00, 0x0802AC08, XV_TABLE },
	{ 0x0802AC80, 0x0802AC84, XV_POOL },
	{ 0x0802ACB2, 0x0802ACB4, XV_RAW },
	{ 0x0802AD02, 0x0802AD04, XV_RAW },
	{ 0x0802AD94, 0x0802AD98, XV_POOL },
	{ 0x0802AD98, 0x0802ADA0, XV_RAW },
	{ 0x0802ADA0, 0x0802ADA4, XV_POOL },
	{ 0x0802ADB2, 0x0802ADB4, XV_RAW },
	{ 0x0802ADB4, 0x0802ADB8, XV_POOL },
	{ 0x0802ADB8, 0x0802ADC0, XV_TABLE },
	{ 0x0802AE66, 0x0802AE68, XV_RAW },
	{ 0x0802AE68, 0x0802AE70, XV_POOL },
	{ 0x0802B818, 0x0802B81C, XV_POOL },
	{ 0x0802B81C, 0x0802B824, XV_TABLE },
	{ 0x0802B832, 0x0802B834, XV_RAW },
	{ 0x0802B834, 0x0802B838, XV_POOL },
	{ 0x0802B838, 0x0802B84C, XV_TABLE },
	{ 0x0802B8F2, 0x0802B8F4, XV_RAW },
	{ 0x0802B8F4, 0x0802B8F8, XV_POOL },
	{ 0x0802B9B0, 0x0802B9B4, XV_POOL },
	{ 0x0802BE58, 0x0802BE60, XV_RAW },
	{ 0x0802BEA4, 0x0802BEAC, XV_RAW },
	{ 0x0802BEEE, 0x0802BEF4, XV_RAW },
	{ 0x0802BF02, 0x0802BF08, XV_RAW },
	{ 0x0802BF20, 0x0802BF28, XV_RAW },
	{ 0x0802BF52, 0x0802C016, XV_RAW },
	{ 0x0802C03E, 0x0802C098, XV_RAW },
	{ 0x0802C0D8, 0x0802C0DA, XV_RAW },
	{ 0x0802C0E0, 0x0802C0E8, XV_RAW },
	{ 0x0802C12A, 0x0802C1B0, XV_RAW },
	{ 0x0802C1B0, 0x0802C1C8, XV_POOL },
	{ 0x0802C1C8, 0x0802C1CC, XV_RAW },
	{ 0x0802C1CC, 0x0802C1D4, XV_POOL },
	{ 0x080EBAA8, 0x080EBAAC, XV_POOL },
	{ 0x080EBAAC, 0x080EBAB4, XV_TABLE },
	{ 0x080EBC8A, 0x080EBC8C, XV_RAW },
	{ 0x080EBC8C, 0x080EBC90, XV_POOL },
};
static const XvPair darkmega_calls[] = {
	{ 0x0800F210, 0x08011690 },   /* map:calls+bytes, DIFF (audited) */
	{ 0x080EB638, 0x080EC38C },   /* map:bytes, SAME */
	{ 0x080113AE, 0x08013D5E },   /* map:bytes, SAME */
	{ 0x08010DEE, 0x08013774 },   /* map:calls+bytes, SAME */
	{ 0x080014A6, 0x08001532 },   /* project:handi, SAME */
	{ 0x0800C6C2, 0x0800E2C2 },   /* map:calls+bytes, SAME */
	{ 0x0800B348, 0x0800CC86 },   /* map:bytes, SAME */
	{ 0x0801DF0C, XN_STUB_CHIPDATA },   /* a stub: what BN6's engine lacks */
	{ 0x08016C56, 0x0801A166 },   /* project:cangard, SAME */
	{ 0x0800C6C0, 0x0800E2C0 },   /* map:calls+bytes, SAME */
	{ 0x0800C6CA, 0x0800E2CA },   /* project:cangard, SAME */
	{ 0x0800E0EC, 0x08010368 },   /* map:bytes, SAME */
	{ 0x08012A20, 0x08015C48 },   /* map:bytes, SAME */
	{ 0x0800E0B6, 0x08010332 },   /* map:calls, DIFF (audited) */
	{ 0x0800F280, 0x080116F6 },   /* map:bytes, SAME */
	{ 0x0800B334, 0x0800CC72 },   /* map:bytes, SAME */
	{ 0x0800AFC2, 0x0800C90A },   /* map:bytes, DIFF (audited) */
	{ 0x0801311E, 0x080162AA },   /* near, SAME */
	{ 0x0800B4D0, 0x0800CEA0 },   /* map:bytes, SAME */
	{ 0x08012A98, 0x08015CC0 },   /* map:bytes, SAME */
	{ 0x0800AFB0, 0x0800C8F8 },   /* map:calls, LAYOUT */
	{ 0x08012C1E, 0x08015E46 },   /* map:bytes, SAME */
	{ 0x080090E8, 0x0800A8F8 },   /* map:bytes, SAME */
	{ 0x0800EA18, 0x08010B78 },   /* map:bytes, SAME */
	{ 0x0802D4E6, 0x0802E070 },   /* map:bytes, SAME */
	{ 0x0802B416, 0x0802D26A },   /* map:calls+bytes, SAME */
	{ 0x080299E8, 0x0802CE78 },   /* map:bytes, SAME */
	{ 0x0800B3E4, 0x0800CDB4 },   /* map:bytes, SAME */
	{ 0x0800DC0C, 0x0800FE52 },   /* project:navis, DIFF (audited) */
	{ 0x0800B494, 0x0800CE64 },   /* map:bytes, SAME */
	{ 0x08008F3A, 0x0800A772 },   /* map:bytes, SAME */
	{ 0x0800CA98, 0x0800E618 },   /* map:bytes, SAME */
	{ 0x08000DE4, 0x08000EB6 },   /* map:bytes, SAME */
	{ 0x0800E6F0, 0x080109A4 },   /* map:bytes, SAME */
	{ 0x0800F208, 0x08011688 },   /* project:navis, DIFF (audited) */
	{ 0x0800E096, 0x08010312 },   /* map:bytes, SAME */
	{ 0x0800D1D2, 0x0800F2B6 },   /* map:bytes, SAME */
	{ 0x08016C42, 0x0801A152 },   /* project:cangard, SAME */
	{ 0x08000598, 0x080005CC },   /* project:cangard, SAME */
	{ 0x0800D928, 0x0800FAAC },   /* map:bytes, SAME */
	{ 0x080B9CAE, XN_OBJECTS + 0x252 },   /* the moved objects, SAME */
	{ 0x0800F29E, 0x08011714 },   /* project:cangard, DIFF (audited) */
	{ 0x0800CA62, 0x0800E5E2 },   /* map:bytes, SAME */
	{ 0x0800D8D0, 0x0800FA54 },   /* map:bytes, SAME */
	{ 0x0800D7E0, 0x0800F964 },   /* map:bytes, SAME */
	{ 0x0800E12C, 0x080103A8 },   /* map:bytes, SAME */
	{ 0x0800E0B0, 0x0801032C },   /* map:bytes, SAME */
	{ 0x0800DB98, 0x0800FE12 },   /* map:bytes, SAME */
	{ 0x0800BA08, 0x0800D4AC },   /* map:bytes, SAME */
	{ 0x0800DBAE, 0x0800FE28 },   /* map:bytes, SAME */
	{ 0x0800F350, XN_PLAYER_SETUP },   /* a stub: what BN6's engine lacks */
	{ 0x0800F204, 0x08011684 },   /* project:navis, DIFF (audited) */
	{ 0x08010528, 0x08012EA8 },   /* map:bytes, SAME */
	{ 0x0800DD44, 0x0800FFE4 },   /* map:bytes, SAME */
	{ 0x08010BE2, 0x08013422 },   /* project:darkmega, DIFF (audited) */
	{ 0x08010D18, 0x08013682 },   /* map:calls, DIFF (audited) */
	{ 0x08053B9E, XN_PLAYER_NO_UNIT },   /* a stub: what BN6's engine lacks */
	{ 0x08010DDE, 0x08013764 },   /* map:bytes, SAME */
	{ 0x08010DCE, 0x08013754 },   /* map:bytes, SAME */
	{ 0x0800E140, 0x080103BC },   /* project:cangard, SAME */
	{ 0x0800D234, 0x0800F318 },   /* map:bytes, SAME */
};
static const XvPair darkmega_words[] = {
	{ 0x02034C20, 0x0203FBE0 },
};
static const XvImm darkmega_imms[] = {
	{ 0x0800F59A, THUMB_MOVS, 0, 0, 0x11, 0x61 },   /* setup 0's family, BN5's 0x11: its copy at BN6's 0x61 */
	{ 0x08029F02, THUMB_CMP, 1, 0, 0x8, 0xD },   /* a panel's type compared with BN5's 0x8: BN6's 0xd */
	{ 0x08029F88, THUMB_CMP, 1, 0, 0x8, 0xD },   /* a panel's type compared with BN5's 0x8: BN6's 0xd */
	{ 0x0802A1C8, THUMB_CMP, 1, 0, 0x8, 0xD },   /* a panel's type compared with BN5's 0x8: BN6's 0xd */
	{ 0x0802A7E6, THUMB_CMP, 1, 0, 0x9, 0x5 },   /* a panel's type compared with BN5's 0x9: BN6's 0x5 */
	{ 0x0802A984, THUMB_CMP, 1, 0, 0x9, 0x5 },   /* a panel's type compared with BN5's 0x9: BN6's 0x5 */
	{ 0x0802A9FE, THUMB_MOVS, 0, 0, 0xA, 0xE },   /* the panels of BN5's type 0xa counted: BN6's 0xe */
	{ 0x0802AA0A, THUMB_MOVS, 0, 0, 0xA, 0xE },   /* the panels of BN5's type 0xa counted: BN6's 0xe */
	{ 0x0802AA3E, THUMB_MOVS, 0, 0, 0x8, 0xD },   /* the panels of BN5's type 0x8 counted: BN6's 0xd */
	{ 0x0802AA4A, THUMB_MOVS, 0, 0, 0x8, 0xD },   /* the panels of BN5's type 0x8 counted: BN6's 0xd */
};
static const XnFamily darkmega_families[] = { { 0x11, 0x61, OWN(0x080EBA9B) } };   /* BN5's attack family moved with him (XN_FAMILY_OF) */
static const XvRef darkmega_states[] = {
	BN6(0x08016381), BN6(0x08017889), BN6(0x080170C5), BN6(0x080174FF), BN6(0x080175B9), BN6(0x080178B7), BN6(0x08017689), BN6(0x08017769), BN6(0x080EBA75),
};

const XnPlayer xnavi_darkmega = {
	.navi = {
		.code = {
			.name = "DarkMegaMan (BN5's)",
			.game = XROM_BN5_COLONEL_US,
			.src_ai = 23,
			.ai = XN_PLAYER_AI,
			.first_id = XN_PLAYER_FIRST_ID,
			.home = XN_PLAYER_HOME,
			.blocks = darkmega_blocks, .nblocks = (int)(sizeof darkmega_blocks / sizeof *darkmega_blocks),
			.data = darkmega_data, .ndata = (int)(sizeof darkmega_data / sizeof *darkmega_data),
			.calls = darkmega_calls, .ncalls = (int)(sizeof darkmega_calls / sizeof *darkmega_calls),
			.words = darkmega_words, .nwords = (int)(sizeof darkmega_words / sizeof *darkmega_words),
			.imms = darkmega_imms, .nimms = (int)(sizeof darkmega_imms / sizeof *darkmega_imms),
			.states = darkmega_states, .nstates = (int)(sizeof darkmega_states / sizeof *darkmega_states),
			.struct1 = 0x080F1E38,
			.names = { 0x18F, 0x18F, 0x18F, 0x190 },
		},
		.families = darkmega_families, .nfamilies = 1,
		.versions = XN_PLAYER_VERSIONS,
	},
	.ai_routine = OWN(0x080F1ECB), .init = OWN(0x080F218F), .spawned = OWN(0x080F220B),
	.struct2 = 0x080F1E40, .setup0 = OWN(0x0800F51B),
	.chips = 0x080F1F90, .nchips = 2, .chip_movs = 0x080F214A,
};

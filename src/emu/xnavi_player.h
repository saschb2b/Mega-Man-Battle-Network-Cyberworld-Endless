/* A MegaMan of another game's moved into BN6's engine as one of the
 * player's kind (issue #1057; docs/multirom/navis.md, DarkMegaMan): BN5's
 * DarkMegaMan, whose ids table names type 2, the player's kind, AI 23.
 * BN6's player kind keeps the same per-AI tables at AI 23 (all BN6's
 * defaults there): his state table (the player's, its state 2 the Navis'
 * deletion), his AI's routine (the player's AI state's table by struct1
 * +4), his struct1, his set-up and his spawn's end, each his own copy;
 * his code moved by the families' mover (tools/xdarkmega.py writes
 * xnavi_darkmega.c), his ids, names and reward rows the Navis' way
 * (xnavi_install.c). His AI data BN5's 0x140 bytes (the DS version's
 * chip AI keeps its state past BN6's 0x100): a room of the pool's, side
 * 1's player's (darkinvs_room.h), taken at his set-up (darkinvs.c). */
#ifndef CW_XNAVI_PLAYER_H
#define CW_XNAVI_PLAYER_H

#include <stdbool.h>
#include <stdint.h>

#include "free_space.h"
#include "xnavi_recipe.h"

#define XN_PLAYER_AI       23        /* his AI index in the player's kind, BN5's and BN6's (BN6's 12-24 its defaults) */
#define XN_PLAYER_KIND     2         /* the ids table's type: the player's kind */
#define XN_PLAYER_FIRST_ID 0x3F8     /* his ids, V1, V2, V3 and SP (seat 20's: XN_MORE_IDS + 4 x 5) */
#define XN_PLAYER_VERSIONS 4
#define XN_PLAYER_HOME     FREE_DARKMEGA_HOME   /* his home: his state table at XV_HOME_STATES, his veneers */
#define XN_PLAYER_STUBS    FREE_DARKMEGA_STUBS
#define XN_PLAYER_NO_UNIT  (XN_PLAYER_STUBS + 0x00u)   /* BN5's board unit's HP (0x08053B9E) as BN5 answers off a board: r0, r1 -1 */
#define XN_PLAYER_CHIP_SET (XN_PLAYER_STUBS + 0x10u)   /* his chip's id set where BN6's is past an immediate's reach (DrkSword) */
#define XN_PLAYER_SETUP    (XN_PLAYER_STUBS + 0x20u)   /* BN5's attack setups' dispatcher (0x0800F350) as he calls it, with 0: r6 his AI
                                                          data, r7 its AttackVars (+0xA0), then his copy of BN5's setup 0 (the player's
                                                          buster's: BN6's draws no number where BN5's draws one a shot) */
#define XN_PLAYER_CODE     FREE_DARKMEGA_CODE
#define XN_PLAYER_CODE_END FREE_DARKMEGA_CODE_END

/* BN6's player kind's per-AI tables (25 entries each, AI 0-24), the entry his install takes in each and what BN6 has
 * there (bn6_forms.h's player; docs/rom/navis.md, DarkMegaMan) */
#define BN6_PLAYER_KIND_STATES  0x080EB808u   /* the state tables (playerObject_update's first, 0x080EB7D8) */
#define BN6_PLAYER_KIND_AI      0x080EBAF0u   /* the AI state's routines by struct1 +4 (0x080EBA74, the player's state 8) */
#define BN6_PLAYER_KIND_STRUCT1 0x080EBB54u   /* struct1 (enemy_getStruct1's type 2) */
#define BN6_PLAYER_KIND_STRUCT2 0x080EBC18u   /* struct2: a 6-byte row a version (enemy_getStruct2's type 2, 0x0800F23C), read by the
                                                 enemy spawn (0x080076A0: HP, +0x2C its row's +4) */
#define BN6_PLAYER_KIND_INIT    0x080EBCE0u   /* the set-up's own (0x0800F35C, the player's set-up's first call) */
#define BN6_PLAYER_KIND_SPAWNED 0x080EBD44u   /* the spawn's end's own (0x0800F378) */
#define BN6_PLAYER_KIND_DEFAULTS { 0x080EB86Cu, 0x080F1695u, 0x080F1600u, 0x080F1644u, 0x080EBF9Du, 0x080EBF9Du }   /* BN6's at AI 23, in
                                                                                                                  that order */
#define BN6_PLAYER_STATE_COUNT  9            /* the player's state table (0x080EB86C): generic 0-7, the AI state 8 */
#define BN6_PLAYER_FORM_NAME    0x08017386u   /* bl 0x08015B22 in the player's set-up (0x080172F0): his NameID made his form's
                                                 (BN6_FORM_NAME_BASE + the form, 0x1A0 in none), which BN5's set-up (0x08013F54) has
                                                 none of: skipped for a moved MegaMan, his NameID his own (xnavi_player.c) */
#define BN6_PLAYER_FORM_NAME_END 0x0801738Au  /* ... the instruction after it */
#define BN6_PLAYER_COLL_ARG     0x080107CCu   /* movs r3,#0 in the player's collision's r3 (0x080107C0: 3 in a network battle, else 0),
                                                 where BN5's (0x0800E510) gives 3 to a player-kind actor of AI 23 too, DarkMegaMan (his
                                                 body's hit bits as an actor's): taken past for him to its movs r3,#3 */
#define BN6_PLAYER_COLL_ARG_3   0x080107D0u
#define BN6_PLAYER_PALETTE      0x08010042u   /* bl GetAIDataUnk0x48Flag in the player's palette (0x0801002C), r4 2 from its movs: the
                                                 chip AI's flag 0x200 makes it 1; BN5's (0x0800DD8C) takes a player-kind actor of AI 23
                                                 on with 2 (0x0800DDA4) to the NaviStats' rows: for him taken on to */
#define BN6_PLAYER_PALETTE_ROWS 0x08010082u   /* ... BN6's (NaviStats +0x10's row added to r4) */
#define BN6_PLAYER_DRAIN_READ   0x080144A4u   /* ldrh r0,[r3,#0x36] in the player's drain (0x08014498: 1 HP a frame while his AI data
                                                 +0x36 is not 0), which BN5's chip AI keeps as its time (0xFFFF his): for him on to
                                                 BN6_AI_DRAIN_DONE (darkinvs.c's own hook at BN6_AI_DRAIN_TEST, before it, where it is
                                                 installed, does the same for any MegaMan under the chip AI) */
/* BN5's engine's other tests of the player kind's AI 23 (docs/rom/navis.md, DarkMegaMan in BN6's engine), which BN6's twins lack:
 * each a hook taking him on to BN5's way */
#define BN6_COUNTER_TIME_PLAYER 0x0800E9E6u   /* push {r0} in object_setCounterTime (0x0800E9DC): a player's counter time set only in a
                                                 network battle; BN5's (0x0800CCD2) sets AI 23's always: on to its store, */
#define BN6_COUNTER_TIME_SET    0x0800E9F4u   /* ... ldr r3,[r5,#0x54] */
#define BN6_PLAYER_CAN_ACT      0x08012F4Au   /* bl GetAIDataUnk0x48Flag in 0x08012F3E (1 where no flag 0x2F of +0x44 and the chip AI's
                                                 0x200 clear and 0x10 set); BN5's (0x080105BE) answers 1 for AI 23 there: on to */
#define BN6_PLAYER_CAN_ACT_YES  0x08012F5Au   /* ... its movs r0,#1 */
#define BN6_PLAYER_POWER_STEP   0x08012FCCu   /* bl GetAIData_Unk_44_Flag past the push of the player's step 0x08012FC8, which BN5's twin
                                                 (0x080106E4) returns from at once for AI 23 (cmp r0,#0x17 at 0x080106EA): on to */
#define BN6_PLAYER_POWER_DONE   0x08012FE2u   /* ... its pop {r4,r6,r7,pc} */
#define BN6_PLAYER_MOOD_STEP    0x08014336u   /* ldrb r0,[r5,#0x16] in 0x08014326, past ldrb r0,[r4,#1] whose compare BN6 dropped:
                                                 BN5's (0x08011A1C) skips the step's mood work for AI 23: on to its end */
#define BN6_PLAYER_MOOD_END     0x080143A4u
#define BN6_PLAYER_CHARGE_READ  0x08012F64u   /* ldr r4,[r5,#0x58] past the push of DeterminePowerAttackChargeTime (0x08012F62): his
                                                 power attack (BN5's 0x2F, set by his set-up) a BN5 number, its time BN5's table's (r0 set),
                                                 on to its pop */
#define BN6_PLAYER_CHARGE_DONE  0x08012FAAu
#define BN6_PLAYER_INIT_AI_NEXT 0x080172F8u   /* movs r1,#0x17 in the player's set-up, past BN6_PLAYER_INIT_AI: his AI data moved into
                                                 BN5's size there (darkinvs_adopt_side1) */

typedef struct {
	XNavi navi;          /* his code, ids and names as a Navi's (.code.ai XN_PLAYER_AI in the player's kind) */
	XvRef ai_routine;    /* his AI's routine (BN5's table 0x080EB150, entry 23) */
	XvRef init;          /* his set-up's (BN5's 0x080EB330) */
	XvRef spawned;       /* his spawn's end's (BN5's 0x080EB390) */
	uint32_t struct2;    /* his struct2, a row a version (BN5's 0x080EB270), in his blocks */
	XvRef setup0;        /* BN5's attack setup 0 (0x0800F51A), copied with him, which XN_PLAYER_SETUP calls */
	uint32_t chips;      /* his chips' table (BN5's chip id, a u32 each, then a pointer: 8 bytes a row), `nchips` rows */
	int nchips;
	uint32_t chip_movs;  /* a movs r0,#id; str r0,[r5,#0x64] of his whose BN6 id is past 0xFF (BN5's DrkSword, 188): made a bl to
	                        XN_PLAYER_CHIP_SET (his routine pushes lr); 0 none */
} XnPlayer;

extern const XnPlayer xnavi_darkmega;

/* DarkMegaMan into the core's ROM copy where BN5's ROM is read and `which`
 * (xnavi_install.h's XNAVI_*) puts BN5's Navis in: true once he is there */
bool xnavi_player_install(int which);
/* His HP at `version` (0 V1 .. 3 SP) as his set-up gives it, BN5's own numbers (bn5_darkmega.h); -1 where BN5's ROM is not read */
int xnavi_player_hp(int version);

#endif

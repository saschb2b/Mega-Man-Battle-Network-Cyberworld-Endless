/* BN6's battle loop, the one a random battle and a boss's run (bn6f
 * sub_800801C, its state at BN6_LOOP: the phase it is in, its step, and
 * what it came to), the options in a battle's record that tell the two
 * apart, and the banners it shows over the field (BN6's battle messages:
 * BN5's table kept whole, its Liberation Missions' among them).
 * Read and answered by a liberation's battle (src/director/
 * liberation_battle.c; docs/rom/battle.md, BN6's battle loop and banners). */
#ifndef CW_BN6_BATTLE_LOOP_H
#define CW_BN6_BATTLE_LOOP_H

/* A battle's options, in its record (its BattleSettings, BN6_BATTLE_SETTINGS) */
#define BN6_SETTINGS_OPTIONS  0x08        /* u32 a BattleSettings' +8: its options (GetBattleEffects, 0x0802D246): */
#define BN6_OPTIONS_RANDOM    0x000049E2u /* ... those of a random battle in BN6's areas */
#define BN6_OPTION_BOSS       0x00000001u /* ... a boss's, as in every record of BN6's that plays the boss's or the final battle's theme: its
                                           * busting level by a boss's times (0x0800AF84; docs/rom/battle.md, The busting level) */
#define BN6_OPTION_RUN        0x00000020u /* ... MegaMan may run from it (0x08026EC8) */

/* (issue #769: an HP reward added to the player's battle object as the results show, BN6_PHASE_RESULTS, bn6f sub_802C170;
 * then, still the battle's sub-mode, the phases as they close: 0x14, 0x00 and 0x04) */
#define BN6_PHASE_LEAVING     0x14        /* BN6_BATTLE_PHASE: the results closed, the battle's sub-mode left a few frames on */
#define BN6_REWARD_PICKED     0x0203CBECu /* the chooser's pick where it lands first (bn6f sub_802C8FA's record +8), a frame before BN6_BATTLE_REWARD */
#define BN6_BATTLE_FIND_HELD  0x020348B6u /* u16 at BattleState +0x36: the field's Mystery Data left intact as the battle ends */
#define BN6_BATTLE_FIND       0x0200A00Eu /* u16 after BN6_BATTLE_REWARD: the surviving Mystery Data's reward, zero without one (docs/rom/battle.md) */
#define BN6_RESULT_CODE_DRAW  0x0802C7B8u /* RESULT draws a chip code, r0 the archive, r1 the code */
#define BN6_RESULT_CODES      0x086ED6A0u /* the chip code texts on RESULT, 28 entries (docs/rom/battle.md, The second reward) */
#define BN6_BATTLE_MAIN       0x08007800u /* bn6f battle_main: push {r4,r5,lr}, the battle's state update, once a battle frame in every phase */
#define BN6_LOOP              0x0203CA70u /* u32: the battle loop's phase (+0, a word: a store sets its step to 0 with it), its step (+3), what it came
                                             to (+4: 1 won, 2 lost, 3 drawn, 6 on to the Custom screen), read by the fight's state (0x0800938A) */
#define BN6_LOOP_STEP         0x0203CA73u /* u8, the loop state's fourth byte: its step, 0 as a phase begins (its first frame), 4 after */
#define BN6_LOOP_CAME         0x0203CA74u /* u8, its fifth: what the loop came to, 0 while nothing is decided */
#define BN6_LOOP_WON          0x0C        /* BN6_LOOP's phase: won, as the fight's frame finds side 1's count 0 (0x0800811C) */
#define BN6_LOOP_LOST         0x10        /* ... lost, at side 0's (0x08008130) */
#define BN6_LOOP_DRAW         0x14        /* BN6_LOOP's phase: a draw (0x080082DC): the battle's displays hidden (0x0801DACC and 0x0801BED6 with 0xE4C53),
                                             its banner, then result 3 (no reward); it pauses nothing: the objects run on under it (issue #794) */
#define BN6_LOOP_TIME_DRAW    0x18        /* ... the fight's own draw, 0x0800A152's 7 (0x0800813A) */
#define BN6_FIGHT_BANNER      0x080080A0u /* movs r0,#0 (BATTLE START!) as each turn's fight starts (0x08008064), where a NetBattle's TURN n
                                             START! is not (the options' bit 8), */
#define BN6_FIGHT_BANNER_SHOW 0x080080AEu /* ... its bl to the banner (0x0801E792: r0 the message, r1 its number) */
/* BN6's banners: their dispatch (r0 the banner's kind, r1 and r2 a number or a chip's power, r3 a chip's id; 0 shown, 1 where one
 * is up already) and its test of one still up (r0 not 0 while one is: the battle's flags' 0x8000); a support chip's step 4
 * shows its chip's name with kind 0x4C on side 0's banner and 0x50 on side 1's (0x0800BA0A, 0x0800BA14). A BN4 Navi's attack's
 * name shows by them (xnavi_recipe.h XN_BN4_BANNER) */
#define BN6_BANNER            0x0801E792u
#define BN6_BANNER_UP         0x0801E754u
#define BN6_BANNER_CHIP_SIDE0 0x4C
#define BN6_BANNER_CHIP_SIDE1 0x50
#define BN6_FIGHT_ASK         0x08008144u /* cmp r0,#0xff in the fight's frame (0x080080D2) with no outcome yet, before the Custom screen's request */
#define BN6_FIGHT_RETURN      0x080081A2u /* ... the routine's pop {pc} */
#define BN6_FIGHT_GOING       0x08008158u /* ... its bl 0x0800A8F8, reached by BN6_FIGHT_ASK's beq alone: no outcome and nothing asked this frame */
#define BN6_FIGHT_CUSTOM      0x0800819Au /* ... its way to the Custom screen as L or R asks it (bl 0x0800A028, then the loop's phase 0x20) */
#define BN6_PAUSE_BATTLE      0x0800A028u /* bn6f PauseBattle, BN6_FIGHT_CUSTOM's call: GameState +0xA (BN6_PAUSED, bn6_forms.h) set to 1, the byte the objects'
                                             updates test (BN6_PAUSE_TEST); a liberation's time up sets it as BN5's does (BN5_LIB_TIME_PAUSE, issue #794) */
#define BN6_CLOSE_UNPAUSE     0x08007E38u /* ... and the battle's closing clears it (movs r0,#0; strb r0,[r7,#0xa]) */
#define BN6_STATE_FLAGS       0x32        /* BattleState +0x32, u16 the battle's flags (bn6f battle_getFlags 0x0800A2F0, battle_setFlags 0x0800A2D8): */
#define BN6_FLAG_GAUGE_FULL   0x02        /* ... the Custom gauge full (BN5's liberation ask opens the screen on it alone, 0x08008BD2), */
#define BN6_FLAG_HELD         0x04        /* ... the battle held (no screen asked: 0x0800A098), */
#define BN6_FLAG_ASKED        0x10        /* ... L or R pressed with the gauge full (0x0801306A; the ask 0x0800A1D0 opens on it) */
#define BN6_STATE_SIDE0_LEFT  0x12        /* BattleState +0x12, u8 not 0 while side 0 has someone left, */
#define BN6_STATE_SIDE1_LEFT  0x13        /* ... +0x13 side 1, */
#define BN6_STATE_ENDING      0x0B        /* ... and +0x0B 0: only then is a Custom screen asked (0x0800A18E) */
#define BN6_WIN_SONG          0x08008206u /* adds r0,r2,#0 in the win (0x080081A4): r2 its song (0x19 for the kinds 4, 5, 8 or the options' bit 2, else 0x1F), begun at the next bl */
/* the battle's song begun by its loops' start (ldr r0,[r5,#0x3c]; ldrb r0,[r0,#2]; cmp r0,#0x63; beq; bl PlayMusic): each cmp, r0
 * the BattleSettings' song byte (0x63 none), in the four loops' starts */
#define BN6_START_SONG_0      0x08009232u
#define BN6_START_SONG_1      0x0800969Au
#define BN6_START_SONG_2      0x08009A22u
#define BN6_START_SONG_3      0x08009D12u
#define BN6_WIN_BANNER        0x0800822Cu /* adds r0,r6,#0 in the win (0x080081A4): r6 its banner (4, ENEMY DELETED!), shown at the next bl */
#define BN6_DRAW_BANNER       0x080082F8u /* movs r0,#0x1c (DRAW!) in the draw's first step, */
#define BN6_DRAW_BANNER_SHOW  0x080082FAu /* ... its bl to the banner */
#define BN6_DRAW_TICK         0x080082FEu /* ... ldrh r0,[r5,#8] past that bl, in the same frame: the draw's count, then its wait for the banner */
#define BN6_DRAW_SHOWN        0x0800830Cu /* ldrh r0,[r5,#8] in the draw, its banner gone */
#define BN6_DRAW_RETURN       0x08008348u /* ... the routine's pop {pc} */
#define BN6_GAUGE_TICK        0x0801C470u /* adds the step to BN6_CUSTOM_GAUGE unless paused, time stopped or BN6_FLAG_GAUGE_FULL */
#define BN6_GAUGE_CLEAR       0x0801DF92u /* zeroes BN6_CUSTOM_GAUGE and clears BN6_FLAG_GAUGE_FULL and BN6_FLAG_ASKED */
#define BN6_GAUGE_FULL        0x4000      /* BN6_CUSTOM_GAUGE (bn6.h): full */
/* Operation Battle hooks and live BattleHand (src/director/op_battle.c; docs/rom/battle.md):
 * custMenuMainMaybe_8026A88 (Custom Screen state 4) jumps straight to state 8
 * (sub_8026A6C -> sub_8027D78 teardown) before any window slides in, starting
 * the Custom Gauge and BATTLE START! cleanly into Fight (0x0C);
 * sub_800A1D0 (Custom screen L/R ask) answered 0 at loc_800A218,
 * sub_800B090 (hand anti-cheat validation) skipped so dynamically formed PAs run,
 * and side 0's live hand at byte_20349C0 (getBattleHandAddr_8010018, 0x50 bytes a side). */
#define BN6_CUSTOM_MAIN       0x08026A88u /* custMenuMainMaybe_8026A88: Custom Screen state 4; tail-jumped to BN6_CUSTOM_CLOSE */
#define BN6_CUSTOM_CLOSE      0x08026A6Cu /* sub_8026A6C: Custom Screen state 8 teardown (calls sub_8027D78 -> Custom Gauge & BATTLE START!) */
#define BN6_TRANSFORM_0       0x0203F558u /* byte_203F558: side 0's turn-start transform request (+0/+4 = 0xFF none, +8 = obj ptr) */
#define BN6_TRANSFORM_1       0x0203F658u /* byte_203F658: side 1's turn-start transform request */
#define BN6_CUSTOM_ASK_IN     0x0800A1D2u /* bl battle_isTimeStop past sub_800A1D0's push {lr} */
#define BN6_CUSTOM_ASK_NO     0x0800A218u /* loc_800A218: movs r0,#0 (Z=1); pop {pc} */
#define BN6_HAND_VALIDATE     0x0800B090u /* someChipHandValidationHappensHere_800B090: push {r0-r7,lr} */
#define BN6_BATTLE_HAND       0x020349C0u /* side 0's live hand (0x50 bytes): +0 index (0xFF empty), +2 chip_id[6], +0xE dmg[6], +0x1A boost[6], +0x26 extra[6] */
#define BN6_HAND_CHIPS        0x02        /* side 0's hand chip id slot 0 (u16) */
#define BN6_HAND_CHIPS_NEXT   0x04        /* side 0's hand chip id slot 1 (u16, 0xFFFF terminator) */
#define BN6_HAND_DMG          0x0E        /* side 0's hand base damage slot 0 (u16) */
#define BN6_HAND_BOOST        0x1A        /* side 0's hand damage boost slot 0 (u16) */
#define BN6_HAND_EXTRA        0x26        /* side 0's hand extra damage slot 0 (u16) */
#define BN6_PA_BATTLE_BITS    0x0203CA48u /* u32 per side: per-battle Program Advance bits (id - BN6_PA_FIRST) */
/* Battle HUD ROM graphics (Gregar, off_801ECB4[1..2] and off_801D800; docs/rom/battle.md):
 * BN6_HUD_HP_BOX holds 1x2-tile MegaMan HP box digits 0-9 (tiles 0-19), blank box (20-21),
 * box end-cap (22-23), and gold battle damage digits 0-9 (24-43), '?' (44-45), '+' (46-47).
 * BN6_HUD_HP_PAL holds its 4 palette banks (white, green/cyan, orange, gold), 32 bytes each. */
#define BN6_HUD_HP_BOX        0x006DF5BCu /* ROM offset of BN6's battle HP box & gold battle digit tiles (off_801ECB4[1]) */
#define BN6_HUD_HP_PAL        0x006DFBFCu /* ROM offset of BN6's battle HP / HUD palettes, 4 banks x 32 bytes (off_801ECB4[2]) */
#define BN6_HUD_HP_CAP_TILE   22          /* tile index of HP box left end-cap (1x2 tiles, flip-X for right cap) */
#define BN6_HUD_HP_BLANK_TILE 20          /* tile index of blank HP box segment (1x2 tiles) */
#define BN6_HUD_GOLD_DIGIT    24          /* first tile index of gold battle digits 0-9 (2 tiles each) */
#define BN6_HUD_GOLD_PLUS     46          /* tile index of gold battle '+' glyph (1x2 tiles) */
/* The banners (BN6's battle messages, their table at 0x0801EF84: BN5's at
 * 0x0801B80C, the same up to its Navis' names) */
#define BN6_MSG_TURN_START    0x0C        /* TURN n START! (n the banner's number) */
#define BN6_MSG_FINAL_TURN    0x10        /* FINAL TURN! */
#define BN6_MSG_TIME_UP       0x54        /* TIME UP! */
#define BN6_MSG_LIB_SUCCESS   0x58        /* LIBERATE SUCCESS! */
#define BN6_MSG_LIB_FAILED    0x5C        /* LIBERATE FAILED! */
#define BN6_MSG_TURN_LIBERATE 0x60        /* n TURN LIBERATE! */

#include "bn6_battler.h"   /* the Virus Battler's mode, its own loop: the BtlrCard's data, the five Battlers' records */

/* BN6's equivalent helpers for FinalGun's copy (docs/rom/bn4.md). */
#define BN6_COPY_BODY     0x080BA2ACu /* a copy of the owner's sprite, palette and position */
#define BN6_COPY_SPRITE   0x0800FC9Eu /* r0 Navi, r1 form, r1 and r2 out */
#define BN6_COPY_HIDE     0x080E268Eu /* r0 user, r1 mask */
#define BN6_COPY_REVEAL   0x080E2718u /* r0 user */

#endif

/* Support attacks and their Gregar counterparts. See docs/rom/bn4.md. */
#ifndef CW_BN4_CHIP_UNITS_H
#define CW_BN4_CHIP_UNITS_H

#define BN4_CHIP_BREATH_FAMILY 0x33
#define BN4_BREATH_STATE      0x080ED412u
#define BN4_T3_BREATH         0x36
#define BN4_BREATH_PANELS     0x080D3DF4u
#define BN4_BREATH_EFFECT     0x080D3EDCu
#define BN4_T3_BINDER         0x2D
#define BN4_T3_BALL           0x35
#define BN4_BALL_BREAK_SOUND  0x080D39E8u
#define BN4_T4_CIRCGUN        0x5E
#define BN4_CIRCGUN           0x080E8AFCu
#define BN4_T3_CIRCGUN        0x89
#define BN4_T3_CIRCGUN_SHOT   0x8A
#define BN4_CHIP_GUNSOL_FAMILY 0x58
#define BN4_GUNSOL_STATE      0x080EDE0Eu
#define BN4_GUNSOL_BEAMS      0x080E7130u
#define BN4_T4_GUNSOL         0x48
#define BN4_GUNSOL_REQUEST    0x0800C780u
#define BN6_GUNDEL_STATE      0x080EEE20u
#define BN6_GUNDEL_REQUEST    0x080EEE36u
#define BN4_PDRIVER_SUPPORT  0x3E
#define BN4_PDRIVER_UNIT     0x080E9C30u
#define BN4_PDRIVER_ATTACK   0x080E0478u
#define BN4_PDRIVER_SITES    0x080E9D40u
#define BN4_REDSUN_SUPPORT 0x2D
#define BN4_BLUEMOON_SUPPORT 0x2E
#define BN4_REDSUN_METEOR 0x080DDDE8u
#define BN4_CHIP_VANISH 0x080E2D26u
#define BN4_REDSUN_POWER 0x080195CEu
#define BN4_BLUEMOON_POWER 0x08019606u
#define BN4_SUN_MOON_COUNTS 0x0203BE70u
#define BN6_CHIP_VANISH 0x080E266Eu
#define BN6_CHIP_VANISH_STEP 0x080C2674u

#define BN4_DARKNEO_PA          0x080211C4u
#define BN4_DARKNEO_ANLY        0x080211CEu
#define BN4_DARKNEO_OBJECT      0x080EA668u
#define BN4_DARKNEO_SPAWN       0x080CB6E4u
#define BN4_DARKNEO_ARM         0x080CB496u
#define BN4_DARKNEO_SHOT        0x080E11A8u
#define BN4_GEAR_SPAWN         0x080E72ECu
#define BN4_GEAR_OBSTACLE      0x080DBE84u
#define BN4_GEAR_STATES        0x080DBEDCu
#define BN4_PAUSED_ACTOR       0x0801466Au
#define BN6_PAUSED_ACTOR       0x0801BE28u
#define BN4_SIGNAL_RUN         0x080DD5E4u
#define BN4_SIGNAL_STATES      0x080DD5F8u
#define BN4_APPEAR_BITS_CLEAR  0x080019B4u
#define BN6_APPEAR_BITS_CLEAR  0x0800138Eu
#define BN4_CHAIN_MARK         0x080E6718u
#define BN6_BUG_HANDLERS       0x0813E9F8u
#define BN6_HP_BUG_STEP        0x08010230u
#define BN6_CUST_BUG_STEP      0x080102ACu

#define BN6_OBJ_SPRITE_TICKS  0x91        /* sprite frame's remaining ticks, SignlRed */
#define BN6_BARRIER_TICK      0x0801A874u /* r4 collision data, time running, the barrier duration read */
#define BN6_BARRIER_DAMAGE    0x0801A8E0u /* ... continue to the damage calculation */
#define BN6_BARRIER_BROKEN    0x0801A956u /* its HP spent, before kinds 8 and 10 keep their kind */
#define BN6_BARRIER_ABSORB    0x0801A96Eu /* clear damage for this hit */
#define BN6_BARRIER_DONE      0x0801A9A2u /* pop r4, r6, pc */

#endif

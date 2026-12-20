/* BN4's holding panels (SandRing) in BN6's battle, docs/rom/bn4.md */
#ifndef CW_BN6_HOLDING_H
#define CW_BN6_HOLDING_H

#define BN6_CAN_MOVE_TEST    0x0800E5ECu /* tst r4,r1: flags against 0x5040 */
#define BN6_CAN_MOVE_TEST2   0x0800E606u /* ... against 0x1040 */
#define BN6_SLIDE_TYPE       0x08016768u /* cmp r4,#9: the panel after the test of ice */
#define BN6_SLIDE_LEFT       0x1B        /* slide steps left, decremented after the panel test */
#define BN6_PANEL_COUNT_BLINK 0x0800C478u /* ldrb r2,[r7,#2]: type drawn while the timer runs */
#define BN6_PANEL_COUNT_DRAW  0x0800C484u /* strb r2,[r7,#6]: store it */
#define BN4_PANEL_HOLD_FRAMES 0xBE       /* BN4_SET_PANEL_TYPE, counted by BN4_PANEL_STEP */
#define BN4_PANEL_ANIM_3      0x080096A8u /* palette 3's list, at 0x080095BE */
#define BN4_PANEL_ANIM_7      0x080096C8u /* ... palette 7's */
#define BN4_HOLD_ANIM_FRAMES  6          /* the steps' moduli at 0x080095B6 and 0x080095DC */

#endif

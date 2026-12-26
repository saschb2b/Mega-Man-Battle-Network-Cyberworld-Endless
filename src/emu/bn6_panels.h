/* BN6's battlefield panels as its engine keeps, updates, draws and acts on
 * them, where BN5's lava and sea come into its free panel types (src/emu/
 * xpanels.c; docs/rom/bn5-world.md, BN5's lava and sea in BN6's engine; issue
 * #82). The panels themselves are bn6.h's (BN6_FIELD_PANELS, BN6_PANEL_*);
 * Gregar's addresses, found by the panels' routines in the ROM. */
#ifndef CW_BN6_PANELS_H
#define CW_BN6_PANELS_H

/* A panel's fields past bn6.h's, and its types the engine names */
#define BN6_PANEL_ANIM        0x06        /* Drawn as: the type a panel is drawn as (its type; 1 or 2 while a hole closes or a conveyor runs out) */
/* (the field init's other stores, 0x0800C51A-0x0800C566, r4 the column and r5 the row: none of them in BN4's panels) */
#define BN6_PANEL_IN_FIELD    0x00        /* u8 from BN6_PANEL_IN_FIELD_TABLE by row * 8 + column (0x0800C51A); 0 not drawn (bn6f's Visible:
                                           * object_hidePanel, BN6_PANEL_HIDE, Gregar's columns and BN4's Duo's) */
#define BN6_PANEL_HIDE        0x0800CE33u /* object_hidePanel (r0 the column, r1 the row): its +0 0 */
#define BN6_PANEL_IN_FIELD_TABLE 0x0800C590u /* ... 40 bytes (0x0800C516's literal) */
#define BN6_PANEL_SIDE_COPY   0x04        /* u8 its side again (0x0800C54A) */
#define BN6_PANEL_SIDE_DRAWN  0x07        /* u8 its side a third time (0x0800C54C) */
#define BN6_PANEL_BLINK_TYPE  0x08        /* u8 the type a panel changer's blink last drew it as (BN6_PANEL_BLINK_SET's r2), kept after */
#define BN6_PANEL_BLINK_SIDE  0x09        /* u8 ... and the side (its r3) */
#define BN6_PANEL_BLINKING    0x0D        /* u8 1 while the blink is to be drawn (BN6_PANEL_BLINK_SET), cleared as it is */
#define BN6_PANEL_COLUMN      0x0A        /* u8 its column (0x0800C55A) */
#define BN6_PANEL_ROW         0x0B        /* u8 its row (0x0800C55C) */
#define BN6_PANEL_SPOT        0x0C        /* u8 from BN6_PANEL_SPOT_TABLE by row * 8 + column (0x0800C558) */
#define BN6_PANEL_SPOT_TABLE  0x0800C5B8u /* ... 40 bytes (0x0800C554's literal) */
#define BN6_PANEL_HOLE_STEP   0x0800C3D4u /* hole timer and the last 60 ticks' blink (0x0800C3F2) */
#define BN6_PANEL_STATE       0x0E        /* u16 0x258 at the field's start (0x0800C488's r1, stored at 0x0800C562; BN4's +0xC) */
#define BN6_PANEL_SIDE_TIMER  0x10        /* u16 the side's timer (the setter 0x0800CC14 stores it, BN5's +0x12: tests/xdiff/legit.json's
                                           * panel layout), 0 at the field's start */
#define BN6_PANEL_TIMER       0x12      /* Timer, u16: a conveyor's frames left (0x708 as one is made); 0x708 written every frame on most others */
#define BN6_PANEL_TIMER_IDLE  0x708       /* BN6_PANEL_TIMER: what it holds where it is not counting (a field's start writes it, 0x0800C564) */
#define BN6_PANEL_VOLCANO     8           /* BN6_PANEL_TYPE: a volcano (an eruption every 140 frames, 0x0800C438; an Aqua hit cools it plain) */
#define BN6_PANEL_CONVEYOR    9           /* BN6_PANEL_TYPE: the first conveyor (9 pushes up, 10 down, 0x0B left, 0x0C right: seen headless, lab.h), ... */
#define BN6_PANEL_CONVEYOR_UP 9          /* ... each by where it pushes: up, */
#define BN6_PANEL_CONVEYOR_DOWN 10       /* ... down, */
#define BN6_PANEL_CONVEYOR_LEFT 11       /* ... left */
#define BN6_PANEL_CONVEYOR_RIGHT 12      /* ... and right */
#define BN6_PANEL_CONVEYOR_END 12         /* ... to the last (9-12: they push what stands on them, 0x0801A39C, and run out to plain) */
#define BN6_PANEL_TYPES       13          /* BN6_PANEL_TYPE: past its last, how many it has (0-12); none of its fields or code names 13-15, which the engine gives BN5's lava and sea */

/* The flags each type gives, in IWRAM: _object_updatePanelParameters
 * (0x030078DC, from 0x0800C928 and the hit pass) ORs its type's word in
 * (bn6.h's BN6_PANEL_FLAGS_OF, the image of the table); the IWRAM
 * routines are copied from their image in ROM as the game powers on */
#define BN6_IWRAM_IMAGE       0x081D6000u /* the IWRAM routines' image in ROM, copied to BN6_IWRAM_CODE */
#define BN6_IWRAM_CODE        0x03005B00u /* ... where they run (an IWRAM address less this, plus the image, is its byte in ROM) */
#define BN6_PANEL_FLAGS_REF   0x0300791Cu /* the literal naming the table (ldr r3,[pc,#0x28] at 0x030078F0), image 0x081D7E1C: */
#define BN6_PANEL_FLAGS_IW    0x03007920u /* ... the table's copy in IWRAM, 13 words, getPanelDataOffset's code after it (0x03007954) */

/* A panel hit by an attack of an element (IWRAM 0x03007704, run by the hit
 * pass for each panel an attack's region covers, 0x030075B0): grass burns
 * plain under Fire, a volcano cools plain under Aqua, a conveyor stops
 * under Wood */
#define BN6_PANEL_HIT         0x03007704u /* the routine (r0 column, r1 row, r2 the attack's collision data): +2 its element */
#define BN6_PANEL_HIT_COOL    0x03007742u /* ... its cmp r0,#8 (the volcano's), from where the volcano's and the conveyors' tests run to the */
#define BN6_HIT_COOL_SPAN     0x30        /* ... last pop (0x03007770): their bytes, the image's at 0x081D7C42 */
#define BN6_SET_PANEL_TYPE_IW 0x030079A0u /* bn6f object_setPanelType in IWRAM (r0 column, r1 row, r2 type): a panel of type 0 refused, 9-12 given 0x708 */
#define BN6_SET_PANEL_TYPE    0x0800CC0Au /* ... its ROM entry, every chip's and attack's: push {r4,r5,r6,lr}, then BN6_SET_PANEL_TYPE_IW */
#define BN6_PANEL_BLINK_SET   0x0800CC52u /* a panel (r0 column, r1 row) drawn as type r2 on side r3 while a chip's panels blink: its +8, +9 and +0xD 1
                                           * (seven calls from BN6's own panel changer's code, 0x080E31DC on); BN4_PANEL_BLINK_SET's twin by reading */
#define BN6_PANEL_COUNT       0x0800CDB4u /* how many panels of type r0 (BN6_PANEL_TYPE) the side r1 (BN6_PANEL_ALLIANCE) holds, rows 1-3, columns 1-6:
                                           * BN4_PANEL_COUNT's twin, instruction for instruction but for the fields each game reads */
#define BN6_WEAKNESS          0x03007440u /* IWRAM: a byte by element x 5 + the attacker's element (0-4), the damage's shift: 1 where it is weak (0x0300742E) */
/* What a hit adds for the panel its victim stands on (IWRAM 0x03007668,
 * from the hit pass at 0x03007416 and 0x030076F6, each result added to the
 * victim's +0x82 or +0x94): r0 the victim's collision data, r1 the
 * attack's; back in r0 the attack's damage once more for Fire on grass,
 * else 0. BN5's twin (BN5_PANEL_BONUS) doubles Elec on sea as well: BN6's
 * branches past that test, the body it took left behind it */
#define BN6_PANEL_BONUS       0x03007668u /* the routine, push {r4,lr}; its */
#define BN6_PANEL_BONUS_TESTS 0x03007678u /* ... tests, cmp r1,#1 (r0 the panel's type, r1 the attack's element, r4 its collision data), to */
#define BN6_PANEL_BONUS_SPAN  0x16        /* ... its last pop (0x0300768C): their bytes, the image's at 0x081D7B78 */

/* A panel's update each frame (0x0800C380, from the field's loop
 * 0x0800BFC4, r7 the panel), and what stands on one (0x0801A186, from each
 * actor's pre-step after its status step) */
#define BN6_PANEL_FIELD_STEP  0x0800BFC4u /* the field's step each frame: each panel's update, then a cracked one's flags kept (its store */
#define BN6_PANEL_FLAGS_LAST  0x18        /* ... at 0x0800C004, the flags from 0x0800C8F8): u32 a cracked panel's flags as of the last
                                           * frame, 0 on any other, read by its update (0x0800C404: one left by what stood on it breaks);
                                           * BN4's +8 (BN4_PANEL_FLAGS_LAST) */
#define BN6_PANEL_UPDATE      0x0800C380u /* the per-panel update: holes close, cracks break, volcanoes erupt, conveyors run out; its */
#define BN6_PANEL_UPDATE_CONVEYOR 0x0800C3B8u /* ... cmp r0,#9, r0 the type, where 9-12 go to their timer's count (0x0800C45C), the rest have 0x708 written */
#define BN6_PANEL_STEP        0x0801A186u /* what the panel under an actor does to it (r5 the object): poison and grass; */
#define BN6_PANEL_STEP_POISON 0x0801A1AAu /* ... its cmp r0,#4, r0 the panel's type, r7 the object's collision data: poison's 1 HP a 7 frames */
#define BN6_OBJECT_STATUS     0x0801A802u /* each actor's status step (paralysis, freeze, bubble), push {r4,r6,lr}: its pre-steps' first call,
                                           * where BN5's call its lava step first (the six of 0x0801A9E2-0x0801AC96) */
#define BN6_STEP_OBSTACLE_A   0x0801AD3Cu /* an obstacle's pre-step (0x0801AD12, 12 callers): ldrb r4,[r7,#0xf], where BN5's twin steps it on lava */
#define BN6_STEP_OBSTACLE_B   0x0801AD94u /* ... another's (0x0801AD6A): bl 0x0800E420, the same */
#define BN6_STEP_OBSTACLE_C   0x0801ADC8u /* ... another's (0x0801AD9E, 4 callers): ldrb r4,[r7,#0xf], the same */
#define BN6_STEP_OBSTACLE_D   0x0801AE24u /* ... another's (0x0801ADFA): bl 0x0801AE56, the same */
#define BN6_STEP_OBJECT       0x080DA5FAu /* an object's routine (0x080DA5EE, holy halving its damage): bl 0x0800E3BE, the same */
#define BN6_PANEL_COORDS      0x0800E276u /* panel (r0 column, r1 row) as the screen's x and y, 16.16, in r0 and r1 */
#define BN6_PLACE_JITTER      0x0801BDDEu /* (r1, r3) moved by a random amount in r0's range, a random number drawn (0x0800151C) */
#define BN6_SPAWN_SPARK       0x080E1C00u /* the fourth kind's type 4, the spark a buster shot strikes with, at (r1, r2, r3), r4 its parameter, r5 its owner */
#define BN6_SPAWN_DEBRIS      0x080E23C0u /* the fourth kind's 9, a rock's debris (BN4_SPAWN_DEBRIS's twin); its init 0x080E22FC sets up */
#define BN6_DEBRIS_ART        5           /* the list 4 number at BN6_DEBRIS_SPRITE, both rock sizes */
#define BN6_DEBRIS_SPRITE     0x080E230Au /* ... sprite list 4 number 5 (movs r2,#5), BN6's own rock art, where BN4's sets up 0x0E */
#define BN6_BATTLE_FLAGS      (BN6_BATTLE_STATE + 0x32) /* u16, BN6_TIME_STOP while time is stopped (bn6f's test 0x0800A098, from 0x0800A2F0) */
#define BN6_TIME_STOP         4           /* BN6_BATTLE_FLAGS: time stopped (a Navi chip's) */

/* What a panel's code reads of a collision data (BN6_T1_COLLISION, its
 * fields as bn6.h's BN6_COLL_*) */
#define BN6_COLL_ELEMENT      0x02        /* Element: 0 none, 1 Fire, 2 Aqua, 3 Elec, 4 Wood */
#define BN6_COLL_PANEL_X      0x0A        /* the panel it stands on: its column, */
#define BN6_COLL_PANEL_Y      0x0B        /* ... and its row */
#define BN6_COLL_HIT          0x0F        /* the hit's bits (3: struck): BN5 ORs them into its +0x18 and +0x19 too, which it ORs here, BN6 here alone */
#define BN6_STRUCK_PUSHED     0x0801AC06u /* ... the struck pass of the first kind, r4 those bits: a push bit (0x3C) with bit 0x40 gives the status
                                           * 0x100 and clears the flinch's 4 (to 0x0801AC2E), one without it the push alone's 0x10 (0x0801AC32-0x0801AC44);
                                           * each stores the step's kind 1 at the object's +0x0F. BN4_STRUCK_PUSHED: bit 0x01 where BN6 reads 0x40 */
#define BN6_COLL_DAMAGE       0x2E        /* u16, an attack's damage, what each of its hits deals (BN5's +0x2E too) */
/* (BN6_COLL_FLAGS, bn6.h's, its object's flags as bn6f's object_getFlag reads them, 0x0801A166: poison spares 0x08000028,
 * lava 0x20 and 0x88000206, its damage 9) */
#define BN6_COLL_ALLIANCE     0x04        /* its side (BN4's +3: bn4.h, BN4_COLL_ALLIANCE; the setup writes it, BN6 0x08019FB4) */
#define BN6_COLL_FINAL_DAMAGE 0x80        /* u16, the HP a frame's hits take (BN5's +0x78: legit.json's collision layout; BN4's +0x28) */
#define BN6_PLAYER_HIT_RETURN 0x0801BA40u /* applyDamageToPlayer returns here after subtracting BN6_COLL_FINAL_DAMAGE, adjusted for UnderSht */
#define BN6_PANEL_RESERVER    0x1C        /* a panel's (BN6_PANEL_SIZE): the object that reserved it (BN4's +0x14, BN5's the same place) */
#define BN6_AI_ATTACK_VARS    0xA0        /* an AI data's attack's variables (bn6.h, BN6_T1_AI_DATA; BN4's +0x70, bn4.h BN4_AI_ATTACK_VARS) */
#define BN6_COLL_DAMAGE_ADD   0x84       /* u16, damage taken outside a hit (lava's), taken off at 0x0800EAC4 */
#define BN6_COLL_POISON       0x8C        /* u16, poison's damage, a point each 7 frames (the sea's on a Fire object, as xpanels.c brings it) */
#define BN6_COLL_POISON_TIMER 0x08        /* u8, the frames to poison's next point on a poison panel: BN6_PANEL_STEP_POISON's ldrb [r7,#8], less 1
                                           * a frame, 6 again with a point (0x0801A1B8-0x0801A1C2), 0 off poison (0x0801A1D0); BN4's +6 */
#define BN6_COLL_FIRE_DAMAGE  0x96        /* u16, the frame's Fire damage (+0x94 to +0x9C the five elements', summed at 0x0801A916) */
#define BN6_COLL_ELEM_DAMAGES 0x94        /* five u16, the frame's damage by element (0 none, 1 Fire, 2 Aqua, 3 Elec, 4 Wood), */
#define BN6_ELEM_DAMAGES_SUM  0x0801A916u /* ... summed here (movs r0,#0x94; ldrh ... to +0x9C; BN4's +0x3C at BN4_ELEM_DAMAGES_SUM) */
#define BN6_COLL_HIT_DAMAGES  0x82        /* five u16, a frame's hits' damage by the attack's element: the hit pass (its image
                                           * 0x081D7906-0x081D7910) adds each hit's, times its multiplier, at +0x82 + 2 * its element
                                           * (BN4's +0x2A, its hit pass 0x08012C74; lava's Fire, BN6_COLL_DAMAGE_ADD, the second) */
#define BN6_COLL_ELEC_TALLY   0x78        /* u16 an Elec hit's damage again, BN6's own: the hit pass adds it where the attack's
                                           * element is 3 (0x081D78F8-0x081D7904), and the frame's step adds it to the Elec hit
                                           * damage while the struck's +6 is 8 (0x0801A8E0-0x0801A8F6); BN4's hit pass keeps none */

/* BN5's sea's submerge (bn5.h, BN5_SEA_SUBMERGE), which BN6's engine dropped
 * (its bubble took the collision data's flag and timer), made again by
 * xsea.c: where its steps go in BN6's status step of MegaMan and the Navis
 * (0x0801AF44, BN5's 0x08017BD0), and the tests of an object hidden that
 * BN5 makes of the invisible and the submerged alike */
#define BN6_STATUS_SEA        0x0801B132u /* bl 0x08014326, after the invisibility's timer (0x08010162, BN5's 0x0800DEE0): where BN5's sea's
                                             test runs (BN5_SEA_SUBMERGE, at 0x08017D7C) */
#define BN6_STATUS_HIDE       0x0801B16Eu /* bl 0x0801A166, after the sprite's steps: where BN5 hides what is hidden (BN5_HIDE_STEP, at
                                             0x08017DB4); BN6's own of it, 0x0801012C, which hides the invisible, is called by nothing */
#define BN6_COLL_MADE         0x080198CAu /* str r0,[r5,#0x54]: a collision data made (0x08019892), r0 it; BN5's clears its submerge with it */
#define BN6_COLL_PANEL_BYTE   0x0C        /* u8, what 0x0800E994 gives of its panel, written by the collision panels' update (0x0801A04C, at
                                           * 0x0801A062; BN4's +0x0A) */
#define BN6_DIRECTION         0x0800E994u /* the direction from a panel (r2, r3) to another (r0, r1), r4 the object's side (+0x16): 1 up,
                                           * 2 down, 4 right and 3 left on side 0 and the other way on side 1, 5 two panels on or a diagonal
                                           * move; read by 0x0800E498 (by +0xC, from 0x0800E468). BN4's rule BN4_DIRECTION by the screen */
#define BN6_HP_LOW_STEP       0x0801C840u /* the HP gauge's step, entry 4 of the HUD's table 0x0801BF10: BN4_HP_LOW_STEP's twin from its HP
                                           * test on, its count +6 to 45, then sound 0x84 (0x0801C880) */
#define BN6_COLL_COUNTER      0x0D       /* u8, its counter time (its window to be countered), set by 0x0800E9DC at 0x0800E9F6 (BN4's +0xB) */
#define BN6_COLL_HIT_KIND     0x09        /* u8 set by 0x0801A140 (BN4's +7, 0x08012F74) */
#define BN6_COLL_STATUS_GIVEN 0x10        /* u8 the status a hit gives, from its object's +6 (0x0801A258), passed by the hit pass at
                                           * 0x081D784E to the struck's BN6_COLL_STATUS_TAKEN (BN4's +0xE) */
#define BN6_COLL_STATUS_TAKEN 0x11        /* u8 (0x081D7854; BN4's +0xF) */
#define BN6_PLAYER_STATUS_CALL 0x0801ACE8u /* the player's frame's (0x0801AC6C, r5 him) bl BN6_STATUS_TAKEN, which puts the status a
                                            * hit gave him on him: passed over where NaviStats +0x29 or his form (+0x2C) is 7, his
                                            * form 0x13, or NaviStats +0x52 set (0x0801ACC6-0x0801ACE6), */
#define BN6_PLAYER_STATUS_PAST 0x0801ACECu /* ... and where those go, past it */
#define BN6_COLL_SET_UP       0x0801A082u /* r1, r2 its regions, r3 its +0xE, r5 the object: its collision data's hit masks set from them
                                           * (+0x30, +0x34 by 0x0801A0BA), +0x2E its +0x2C: BN4's 0x08012ED0 (its +0xC, +0x58, +0x5C) */
#define BN6_PLAYER_LAST_CALL  0x0801AD0Cu /* the player's frame's last call, bl BN6_PLAYER_LAST, before its pop (BN6_PLAYER_FRAME_END), */
#define BN6_PLAYER_LAST       0x0800EB9Eu
#define BN6_COLL_PUSH         0x12        /* u16 a hit's, given the struck's +0xA4 where its low byte is not 0 (0x081D78BA; BN4's +0x74) */
#define BN6_COLL_PUSH_TAKEN   0xA4        /* u16 the struck's (0x081D78C6; BN4's +0x48) */
#define BN6_COLL_MET          0x68        /* u32 the index bits of those it met (0x081D7B1E-0x081D7B30; BN4's +0x4C) */
#define BN6_COLL_HITS_BACK    0x6C        /* u32 the other's alliance word ORed in (0x081D7BD2-0x081D7BD8; BN4's +0x50) */
#define BN6_COLL_STRUCK_BY    0x7C        /* u32 the striker's index bit ORed in by the hit pass (0x081D7832-0x081D7838): BN4's hit pass has no such
                                           * store (0x08012BDC-0x08012BE8 ORs the alliance word alone) */
#define BN6_COLL_HITS_WORD    0x70       /* u32 the struck's, the attacker's alliance word ORed in (0x081D7840; BN4's +0x54) */
#define BN6_COLL_HITS_TAKEN   0x92        /* u16 one more a hit of the bit (0x081D78B0; BN4's +0x3A) */
#define BN6_COLL_SETUP_ARG    0x0E     /* u8, the collision setup's r3 (0x08019FB4, at 0x08019FBA; BN4's +0x0C, bn4.h BN4_COLL_SETUP_ARG) */
#define BN6_COLL_OBJ_2E       0x07        /* u8, its object's +0x2E as the setup copies it (0x08019FDA; BN4's +0x05) */
#define BN6_COLL_HIT_MASKS    0x30        /* two u32, the alliance words from BN6_COLL_MASKS by alliance and region (0x08019FE8, 0x0801A004;
                                           * BN4's +0x58) */
#define BN6_COLL_OBJECT       0x38        /* u32, its object (the setup's first store, 0x08019FB8; BN4's +0x60) */
#define BN6_COLL_INDEX_BIT    0x44       /* a collision data's own bit of the 32 (bn6f CollisionIndexBit, set as the pool is made, 0x08019884) */
#define BN6_TOOLKIT_COLLISION 0x30        /* eToolkit +0x30: the collision data's pool, BN6_COLL_COUNT of BN6_COLL_SIZE, each +0 not 0 while an object
                                           * holds it (the take 0x08019892, the free 0x080198CE; BN4_TOOLKIT_COLLISION) */
#define BN6_COLL_COUNT        32
/* What strikes on each panel: a u32 a panel, row * 8 + column as
 * BN6_FIELD_PANELS, the BN6_COLL_INDEX_BIT of every collision data whose
 * region covers it. An object's update takes its bit off (IWRAM 0x0300787C)
 * and presents it again (0x03007864); the hit test (0x030075F8) goes by the
 * bits alone, never by the data's +0, so one left behind by an object
 * freed strikes on with whatever its data holds */
#define BN6_PANEL_STRIKES     0x02034F60u /* the words, zeroed as a battle is set up (0x08019FA4), */
#define BN6_PANEL_STRIKES_COUNT 40        /* ... this many (its 0xA0 bytes): rows 0-4, columns 0-7 */
#define BN6_HIT_HIDDEN        0x0300724Au /* the hit gate's test of an invisible target (IWRAM, the image at 0x081D774A): movs r4,#4; tst r0,r4;
                                             beq; ldr r4,=0x1008; tst r3,r4; bne; pop (r0 the target's flags, r3 the attack's +0x30, r6 the
                                             attack's collision data, r7 the target's), */
#define BN6_HIT_HIDDEN_SPAN   14          /* ... its bytes, to the gate's next test (0x03007258); */
#define BN6_HIT_HIDDEN2       0x0300728Cu /* ... and its test the other way (the image at 0x081D778C): movs r4,#4; tst r2,r4; beq; ldr r3,
                                             [r7,#0x30]; ldr r4,=0x1008; tst r3,r4; bne; pop (r2 the first's flags, r6 its collision data), */
#define BN6_HIT_HIDDEN2_SPAN  16          /* ... its bytes, to the next (0x0300729C) */
#define BN6_SHOW_AFTER_HIDDEN 0x080E2728u /* tst r0,r1 (r1 4, r5 the object): an attack's end showing its user unless invisible (BN5's
                                             0x080E153E tests 0x80000004) */
#define BN6_CHILD_HIDDEN      0x080C643Cu /* tst r0,r1 (r1 4, r5 the parent): the first kind's 0x5E hidden with its parent (BN5's 0x080C4782
                                             tests 0x80000004) */
#define BN6_AI_TRAITS         0x48        /* an AI's data's traits (u32; BN5's at the same place), */
#define BN6_TRAIT_SUBMERGES   0x20        /* ... goes under on sea (BN5's: ToadMan's, ToadSoul's) */
#define BN6_SEA_KEPT_UP       0x00500C00u /* the object's flags (BN6_COLL_FLAGS) that keep it up (BN5's 0x0800DF76) */
#define BN6_OBJ_VISIBLE       0x02        /* an object's +0: drawn this frame */
/* ... and what BN5's sea does to a non-Aqua object stepping onto it, which
 * BN6's twin of the step (BN5_PANEL_ARRIVED) lacks: holds it */
#define BN6_STEP_KIND_READ    0x0800E46Cu /* BN6's movement step (0x0800E468) reading the push's kind (ldrb r0,[r5,#0xf]) after its push
                                             {r4,lr} and sub sp,#16, where BN5's tests kind 3 (BN5_STEP_PULL), */
#define BN6_STEP_DIRECTION    0x0800E4C8u /* ... a direction's step (BN5's 0x0800C998): r0 the direction, back r0 and r1 its columns and rows,
                                             r2 its third byte */
#define BN6_STEP_PANEL_TAKES  0x0800E5ACu /* ... whether the object may step onto (r0, r1): its flags as the answer (BN5's 0x0800CA2C) */
#define BN6_SLIDE_ROW_MUL     0x08016822u /* the kind-3 slide's move a frame down a row: muls r2,r0 (r2 BN6_SLIDE_ROWS, r0 the step's row, r5 the
                                             object), then added to its +0x38 */
#define BN6_SLIDE_ROWS        0x08016838u /* ... the literal it reads: 0x00060000, 6 pixels (BN5's 8 for its magnet, BN5_PULL_ROWS) */
#define BN6_DIRECTION_STEPS   0x0800E4E8u /* ... BN6_STEP_DIRECTION's table: a direction's column and row (signed) and a byte, 4 bytes a
                                             direction 0-4 (1 up, 2 down, 3 back, 4 forward; BN5's numbered otherwise, BN5_DIRECTION_STEPS) */
#define BN6_PANEL_ARRIVED     0x0801A36Au /* what the panel an object comes to does (BN5's 0x08017156): the conveyors, ice's slide; */
#define BN6_ARRIVED_TYPE      0x0801A3CEu /* ... cmp r1,#7, the ice's test (r1 the panel's type, r5 the object, r7 its collision data; r0 and
                                             r4 free): where BN5 tests its sea (0xA) too, */
#define BN6_ARRIVED_END       0x0801A3D8u /* ... its pop {r4,r7,pc} */
#define BN6_COLL_IMMOBILE     0x22        /* u16 frames left held (BN5's +0x24), BN6_OBJ_IMMOBILIZED cleared at 0 (0x0800E8E2) */
#define BN6_HOLD_FLASH        0x0801690Au /* the held object's shader from BN6_HOLD_COLOURS by battle timer bit 1 */
#define BN6_HOLD_COLOURS      0x08016930u /* u16 pair, 0 and 0xFFFF */
#define BN6_OBJ_IMMOBILIZED   0x4000      /* BN6_COLL_FLAGS: it cannot move (bn6f OBJECT_FLAGS_IMMOBILIZED) */
#define BN6_OBJ_FLOATS        0x20        /* BN6_COLL_FLAGS: it floats (bn6f OBJECT_FLAGS_FLOATSHOE) */
#define BN6_SEA_HOLD          0x14        /* the frames BN5's sea holds it (movs r0,#0x14 at 0x080171D4) */
#define BN6_OBJ_FLASHING      0x02        /* BN6_COLL_FLAGS: flashing, BN6_COLL_FLASH frames: the Invis chip's status (0x08010474, sound 0x93; BN5's
                                             0x0800E17C, BN5_COLL_FLASH), which SearchSoul's ready (the fourth kind's 0x8F, 0x080EB5E4) finds on
                                             the other side with 0x200 and clears */
#define BN6_OBJ_HIDDEN        0x04        /* BN6_COLL_FLAGS: invisible (BN5's 0x80000004 the invisible and the submerged) */
#define BN6_COLL_INVISIBLE    0x26        /* u16 the invisibility's frames, 0xFFFF for ever (BN4_COLL_INVISIBLE, +0x1A) */
#define BN6_INVISIBLE_STEP    0x08010162u /* its timer, from the status step (0x0801B12E): BN4_INVISIBLE_STEP's twin, sound 0x94 */
#define BN6_HIDE              0x080101AEu /* r0 frames: invisible (+0x26, flag 4, +0 bit 2 cleared; BN4_HIDE's twin) */
#define BN6_SHOW              0x080101C4u /* shown (+0x26 0, flag 4 cleared; BN4_SHOW's twin) */
#define BN6_COLL_HIDE_MARKER  0x50        /* u32 the invisible's marker (BN4_COLL_HIDE_MARKER, +0x7C; BN5's sea's marker's place too) */
#define BN6_HIDE_STEP         0x0801012Cu /* the invisible not drawn, its marker (the fourth kind's 0x3E) at the collision data's +0x50:
                                             BN4_HIDE_STEP's twin, which nothing calls (BN6_STATUS_HIDE its place) */

/* How the panels are drawn: each frame (0x0800C5E0, from the battle's
 * three loops) the panel palettes' animations step (0x0800C192), then
 * each panel's 5x3 tiles go to BG2's map from the tile table by its
 * animation, alliance and row (0x0800C01C); the tiles and palettes are
 * loaded as a battle begins (0x080075CA) */
#define BN6_PANEL_DRAW_ANIMATED 0x0800C5E6u /* the panels' draw, past its palette step (ldr r7,[pc,#0x2e4]): the palettes as they will be shown */
#define BN6_PANEL_TILES       0x086DDA1Cu /* the tile table: 32 bytes per type x 6 + alliance x 3 + row - 1 (5x3 BG map entries), BN6_PANEL_TYPES types; */
#define BN6_PANEL_TILES_REF   0x0800C07Cu /* ... its one literal (0x0800C060's ldr r6) */
#define BN6_PANEL_LIP         13          /* ... past its types two highlights (entries 78, 79), then the field's front edge, 80 yours and 81 the foes':
                                           * read as this type, alliance 0 row 2 and alliance 1 row 0 */
#define BN6_PANEL_TILESET     0x086DBB24u /* the panels' tiles (LZ77), 498 of them to VRAM from tile 0xA3 (0x06001460), BG2's char base 0; */
#define BN6_PANEL_TILESET_REF 0x0800761Cu /* ... its one literal (0x080075E2's ldr r0); tiles 0x295-0x3FF free in a battle */
#define BN6_TILE_PANELS       0xA3        /* ... the first tile they take, */
#define BN6_VRAM_PANELS       0x06001460u /* ... at this address */
#define BN6_PANEL_PALETTES    0x086DE87Cu /* the panels' palettes 1-8 (copied to BN6_BG_PALETTE + 0x20 from the loader's list 0x080075F0):
                                           * 1 plain, holes, cracks and grass, 2 poison and volcanoes, 3 ice and conveyors, 4 holy; 5-8 the enemies' side's */
#define BN6_PANEL_ANIMS       0x0800C1DCu /* the panel palettes' six animations (0x0800C192): 2, 6, 3, 7, 4, 8; */
#define BN6_PANEL_ANIM_FRAMES 0x02036740u /* ... each one's frame (+2, +4 .. +0xC) and the frames to its next (+3, +5 .. +0xD), reset at a battle's start */
#define BN6_FRAME_COUNT       0x0200A210u /* u16, one more each frame of the main loop (0x08000300, through eToolkit +0x24; bn6f iCurrFrame) */

/* Whose each column is: a battle's column pattern, its BattleSettings' +6
 * (BN5's the same, 0x0802B416, and BN5's liberation battles' fields by the
 * dark round a panel, bn5_liberation.h's BN5_LIB_LEVEL_FIELD). BN6 keeps
 * BN5's Surrounded whole, though no battle of its own asks it: the field,
 * an object's facing and MegaMan's turn round on L or R */
#define BN6_SIDES_OF          0x0802D26Au /* the battle's pattern (bn6f GetBattlePanelColumnPattern): bit (column - 1) set, the enemy's column, */
#define BN6_SIDES_SET         0x0800C4BCu /* ... as the field is made (bn6f sub_800C4BC, from 0x080079F0): each column's owner, every row */
#define BN6_SIDES_PLAIN       0x38        /* ... columns 1-3 MegaMan's, 4-6 the enemy's (every random battle's and boss's) */
#define BN6_ESCAPE_WEIGHT     0x36        /* a random battle's BattleSettings +1, as Central Area's have it: what the escape roll (bn6f sub_8026F1A, 0x08026F1A) weighs (MaxHP + 4) / 5 against;
                                             * where that is more, the escape is sure, so 0 never refuses (a test battle's, lab_battle.h) */
#define BN6_SIDES_WIDE        0x30        /* ... MegaMan's four, 1-4 */
#define BN6_SIDES_NARROW      0x3C        /* ... MegaMan's two, 1-2 */
#define BN6_SIDES_SURROUNDED  0x33        /* ... the enemy's 1-2 and 5-6, MegaMan's 3-4 between (BN5's liberation battles' Surrounded; */
                                          /* ... BN5's code takes 0x31 and 0x23 for it too) */
#define BN6_SIDES_FACING      0x0800F46Eu /* an object's facing, its +0x17 (BN6_T1_FLIP) where the pattern is none of the three plain ones, else 0 */
#define BN6_SIDES_TURNER      0x080141F4u /* MegaMan given his turn (BN6_AI_MODES' BN6_AI_TURNS) where the pattern is none of them and the mode not 9 */
#define BN6_AI_TURNS          0x400       /* ... the bit: L or R turns him round (0x08013072: BN6_AI_FLAGS 0x1000 or 0x2000 by his facing), */
#define BN6_SIDES_KEYS        0x08013044u /* ... where else, the gauge full, L or R asks the Custom screen (0x0801306A: the battle's flags 0x10) */
#define BN6_MOVE_END          0x0810A9EAu /* a virus's move ended (the shared teleport's 0x0810AD66 and two families' own moves): its sprite turned by its
                                           * +0x17 (0x0800F2C6); BN5's twin 0x08104B96 first sets that facing from the field, Surrounded's two sides
                                           * facing each other, which BN6's dropped (moved_facing.h) */
/* AreaGrab's column: the grabber's side's hindmost column wholly its own, then the first from there forward that holds a
 * panel of the other side's (bn6f sub_800D58C, 0x0800D58C; AreaGrab's object, the fourth kind's type 3, its action 8 at
 * 0x080E1A90, and four more callers) */
#define BN6_GRAB_OWN_COLUMN   0x0800D5BAu /* ... the first search (bn6f sub_800D5BA): r6 the column from the object's, r4 the step, against its facing first */
#define BN6_GRAB_TURN         0x0800D5E4u /* ... where the walk left the field (0x0800CC72 said so): ldrb r6,[r5,#0x12], the step made the facing's, and on; */
                                          /* ... no test that it had turned already, so with no such column on the field it never ends (grab_search.h) */
#define BN6_GRAB_FOUND        0x0800D5E0u /* ... its end: adds r0,r6,#0; pop {r4,r6,r7,pc} */
/* A panel taken for a while, and handed back: a column's timer runs while it holds a panel of the other side's
 * (docs/rom/liberation.md, A panel taken and handed back; issue #837). No code of ours uses them yet */
#define BN6_PANEL_SIDE_SET    0x0800CC14u /* bn6f object_setPanelAlliance (r0 column, r1 row, r2 side): a panel of type 0 refused,
                                           * its BN6_PANEL_SIDE_TIMER 0; four callers, each followed by BN6_COLUMN_TIMER_SET */
#define BN6_COLUMN_TIMER_SET  0x0800CC36u /* bn6f object_setPanelAllianceTimerLong (r0 column): its BN6_COLUMN_TIMER 0x708; called at */
                                          /* ... 0x080C7D76, 0x080CE3EA, 0x080E795A and 0x0810D904 (Catack's) */
#define BN6_COLUMN_SIDES      0x02034010u /* the columns' record, BN6_COLUMN_SIDES_SIZE a column (1-6 at + column * 8): +1 set as its timer
                                           * ran out, +2 its panels of the other side's, +3 those of them nothing stands on, +4 and +5 their
                                           * rows' masks (bn6f sub_800C6F0's four results), */
#define BN6_COLUMN_TIMER      0x06        /* ... +6 u16 the timer, cleared where the column holds no panel of the other side's */
#define BN6_COLUMN_SIDES_SIZE 8
#define BN6_COLUMN_SIDES_RUN  0x0800C746u /* bn6f sub_800C746, each frame but in a pause or time freeze (0x0800BFD4): counts each column's
                                           * timer down a frame, sets +1 at 0, then hands the taken panels of a run of such columns back
                                           * where nothing stands on them (bn6f sub_800C81E: the side again, BN6_PANEL_SIDE_TIMER 0x5A) */
#define BN6_CATACK_TAKE       0x0810D8E2u /* Catack (AI 7, ids 0x25-0x28; its state table 0x0810DA20) drove onto a panel: where it is not
                                           * its side's (BN6_PANEL_FLAGS 0x20 against its side), BN6_PANEL_SIDE_SET and the timer, */
#define BN6_CATACK_TAKE_END   0x0810D904u /* ... the last its bl to BN6_COLUMN_TIMER_SET */

/* The first panel of a row that a filter takes, searched from the field's edge behind the object (bn6f
 * object_getClosestPanelMatchingRowFiltered, from its r0: 1 the search runs right from column 1, 0 left from
 * column 6; GolmHit's fist, the fourth kind's 0x3F, passes its alliance ^ flip ^ 1, so the edge behind it).
 * Behind MegaMan between a Surrounded field's two sides lies the enemy's, so it found his back: issue #838 */
#define BN6_ROW_SEARCH        0x0800D086u /* ... the routine: r0 the way, r1 the row, r2 and r3 the flags wanted set and clear */
#define BN6_ROW_SEARCH_START  0x0800D09Cu /* ... adds r0,#6: the start column made (6 - 5 x r0), r5 the step, the object at [sp+4] */
#define BN6_ROW_SEARCH_LOOP   0x0800D09Eu /* ... the loop from r0's column (push {r0-r3}; bl object_checkPanelParameters) */
#define BN6_GOLMHIT_FIST      0x080E60F0u /* GolmHit's fist (the fourth kind's 0x3F; the misc family 0x1C's 0x15 spawns it, 0x080E630A,
                                           * at its user's panel with its alliance and flip): its init 0x080E6110, the search 0x080E6144 */

/* The way toward the enemy's side by an object's alliance alone (bn6f object_getEnemyDirection: +1 MegaMan's, -1 the
 * enemy's), where object_getFrontDirection (0x0800E2CA) takes its flip too; 53 calls in Gregar's code */
#define BN6_ENEMY_DIRECTION   0x0800E2C0u /* ... ldrb r0,[r5,#0x16], then object_getAllianceDirection's three (0x0800E2C2) and mov pc,lr */

/* BN6_ROW_PANEL_ACROSS's (bn6_chips.h) two searches of the row, each from the edge of its side's across by its alliance alone
 * (r0 alliance ^ 1 into BN6_ROW_SEARCH's way), which only BN4's moved Meteors calls: issue #846 */
#define BN6_ROW_ACROSS_WAY    0x08016178u /* ... the first's eors r0,r1 (r0 the alliance, r1 1), the object in r5 */
#define BN6_ROW_ACROSS_WAY2   0x08016192u /* ... the second's, the same */

/* BN6's chips that take their start, their way or their flip from their side alone, the alliance (or 1) read into a register
 * the next instruction takes, r5 the object: turned round with MegaMan on a Surrounded field (issue #846) */
#define BN6_SANDWORM_FLIP     0x080E0546u /* SandWrm's worm (sub_80DECBC): strb r0,[r5,#0x17], r0 1: it faces back at its side */
#define BN6_SANDWORM_FLIP2    0x080E088Au /* ... its body's segments (sub_80DF016), the same */
#define BN6_BURNSQR_START     0x080BC8C2u /* BurnSqr's square (sub_80BB048): r0 the alliance, the table at 0x080BC904 its start (+0) and end
                                           * (+2) columns, {5,2,1,6}, walked back toward its user */
#define BN6_TENGU_DASH        0x080BB5FEu /* TenguMan's dash (sub_80B9D6E): lsls r0,#1, r0 the alliance, the start at 0x080BB6A4 by it */
#define BN6_TENGU_DIVE        0x080BB6CAu /* ... his dive (sub_80B9E40): the same, the table at 0x080BB764 */
#define BN6_AIRRAID_EDGE      0x080D4FF2u /* AirRaid's bomb with no foe ahead (sub_80D3770): r0 the alliance, ^ 1, x 5, + 1: the far edge */
#define BN6_MAGNUM_START      0x080BCC16u /* Magnum's cursor (sub_80BB398): r0 the alliance, the start column at 0x080BCC64 by it ({6,1}) */
#define BN6_BLASTMAN_START    0x080BA8D0u /* BlastMan's flames (sub_80B903A): lsls r4,#8, r0 their start column and r4 their way by the
                                           * alliance alone (side 0: from column 0, right), each stopping at the first foe in its row */

/* A panel flag (bn6.h's BN6_PANEL_FLAGS) */
#define BN6_PANEL_SIDE_0      0x00010000u /* BN6_PANEL_FLAGS: an object of side 0 stands on it, what side 1's panel scans want: the Gunner's
                                           * attack step (0x081140F0) asks object_getFirstPanelInDirectionFiltered (0x0800D0BC) for the first
                                           * panel in its front direction by alliance 1's entry of its filter table (0x08114154: wanted
                                           * 0x00010000, forbidden 0x20); issue #777 */

#endif

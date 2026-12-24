/* A virus called to MegaMan's side in BN6 Cybeast Gregar (USA), part of
 * bn6.h's addresses (bn6_battler.h includes this): where its call
 * (src/emu/partner_call.c) stands in the life BN6 gives every virus, from
 * its arrival to its deletion, and what each family's own decision reads
 * (src/emu/partner_moves.c). Its spawn, the frame's tick and the HP store
 * are bn6_battler.h's (BN6_PARTNER_TICK, BN6_PARTNER_CHILD, BN6_HP_STORED).
 * docs/rom/virus-battler.md, its rows on a called virus;
 * docs/rom/virus-families.md, A family's attack. */
#ifndef CW_BN6_CALLED_H
#define CW_BN6_CALLED_H

/* A virus's action (BN6_T1_ACTION), an entry of its family's states (BN6_FAMILY_TABLES' first table) */
#define BN6_ACTION_ARRIVES    0x00        /* into a fight under way (0x080164C0, 0x08016520): BN6_T1_TIMER's 20 frames white, then +0x22's 30, its
                                             colour coming in; 53 in all with the steps between */
#define BN6_ACTION_DECIDES    0x08        /* its own decision, by the step at BN6_AI_STEP: an attack ends here again (BN6_EXIT_ATTACK) */
#define BN6_ACTION_WAITS      0x09        /* its wait, BN6_ATTACK_FRAMES long (0x0810AAE4 or 0x0810AAEA for most; a WindBox has none); past it its attacks
                                             and moves */
#define BN6_ACTION_STRIKES    0x0A        /* a BigHat's, a Cragger's and a Nghtmare's attack */
#define BN6_VIRUS_STRUCK      0x0801ABD2u /* the pre-step of a virus's every frame (0x0801ABB8, its bl at 0x0810A2A2), its panels just gone over
                                             (0x0801A00E: what it met there struck it and was struck), before BN6_OBJECT_STATUS sums the hits
                                             into BN6_COLL_FINAL_DAMAGE: tst r0,r0, r5 the virus */
#define BN6_ACTION_RUN        0x0801B9F2u /* RunAIAttack as it reads the action (ldrb r1,[r5,#9]), r5 the actor: each virus's state each frame */
#define BN6_ACTION_RAN        0x0801BA10u /* ... its end (pop {r4,r6,r7,pc}) */
#define BN6_VIRUS_RUN         0x0810A27Au /* the first kind's type 0 (0x0810A278, every virus's frame) past its push: its state by +8, then BN6_VIRUS_PRESENT */
#define BN6_VIRUS_RAN         0x0810A288u /* ... its end (pop {pc}), r5 the virus */
#define BN6_ARRIVAL_PLATE     0x08016590u /* the arrival's end (0x0801657E): eors r0,r1, its side and BN6_BATTLE_SIDE: the same, and its HP gets no
                                             plate (BN6_HP_PLATES), as one of MegaMan's own has none */

/* Its deletion, from its HP at 0 or BN6_STRUCK_DELETED (0x0801B276) */
#define BN6_STRUCK_DELETED    0x01        /* BN6_COLL_STRUCK: the actor's next frame begins its dying (action 2) */
#define BN6_DYING_COUNTS      0x0801661Au /* the dying's first step as it counts the family among the deleted (ldrh r0,[r5,#0x28]: BN6_DELETE_COUNT
                                             or BN6_DELETE_RARE), its collision and what it held let go before */
#define BN6_DYING_COUNTED     0x0801663Au /* ... past the two */
#define BN6_DYING_TALLY       0x0801665Cu /* BN6_VIRUS_DIE's first frame: bl 0x0800AE44, one more for BattleState +0x1C, the deletions of one attack
                                             (Double Delete) */
#define BN6_DYING_SPARKS      0x08016660u /* ... past it: the sparks, then 0x20 into BN6_T1_TIMER and 4 into BN6_T1_PHASE_INIT */
#define BN6_DYING_FRAMES      0x08016672u /* ... each frame: the timer one less, below 0 the actor off its panel and let go */
#define BN6_DYING_BLINK       0x080166A4u /* ... until then its blink (lsrs r0,r0,#2; a flash of its palette 0x08002DB0) */
#define BN6_DYING_OUT         0x080166ACu /* ... the frame's end (pop {r4,r7,pc}) */
#define BN6_SOUND_ARRIVES     0x94        /* the sound of a virus arriving, as 0x080164DE plays it */

/* What a hit is made of (BN6_COLL_DAMAGE, BN6_COLL_SETUP_ARG) */
#define BN6_COLL_DAMAGE_READ  0x08019F48u /* 0x08019F44, the end of both ways a collision data is given its damage (the set-up 0x08019FB4 and
                                             BN6_COLL_REGION_SET): ldrh r4,[r7,#0x2e], r7 it, its hit bits already in */
#define BN6_DAMAGE_POINTS     0x07FF      /* ... the damage's own bits; above them what else the hit does (0x4000 paralysis), twice as hard among it */
#define BN6_DAMAGE_TWICE      0x8000      /* ... twice its points */
#define BN6_DARKMECH_MARK     10          /* a DarkMech's first touch's damage (the third kind's type 0xC0), its slash after it */
#define BN6_HIT_FLINCHES      0x01        /* BN6_COLL_SETUP_ARG: the struck flinches, */
#define BN6_HIT_FLASHES       0x02        /* ... and flashes after it, unharmed (BN6_COLL_FLASH) */

#define BN6_WINDBOX_BLOWS     0x0810E480u /* a WindBox's first step: its wind (BN6_WIND_SPAWN) of the kind its version's lowest bit gives, 0 away from
                                             it (V1, V3, Rare), 1 towards it (V2, SP, Rare2). It has no other */

/* What a family's decision reads, in its AI data */
#define BN6_AI_STEP           0x80        /* u8 the step it runs next, four apart (BN6_AI_NAVI_STATE, a Navi's) */
#define BN6_AI_STEP_AT        0x82        /* u16 where in it */
#define BN6_AI_STEP_TURN      0x84        /* u8 its turns: Swordy's and Puffy's moves before they attack, FgtrPlne's flights before its bombs,
                                             whether a BombCorn throws (0) or hops */
#define BN6_AI_STEP_FRAMES    0x88        /* u16 a HonyBmbr's frames to its next move, 0xFF none */
#define BN6_ATTACK_AIM        0x0C        /* in the attack's variables: u8 a BigHat's panel, its row << 4 | its column */
#define BN6_ATTACK_FRAMES     0x10        /* ... u16 the frames its wait has left */
#define BN6_ATTACK_TO_X       0x16        /* ... u8, u8 the panel a Cragger's fist falls on, marked by it until it is off (phase 8 of its attack), and
                                             the one a Gunner's shots land on (phase 8 too, one every ten frames) */
#define BN6_ATTACK_TO_Y       0x17        /* ... u8 its row */
#define BN6_ATTACK_MOVED      0x1A        /* ... u8 its last move done (a Shrubby attacks after one) */
#define BN6_ATTACK_FOE        0x2C        /* ... u32 the actor a PulsBulb slides to */
/* ... and in itself */
#define BN6_VIRUS_TURN        0x60        /* u32 whose turn it is: a Champy and a Catack wait next (1) or attack (0), a ScarCrow attacks at 1, as
                                             does a HonyBmbr, whose frame's hook (0x08113D1E) sets it once it is struck */
#define BN6_VIRUS_LOOK        0x62        /* u8 where a KillrEye looks: 1 straight ahead, 0 so in the top row */
#define BN6_VIRUS_FRAMES      0x6C        /* u16 a Puffy's frames to its next step; a PulsBulb's u32, 1 as it slides */
#define BN6_VIRUS_FOE_X       0x80        /* u8, u8 the panel of the foe a PulsBulb slides to */
#define BN6_VIRUS_FOE_Y       0x81        /* ... u8 its row */

#endif

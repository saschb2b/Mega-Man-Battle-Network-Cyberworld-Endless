/* The battle engine's Navis in BN6 Cybeast Gregar (USA), part of bn6.h's
 * addresses (it includes this): the tables a Navi is found through by its
 * AI index (AIData +1 of an enemy whose id's triple names actor type 1),
 * the engine's routines those tables name, and what a Navi draws by (its
 * arm points, its companion's overlay); what src/emu/xnavi_room.c grows
 * and points elsewhere and src/emu/xnavi_install.c fills, to move another
 * game's Navis into BN6's own battles (issue #82; docs/multirom/navis.md,
 * Transplanted Navis; docs/rom/navis.md, The Navis' tables). */
#ifndef CW_BN6_NAVIS_H
#define CW_BN6_NAVIS_H

/* GroundMan's matched body (list 0) and treads (list 4).
 * Both stand in animation 0 at the same origin (docs/rom/graphics.md). */
enum { BN6_GROUNDMAN_BODY = 0x37, BN6_GROUNDMAN_TREADS = 0x4E };

/* Gregar's five moving parts. Each takes the same pose number in its
 * own group of sixteen animations (docs/rom/graphics.md). */
enum { BN6_GREGAR_SPRITE = 0x42, BN6_GREGAR_PARTS = 5, BN6_GREGAR_STRIDE = 16 };
enum { BN6_GREGAR_LIFT = 14, BN6_GREGAR_HOWL = 11 };

/* A Navi runs as the first kind's type 0 (BN6_T1_TYPES) by its actor type
 * (the id's triple +1: 1 a Navi): BN6_NAVI_OBJECT's init, per frame and
 * end. Its per frame (BN6_NAVI_FRAME) calls, by its AI index, its pre-step
 * (the status step and the engine's chores), hook A, its state through
 * the shared status dispatcher (0x0801AF44), then its post hook */
#define BN6_NAVI_OBJECT       0x080F3658u /* the Navis' object routine (the type 0 triple's Navi word at 0x080B9A78): its init 0x08016F57, */
#define BN6_NAVI_FRAME        0x080F367Cu /* ... its per frame, which reads the tables below by AIData +1, */
#define BN6_NAVIS             25          /* ... AI indexes 0 (a MegaMan of the story's) to 24 (FBeast); 17 and 22 empty (AI 0's entries) */
#define BN6_NAVI_TABLES       0x080F36D4u /* the thirteen per-AI tables, BN6_NAVI_TABLE_STEP apart, BN6_NAVIS words each, in this order: */
#define BN6_NAVI_TABLE_STEP   0x64        /* ... from one to the next */
#define BN6_NAVI_TABLE_COUNT  13          /* ... 0 the state tables (a Thumb pointer per CurAction, generic 0-7, its own from 8), 1 the pre-step,
                                             2 hook A, 3 struct1, 4 struct2, 5 the post hook, 6 spawn start, 7 spawn end, 8 paralysed, 9 frozen,
                                             10 bubbled, 11 flinching, 12 dragged; each named by one word (a literal, or a triple's Navi word): */
#define BN6_NAVI_REF_STATES   0x080F36C8u /* ... table 0's (BN6_NAVI_FRAME's literals 0x080F36C4-0x080F36D0) */
#define BN6_NAVI_REF_PRESTEP  0x080F36C4u /* ... table 1's */
#define BN6_NAVI_REF_HOOK_A   0x080F36CCu /* ... table 2's (BN6's alone: BN5's per frame has no hook between its pre-step and its state) */
#define BN6_NAVI_REF_STRUCT1  0x0800F234u /* ... table 3's: the struct1 triple's Navi word (its virus word RomLayout.enemy_traits) */
#define BN6_NAVI_REF_STRUCT2  0x0800F264u /* ... table 4's: the struct2 triple's (RomLayout.enemy_stats) */
#define BN6_NAVI_REF_POST     0x080F36D0u /* ... table 5's */
#define BN6_NAVI_REF_SPAWN    0x0800F370u /* ... table 6's, the Navi word of BN6_FAMILY_REF_SPAWN's triple; and so 7-12: */
#define BN6_NAVI_REF_SPAWNED  0x0800F38Cu /* ... table 7's (spawn end) */
#define BN6_NAVI_REF_PARALYSIS 0x0800F3A8u /* ... table 8's (paralysed) */
#define BN6_NAVI_REF_FREEZE   0x0800F3C4u /* (BN6's alone) */
#define BN6_NAVI_REF_BUBBLE   0x0800F3E0u /* (BN6's alone) */
#define BN6_NAVI_REF_FLINCH   0x0800F3FCu /* ... table 11's (flinching) */
#define BN6_NAVI_REF_DRAG     0x0800F418u /* ... table 12's (dragged) */
#define BN6_NAVI_NULLSUB      0x080F3BE9u /* the Navis' empty hook: mov pc, lr (Thumb) */
/* The engine's generic states a Navi's state table names (0-7) */
#define BN6_NAVI_SPAWN_STATE  0x08016381u /* 0: spawned (the viruses' too) */
#define BN6_NAVI_DECIDE       0x08017889u /* 1: on to its first own state, CurAction 8 (an actor of type 2 first its link step) */
#define BN6_NAVI_DYING        0x080170C5u /* 2: deleted */
#define BN6_NAVI_FLINCH       0x080174FFu /* 3: flinching */
#define BN6_NAVI_PARALYSED    0x080175B9u /* 4: paralysed */
#define BN6_NAVI_DRAGGED      0x080178B7u /* 5: dragged */
#define BN6_NAVI_FROZEN       0x08017689u /* 6: frozen (BN6's alone) */
#define BN6_NAVI_BUBBLED      0x08017769u /* 7: bubbled (BN6's alone) */
/* Their pre-steps (table 1): the status step and the chores of a frame, four variants */
#define BN6_NAVI_PRESTEP_A    0x0801A9B9u /* the Navis' own (NameIDs 0x125-0x12A, TomahawkMan's, skip a step) */
#define BN6_NAVI_PRESTEP_B    0x0801AA49u /* no knockback (ChargeMan's) */
#define BN6_NAVI_PRESTEP_C    0x0801AAC1u /* AI 12-17's: a step skipped in battle mode 10 */
#define BN6_NAVI_PRESTEP_D    0x0801AB41u /* the bosses' (Gregar's, Falzar's) */
/* The triples by actor type (virus, Navi, player words: the player's names the Navis' table too, read by player AI to 0x30): their
 * Navi words, each moved alone to a grown copy */
#define BN6_NAVI_ICE_REF      0x080EAF68u /* the ice block's size (BN6_ICE_SIZES_REF's triple): the Navis' bytes at 0x080EAF8E, a byte an AI */
#define BN6_NAVI_HELD_REF     0x080B05E8u /* the held chips' (BN6_HELD_CHIPS_REF's triple): the Navis' lists' words at 0x080B067C */
#define BN6_NAVI_COMPANION_REF 0x08010E10u /* the routine a Navi's companion begins by (BN6_AI_HOOKS_REF's triple): words at 0x08010EA4 */
#define BN6_NAVI_COMPANION_END_REF 0x08011060u /* ... the one it ends by (BN6_AI_HOOKS2_REF's): words at 0x080110F4 */
#define BN6_NAVI_NO_COMPANION 0x080114D5u /* the empty companion's start and end (mov pc, lr; BN6_AI_HOOKS' words), a BN4 Navi's with none */
#define BN6_NAVI_HIDE_REF     0x0801146Cu /* the routine an attack of a Navi's hides its companion's overlay by, a word an AI (BN6_NAVIS):
                                             words at 0x08011470, read by AIData +1 for an actor type not 0 (0x08011450, from attack
                                             families' first steps; BN5's 0x0800F114, its words BN5_NAVI_HIDE) */
#define BN6_OVERLAY_HIDE      0x080C5D42u /* ... the overlay's hide (BN5's BN5_OVERLAY_HIDE), the other entries the empty companion's */
/* What a Navi draws by */
#define BN6_ARM_POINTS        0x08018810u /* an object's arm point: r0 its NameID (0xCD-0xFF none), r1 the point, r2 its alliance, r3 its flip; the
                                             record by its struct1's list and number (0x08018886): list 0 through the bytes at 0x080188B0 */
#define BN6_ARM_LISTS         0x080188A0u /* ... the records' tables by struct1's list offset (0, 4, 8): MegaMan's, the viruses', the Navis' */
#define BN6_ARM_NAVIS_REF     0x080188A8u /* ... the Navis' table's word (list 2's numbers): 0x080191C8, */
#define BN6_ARM_NAVIS_COUNT   36          /* ... its records, BN6_ARM_RECORD bytes each: */
#define BN6_ARM_RECORD        0x44        /* ... 34 points (x, y signed bytes); BN5's records 30 (0x3C): BN6's own 30-33 read by the fourth kind's
                                             0x3C (30), the third's 0x95 (31), the engine's 0x08010820 (32) and a freeze's ice block, the fourth
                                             kind's 0x89 (33) */
#define BN6_ARM_POINTS_BN5    30          /* ... the points BN5's records hold, the first BN6's too */
#define BN6_MEGAMAN_ARMS      0x080188C0u /* the records of list 0 (MegaMan's forms): record 0, MegaMan's own */
#define BN6_OVERLAY_MASKS_REF 0x080C5C30u /* the companion overlay (the first kind's type 0x56, its init 0x080C5BD8) by its kind (+4): the word naming
                                             its animations' masks (a word a kind, at 0x080C5B44), */
#define BN6_OVERLAY_SPRITES_REF 0x080C5C2Cu /* ... and its sprites' (two bytes a kind, list offset and number, at 0x080C5B90): */
#define BN6_OVERLAY_KINDS     19          /* ... its kinds */
#define BN6_OVERLAY_TYPE      0x56        /* the companion overlay's first-kind type (its spawn 0x080C5D18, its routine 0x080C5BB8) */
#define BN6_T1_OVERLAY        0x50        /* an object's companion overlay, 0 none (BN5's GyroSoul's enter keeps his propeller there, 0x0800F070) */
#define BN6_OVERLAY_OFFSET    0x07        /* u8 the overlay's animation's offset past its owner's (0x080C5C3A; BN5's at its +0x60, 0x080C374A) */
#define BN6_OVERLAY_SPUN      0x11        /* ... BN5's GyroSoul's propeller set (0x080C3876) */
#define BN6_NAVI_NAMES_REF    0x0800ECF0u /* BN6_NAME_OF's word naming the Navis' names (RomLayout.enemy_names[1]): an id past 0xFF its entry id & 0xFF, */
#define BN6_NAVI_NAMES_COUNT  184         /* ... its entries (to 0x1B7); its other reader 0x08139B70 (a list of the story's) */
#define BN6_NAME_OF_NAVIS     0x0800EC5Eu /* BN6_NAME_OF once its archive is chosen (movs r1,#0xFF): r0 the id, r2 the archive (the Navis' past 0xFF) */
/* An enemy spawned mid-battle (r0 its id, r1 and r2 its panel, r3 its side): BN5_CHAOS_FAIL_SPAWN's twin, the Souls
 * track's, the same body with its two entries in the other order */
/* A sprite into the battle's cache of 12 (bn6f sprite_decompress, located by its 122 bytes; docs/rom/navis.md, A Navi swapped
 * mid-battle): r0 its list (a byte offset into RomLayout.sprite_lists, struct1's BN6_TRAITS_LIST), r1 its number; where its pointer
 * is marked compressed (bit 31), decompressed below 0x02033000 as the battle's preload does its starting enemies' (0x080029A8), r0 1;
 * a sprite neither there nor plain draws as BN6's white dot (sprite_load, 0x080026F0) */
#define BN6_SPRITE_DECOMPRESS 0x08002A64u
#define BN6_SPAWN_ENEMY_1     0x08007696u /* ... its +5 and AIData +2 1 (BN5's 0x08006AAE), */
#define BN6_SPAWN_ENEMY_0     0x080076A0u /* ... 0 (BN5's 0x08006AA4) */
/* BN5's Colonel's table moved (issue #82's RAM plan, RAM_COLONEL): BN5 keeps two 8-byte entries by alliance at 0x02034000 */
#define BN6_BATTLE_BITS       0x5C        /* BattleState +0x5C (bits as BN5's but none a Colonel's: 1, 2, 4 and 8 the sides', 0x10 the field's
                                             slide as a battle ends, BN5's 0x40: set at 0x080E19CA, read at 0x08001A7E) */
#define BN6_COLONEL_SIDES     0x0203FDA0u /* a Colonel's sides' bits, as BN5 keeps them in BN5_BATTLE_BITS (0x10 side 0, 0x20 side 1): the moved
                                             Navi's write aimed here (XN_STUB_SIDES), ColonelSoul's ready's too (xstrike.c), the obstacle strike
                                             reading them; BN6's own bits left alone; zeroed with the battle's RAM */
#define BN6_COLONEL_SIDE0     0x10u       /* ... side 0's bit, side 1's the next */
#define BN6_COLONEL_TABLE     0x0203FF60u /* the moved Colonel's two entries, zeroed with the battle's RAM as each battle is set up (0x080071F2) */
/* What BN5's engine does for the Dark Soul by its id (BN5_DARK_SOUL_ID) that BN6's twins do for no id: xnavi_dark.c makes it
 * for the moved one's */
#define BN6_NAVI_REGION       0x08016FE6u /* the actor's init (0x08016F57): movs r3,#3, before its collision set up (0x08019FB4) with r1
                                             its region (1, or 0x10 where its id's record's +3 has 4) and r2 2 (BN5's twin 0x08013C70,
                                             after BN5_DARK_REGION) */
#define BN6_NAVI_PLATE        0x08016594u /* its arrival into a fight under way (AIData +2 not 0, 0x08016380: the generic substate 0x0801657F):
                                             movs r0,#0, the call 0x0801DC7C(0, 0) that lists a foe and its HP, to BN6_NAVI_PLATE_END (BN5
                                             skips it for the Dark Soul: BN5_DARK_PLATE; the opening's arrival, 0x08016461, lists it in both) */
#define BN6_NAVI_PLATE_END    0x0801659Cu
#define BN6_DARK_REGION       0x13        /* the region BN5 gives the Dark Soul's collision (its +0x30 0x01010000, BN6's 0x01010080) */
#define BN6_DARK_LISTS        0x0203FBE0u /* the moved chip AI's lists (BN5_DARK_LISTS, laid out as BN5's, BN6's chip ids), two sides,
                                             zeroed with the battle's RAM (0 entries: none) */
#define BN6_DARK_AI           0x0203FDB0u /* the moved Dark Soul's AI data, BN5_AI_DATA_SIZE bytes (its chip AI's state from +0xF0 to +0x13F,
                                             past BN6's 0x100): its +0x58 pointed here as it is set up (xnavi_dark.c), its pool's 0x100
                                             bytes copied first; */
#define BN6_DARK_AI_OWNER     0x0203FDA4u /* ... the object it is now, 0 none; */
#define BN6_DARK_AI_POOL      0x0203FDA8u /* ... that object's own AI data in the pool, which a Dark Soul still out takes back as another
                                             is set up (BN5's failed Chaos Unison ends the one out first, 0x0810436C) */

/* What counts an enemy, and how a Navi is deleted: what a Navi swapped for
 * another mid-battle stands on (src/emu/battle_swap.c; docs/rom/navis.md, A
 * Navi swapped mid-battle). BattleState (BN6_BATTLE_STATE) +4 and +5 count
 * each side's enemies of the battle's start (the spawn's 0 entry raises
 * them, 0x080077A0); an enemy's destroy lowers its side's (0x0800A104),
 * and the fight's frame calls the battle won at side 1's 0 (0x0800A152).
 * BN6_STATE_SIDE1_LEFT is lowered as its dying starts, where its Param2
 * is 0 (0x0800A11C) */
#define BN6_STATE_COUNT       0x04        /* BattleState +4 + alliance, u8: the side's enemies counted, the win at side 1's 0 */
#define BN6_STATE_ALIVE       0x80        /* BattleState +0x80: the objects alive, 4 words a side (side 1's from +0x90), the spawn's first free;
                                             the targeting's and the Custom screen's names' list (0x0800A998) */
#define BN6_STATE_SIDE_STEP   0x10        /* ... a side's words in BN6_STATE_ALIVE and BN6_STATE_ROSTER: side 1's this far on */
#define BN6_STATE_ROSTER      0xD0        /* BattleState +0xD0: the alive list as the battle began (0x08007396), 4 words a side, read by the
                                             foe finders (0x080103BC, 0x080103F8) that pass a destroyed one (CurState 8) by */
#define BN6_T1_PARAM2         0x05        /* Param2: 0 where its dying lowers BN6_STATE_SIDE1_LEFT (0x0801710E), 1 from the spawn's 1 entry */
#define BN6_T1_STATE          0x08        /* CurState, u8: 0 its init, 4 updated, BN6_STATE_DESTROYED its destroy */
#define BN6_STATE_DESTROYED   0x08        /* ... its destroy (BN6_NAVI_DESTROY) */
#define BN6_T3_TORPEDO_LAUNCHER 0x36      /* the third kind's type of DiveMan's torpedo launcher: bound to him (BN6_T1_PARENT) from the
                                             battle's first frame, it spawns his torpedoes (0x37) until the battle's end, where its update
                                             sets its own CurState to BN6_STATE_DESTROYED (Falzar's t3_0x36_80CAB68); the swap ends it with
                                             him (battle_swap.c, issue #733; docs/rom/navis.md, A form's own objects) */
#define BN6_T4_GHOST_CALLER   0x88        /* the fourth kind's type of EraseMan's ghosts' caller (0x080EACD4): bound to him the same way from the
                                             battle's first frame, it sends three ghosts (the third kind's 0x65, bound to it) every 120 to 180
                                             frames until the battle's end */
#define BN6_T1_PHASE          0x0A        /* CurPhase, u8: a state's phase (the dying's 0, then 4) */
#define BN6_T1_PHASE_INIT     0x0B        /* PhaseInitialized, u8: not 0 once its phase began */
#define BN6_T1_TIMER          0x20        /* Timer, u16 */
#define BN6_AI_ARRIVAL        0x02        /* AIData +2, u8, the spawn's entry: 0 an enemy of the battle's start (counted, its object kept at its
                                             destroy), 1 one arriving mid-fight (its arrival BN6_NAVI_PLATE's, uncounted, freed at its destroy) */
#define BN6_AI_DIE_SPARKS     0x74        /* AIData +0x74: the dying's sparks object (the fourth kind's 0x11, 0x080E2DAA), ended at the removal */
#define BN6_OBJ_DEAD          0x100u      /* BN6_COLL_FLAGS: deleted (set as the dying begins, 0x0801AF98) */
#define BN6_NAVI_DIE          0x080170E4u /* the Navi dying's phase 0 (BN6_NAVI_DYING's first, bn6f sub_80170E4; ProtoMan's 0x080FCFB3 calls
                                             it too): its collision, companion and HP's list cleared, BN6_STATE_SIDE1_LEFT lowered where
                                             BN6_T1_PARAM2 is 0, then phase 4 */
#define BN6_NAVI_DIE_FLASH    0x08017122u /* ... its phase 4 (bn6f sub_8017122): on its first frame the sparks and an explosion, then 0x5A frames
                                             flashing white, then off its panel and the alive list, and CurState BN6_STATE_DESTROYED */
#define BN6_NAVI_DESTROY      0x08016C4Fu /* the Navi object's destroy (BN6_NAVI_OBJECT's third): BN6_STATE_COUNT lowered where BN6_AI_ARRIVAL
                                             is 0 (0x0800A104), the object freed where it is not */
#define BN6_NAVI_DYING_PROTO  0x080FCFB3u /* ProtoMan's state 2 (his state table's), BN6_NAVI_DYING's caller */
#define BN6_SPRITE_MOSAIC_AT  0x11        /* an object's sprite (BN6_OBJ_SPRITE_AT) +0x11: its OAM attribute 0's high byte, */
#define BN6_SPRITE_MOSAIC     0x10        /* ... its mosaic bit (bn6f sprite_setMosaicSize 0x08002EF6), its size the render info's: */
#define BN6_TOOLKIT_RENDER    0x08        /* eToolkit RenderInfoPtr: the frame's display registers, +2 REG_MOSAIC (its high byte the sprites') */
#define BN6_RENDER_MOSAIC     0x02        /* ... that +2: REG_MOSAIC's value, written to it each frame by render_800172C (0x08001736), its high byte the sprites' size */
#define BN6_PANEL_RESERVER    0x1C        /* a panel's (BN6_FIELD_PANELS) ReserverObjectPtr: the object standing on it, 0 none (object_reservePanel 0x0801BB1C) */
#define BN6_HP_PLATES         0x0203EB50u /* the HP under each enemy: entries listed by 0x0801DC7C (BN6_NAVI_PLATE's call), dropped as its
                                             object's HP reads 0 (0x0801C168), */
#define BN6_HP_PLATE_COUNT    4           /* ... this many, */
#define BN6_HP_PLATE_SIZE     0x14        /* ... each this long: +0 its flags (bit 0 listed), */
#define BN6_HP_PLATE_SHOWN    0x02        /* ... u16 the HP it shows, counted toward the object's a frame at a time, */
#define BN6_HP_PLATE_OBJECT   0x0C        /* ... its object */
/* How BN6 writes that HP (docs/rom/graphics.md, The HP under an enemy; online play draws a partner's so, src/online/hp_plate.c) */
#define BN6_HP_PLATE_STEP     0x0801C168u /* each frame, each plate listed: its HP shown (+2) stepped toward its object's HP (its +0x24) by */
#define BN6_HP_PLATE_ROLL     3           /* ... the gap's eighth (>> this) */
#define BN6_HP_PLATE_ROLL_ADD 2           /* ... and 2, at most to it; */
#define BN6_HP_PLATE_FONT     0x08        /* ... its +8 the digits' colour, an index of BN6_HP_FONTS: */
#define BN6_HP_FONT_WHITE     0           /* ... white, the HP shown its object's; */
#define BN6_HP_FONT_ORANGE    1           /* ... orange, counting down and the frame after, or while its BN6_T1_COLLISION's */
                                          /* ... BN6_COLL_POISON_TIMER runs; */
#define BN6_HP_FONT_GREEN     2           /* ... green, counting up and BN6_HP_PLATE_GREEN frames after; */
#define BN6_HP_PLATE_TIMER    0x09        /* ... its +9 the frames left before white again: */
#define BN6_HP_PLATE_GREEN    10          /* ... green's, */
#define BN6_HP_PLATE_POISON   2           /* ... a poison timer's orange's (set again each frame it runs) */
#define BN6_HP_PLATE_DRAW     0x0801C202u /* each frame, each plate listed: its number (four places at most, 0 one) written into a 32x16 OBJ's */
#define BN6_HP_PLATE_VRAM     0x06016600u /* ... tiles here, 0x100 a plate (OBJ tile 816 + 8 x the plate), the digits right-aligned in it */
#define BN6_HP_DIGIT_STEP     8           /* ... this far apart, the OBJ 32 less 4 x its digits left of its object's place on the screen */
                                          /* ... (0x0800362C: the number centred on it), its top there, priority 2, OBJ palette 14 */
#define BN6_HP_FONTS          0x0801C34Cu /* three pointers, a BN6_HP_PLATE_FONT each (0x0801D854, 0x0801D880, 0x0801D8AC), to eleven: */
#define BN6_HP_FONT_GLYPHS    11          /* ... the digits 0-9 and a blank, 8x16 (an OBJ's two tiles, the top first), 0x40 bytes each: */
#define BN6_HP_DIGITS         0x086DEA3Cu /* ... white's 0 here (orange's 0x086DECBC, green's 0x086DEF3C), their lit rows */
#define BN6_HP_DIGIT_TOP      3           /* ... from the cell's third, */
#define BN6_HP_DIGIT_H        10          /* ... this many */
#define BN6_HP_DIGITS_PAL     0x086B5A0Cu /* their colours: the battle's copy list (its entry at 0x0801ECB4) puts them in OBJ palette 14 */
/* What a BN4 Navi's companion and objects ask of BN6 (docs/multirom/bn4-navis.md, ThunderMan built) */
#define BN6_COMPANION_BEGIN   0x08010DD0u /* r5 an actor: its companion begun by its id's triple (0x08010DDA: the table at
                                             BN6_NAVI_COMPANION_REF's by actor type and AI index, r2 0, called by mov lr,pc and bx r0) */
#define BN6_ACTOR_COMPANION_CALL 0x08017064u /* ... BN6's actor init's call of it, after its collision set up */
#define BN6_NAVI_PALETTE_VERSIONS 0x0800F354u /* the actor init's palette (0x0800F334) for a Navi: this table's byte by its version (AI data
                                             +0x16) times its step, 0 for versions 0-3 */
#define BN6_PANEL_BREAK       0x0800CA8Cu /* r0, r1 a panel: broken (type 1) where no occupant's flag (0x0F880080) is set, else cracked
                                             (type 3), sound 0x97, 1 back (BN4_PANEL_BREAK's twin) */
#define BN6_SIDE_COUNT_DOWN   0x0800A10Cu /* BattleState +4 + its side less one (BN4_SIDE_COUNT_DOWN's twin, the same body) */

/* A side's wind (the fourth kind's 0x41; BN4's WindMan's, docs/multirom/bn4-navis.md, WindMan under way) */
#define BN6_WIND_SPAWN        0x080E666Cu /* spawned where the side's slot holds none of level 1 on: BN4_WIND_SPAWN's steps, its +0x4C its spawner */
#define BN6_WIND_END          0x080E6750u /* r0 a wind: told to end, +8 8 and +0x60 0 (BN4_WIND_END's same two stores) */
#define BN6_WIND_SLOTS        0xC0        /* BattleState +0xC0 + 4 x side: a side's wind, its level 8 past it (0x080E675A, 0x080E677C) */
#define BN6_WIND_TYPE         0x080E6584u /* the wind's routine (BN6_T4_TYPES[0x41]): init 0x080E65A4 (sound 0xAD), state 4 BN6_WIND_HOLD */
#define BN6_WIND_HOLD         0x080E65BAu /* its state 4: its step (0x080E65D6, which spawns its gust) skipped while its spawner (+0x4C) has
                                             CurAction 4 or its collision data's +0x3C holds 0x80010000 (0x080E65BC-0x080E65CE) */
#define BN6_WIND_HOLD_SPAWNER 0x080E65BCu /* ... its ldr r0,[r5,#0x4c] after the push: the spawner it reads */
#define BN6_WIND_STEP         0x080E65D6u /* ... its step, by its +0xA, which BN4's state 4 runs with no hold (0x080E6858) */
#define BN6_GUST_SPAWN        0x080CECF8u /* a wind's gust spawned (the third kind's 0x49, its routine 0x080CEB5C) */
#define BN6_GUST_INIT         0x080CEB80u /* the gust's init: sprite_load of list 0xC's 0x2E with r0 0x80 (0x080CEB90), the sprite state's +3 */
#define BN6_STEP_BEGIN        0x0801AD12u /* an object's step onto a panel begun: collision flags 0x100 and 4 and its +0x0F 1 (0x0801AD4E-0x0801AD5E;
                                             BN4_STEP_BEGIN sets no byte); five such steps write +0x0F 1 (0x0801AC2E, 0x0801ADEE, 0x0801AE4A,
                                             0x0801AEF2 too) */

/* What FireMan's port asks of BN6 (docs/multirom/bn4-navis.md, FireMan built) */
#define BN6_AFTER_STEP        0x0801BBACu /* an object's sprite each fight frame: unless paused (BN6_PAUSE_TEST) or time stopped, a new
                                             animation set up, then the sprite updated (0x080026C4); BN4's twin 0x080143FC */
#define BN6_SPRITE_PALETTE_SET 0x08002D80u /* r0 into the sprite's +4 (BN4_SPRITE_PALETTE_SET's twin) */
#define BN6_T3_PALETTE        0x0F        /* a moved BN4 third-kind object's palette (BN4_T3_PALETTE): BN6's +0xF, which BN6's engine reads
                                             only on its actors (0x0800E468, 0x08016716-0x080167E6, 0x0801A3DA-0x0801AEF8) */
#define BN6_EFFECT_PATTERN    0x0801BD3Cu /* effects spawned on the panels around (r0, r1) by a pattern (r3), r2 the effect, r4 the side
                                             (BN4_EFFECT_PATTERN's twin by body; its patterns' pointers at 0x08019B78) */
#define BN6_SPOUTMAN_BACK     0x080F8B50u /* SpoutMan's (AI 6) panels in his foe's area, x then y, two by his side (bn6f byte_80F7828,
                                             read by sub_80F77E8): an enemy's (2,2) then (1,2), MegaMan's back middle row, which
                                             his attack 0xC (sub_80F7EA6) lights 35 frames and lands on (BN6's own, docs/rom/battle.md) */
#define BN6_BLASTMAN_WIND_SIDE   0x080FE69Fu /* the side BlastMan's (AI 12) hot wind comes from, in r0 (bn6f sub_80FD376): 0 his own, always so at
                                             V1; his later versions by RNG & 15 in the 16 of his side at 0x080FE6CC (BN6's own, docs/rom/battle.md) */
#define BN6_BLASTMAN_WIND_FLAMES 0x080FEF53u /* its flames (bn6f sub_80FDC2A), one a row from the right (0) or the left (1), one a column from below
                                             (2) or above (3): they cross every panel, and a metal cube (BN6_T3_METAL_CUBE) alone stops one */

#endif

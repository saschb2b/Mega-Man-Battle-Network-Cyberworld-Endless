/* BN6's chip tables as the engine grows and moves them, in BN6 Cybeast
 * Gregar (USA), part of bn6.h's addresses (it includes this): the words
 * and code that name the chip records, their names and descriptions, the
 * pack's routines and its extension in RAM, the pseudo-chips' test and the
 * battle deck's deal (issue #82; docs/multirom/chip-registry.md;
 * docs/rom/chips-code.md, The chip registry; src/emu/xchips_install.c); a chip
 * record's fields; and BN6's sorts of the chips, the folder editor's and the
 * Chip Trader's (issue #124: the Order Service's, src/world/order_sort.c). */
#ifndef CW_BN6_CHIPS_H
#define CW_BN6_CHIPS_H

#include <stdbool.h>

#include "chip_entry.h"   /* a folder entry's form: its id's bits */

#define BN6_CHIP_TABLE_REF    0x08021AB0u /* getChip8021DA8's literal: the chip records (0x08021DA8, 411 of them), the one word that names them */
#define BN6_PACK_OFFSET_TAIL  0x08021C9Au /* getOffsetToQuantityOfChipCode's tail: mov r7,sl; ldr r7,[r7,#0x4c] (the pack) ... pop {r4,r7,pc} */
#define BN6_PACK_TOTAL_TAIL   0x08021BE4u /* GetTotalChipCount's: the same, then the chip's four counts summed, pop {r7,pc} */
#define BN6_PACK_SUM_COUNT    0x08021CD6u /* bn6f sub_8021CA8, the pack's totals (the save menu's count): a count read so, 7 instructions */
#define BN6_PACK_SUM_END      0x08021D04u /* ... the literal its loop over the ids ends at, 0x140 */
#define BN6_PACK_CLEAR_CALL   0x08021C70u /* zeroFill_e2002230 (a NEW GAME, the folder editor's exit before it writes the pack again): bl ZeroFillByWord, 0xF00 bytes */
#define BN6_PACK_LIST_END     0x08121D2Cu /* bn6f sub_811FE7C, the pack's list (the folder editor's): the literal its ids end at, 0x13A (to 314 inclusive) */
#define BN6_PSEUDO_TEST       0x080ED11Cu /* the support family's chip routine (bn6f sub_80EBD9C): cmp r2,r3 (its id, 0x170); blt; movs r1,#1: a pseudo-chip's freeze */
#define BN6_PSEUDO_POOL       0x080ED13Cu /* ... its literal 0x170 */
#define BN6_PSEUDO_TEST_NAVI  0x080ED6C4u /* the Navi chips' (bn6f sub_80EC350): the same */
#define BN6_PSEUDO_POOL_NAVI  0x080ED6D8u /* ... its literal 0x170 */
#define BN6_DECK_DEALT        0x0800A4D2u /* bn6f sub_800A3E4 (the battle's deck from the folder, the Regular chip first, the TagChips, shuffled) at its end: add sp,#0xc */
#define BN6_DECK_SIZE         30          /* BN6_BATTLE_DECK's entries */
#define BN6_BATTLE_REGULAR_FIRST (BN6_BATTLE_STATE + 0x17) /* 1 where the deck's first chip is the folder's Regular chip (bn6f BattleState Unk_17) */
#define BN6_BATTLE_TAGS_FIRST (BN6_BATTLE_STATE + 0x44) /* 1 where the folder's TagChips follow it (Unk_44) */

/* A chip record's fields (RomLayout.chip_data, 0x2C bytes an id, the
 * registry's grown copy past EMU_FREE as the core reads them; bn6f
 * ChipData; docs/rom/chips-code.md, BN6's own DarkChips and The chip registry),
 * as BN6's code reads them and the registry lays out BN5's */
#define BN6_CHIP_RECORD_SIZE  0x2C
#define BN6_CHIP_CODES        0x00        /* Codes: four, 0-25 A-Z, 26 *, 0xFF none (the pack counts a chip per code of these) */
#define BN6_CHIP_ATTACK_ELEMENT 0x04      /* AttackElement: 0 Null, 1 Fire, 2 Aqua, 3 Elec, 4 Wood */
#define BN6_CHIP_RARITY       0x05        /* Rarity: 0-4 */
#define BN6_CHIP_ELEMENT      0x06        /* ChipElement: its icon's element (0 Fire, 1 Aqua, 2 Elec, 3 Wood, 4 Plus, 5 Sword, 6 Cursor, 7 Obstacle, 8 Wind, 9 Break, 10 Null,
                                             11 a Program Advance; Gregar's records give DrilArm and AirHocky 9), which a hit ORs a second-wheel element by (0x080129E4) */
#define BN6_CHIP_LIBRARY_TYPE 0x07        /* LibraryType: 0 standard, 1 Mega, 2 Giga, 3 secret, 4 a Program Advance */
#define BN6_CHIP_MB           0x08        /* MB: its memory (a Regular chip's at most the Reg memory) */
#define BN6_CHIP_EFFECT_FLAGS 0x09        /* EffectFlags: BN6_CHIP_DARK_CLASS makes a DarkChip (the folder's three, MegaMan's NAVIGATOR line, the purple card) */
#define BN6_CHIP_FAMILY       0x0B        /* AttackFamily: its routine (0x080EBFA0, by family - 0x10), CurAction through object_setAttack2 */
#define BN6_CHIP_SUBFAMILY    0x0C        /* AttackSubFamily: a recovery chip's amount (BN6_RECOVERY_AMOUNTS), a sword's area */
#define BN6_CHIP_LOCK_ON      0x0F        /* LockOnEnable: 1 a chip that strikes an enemy outright */
#define BN6_CHIP_PARAMS       0x10        /* AttackParam1-4, a byte each, then LockoutFrames at +0x14 */
#define BN6_CHIP_LIBRARY_NUMBER 0x15      /* LibraryNum: its number in the PET's Library tab (a byte; 0 none) */
#define BN6_CHIP_LIBRARY_FLAGS 0x16       /* LibraryFlags: BN6_CHIP_UNLISTED keeps a chip out of the pack's list (bn6f sub_811FE7C) */
#define BN6_CHIP_LOCK_ON_TYPE 0x17        /* LockOnType: how it locks on (BN6's alone: BN5's byte here means otherwise) */
#define BN6_CHIP_GATE         0x1E        /* ChipGateUsageLimit: the BattleChip Gate's (Japan's physical reader) */
#define BN6_CHIP_IN_LIBRARY   0x40        /* BN6_CHIP_EFFECT_FLAGS: listed on the PET's Library screen, by its library number */
#define BN6_CHIP_SHOWS_POWER  0x02        /* BN6_CHIP_EFFECT_FLAGS: its power shown (the pack's sort by power, the Custom screen) */
#define BN6_CHIP_LEFT_ALONE   0x01        /* BN6_CHIP_EFFECT_FLAGS: a chip no charge and no field's double takes (BN6's tests 0x08013236, 0x08012B2A,
                                             BN5's 0x08010916, 0x0801034E: the same bit in both) */
#define BN6_CHIP_COMPUTED_POWER 0x80      /* BN6_CHIP_EFFECT_FLAGS: its power one BN6 computes (BN6_CHIP_ATTACK_POWER 1000 and up: BN6_CHIP_POWERS) */
#define BN6_CHIP_NAVI_FLAG    0x04        /* BN6_CHIP_EFFECT_FLAGS: a Navi chip, which Navi+20 joins in the hand (bn6f sub_8029224) */
#define BN6_CHIP_ATK10        0xC0        /* the plus chips the hand's merge (bn6f sub_8029224, 0x08029224) adds to the chip before: Atk+10 and */
#define BN6_CHIP_ROCKCUBE     0x8F        /* RockCube: an Obstacle, the kind ColonelSoul unites with (tests/xdiff/soul_colonel_chip.json's 0x348F) */
#define BN6_CHIP_ATK30        0xC3        /* ... Atk+30 to one with BN6_CHIP_SHOWS_POWER, */
#define BN6_CHIP_NAVI20       0xC1        /* ... Navi+20 to one with BN6_CHIP_NAVI_FLAG */
#define BN6_CHIP_CANNON       0x01        /* Cannon: three in a row of codes (A, B, C) picked in order are a Program Advance, */
#define BN6_PA_ZCANNON1       0x140       /* ... this one (a record of OK's check 0x08029520: count 3, kind 0, this id, chip 1) */
#define BN6_PA_FIRST          0x140       /* the Program Advances' chip ids, the first and the last of the records OK's check walks (its tables'
                                             words at 0x080295B4 and 0x080295B8: 30 records, 3 or 4 chips each) */
#define BN6_PA_LAST           0x15D       /* ... the last (Gregar's records' ids, read from both tables) */
#define BN6_CHIP_ALPHA_SORT   0x18        /* AlphabetSortPos, u16: the folder editor's ABC order */
#define BN6_CHIP_ATTACK_POWER 0x1A        /* AttackPower, u16: what the Custom screen and the hand show, and a chip deals */
#define BN6_CHIP_ID_SORT      0x1C        /* IDSortPos, u16: the editor's ID order, and with the code the key its swap tells two chips apart by (bn6f
                                             sub_811FCB8, sub_811FE7C); 0 on the five DarkChips, so it took any two for one chip and skipped its limits */
#define BN6_CHIP_DARK_ID      0x1F        /* DarkChipID: 0-4 BN6's five DarkChips, 0xFF any other chip */
#define BN6_CHIP_ICON_PTR     0x20        /* ChipIconPtr, then ChipImagePtr and ChipPalettePtr: the hand's icon, the card's picture */
#define BN6_CHIP_IMAGE_PTR    0x24
#define BN6_CHIP_PALETTE_PTR  0x28
#define BN6_CHIP_DARK_CLASS   0x20
#define BN6_CHIP_UNLISTED     0x20
#define BN6_CHIP_VERSION_ONE  0x04        /* LibraryFlags: a chip of the pair's first version alone (Gregar's Gigas; in BN5's records Team ProtoMan's) */
#define BN6_CHIP_VERSION_TWO  0x08        /* ... of its second (Falzar's; BN5's Team Colonel's: its reward rows give two of them, BN5_REWARD_ROW_COUNT) */
#define BN6_CHIP_NOTHING      0x185       /* the chip of nothing: OK's in a hand for a chip not owned (0x0800B090), its family 0x1C's spawner
                                             BN6_SPAWNER_NOTHING (0x08010488); BN5's 0x185 the same (family 0x1A, spawner 3 0x0800E190), its dud */
#define BN6_SPAWNER_NOTHING   3

/* How a chip runs (docs/rom/chips-code.md, The attack families and chip
 * routines grown): its record's family (BN6_CHIP_FAMILY) is the CurAction
 * its user takes (object_setAttack2), which RunAIAttack (0x0801B9E6) runs
 * from the attack families' table by CurAction - 0x10, unbounded (a byte:
 * up to 0xFF), as the lock-on path does (0x080EC276); family 0x15 (support)
 * runs a routine of the chip routines' table by its subfamily, and family
 * 0x1B (the Navi chips) one of its Navi part's from the Navi object it
 * spawns (0x080E2C6C, the fourth kind's type 0x10) */
#define BN6_ATTACK_FAMILIES   0x080EBFA0u /* a Thumb routine per family 0x10-0x5E (BN6_ATTACK_FAMILY_COUNT), code from 0x080EC0DC */
#define BN6_ATTACK_FAMILIES_REF 0x0801BB10u /* ... RunAIAttack's literal naming it, */
#define BN6_ATTACK_FAMILIES_REF2 0x080EC384u /* ... and the lock-on path's (0x080EC280): the only two words of the ROM that do */
#define BN6_ATTACK_FAMILY_FIRST 0x10      /* CurAction from here is a family's (below it a generic state of the object's) */
#define BN6_ATTACK_FAMILY_COUNT 79        /* ... BN6's: 0x10-0x5E */
#define BN6_EXIT_ATTACK       0x08011714u /* object_exitAttackState: the attack ended (AttackVars +0x1B, AIData +0x44's bits, CurAction 8) */
#define BN6_CHIP_ROUTINES     0x0802CCB4u /* the support family's routines by subfamily (0x00-0x29, BN6_CHIP_ROUTINE_COUNT), the Navi chips' after them: */
#define BN6_CHIP_ROUTINE_COUNT 0x2A
#define BN6_CHIP_POWERS       0x080109DCu /* the computed powers' routines (a chip's power of 1000 and up: the routine by power - 1000, r0 the */
#define BN6_CHIP_POWERS_COUNT 45          /* ... chip, r1 its side; bn6f 0x080109A4's table), 45 of them, code after */
#define BN6_CHIP_POWERS_REF   0x080109D4u /* ... the one word naming the table (0x080109C2: ldr r2, then by the power's index) */
#define BN6_CHIP_POWER_OF     0x080109A4u /* a chip's power computed (bn6f sub_80109A4, Gregar's as Falzar's: r0 the chip, r1 its
                                           * side; its record's power where under 1000, else the routine BN6_CHIP_POWERS names by
                                           * the power less 1000, through mov lr, pc): what the battle deals, the hand's +0xC */
#define BN6_NAVI_ROUTINES     0x0802CD5Cu /* ... from entry 0x2A, by the Navi chip's subfamily (BN6_NAVI_ROUTINE_COUNT) */
#define BN6_NAVI_ROUTINE_COUNT 29
#define BN6_CHIP_ROUTINES_REF 0x080ED138u /* the support family's literal naming BN6_CHIP_ROUTINES (0x080ED0EE: ldr r3, then by AttackVars +3) */
#define BN6_CHIP_ROUTINES_REF2 0x08017BB8u /* ... a second (0x08017B0C: a chip a Navi or virus uses, its family 0x15 run so) */
#define BN6_NAVI_ROUTINES_REF 0x080E2CF0u /* the Navi object's literal naming BN6_NAVI_ROUTINES (the fourth kind's type 0x10) */
#define BN6_NAVI_ROUTINES_REF2 0x08017BBCu /* ... a second, beside BN6_CHIP_ROUTINES_REF2, which no instruction loads (pointed at the copy all the same) */
#define BN6_CHIP_NAVI_OBJECT  0x080E2B28u /* the Navi chips' object (the fourth kind's BN6_T4_CHIP_NAVI), one for every Navi chip: its own states
                                             (its +0xA: 0 MegaMan stepped out by BN6_CHIP_NAVI_STEP and 0x1E frames, 4 the chip's routine of
                                             BN6_NAVI_ROUTINES called and its +0x18 waited for, 8 0x1E frames, 0xC MegaMan stepped in and
                                             0x1E frames), to: */
#define BN6_CHIP_NAVI_SPAWN   0x080E2C6Cu /* ... its spawner (r3 the subfamily; for subfamily 0, Roll's, the other side's trap tested first for AntiRecv, 0x080E2C6E-0x080E2C82) */
#define BN6_T4_CHIP_NAVI      0x10        /* ... its type */
#define BN6_CHIP_NAVI_OWN     0x0C        /* ... its step (+9) while its own states run (0x10 after them; 0, 4 and 8 its turn's wait and name) */
#define BN6_CHIP_NAVI_BUSY    0x18        /* ... its +0x18: the byte the Navi sets to 1 as he is spawned and clears when he is done (r7) */
#define BN6_CHIP_NAVI_SUB     0x19        /* ... its +0x19: the chip's subfamily, its routine of BN6_NAVI_ROUTINES (the spawn's r3, +0x3C) */
#define BN6_CHIP_NAVI_IN      0x080E2C38u /* ... its last state (+0xA 0xC): unless its subfamily is 0 or 0x17, MegaMan stepped in
                                             (BN6_CHIP_NAVI_STEP, at 0x080E2C4E), then 0x1E frames from BN6_CHIP_NAVI_IN_WAIT */
#define BN6_CHIP_NAVI_IN_REF  0x080E2B90u /* ... the word of its states' table (0x080E2B84, four) that names that state */
#define BN6_CHIP_NAVI_OUT     0x080E2B94u /* ... its first state (+0xA 0): MegaMan stepped out (unless its subfamily is 0x17) and 0x1E frames
                                             counted into +0x20, the next state set as the count goes under 0 */
#define BN6_CHIP_NAVI_OUT_REF 0x080E2B84u /* ... the first word of its states' table, which names that state */
#define BN6_CHIP_NAVI_AFTER   0x080E2C1Au /* ... its third (+0xA 8), after the Navi is done: 0x1E frames, then its last */
#define BN6_CHIP_NAVI_AFTER_REF 0x080E2B8Cu /* ... the third word of its states' table, which names that state */
#define BN6_CHIP_NAVI_SUB_WORD 0x3C       /* ... its +0x3C: the spawn's r3, the subfamily as a word, which its spawner copies to +0x19 */
#define BN6_CHIP_NAVI_IN_WAIT 0x080E2C52u /* ... the state after its step's call: movs r0,#0x1e into +0x20, its lr still pushed */
#define BN6_CHIP_NAVI_STEP    0x080E266Eu /* MegaMan stepped out (r1 1) or in (r1 0) for a Navi chip: r0 his object; the first kind's 0x2D
                                             (0x080C27C2), which knows his forms */
#define BN6_REGION_SPAWN_FROZEN 0x080C6C16u /* a collision region spawned (0x080C6BDA) and its +0 given bit 0x10: a chip's Navi's hit, run in
                                             the chip's time freeze; BN4's 0x080CD81E the same bytes */
#define BN6_CHIP_SUPPORT_FAMILY 0x15      /* the support chips' family */
#define BN6_CHIP_NAVI_FAMILY  0x1B        /* the Navi chips' family */

#define BN6_TAKE_CHIPS        0x08021B93u /* TakeChips (chip, code, count): a settled Net Square trade's chip out of the Pack */

/* Where BN6's code takes a chip's id in nine bits (tools/chip_ids.py's census, docs/rom/chips-code.md, Ten-bit chip ids) */
#define BN6_TRADER_CARD       0x0804B338u /* the Chip Trader's screen: the item under its list's cursor (the editor's list's entry + 0x1C) split into id and code for bl 0x0811AB3C */
#define BN6_TRADER_TAKE       0x0804B734u /* ... its loop over the chips put in (0x20 an entry, the item at +0x1C): each split the same way and handed to BN6_TAKE_CHIPS, one copy */
#define BN6_ENTRY_SPLIT       0x08021AE0u /* a folder entry split: r1 its code (lsrs #9), r0 its id (ands with its literal's low half, 0x01FF) */
#define BN6_ENTRY_SPLIT_MASK  0x08021AECu /* ... that literal: 0x01FF, its high half the next routine's first instruction */
#define BN6_ENTRY_CHEAT       0x0802A55Cu /* the entry the Custom screen's two getters give for a chip the cheat test refuses: 0x3785, 389 in code 27 */
#define BN6_REWARD_SPLIT      0x0802C54Cu /* a battle's reward split (0xFFFF none): kind from bit 14, code from bit 9, id in 9 bits; stays nine bits */
#define BN6_LINK_CHIP_BOUND   0x0802E1B4u /* the link battle's real-time chip (battle flag 0x40): an id past 0x139 read as 0 */
#define BN6_EDITOR_LIST_OUT   0x081224A0u /* the folder editor's list given back (GiveChips): its items id << 7 | code (a halfword) */
#define BN6_EDITOR_LIST_IN    0x081224D4u /* ... the list into the folder (eToolkit +0x48): an entry made of each item, code << 9 | id */
#define BN6_PRESET_FOLDERS    0x080213ACu /* the preset folders GiveFolder copies, 0x3C bytes each: two here, */
#define BN6_PRESET_FOLDERS2   0x0802158Cu /* ... and four here (docs/rom/chips.md, Chip folders) */
#define BN6_GIVE_FOLDER       0x081394F4u /* GiveFolder (bn6f's, found by its bytes): r0 the folder (low four bits) and its slot (the next four), its preset from BN6_FOLDER_TABLE */
#define BN6_FOLDER_TABLE      0x08139644u /* ... the six presets' addresses it indexes by the folder: 0 the NEW GAME folder, 1-5 the story's (docs/rom/chips.md, Chip folders) */
#define BN6_CHIP_NAME_OF      0x08027D10u /* a chip's name: r0 its archive, r1 its entry, by id > 255 of two (the archives' words at 0x08027D2C, its literal at +0x18) */
#define BN6_CHIP_DESC_OF      0x08027D34u /* ... its description (0x08027D50, its literal at +0x18) */
#define BN6_PACK_MARK_STORE   0x08006E80u /* encryption_applyPack's strb r1,[r7,r0]: a chip's mark written, by id */
#define BN6_PACK_MARK_TEST    0x08006E96u /* encryption_testPack's cmp r1,r2: its key against its mark, equal where owned */
/* Ids past 511 where BN6's code takes a name or a description of two archives, marks a chip for the Library or splits a reward (docs/rom/chips-code.md, The pack past 511) */
#define BN6_CHIP_NAMES_REF_RESULTS 0x0802C7C0u /* a literal naming the names' two archives' words, which its reader indexes by the id's high
                                             byte: the battle results' (0x0802C76C), */
#define BN6_CHIP_NAMES_REF_LINE 0x080476B0u /* ... a chip's name drawn as a line of tiles (0x0804763E), */
#define BN6_CHIP_NAMES_REF_LIST 0x08121F50u /* ... the folder editor's lists' (0x08121EEE), */
#define BN6_CHIP_NAMES_REF_PACK 0x08121FF0u /* ... its two more (0x08121FC0 and BN6_CHIP_NAMES_REF_PACK2's 0x08122028), whose third word is */
#define BN6_CHIP_NAMES_REF_PACK2 0x08122048u /* ... the archive of an empty entry's text, a RAM address (0x0201BA20), */
#define BN6_CHIP_NAMES_NONE   0x08121FBAu /* ... which each loads by ldr r0,[r0,#8] (0x6880), here and */
#define BN6_CHIP_NAMES_NONE2  0x08122022u /* ... here */
#define BN6_CHIP_NAMES_REF_LIBRARY 0x08128190u /* ... and the PET's Library's (0x0812807A, 0x08128134) */
/* A chip's name in BN6's lists (issue #732; docs/rom/chips-code.md, A name's cells): the folder editor's lists draw it by
 * BN6_LIST_NAME_DRAW, a glyph a cell, every glyph of it and then blanks to BN6_CHIP_NAME_CELLS; the list's pointers go on
 * by what it wrote, so a name of nine glyphs puts its ninth in the next row's first cell and every row under it a cell
 * late. BN6's own names keep to eight (its version marks one glyph each: JudgeMn[EX]) */
#define BN6_LIST_NAME_DRAW    0x08122090u /* bn6f sub_81202B4: r0 the name, r2 and r3 its glyphs' top and bottom tile-map entries,
                                             r4 the font's first tile, r5 the cells to fill (8 from its callers) */
#define BN6_CHIP_NAME_CELLS   8           /* the cells a chip's name has in BN6's lists */
#define BN6_CHIP_DESC_READ    0x0811A88Cu /* a description's archive picked of two by id > 255, five instructions (ldr; ldrh r1,[r5,#0xe]; cmp
                                             r1,#0xff; bgt; ldr), its first archive's literal at +0x130: a chip's card in the PET, */
#define BN6_CHIP_DESC_READ2   0x0811B280u /* ... and a second (its literal at +0x13C) */
#define BN6_CHAT_NAME_ARCHIVE 0x08041FEAu /* the chat box's buffer command taking its archive, ldr r0,[r0,r2]: r2 four times the command's kind
                                             (its +3's low four bits) plus the value's bits 8-11, into the table at 0x08042034, whose 1 and 2
                                             are the chip names' archives; r4 the command */
#define BN6_CHAT_CHIP_NAME    1           /* ... the kind that prints a chip's name */
#define BN6_GIVE_CHIPS_LIBRARY 0x08021B08u /* GiveChips' bl SetEventFlag, r0 BN6_FLAG_LIBRARY + the chip, */
#define BN6_GIVE_FOLDER_LIBRARY 0x08021B44u /* ... and bn6f sub_8021B2A's (a folder's chips given) */
#define BN6_REWARD_SPLIT_HP   0x0802C56Cu /* BN6_REWARD_SPLIT past a chip's and zenny's cases: cmp r1,#2, r0 the reward, r1 its kind (2 or 3); it
                                             returns by mov pc,lr with r0 the kind, r1 the id or amount, r2 a chip's code, nothing pushed */
#define BN6_PA_BATTLE_BIT     0x08029652u /* a Program Advance's per-battle bit tested and set (push {r4,lr}; r0 its id, r1 the side: back r0 0 where
                                             it formed this battle already): the bits at 0x0203CA48 + side x 4, by id - 0x140, to id 383 */
#define BN6_PA_FORMED_FLAG    0x0802964Cu /* a Program Advance formed (0x0802963C): bl SetEventFlag, r0 BN6_FLAG_LIBRARY + its id */
#define BN6_PA_WIDE_FIRST     BN6_PACK_WIDE_END /* the Program Advances past nine bits: ids from the pack's wide end (they need no pack
                                             entry), 32 of them, their per-battle bits the engine's word (RAM_PA_WIDE) */
#define BN6_PA_WIDE_COUNT     32          /* ... that many: a bit each of the word */
#define BN6_FOLDERS           3           /* Folder1, Folder2 and the ExtraFolder at eToolkit +0x48, BN6_FOLDER_ENTRIES each, 0x3C apart */
#define BN6_FLAG_LIBRARY_IDS  512         /* BN6_FLAG_LIBRARY + chip id holds ids 0-511: 0x2020 on is another block */

/* The pack (eToolkit +0x4C, BN6_TOOLKIT_PACK) and its extension */
#define BN6_PACK_IDS          320         /* the pack's ids (0x02002230 to 0x02003130; the key items' counts from 0x02003134) */
#define BN6_PACK_ENTRY        12          /* a pack entry's bytes (CHIP_PACK_ENTRY): a count per code of the chip's record's four first */
#define BN6_PACK_EXT          0x02010CE0u /* the pack's extension, 192 entries of 12 bytes to 0x020115E0: EWRAM BN6 leaves alone (docs/engine/emulation/) */
#define BN6_PACK_EXT_IDS      512         /* ... as if ids BN6_PACK_IDS on followed, to here: the marks' and their keys' ids end here too */
#define BN6_PACK_EXT_FIRST    411         /* ... the first id a pack holds there: 320-410 are Program Advances and BN6's pseudo-chips, which no
                                             pack counts, their entries the wide ids' */
#define BN6_PACK_WIDE_FIRST   512         /* the ids past nine bits a pack counts: these, in the entries of ids BN6_PACK_IDS on, */
#define BN6_PACK_WIDE_END     (BN6_PACK_WIDE_FIRST + BN6_PACK_EXT_FIRST - BN6_PACK_IDS) /* ... to here, 603 (docs/rom/chips-code.md, The
                                             pack past 511); the 32 ids from it are Program Advances', which need no entry */
/* ... and the ids past those in the cart's save RAM (docs/rom/chips-code.md, The pack in the save RAM): BN6's code
 * addresses four blocks of its 32 KB (BN6_SAVE_*, below) and nothing between the first and the rest, which every
 * state the engine writes carries */
#define BN6_PACK_SAVE_FIRST   (BN6_PA_WIDE_FIRST + BN6_PA_WIDE_COUNT) /* the first id held there, 635, */
#define BN6_PACK_SAVE_END     1024        /* ... to the ids' end (CHIPS_IDS): 389 entries */
#define BN6_PACK_SAVE_MARK    0x0E006A00u /* BN6_PACK_SAVE_MARKED bytes that say the entries are made (xchips_pack.c: a state from before them holds 0xFF here), */
#define BN6_PACK_SAVE_MARKED  16          /* ... that many, */
#define BN6_PACK_SAVE         0x0E006A10u /* ... then the entries, 12 bytes an id, to 0x0E007C4C */
#define BN6_PACK_SAVE_BYTES   ((BN6_PACK_SAVE_END - BN6_PACK_SAVE_FIRST) * BN6_PACK_ENTRY) /* ... their bytes, 4668 */
#define BN6_SAVE_RAM          0x0E000000u /* the cart's save RAM (SRAM, 0x8000 bytes, mirrored to 0x0FFFFFFF), which BN6 reaches through its
                                             save library alone, a byte at a time (BN6_SAVE_READ and the two below), each call's address and
                                             size a literal: four blocks, */
#define BN6_SAVE_RAM_SIZE     0x8000u     /* ... its bytes, 32 KB */
#define BN6_SAVE_MAIN         0x0E000100u /* ... the game's save, BN6_SAVE_MAIN_SIZE bytes of 0x02000000 on (its literals 0x0803F860 and
                                             0x0803F864; written at 0x0803F7B8, read at 0x0803F816), */
#define BN6_SAVE_MAIN_SIZE    0x6710u
#define BN6_SAVE_BLOCK_1      0x0E007E00u /* ... 0x28 bytes of 0x02006710 (0x0803F9AC; written 0x0803F918, read 0x0803F954), */
#define BN6_SAVE_BLOCK_2      0x0E007E80u /* ... 0x78 bytes of 0x02006740 (0x0803FA7C; written 0x0803F9E4, read 0x0803FA20), */
#define BN6_SAVE_BLOCK_3      0x0E007F80u /* ... and 0x80 bytes of 0x020067C0 (0x0803FAF4; written 0x0803FA9A and 0x0803FAE4, never read back
                                             but by the verify: a save's try of the RAM) */
#define BN6_SAVE_READ         0x0814F440u /* the save library's read (r0 the save RAM's address, r1 to, r2 the bytes; its loop run from the
                                             stack, 0x03007Dxx): three callers, the first three blocks', */
#define BN6_SAVE_WRITE        0x0814F4A4u /* ... its write (r0 from, r1 the save RAM's address, r2 the bytes): five, the four blocks', */
#define BN6_SAVE_VERIFY       0x0814F514u /* ... and its verify: four; its write-and-verify (0x0814F578) has no caller */
#define BN6_PACK_STAMP_SET    0x08139494u /* a pack entry's order stamp set (bn6f setUnkFieldOfChipCodeInChipPack; r0 the count's address,
                                             r1 the code's place: strh of the counter BN6_PACK_STAMP_NEXT at the entry's +4 + 2 x place,
                                             the counter one less; GiveChips' one call, 0x08021B20), */
#define BN6_PACK_STAMP_GET    0x081394A8u /* ... read (ldrh into r0; the folder editor's list's one call, 0x08121CAC), */
#define BN6_PACK_STAMP_CLEAR  0x081394B8u /* ... and zeroed (no caller found): the three by halfwords, the engine's by bytes */
#define BN6_PACK_STAMP_NEXT   0x020065B4u /* the next stamp, u16, counted down from 0x7FFF (0x081394DC sets it) */

/* Chip `id`'s entry of the pack at `pack` (eToolkit +0x4C's address), 0 where it has none: as the engine's routine at
 * CHIPS_CODE answers BN6's own (xchips_pack.c) */
static inline uint32_t bn6_pack_entry(uint32_t pack, unsigned id) {
	if (id < BN6_PACK_IDS) return pack + BN6_PACK_ENTRY * id;
	if (id >= BN6_PACK_EXT_FIRST && id < BN6_PACK_EXT_IDS) return BN6_PACK_EXT + BN6_PACK_ENTRY * (id - BN6_PACK_IDS);
	if (id >= BN6_PACK_WIDE_FIRST && id < BN6_PACK_WIDE_END) return BN6_PACK_EXT + BN6_PACK_ENTRY * (id - BN6_PACK_WIDE_FIRST);
	if (id >= BN6_PACK_SAVE_FIRST && id < BN6_PACK_SAVE_END) return BN6_PACK_SAVE + BN6_PACK_ENTRY * (id - BN6_PACK_SAVE_FIRST);
	return 0;
}

/* Whether a chip `id` has a pack entry at all: a chip given, rewarded or bought of an id without one is lost (counted 0,
 * a write into the ROM's zeros), so nothing hands one out (xchips.c's reward_as) */
static inline bool bn6_pack_holds(unsigned id) { return id > 0 && bn6_pack_entry(BN6_PACK_EXT, id) != 0; }

/* What BN5's chips' moved code stands on in BN6's own (xchips_flash.c, xchips_code.c) */
#define BN6_FLASH_COUNT       0x080107DCu /* sub_80107D4 (the player's timers, a frame each): ldr r4,[r5,#0x58] past its time stop's test (0x0800A098) */
#define BN6_PLAYER_TIMERS     0x080107DEu /* ... ldrb r0,[r4,#0x19], its first timer read, r4 his AI data: where BN5's twin (0x0800E532) has run
                                             NapalmSoul's lava step (0x080125FA) before its timers, */
#define BN6_PLAYER_TIMERS_NEXT 0x080107E0u /* ... and its next instruction */
#define BN6_CHIP_USE_MODIFIED 0x08012880u /* ldrh r0,[r7,#8] in the chip's use (0x080127C0) past its modifier's switch (BN6_CHIP_MODIFIED's), where
                                             BN5's twin sets GyroSoul's propeller for a Wind chip (0x0800FFDE: 0x080102CA), */
#define BN6_CHIP_USE_MODIFIED_NEXT 0x08012882u /* ... and its next instruction */
#define BN6_FLASH_COUNT_OP    0x6DAC      /* ... its ldr r4,[r5,#0x58] there, checked before the hook */
#define BN6_FLASH_TINT        0x0801B15Au /* an object's colours' chain (0x0801AF44): bl 0x080168C8, BN5's 0x08013738 (BN5 tints before it) */
#define BN6_FLASH_TINT_BL     0xFBB5F7FBu /* ... its two halves */
#define BN6_OBJ_SPRITE_BLOCK  0x02        /* an object's +2: its sprite state's block, the high four bits times 16 (sprite_setColorShader 0x08002ED0) */
#define BN6_SPRITE_SHADER     0x06        /* ... the colour shader there, u16 (strh r0,[r3,#6]) */
#define BN6_DARK_AFTERS       0x0800B7BCu /* BN6_DARK_AFTER's table by the DarkChip's id less 0x11E, a routine each: */
#define BN6_DARK_AFTER_HPBUG  0x0800B80Eu /* ... DarkPlus's (its fifth): the NaviStats' HP bug +4, at most 7 */
#define BN6_DARKINVS          0x121       /* BN6's DarkInvs (its DarkChipID 3) */
#define BN6_DARKPLUS          0x122       /* BN6's DarkPlus (its DarkChipID 4) */
#define BN6_CHIP_WRITER       0x080126E4u /* the chip writer, its first entry (r4 1: the chip's use logged; a virus's held chip, BN5's
                                             0x0800FE6A): AttackVars from the record of r0, its family returned */
#define BN6_SUPPORT_RUN       0x080ED0DCu /* the support family 0x15's routine: phase 0 the chip's routine, then +1 1; phase 1 the attack's end
                                             (BN5's 0x080EC400 ends it in phase 0's frame) */
#define BN6_PA_LIST           0x0802BCB0u /* the Program Advances' list the Custom screen walks (0x08029520): a recipe's address each, */
#define BN6_PA_COUNT          43          /* ... these, then 0 (0x0802BD5C) */
#define BN6_PA_LIST_REF       0x080295B4u /* ... its one word (loaded at 0x08029556; the link battles' list, 0x0802BC60, its own word 0x080295B8) */
#define BN6_PA_LIST_LINK_REF  0x080295B8u /* ... the link battles' list's word: 0x0802BC60, twenty recipes of its own, then BN6_PA_LIST's own
                                             (contiguous, ended by its 0); a partner's Program Advance checked against both */
#define BN6_PA_LETTERS        0x0802B99Cu /* the P.A. screen's literal 0x160: a part's code letter drawn below that id alone (0x0802B846) */
#define BN6_PA_LIBRARY_BOUND  0x08127AE4u /* the Library's P.A. tab's literal 0x1E: its builder's ids 320 to 320 + it (ble, 0x081279E4) */
#define BN6_NAVI_FOLDER       (BN6_NAVI_STATS + 0x2D) /* the folder in use (0-2), its 30 chips at eToolkit +0x48's + 0x3C times it (0x0800A422) */
#define BN6_NAVI_FOLDER2_REG  (BN6_NAVI_STATS + 0x2F) /* Folder2Reg: the second folder's Regular chip, its entry; 0xFF none (bn6f NaviStats) */
#define BN6_NAVI_FOLDER2_TAG  (BN6_NAVI_STATS + 0x58) /* Folder2Tag1 and Tag2: its TagChips, their entries; 0xFF none */
#define BN6_NAVI_FOLDER2_TAG2 (BN6_NAVI_STATS + 0x59)
#define BN6_NAVI_SLIPRUN      (BN6_NAVI_STATS + 0x35) /* SlipRun: SlipRunr on the board, B slides MegaMan on the net (bn6f NaviStats, owPlayer_main; bn6_navicust.h's flags) */

/* BN6's blank chip records below its last id, 0x13F (docs/rom/chips.md, the
 * chip records and the chip registry): no chip of BN6's, where BN5's chips
 * are installed when its ROM is there. A rule of BN6's alone, so two games
 * agree on it whatever ROMs each has (the Net Square's trades and Arena). */
#define BN6_CHIP_BLANK(id) (((id) >= 203 && (id) <= 220) || ((id) >= 291 && (id) <= 300) || (id) == 314)

/* BN6's sorts (bn6f sub_8120018, Gregar 0x08121DF4; the keys bn6f
 * sub_811FE7C's): seven keys, ID, ABCDE, Code, Attack, Element, No., MB, each
 * up or down, its ties by ID up either way; a key newly picked goes the way
 * of its byte here XOR BN6_SORT_DOWN, picked again the other (bn6f
 * sub_804AE04, the Chip Trader's SORT window) */
#define BN6_SORT_MODES        0x030069A0u /* IWRAM data, a byte a key: 0, or BN6_SORT_DOWN (04 04 04 00 04 00 04 04: Attack and No. down) */
#define BN6_SORT_DOWN         0x04        /* ... a sort's way down */
#define BN6_SORT_ELEMENTS     0x08121D3Cu /* a chip's place in the Element sort, a byte by its ChipElement (bn6f byte_811FF60), BN6_SORT_ELEMENT_COUNT */
#define BN6_SORT_ELEMENT_COUNT 12
#define BN6_SORT_NO_POWER     5           /* the Attack sort's key for a chip whose power is not shown (bn6f sub_811FF80) */
#define BN6_SORT_POWER_ODD    1           /* ... and for one of BN6_CHIP_EFFECT_FLAGS' BN6_SORT_ODD_FLAG */
#define BN6_SORT_ODD_FLAG     0x10
#define BN6_SORT_COMPUTED     999         /* ... a shown power past this one BN6 computes, a Navi chip's: */
/* A Navi chip's power (BN6_NAVI_POWER_FIRST and up), by MegaMan's best time against the Navi (bn6f sub_8010C76, Gregar's as Falzar's) */
#define BN6_NAVI_POWER_FIRST  1001
#define BN6_NAVI_TIMES        0x020018C0u /* u16 frames a Navi, by power - BN6_NAVI_POWER_FIRST */
#define BN6_NAVI_TIME_STEPS   0x08010CB8u /* BN6_NAVI_TIME_STEP_COUNT u32 times in BCD (0x1000 10 seconds): the first the time is not past, its step */
#define BN6_NAVI_TIME_STEP_COUNT 10
#define BN6_NAVI_POWERS       0x08020E54u /* u16 by step, BN6_NAVI_POWER_STEPS a Navi */
#define BN6_NAVI_POWER_STEPS  11          /* ... a step a time and one past the last */

/* A barrier or aura set on an object (r0 its kind; its collision data's +6 the kind, +0x14 a byte by kind from
 * BN6_BARRIER_MARKS, and from BN6_BARRIER_KINDS' row +0x16 its HP, +0x17 its aura and +0x1A its frames): the barrier
 * chips' support subfamily 4 calls it (0x080E4E3C). BN4's twin is BN4_BARRIER_SET (bn4_chips.h) */
#define BN6_BARRIER_SET       0x0801A7CCu
#define BN6_BARRIER_KINDS     0x08020B2Cu /* three u16 a kind, 14 kinds: its HP, the damage a hit must reach to break an aura (0 none), its frames (0xFFFF for good); 9 LifeAur's (1, 200, 3000) */
#define BN6_BARRIER_MARKS     0x08020B8Cu /* a byte a kind, the collision data's +0x14 */
#define BN6_COLL_BARRIER_KIND  0x06        /* collision data: u8 its barrier's kind, 0 none (BN4's +4) */
#define BN6_COLL_BARRIER_MARK  0x14        /* ... u8 from BN6_BARRIER_MARKS (no field of BN4's) */
#define BN6_COLL_BARRIER_HP    0x16        /* ... u8 its HP (BN4's +0x20, a u16) */
#define BN6_COLL_BARRIER_AURA  0x17        /* ... u8 the damage that breaks an aura (BN4's +0x22, a u16) */
#define BN6_COLL_BARRIER_FRAMES 0x1A       /* ... u16 its frames (BN4's +0x24) */

/* A support chip's object's generic states, the places every such type's tables name (Invisibl's fourth-kind 0x5D:
 * 0x080E8828, 0x080E8848), BN4's twins BN4_SUPPORT_OBJECT_* (src/emu/bn4_chips.h); a moved BN4 unit's tables' words */
#define BN6_SUPPORT_OBJECT_BEGIN 0x0800B916u /* its state 0 (+8): its side's turn of the time freeze asked for */
#define BN6_SUPPORT_OBJECT_WAIT 0x0800B94Cu /* its step 0 (+9): the other side's turn waited out */
#define BN6_SUPPORT_OBJECT_NAME 0x0800B9B0u /* its step 4: the chip's name shown, sound 0x173 */
#define BN6_SUPPORT_OBJECT_DONE 0x0800BC88u /* its step 12: its own work done, its state 8 */
#define BN6_SUPPORT_OBJECT_END 0x0800BD34u /* its state 8: its turn given back, the object freed */
#define BN6_PANEL_BREAK_FREE  0x0800C9F8u /* r0, r1 a panel: broken (type 1) where it is a floor (0x10) no occupant's flag (0x0F880080) is on, sound
                                           * 0x97, r0 1; else r0 0 (BN4_PANEL_BREAK_FREE's twin) */
#define BN6_CHIP_WHEEL_FLAGS  0x080129E4u /* a chip's second wheel's hit flag by its record's icon element (BN6_CHIP_ELEMENT), 12 bytes: Sword 0x80,
                                           * Cursor 0x40, Wind 0x20, Break 0x10, the rest 0; ORed into the attack's element as a chip is used
                                           * (0x0801271E-0x08012728) */
/* The misc family (0x1C: chips that do one thing at once and end), BN4's state 0x20's twin (bn4_chips.h BN4_MISC_RUN) */
#define BN6_CHIP_MISC_FAMILY  0x1C
#define BN6_MISC_RUN          0x080ED6DCu /* its routine: phase 0 the chip's routine by its subfamily, the attack's end in the same frame (subfamily
                                           * 0x14 after 8 frames) */
#define BN6_MISC_END          0x080ED722u /* ... where it ends the attack (bl BN6_CHIP_ATTACK_END), once its count-down from 0x080ED71A is
                                           * below 0 (bge at 0x080ED720; BN4's run ends at 0, bgt at 0x080EC9BA), then: */
#define BN6_MISC_EXIT         0x080ED726u /* ... its way out (pop {r0}; mov r8,r0; pop {r4,r6,pc}). A waiting BN4 unit's wrapper goes on into
                                           * the run at one of the two (xchips_code.c wait_stage) */
#define BN6_MISC_ROUTINES     0x080ED730u /* its routines by subfamily, BN6_MISC_ROUTINE_COUNT words, to its own code at 0x080ED78C
                                           * (entry 13's routine; bn6f off_80EC3F0, 23 words): 7 and 18 are 0, no chip's; 0x0A is
                                           * BusterUp's (0x08010820, bn6f sub_8010820: the record's AttackParam1 added to the battle's
                                           * Attack, up to 9) */
#define BN6_MISC_ROUTINE_COUNT 23
#define BN6_MISC_ROUTINES_REF 0x080ED72Cu /* the one word that names them (BN6_MISC_RUN's literal) */
#define BN6_BATTLE_OBSTACLES  0xA0        /* the battle state's obstacles by side, three words a side (two, then one): BN6_OBSTACLE_ADD's */
#define BN6_OBSTACLE_ADD      0x0800F614u /* r0 an object, r1 its side, r2 which list: entered there, the oldest's HP zeroed where it is full */
#define BN6_ROW_PANEL_ACROSS  0x08016168u /* r5 an object: a panel of its row on the side across (BN6's 0x0800D086 with the words at 0x080161A4,
                                           * then 0x080161B4); a routine no code of BN6's calls, BN4_ROW_PANEL_ACROSS's twin, which Meteors'
                                           * moved unit calls */
#define BN6_OBSTACLE_KICKED   0x0800F830u /* BN4_OBSTACLE_KICKED's twin: 0x1000 or 0x2000 into BN6_COLL_STRUCK, which its actor step tests as
                                           * 0x3000 (0x0801B432) and its kicked obstacle's state reads 0x1000 of (0x0801815C); no code of BN6's calls it */
#define BN6_CUBE_KICKED       0x080DB0BCu /* the third kind's 0xA3: an ice cube that slides once a hit leaves bits of 0x3C in its BN6_COLL_HIT
                                           * (0x080DB1BA), BN4_COLDMAN_CHIP_CUBE's kin (its spawner 0x080DB25C) */
#define BN6_OBSTACLE_REMOVE   0x0800F656u /* the object in r5 taken out of them (BN4_OBSTACLE_REMOVE's twin) */
#define BN6_ACTOR_RUN         0x0801B394u /* an actor's state run from the table in r0 by its CurAction (+9): the engine's states 0-7, an
                                           * object's own from 8 (BN4_ACTOR_RUN: 0-5 and from 6; BN5's 0x08017FCC) */
#define BN6_OBSTACLE_PUSHED   0x08017CC0u /* an obstacle's state 5, pushed (BN4_OBSTACLE_PUSHED's twin by place: its own bomb's and cube's
                                           * tables' sixth word, BN6_TIMEBOMB_STATES) */
#define BN6_TIMEBOMB_STATES   0x080CE928u /* BN6's own TimeBomb's bomb's ten states (the third kind's 0x48, 0x080CE84C to 0x080CEB50; its
                                           * update 0x080CE8FC): its own the first, the third and from the ninth, another body than
                                           * BN4's bomb's (112 of 320 instructions alike), which is moved (xchips_bn4.c, TimeBomb) */
#define BN6_PANEL_MASKS       0x08019C34u /* masks of the field's panels, rows of two words (BN4_PANEL_MASKS, the same 0x50 bytes) */
#define BN6_CHIP_ATTACK_END   0x08011714u /* a chip's attack ended (BN4_CHIP_ATTACK_END's twin by its work): an attack of kind 2 keeps its lock-out, */
#define BN6_AI_LOCKOUT        0x19        /* ... MegaMan's AI data's byte, the frames he cannot act after a chip (strb r0,[r1,#0x19] at 0x08011734) */
#define BN6_SHUFFLE           0x08000C72u /* bytes shuffled (r0 them, r1 how many, r2 the swaps): BN6_RNG_DRAW_POSITIVE twice a swap
                                           * (bn4_chips.h BN4_SHUFFLE, the same instructions) */
#define BN6_OBJECT_RUNNER     0x080031ACu /* RunBattleObjectLogic: each object of the run list called in turn (BN6_OBJECT_RUNNER_RET its
                                           * calls' return address; BN4_OBJECT_RUNNER) */
#define BN6_OBJECT_RUNNER_IN  0x080031AEu /* ... its second instruction (add sp,#-16), before any object runs: where the chips' art's room
                                           * is put right each time (xchips_bn4_art.c) */
#define BN6_SPRITE_LOAD_IN    0x080026E6u /* BN6_SPRITE_LOAD's second instruction (ldrb r3,[r5]): r1 the list's offset (the list x 4) and
                                           * r2 the number as its caller gave them, r5 the object, before the list's entry is read
                                           * (0x0800270A-0x0800270E). Its first is the differential's hook's */
#define BN6_SPRITE_DATA       0x18        /* an object's sprite state's +0x18: its sprite's address + 4, stored as the sprite is loaded
                                           * (0x0800272C: adds r0,#4; str r0,[r5,#0x18]) */
/* What an attack family of BN4's moved calls of BN6's (bn4_chips.h, Its attack families; tools/xchiprecipe_bn4.py TWINS) */
#define BN6_COUNTER_WINDOW    0x0800FDB6u /* MegaMan's counter window opened as a chip's attack begins: 0x10 to his collision data's counter byte
                                           * (BN6_COLL_COUNTER, through 0x0800E9DC) unless his AI data's kind is 2 and the link's bit 8 is clear */
#define BN6_ELEMENT_SET       0x08019F8Cu /* r0 an element: the object's +0xE, its low four bits to its collision data's BN6_COLL_ELEMENT and its
                                           * high four to its +0x19 */
#define BN6_ARM_SPAWN         0x080BA6A0u /* MegaMan's arm, the first kind's type 5, spawned (r4 the animation << 8 | the kind, r7 the slot: his
                                           * AI data's +0x68, where BN4's arm, a third-kind object, is given his object's +0x4C) */
#define BN6_CHIP_SPREAD_FAMILY 0x25       /* Spreadr1-3's family, */
#define BN6_SPREAD_FAMILY     0x080EDEF0u /* ... its routine, BN4_SPREAD_STATE's twin: the same phases, waits (0x080EDF98) and heights (0x080EDF9C)
                                           * by subfamily, BN6's own arm (kinds 0x15, 0x15, 0x2F, 0x15 at 0x080EDF94), animation 0x0B and sound 0xAF */
#define BN6_T3_SPREAD_SHOT    0x12        /* ... its shot, the third kind's (0x080C81B6 to 0x080C83B0), BN4_T3_SPREAD_SHOT's twin with rows of 6 bytes */
#define BN6_SPREAD_SHOT_KINDS 0x080C8144u /* ... its kinds, 19 rows of 6 bytes: the shape, the argument, the effect, a status, the sound (u16);
                                           * BN4's 17 kinds' shapes at the same numbers, BN6's own effects and sounds */

/* BN6's chips' look-ups of their targets (src/emu/chip_targets.c; docs/rom/chips-code.md, The chips' targets by
 * NameID): each a bl to object_getEnemyByNameRange (BN6_BY_NAME_RANGE), r1 and r2 a range of NameIDs, r3 the other
 * side; BN6's three callers that aim the player's chips */
#define BN6_AQUANDL_FIND_VIRUSES 0x080E64C6u /* AquaNdl1-3's needles (family 0x32, the fourth kind's type 0x40 as it starts, bn6f
                                           * sub_80E5174): the viruses, 0-0xAE, */
#define BN6_AQUANDL_FIND_NAVIS 0x080E64DAu /* ... then the Navis and the player's forms, 0x100-0x1C3; its three panels from what it found */
#define BN6_YOYO_FIND_VIRUSES 0x08012CC4u /* YoYo and GreatYo's strike on up to three foes' panels (family 0x18, bn6f sub_8012CB2 from
                                           * sub_800FB54): 0-0xBA, */
#define BN6_YOYO_FIND_NAVIS   0x08012CD8u /* ... then 0x100-0x1C3 */
#define BN6_RETICLE_FIND      0x080E29C2u /* the reticle over a foe (the fourth kind's type 0x0F, bn6f sub_80E1670; spawned by 0x08014600
                                           * and 0x080178A8): 0-0x1C3 */

#define BN6_RUNNER_STRUCK     0x0801B2A8u /* a virus's runner: status 0x100 made its state 5 (to 0x0801B2D2), then b 0x0801B338 past: */
#define BN6_RUNNER_SLIDE      0x0801B2ECu /* ... a pushed object's slide run (status 0x10, or the slide's flag 0x1000: bl 0x080166B6 at
                                           * 0x0801B2FC and 0x0801B30E). BN4's runs the slide first (BN4_RUNNER_SLIDE, BN4_RUNNER_STRUCK) */

#endif

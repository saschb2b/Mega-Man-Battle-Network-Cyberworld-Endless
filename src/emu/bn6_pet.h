/* The PET in BN6 Cybeast Gregar (USA), part of bn6.h's addresses (it
 * includes this): its menu, the words KeyItem and E-Mail read, and the
 * state its screens share, each screen's fields in it. Names follow the
 * bn6f disassembly; see docs/rom/. */
#ifndef CW_BN6_PET_H
#define CW_BN6_PET_H

/* The PET menu (docs/rom/pet-and-second-screen.md, the PET): ePETMenuData, +0 its state, +4
 * the cursor (6 Comm, 7 Save), +5 bit 0 open, +0xF the entry the engine's
 * hook on its input took (6 Comm, the run's Options; 7 Save); the state
 * table's pointer to its input handler, and that handler; the grey's
 * stores to Save's and Comm's colours */
#define BN6_PET_MENU          0x0200DF20u
#define BN6_PET_CURSOR        (BN6_PET_MENU + 0x04) /* the cursor: 6 Comm, 7 Save */
#define BN6_PET_MENU_OPEN     (BN6_PET_MENU + 0x05) /* bit 0 open */
#define BN6_PET_HOLD          (BN6_PET_MENU + 0x09) /* a count that holds its input off */
#define BN6_PET_MENU_TAKEN    (BN6_PET_MENU + 0x0F) /* the entry the engine's hook on its input took (2 Library, 6 Options, 7 Save) */
#define BN6_KEYS_PRESSED      0x0200A272u           /* eJoypad +2: the keys just pressed (u16, the GBA's bits) */
#define BN6_PET_ICON          0x02011E34u           /* the PET in the map's corner and MegaMan in it (bn6f doPETEffect_8033fc0 writes it, dispatch_80339CC draws by it): 0 none, 1 there, 2 it rings, 3 a new mail */
#define BN6_PET_INPUT_PTR     0x08120B1Cu /* the state table's pointer to its input handler */
#define BN6_PET_INPUT         0x08120B91u /* that handler (Thumb) */
#define BN6_PET_GREY_SAVE     0x08120F26u /* the grey's store to Save's colour */
#define BN6_PET_GREY_COMM     0x08120F2Au /* ... and to Comm's */
/* The menu's labels (docs/rom/pet-and-second-screen.md, the PET menu's labels): their
 * tiles, uncompressed, and the PET's load list's entry that copies them
 * to VRAM (source, destination, size: bn6f off_811ECB4's second); the
 * table of each entry's label, 9 x 2 tile entries each (bn6f
 * off_811F5B8: ChipFolder to Save, then Status, MegaMan's row for another
 * Navi); a label's letters in colour BN6_PET_LABEL_INK + its entry
 * (Status MegaMan's), shaded in BN6_PET_LABEL_SHADE on BN6_PET_LABEL_BACK */
#define BN6_PET_LABEL_TILES   0x086C8058u /* the labels' tiles, BN6_PET_LABEL_COUNT of them */
#define BN6_PET_LABEL_FIRST   0x29A       /* ... the first's number in VRAM (BG character block 2: 0x0600D340) */
#define BN6_PET_LABEL_COUNT   90
#define BN6_PET_LABEL_LOAD    0x08120A9Cu /* the load list's entry for them: +0 the source, */
#define BN6_PET_LABEL_DEST    (BN6_PET_LABEL_LOAD + 0x04) /* ... VRAM, */
#define BN6_PET_LABEL_SIZE    (BN6_PET_LABEL_LOAD + 0x08) /* ... the size (0xB40) */
#define BN6_PET_LABEL_MAPS    0x08121394u /* the table of the labels' tile entries, one pointer an entry, Status ninth */
#define BN6_PET_LABELS        9           /* ... its entries */
#define BN6_PET_LABEL_W       9           /* a label's tiles across, 2 down */
#define BN6_PET_LABEL_BLANK   7           /* a label's column the short ones leave blank (its tile entries the blank's) */
#define BN6_PET_LABEL_INK     5           /* a label's letters' colour, + its entry (palette 15, 0x03001B40) */
#define BN6_PET_LABEL_SHADE   3           /* ... their shade's */
#define BN6_PET_LABEL_BACK    2           /* ... the box's under them */
#define BN6_PET_LABEL_INK_NEXT (BN6_PET_LABEL_INK + 8) /* the colour after the eight rows' inks (palette 15's 13, black in BN6's PET): Forms' letters' (pet_options.c, pet_menu_frame.c) */
#define BN6_PET_ENTRY_LIBRARY 2           /* the menu's entries as BN6_PET_CURSOR counts them: Library, the run's own (src/library/) */
#define BN6_PET_ENTRY_COMM    6           /* the menu's entries as BN6_PET_CURSOR counts them: Comm, the run's Options */
#define BN6_PET_ENTRY_SAVE    7           /* ... Save */
#define BN6_PET_ENTRY_STATUS  8           /* ... BN6_PET_LABEL_MAPS' ninth, Status: MegaMan's row for another Navi */
/* The menu's icons (docs/rom/pet-and-second-screen.md, the PET menu's icons): the UI sprites'
 * lists the menu makes them from as it opens and as a screen gives it back
 * (4 bytes an entry: type, slot, row, back; 0xFF the end; an icon type 2,
 * row k in slot k + 1, its animation k, 8 the Status icon), the u16 table
 * of the height each row's icon comes to rest at (0x20 + 16k, eight), and
 * each one's literal */
#define BN6_PET_ICONS         0x08120954u
#define BN6_PET_ICONS_LIT     0x08120B84u
#define BN6_PET_ICONS_BACK    0x08120980u
#define BN6_PET_ICONS_BACK_LIT 0x08120D40u
#define BN6_PET_ICON_HEIGHTS  0x08117F1Cu
#define BN6_PET_ICON_HEIGHTS_LIT 0x08117F18u
#define BN6_PET_ICON_ROWS     8           /* the rows with icons */
#define BN6_PET_ICON_LAST     (BN6_PET_ICON_ROWS - 1)   /* the last row's icon, Save's */
#define BN6_PET_ICON_STATUS   BN6_PET_ICON_ROWS         /* the Status icon's animation, after the rows' (MegaMan's row for another Navi) */
#define BN6_PET_ICONS_GROWN   (BN6_PET_ICON_ROWS + 1)   /* the rows' icons and the Status icon, as the engine grows the lists (pet_menu.c) */
#define BN6_PET_ICON_TYPE     2           /* a list's entry type for a row's icon */
/* The KeyItem screen's words (docs/rom/pet-and-second-screen.md, the PET): the names'
 * archive (uncompressed, an entry per id) and the literals that point at
 * it (the KeyItem screen's, the text scripts', the shop's, SubChip's); the
 * descriptions' (LZ77) and the literal the screen runs them through */
#define BN6_KEY_NAMES         0x0873B938u /* the key items' names: an archive, uncompressed, an entry per id */
#define BN6_KEY_NAMES_PTRS    { 0x08042034u, 0x0804761Cu, 0x081265FCu, 0x0812A870u } /* the literals that point at it: the KeyItem screen's, the text scripts', the shop's, SubChip's */
#define BN6_KEY_DESCS         0x0873BD88u /* their descriptions' archive (LZ77) */
#define BN6_SHOP_ITEM_DESC    0x08047878u /* sub_8047834: the shop's R descriptions, key items and chip cards */
#define BN6_SHOP_ITEM_TEXT    0x0202BA04u /* the unpacked BN6_KEY_DESCS after its four-byte header */
#define BN6_KEY_DESC_PTR      0x0812A9C4u /* the literal the screen runs them through */
/* The E-Mail screen's (docs/rom/pet-and-second-screen.md, the PET): senders (script 2n) and
 * subjects (2n + 1), and bodies (n), both LZ77, each read through a literal
 * holding its unpacked buffer; a row of 4 bytes a mail (its icon, bit 7 Lan's
 * HP, its places in the sorts); the list of mail ids, newest first, and its
 * count; the flags per mail: received, unread, read */
#define BN6_MAIL_TEXT         0x086D10D8u /* the senders (script 2n) and subjects (2n + 1), LZ77 */
#define BN6_MAIL_TEXT_PTR     0x08129E90u /* the literal they are read through */
#define BN6_MAIL_TEXT_BUF     0x02025700u /* their unpacked buffer */
#define BN6_MAIL_BODIES       0x086CE598u /* the bodies (script n), LZ77 */
#define BN6_MAIL_BODY_PTR     0x0812A12Cu /* the literal they are read through */
#define BN6_MAIL_BODY_BUF     0x0201C700u /* their unpacked buffer */
#define BN6_MAIL_TABLE        0x0812A2F8u /* a row of 4 bytes a mail: its icon (bit 7 Lan's HP), its places in the sorts */
#define BN6_MAIL_LIST         0x02006530u /* the mail ids, newest first */
#define BN6_MAIL_COUNT        0x02001140u /* their count */
#define BN6_FLAG_MAIL_GOT     0x1CA0      /* + mail: received */
#define BN6_FLAG_MAIL_NEW     0x1D20      /* + mail: unread */
#define BN6_FLAG_MAIL_READ    0x1DA0      /* + mail: read */

/* SubChip (docs/rom/pet-and-second-screen.md). The six item IDs stay
 * with their saved counts. Only their order in the PET changes. */
#define BN6_SUBCHIP_LABELS    0x08126640u /* sub_81247EC: six u16 item IDs */
#define BN6_SUBCHIP_ROWS      0x08126182u /* sub_8124384: r4 the list, r7 the next ID */
#define BN6_SUBCHIP_USE       0x081263E8u /* sub_81245D4: six Thumb handlers */
#define BN6_STEPS_SNEAK       0x24        /* ... SneakRun's: the walk left to it, u32 at BN6_TOOLKIT_STEPS' +0x24: 6000 as it is used (0x0812601A), 0 none */
#define BN6_SUBCHIP_HEAL      0x08126422u /* sub_8124624: stores the amount in r1 */
#define BN6_SUBCHIP_TICK      0x08125FA0u /* submenu_subchip_81241A0: r4 HP this frame */
#define BN6_SUBCHIP_DESCRIBE  0x08126332u /* sub_812453C: r1 the script index */
#define BN6_SUBCHIP_TEXT      0x0201C100u /* 0x300 bytes before the item list */
#define BN6_SUBCHIP_LEFT      0x16        /* submenu +: HP still to add, u16 */
#define BN6_SUBCHIP_HP        0x18        /* ... current HP, u16 */
#define BN6_SUBCHIP_MAX       0x1A        /* ... max HP, u16 */

/* The PET's screens: the state they share, and each one's fields in it */
#define BN6_TOOLKIT_SUBMENU   0x34   /* eToolkit SubmenuPtr: the PET screen's state (0x02009A30), its first byte the screen: */
#define BN6_SUBMENU_FOLDERS   0x00   /* ... the ChipFolder list (bn6f HandleChipFolderMenu8123434) */
#define BN6_SUBMENU_SUBCHIP   0x04   /* ... SubChip */
#define BN6_SUBMENU_LIBRARY   0x08   /* ... the Library */
#define BN6_SUBMENU_STATUS    0x0C   /* ... MegaMan's status */
#define BN6_SUBMENU_MAIL      0x10   /* ... E-Mail */
#define BN6_SUBMENU_KEYITEM   0x14   /* ... KeyItem */
#define BN6_SUBMENU_COMM      0x18   /* ... Comm */
#define BN6_SUBMENU_SAVE      0x1C   /* ... Save */
#define BN6_SUBMENU_EDIT      0x20   /* ... the folder editor (bn6f sub_8133200) */
#define BN6_SUBMENU_NAVICUST  0x24   /* ... the NaviCustomizer (bn6f sub_81356D4) */
#define BN6_SUBMENU_STATE     0x01   /* the PET screen's state: its course, 0 while it is set up, then 4 open and 8 closing (the Library's and E-Mail's jump tables) */
#define BN6_SUBMENU_STEP      0x02   /* ... its step while open: the KeyItem screen's 0 fading in, 4 taking input, 8 leaving (bn6f sub_81287B4's jump table) */
#define BN6_KEYITEM_COLUMN    0x0D   /* the KeyItem screen's state: the cursor's column (0, 1) */
#define BN6_KEYITEM_COUNT     0x1E   /* ... the items listed, u16 */
#define BN6_KEYITEM_ROW       0x20   /* ... the cursor's row on the screen, u16 */
#define BN6_KEYITEM_SCROLL    0x24   /* ... the list's scroll, u16: the entry under the cursor is (scroll + row) * 2 + column */
#define BN6_KEYITEM_LIST      0x0201BF00u /* the items listed, 2 bytes an entry: the item, its count (bn6f eTextScript201BF00, sub_81289C4) */
#define BN6_EDIT_SIDE         0x03   /* the folder editor's state: the side, BN6_EDIT_PACK the pack's, 0 the folder's */
#define BN6_EDIT_PACK         0x04
#define BN6_EDIT_ROW          0x20   /* ... the cursor's row on the screen (0-6) */
#define BN6_EDIT_SCROLL       0x24   /* ... and the list's scroll: the entry under the cursor is their sum */
#define BN6_EDIT_PACK_ROW     0x2A   /* ... the pack's cursor row and its scroll (its list by chip ID, as BN6 sorts it first) */
#define BN6_EDIT_PACK_SCROLL  0x2E   /* ... the pack list's scroll: its entry under the cursor is row + scroll */
#define BN6_NCMENU_MODE       0x02   /* the NaviCustomizer's state: +2 what its cursor does, BN6_NCMENU_* (bn6f sub_81357C4's jump table) */
#define BN6_NCMENU_LIST       0x04   /* BN6_NCMENU_MODE: on the list of programs */
#define BN6_NCMENU_BOARD      0x08   /* BN6_NCMENU_MODE: on the board, nothing held */
#define BN6_NCMENU_TAKE       0x10   /* BN6_NCMENU_MODE: a program taken from the list, then BN6_NCMENU_HELD */
#define BN6_NCMENU_HELD       0x14   /* BN6_NCMENU_MODE: a program from the list held over the board */
#define BN6_NCMENU_PLACED     0x1C   /* BN6_NCMENU_MODE: a placed program's move or remove */
#define BN6_NCMENU_MOVE       0x20   /* BN6_NCMENU_MODE: a placed program taken up, then BN6_NCMENU_MOVED */
#define BN6_NCMENU_MOVED      0x24   /* BN6_NCMENU_MODE: a placed program held over the board */
#define BN6_NCMENU_ROW        0x20   /* ... the list's cursor row on the screen, u16 */
#define BN6_NCMENU_SCROLL     0x24   /* ... the list's scroll, u16: the entry under the cursor is their sum (bn6f sub_8136218) */
#define BN6_NCMENU_X          0x2A   /* ... the board's cursor, or the program held, on the 7x7 grid (BN6_NAVICUST_GRID): its column, u16 */
#define BN6_NCMENU_Y          0x2E   /* ... its row, u16 */
#define BN6_NCMENU_ENTRIES    0x0201DA80u /* the NaviCustomizer's list, 4 bytes an entry (bn6f word_201DA80): +0 its key item, BN6_PROGRAM_ITEMS + variant, or BN6_NCMENU_RUN; +2 the copies left to place */
#define BN6_NCMENU_RUN        0x14C  /* BN6_NCMENU_ENTRIES' item: RUN, the list's last */
#define BN6_LIBRARY_TAB       0x0D   /* the Library's state (bn6f HandleLibraryMenu8124B3C): the tab shown, 0 StdChip, 1 MegaChip, 2 GigaChip, 3 the other version's Navi chips (Falzar's in Gregar), 4 the P.A. Memo */
#define BN6_LIBRARY_TABS      5      /* the Library's tabs, BN6_LIBRARY_TAB 0-4 */
#define BN6_LIBRARY_COUNT     0x12   /* the Library's state: tab 0's entries, u16; each tab's block of five u16 BN6_LIBRARY_TAB_SIZE after the one before (bn6f sub_8125820) */
#define BN6_LIBRARY_ROW       0x14   /* the Library's state: tab 0's cursor row on the screen (0-6), u16 */
#define BN6_LIBRARY_SCROLL    0x18   /* the Library's state: tab 0's scroll, u16: the entry under the cursor is row + scroll */
#define BN6_LIBRARY_TAB_SIZE  0x0A   /* a tab's block in the Library's state: its count, its row, the row drawn, its scroll, the scroll drawn */
#define BN6_LIBRARY_LISTS     0x0201DC20u /* the Library's lists, tab 0's first (bn6f unk_201DC20), each tab's BN6_LIBRARY_LIST_SIZE after the one before: 4 bytes an entry, its chip at +0 (u16); StdChip's by number, 0 where never seen ("??"), the others the seen alone */
#define BN6_LIBRARY_LIST_SIZE 0x800
#define BN6_LIBRARY_PA        0x140  /* the first id of the P.A. Memo's entries, the Program Advances' records; the chips' tabs list ids 1-0x13F (bn6f sub_81258F8) */
#define BN6_MAIL_SHOWN        0x1E   /* E-Mail's state (bn6f HandleEmailMenu81279F8, a PET screen's or BN6_MODE_MAIL's): the mails its list holds, u16 */
#define BN6_MAIL_ROW          0x20   /* E-Mail's state: the cursor's row on the screen (0-3), u16 */
#define BN6_MAIL_SCROLL       0x24   /* E-Mail's state: the list's scroll, u16: the entry under the cursor is row + scroll (bn6f sub_8128318) */
#define BN6_MAIL_ENTRIES      0x02027590u /* the mails as E-Mail's list shows them, sorted (bn6f dword_2027590, sub_81283A0): BN6_MAIL_ENTRY bytes an entry, BN6_MAIL_MAX of them */
#define BN6_MAIL_ENTRY        0x20   /* a mail's entry in BN6_MAIL_ENTRIES: +0x10 its sender's script (2n), +0x14 its subject's (2n + 1), +0x1C its number as shown */
#define BN6_MAIL_ID           0x18   /* a mail's entry: its mail, u16 */
#define BN6_MAIL_MAX          128    /* the mails a list holds: BN6_MAIL_LIST's bytes, BN6_MAIL_ENTRIES' entries */

/* A chip's power in the PET (issue 835): a shown power past 1000 read as a Navi's, never as the battle computes it
 * (bn6_chips.h's BN6_CHIP_POWER_OF) */
#define BN6_NAVI_POWER        0x08010C76u /* a Navi chip's power by MegaMan's best time (r0 the chip; bn6_chips.h's
                                           * BN6_NAVI_TIMES and the rest): what the PET shows of a shown power past 1000, the
                                           * folder editor's card (Gregar 0x0811A874, bn6f 0x08119542) and the pack's Attack sort
                                           * (Gregar 0x08121D7E, bn6f sub_811FF80), never the battle (BN6_CHIP_POWER_OF) */
#define BN6_NAVI_POWER_MID    0x08010CE0u /* ... its twin with no time, the step 5 (bn6f sub_8010CE0): the card's where the
                                           * submenu's bytes are 0x18 0x1C (Gregar 0x0811A86C, its test at 0x0811A856) */
#define BN6_CARD_POWER_DRAWN  0x0811A878u /* the folder editor's card: r0 the power its digits draw (bn6f 0x08119548, after
                                           * BN6_NAVI_POWER or a power of 1000 and under as its record has it), r5 the card's
                                           * state, its +BN6_CARD_CHIP the chip; reached only by a chip whose power shows */
#define BN6_CARD_CHIP         0x0E        /* ... u16 */
#define BN6_PACK_POWER        0x08121D5Cu /* what the pack's Attack sort sorts chip r0 by (bn6f sub_811FF80), the card's own reading of a
                                           * record: r0 BN6_SORT_POWER_ODD and r1 1 where the card draws "???", r0 BN6_SORT_NO_POWER where it
                                           * draws none, else r0 the number it draws, r1 0 */

#include "bn6_navicust.h"   /* the NaviCust programs' tables and the words that name them, for a program of another game */

#endif

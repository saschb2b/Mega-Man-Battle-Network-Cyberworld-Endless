/* The second screen's state (second.c), read by its parts as they draw. */
#ifndef CW_SECOND_STATE_H
#define CW_SECOND_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "bn6.h"
#include "dive_crew_view.h"
#include "emote_palette.h"
#include "forms_screen.h"
#include "navicust.h"
#include "rom_text.h"   /* ROM_NAME */

/* The screen the player is on, as BN6's state tells it (docs/rom/pet-and-second-screen.md,
 * the second screen's contexts) */
typedef enum {
	SECOND_DARK,         /* no game: the title, the start's screens */
	SECOND_TOWN,         /* the real world */
	SECOND_NET,          /* a layer, MegaMan on its map */
	SECOND_BATTLE,       /* a battle: its Custom screen, its action */
	SECOND_PET,          /* the PET's menu */
	SECOND_FOLDERS,      /* the PET's screens: the folders' list, */
	SECOND_EDIT,         /* ... the folder editor, */
	SECOND_NAVICUST,     /* ... the NaviCustomizer, */
	SECOND_STATUS,       /* ... MegaMan's status, */
	SECOND_LIBRARY,      /* ... the Library, */
	SECOND_MAIL,         /* ... E-Mail, */
	SECOND_KEYITEM,      /* ... KeyItem, */
	SECOND_SUBCHIP,      /* ... SubChip, */
	SECOND_COMM,         /* ... Comm, */
	SECOND_SAVE,         /* ... Save */
	SECOND_SHOP,         /* a shop */
	SECOND_TRADER,       /* the Chip Trader */
	SECOND_OTHER,        /* a screen of BN6's not named here */
	SECOND_SQUARE,       /* Emotes and phrases (docs/online/square/emotes.md). */
	SECOND_FORMS,        /* the forms screen over the PET's menu (src/forms/) */
	SECOND_CONTEXTS
} SecondContext;

/* What the Custom screen's card shows: the chip under the cursor, the
 * Cross under CROSSSELECT's, Beast Out on its emblem or UNITE in its place
 * (BN5's, issue #82), ColonelSoul's chip button, the picks on OK */
typedef enum { CARD_CHIP, CARD_CROSS, CARD_BEAST, CARD_UNITE, CARD_BUTTON, CARD_PICKS } SecondCard;
#define SECOND_BUTTON_AT 8   /* ColonelSoul's button: the Custom screen's elements 8 and 9 (soulcolonel.h) */

/* What the NaviCustomizer's cursor is on: a program in the list, RUN, a
 * program on the board, one held over it; or none of them */
typedef enum { NC_NONE, NC_LIST, NC_RUN, NC_PLACED, NC_HELD } SecondNaviOn;

typedef struct {
	SecondContext context;
	int since;                    /* frames since it came */
	bool town;                    /* in the real world (else on a layer) */
	char home_next[96];           /* ... the run's next step there (issue #79) */
	char home_setup[96];          /* ... and its setup */
	char home_clock[48];          /* ... and the Net's clock, empty before a trip back (docs/world/home/) */
	char home_ways[160];          /* ... the ways lit at home, a line each (docs/world/home/second-screen.md) */
	char home_job[96];            /* ... the request held, empty none */
	char home_hour[16];           /* ... the town's hour at this visit ("Evening"), empty on a layer */
	/* a shop (issue #78): the entry under its cursor, what the run holds of it */
	int sh_kind, sh_id, sh_code, sh_currency;
	int sh_variant;               /* ... a program's: the variant of its colour */
	char sh_name[ROM_NAME];       /* ... a program's or an item's name */
	int sh_folder, sh_pack;       /* ... a chip's copies in the folder and the pack */
	int sh_held, sh_placed;       /* ... a program's copies and those on the board; an item's count */
	NaviShape sh_shape;
	int trader;                   /* a trader's kind (TraderKind), -1 none */
	int pack_chips;               /* ... the chips in the pack */
	/* MegaMan's status (issue #77): his max HP and its base, the programs on the board */
	int st_max_hp, st_base_hp;
	char st_programs[512];
	/* the PET screen set up (BN6_SUBMENU_STATE): the Library's and E-Mail's
	 * panels draw from its state once it is, their body empty before */
	bool pet_ready;
	/* the Library (issue #83): the chip under its cursor, 0 none (a P.A.,
	 * or a tab with none); a StdChip number never seen ("??"); the chip's
	 * copies in the folder and the pack, in any code */
	int lib_chip;
	bool lib_unseen;
	int lib_folder, lib_pack;
	/* the forms screen (issue #774): the run's forms as it holds them, the five
	 * as chosen so far, and the Cross (an index into them) or the Soul under
	 * its cursor, -1 none */
	FormsRun forms;
	int forms_cross, forms_soul;
	/* E-Mail (issue #83): the mail under the cursor, or open (-1 none): its
	 * sender and subject as the list writes them, its sender's face
	 * (FACE_NONE none); the list's mails and those unread */
	int mail_id;
	char mail_from[16], mail_subject[24];
	int mail_face;
	int mail_shown, mail_unread;
	int hp, max_hp;
	unsigned zenny, bugfrags;
	char layer[16];               /* the run's layer as the map's label names it, empty in the real world */
	char area[32];                /* the place's name */
	/* the folders and the editor (issue #75) */
	uint16_t folder[BN6_FOLDER_ENTRIES];   /* chip | code << 9 */
	bool pack_side;               /* the editor on the pack's side */
	int entry;                    /* the folder's entry under the cursor; -1 none */
	int pack_entry;               /* ... the pack's, in its list by chip ID; -1 none */
	int mega_level, giga_level;   /* the Megas and Gigas a folder may hold */
	int reg, tag[2];              /* the Regular chip's and the TagChips' entries; -1 none */
	uint16_t pack[64];            /* the pack's chips (chip | code << 9) ... */
	uint8_t pack_count[64];       /* ... their copies */
	int npack;
	/* a battle (issue #74): its Custom screen, MegaMan's hand, the enemies */
	bool custom;                  /* the Custom screen open */
	SecondCard card;              /* ... the card it shows */
	uint16_t hand[10];            /* ... its chips (chip | code << 9) */
	int nhand;
	int cursor;                   /* ... the slot under its cursor (a chip's card) */
	int cross_under;              /* ... CROSSSELECT's Cross under its cursor (navi 1-5) */
	int picks[5], npicks;         /* ... the slots picked, in order */
	uint16_t queue[BN6_HAND_MAX], queue_power[BN6_HAND_MAX], queue_bonus[BN6_HAND_MAX];   /* the chips held after OK */
	int nqueue, queue_at;         /* ... and the one up next */
	int unite_soul;               /* ... UNITE where the emblem stands (BN6_SOUL_SLOT): the Soul the last pick lights (BN5's 7-12), 0 none */
	bool unite_chaos;             /* ... its Chaos Unison */
	int unite_state;              /* ... 0 lit, 1 grey, 2 chosen (BN6_ELEMENT_STATE) */
	int form;                     /* MegaMan's Cross or Beast Out (BN6_BATTLE_FORM) */
	int soul, soul_turns;         /* ... the Soul he is united with (BN5's 7-12; souls.h), 0 none, and its turns left */
	bool soul_chaos;              /* ... its Chaos Unison */
	uint16_t soul_chip;           /* ... ColonelSoul's: the chip his button holds, 0 none */
	int beast_turns;              /* ... the EmotionCounter */
	bool beast;                   /* ... Beast Out his (BN6_FLAG_BEAST_OUT) */
	bool synchro;                 /* ... Full Synchro */
	int guardian;                 /* the guardian fought (navi), 0 none */
	const char *tip;              /* ... what MegaMan knows of him, chat boxes; NULL none */
	struct { uint16_t name; int hp, max_hp, element; } foe[8];
	int nfoes;
	/* the NaviCustomizer (issue #76) */
	SecondNaviOn nc_on;           /* what its cursor is on */
	int nc_variant;               /* ... the program (program * 4 + its colour's variant), 0 none */
	char nc_name[ROM_NAME];       /* ... its name */
	int nc_copies;                /* ... in the list: the copies left to place */
	bool nc_fits;                 /* ... it fits the board's free cells as they stand */
	bool nc_turns;                /* ... L and R turn it (its colour's Spin) */
	NaviShape nc_shape;           /* ... its shape as the PET has it */
	char nc_bug[128];             /* why RUN would bug as the board stands, "" for none */
	struct { char name[ROM_NAME]; int color; } nc_board[8];   /* on RUN: the programs on the board */
	int nc_nboard;
	/* the Net Square (issue #178): the button lit, the favourites, whom an aimed emote goes to */
	PaletteView palette;
	/* a dive's crew on the map's panel (issue #729): its rows as the top screen's plates write them, each one's link's bars (0 none) */
	CrewRow crew[ONLINE_PARTY_MOST];
	uint8_t crew_link[ONLINE_PARTY_MOST];
	int ncrew;
} SecondState;

extern SecondState S2;

#endif

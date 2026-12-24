/* The layers' service and choice scripts, in the game's text language. */
#ifndef CW_SCRIPTS_H
#define CW_SCRIPTS_H

#include <stdbool.h>

#include "rom_text.h"   /* ROM_NAME */
#include "text.h"

/* The ScrtData key item: three open the Secret Area's gate. */
#define SCRIPTS_SECRET_DATA 0x31
/* HPMemory, and how many a beaten guardian leaves */
#define SCRIPTS_HP_MEMORY 0x70
#define SCRIPTS_REG_UP1   0x72   /* RegUP1-3: +1, +2, +3 MB of Reg memory (bn6f sub_803CFB0: 4 + RegUP1 + 2 RegUP2 + 3 RegUP3, at most 99) */
#define SCRIPTS_TAG_CHIP  0x0B   /* the TagChip system's key item (issue #51) */
#define SCRIPTS_COLOR_DATA 0x4D  /* ColrData, the run's own key item: a rare find of colours for MegaMan (looks_routes.h) */
#define SCRIPTS_BOSS_HP_MEMORIES 5
#define SCRIPTS_EXP_MEMORY 0x71   /* ExpMemry, the NaviCust's board: 4x4, 5x4, 5x5 */

/* The chat box's version marks ([RV] [BX] [EX] [SP] [FZ], codes 0x40-0x44)
 * drawn as their two letters in the font's own capitals, in the core's
 * ROM copy: its marks are two letters stacked in one cell, which read as
 * a kanji ("ProtoMn" and one came out of a Mystery Data). */
void chat_marks_install(void);

/* A Red Data crystal's own archive. Its choice runs from script zero. */
uint32_t red_data_words(int chip, int code, int taken, int trap, bool trapped);

/* Where a heal's amount lies in its archive's script bytes (TextArchive's
 * buf; -1 none, a heal to full): ts_start_heal's two bytes and the HP said,
 * HEAL_GOT_LEN characters, so the amount can be set again in place once
 * the game's RAM holds MegaMan's max HP (a CONTINUE builds the layer before
 * its state loads: layer_objs_heal_again). */
#define HEAL_GOT_LEN 7   /* "9999HP!" */
typedef struct { int amount_at, got_at; } HealSpot;

/* Service NPCs on the game's own commands: a recovery Mr. Prog heals
 * (`variant` picks his words) once on his layer, `amount` HP (0: to full),
 * then says his patch is spent; `amount` < 0, the Heals helper's: to full,
 * as often as asked (issue #71). `told_flag` marks it given; while
 * `full_flag` is set (MegaMan at full HP) he keeps it. He asks before the
 * layer's one patch; with `vow` (a request's vow held, jobs.h) MegaMan
 * asks instead, the patch on Yes, starting on No; where `amount` > 0 lies
 * into `spot` (NULL none). (Chip Traders speak the game's own lines, see
 * trader.h.) */
int ta_heal(TextArchive *t, int variant, int told_flag, int full_flag, int amount, bool vow, HealSpot *spot);
/* ... `amount` (1-9999) as the patch's bytes: ts_start_heal's two into `a`,
 * the HP said into `got` ("70HP!" and spaces), as ta_heal writes them at
 * its HealSpot. */
void ta_heal_bytes(int amount, uint8_t a[2], uint8_t got[HEAL_GOT_LEN]);
/* ... given and said in a box of its own, into the script under way (the
 * box opened with it); where both lie. */
HealSpot ta_heal_given(TextArchive *t, int amount);
/* A choice's two event flags: `flag`, set on Yes (the director acts on
 * it), and `told`, set by its first talk on the layer as the question
 * comes, after which a talk there is a box and the question, as the Net
 * Dealer's is a line and his list: kai13 sat through ProtoMan's terms and
 * a flame's whole price again after a No (session 78). layer_objs.h's
 * LAYER_TOLD_BASE; `told` -1: every talk whole. */
typedef struct { int flag, told; } ScriptsChoice;
/* A bystander's news (docs/game/meta/what-megaman-knows.md). Set `flag`
 * as it is said, then go on to script `next` (either -1 for none). */
int ta_say_flag(TextArchive *t, int face, const char *s, int flag, int next);
/* The greeting's last flag opens the PET's challenge. Only accepting
 * on that screen sets c.flag. */
int ta_duel(TextArchive *t, ScriptsChoice c, int face, const char *terms);
/* A shopkeeper with `face`: `greeting` (ta_talk's boxes), then shop
 * `shop`'s screen; with `again` and a flag, the greeting the first time
 * (the flag set) and `again` after; `sold_out` instead of both, and no
 * screen, once nothing is left to buy. */
int ta_shop(TextArchive *t, int shop, int face, const char *greeting, const char *again, const char *sold_out, int told_flag);
/* The NaviCust vendor's (vendor_words.c): his greeting, which names the
 * programs MegaMan used in earlier runs that lead his list (`names`, `n` of
 * them, two at most), then the list; where MegaMan has a program he can
 * compress (LAYER_WORKSHOP_FLAG), a choice of the list or his workbench,
 * and on the layer again that choice alone. */
int ta_vendor(TextArchive *t, char names[][16], int n);
/* A counter: `greeting`, then shop `shop`'s screen; while event flag
 * `closed_flag` is set (-1 never), `closed` instead and no screen (home's
 * one order a visit); `sold_out` instead, and no screen, once nothing is
 * left to buy. */
int ta_counter(TextArchive *t, int shop, int face, const char *greeting, int closed_flag, const char *closed, const char *sold_out);
/* On to script `gone` where shop `shop` has nothing left to buy
 * (ts_check_shop_stock): before a shop's screen, which opens on an empty
 * list otherwise (issue #929) */
void ta_shop_stocked(TextArchive *t, int shop, int gone);
/* BN6's shop `shop` opened, after the wait its shopkeepers' scripts make
 * (ts_wait, ts_start_shop): a counter's script's last step */
void ta_shop_open(TextArchive *t, int shop);

/* MegaMan's read of the Undernet's detour at a layer's fork, a talk's boxes
 * (the ROUTE panel's, docs/game/ways-on.md) */
const char *undernet_way_words(bool deeper, bool server);
/* Choices: Yes sets event flag `flag`, which the director acts on (a
 * challenge's, ta_challenge, below). The gate first wants three ScrtData. */
int ta_secret_gate(TextArchive *t, int flag);
/* Plays song `song` (0x63, BN6's no song, stops the music;
 * SCRIPTS_AREA_MUSIC the map's own) without opening the chat box. */
#define SCRIPTS_AREA_MUSIC -1
int ta_music(TextArchive *t, int song);
/* Plays sound `sound` (BN6's ts_sound_play00), and fades the music out
 * over `sixteenths` sixteen-frame steps, without opening the chat box. */
int ta_sound(TextArchive *t, int sound);
int ta_music_fade(TextArchive *t, int sixteenths);
/* What a Guardian Data adds for the NaviCust (docs/game/navicust.md): an
 * ExpMemry, then a draft of `n` programs (give ids and colours) or none
 * for `skip_frags` BugFrags; `teach` marks the run's first draft. */
typedef struct {
	int expmemry;         /* the board it grows to: 0 none, 1 5x4, 2 5x5 */
	int n;
	uint8_t program[3], color[3];
	uint8_t held[3];      /* how many of program k MegaMan holds, any colour (navicust_held) */
	int skip_frags;
	bool teach;
} ScriptsDraft;

/* What a guardian's Guardian Data gives (ta_guardian_reward). */
typedef struct {
	const char *name;        /* the navi */
	const char *cross;       /* the Cross it gives, said in BN6's "MegaMan got:" box beside his chip; NULL for none */
	const char *power;       /* a power's words before the items (a Cross kept, a Soul, the Nest's call, a super boss's), ta_talk's boxes; NULL for none */
	int chip, code;          /* his navi chip, 0 for none; its code A=0 .. *=26 */
	const char *chip_name;
	int ds_chip, ds_code;   /* his DS chip, a dark win's instead (xguardian_ds_chip), 0 where he has none */
	const char *ds_name;
	bool last;               /* the run's last guardian: only what carries over */
	bool heal_at_home;       /* after an act, the full heal waits for Lan's HP */
	int taken_flag;          /* event flag set on every branch of the draft */
	int shown_flag;          /* event flag cleared as it is checked, its crystal gone with it; 0 none */
	int hp_memories;         /* HPMemory through the game's own item, +20 max HP each */
	const ScriptsDraft *draft;   /* the NaviCust's draft, NULL for none */
	const char *head;        /* its first line, NULL for "MegaMan downloaded NAME's Guardian Data!" (a super boss's own) */
} ScriptsReward;

/* A guardian's Guardian Data, checked: his power's words, then his Cross,
 * the HPMemory, his navi chip and an ExpMemry, two a box,
 * the NaviCust's draft, then the taken flag, and
 * last the way on. The run's last guardian gives only what carries over:
 * his chip, for the Library. */
int ta_guardian_reward(TextArchive *t, const ScriptsReward *r);
/* A flame of darkness holding a DarkChip BN5's rule plays (docs/game/meta/darkchips.md,
 * DarkChips): MegaMan names it, what it does (`does`, pages apart by '|',
 * "" or NULL none: DarkPlus's, DarkInvs's), when it comes (BN5's
 * worried rule) and its price, all of it where `says` is DARK_FLAME_FIRST;
 * then asks, starting on No; Yes sets event flag `flag`, which it leaves
 * by. DARK_FLAME_LATE is a chip with no price that waits for a DarkChip
 * (BlakWing, DjangoDS), and he says that. */
enum { DARK_FLAME_AGAIN, DARK_FLAME_FIRST, DARK_FLAME_LATE };
int ta_dark_flame(TextArchive *t, ScriptsChoice c, const char *chip, const char *does, int says);
/* A flame of darkness holding one BN6's own rule plays (docs/game/meta/bn6-darkchips.md): its
 * DarkChip, its base chip BN6 plays it as without a BugFrag, what its dark
 * power does in MegaMan's words, and whether he says all of its price (a
 * profile's first). */
typedef struct {
	const char *chip, *base, *does;
	bool first;
} ScriptsDark6;
/* MegaMan names it, the BugFrag a use burns, the NaviCust's bug for the
 * battle, the base chip, the max HP (all of it the `first` time, the rule
 * after), then asks, starting on Yes; Yes sets event flag `flag`, which it
 * leaves by. */
int ta_dark_flame6(TextArchive *t, ScriptsChoice c, const ScriptsDark6 *d);
/* BN6's own words on DarkChips, a post of its BBS run from the player's
 * ROM (docs/rom/), said by a bystander with `face` on a flame's
 * layer after two boxes of his own on the flame he saw; -1 where the
 * ROM's text is not as expected. */
int ta_dark_rumor(TextArchive *t, int face);
/* A gate sealed with `navi`'s code: while `beaten` (his deletions as a
 * guardian, any runs) is short of `needed`, its words say so (flag -1:
 * no choice); else it asks for his SP, flag set on Yes, and says the gate
 * is quiet once it has been. */
int ta_navi_gate(TextArchive *t, ScriptsChoice c, const char *navi, int beaten, int needed);
/* A lock of issue #45. BN6's Security Cube asking a P-Code: once a navi of
 * the layer has told it (flag `told`), A opens it (clears flag `present`);
 * else MegaMan says to ask around. A toll, BN6's cyberbarrier (BN5's
 * Security Cube where `cube`): `price` zenny to pass, asked, and paid, it
 * opens. And the navi who tells the P-Code (sets `told`). */
int ta_cube_pcode(TextArchive *t, int present, int told, const char *code);
int ta_cube_toll(TextArchive *t, int present, int price, bool cube);
int ta_pcode_teller(TextArchive *t, int face, const char *code, int told);
/* The Undernet's doors (issue #47): a skull door opens for the WWW-ID held
 * (key item `id`); a number door asks how many braziers burn on the layer,
 * `answer`, as a choice of three (`seed` orders them), and a wrong answer
 * seals it for the layer (flag `sealed`). */
int ta_cube_skull(TextArchive *t, int present, int id);
int ta_cube_number(TextArchive *t, int present, int sealed, int answer, unsigned seed);
/* A Navi gate's win: his SP chip. */
int ta_gate_reward(TextArchive *t, const char *navi, int chip, const char *chip_name, int code);
/* A collector's vault (docs/game/meta/phase-two.md, gates): its three chips (`code`
 * A=0 .. *=26), named; the pick's screen shows the rest (reward_pick.h).
 * A Server's: a NaviCust program beside them, its number and colour (0 none). */
typedef struct {
	int chip[3], code[3];
	char name[3][ROM_NAME];
	int program, color;
} ScriptsVault;
/* A glass capsule. Level 0 is the collector's vault, 1 Chip Order,
 * 2 the official vault. The native receipt sets `flag` and retires it. */
int ta_vault(TextArchive *t, int flag, int level, const ScriptsVault *v);
/* A Server's challenge (docs/game/core-loop.md, Phase 2): its signal and
 * what it holds, `v`, then Yes sets `c.flag` (cleared again where
 * MegaMan ran from the battle: the signal stands, and asks again). Once
 * `won_flag` is set (the director sets it as the battle is won), its talk
 * is the pick, `pick` (ta_server_pick). */
int ta_challenge(TextArchive *t, ScriptsChoice c, int won_flag, int pick, const ScriptsVault *v, const char *navi);
/* A won challenge's own reward: its three chips and its program, one to
 * take (event flag `taken_flag` set as it is, after which the signal is quiet; B leaves
 * them, for the Server's talk to open again). */
int ta_server_pick(TextArchive *t, int taken_flag, const ScriptsVault *v);
/* A Glitch layer's copy deleted (docs/game/glitch-layer.md): the glitch
 * settled, its three chips, one to take (`taken_flag` set as it is; B
 * leaves them, for the copy's talk to open again). */
int ta_copy_pick(TextArchive *t, int taken_flag, const ScriptsVault *v);
/* A tournament's Mr.Prog (tourney_words.c; docs/game/tournament.md): a box
 * of welcome, then `asked` set, the director's cue for his terms and the
 * question; once it is over, his word on its champion (`won` set) or on
 * the one who fell (`lost`). */
int ta_tourney(TextArchive *t, int asked, int won, int lost);
/* ... and one of the two Navis who came to watch, `k` 1 or 2, with face
 * `face`: a line while it is on, another once it is won or lost */
int ta_tourney_fan(TextArchive *t, int k, int face, int won, int lost);
/* ... and its projector, checked: MegaMan's word and `study` set, the
 * director's cue for BN4's bracket; switched off once the tournament is
 * entered (`entered` set) */
int ta_tourney_projector(TextArchive *t, int study, int entered);
/* SciLab Link Relay's Mr.Prog (relay_words.c; docs/game/real-op.md): a box
 * of welcome then `asked` set, the director's cue for Dad's call, terms
 * and the question; once won without taking (`won`), re-opens the pick;
 * once taken (`taken`) or lost (`lost`), a closing line. */
int ta_relay(TextArchive *t, int asked, int won, int taken, int lost);
/* The exit pad that leads to the run's Glitch layer too, checked with A,
 * and the copy at that layer's heart (glitch_words.c): what MegaMan
 * senses, what the copy's data holds (`v`, its three chips named), the
 * question, Yes setting `flag`; once `won_flag` is set the copy's talk is
 * its pick, `pick`, once `taken_flag` a quiet line; `met` the copy met in
 * an earlier run. */
int ta_glitch_pad(TextArchive *t);
int ta_copy(TextArchive *t, ScriptsChoice c, int won_flag, int taken_flag, int pick, const ScriptsVault *v, bool met);
/* What a dark layer's item panel held (docs/game/liberation/): a chip, its
 * code (0-25, 26 '*'), or zenny, given as BN6 gives them and said */
int ta_lib_find_chip(TextArchive *t, int chip, const char *chip_name, int code);
int ta_lib_find_zenny(TextArchive *t, int zenny);
/* A dark layer's par prize, its Darkloid deleted (docs/game/liberation/):
 * BN5's tiers, a chip two under par or at par, zenny over it, given as
 * BN6 gives them; its words before it MegaMan's tally of the phases */
int ta_lib_prize(TextArchive *t, int chip, const char *chip_name, int code);
int ta_lib_prize_zenny(TextArchive *t, int zenny);
/* What Dr. Hikari's dive support Mr. Prog offers on the run's first layer
 * (ta_gift). */
#define GIFT_MORE 2   /* the archive's pack's chips past the first (ARCHIVE_PACK_MOST - 1) */
typedef struct {
	int flag;                /* event flag: taken */
	bool comfort;            /* after a run lost early: an HPMemory more first */
	bool brief;              /* a returning player: one page, not three */
	bool head_start;         /* the head-start helper's two HPMemory first */
	int chip, code, hp;      /* chip, code A=0 .. *=26, number of HPMemory */
	const char *chip_name;
	/* the chip archive's pack (docs/game/meta/archive.md): the chip above
	 * may be from support. Extras always come from the archive */
	bool archive;
	int more, more_chip[GIFT_MORE], more_code[GIFT_MORE];
	const char *more_name[GIFT_MORE];
	int program, color;      /* the NaviCust program, named by the game */
} ScriptsGift;

/* The introduction is shared. Each offer has its own three grants. */
int ta_gift(TextArchive *t, const ScriptsGift *g, const ScriptsGift *again);

#endif

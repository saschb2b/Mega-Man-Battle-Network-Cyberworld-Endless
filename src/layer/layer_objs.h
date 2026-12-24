/* A generated layer's objects in its game map: the exit pad, Mystery Data,
 * talkers, services, shops and the choices the director acts on. */
#ifndef CW_LAYER_OBJS_H
#define CW_LAYER_OBJS_H

#include <stdbool.h>
#include <stdint.h>

#include "guardian_objs.h"
#include "mapslot.h"
#include "net.h"
#include "npc.h"      /* NpcLooks */
#include "scripts.h"
#include "shop.h"
#include "tourney_objs.h"
#include "train_stop.h"

/* A Navi gate's code: its Navi deleted this many times as a guardian, in
 * any runs (rivals.sav). */
#define GATE_CODE 2
/* Event flags the layer's choices set (Yes), one per choice. */
#define LAYER_FLAG_BASE 0x1440
/* The crossing's two data take slots 0 and 1. Its wires use the far
 * end of the same layer-local range. */
#define RADIO_CUT_FLAG (MAPSLOT_MD_FLAG + 48)
#define RADIO_RELAY_FLAG (MAPSLOT_MD_FLAG + 51)
#define RADIO_GATE_FLAG (MAPSLOT_MD_FLAG + 53)
#define SPR_SERVER 0x9B
#define SPR_PROG_BLUE 93
#define LAYER_MAX_CHOICES 8
/* A choice that is no object's: the whisper of a starting folder said
 * (LayerObjs.folder_told; the director keeps it as heard) */
#define CHOICE_WHISPER OBJ_KINDS
#define CHOICE_RED_TRAP (OBJ_KINDS + 1)
/* A choice's words said on the layer (LAYER_TOLD_BASE + its index), and
 * the flame of darkness's: a later talk is a box and the question
 * (ScriptsChoice; session 78). Past the Net Square's flags (0x1480-0x14D0,
 * its own RAM, thrown away on the way home), cleared as a layer begins. */
#define LAYER_TOLD_BASE  0x14D1
#define LAYER_TOLD_FLAME (LAYER_TOLD_BASE + LAYER_MAX_CHOICES)
/* The first layer's gift was chosen. */
#define LAYER_GIFT_FLAG 0x144D
/* L has told where they are on this layer, so its next L says the rest
 * (a CONTINUE clears it: L starts over there). */
#define LAYER_TOLD_FLAG 0x144E
/* The Net Dealer has said his words on this layer (a later talk is a line
 * and the list). */
#define LAYER_DEALER_TOLD_FLAG 0x144F
/* ... and the NaviCust vendor his, and a Recovery Mr. Prog. */
#define LAYER_VENDOR_TOLD_FLAG 0x1450
#define LAYER_HEAL_TOLD_FLAG   0x1451
/* MegaMan has a program the NaviCust vendor can compress (the director
 * keeps it on the vendor's layer: workshop.c): his talk offers it. */
#define LAYER_WORKSHOP_FLAG    0x14FF
/* The layer's vault gave its chip (docs/game/meta/phase-two.md, gates). */
#define LAYER_VAULT_FLAG       0x1453
/* The layer's official gate gave its chip (docs/game/rival.md). */
#define LAYER_OFFICIAL_FLAG    0x1455
/* ... and Chaud's clearance reaches its level: it opens (the director sets
 * it as the layer begins, and as a duel on it is won). */
#define LAYER_CLEARED_FLAG     0x1456
/* Chaud's call on a duel layer was made (a CONTINUE does not make it
 * again). */
#define LAYER_DUEL_CALLED_FLAG 0x1457
/* (0x1458-0x145F: the obstacles' and cubes' present flags, issue #42) */
/* MegaMan's HP is full (the director keeps it on a layer's map, each
 * frame): a Recovery Mr. Prog keeps his patch (session 75). */
#define LAYER_HP_FULL_FLAG     0x1464
/* MegaMan's HPMemory is at BN6's cap (BN6_HP_MEMORY_LIMIT; the director
 * keeps it each frame): Guardian Data skips its HPMemory
 * (issue 967). The act's full heal comes at home. */
#define LAYER_HP_CAPPED_FLAG   0x14DF
/* A navi of the layer has told its security cube's P-Code (issue #45). */
#define LAYER_PCODE_FLAG       0x1465
/* A number door of the layer was answered wrong, and sealed (issue #47). */
#define LAYER_NUMBER_SEALED_FLAG 0x1466
/* The layer's flame of darkness gave its DarkChip, and left (docs/game/meta/darkchips.md,
 * DarkChips). (0x1467-0x1469 now hold the kind of reward pick,
 * reward_pick.h.) */
#define LAYER_DARK_TAKEN_FLAG  0x146D
/* The layer's Server was beaten: its talk opens its pick of three (the
 * director sets it as the battle is won), and the pick gave its chip
 * (docs/game/core-loop.md, Phase 2). */
#define LAYER_SERVER_WON_FLAG   0x147E
#define LAYER_SERVER_TAKEN_FLAG 0x147F
/* net_services.c excludes Servers on duel layers. Their two layer-local
 * flags record the rival's entrance, towards the left or the right. */
#define LAYER_RIVAL_LEFT_FLAG   LAYER_SERVER_WON_FLAG
#define LAYER_RIVAL_RIGHT_FLAG  LAYER_SERVER_TAKEN_FLAG
/* A Glitch layer's copy was deleted: its talk opens its pick of three,
 * and the pick gave its chip (docs/game/glitch-layer.md). */
#define LAYER_COPY_WON_FLAG     0x147A
#define LAYER_COPY_TAKEN_FLAG   0x147B
/* Never on a Glitch layer. The first flag times the copy's playback
 * and takes the answer on a normal layer. The second follows the
 * speaker there and in Bass's scenes at the gate and the stone. */
#define LAYER_ECHO_FLAG         LAYER_COPY_WON_FLAG
#define LAYER_ECHO_FACE_FLAG    LAYER_COPY_TAKEN_FLAG
/* ... and the third the voice that says his words once he is home
 * (AsterLand's too: ORDER_NONE_FLAG, which is kept there as one comes in) */
#define LAYER_VOICE_FACE_FLAG   0x14F4
/* A tournament on the layer (docs/game/tournament.md): entered at its
 * Mr.Prog (the checkpoint taken then keeps it: a CONTINUE comes back into
 * it, round 1 again), and over, won or lost: one try. Cleared as a layer
 * begins. (0x14DF is the HPMemory cap's, above.) */
#define LAYER_TOURNEY_IN_FLAG   0x14E0
#define LAYER_TOURNEY_WON_FLAG  0x14E1
#define LAYER_TOURNEY_LOST_FLAG 0x14E2
/* A Navi cornered on the way down (docs/game/last-one-back.md): the two
 * viruses beaten, and GutsMan's chip taken. One friend is on duty on a
 * layer, so the other four's jobs (docs/game/friend-duties/) end on the
 * same two: it went well with their thanks still to come, and nothing more
 * for MegaMan here. Of the four before them two are the job's own, and
 * two say that he left the thanks with them and that it fell short. All
 * six cleared as a layer begins. */
#define LAYER_DUTY_FLAG         0x14E4   /* 0x14E4 and 0x14E5 */
#define LAYER_DUTY_FLAGS        4        /* ... with the next two */
#define LAYER_DUTY_KEPT_FLAG    0x14E6
#define LAYER_DUTY_SHORT_FLAG   0x14E7
#define LAYER_RESCUE_WON_FLAG   0x14E8
#define LAYER_RESCUE_PAID_FLAG  0x14E9
/* SciLab's Link Relay on the layer (docs/game/real-op.md): entered, won,
 * lost, and prize taken (cleared as a layer begins); RELAY_RANK_FLAG is
 * run-wide (2 bits at 0x14F9..0x14FA: Protocols 1-3, never cleared per
 * layer). */
#define LAYER_RELAY_IN_FLAG     0x14F5
#define LAYER_RELAY_WON_FLAG    0x14F6
#define LAYER_RELAY_LOST_FLAG   0x14F7
#define LAYER_RELAY_TAKEN_FLAG  0x14F8
#define RELAY_RANK_FLAG         0x14F9
/* A Glitch warp's looks: the portal's three currents, the second its
 * own, the others it glitches into (docs/game/glitch-layer.md) */
#define GLITCH_LOOKS 3

typedef struct {
	int start_x, start_y;      /* world position of the warp in */
	int exit_x, exit_y;        /* the exit (or return) pad */
	enum { LINK_ORIGINAL, LINK_NET, LINK_HOME } exit_link;
	uint32_t archive;          /* the layer's text archive */
	GuardianStage guardian;    /* the layer's guardian and its sequence */
	int nchoices;
	struct { int type, flag; } choice[LAYER_MAX_CHOICES];   /* type: OBJ_* */
	int challenge_reward;      /* the script a won challenge runs, -1 for none */
	int radio_gate;
	struct { int id, code, prize; } radio[3];   /* chip on this signal, and the script that gives the other two */
	int copy_reward;           /* ... and a Glitch layer's copy deleted, its pick, -1 for none */
	NpcLooks glitch_warp;      /* the layer's Glitch warp, or a Glitch layer's copy, its look changed through these (npc_talker_looks), jump_at 0 none */
	uint8_t glitch_looks;      /* ... the looks whose sprites the map loads, a bit each */
	uint8_t look_list[GLITCH_LOOKS], look_sprite[GLITCH_LOOKS], look_anim[GLITCH_LOOKS];   /* ... each look: its sprite's list and number, the way it faces (npc_sprite_stand's anim; the warp's pads, the copy's forms' bodies) */
	int fragment_found;        /* what MegaMan says when the layer's ScrtData is picked up, -1 for none */
	int spin_found;            /* ... and the run's Spin (docs/game/meta/), -1 for none */
	int spin_colour;           /* its colour (1-6), 0 for none on this layer */
	int look_palette;          /* the run's rare find of colours in a Mystery Data here (looks_routes.h), -1 none */
	int script_of[OBJ_KINDS];   /* each kind's first talker's script, -1 none (for --talk) */
	int rival_x, rival_y, rival_z;  /* the duel platform, at its own height */
	int vault_count;              /* the collector's Library count as the layer opened */
	int gate_navi, gate_reward;    /* the Navi gate's Navi and the script his SP chip is given by, -1 none */
	int trader_kind;           /* the layer's trader's script in the game's trader archive (TraderKind), -1 none (for --talk) */
	int dark_flame;            /* the flame of darkness's script, -1 none (for --talk) */
	int dark_flame_obj;        /* ... and the layer object it stands in place of, -1 none */
	int whisper;               /* the second bystander's rumor (rumor_lines.c), its script, -1 none (for --talk) */
	int folder_told;           /* ... the starting folder it tells how to open (FOLDER_*), 0 none: heard once said */
	ShopItem dealer[SHOP_MAX_ITEMS], programs[SHOP_MAX_ITEMS];   /* the shops' stock */
	int ndealer, nprograms;
	int red_trap_flag;         /* set only if the viruses got out, 0 on a layer without Red Data */
	int nmd;                   /* the Mystery Data placed, each one's MYSTERY_* colour and layer.obj index (its flag MAPSLOT_MD_FLAG + its index) */
	uint8_t md_colour[16], md_obj[16];
	uint32_t md_find[16];      /* ... and what each holds: its content's kind << 16 | its value (a chip's id, zenny), for the run's counts */
	uint8_t md_rich[16][8];    /* ... and an HPMemory's in its place at BN6's cap, the game's content (a chip three tiers up; 0s for the rest) */
	uint8_t md_green[16][8];   /* ... and a green one's own content, in whose place Millions on the board has md_zenny zenny (director_programs.c) */
	uint16_t md_zenny[16];     /* ... 0 for the rest */
	int16_t md_x[16], md_y[16], md_z[16];   /* ... and where each stands in world units (the shared dive's shimmer, dive_traces.c) */
	int lib_prize[4];          /* a dark layer's prizes by its par (docs/game/liberation/): two under and at par a chip, over zenny, then the chip a dark
	                            * win over the Darkloid gives in place of either (LIB_PRIZE_DARK); their scripts, -1 none */
	int lib_loot[6];           /* ... its board's chips found in item panels (liberation_board.h's LIB_LOOT, by their loot index), -1 none */
	int lib_zenny;             /* ... and its zenny found (lib_zenny's), -1 none */
	int lib_bonus[4];          /* ... the chips its BonusPanels give (LIB_BONUS_CHIPS, the item panels' band), -1 none */
	uint32_t lib_anim[16];     /* ... each unit's and teammate's animation byte (npc_live; liberation_state.h's LIB_OBJS), 0 none */
	uint32_t lib_body[16];     /* ... and its script's sprite number (a team picked on arrival dresses its Navis there), 0 none */
	uint32_t heal_amount_at, heal_got_at;   /* the Recovery Mr.Prog's half patch in the archive: its amount, the HP said (HealSpot's), 0 none */
} LayerObjs;

/* layer_pad.c: a layer's list-7 ring, blue only on the way home. */
int layer_pad_sprite(LayerObjs *out, bool home);
/* (glitch_objs.c) The Glitch warp's looks, its three currents; a Glitch layer's
 * copy's, its forms' bodies (`n` of `forms`, the first's sprite loaded now);
 * ... the others' loaded once the layer's props took theirs */
void glitch_warp_looks(LayerObjs *out, int pad);
void glitch_copy_looks(NpcList *npcs, LayerObjs *out, const int *forms, int n);
void glitch_copy_looks_more(NpcList *npcs, LayerObjs *out);

/* (lib_prizes.c) A dark layer's prizes by its par, and the chips and zenny
 * its board's item panels hold: their scripts into `out` (docs/game/liberation/) */
void crosstalk_prizes(LayerObjs *out, TextArchive *text);
void crosstalk_terminals(NpcList *npcs, const LayerObjs *out);
void lib_prizes_install(LayerObjs *out, TextArchive *text);
/* ... the chip of par tier `tier` (0 two under par, 1 at par: the act's
 * Darkloid's own SP and V1 where the registry holds his chips, else a
 * Server's prize and a tier lower) at `depth` from the layer's seed, its
 * code (0-25, 26 '*'); over par is zenny, liberation_board.h's lib_par_zenny */
int lib_prize_chip(int tier, int depth, int *code);
/* ... the chip of tier `tier` BN5's Darkloid of AI `ai` pays as his
 * own (bn5.h BN5_NAVI_SHADEMAN on: his SP, then his V1, and his DS as
 * LIB_PRIZE_DARK), 0 where none plays */
#define LIB_PRIZE_DARK 3
int lib_darkloid_prize(int ai, int tier);

/* (layer_whisper.c) A choice of `type` that is a line heard, not a Yes
 * (the act's guardian named, a starting folder told): its flag, cleared,
 * which the director watches. */
int layer_heard_flag(LayerObjs *out, int type);
/* A layer's Red Data offer, if it has a spare green data. Zero chip
 * where there is no offer. Both the prize and the risk survive CONTINUE. */
typedef struct {
	int chip, slot;          /* the prize and the green data it replaces (-1 until found) */
	char code;
	bool trapped, replaces_chip;
} RedData;
RedData loot_red_data(void);
/* Consider a regular find after protected rewards have been assigned.
 * Prefer an ordinary chip to replacing zenny or BugFrags. */
void red_data_consider(RedData *red, const NetObj *o, int slot, bool chip);
/* One plain green crystal can turn red after the protected prizes have
 * their places. Keep its NPC slot, data index and taken flag. */
void layer_red_data(LayerObjs *out, MysteryData *md, NpcList *npcs, const int *slots);
/* ... the second bystander's whisper (rumor_lines.c), its script, -1 none:
 * a starting folder's milestone heard once said (out->folder_told) */
int layer_whisper_talk(TextArchive *text, LayerObjs *out, int who);

/* The layer's shop stock written (again after a state load, whose RAM
 * holds the shop data as it was saved: `saved`, what was bought there
 * stays bought). */
void layer_objs_shops(const LayerObjs *o, bool saved);

/* (layer_heal.c) The layer's Recovery Mr.Prog's talk: his patch, half of
 * MegaMan's max HP, to full on a guardian's layer, or as often as asked,
 * the Heals helper's (issue #71); by Green's vegetables, that he has none.
 * `variant` picks his words; `spot` as ta_heal's. */
int layer_heal_talk(TextArchive *t, int variant, HealSpot *spot);
/* ... where its amount lies (`spot`, ta_heal's) in the archive at
 * `archive` of `scripts` scripts, into `out` (none: 0) */
void layer_heal_place(LayerObjs *out, uint32_t archive, int scripts, const HealSpot *spot);
/* ... the half patch set again from MegaMan's max HP now (after a state
 * load: a CONTINUE builds the layer before it, BN6's RAM holding no
 * MegaMan yet). */
void layer_objs_heal_again(const LayerObjs *o);

/* Installs the current layer's objects in map (group, number). */
bool layer_objs_install(int group, int number, LayerObjs *out);
/* Sprite prop `p` as BN6's map objects (docs/world/level-design/props.md):
 * its pieces' 20-byte spawn records from record `n` of `recs` (`max` at
 * most) at height `cz`, their sprites asked of `npcs`; the records' count
 * after them, `n` where a sprite found no room (it is left out whole). */
int layer_prop_objects(NpcList *npcs, const NetProp *p, int cz, uint8_t *recs, int n, int max);
/* Set before layer_objs_install: this act's Net Dealer has already spoken,
 * so this one greets in a line. */
extern bool layer_objs_dealer_again;
/* Set by layer_objs_install: this layer's Net Dealer names the act's
 * guardian (from the act's second layer, or once battled). */
extern bool layer_objs_dealer_named;
/* Set before layer_objs_install on a duel's layer (docs/game/rival.md): ProtoMan's
 * time to beat, in frames, the rivalry's rung (0 his time, 1 his time
 * without a hit, 2 a netbattle with him), his virus count and whether it waits
 * for a later act (ProtoMan then names it, and asks nothing). */
extern int layer_objs_duel_frames, layer_objs_duel_rung, layer_objs_duel_foes;
/* The bystanders' Navi, its list-6 sprite and mugshot: BN6's HeelNavi,
 * or another game's on its area's layers, and the one they take turns
 * with (the same, or another the area lends; set before
 * layer_objs_install). */
#define LAYER_BYSTANDER 67
extern int layer_objs_bystander, layer_objs_bystander2;
/* The map objects another game's area lends its layers (NetAreaDef.xlooks,
 * XLOOK_*: its look for BN6's set pieces and props), 0 on BN6's own (set
 * before layer_objs_install). */
extern unsigned layer_objs_xlooks;
/* The level of the layer's official gate (docs/game/rival.md), 0 for none. */
extern int layer_objs_official_level;
/* Set before layer_objs_install on a layer that holds a flame of darkness:
 * its list-7 sprite (-1: none), the DarkChip in it, and for one BN6's rule
 * does not play what MegaMan says of it (a DARK_FLAME_* of scripts.h:
 * layer_objs_dark_says). It stands in its last bystander's place. */
extern int layer_objs_dark_flame;
extern const char *layer_objs_dark_chip;
/* NPCs a part above the layer adds to each layer's list as it is built,
 * after the layer's own (the shared dive's other divers, dive_people.h; the
 * layer's generation and objects stay what its seed makes); NULL none. */
extern void (*layer_objs_more)(NpcList *npcs);
/* ... one BN6's own rule plays (docs/game/meta/bn6-darkchips.md): its
 * words' pieces, NULL for BN5's own */
extern const ScriptsDark6 *layer_objs_dark6;
/* ... one played by BN5's rule: what it does in MegaMan's words (DarkPlus,
 * DarkInvs), "" for one whose words say none */
extern const char *layer_objs_dark_does;
/* Set before layer_objs_install where the layer's Server holds a Navi (its
 * battle rolled with the layer): the words its signal is named by ("" for
 * viruses). */
extern const char *layer_objs_server_navi;
extern int layer_objs_dark_says;
extern bool layer_objs_duel_later;

/* The key items a layer's Mystery Data hold beyond their rolls
 * (layer_looks.c): the run's Spin of colour c, a ScrtData, and the run's
 * rare find of colours (looks_routes.h): its palette where the layer is
 * the find's (-1 none), its Mystery Data (the best blue one, the last of
 * the best, never a purple one, the Spin's or the RegUp's; -1 none), and
 * its ColrData put in one, its palette returned. */
void layer_spin_content(uint8_t out[8], int colour);
void layer_fragment_content(uint8_t out[8]);
int layer_look_find(void);
int layer_look_md(int spin_md, int reg_md);
int layer_look_put(MysteryData *m, int palette);
/* The NaviCust programs a layer holds beside its guardian's draft
 * (layer_programs.c; docs/game/navicust.md, 2). Whether a layer of `kind`
 * in `biome` hides one in a Mystery Data: the Undernet's do. Which: the
 * least of its blue ones, none of `taken` (the Spin's, the RegUp's, the
 * rare find's; -1 for none), where `others` blue ones more are left for
 * what else the layer hides; -1 none. Its content then a program that fits
 * MegaMan's board, or its own where none does. And a Server's, from the
 * tier two layers deeper as its chips, none of the `n` the layer's vendor
 * lists. */
#define LAYER_FINDS 3
bool layer_hides_program(int kind, int biome);
int layer_program_md(const int taken[LAYER_FINDS], int others);
void layer_program_put(MysteryData *m);
void layer_program_server(ScriptsVault *v, const ShopItem *vendor, int n);

#endif

/* Dev tools for testing a run quickly (devtools.c, docs/devtools/): a
 * menu over the game (hold SELECT, press R) and the same switches from the
 * command line (--dev). */
#ifndef CW_DEVTOOLS_H
#define CW_DEVTOOLS_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
	bool god;       /* MegaMan's HP stays full, in battle and out */
	bool onehit;    /* enemies keep 1 HP: one hit deletes them */
	bool wipe;      /* enemies' HP 0 from now on: every one deleted, the battle won (a field's check, tools/field_check.py) */
	bool quiet;     /* no random battles */
	bool sliprun;   /* SlipRunr's slide, as if on the board: B slides MegaMan on the net (issue #697's scenario) */
	bool fragile;   /* MegaMan keeps 1 HP in battle: the run ends at the first hit */
	int speed;      /* game frames per frame shown: 1, 2, 4, 8 */
	bool powers;    /* the five Crosses and BeastOut open (a capture's: tools/trailer.py) */
	bool lab;       /* the Battle Lab's keeper stands in Lan's HP, whatever the profile's battle data (docs/game/battle-lab.md) */
	bool gem;       /* every random battle with a Mystery Data on the field */
	bool groups;    /* every plain random battle an encounter group's (group_pool.h; docs/game/progression/encounter-groups.md) */
	bool noarc;     /* no act has its arc: every random battle the area's own, the Server's challenge too (group_arc.h) */
	int group;      /* group=N: ... of template N alone (groups.h's GROUP_* from 1: 1 wall and artillery ... 11 nets meet) */
	bool dark;      /* every act's second layer from the second act a dark layer, a liberation's board (docs/game/liberation/) */
	bool bootplayed; /* bootplayed: the boot's kept state read from the run's checkpoint, a played game's (issue #688's scenario) */
	bool lib_wipe; /* libwipe: every battle of a board won at once but the Darkloid's, his fights alone played (docs/game/liberation/building/board-hp.md) */
	int lib_hp;     /* libhp=N: a board's Darkloid begins at N HP (his heal and his battle from the board's HP seen); 0 his max */

	int form;       /* form=N: a new run's form where no setup chose one (run.h's RUN_FORM_*: 1 CROSS, 2 SOUL BN5, 3 SOUL BN4; run_debug_form) */
	bool tourney;   /* a tournament's Mr.Prog on every layer that can hold one, whatever the seed's coin (docs/game/tournament.md; run_debug_bracket) */
	bool tourney_yes;   /* ... entered unasked once MegaMan stands free on its layer: the autopilot's A says No (run_debug_bracket_yes) */
	int tourney_rank;   /* tourneyrank=N: its rank whatever the run has won, 0 The Den Battle Tournament to 3 the Free Tournament; -1 the run's (run_debug_tourney_rank) */
	bool relay;     /* SciLab's Link Relay on every eligible layer, ignoring the seed's coin (docs/game/real-op.md; run_debug_relay) */
	bool relay_yes; /* ... entered unasked once MegaMan stands free on its layer (run_debug_relay_yes) */
	int relay_rank; /* relayrank=N: force protocol rank 0..2 (-1: the run's; run_debug_relay_rank) */
	bool glitch;    /* every act's first layer from the second holds the Glitch warp (docs/game/glitch-layer.md; run_debug_glitch) */
	int glitch_stage; /* glitchstage=N: a Glitch layer held at stage N - 1 (1-5), its glitches and battles; 0 the floor's */
	int glitch_look[4]; /* glitchlook=AREA[+AREA...]: a Glitch layer's looks from these areas first (N a BN6 area, xN another game's,
	                       as --net-biome names them, kept as -1 - N; docs/game/glitch-layer.md, Checking an area's look) */
	int glitch_looks; /* ... how many */
	bool glitch_hold; /* glitchhold: a Glitch layer's first look held on its floor, no other glitch over it (captures) */
	bool missed;    /* a dark layer's special route left unfound on the act before's board (at home): the ROUTE panel's faded row (docs/game/ways-on.md, The teases) */
	bool route;     /* a special route found on the act before's dark layer (at home; on a layer, this act's): the next fork's third way (docs/game/liberation/) */
	bool veteran;   /* a profile that has met seven guardians, found two Spins and beaten the rival (captures: the PET's mail) */
	int runs;       /* runs=N: at least N runs behind the profile (what waits for the first one's end: SciLab's mail, docs/game/keynote.md); 0 left alone */
	bool folders;   /* every starting folder open in the profile (captures: the setup's Folder row, each folder's first hand) */
	int duels;      /* duels=N: the rival's wins made N, for a capture of a rung or an official gate (docs/game/rival.md); -1 left alone */
	int looks;      /* looks=MASK: MegaMan's palettes owned and said (a bit each, 1 << LookPalette; docs/game/looks-earning.md), for a route's scenario; 0 left alone */
	int looks_new;  /* looksnew=MASK: those palettes owned and not yet seen on the colours screen, marked NEW there (issue #998); 0 left alone */
	int hp;         /* hp=N: MegaMan's max HP N, his HP with it each time the max moves (a later act's fight swept at a playtester's HP); 0 left alone */
	int hp_now;     /* hp=N/H: ... and his HP H through the run's first 600 frames (a battle begun hurt); 0 the max */
	bool worried;   /* MegaMan held worried by BN5's mood in BN6's battles, so its DarkChips come (soulmood.h; a capture of one offered) */
	bool mapall;    /* the layer's map whole, as if every panel were seen (a capture of the map: tools/before_after.py) */
	int folder;     /* folder=ID: the run's folder all chip ID in * (a capture of one chip's battles, the first hand all of it); 0 none */
	int folder_n;   /* folder=ID/N: ... its first N entries alone (one beside the run's own chips) */
	int alias;      /* alias=ID: chip ID a copy of Cannon, BN6's chip 1 (chips_alias: ten-bit chip ids' proof past 511) */
	int reward;     /* reward=ID: every battle's reward chip ID, in its first code (a chip on the results screen; past 511 a reward's wide form) */
	int archive;    /* archive=N: the first N standard kinds in the chip archive at the start (archive_fill), for its pictures and the gift's pack */
	int library;    /* library=N: every Nth chip id in the profile's Library at the start (1: every chip; devtools_veteran), for its pictures (src/library/) */
	int emblems;    /* emblems=N: the Emblems of the first N ids earned, the last two of them unread (the Navi Log's finished pages) */
	int pack;       /* pack=N: a copy of each of the first N chips in the pack, in its first code (the folder editor's pack, issue #75) */
	int programs;   /* programs=N: a copy of each of the first N NaviCust programs, in a colour the ROM draws (the NaviCustomizer, issue #76) */
	int program;    /* program=P: a copy of program P too, in the first colour the ROM draws (a draft's held count, docs/game/navicust.md) */
	int codes;      /* codes=N: the profile knows the compression codes of the first N programs that have one, as if entered in an earlier run (docs/game/meta/) */
	int clock;      /* clock=N: the Net's clock at N notches from the run's start (docs/world/home/: its guardians' HP) */
	int job;        /* job=K: the run holding a request of kind K (jobs.h), taken; at --scene home one from the act before */
	int job_state;  /* jobstate=S: ... in state S (2 done, 3 failed) */
	int zenny;      /* zenny=N: N zenny given as the run starts (BN6's GiveZenny: home's shops, docs/world/home/home-shop.md) */
	unsigned viruses; /* viruses=MASK: the profile's BtlrCard held, with the families of the mask's bits (AI 1-29) beside Mettaur and Gunner
	                     (a capture of the VIRUS LIST; docs/world/level-design/virus-battler.md); battler=K, net.h's layer_battler_forced */
	int lib_par;    /* libpar=N: a dark layer's par made N (each tier of its prize, docs/game/liberation/); 0 the planner's */
	int side;       /* side=N: the run starts on side layer N at --run-depth, 1 the Undernet (its golden gate), 2 the Secret Area (Bass's once the title's S is held, --marks 08: docs/game/bosses/), 4 the Glitch layer (docs/game/glitch-layer.md), 5 Crosstalk (docs/game/crosstalk.md) */
	int legend;     /* legend=N: navi N the older Net's legend taken for the act at --run-depth, waiting at its end as the fork's legend way leaves him (docs/game/bosses/legends.md: 22 Nebula Grey) */
	int bass;       /* bass=N: MegaMan's wins over Bass made N (his form: Bass, SP from 1, BX from 2 with the Cybeast beaten) */
	int beast;      /* beast=N: ... and over the Cybeast (its rematch's words; Bass BX) */
	int heard;      /* heard=BITS: the starting folders heard of, 1 << FOLDER_* (the shelf's middle state, issue #864) */
	bool shelf;     /* shelf: the setup's shelf seen, as after a first setup (a layer's whisper may tell of a folder) */
	bool xcontrol;  /* the control family installed as the core starts: BN6's own Mettaur moved as AI 32, enemy ids 0x200-0x205
	                   (xvirus.h; its differential, tools/xcontrol.py) */
	bool nofamilies; /* no other game's family installed, BN5's ROM read or not (xvirus.h): BN6's battles as its own, to compare */
	bool xnavicontrol; /* the control Navi installed as the core starts: BN6's own HeatMan moved as Navi AI 25, ids 0x1C4-0x1C9
	                      (xnavi_install.h; its differential, tools/xcontrol.py --navi) */
	bool nonavis;   /* no other game's Navi installed, BN5's ROM read or not (xnavi_install.h) */
	bool chipai;    /* MegaMan under BN5's chip AI two seconds into each battle, for 600 frames (darkinvs.h: DarkInvs's machine) */
	bool soulproxy; /* form 8 made HeatCross's copy as the core starts (soulproxy.h: the Souls' proxy form; its differential, tools/xproxy.py) */
	int proxybreak; /* proxybreak=N: parts of it left out, the comparator's own test (soulproxy.h, SOULPROXY_BREAK_*) */
	int unitebreak; /* unitebreak=N: UNITE's rule broken, the differential's own test (soulunite.h, SOULUNITE_BREAK_*) */
	const char *online;     /* online=URL: Lan's HP's gate goes to this server, the keeper's questions skipped (docs/online/) */
	const char *online_name; /* onlinename=NAME: ... as NAME */
	int soulbreak;  /* soulbreak=N: a Soul's look, abilities or passives broken, the differential's own test (soulunite.h, SOULBREAK_*) */
	bool rollbench; /* the start is the rollback's measurement: the game's core, then the Arena's pair (src/dev/rollbench.h, issue #128) */
	bool arena;     /* the start is the Arena's: a Practice NetBattle on two linked cores, the second player a script (arena.h, issue #120) */
	bool no_carry;  /* nocarry: what BN6's PET changed in the Net Square is left behind on the way home, as before it was carried (a mutation: square_pet.h) */
	bool arena_busy; /* arenabusy: --dev arena's second player steps, shoots and OKs the Custom screen by the frame's number alone (the rollback's guesses tried) */
	bool arena_both; /* arenaboth: its first player a script too, the Custom screen's OK and charged shots; in the Net Square, Lan's Yes to a challenge at once and his keys the same script (a battle that plays itself, arena.h) */
	bool bn4families; /* bn4families: the differential's BN4 families counted (xdiff_bn4.h); they install wherever BN4's ROM is read (xvirus_bn4.h) */
	bool feel;      /* feel: each beat, rumble and trigger effect the controller's feel sends, on stdout (feel_out.h) */
	bool settings;  /* settings: a headless start reads the data folder's settings.ini, keys.ini, pad.ini and touch.ini, as a player's start does (a scenario's restart finds what Options kept: docs/devtools/scenarios.md) */
	bool discord;   /* discord: Discord's presence on a developer's start too, a headless one included (an autopilot run on a friend's list, Options' line in a capture: docs/engine/discord.md) */
	bool quit_end;  /* quitend: the game quits once --dev rollbench and --dev arena are done (a run sent to a device, 3dslink's netloader back) */
	int arena_delay; /* arenadelay=N: its input delay, N frames (1-60), and the delay a Net Square challenge or Yes asks for; 0 its own */
	int arena_window; /* arenawindow=N: the Arena rolls back N frames at most (0: the delay alone); -1 what a frame costs here affords (arena.h, issue #128) */
	int arena_lag;  /* arenalag=N: its local link's one way, N ticks; -1 its own */
	int arena_own;  /* arenaown=N: --dev arena's own keys at N frames' delay (protocol v31, issue #180: 0 my next key guessed), the scripted peer's at the battle's; -1 the battle's */
	int arena_hp;   /* arenahp=N: the carried MegaMan's max HP made N there (the installer seen in the battle; a Net Square battle's too) */
	int arena_seed; /* arenaseed=N: --dev arena's bout seed (arena_boot_seed: BN6's random words as the bout begins; 0 none, its own) */
	int arena_again; /* arenaagain=N: --dev arena fights N bouts more after the first, each from the kept pair (arena_keep), its seed one more */
	const char *arena_look; /* arenalook=MINE[/THEIRS]: a NetBattle's two looks, 12 hex digits each (a Look's six bytes), until the Square carries them (arena_looks.h) */
	int arena_seed_off; /* arenaseedoff=N: a Net Square bout's seed N more on this side alone (a mutation: the two games' readies apart) */
	int arena_carry; /* arenacarry=N: --dev arena's carried MegaMan goes in with N HP of his max, as a Team NetBattle's winner does (written on both GBAs at the Custom screen) */
	int arena_roll; /* arenaroll=N: --dev arena rolls back N frames every N, the game's state checked (arena_roll.h, issue #128); 0 the game's hash said alone; -1 none */
	int arena_freeze; /* arenafreeze=N: a Net Square battle held still on this side from its tick N for 40 seconds, its link kept (an app sent to the background): the other's stall note, its way out and its end seen */
	int arena_2v2;  /* arena2v2=N (epic #167): the pair's Practice NetBattle with two MegaMen a side, the partners' keys two
	                   more streams queued by the battle loop's iteration (arena_team.h); N > 1 one key of the second GBA's flipped
	                   from iteration N */
	int party;      /* party=N (2-4, the shared dive's spike, #589): a battle of the run's own with N MegaMen on side 0, the partners'
	                   keys scripted (party_field.h) */
	int party_hp;   /* partyhp=N: under party=N the partners begin each battle with N HP (the spike's deletion test); under partycore the stood-in partners' HP going in */
	int party_end;  /* partyend=N: under party=N the enemies' HP set to 1 at the battle loop's iteration N (the spike's win test) */
	int party_reward; /* partyreward=N: a party's core's results given this reward entry (decimal; 32818 = 0x8032, HP+50), issue #769 */
	int party_del;  /* partydel=MASK: on a party's core with partyend, the MegaMen of those seats (bit 0 seat 0) deleted at that iteration and its enemies 60 later (a crew's pull-back's test, issue #718) */
	int party_core; /* partycore=N (2-4, the shared dive's one field, #589): a guardian's fight on the party's own core
	                   (party_core.h) with N MegaMen, the partners' keys scripted; partytwin=1 a second core run beside it from
	                   the same keys, their hashes compared every frame; partyroll=W rolled back W frames every W (party_play.h) */
	int party_twin;
	int party_roll;
	int party_delay; /* partydelay=N: a party's input delay over the server, N frames (party_play.h) */
	int party_early; /* partyearly=1: on a party's field over the server, each message of my turn first offered on a frame early on the clock, no word of mine sent on it (party_play.h) */
	int dive_looks; /* divelooks=N: a dive's layers have room for N looks at most besides MegaMan's own, as a crowded layer does (issue #878, dive_looks.h) */
	int dive_room;  /* diveroom=N: a dive's layers give the other divers N MegaMen at most, as a layer with little room does (issue #755, dive_people.h) */
	int party_lead; /* partylead=1: a party's enemies aim at the lead alone, as BN6 has it (party_field.h) */
	int party_bot;  /* partybot=1: every seat's keys in a party's fight on its core a bot's (2: partners only, lead on pad; party_play.h) */
	int party_aim;     /* partyaim=1: under party=N the enemies' aim passed round the party (party_field_aim; issue #777) */
	int party_scale;   /* partyscale=1: every guardian scaled for partycore's N as a party's door scales him (boss_party_dev) */
	int party_hp_per;  /* partyhpper=P: ... his HP P percent of his own more a fighter past the first (0 none; unset the party's rule) */
	int party_steps;   /* partysteps=S: ... his version S on (unset the party's ladder) */
	int join_wait;  /* joinwait=N: a crew's battle offered, this game's join said N frames late (a cut at the join tested, issue #751) */
	int party_view; /* partyview=N: a party's field under partycore drawn as seat N sees it, his marks and HP box (party_marks.h) */
	bool arena_other; /* arenaother: --dev arena shows the second GBA's screen (arena_show), the game the same */
	int mate_hp;    /* matehp=N: a liberation's teammates begin the board with N HP (docs/game/liberation/decision.md, The team) */
	int team_hp;    /* teamhp=N: under arena2v2 each partner's own NaviStats with max HP N (arena_team_navi.h); -N on the second
	                   GBA alone, a mutation that must part the two */
	int team_seat;  /* teamseat=N: under arena2v2 --dev arena shows seat N's screen: 0 and 1 the GBAs' players, 2 and 3 side 0's and
	                   side 1's partners (his side's GBA, his own Custom screen and HP box over it; arena_team_view.h) */
	int team_pick;  /* teampick=-1: under arena2v2 the second GBA writes each partner's picks into his hand one chip short, a
	                   mutation that must part the two (arena_team_custom.h) */
	int team_slow;  /* teamslow=N: under arena2v2 side 0's partner's stood-in client keeps its hands off his Custom screen for
	                   the first N frames of each turn: a slow partner, whom the leads wait for (arena_team_wait.h); -1 a
	                   client gone quiet, which never picks nor sends, so the wait's limit ends it */
	int team_buster; /* teambuster=N (1-5): under arena2v2 both partners' records with their buster's Attack N, as their own
	                    loadouts would give it (arena_team_navi.h) */
	int team_form;  /* teamform=N: a team challenge from the Square names its format without asking: 1 one by one (the relay),
	                   2 side by side (protocol v15, issue #181; square_arena.c) */
	int team_idle;  /* teamidle=N: under arena2v2 the lead of side N - 1 idle on his Custom screen, never pressing a key there:
	                   his own game presses OK for him at the turn's limit (team_hurry.h); over the network, any N, the
	                   lead playing this game */
	int team_cust;  /* teamcust=1: under arena2v2 side 1's partner carries the checkpoint's MegaMan's NaviCust too, compiled by
	                   BN6's own code as side 0's partner's is (arena_team_navicust.h); -1 the second GBA's records their sides'
	                   copies, a mutation that must part the two; -2 the partners' NaviCusts compiled over this game's own
	                   checkpoint's state, not the way in's (as before issue #181's review), a mutation that must part the games */
	int team_pa;    /* teampa=1: under arena2v2 side 0's partner's folder opens with Cannon A, B and C as its Regular chip and
	                   TagChips, his first hand a Program Advance (arena_team_custom.h); -1 the same, the PA left out of his
	                   hand on the second GBA alone, a mutation that must part the two */
	int team_beast; /* teambeast=1: under arena2v2 each partner's own Custom screen offers Beast Out and his stood-in client takes it
	                   at his first turn, 2 at every turn, 3 the leads too (arena_team_cross.h); -1 none on the second GBA,
	                   a mutation that must part the two */
	int team_unite; /* teamunite=1: under arena2v2 each partner's own Custom screen offers UNITE with the carried MegaMan's Souls
	                   (BN5's installs' hooks on his side's GBA of his copy) and his stood-in client takes the chip under the cursor
	                   and UNITE at his first turn (arena_team_soul.h); 2 the same, each one's folder opening with Atk+10 * (a
	                   Plus chip: NumberSoul, three turns), 3 with RockCube * (ColonelSoul's); -1 his Soul left out on the second
	                   GBA, a mutation that must part the two */
	int team_cross; /* teamcross=N (1-5): under arena2v2 each partner's own Custom screen offers Cross N (Gregar's, HeatCross 1)
	                   and his stood-in client takes it at his first turn (arena_team_cross.h); -N on the second GBA alone his
	                   Cross none, a mutation that must part the two */
	int partner_break; /* partnerbreak=N: under arena2v2 --dev arena's core of hook slot N takes no object for a side's partner (soul_partner_break: his
	                      side's Soul, mood and NaviStats his, as before the full-rules audit; a mutation that must part the GBAs); 0 none */
	int chipai_break; /* chipaibreak=N: under arena2v2 --dev arena's core of hook slot N takes no room of BN5's chip AI for a MegaMan but side 0's
	                     player (darkinvs_room_break: a mutation that must part the two GBAs); 0 none */
	int arena_peer; /* arenapeer=MASK: --dev arena's sides in MASK (1 side 0, 2 side 1) play their folders' first chips: each takes
	                   the chip under the cursor before OK and uses it in the fight every four seconds; side 1 (2) carries the
	                   checkpoint's MegaMan as side 0 does (the full-rules audit's proofs: DarkInvs on side 1, issue #182) */
	int arena_desync; /* arenadesync=N: a Net Square battle's keys from the other player corrupted at frame N on this side, as a link that went wrong (the hashes' stop seen) */
	int arena_bn4;  /* arenabn4=N: --dev arena with BugChain and Attack+1 on the command line (1), or the DarkNeo parts
	                   including Bass (2) or BassAnly (3). tests/scenarios/arena_bn4.py plays each through its Custom screens. */
} DevFlags;

extern DevFlags dev;

/* "god,onehit,quiet,speed=4,powers" */
void devtools_parse(const char *spec);
/* With `veteran`, once the profile is loaded: its guardians' records and
 * Spins, where it has none yet; with `duels=N`, the rival's wins; with
 * `looks=MASK`, MegaMan's palettes owned; with
 * `folders`, every starting folder. */
void devtools_veteran(void);
/* The player's GBA keys: the menu takes them while it is open. */
uint32_t devtools_keys(uint32_t keys);
/* The menu is open: the game holds still. */
bool devtools_open(void);
/* Whether this build has the dev menu: a development build's alone
 * (devtools_built.c, docs/devtools/dev-menu.md) */
bool devtools_built(void);
/* The game's core has the ROM: such a build spoils what a PSP's would put
 * its own pages over (rom_spare.h), so a read there shows here first. */
void devtools_core_started(void);
/* 10000 zenny, the game's way (the menu's, and --talk zenny). */
void devtools_zenny(void);
/* After each game frame: the switches' effects. */
void devtools_update(void);
void devtools_draw(void);

/* A frame to save after the next draw (the tour sets it); "" for none. */
extern char devtools_shot[512];

/* Trade Central's screens opened in a run, out of the Net Square, for a
 * scripted capture (trade_preview.c, issue #145; docs/devtools/): the
 * dev step "trade list [WANT]" lists the run's spares (the `chip` step
 * gives some), "trade deal ID CODE ID CODE" shows the chip trade of the
 * two (MegaMan's first) and "trade swap" swaps its cards as a done trade
 * does. The other player is "Beta"; nothing is sent, and what is chosen is
 * printed. "trade powers" holds every chip's power as the cards show it
 * against BN6's own word (power_check.h). */
void trade_preview(const char *spec);
bool trade_preview_on(void);
/* ... in the state's words, its screen's own (trade_screen_describe) */
void trade_preview_describe(FILE *f);
/* While one is up: its frame, the game's keys none */
uint32_t trade_preview_keys(uint32_t keys);
void trade_preview_draw(void);
/* The wait for a dropped link over the game (reconnect_preview.c, issue
 * #153), as `--input`'s "reconnect SECONDS" shows it: as if the link went
 * SECONDS ago (the time left past five), "reconnect back" the moment it is
 * back, "reconnect off" gone. Nothing is sent or held. */
void reconnect_preview(const char *spec);
void reconnect_preview_draw(void);

/* The state the boot reads as its kept one: the run's checkpoint with
 * --dev bootplayed (a device's whose kept state held a played game, issue
 * #688's scenario), else NULL, the boot's own. */
const char *devtools_boot_from(void);

/* "P,P,P,C,C,C" (a palette and a colour a channel, 255 BN6's own) or
 * "plain": MegaMan's look, into the slot worn (the profile saved), as the
 * PET's screen would set it (the Square sends it as it changes, square_looks.h); the remote
 * and scripted step "look SPEC" (look_dev.c) */
void dev_look_step(const char *spec);

#endif

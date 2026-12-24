/* The director's state (D, director.c), shared by its parts (director_*.c, *_words.c), and
 * director.c's helpers they use. */
#ifndef CW_DIRECTOR_STATE_H
#define CW_DIRECTOR_STATE_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "area_game.h"   /* (the game the layer's floor plays) */
#include "camera.h"   /* (BN6's camera, whose it is: the state's line, the checkpoint's guard) */
#include "director_echo.h"
#include "layer_objs.h"
#include "looks_due.h"   /* (MegaMan's palettes got: each frame on the map, the state's lines) */
#include "navicust.h"
#include "rom.h"
#include "runlog.h"

typedef struct {
	bool active;
	int group, number;
	int song;              /* the layer's map's song in BN6 (mapslot_music), 0 none */
	int frame;
	bool gift_rerolled;    /* opening gift replaced, kept in the checkpoint note */
	bool checkpoint;       /* save once MegaMan has arrived */
	bool gameover;         /* the game's GAME OVER is playing */
	int start_x, start_y;
	int start_face;        /* the way MegaMan faces there: along the way on (layer.arrive_face, issue #106) */
	LayerObjs objs;
	unsigned chosen;       /* choices already acted on (bit per choice) */
	bool red_fight;        /* a Red Data trap pays the battle drop alone */
	bool challenge;        /* a challenge battle was started */
	bool reward_due;       /* ... and won: its prize is told (and given) once a talk can start */
	bool copy_due;         /* a Glitch layer's copy deleted: the glitch settles, and its pick is told once a talk can start */
	bool gate_fight;       /* the challenge is a Navi gate's SP (docs/game/meta/phase-two.md, gates) */
	bool battler;          /* ... a Virus Battler's round (director_battler.c), battle mode 6: no MegaMan on its field */
	bool lab;              /* a test battle under way (lab_battle.h): nothing of it counted, the game put back after it */
	bool battler_series;   /* a Virus Battler's series under way, its pot at stake: no save */
	/* the rival's duel (docs/game/rival.md): the layer's squad, the duel under
	 * way (a hit taken, the DeleteTime), and Chaud's words due: his call
	 * as the layer begins, his verdict after */
	Encounter duel_enc;
	Encounter server_enc;  /* the layer's Server's battle, rolled with the layer (its words name a Navi) */
	bool server_rolled;
	bool duel, duel_hit, duel_call_due, duel_verdict_due;
	int duel_time;
	int duel_card, duel_age;  /* the offer or verdict and its age */
	int duel_pan;
	bool duel_opened;
	int duel_offer;  /* choice index + 1, while waiting for the greeting to close */
	uint32_t duel_hush;
	int duel_cap;       /* the netbattle's ProtoMan at most this HP (half the act's guardian band's top), 0 none */
	bool lost_duel;     /* MegaMan deleted in the rival's duel (the summary says so) */
	char duel_verdict[512];
	bool gate_due;         /* ... and won: his SP chip is given once a talk can start */
	bool fragment_due;     /* ... once a talk can start */
	bool spin_due;         /* the run's Spin picked up: MegaMan says what it does once a talk can start */
	bool in_battle;        /* a battle is on */
	int foe_ground;        /* the enemies' panels standing at its last frame (folder_foe_ground), -1 before its first */
	bool record_known;     /* the battle's record (D.rolled) is known */
	unsigned choices_due;  /* the layer's choices taken (EV_CHOICE), acted on once the chat box closes */
	bool exit_shut;        /* the exit pad's warp-off flag as last written */
	uint32_t battle_record;   /* the BattleSettings StartBattle was given (EV_BATTLE_START), 0 none since the last battle */
	bool placed_told;      /* (debug) MegaMan's first panel in it was printed */
	int foes;              /* viruses in the battle the game will start next */
	Encounter next;        /* that battle */
	Encounter rolled[2];   /* the battles in the two records the roll hands out (encounter.c) */
	int battles;           /* random battles fought on this layer */
	EchoNote echo;         /* the last climb and the line through the rebuild */
	bool floor_fight;      /* the battle under way is the one the layer owed at its exit (battle_floor.h) */
	uint32_t souls_used;   /* the Souls MegaMan united with in the battle under way (emu_battle_souls), for the run log */
	bool battle_due;       /* (dev: the battle step) the next random battle, at the first free moment on the map */
	int layer_tiles;       /* the area the layer draws in (layer_area): another game's where it dresses BN6's */
	bool beat_native;      /* the arrival's words say an older net's area fights our way, the first time a profile comes to one (docs/multirom/one-net.md) */
	bool beat_ours;        /* ... to a profile once told its battles were the old way, that they are ours now, Crosses and all */
	bool beat_deep;        /* ... that both nets meet in the deep, the first time a profile comes there */
	bool beat_first;       /* ... are the first dive's, the first time a profile dives (HEARD_FIRST_DIVE) */
	bool territory_native; /* the layer's random battles are its territory's own records in BN6's engine (loot.h's loot_territory) */
	bool deep;             /* ... or the deep's, of both nets (loot_deep) */
	int visitor_due;       /* the first visitor a profile met (visitors.h's visitor_telegraph): one of the older Net's, BN5's or BN4's, in a battle of BN6's, or one of BN6's in BN5's; MegaMan's words due */
	int visitor_family;    /* ... its family (BN6's AI index) */
	int astray;            /* frames MegaMan has spent on another map */
	bool warping;          /* the exit pad's warp is under way */
	bool area_card;        /* show the area's title card once MegaMan is in */
	bool dive_card;        /* ... the week's dive's own in its place: on its first layer and wherever it is continued */
	bool arrival_hold;     /* MegaMan held for the arrival's cards and the words after them */
	int arrived;           /* frames on the layer's map since the warp ended */
	int act_viruses;       /* viruses deleted when the act began */
	int act_frames;        /* frames spent in the act */
	const char *act_guardian;  /* the guardian beaten on the way out */
	bool town;             /* home: the town or Lan's HP; the next layer waits behind a portal */
	bool home;             /* ... come home after an act (docs/world/home/), not the run's start */
	bool hp_said;          /* ... MegaMan has said what Lan's HP is, this run */
	bool portal_taken;     /* ... a portal's way is under way */
	const char *home_beaten;   /* ... guardian's name until the greeting and heal */
	bool home_back;        /* ... home from a trip back (docs/world/home/going-back.md), not an act */
	bool other_comes;      /* ... and with the other MegaMan, from an act's last exit until their words at home (home_other.c) */
	bool home_saved;       /* ... and the run saved there */
	bool home_hp_capped;   /* ... MegaMan's HPMemory at BN6's cap as the visit began: a vow pays zenny (director_jobs.c; kept across a CONTINUE: act_note) */
	bool home_save_due;    /* the PET's Save at home, waiting for MegaMan (or Lan) free */
	unsigned home_told;    /* ... the portals MegaMan has named this visit, a bit each */
	bool town_seen;        /* ... and has got there */
	int town_frames;       /* frames on the town's map */
	int tint;              /* the town's hour as its picture is tinted (home_hour), 0 none: on its map alone */
	bool tint_box;         /* ... a chat box open over it, which keeps its own colours */
	bool intro_said;       /* Lan and MegaMan have spoken there */
	char beat[900];        /* what they say on arriving, once the card has gone */
	bool after_call;       /* a call after the layer's guardian is due: Chaud's after the Secret Area's, Dad's after the Cybeast */
	bool act_resumed;      /* the act was continued from a checkpoint: no clear stats */
	bool l_held, r_held, a_held;   /* L, R and A were down last frame */
	bool chat_was_open;            /* the game's chat box was open last frame */
	int a_quiet;                   /* frames an A is not passed on after a chat on the map closed */
	int l_kept;                    /* frames an L pressed while busy is kept */
	int counts_t;                  /* frames L's Mystery Data counters stay once its words are gone */
	int walk_to, walk_t;           /* the NPC slot MegaMan walks up to after an A short of it, frames left */
	bool dir_held;         /* a direction is held this frame */
	bool map_shown;        /* the layer's map shows this frame (SELECT's, director_keys.c's map_keys) */
	bool map_open;         /* ... opened by SELECT's press, until the next or until it is held long (issue #840) */
	bool select_held;      /* SELECT was down last frame */
	bool select_chord;     /* L or R was pressed while SELECT was down (the dev menu's SELECT+R): a hold */
	uint64_t select_at;    /* the platform's frame SELECT went down at */
	uint8_t seen[MAP_H][MAP_W];   /* panels MegaMan has come near on this layer */
	bool arrow_pending;    /* the way-on arrow lasts until a little after L's words close */
	int free_x, free_y;    /* MegaMan's last place clear of every NPC */
	int wedged;            /* frames he has pushed, unmoving, against an NPC he stands inside */
	int last_x, last_y;    /* where he stood the frame before */
	bool port_told;        /* MegaMan has said where the way on is at home (the town's port and how to jack in, Lan's HP's pink pad) */
	bool errands_told;     /* ... and, this visit, what the town holds besides: requests posted, AsterLand's order */
	bool layer_told;       /* ... where they are on this layer (as LAYER_TOLD_FLAG) */
	int layer_act;         /* 1 + the act of the layer built last, 0 none (a side layer) */
	int dealer_act;        /* 1 + the act whose Net Dealer has already spoken, 0 none (kept across a CONTINUE: act_note) */
	int heard_act;         /* 1 + the act whose guardian a bystander has named, 0 none (kept across a CONTINUE: act_note) */
	int dark_kind;         /* the DarkChip in the layer's flame of darkness (darkchips.h), -1 none */
	bool dark_given;       /* ... and the run holds it */
	bool dark_pack_due;    /* BN6's chips of the run's DarkChips are looked for in its Pack and folder, given where missing (dark_pack) */
	char dark_words[360];  /* MegaMan's words on a DarkChip's price, due ("" none) */
	int mail_due;          /* a guardian whose battle data Dad has just mailed (the PET's E-Mail), 0 none */
	bool mail_quiet;       /* the session's first mails come without a word (a run's start brings every guardian's) */
	bool pet_refreshed;    /* the layer's PET words, items and mail made (once on the map: a warp's frames go by unseen) */
	bool checkpoint_data;  /* the checkpoint due is the Guardian Data's ... */
	bool checkpoint_here;  /* ... or the PET's Save's, where MegaMan stands */
	bool checkpoint_door;  /* the checkpoint being saved is the arena's door's */
	const char *saved_at;  /* where the run was last saved ("at home"), for the quit prompt */
	int lost_to;           /* the guardian MegaMan was deleted by, 0 none */
	bool nest_cleared;     /* the Nest's guardian fell; the profile counts it at the checkpoint */
	uint8_t bugs[NAVICUST_BUGS];   /* the NaviCust's bug counts MegaMan last spoke of */
	uint32_t board;        /* ... the board they were read with (board_hash) */
	int board_size;        /* ... and its ExpMemry */
	bool bugs_known;       /* ... read on this layer */
	bool pet_seen;         /* the PET's menus were open since the map was last quiet */
	bool off_told;         /* ... and MegaMan has said, on this layer, that a program is off the board */
	bool last_stop_told;   /* ... and named the Net Dealer and the heal before the guardian's arena */
	bool heal_declined;    /* ... and MegaMan turned away from the heal the arrow led to: the way on is the exit's again until L (heal_turn_watch) */
	int heal_near;         /* ... the shortest walk to that heal since, in panels plus one (0: none measured yet) */
#define FORK_UNROLLED (-2)
	int fork_side;         /* (FORK_UNROLLED until first asked) the risked layer this layer's exit pad leads to in the act's second layer's place (director_way.h's ALT_UNDERNET, ALT_GLITCH, ALT_DARK), ALT_NONE none (director_fork.c) */
	bool fork_open;        /* ... the run's own way chosen there: the pad warps */
	bool fork_asked;       /* ... its panel shown since MegaMan stepped on the pad */
	bool final_told;       /* ... and, the short net's last guardian fallen, said the run is won */
	int code_due;          /* a program whose compression code was entered for the first time in any run, until MegaMan says Dad keeps it (issue #50) */
	bool reg_due;          /* a RegUp just found, until MegaMan says what Reg memory MegaMan has now (issue #51) */
} DirectorState;

extern DirectorState D;

bool run_won_here(void);
int main_mode(void);
bool on_map(void);
int key_item(int id);
/* What the base camp's drawing (director.h's director_camp_picture and
 * director_draw_camp) reads of the game, each frame (camp.c) */
void camp_see(void);
/* The way into the Net (jack_in.c): its frame read for the drawing, its
 * maps made while Lan throws the plug, and let go with the scene */
void jack_in_see(void);
void jack_in_frame(void);
void jack_in_shut(void);
/* ... in a state's words: `jackin` BN6's frame of the tunnel ours is drawn
 * over, 0 outside it, and `jackinfloors` the floors MegaMan falls past */
void jack_in_describe(FILE *f);
void end_run(void);
/* The short net won: its Nest's guardian fell and MegaMan stepped on its
 * exit (director_end.c, as end_run) */
void win_run(void);
void drop_events(void);
/* The viruses a battle deleted, as BN6 counts its enemies down
 * (director_tally.c): begun with the battle, read each of its frames;
 * of the `foes` it set out, every one where it was won, else those BN6
 * counted down before MegaMan was deleted or ran */
void tally_battle_start(void);
void tally_battle_frame(void);
int tally_deleted(bool won, int foes);
/* The last battle's time and Busting Level (battle_clock.c), begun with
 * it and read each of its frames: its frames as BN6 counts them
 * (DeleteTime), and 1-10 or 11 for S, 0 where BN6 gave none */
void battle_clock_start(void);
void battle_clock_frame(void);
int battle_clock_time(void);
int battle_clock_level(void);
/* The closing fight's facts for the summary's Cause of Defeat showcase
 * (battle_defeat.c -> game.h's title_end): culprit, remaining HP, fight
 * kind, and a 1:1 battle crop centred on the culprit before GAME OVER. */
void defeat_battle_start(void);
void defeat_battle_frame(void);
void defeat_freeze(void);
void defeat_freeze_crew(const Encounter *e);
void defeat_record(bool won);
/* ... and in the state's words: the run's viruses and Navis deleted, the
 * layer's battles, a battle's enemies and those down */
void tally_describe(FILE *f);
/* A battle in the state's words (battle_state.c): what it is, its phase,
 * how it ended and what it paid, MegaMan's form, its enemies' statuses */
void battle_state_describe(FILE *f);
/* The rival in the state's words (director_duel.c): the layer's duel, its
 * rung, the record, the clearance, whether Chaud has called before, the
 * last verdict */
void duel_describe(FILE *f);
/* A tournament on the layer (tourney.c; docs/game/tournament.md), its
 * course's hooks: a layer begins (whether its Mr.Prog stands on it); a
 * CONTINUE's state is back (over where the layer's flags say so; entered
 * and not over, on again from its bracket and round 1, with the HP
 * MegaMan walked in with); the Mr.Prog's cue, his welcome read (his terms
 * by its rank and the question, the cursor on No), or its `projector`'s,
 * checked (BN4's bracket to study, nothing entered); each frame on the
 * layer's map; a round's battle is on, and back from it, `won` or not,
 * `spared` where the deleting blow was taken short. The rest is tourney.h's. */
void tourney_begin_layer(void);
void tourney_resume(void);
void tourney_asked(bool projector);
void tourney_update(void);
bool tourney_fighting(void);
void tourney_battle_over(bool won, bool spared, bool dark);
/* SciLab's Link Relay on the layer (link_relay.c; docs/game/real-op.md) and
 * its Operation Battle engine hooks (op_battle.c). */
void relay_begin_layer(void);
void relay_resume(void);
void relay_asked(void);
void relay_update(void);
bool relay_fighting(void);
void relay_battle_over(bool won, bool spared);
bool op_battle_active(void);
uint32_t op_battle_keys(uint32_t keys);
void op_battle_update(void);

/* Mystery Data k's content, its eight copies in the ROM copy, made `c`
 * where it is not, and what the run counts of it (director_hp_cap.c) */
void md_hold(int k, const uint8_t c[8]);

/* BN6's NaviCust programs that work on the net, carried on a run's layers
 * (director_programs.c; docs/game/navicust.md, 12): the element (data.h's
 * ELEM_*) whose viruses the board's OilBody, Fish, Battery or Jungle
 * brings, 0 none, for the layer's own rolls (loot.h's loot_lure); L asked
 * again after its briefing with Humor or Poem on the board, BN6's own
 * words of it by the map, true where they began (asked once more before
 * the arrow has gone, the briefing's); each frame on the map, the next
 * battle rolled again as the lure changes and the green Mystery Data as
 * Millions has them; and the state's words of them and of the board's
 * bugs (docs/devtools/scenarios.md). */
int programs_lure(void);
bool programs_talk(void);
void programs_frame(void);
void programs_describe(FILE *f);
/* The NaviCust vendor's workbench (workshop.c): LAYER_WORKSHOP_FLAG kept on
 * his layer and the work paid for done (each frame on the map); its screen,
 * as his talk asks for it; and the board in the state's words. */
void workshop_frame(void);
void workshop_open(void);
void workshop_describe(FILE *f);

/* The shared dive (director_crew.c, docs/online/shared-dive.md): whether a
 * dive is under way, and the layer's random battle `index` as every
 * diver's game makes it, from the layer's seed and the index alone, so the
 * n-th battle of a layer is the same for every diver (the owner's call,
 * 15 November 2026) */
bool dive_battles(void);
Encounter dive_battle(int index);

#endif

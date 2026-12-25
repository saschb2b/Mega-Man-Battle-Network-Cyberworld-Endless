/* Run checkpoints and the permanent profile, stored beside the game. */
#ifndef SAVE_H
#define SAVE_H

#include <stdbool.h>
#include <stddef.h>

#include "achievements.h"
#include "duel_record.h"
#include "lab_set.h"
#include "looks.h"
#include "partner.h"
#include "run.h"
#include "run_files.h"

/* What the profile has heard of the starting folders still locked
 * (meta_shelf.c): a bit each (1 << FOLDER_*), heard from a bystander or
 * from the floor's post on the BBS; those the floor told; profile.runs + 1
 * as the floor's count of finished runs began (the shelf first shown, or
 * its last post), 0 not yet; SHELF_KEPT once these bytes are the shelf's
 * (a profile of before held other data in them, cleared once) */
typedef struct {
	uint16_t heard, floored;
	uint16_t floor_at;
	uint16_t kept;
} FolderShelf;
/* "SW": the shelf wide enough for sixteen folders (issue #865). The first
 * shelf's eight bytes, a byte a bit set and a 32-bit mark, were never
 * released; a profile that held them starts its shelf afresh. */
#define SHELF_KEPT 0x5753u
/* The chip archive's bytes: a nibble for each of the Library's 1024 chip
 * ids (archive.h) */
#define ARCHIVE_BYTES 512

/* The Archive Battle folder, independent of both a run and a Lab test.
 * A zero first entry means the Standard preset. */
typedef struct {
	uint16_t chips[30];
	uint8_t regular, tag[2], preset;
} ArchiveFolder;

/* The loss behind an Endless rescue. A different run ending while
 * this one is parked must not move its loan to another layer. */
typedef struct {
	uint16_t depth, foe, hp, max;
	uint8_t face, kept;
} RunLoss;

/* While another personal run is in play, keep just the current-run
 * fields here. The old fields below stay live, including for a profile
 * from before slots. Library additions are counted before switching. */
typedef struct {
	uint32_t library_run, spin_run, duel_run, played_run, played_frames;
	uint32_t recov_run, look_find_run, seeded_run;
	uint16_t library_new, duel_depth;
	uint8_t run_open, spin_colour, duel_beat, recov_act, look_find, seeded_on;
	RunLoss loss;
} RunNotes;

typedef struct {
	int runs;
	int best_depth;
	int last_depth;   /* where the last run ended (was an unused score) */
	int bosses;
	int viruses;
	int secret_clears;
	int nest_clears;
	int music_volume; /* 0-10, stored +1 so a fresh profile reads as default */
	int sfx_volume;
	bool seen_intro;
	/* (fields after here are new since profiles began: an older, shorter
	 * profile reads them as 0) */
	uint8_t first_guardian;   /* the last new run's act 1 guardian, navi + 1 */
	uint8_t navicust_taught;  /* a Guardian Data's draft has said how the NaviCust's board works */
	uint8_t marks_taught;     /* the map's violet marks and its counters L had explained (MARK_*); unread since the voice sweep of 19 October 2026 */
	/* the meta layer (docs/game/meta/): the highest threat rung open to a new
	 * run, the starting folders unlocked (a bit each), short nets won */
	uint8_t threat_open;
	uint16_t folders_open;
	uint16_t short_wins;
	uint8_t last_net, last_folder, last_threat, last_helpers;   /* the setup screen starts where the last run's did */
	uint16_t marks;           /* the title's marks earned (MARK_*, BN6's own bits: meta.h) */
	uint8_t first_area;       /* the last new run's act 1 area, biome + 1 */
	uint8_t crosses_open;     /* the Cross starts announced (a bit per navi 1-5, meta.h; Falzar's 6-10 in crosses_falzar) */
	uint8_t last_cross;
	/* the Library (docs/game/meta/): a bit per chip id held in any run, and
	 * how many it held as the current run began */
	uint8_t library[40];
	uint16_t library_start;
	/* RUN_OPEN while a run begun has not ended (meta_run_begun sets it,
	 * profile_record_run clears it), so a NEW GAME after a quit before any
	 * save reads as a run abandoned, not one MegaMan was deleted in
	 * (session 74). The byte was last_town, the last new run's town (style
	 * + 1, small values), unused since Central Town is home: RUN_OPEN is a
	 * value it never held. */
	uint8_t run_open;
	uint8_t programs_found[8];   /* NaviCust programs MegaMan has had in any run, a bit each (docs/game/navicust.md, 7) */
	uint32_t library_run;     /* the run library_start was counted for (its seed) */
	uint8_t setup_new;        /* the setup's rows with an option the last summary announced (SETUP_NEW_*, meta.h) */
	uint8_t area_before, guardian_before;   /* the run before the last one's first area and guardian (+ 1) */
	/* the shelf of starting folders (issue #864, docs/game/meta/shelf.md;
	 * meta_shelf.c), in the eight bytes that held the virus families
	 * MegaMan had battled (unread since the voice sweep of 19 October
	 * 2026): read only once `kept` says they are the shelf's */
	FolderShelf shelf;
	uint8_t gem_taught;       /* (unused: the battlefield's Mystery Data is BN6's own, unexplained for its players; kept for the profile's layout) */
	/* the NaviCust's Spins found in the net, a bit per colour 1-6 (bit
	 * c - 1: docs/game/meta/), and the run that found one (its seed) with that
	 * colour, so that a run finds at most one */
	uint8_t spins;
	uint8_t spin_colour;
	uint32_t spin_run;
	uint32_t records_mark;    /* the guardians' records as Dad's Records mail last showed them (a hash): NEW when they change */
	/* the rival's duels (docs/game/rival.md), in any run: won and lost */
	uint16_t duel_won, duel_lost;
	/* the last duel's run (its seed) and layer, and whether it was won: a
	 * CONTINUE from the checkpoint before it finds it fought, not to be
	 * fought and counted again (issue #20) */
	uint32_t duel_run;
	uint16_t duel_depth;
	uint8_t duel_beat;
	uint8_t pieces_taught;    /* the set pieces L had explained (SENSED_*, briefing_words.c; issue #48); unread since the voice sweep */
	/* the NaviCust programs whose compression code was entered in any run,
	 * a bit each (issue #50: Dad's Compression mail lists them), and how
	 * many that mail showed when last marked NEW */
	uint8_t codes_entered[8];
	uint8_t codes_mailed;
	uint8_t reg_taught, tag_taught;   /* MegaMan has said what Reg memory (the first RegUp found) and Chaud's TagChip system are for (issue #51) */
	uint8_t bbs_seen;         /* the Endless Net BBS's posts when its mail was last marked NEW (rumors) */
	uint8_t pack_taught;      /* (unused: the Pack is BN6's own, unexplained for its players; kept for the profile's layout) */
	uint8_t guest_taught;     /* (unused since the guest core left runs, issue #82: what an older net's battle on it was; kept for the profile's layout) */
	uint8_t dark_taught;      /* ... and all of a DarkChip's price, at the first flame of darkness (docs/game/meta/) */
	uint8_t recode_taught;    /* (unused since the guest core left runs, issue #82: the guest's codes; kept for the profile's layout) */
	uint8_t cross_old_told;   /* (unused since the guest core left runs, issue #82: that its battles had no Crosses; kept for the profile's
	                           * layout, and read once: a profile told so hears that the Cross works there now, nets_words.c) */
	uint8_t soul_taught;      /* ... and what a Soul of the older net does, at the first Guardian Data that gave one (docs/game/meta/souls.md) */
	uint8_t dark6_taught;     /* ... and BN6's own DarkChips (docs/game/meta/): all of a BN6 flame's words, all of their price after a battle (DARK6_*) */
	uint8_t back_taught;      /* ... and what a trip back costs, the Net's clock, at the first older portal (docs/world/home/) */
	/* how the last run ended, for the town's news (docs/world/home/town-remembers.md, a town
	 * that remembers): the guardian who deleted MegaMan (navi, 0 none), or
	 * the Nest won */
	uint8_t last_lost_to;
	uint8_t last_won;
	uint8_t hp_taught;        /* MegaMan has said what Lan's HP is, at a run's first jack-in (said short after) */
	uint8_t last_job;         /* the asker whose request the last run ended holding, plus one (0 none): their word at the next run's start */
	/* the BeastOut helper (issue #99, docs/game/meta/): announced, Dad's words
	 * on it said in full at a run's start, the older net's lack of it said
	 * (BEAST_*) */
	uint8_t beast;
	/* the frames the run `played_run` (its seed) has been played, in every
	 * session, as the profile was last saved: its minutes for the
	 * anonymous statistics' run's end (analytics.h) */
	uint32_t played_run;
	uint32_t played_frames;
	/* where the nets meet (issue #82, docs/multirom/one-net.md): MegaMan
	 * has said that an older net's area fights its own viruses our way,
	 * named the first visitor of the other net, and said that both nets
	 * meet in the deep */
	uint8_t native_taught, visitor_taught, deep_taught;
	/* the Library's ids 320-511 (the registry's chips of BN5's past BN6's
	 * pack: xchips_registry.h), a bit each, beside `library` */
	uint8_t library_x[24];
	/* MegaMan has said that a Soul and a Cross are not worn together, at a
	 * Guardian Data that gave a Soul (docs/game/meta/souls.md); that the
	 * older net's Navis fight our way now, to a profile told they fought
	 * the old way (issue #82, the guest core gone from runs) */
	uint8_t soul_form_taught, navis_ours_told;
	/* the Virus Battler (docs/world/level-design/virus-battler.md): the BtlrCard
	 * (BTLR_CARD_*) the first Battler met gives, and the virus families' data on it,
	 * a bit per AI index (BN6's flag BN6_FLAG_VIRUS_DATA + AI, set in every run's game) */
	uint8_t btlr_card;
	uint32_t btlr_data;
	/* the designed folders' milestones reached in any run (FEAT_*,
	 * docs/game/meta/design.md, Starting folders), and the act (its
	 * meta_act_key) of the run `recov_run` (its seed) in which MegaMan last
	 * used a Recovery chip: an act cleared without one opens Busting */
	uint8_t folder_feats;
	uint8_t recov_act;
	uint32_t recov_run;
	/* the extras the last run switched off (run.extras_off): the setup
	 * starts from them */
	uint16_t last_extras_off;
	/* the Library's ids 512-1023, a bit each, beside `library_x`: ten-bit
	 * chip ids' (docs/multirom/bn4-chips.md, Past 511); a profile saved
	 * before reads them 0 */
	uint8_t library_w[64];
	/* the battle data on virus families (docs/game/battle-lab.md, The gauge;
	 * battle_data.h): how often each was deleted in any run (to 255) and
	 * which of its versions (a bit each), by the engine's AI index; a
	 * profile saved before reads them 0 (the two bytes before them were
	 * that profile's padding, and stay unread) */
	uint8_t data_pad[2];
	uint8_t data_count[256];
	uint8_t data_versions[256];
	/* the Battle Lab's keeper has said his first words (lab_keeper.h) */
	uint8_t lab_met;
	/* the Battle Lab (docs/game/battle-lab.md): Dad's lab has sent it (battle
	 * data on DATA_LAB_OPENS families complete as a run ended or began),
	 * the families complete when Dad's mail on it was last marked NEW, the
	 * set the builder last had in hand, and the sets kept with their bests */
	uint8_t lab_sent, lab_mailed, lab_slot;
	LabSaved lab_sets[LAB_SETS];
	/* Battle Lab copies by Navi number (rivals.h), a bit per version:
	 * guardians met, super bosses and Darkloids beaten. Older profiles
	 * kept the same bits for victories alone. */
	uint8_t lab_navi_versions[67];
	/* the Battle Lab's own folder (docs/game/battle-lab.md, The sandbox folder; lab_folder.h): whether its battles are
	 * fought with it, and its thirty chips as BN6's folders hold them (chip_entry.h; the first 0: none made yet); a
	 * profile saved before reads them 0 */
	uint8_t lab_folder_on;
	uint16_t lab_folder[30];
	/* the first meetings this profile has heard, a bit each (HEARD_*), set
	 * as the line plays: Chaud's first call, the Net Dealer's greeting, the
	 * first dive's words; a profile saved before reads 0 and takes what the
	 * old tests judged, once (profile_load) */
	uint8_t heard;
	/* Falzar's Cross starts announced, a bit per navi 6-10 (bit navi - 6; issue #706): in the
	 * byte after `heard` that was the struct's padding, so the size stands */
	uint8_t crosses_falzar;
	/* MegaMan's forms (issue #774, docs/game/meta/forms.md): the Soul forms
	 * opened (1 << RUN_FORM_*: a Navi of its game deleted as a guardian, in
	 * any run) and those announced; the last setup's form and Soul brought;
	 * the best threat rung won with each form, plus one (0 none); the Souls
	 * given in any run, BN5's and BN4's, a bit each (soul - 1), which a Soul
	 * form may bring from its start. A profile saved before reads them 0. */
	uint8_t forms_open, forms_told;
	uint8_t last_form, last_soul;
	uint8_t form_best[4];
	uint16_t souls_won[2];
	/* MegaMan's look (issue #854, docs/game/looks.md; looks_profile.c): the
	 * palettes owned (a bit each; Classic's always), the slot worn, whether
	 * the looks are kept (0: a profile saved before them, which takes
	 * Classic and BN6's own colours in every slot), the three looks */
	uint16_t looks_owned;
	uint8_t look_slot, looks_kept;
	Look looks[LOOK_SLOTS];
	/* the looks' routes (docs/game/looks.md): the run (its seed) whose rare
	 * find (Mystery or Glitch) was picked up, the palettes MegaMan has
	 * announced (a bit each), that run's palette and whether Dad's mail on
	 * the colours was sent; a profile saved before reads them 0 */
	uint32_t look_find_run;
	uint16_t looks_told;
	uint8_t look_find, looks_mailed;
	/* the chip archive (issue #918, docs/game/meta/archive.md; archive.h): the
	 * codes of each chip sent to Dad's lab from a run's spares, a nibble a
	 * chip id (the low one the even id's), bit s its ChipInfo code s; a
	 * profile saved before reads them 0 */
	uint8_t archive[ARCHIVE_BYTES];
	/* a seed of the player's own (issue #915, docs/game/meta/seeded-runs.md;
	 * profile_run_seeded): the seed last typed on the setup's SEED row,
	 * which its arrows bring back; the run begun on a typed seed (its seed)
	 * and whether the run begun last was one; a profile saved before reads
	 * them 0 */
	uint32_t last_seed, seeded_run;
	uint8_t seeded_on;
	/* In the three bytes previously reserved here. The last personal
	 * Endless loss leaves a facing and a depth for its echo. */
	uint8_t echo_face;
	uint16_t echo_depth;
	/* the palettes owned not yet seen on the colours screen (issue #998,
	 * docs/game/looks.md, The colours screen; looks_profile.c), a bit each:
	 * set as one is granted, cleared as the screen's cursor reaches it; a
	 * profile saved before reads them 0, every palette seen */
	uint16_t looks_unseen;
	uint8_t looks_unseen_pad[2];
	/* SciLab Link Relay / Operation Battle (docs/game/real-op.md): whether the
	 * Battle Lab fights in Real-Op mode, whether the profile has met a Relay
	 * (unlocking the Lab's Real-Op row), total Real-Op wins, and highest
	 * Protocol cleared (1-3). Older profiles read these as 0. */
	uint8_t lab_realop_on;
	uint8_t realop_open;
	uint8_t realop_wins;
	uint8_t realop_best;
	PartnerHistory den[PARTNER_FAMILIES + 1];
	uint8_t last_partner, partner_code;
	uint8_t archive_manual, mom;  /* once reserved: zero keeps automatic collection on; what Lan's mother has said once (home_mom.c) */
	/* One layer seed per recording, in cartridge and song order.
	 * Zero is uncollected. The den keeps its projects between runs. */
	uint32_t songs[192];
	uint8_t danced[PARTNER_FAMILIES], pond, host, keepsakes;
	PartnerGrowth growth[PARTNER_FAMILIES + 1];
	uint16_t dig_best, rally_best;  /* metres in the clearing, points at the pond */
	uint16_t snow_year;             /* last December Lan remarked on his shorts, formerly game_pad */
	uint16_t story_best[3], story_round[3];  /* manor, castle and school, in that order */
	uint16_t trip_best[3], trip_round[3];    /* pinball, lunch and bounce, appended for old profiles */
	/* The last personal Endless loss, from the same observation as the
	 * defeat summary. No picture or name stored. Older records read 0. */
	uint16_t echo_foe, echo_hp, echo_max;
	/* Slot zero keeps the original unprefixed files. A confirmed removal
	 * is recorded with its credit before deleting any checkpoint files. */
	uint16_t echo_pad;
	uint8_t personal, removing, gave_up, keynote;  /* keynote: SciLab's, seen and how often its mail was told of (keynote_mail.c), formerly slots_pad */
	uint32_t recent[PERSONAL_RUNS];
	RunNotes parked[PERSONAL_RUNS];
	/* Shared by all personal slots, including discoveries made before the last
	 * checkpoint. A shorter profile reads these bytes as zero. */
	Achievements achievements;
	ArchiveFolder arena;
	uint16_t archive_target;  /* Missing chip to follow on returns to Lan's HP, or 0 */
	/* Leave the old profile's trailing padding unread. This is the last
	 * result across slots, separate from each checkpoint's duel_beat. */
	uint8_t archive_pad[2];
	DuelFinish duel_last;
	AchievementsMore achievements_more;
	uint32_t story;                    /* the base camp's scenes told, a bit each (story.h) */
	uint8_t story_now, story_count;    /* ... the one begun and not over, and the count on its wall */
	uint8_t other_home, other_calls;   /* the other MegaMan (other_mega.h): how he came home, how often he has rung since, */
	uint16_t other_rang, other_dark, other_left, other_sent;   /* ... last in which run; whether MegaMan fell to him; MegaMan's HP as he called, how much he sent */
	uint32_t story_more, story_dive;   /* what else of the story has been, a bit each (story.h); the seed of the run its last step was told in, one a dive (camp_story.c) */
} Profile;

enum { DARK6_FLAME_TAUGHT = 1, DARK6_PRICE_TAUGHT = 2 };
enum { MOM_TOLD = 1, MOM_DINED = 2, MOM_FIVE = 4, MOM_COPIES = 8, MOM_RANG = 16, MOM_LETTER = 32, MOM_SIX = 64, MOM_NAP = 128 };   /* Profile.mom: of her husband's keynote, which Lan has seen; the night all of them had dinner, and with a fifth plate; who copies everything he sees; that he rang her, which he didn't; that a letter came to the right house; the sixth plate; and that he could take a nap */
enum { BTLR_CARD_HELD = 1, BTLR_CARD_TOLD = 2 /* a run's end or the setup has said that a partner can be brought (meta.c's open_partner) */,
	BTLR_CARD_LENT = 4 /* a Battler's own on a weekly dive, for his series alone (partner_card) */, BTLR_CARD_HOME = 8 /* a dive's profile: the player's own waits at home */ };
enum { HEARD_CHAUD = 1, HEARD_DEALER = 2, HEARD_FIRST_DIVE = 4, HEARD_SPAR = 8 /* the sparring HeelNavi in Lan's HP, spar.c */,
	HEARD_ARCHIVE = 16 /* the archive Mr.Prog in Lan's HP, archive_prog.c */, HEARD_REALOP = 32 /* Dad's Link Relay call, relay.c */,
	HEARD_BASS = 64 /* Lan answered Bass in his own voice, at the stone */, HEARD_KEPT = 0x80 /* the byte is kept: a profile of before is judged once */ };
enum { FEAT_PA = 1 /* a Program Advance used: Z-Canon */, FEAT_DRY_ACT = 2 /* an act cleared without a Recovery chip: Busting */,
	FEAT_NAVI = 4 /* a Navi chip used: Navi */ };
/* (issue #865's archetypes, bits 5-7) */
enum { FEAT_HEAT_GUARDIAN = 0x20 /* a guardian deleted in HeatCross: Ember */,
	FEAT_THIN_GROUND = 0x40 /* a battle won with three enemy panels or fewer standing: Breaker */ };
#define RUN_OPEN 0xA5
enum { BEAST_OPEN = 1, BEAST_TAUGHT = 2, BEAST_OLD_TOLD = 4 /* (unused since the guest core left runs) */ };
enum { MARK_SERVER = 1, MARK_WARP = 2, MARK_GATE = 4, MARK_NAVI_GATE = 8, MARK_VAULT = 16, MARK_COUNTS = 32 /* the Mystery Data counters */ };

extern Profile profile;

/* The profile still remembers the latest loss for the next new run.
 * Older checkpoints and a run never yet parked see that record directly. */
static inline RunLoss profile_loss(void) {
	RunLoss saved = profile.parked[profile.personal].loss;
	if (saved.kept) return saved;
	return (RunLoss){ profile.echo_depth, profile.echo_foe, profile.echo_hp, profile.echo_max, profile.echo_face, 1 };
}

/* Chaud's clearance (docs/game/rival.md): 1 after a first duel won, 2 once
 * ProtoMan himself has been beaten (the third rung, a third win). */
static inline int rival_clearance(void) { return profile.duel_won >= 3 ? 2 : profile.duel_won >= 1 ? 1 : 0; }

/* Whether NaviCust program `program`'s compression code has been entered in
 * any run, and how many have (issue #50); noted as the NaviCust compresses it. */
bool profile_code_entered(int program);
int profile_codes_entered(void);
void profile_code_note(int program);

void save_init(void);
/* The slot the run's files are in (weekly.h): the week's net's, or the
 * normal one's (false); every save and load after goes to it. */
void save_slot(bool weekly);
bool save_slot_weekly(void);
/* The slot's profile read into `profile` (zero where there is none). */
void profile_load(void);
typedef struct {
	Run run;
	uint32_t recent, frames, played_at;
	const char *place;
	int area;
	bool occupied, readable, home, typed, file_date;
} SavedRun;
/* Title only. Reading the list never changes the run in play. */
void personal_list(SavedRun slots[PERSONAL_RUNS]);
bool personal_start(int slot);
bool personal_resume(int slot);
bool personal_abandon(int slot);
void personal_resumed(void);
/* After a resume or checkpoint, record when this run was played (weekly.c). */
void save_run_played(void);
bool save_run(void);
bool load_run(void);
/* The run load_run read was saved with nine-bit folders where this build's
 * are ten (chip_entry.h): its run.folder and its state's folders are
 * converted once (director_folder.c), and then it is done */
bool save_state_nine(void);
void save_state_nine_done(void);
/* The saved run without loading it (none from before the current save format). */
bool peek_run(Run *out);
/* Deletes the run's save and its game state. */
void save_delete(void);
/* Where the run's checkpoint keeps the game's state. */
void save_state_path(char *out, size_t n);
void profile_save(void);
/* Count a played frame (scene_emu.c) on the next profile save. */
void profile_played_frame(void);
/* A new run from the title: the seed's, or the next seed's where its act 1
 * guardian is the last run's (BlastMan six runs running). */
void run_new_varied(uint32_t seed);
/* The run's end in the profile: one more run played, and in its records
 * the best and the totals, where a typed seed's run counts in none */
void profile_record_run(void);
/* The run just begun: on a seed the player typed (`typed`), or not
 * (issue #915). Saved with the profile's next save. */
void profile_seed_begun(bool typed);
/* Whether the run is one begun on a typed seed: its end opens and counts
 * nothing (docs/game/meta/seeded-runs.md). (Inline: the statistics read it
 * where the tests link no saves) */
static inline bool profile_run_seeded(void) { return profile.seeded_on && profile.seeded_run == run.seed; }

#endif

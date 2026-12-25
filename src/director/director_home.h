/* Home after an act (director_home.c, docs/world/home/), for the director's
 * other parts. */
#ifndef CW_DIRECTOR_HOME_H
#define CW_DIRECTOR_HOME_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "archive_batch.h"
#include "cafe_books.h"
#include "camp.h"   /* (the scenes told between two dives) */
#include "director_courier.h"   /* (Lan's HP's courier, another part) */
#include "director_gate.h"   /* (its Net Square gate, another) */
#include "director_jobs.h"   /* (jobs at home, its other part) */
#include "friends.h"
#include "lab_battle.h"   /* shared by the keeper, sparring and the rescue drill */
#include "patrol.h"
#include "run.h"

/* Whether the exit MegaMan steps on now leads home: an act's guardian
 * deleted, on the act's last layer (not the short net's Nest). */
bool home_due(void);
void partner_home(void);
/* After the greeting, once on the free field before the home checkpoint. */
void home_recover(void);
void den_pond_home(void);
void home_den_visit(void);
void home_den_frame(void);
bool home_in_den(void);
bool home_in_cafe(void);
bool home_in_washroom(void);
void home_friends_begin(bool fresh);
void home_friends_restore(bool home);
void home_friends_frame(void);
void home_friends_describe(FILE *f);
bool home_friends_check(void);
uint32_t home_cafe_keys(uint32_t keys, bool l, bool r);
/* Lan's mother in his house (home_mom.c, docs/world/home/mom.md): a visit
 * home begins, before the house is made; each frame at home; A pressed
 * where home's place answers `says` (NULL: BN6 does), and what is read;
 * whether the TV plays her husband's keynote, which it recorded; and in
 * words, in the house (`mom` what she is at, walks or busy, where), reads
 * only. */
void home_mom_visit(void);
/* His house made anew with all of them at breakfast, as he dreams of that
 * morning, or as the run has it again: the game stands in no room of it */
void home_mom_dreamt(bool on);
void home_mom_frame(void);
const char *home_mom_reads(const char *says);
bool home_mom_records(void);
void home_mom_describe(FILE *f);
/* Lan's bed (home_bed.c, docs/game/dream-land.md): A at it, true where he
 * is asked whether he takes a nap; and each frame at home, true as he lies
 * down. BN6's own words stand where he has nothing to dream of. */
bool home_bed_check(void);
bool home_bed_frame(void);
/* Words begun with Lan or MegaMan turned `way` first, one of the pad's
 * eight, who stays so after them; `face` for unmarked boxes. */
bool home_speak_up(const char *words, int face, int way);
/* The other MegaMan at Lan's HP (home_other.c, docs/game/both-of-them.md):
 * a visit begins, after its map is made; he comes in behind MegaMan, who
 * is held till he stands there, and they speak, true once they do; each
 * frame at home; and in words, whether he is away, at the gate or at the
 * lab and how he got there, the calls he has made and what he remembers. */
void home_other_visit(void);
bool home_other_lands(void);
bool home_other_greets(void);
void home_other_frame(void);
bool home_other_face(void);   /* (he is the one who speaks: his face in the light of director_echo.h's echo_face_ink) */
void home_other_describe(FILE *f);
/* A call of the story's between two dives (home_calls.c), made as MegaMan
 * nears the pink pad: a frame at Lan's HP. */
void home_calls_frame(void);
uint32_t home_den_keys(uint32_t keys, bool a, bool l, bool r);
void home_den_describe(FILE *f);

/* Furnish the homepage and name the current bay on the map. */
bool home_hp_install(int acts);
const char *home_hp_label(void);
/* The exit's warp turned home, the next act's first layer built and
 * `beaten` the guardian deleted on the way: the run's town and Lan's house
 * installed, his PC's jack-in to Lan's HP, Lan's HP with the next act's
 * portals, the first way's to that layer, and the warp to Lan's HP's
 * arrival. False where they cannot be built (the warp goes on into the
 * net). */
bool home_begin(const char *beaten);
/* ... and after a trip back, its exit taken and the run's own layer made
 * again (director.c): home with the trip's words. */
bool home_return(void);
/* ... and at a run's start, the first layer built: the town planned and
 * installed with Lan's house, his PC's jack-in to Lan's HP, the portal to
 * the layer, and Lan at the top of his room's stairs (`abandoned` that the
 * run before was given up, which its people speak of). False where they
 * cannot be built. */
bool home_run_start(bool abandoned);
/* Lan sent to his room at once as a run begins there: the opening was told
 * first */
void home_to_room(void);

/* The next act's ways at home (Lan's HP's portals, docs/world/home/): how many
 * are open, and whether a dark way stands sealed. */
const RunWay *home_ways(int *n, bool *dark_sealed);
/* Portal `k` taken: its way's first layer built where it was another's,
 * and the portal pointed at it; the older portals open again for the next
 * visit. */
bool home_take_way(int k);
/* The act's fork on the ROUTE panel (home_fork.c; docs/game/ways-on.md):
 * whether more than one way leads on, so the pink pad asks. */
bool home_forks(void);
/* ... each frame in Lan's HP while it forks: `on_pad` MegaMan on the pink
 * pad, `may_open` nothing else has him (no talk, no warp). The panel
 * opens once each time he steps on the pad; HOME_FORK_HOLDS while the pad
 * is the fork's (no warp of BN6's), HOME_FORK_TOOK as a row's way was
 * taken and the pink pad's warp began (leave_home) */
enum { HOME_FORK_IDLE, HOME_FORK_HOLDS, HOME_FORK_TOOK };
int home_fork_frame(bool on_pad, bool may_open);
/* ... and the layer that way `k` leads to, made as the warp's screen is
 * black, the pink pad pointed at it (director_leave.c) */
void home_fork_make(int k);
/* MegaMan arrived on the next act's first layer from home: a special
 * route the fork offered spent (run.route_found), and whether its way was
 * the one taken kept for the act's card (run.route_way; docs/game/liberation/special-routes.md,
 * Special routes). */
void home_route_passed(void);
/* The portals lit in Lan's HP (a bit each, lanhp_lit): the pink pad where
 * it is the one way (where the run forks or a way back waits it opens
 * the ROUTE panel, home_fork.c, its own warp off). No link square is lit
 * (docs/game/ways-on.md). And the ways back not yet taken this visit, a
 * bit each by the portal that was theirs: the panel's second page. */
unsigned home_lit(void);
unsigned home_lit_back(void);
/* A in Lan's HP facing the pink pad where it is the one way: MegaMan's
 * words on it; true where a talk began. */
bool home_hp_check(void);
/* The area older portal `k` goes back to (docs/world/home/going-back.md), -1
 * where `k` is none, or taken this visit. */
int home_older(int k);
/* The clock and services the ROUTE panel quotes for the trip. The
 * preview and the trip itself use the same seed. */
int home_next_clock(void);
uint32_t home_back_seed(int depth, int clock);
unsigned home_back_holds(int k);
/* Way back `k` taken: a notch on the Net's clock, the trip's layer
 * built (the older act's band, LAYER_BACK) and its portal pointed at it;
 * the run comes home to its own depth (run.home_depth). False where none
 * could be made. */
bool home_go_back(int k);
/* Whether map (group, number) is home: the run's town, Lan's house or
 * room, or Lan's HP (director_town.c, as the rest below); whether MegaMan
 * is in Lan's HP. */
bool home_map(int group, int number);
bool home_in_hp(void);
/* The Battle Lab's keeper (lab_keeper.h): a visit of Lan's HP begins, his
 * words written and his flag as the profile has him; and each frame at
 * home, the builder opened where his script asked */
void home_lab_visit(void);
void home_lab_frame(void);
/* ... and the Lab's state in words, in Lan's HP: the keeper standing
 * there, the builder up (its page, the foes set, how the visit's last
 * test battle ended, "leaving" while it asks "Leave the Lab?"), its battle
 * fought or its folder edited; reads only */
void home_lab_describe(FILE *f);
/* The sparring HeelNavi (spar.c; docs/world/level-design/virus-battler.md,
 * Practice at home): a visit of Lan's HP begins, his words written and
 * his flag as the profile holds the BtlrCard; each frame at home, his
 * screen opened as his talk asks, and a round picked there fought inside
 * a snapshot, the screen back after it (its keys and picture are
 * director.h's); and in words, in Lan's HP (`spar` heel, none, screen or
 * fighting; on the screen `sparpage` its Battler, `sparat` R/N,
 * `sparmark` the cursor's round's this visit, `sparsays` his word; in a
 * round, BN6's VIRUS LIST as the Battler's), reads only */
void home_spar_visit(void);
void home_spar_frame(void);
void home_spar_describe(FILE *f);
/* The chip archive's Mr.Prog (archive_prog.c, docs/game/meta/archive.md).
 * Install his choices at home and refresh them as the Pack changes.
 * Absent from the week's net. */
void home_archive_visit(void);
bool home_archive_greet(bool taught);
bool home_archive_tells(void);   /* once Lan has asked where his gift came from, before the file opens: true where he does */
bool home_archive_pan(void);
void home_archive_end_pan(void);
/* Once after an act, before the home checkpoint. Only news is restored
 * on CONTINUE, never the action that moved the chips. */
void home_archive_collect(void);
ArchiveReport home_archive_report(void);
void home_archive_resume(ArchiveReport report);
void home_archive_frame(void);
void home_archive_describe(FILE *f);
/* The place's name for the map's label: Lan's HP, his house or room,
 * AsterLand, the Cyber Academy, or the town's. */
const char *home_place_name(void);
/* Whether Lan stands in one of home's indoor places (his house and room,
 * AsterLand, the Cyber Academy). */
bool home_indoors(void);
/* What A reads ahead of Lan where home's place answers instead of BN6
 * (home_places_check); NULL elsewhere. */
const char *home_check(void);
bool house_tv_playing(void);
/* Whether A ahead of Lan talks to a keeper across a counter (AsterLand's
 * clerk and SubChip seller, home_places_counter): their talk's archive and
 * script. */
bool home_counter(uint32_t *archive, int *script);
/* Whether AsterLand's order of this visit is still to make, and the zenny
 * held pays for one. */
bool home_order_open(void);
/* An order made at AsterLand, counted among the run's choices once a visit */
void home_order_watch(void);
/* The way on at home from where Lan or MegaMan stands (way_to's word,
 * way_last its direction, `far` how far): the PC in Lan's room, the room
 * up the house's stairs, the way out of AsterLand and the Academy, home
 * from the town (a town not home: its port), the pink pad in Lan's HP. */
const char *home_way(int *far);
/* L at home: MegaMan's word on that way. */
const char *home_status(void);
/* The town's hour at this visit (director_town_hour). */
enum { HOME_MORNING, HOME_AFTERNOON, HOME_EVENING, HOME_NIGHT };
int home_hour(void);
/* The state in words, at home: BN6's map Lan or MegaMan stands on (its
 * group and number), the portals lit in Lan's HP (ways on, ways back), the layer the way on leads to, the Net's clock, AsterLand's
 * order of the visit (open, made), the courier (waiting, heard, gone) and the
 * town's hour; with them the request's (director_jobs.h) and the Battle
 * Lab's (lab_keeper.h), a request's on a layer too; reads only
 * (home_describe.c, docs/devtools/scenarios.md) */
void home_describe(FILE *f);
/* ... and for the developer (CYBERWORLD_STATE_POS): BN6's map, the jobs'
 * flags, the place's way on or the town's objects near Lan and its port,
 * each lit portal's spot in Lan's HP, the arrow's way (home_describe.c) */
void home_describe_pos(FILE *f);
/* The home's frame: Lan's and MegaMan's words, the portals, and the next
 * layer's arrival; home_entered after the game enters a map (its portals'
 * flags). */
void home_update(void);
/* December outdoors (snow_steps.c), the trail and the first visit. */
void home_snow_update(void);
void home_snow_talk(void);
int home_snow_count(void);
void home_entered(void);

/* A CONTINUE at home, before its state loads: the town and Lan's house
 * installed again, the next layer (built) behind Lan's HP's portal. */
bool home_rebuild(void);
/* ... and after it: Lan or MegaMan entered into the home's map where he
 * stood. */
void home_resume(void);

#endif

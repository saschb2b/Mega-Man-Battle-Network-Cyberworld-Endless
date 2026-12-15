/* The guardian Navis as the boss sequence presents them: name, epithet,
 * mugshot, colour, and what they say, chosen by what they remember of
 * MegaMan (docs/game/bosses/). */
#ifndef CW_GUARDIANS_H
#define CW_GUARDIANS_H

#include <stdbool.h>
#include <stddef.h>

#include "bn5.h"
#include "legend_lines.h"
#include "stage_npc.h"
#include "super_boss.h"

#define GUARDIAN_NO_MUGSHOT -1

typedef struct {
	const char *name;       /* "ElecMan" */
	const char *epithet;    /* "Master of Current" */
	int mugshot;            /* the game's mugshot, GUARDIAN_NO_MUGSHOT for Falzar's Navis */
	int pose;               /* overworld animation shown on the title card, -1 for none */
	unsigned char r, g, b;  /* the title card's accent */
} Guardian;

/* navi index as in the battle's enemy table (1 HeatMan .. 16 ElementMan, 18 Colonel;
 * the super bosses 19 Bass and 20 the Cybeast Gregar, super_boss.h) */
const Guardian *guardian(int navi);
/* Another game's Navis as a territory's guardians (docs/game/bosses/bn5-navis.md, BN5's
 * Navis): BN5's Team Colonel by their AI index there (bn5.h BN5_NAVI_*,
 * Colonel 7 .. ToadMan 12) as navis 24-29 here, each with his own rival
 * record (BN6's Colonel and TomahawkMan are other Navis' copies) */
#define GUARDIAN_OLDER_FIRST 24
#define GUARDIAN_OLDER_LAST  29
static inline bool guardian_older(int navi) { return navi >= GUARDIAN_OLDER_FIRST && navi <= GUARDIAN_OLDER_LAST; }
static inline int guardian_older_ai(int navi) { return navi - GUARDIAN_OLDER_FIRST + BN5_NAVI_COLONEL; }
static inline int guardian_of_older(int ai) { return ai - BN5_NAVI_COLONEL + GUARDIAN_OLDER_FIRST; }
/* BN5's Darkloids, a dark layer's (docs/game/liberation/building/stage-4-darkloids.md): BN5's
 * AI 13-16 (bn5.h BN5_NAVI_SHADEMAN .. BN5_NAVI_COSMOMAN) as navis 30-33
 * here, moved into BN6's engine as its six were (xnavi_bn5.c) and met only
 * on a dark board, no territory's guardian and no Soul's */
#define GUARDIAN_DARKLOID_FIRST 30
#define GUARDIAN_DARKLOID_LAST  33
/* ... and DarkMegaMan, mission 4's Darkloid (docs/multirom/navis.md, DarkMegaMan): no Navi of BN5's Navi tables but a MegaMan
 * of the player's kind (its ids table's type 2, AI 23), moved into BN6's engine as one (xnavi_player.h), navi 23 here (a number
 * of the enemy table's Navis no guardian of BN6's is, its rival record and Profile.lab_navi_versions's byte kept since their first
 * versions, so neither grows), met on a dark board as the four are */
#define GUARDIAN_DARKMEGA 23
static inline bool guardian_darkloid(int navi) {
	return (navi >= GUARDIAN_DARKLOID_FIRST && navi <= GUARDIAN_DARKLOID_LAST) || navi == GUARDIAN_DARKMEGA;
}
/* BN4 Red Sun's Navis (docs/game/tournament.md, The entrants; docs/multirom/bn4-navis.md): the Navi of seat s in BN6's
 * engine (xnavi_recipe.h XN_BN4_*: BN4's V1 id 128 + 4s) as navi GUARDIAN_BN4_FIRST + s here, met once proved
 * (xguardian_bn4.h) as a tournament's round and as the guardian of an area of BN4's (docs/game/bosses/bn4-navis.md) */
#define GUARDIAN_BN4_FIRST 34
#define GUARDIAN_BN4_LAST  58
static inline bool guardian_bn4(int navi) { return navi >= GUARDIAN_BN4_FIRST && navi <= GUARDIAN_BN4_LAST; }
/* ... ColdMan, seat 15 (BN4's V1 id 188), December's guest of BN4's (docs/game/seasons/december.md) */
#define GUARDIAN_BN4_COLDMAN (GUARDIAN_BN4_FIRST + 15)
/* ... LaserMan, seat 20 (BN4's V1 id 208), met in the deep alone where BN4's Undernet dresses it (xguardian_bn4_deep) */
#define GUARDIAN_BN4_LASERMAN (GUARDIAN_BN4_FIRST + 20)
/* ... Duo, seat 24 (BN4's V1 id 224), BN4's last foe: the last act's deep pool alone, never the tournament's, no Navi chip of
 * BN4's (docs/game/bosses/bn4-navis.md, Duo) */
#define GUARDIAN_BN4_DUO (GUARDIAN_BN4_FIRST + 24)
/* ... Bass, seat 13 (BN4_BASS_SEAT: BN4's ShadeMan's, his V1 id 228 past BN4's 25 seats), the deep's alone where BN4's Undernet
 * dresses it, never a tournament's (docs/game/bosses/bn4-navis.md, Where, and how often) */
#define GUARDIAN_BN4_BASS (GUARDIAN_BN4_FIRST + 13)
/* BN5's Nebula Navis of the story, LarkMan and GridMan (BN5's AI 17-18, bn5.h BN5_NAVI_LARKMAN and BN5_NAVI_GRIDMAN) as navis
 * 65-66 here, moved into BN6's engine (seats 17-18, docs/multirom/navis.md), a rival record each (rivals.sav's fifth version):
 * no Soul, met in the deep's pool of BN5's guardians alone (the owner's call of 12 November 2026, docs/game/bosses/bn5-navis.md,
 * How often) */
#define GUARDIAN_NEBULA_FIRST 65
#define GUARDIAN_NEBULA_LAST  66
static inline bool guardian_nebula(int navi) { return navi >= GUARDIAN_NEBULA_FIRST && navi <= GUARDIAN_NEBULA_LAST; }
/* BN5's Bass (BN5's AI 19, bn5.h BN5_NAVI_BASS) as navi 21 here, moved into BN6's engine (seat 19, docs/multirom/navis.md,
 * Bass): 21-23 the numbers no guardian held, inside rivals.sav's and Profile.lab_navi_versions's room, so his record needs no
 * new version; no Soul, one of the older Net's legends (guardian_legend below, docs/game/bosses/legends.md), in no pool.
 * BN6's own Bass, the super boss, stays navi 19 */
#define GUARDIAN_BN5_BASS 21
static inline bool guardian_bn5_bass(int navi) { return navi == GUARDIAN_BN5_BASS; }
/* BN5's last boss, Nebula Grey (BN5's AI 20, bn5.h BN5_NAVI_NEBULA_GREY), as navi 22 here, moved into BN6's engine (seat 21,
 * docs/multirom/navis.md, Nebula Grey): one of 21-23, the numbers no guardian held, inside rivals.sav's and
 * Profile.lab_navi_versions's room; no Soul, the guardian of the run's last act where BN5 dresses the Graveyard as its Nebula Area, in
 * half those runs (docs/game/bosses/bn5-navis.md, Nebula Grey), fought to BN5's Final Battle */
#define GUARDIAN_NEBULA_GREY 22
static inline bool guardian_nebula_grey(int navi) { return navi == GUARDIAN_NEBULA_GREY; }
/* ... his battle's song: BN5's Final Battle's slot where it is copied in (the layer's songs, director_layer.c), else 0, the
 * area's boss theme */
extern int guardian_nebula_grey_song;
/* BN5's Team ProtoMan (docs/game/team-protoman.md): BN5's AI 1-6 (bn5.h BN5_NAVI_PROTOMAN .. BN5_NAVI_MEDDY) as navis 59-64
 * here, a rival record each (rivals.sav's fourth version), each Soul held by its form (souls.h, souls_team_held); each his
 * Team Colonel partner's second guardian by a coin from act 2, and in the deep's pool (xguardian.h, xguardian_partner),
 * once moved into BN6's engine (ProtoMan's own as DarkProto, Colonel's partner) */
#define GUARDIAN_TEAM_FIRST 59
#define GUARDIAN_TEAM_LAST  64
static inline bool guardian_team(int navi) { return navi >= GUARDIAN_TEAM_FIRST && navi <= GUARDIAN_TEAM_LAST; }
/* ... the older Net's legends (docs/game/bosses/legends.md; legend.h LEGEND_*): BN5's Bass 21, Nebula Grey 22, BN4's Bass 47
 * (his seat 13), Duo 58 (seat 24), offered at the deep forks alone, in no pool */
static inline bool guardian_legend(int navi) { return navi == GUARDIAN_BN5_BASS || navi == GUARDIAN_NEBULA_GREY || navi == GUARDIAN_BN4_FIRST + 13 || navi == GUARDIAN_BN4_FIRST + 24; }
/* ... an older net's Navi a territory's guardian may be, BN5's six, Nebula's two, Team ProtoMan's or BN4's (xguardian.h:
 * fought at his moved ids, at the version his act's band takes) */
static inline bool guardian_moved(int navi) {
	return guardian_older(navi) || guardian_bn4(navi) || guardian_nebula(navi) || guardian_team(navi) || guardian_bn5_bass(navi) ||
		guardian_nebula_grey(navi);
}
/* ... BN5's AI index of one of its Navis here (the six, a Darkloid, Team ProtoMan's or Nebula's two), -1 another's (DarkMegaMan
 * none: his AI index is the player kind's) */
static inline int guardian_bn5_ai(int navi) {
	return guardian_team(navi) ? navi - GUARDIAN_TEAM_FIRST + BN5_NAVI_PROTOMAN : guardian_older(navi) ? guardian_older_ai(navi) : guardian_darkloid(navi) && navi != GUARDIAN_DARKMEGA ? navi - GUARDIAN_DARKLOID_FIRST + BN5_NAVI_SHADEMAN
		: guardian_nebula(navi) ? navi - GUARDIAN_NEBULA_FIRST + BN5_NAVI_LARKMAN : guardian_bn5_bass(navi) ? BN5_NAVI_BASS
		: guardian_nebula_grey(navi) ? BN5_NAVI_NEBULA_GREY : -1;
}
/* His overworld sprite and mugshot in his game's lists 6 and 8 (the same
 * number), 0 for none: BN5's six and its Darkloids (Team ProtoMan's, whom
 * Team Colonel's ROM draws none of, none: they stand in a HeelNavi's body
 * and speak without a face, as Nebula's two) */
int guardian_older_sprite(int navi);
/* ElementMan, whose element changes as he fights: none of his answers his
 * every form (bn6f: no element in his stats or traits) */
#define GUARDIAN_ELEMENTMAN 16

/* Before the battle: the story beat that fits first (first meeting, a
 * rematch, revenge for a loss, a stronger version), then variety by how
 * often they met; MegaMan and Lan's part in it, and the battle's call.
 * `version` 0-2 as make_boss sets it. Chat boxes split by '|', speaker
 * marks as ta_talk reads them; unmarked boxes are the guardian's. */
const char *guardian_intro(int navi, int version, int biome);
/* After MegaMan wins. */
const char *guardian_defeat(int navi);
/* What MegaMan knows of a guardian's way of fighting, said on its layer
 * before the arena (a playtester met EraseMan's ghosts and his erasing
 * blow unwarned); NULL where there is nothing to add. */
const char *guardian_tip(int navi);
/* Whether Dad mails guardian `navi`'s tip as his battle data (BN6's own,
 * 1-18 but the Secret Area's 17): then the mail is its channel, and L says
 * only guardian_warning's. */
bool guardian_mailed(int navi);
/* The one box of a mailed guardian's tip that L still says on his layer,
 * a move that deletes MegaMan unwarned (EraseMan's, DiveMan's); NULL for
 * the rest. */
const char *guardian_warning(int navi);
/* ProtoMan's terms for the netbattle past an act's guardian, as ta_duel
 * shows them: the stake said (BN6 deletes MegaMan in a netbattle as
 * anywhere, its GAME OVER from inside the battle), and how he fights,
 * which MegaMan knows of his rival (a playtester asked for his tells after
 * a hand against him). Into `out`; the length they take, which
 * GUARDIAN_TERMS_MAX holds. */
#define GUARDIAN_TERMS_MAX 512
int guardian_netbattle_terms(char *out, size_t n);
/* What the net says of guardian `navi` (the clause after "Word is, "), for
 * a bystander to pass on where MegaMan has never battled him: true, vague,
 * no moves (docs/game/meta/what-megaman-knows.md). NULL for none. */
const char *guardian_rumor(int navi);
/* Whether MegaMan knows guardian `navi`: they have battled him, in any
 * run (rivals.sav). Before that he names him nowhere, and briefs none of
 * his moves. */
bool guardian_known(int navi);
/* Whether MegaMan has met guardian `navi`, in any run: stood before him,
 * his title card the reveal (rivals.sav's meetings, counted as the
 * staging begins), whether or not a battle ended. His name is known from
 * then on, his moves only once known (docs/game/meta/what-megaman-knows.md). */
bool guardian_met(int navi);
/* Standing before him in the arena or a tournament round: keep the
 * meeting and its version for the Lab, independently of the result. */
void guardian_meet(int navi, int version);
/* A guardian's overworld sprite (list 6), where Gregar has one; else a
 * HeelNavi's (Falzar's Navis, who stand in their battle sprites instead:
 * guardian_body). */
#define GUARDIAN_HEEL_SPRITE 0x43
int guardian_sprite(int navi);
/* How guardian `navi` stands on the net facing `face` (the overworld's
 * eighths: 1 up-right, 3 down-right, 5 down-left, 7 up-left). */
NpcBody guardian_body(int navi, int face);
/* ... and a super boss's (Bass, the Cybeast's beast; docs/game/bosses/super-bosses.md, Super
 * bosses), with his pose and what he stands in after it */
SuperBody super_body(int navi, int face);
/* The eighths that face across the screen */
enum { GUARDIAN_FACE_RIGHT = 2, GUARDIAN_FACE_LEFT = 6 };
/* How far MegaMan stands off a guardian, world units on both axes (twice as
 * many pixels across the screen: a world unit is a pixel across and half
 * of one up or down). Leave room for a giant's head and hands. */
#define GUARDIAN_STAND       24
#define GUARDIAN_STAND_SUPER 28
#define GUARDIAN_STAND_DUO   44
#define GUARDIAN_STAND_GIANT 54
static inline bool guardian_giant(int navi) {
	return guardian_nebula_grey(navi) || navi == GUARDIAN_BN4_DUO || navi == SUPER_CYBEAST;
}
/* Gregar and the four legends play their multipart battle sprites.
 * BN6's Bass has his own cloak throw on the map. */
static inline bool guardian_battle_body(int navi) { return super_grand(navi) && navi != SUPER_BASS; }
static inline int guardian_spread(int navi) {
	if (navi == GUARDIAN_BN4_DUO) return GUARDIAN_STAND_DUO;
	if (guardian_giant(navi)) return GUARDIAN_STAND_GIANT;
	return super_grand(navi) ? GUARDIAN_STAND_SUPER : GUARDIAN_STAND;
}
/* Where MegaMan meets a guardian in his arena (docs/game/bosses/sequence.md, the
 * sequence): beside him on the screen and at his height, `spread` world
 * units off on both axes (GUARDIAN_STAND), on the side the arena's bridge
 * comes in from (`arena_dir`, the grid direction from the antechamber in,
 * net_shapes.h), so the chat box under them covers neither, whichever way
 * the arena is entered: into (*sx, *sy) from the guardian's world
 * (gx, gy). Returns the eighth MegaMan faces there, toward him; the
 * guardian faces back, (face + 4) & 7. */
int guardian_stand(int arena_dir, int gx, int gy, int spread, int *sx, int *sy);
/* The face a guardian speaks with: his mugshot, or the one set for him
 * (Falzar's Navis, whose faces Gregar lacks: a portrait, portrait.c), else
 * none. */
int guardian_face(int navi);
void guardian_set_face(int navi, int face);

/* The area a guardian keeps, for the title card ("Central Area"). */
const char *guardian_area_name(int biome);
/* The fixed BN6 area name, independent of the currently loaded run's seed. */
const char *guardian_area_original_name(int biome);
/* The same in a sentence, with its article ("the Graveyard"), for the
 * layer's kind `side` (LAYER_UNDERNET and LAYER_SECRET name their own). */
const char *guardian_area_in_text(int biome, int side);
/* Whether another game's area draws `biome` in this run (its battles the
 * older net's). */
bool guardian_area_older(int biome);
/* Its name in nine letters at most, for the PET's PLACE beside the layer
 * ("JudgeTree 12"). */
const char *guardian_area_short(int biome);
/* ... BN6's own for the area, whatever draws it in this run */
const char *guardian_area_original_short(int biome);
/* A line under an area's name on its title card. */
const char *guardian_area_motto(int biome);

/* (guardian_lines.c) MegaMan on an older net guardian's Soul */
const char *guardian_soul_words(int navi, int kind, bool held, const char *chip, bool form);

#endif

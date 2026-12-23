/* The BtlrCard opens a garden of its own from Lan's HP. */
#ifndef CW_DEN_H
#define CW_DEN_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "director_folder.h"
#include "jukebox_text.h"
#include "gfx.h"
#include "partner.h"

enum { DEN_PLAY, DEN_TEAM, DEN_STORY, DEN_GROW, DEN_ACTIONS };
typedef struct {
	uint32_t pending;
	int ai, ticks, count;
	Anim pet;
	char name[32];
} DenArrival;
typedef struct {
	uint64_t last;
	PartnerRecovery hp;
	int ticks, palette;
	Anim pet;
} DenRecovery;
typedef struct {
	DenArrival arrival;
	DenRecovery recovery;
	PartnerPlace place;
	bool up, editing, visible, concert, turns;
	bool listening, theme, beach;
	bool bank, game, guide, cabinet;
	int float_time, phase, news;
	uint32_t layer;
	const JukeSong *recording, *playing;
	int taken, beat, loud, silent, dancer;
	int ai, action, code, ticks, play, joined;
	int page, goal, row, food, pick, fed, from, scene, shine;
	uint32_t was, release;
	Anim pet;
} Den;
extern Den den;
enum { DEN_CARD, DEN_GOALS, DEN_PACK, DEN_GIVE, DEN_TRANSFORM };
enum { GROW_CARE, GROW_FOOD, GROW_FEAT, GROW_CHANGE, GROW_ROWS };
typedef struct { uint16_t id; uint8_t code, count; } DenSpare;
const DenSpare *den_spare(int i);
int den_goal(int ai);
bool den_edible(int id);
int den_favorite(int ai);
void den_grow_open(void);
void den_grow_keys(uint32_t now);
void den_grow_draw(int x, int y);
void den_grow_describe(FILE *f);
void den_evolve_keys(uint32_t now);
void den_evolve_draw(int x, int y);
void den_info(int x, int y, const char *title, const char *line);
/* A page of the Den on the PET's screen under `title`; on the week's dive
 * the band says beside it whose Den this is, where the title leaves room */
void den_screen(int x, int y, const char *title);
/* How long the BtlrCard and all that is raised with it lasts, in small
 * capitals: the week's dive's as long as the dive. NULL in a run of the
 * player's own, whose card is theirs for good */
const char *den_lasts(void);
const char *den_goal_note(char *s, size_t n);
void den_music_leave(void);
/* The PET's player (pet_player.h) with the recordings the profile holds,
 * the week's net's its own; every one there is for the release pictures */
void den_music_load(void);
void den_music_open(bool garden);
/* The garden's own song off while the PET's is tried there, and on again */
void den_music_break(bool quiet);
void den_music_start(const JukeSong *song);
void den_music_station(int x, int y, int time);
enum { DEN_BUILDER, DEN_DANCER, DEN_SLEEPY, DEN_CURIOUS, DEN_SOCIAL };
int den_trait(int ai);
const char *den_mood(int ai);
void den_pet_portrait(int x, int y, int size, int pal, int alpha);
int den_near_game(void);
const char *den_game_name(int ai);
void den_game_open(int ai);
void den_game_keys(uint32_t keys);
void den_game_draw(int x, int y);
void den_game_describe(FILE *f);
void den_pond_frame(int u, int v);
void den_pond_play(void);
void den_pond_draw(int u, int v, const Anim *toy, const Anim *glint);
void den_pond_hints(int x, int y);
const char *den_pond_status(void);
const char *den_pond_label(void);
void den_garden_view(SDL_Rect src, SDL_Rect dst, bool night);
enum { TEAM_LOCK = 20, TEAM_LAND = 38, TEAM_DONE = 142 };
void den_team_draw(int x, int y);
void den_team_note(char *s, size_t n);
const char *den_destination(void);
void den_scan(SDL_Rect r, int t);
void den_arrival_frame(void);
void den_arrival_draw(void);
void den_arrival_describe(FILE *f);
void den_music_frame(void);
void den_music_tick(uint32_t keys);
void den_music_remember(void);
void den_music_describe(FILE *f);
void den_walk_begin(void);
void den_walk_frame(void);
void den_walk_draw(void);
void den_walk_describe(FILE *f);
void den_stop_play(void);
void den_whistle(void);
void den_toss_or_pat(int ai);
void den_walk_play(int ai);
int den_nearest(void);
const char *den_note(char *line, size_t n, const PartnerTrip *t, const PartnerHistory *h);
#endif

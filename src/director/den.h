/* The BtlrCard opens a garden of its own from Lan's HP. */
#ifndef CW_DEN_H
#define CW_DEN_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "jukebox_text.h"
#include "gfx.h"
#include "partner.h"

enum { DEN_PLAY, DEN_TEAM, DEN_STORY, DEN_ACTIONS };
typedef struct {
	bool up, editing, visible, concert, turns;
	bool listening, show_find;
	bool bank, game, guide, cabinet;
	int float_time, hits, phase, pulse, misses, smile, news;
	uint32_t layer;
	const JukeSong *recording, *playing;
	int find_time, taken, beat, loud, silent, dancer;
	int ai, action, code, ticks, play, joined, flash;
	uint32_t was, release;
	Anim pet;
} Den;
extern Den den;
void den_grown(void);
void den_music_open(bool garden);
void den_music_start(const JukeSong *song);
void den_music_station(int x, int y, int time);
enum { DEN_BUILDER, DEN_DANCER, DEN_SLEEPY, DEN_CURIOUS, DEN_SOCIAL };
int den_trait(int ai);
const char *den_mood(int ai);
void den_pond_frame(int u, int v);
void den_pond_play(void);
void den_pond_keys(uint32_t now);
void den_pond_draw(int u, int v, const Anim *toy, const Anim *glint);
void den_pond_hints(int x, int y);
const char *den_pond_status(void);
const char *den_pond_label(void);
void den_music_frame(void);
void den_music_news(void);
void den_music_stop(void);
void den_music_tick(uint32_t keys);
void den_music_remember(void);
void den_music_describe(FILE *f);
void den_walk_begin(void);
void den_walk_frame(void);
void den_walk_draw(void);
void den_stop_play(void);
void den_whistle(void);
void den_toss_or_pat(int ai);
void den_walk_play(int ai);
int den_nearest(void);
const char *den_note(char *line, size_t n, const PartnerTrip *t, const PartnerHistory *h);
#endif

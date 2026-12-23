/* Personal achievements, docs/game/meta/achievements.md. A bit can only
 * be set once, even across a checkpoint replay or a switch of run slots. */
#ifndef CW_ACHIEVEMENTS_H
#define CW_ACHIEVEMENTS_H

#include <stdbool.h>
#include <stdint.h>
#include "achievement_view.h"

typedef struct {
	uint32_t earned[2], seen[2], jobs;
	uint32_t pinned;  /* permanent ID plus one, zero for none */
} Achievements;

/* IDs 64 to 127, at the profile's end */
typedef struct { uint32_t earned[2], seen[2]; } AchievementsMore;

/* The friends' Emblems, AC_FRIENDS and up: their bits, what they have come
 * to and the file they are kept in are the friends' (src/world/friends.c),
 * who hand them over as it is first read. Without (NULL) the log has no page
 * of theirs. */
typedef struct {
	uint32_t *earned, *seen;
	int (*value)(int id);
	void (*save)(void), (*load)(void);
} FriendEmblems;
void achievement_friends(const FriendEmblems *store);

/* The profile read, or read again under a game that goes on (a backup put
 * back): the friends' file with it */
void achievements_loaded(void);
void achievements_refresh(bool loading);
void achievement_earn(int id);
/* While a run has the field: its depth counts before its end records it */
void achievement_dive(void);
void achievement_win(int folder, int trips, int threat);
void achievement_paid(int kind);
bool achievement_filed(int kind);
/* A field battle won: HP lost, frames, BN6's Busting LV, the enemy's
 * panels left (-1 not known) and whether he ended it in Full Synchro */
typedef struct { int lost, frames, rank, ground; bool synchro; } AchievementBattle;
void achievement_battle(const AchievementBattle *won);
/* A guardian deleted: MegaMan's HP, his max, frames, and the battle form
 * he stood in (BN6_BATTLE_FORM) */
void achievement_guardian(int hp, int max_hp, int frames, int form);

#endif

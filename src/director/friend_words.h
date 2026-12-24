#ifndef CW_FRIEND_WORDS_H
#define CW_FRIEND_WORDS_H

#include <stddef.h>
#include <stdbool.h>
#include "friends.h"

enum FriendScene {
	HELLO, WALK, AT_BIRD, OUTING, OUTING_AGAIN, WRONG_TURN, SCHOOL_PLAN, SHOW_UP, PLANS, BOTH, GROUP,
	COUNTER, BREAK_MENU, DRINK, BOOK, RESERVED, GREET, FIRST_GAME, USUAL, TRUST, THANKS, QUIET, CHANGE,
	PLAY, GAME_END, FOLLOW, EXIT_HINT, CATCH_UP, RADIO, HELP, PRACTISE, WASH_LEFT, WASH_RIGHT, WASH_HINT,
	TAKE_ORDER
};

typedef struct {
	int face;
	const char *line;
	const char *option[3];
} FriendTalk;

typedef struct {
	const char *call, *question, *option[2], *reply[2], *reunion[2], *cafe[2], *later[2];
} FriendDuty;
extern const FriendDuty friend_duty[FRIEND_COUNT];

const char *friend_name(int who);
enum WindCall {
	WIND_READY, WIND_GUST, WIND_STEADY, WIND_CAUTION, WIND_HIGH, WIND_MIDDLE, WIND_LOW,
	WIND_CLEAR, WIND_LAST, WIND_WIN, WIND_LOSS
};
const char *friend_wind(enum WindCall call);
enum CrewCall { CREW_READY, CREW_PUMP, CREW_BLOCK, CREW_MISS, CREW_AIM, CREW_ONE, CREW_TWO, CREW_SAFE };
const char *friend_crew(enum CrewCall call);
FriendTalk friend_words(enum FriendScene scene, int who, int value);
void friend_note(char *out, size_t n);
const char *friend_club_letter(void);
const char *friend_patrol_letter(void);
/* patrol_words.c: GutsMan's word on the last rescue, and class 6-1's count */
const char *friend_rescue_news(void);
const char *friend_rescue_count(void);
/* duty.c: what one of the other four tells after a job on a dive, and
 * their operator in town. NULL where there is nothing new */
const char *friend_dive_news(int who);
const char *friend_dive_word(int who);
void friend_dive_said(int who);   /* (their operator has begun to) */
/* ... and what is no job's: Mayl, once somebody nobody knows has rung her,
 * and Yai of the letterbox it went to first */
const char *friend_unknown_words(int who);
const char *friend_parcel(int who, bool packed);

#endif

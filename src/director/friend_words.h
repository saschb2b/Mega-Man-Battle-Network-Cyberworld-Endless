#ifndef CW_FRIEND_WORDS_H
#define CW_FRIEND_WORDS_H

#include <stddef.h>
#include <stdbool.h>
#include "friends.h"

enum FriendScene {
	HELLO, WALK, AT_BIRD, OUTING, OUTING_AGAIN, WRONG_TURN, SCHOOL_PLAN, SHOW_UP, PLANS, BOTH, GROUP,
	COUNTER, DRINK, BOOK, RESERVED, GREET, FIRST_GAME, USUAL, TRUST, THANKS, QUIET, CHANGE,
	PLAY, TAG, TAG_RUN, TAG_END, SLIDE, SLIDE_END, FOLLOW, EXIT_HINT, CATCH_UP, RADIO, HELP, PRACTISE
};

typedef struct {
	int face;
	const char *line;
	const char *option[3];
} FriendTalk;

const char *friend_name(int who);
FriendTalk friend_words(enum FriendScene scene, int who, int value);
void friend_note(char *out, size_t n);

#endif

/* The run's story beats (story_words.c), for the director's other parts. */
#ifndef CW_STORY_WORDS_H
#define CW_STORY_WORDS_H

#include <stdbool.h>

void beat_said(void);
void arrival_words(void);
void area_card(void);
void clear_card(void);
/* `ending`: the base camp's ending follows (camp.h), which says the rest */
const char *final_words(bool ending);
const char *mail_words(int navi);
const char *bass_call_words(int call);
const char *secret_call_words(void);
const char *den_call_words(void);
/* A tournament's round over its Navi's name on his title card (0, 1, 2
 * the final) */
const char *bracket_round_label(int round);

#endif

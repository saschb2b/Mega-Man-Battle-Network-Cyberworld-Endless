/* The run's story beats (story_words.c), for the director's other parts. */
#ifndef CW_STORY_WORDS_H
#define CW_STORY_WORDS_H

void beat_said(void);
void arrival_words(void);
void area_card(void);
void clear_card(void);
const char *final_words(void);
const char *mail_words(int navi);
const char *secret_call_words(void);
const char *den_call_words(void);
/* A tournament's round over its Navi's name on his title card (0, 1, 2
 * the final) */
const char *bracket_round_label(int round);
/* MegaMan's words at an arena's door that offers the tournament
 * (docs/game/tournament.md, The question), its final `final` by name (NULL
 * where MegaMan does not know him), and his question (talk_ask's) */
const char *bracket_ask_words(const char *final);
const char *bracket_question(void);

#endif

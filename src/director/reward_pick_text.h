/* The reward pick's words (reward_pick_text.c): each screen's name, and
 * what its information box says of the row under the cursor. */
#ifndef CW_REWARD_PICK_TEXT_H
#define CW_REWARD_PICK_TEXT_H

#include <stdbool.h>
#include <stddef.h>

/* The screen's name on its band, by pick (PICK_*) */
const char *reward_pick_title(int kind);
/* The information box's label */
const char *reward_pick_label(void);
/* A program's part, on the information box's tag as KeyItem's: a
 * program part, a plus part or either (NAVI_*) */
const char *reward_pick_part(int part);
/* The box of what MegaMan holds of a choice, BN6's shops' label for it */
const char *reward_pick_items(void);
/* A chip new to the Library, marked on its row as E-Mail marks a new mail */
const char *reward_pick_new(void);
/* The gift's Navigator, reroll strip and HP preview. */
const char *reward_pick_speaker(void);
const char *reward_pick_roll(void);
const char *reward_pick_final(void);
const char *reward_pick_support(void);
const char *reward_pick_question(void);
const char *reward_pick_answer(bool yes);
const char *reward_pick_source(bool archived);
void reward_pick_odds(char *out, size_t n, int room);
void reward_pick_hp_value(char *out, size_t n, int gain);
void reward_pick_hp_info(char *out, size_t n, int gain, int max_hp);
void reward_pick_skip_info(char *out, size_t n, int frags);
/* The workshop's: the BugFrags MegaMan has, over the prices, a program's
 * blocks, and the information box's: the program the board has room for
 * once this one is compressed (NULL: this one itself), or the work under
 * way */
const char *reward_pick_purse(void);
const char *reward_pick_blocks(void);
const char *reward_pick_compress(void);
const char *reward_pick_working(void);
void reward_pick_room_for(char *out, size_t n, const char *program);
/* The skip's row and HPMemory's row */
const char *reward_pick_skip_name(void);
const char *reward_pick_hp_name(void);

#endif

/* The other MegaMan between two runs (docs/game/both-of-them.md): he waits
 * where the last endless run was lost, until one brings him home to Dad's
 * lab. What the profile keeps of that; what he says is other_words.h's. */
#ifndef CW_OTHER_MEGA_H
#define CW_OTHER_MEGA_H

#include <stdbool.h>

/* How he came home: MegaMan sent him some of his HP, or he didn't and got
 * him back from the core. */
enum OtherHome { OTHER_AWAY, OTHER_HELPED, OTHER_LEFT };
int other_home(void);
/* Whether this run can bring him home: he is out there, the lab has seen
 * where (camp.h's CAMP_CALLING), and the story is told in it. */
bool other_waits(void);
/* ... or he is home, and who calls down there in his voice is not him */
bool other_voice(void);

/* He called, MegaMan at `left` HP, and got `sent` of it. He remembers. */
void other_lent(int left, int sent);
void other_numbers(int *left, int *sent);
/* ... so the next time they know what it is */
bool other_called(void);
/* An endless run is lost: whether to him, in the core's hands. */
void other_fell(bool to_him);
bool other_turned(void);

/* He is home, by `how`, once and for all. */
void other_came(int how);
/* ... with MegaMan at Lan's HP, till he has been seen at the lab */
bool other_at_the_gate(void);

/* The call he makes this visit, NULL none (one a run at most, each once,
 * from the run after the one that brought him home on), and that he did. */
const char *other_rings(void);
void other_rang(void);

#endif

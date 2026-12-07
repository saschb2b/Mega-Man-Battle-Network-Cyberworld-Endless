/* a_reach.h. How far A answers on the Net. */
#include "a_reach.h"

#include <string.h>

static bool wide_reach;

void reach_wide_set(bool wide) { wide_reach = wide; }
bool reach_wide(void) { return wide_reach; }

const char *reach_word(bool wide) { return wide ? "wide" : "bn6"; }

bool reach_read(const char *word) { return !strcmp(word, "wide") || !strcmp(word, "on"); }

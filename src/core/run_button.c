/* run_button.h. Which button BN6's run is held with on the field. */
#include "run_button.h"

#include <string.h>

static bool always_run;

void run_always_set(bool always) { always_run = always; }
bool run_always(void) { return always_run; }

const char *run_word(bool always) { return always ? "always" : "hold_b"; }

bool run_read(const char *word) { return !strcmp(word, "always") || !strcmp(word, "on"); }

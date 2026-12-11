/* field_buttons.h. Which button BN6's run is held with on the field, and
 * how far A answers on the Net. */
#include "field_buttons.h"

#include <string.h>

/* (each choice: its word in settings.ini, the second the one it turns on) */
static bool always_run, wide_reach, simple_realop_hud;

void run_always_set(bool always) { always_run = always; }
bool run_always(void) { return always_run; }
const char *run_word(bool always) { return always ? "always" : "hold_b"; }
bool run_read(const char *word) { return !strcmp(word, "always") || !strcmp(word, "on"); }

void reach_wide_set(bool wide) { wide_reach = wide; }
bool reach_wide(void) { return wide_reach; }
const char *reach_word(bool wide) { return wide ? "wide" : "bn6"; }
bool reach_read(const char *word) { return !strcmp(word, "wide") || !strcmp(word, "on"); }

void realop_hud_simple_set(bool simple) { simple_realop_hud = simple; }
bool realop_hud_simple(void) { return simple_realop_hud; }
const char *realop_hud_word(bool simple) { return simple ? "simple" : "detailed"; }
bool realop_hud_read(const char *word) { return !strcmp(word, "simple") || !strcmp(word, "minimal") || !strcmp(word, "on"); }

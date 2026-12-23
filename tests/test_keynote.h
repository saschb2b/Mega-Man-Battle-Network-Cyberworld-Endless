/* ROM-free checks of what SciLab's keynote says (src/director/
 * keynote_words.c): each part of it through `talk`, test_core.c's check of
 * a chat box's text, and its two counts against what is really there, the
 * Emblems and BN6's songs in the Jukebox; their failure count. */
#ifndef CW_TEST_KEYNOTE_H
#define CW_TEST_KEYNOTE_H

int test_keynote(void (*talk)(const char *what, const char *s));

#endif

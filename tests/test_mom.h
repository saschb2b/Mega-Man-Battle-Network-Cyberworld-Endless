/* ROM-free checks of what Lan's mother says at home (src/director/
 * mom_words.c): every line of it through `talk`, test_core.c's check of a
 * chat box's text, at each hour, after each kind of dive and with each
 * guardian's name in it; and that the base camp's story comes first where
 * his father has called; their failure count. */
#ifndef CW_TEST_MOM_H
#define CW_TEST_MOM_H

int test_mom(void (*talk)(const char *what, const char *s));

#endif

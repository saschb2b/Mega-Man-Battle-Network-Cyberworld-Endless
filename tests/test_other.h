/* ROM-free checks of what the other MegaMan says (src/director/
 * echo_words.c on a layer, other_words.c on the way home and on the
 * phone), and of whoever has his words once he is home: every line of it
 * through `talk`, test_core.c's check of a chat box's text and of a
 * breath's length, in each state of the story he can be met in; that the
 * face is the right one's, and is painted (src/director/echo_face.c)
 * whatever map is under the box. Their failure count. */
#ifndef CW_TEST_OTHER_H
#define CW_TEST_OTHER_H

int test_other(void (*talk)(const char *what, const char *s));

#endif

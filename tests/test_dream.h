/* ROM-free checks of Dream Land (src/director/dream_words.c, the scenes'
 * tables beside it): every scene has a name, and what Lan mumbles of it is
 * said in it word for word; what is said at his bed goes through `talk`,
 * test_core.c's check of a chat box's text. And that a scene's beats are
 * told from their first to their last. Their failure count. */
#ifndef CW_TEST_DREAM_H
#define CW_TEST_DREAM_H

int test_dream(void (*talk)(const char *what, const char *s));

#endif

/* Chaud's lines (duel_words.c), for the director's other parts. */
#ifndef CW_DUEL_WORDS_H
#define CW_DUEL_WORDS_H

#include <stdbool.h>
#include <stddef.h>

const char *duel_call_words(void);
void duel_called(void);   /* (that call has begun) */
void verdict_words(char *out, size_t size, int previous, bool promoted);

#endif

/* What Central Town's people say of the run and the runs (town_words.c,
 * docs/world/home/town-remembers.md), for town.c. */
#ifndef CW_TOWN_WORDS_H
#define CW_TOWN_WORDS_H

/* The words of the person of sprite list `cat`'s `sprite` at this visit
 * home: the run's news, its progress, the runs before it, where they have
 * a line of their own; else `place_line`, what is said where they stand. */
const char *town_folk_words(int cat, int sprite, const char *place_line);
/* The guardian (guardians.h) deleted at the act just done, and his area;
 * 0 at the run's start: the news at home. */
int town_news_guardian(int *biome);

#endif

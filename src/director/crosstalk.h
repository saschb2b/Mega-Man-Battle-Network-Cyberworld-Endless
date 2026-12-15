/* The radio crossing, docs/game/crosstalk.md. */
#ifndef CW_CROSSTALK_H
#define CW_CROSSTALK_H
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
bool crosstalk_sample(void);
bool crosstalk_available(int depth);
bool crosstalk_offer(int side);
void crosstalk_enter(void);
void crosstalk_begin(void);
void crosstalk_resume(void);
void crosstalk_stop(void);
void crosstalk_update(void);
void crosstalk_over(bool won);
bool crosstalk_shut(void);
bool crosstalk_goal(int *x, int *y);
int crosstalk_pending(void);
void crosstalk_describe(FILE *f);
#endif

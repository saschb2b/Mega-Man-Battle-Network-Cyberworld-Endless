/* The personal Navi Log, opened from the title, Records or the PET. */
#ifndef CW_NAVI_LOG_H
#define CW_NAVI_LOG_H

#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct {
	int page, row, count, age;
} EmblemNotice;

void navi_log_open(int navigator);
void navi_log_open_notice(int navigator, const EmblemNotice *notice);
void emblem_notice_tick(EmblemNotice *notice);
/* ... in the middle of `in` */
void emblem_notice_draw(const EmblemNotice *notice, SDL_Rect in);
enum { EMBLEM_NOTICE_H = 27, EMBLEM_NOTICE_FRAMES = 180 };
bool navi_log_shown(void);
void navi_log_close(void);
void navi_log_update(void);
void navi_log_tap(int x, int y);
void navi_log_draw(void);
void navi_log_describe(FILE *f);

#endif

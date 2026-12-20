/* The personal Navi Log, opened from the title, Records or the PET. */
#ifndef CW_NAVI_LOG_H
#define CW_NAVI_LOG_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
	int page, row, count, age;
} EmblemNotice;

void navi_log_open(int navigator);
void navi_log_open_notice(int navigator, const EmblemNotice *notice);
void emblem_notice_tick(EmblemNotice *notice);
void emblem_notice_draw(const EmblemNotice *notice, int x, int y, int hold);
int emblem_notice_width(const EmblemNotice *notice, bool field);
enum { EMBLEM_NOTICE_H = 27, EMBLEM_HOLD = 18, EMBLEM_NOTICE_FRAMES = 180 };
bool navi_log_shown(void);
void navi_log_close(void);
void navi_log_update(void);
void navi_log_tap(int x, int y);
void navi_log_draw(void);
void navi_log_describe(FILE *f);

#endif

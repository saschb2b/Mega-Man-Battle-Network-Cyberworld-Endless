/* The personal checkpoints under CONTINUE and Options > Game > Runs. */
#ifndef CW_TITLE_RUNS_H
#define CW_TITLE_RUNS_H

#include <stdio.h>
#include "save.h"

enum { RUNS_WAIT, RUNS_BACK, RUNS_NEW, RUNS_RESUME };
enum { RUNS_LIST, RUNS_MANAGE, RUNS_ASK };
enum { RUNS_INFO, RUNS_FULL, RUNS_REMOVED, RUNS_ERROR };
enum { RUNS_ROW_Y = 37, RUNS_ROW_H = 20, RUNS_INFO_Y = 105, RUNS_ANSWER_Y = 140 };

typedef struct {
	SavedRun slots[PERSONAL_RUNS];
	int order[PERSONAL_RUNS], count, latest, free_slot, deepest;
	int page, at, action, notice, frame;
	bool open, yes;
} TitleRuns;

void title_runs_read(TitleRuns *list);
void title_runs_open(TitleRuns *list, int notice);
int title_runs_update(TitleRuns *list);
void title_runs_draw(const TitleRuns *list, int x, int y);
void title_runs_describe(const TitleRuns *list, FILE *f);

#endif

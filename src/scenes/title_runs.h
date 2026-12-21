/* Personal checkpoints and the unfinished weekly dive on the title. */
#ifndef CW_TITLE_RUNS_H
#define CW_TITLE_RUNS_H

#include <stdio.h>
#include "save.h"

enum { RUNS_WAIT, RUNS_BACK, RUNS_NEW, RUNS_RESUME };
enum { RUNS_LIST, RUNS_MANAGE, RUNS_ASK };
enum { RUNS_INFO, RUNS_FULL, RUNS_REMOVED, RUNS_ERROR };
enum { RUNS_DIVE = -1, RUNS_MANAGE_TAP = PERSONAL_RUNS + 1 };
enum { RUNS_ROW_Y = 37, RUNS_INFO_Y = 105, RUNS_ANSWER_Y = 140 };

typedef struct {
	SavedRun slots[PERSONAL_RUNS];
	int order[PERSONAL_RUNS + 1], rows, count, latest, free_slot, deepest;
	int dive, resume;   /* dive depth (0 none), CONTINUE slot or RUNS_DIVE */
	int page, at, action, notice, frame;
	uint32_t dive_played_at;
	bool open, yes, dive_file_date;
} TitleRuns;

static inline int title_runs_height(const TitleRuns *l) { return l->rows > 3 ? 16 : 20; }

void title_runs_read(TitleRuns *list, int failed_slot);
void title_runs_open(TitleRuns *list, int notice);
int title_runs_update(TitleRuns *list);
void title_runs_draw(const TitleRuns *list, int x, int y);
void title_runs_describe(const TitleRuns *list, FILE *f);

#endif

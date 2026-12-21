#include "title_runs.h"

#include "audio.h"
#include "platform.h"
#include "weekly.h"

/* Stable numbers even when a run ends in the middle. One New run entry
 * stands for all free slots. Only the cursor follows the last session. */
void title_runs_read(TitleRuns *l, int failed_slot) {
	*l = (TitleRuns){ .free_slot = -1 };
	personal_list(l->slots);
	if (failed_slot >= 0) l->slots[failed_slot].readable = false;
	for (int k = 0; k < PERSONAL_RUNS; ++k) {
		SavedRun *s = &l->slots[k];
		if (!s->occupied) {
			if (l->free_slot < 0 || k == profile.personal) l->free_slot = k;
			continue;
		}
		if (s->readable && s->run.depth > l->deepest) l->deepest = s->run.depth;
		const SavedRun *last = &l->slots[l->latest];
		if (!l->count || (s->readable != last->readable ? s->readable : s->recent > last->recent)) {
			l->latest = k;
			l->at = l->count;
		}
		l->order[l->count++] = k;
	}
	l->rows = l->count;
	l->resume = l->latest;
	l->dive = weekly_unfinished(&l->dive_played_at, &l->dive_file_date);
	if (l->dive) {
		const WeeklyRecord *w = weekly_record();
		if (!l->slots[l->latest].readable || (w->older_slots & (1u << l->latest))) {
			l->resume = RUNS_DIVE;
			l->at = l->rows;
		}
		l->order[l->rows++] = RUNS_DIVE;
	}
	if (l->free_slot >= 0) l->order[l->rows++] = l->free_slot;
}

void title_runs_open(TitleRuns *l, int notice) {
	l->open = true;
	l->page = RUNS_LIST;
	l->notice = notice;
	l->frame = 0;
	platform_picture_taps(true);
}

static int leave(TitleRuns *l, int result) {
	l->open = false;
	platform_picture_taps(false);
	if (result == RUNS_BACK) audio_sfx(SFX_CANCEL);
	return result;
}

static int tap_row(int start, int h, int rows) {
	int x, y;
	if (!platform_tap(&x, &y)) return -1;
	x -= P.core_x;
	y -= P.core_y;
	if (x < 7 || x >= 233) return -1;
	if (y >= RUNS_INFO_Y - 2 && y < RUNS_INFO_Y + 12 && x >= 120) return RUNS_MANAGE_TAP;
	if (y < start || y >= start + h * rows) return -1;
	return (y - start) / h;
}

static void answer(TitleRuns *l) {
	int x, y;
	bool ok = btn_pressed(BTN_A);
	if (platform_tap(&x, &y)) {
		x -= P.core_x;
		y -= P.core_y;
		if (y >= RUNS_ANSWER_Y - 3 && y < RUNS_ANSWER_Y + 12 && x >= 58 && x < 182) {
			bool yes = x < 120;
			ok = l->yes == yes;
			l->yes = yes;
		}
	}
	if (btn_pressed(BTN_LEFT) || btn_pressed(BTN_RIGHT) || btn_pressed(BTN_UP) || btn_pressed(BTN_DOWN)) {
		l->yes = !l->yes;
		audio_sfx(SFX_CURSOR);
		return;
	}
	if (!ok && !btn_pressed(BTN_B)) return;
	int notice = RUNS_INFO;
	if (ok && l->yes && !btn_pressed(BTN_B)) {
		notice = personal_abandon(l->order[l->at]) ? RUNS_REMOVED : RUNS_ERROR;
		title_runs_read(l, -1);
	}
	title_runs_open(l, notice);
	audio_sfx(notice == RUNS_REMOVED ? SFX_SELECT : SFX_CANCEL);
}

static bool choose(int *at, int n, int tap) {
	int d = btn_repeat(BTN_UP) ? -1 : btn_repeat(BTN_DOWN) ? 1 : 0;
	if (d || (tap >= 0 && tap < n && tap != *at)) {
		*at = d ? (*at + n + d) % n : tap;
		audio_sfx(SFX_CURSOR);
		return false;
	}
	return tap == *at || btn_pressed(BTN_A);
}

static void manage(TitleRuns *l) {
	bool ok = choose(&l->action, 2, tap_row(RUNS_ROW_Y, 26, 2));
	if (btn_pressed(BTN_B) || (ok && !l->action)) {
		l->page = RUNS_LIST;
		audio_sfx(SFX_CANCEL);
	} else if (ok) {
		l->page = RUNS_ASK;
		l->yes = false;
		audio_sfx(SFX_SELECT);
	}
}

int title_runs_update(TitleRuns *l) {
	++l->frame;
	if (l->page == RUNS_ASK) { answer(l); return RUNS_WAIT; }
	if (l->page == RUNS_MANAGE) { manage(l); return RUNS_WAIT; }
	if (btn_pressed(BTN_B)) return leave(l, RUNS_BACK);
	int tap = tap_row(RUNS_ROW_Y, title_runs_height(l), l->rows);
	int old = l->at;
	bool ok = choose(&l->at, l->rows, tap);
	if (old != l->at) l->notice = RUNS_INFO;
	if (l->order[l->at] == RUNS_DIVE) return ok ? leave(l, RUNS_RESUME) : RUNS_WAIT;
	if (l->at >= l->count) return ok ? leave(l, RUNS_NEW) : RUNS_WAIT;
	if (btn_pressed(BTN_START) || tap == RUNS_MANAGE_TAP) {
		l->page = RUNS_MANAGE;
		l->notice = RUNS_INFO;
		l->action = 0;
		audio_sfx(SFX_SELECT);
	} else if (ok) {
		if (l->slots[l->order[l->at]].readable) return leave(l, RUNS_RESUME);
		audio_sfx(SFX_CANCEL);
	}
	return RUNS_WAIT;
}

void title_runs_describe(const TitleRuns *l, FILE *f) {
	fprintf(f, "slots %d\n", l->count);
	if (!l->open) return;
	if (l->order[l->at] == RUNS_DIVE) {
		fprintf(f, "slotplayed %u\n", l->dive_file_date ? 0u : (unsigned)l->dive_played_at);
		fprintf(f, "slot dive\nslotdepth %d\n", l->dive);
		return;
	}
	const SavedRun *s = &l->slots[l->order[l->at]];
	fprintf(f, "slotplayed %u\n", s->file_date ? 0u : (unsigned)s->played_at);
	fprintf(f, "slot %d\nslotdepth %d\nslotseeded %s\nslotframes %u\n", l->order[l->at] + 1,
		s->readable ? s->run.depth : s->occupied ? -1 : 0, s->typed ? "yes" : "no", (unsigned)s->frames);
	if (l->page == RUNS_ASK) fprintf(f, "asks %s\n", l->yes ? "yes" : "no");
}

/* The courier opens his own view of the town's live posts. The field is
 * held, as on ROUTE. The run takes a job through the same flags as the
 * client and Request BBS. No copy of an offer survives leaving the field. */
#include "director_courier.h"

#include <stdio.h>

#include "achievements.h"
#include "audio.h"
#include "capsule_text.h"
#include "director.h"
#include "director_jobs.h"
#include "emu.h"
#include "flags.h"
#include "job_words.h"
#include "pet_panel.h"
#include "run.h"
#include "second_art.h"

static struct {
	int client[JOB_ASKERS], count, at;
	bool asking, yes;
	uint32_t was, hush;
} board;

void home_requests_open(unsigned posted) {
	if (run.job.kind || board.count) return;
	for (int k = 0; k < JOB_ASKERS; ++k)
		if ((posted & (1u << k)) && job_talk[k].mode == JOB_TALK_OFFER) board.client[board.count++] = k;
	board.was = KEY_A | KEY_B;
	board.at = 0;
	board.asking = board.yes = false;
	if (board.count) audio_sfx(SFX_SELECT);
}

bool director_requests_shown(void) { return board.count > 0; }

void director_requests_shut(void) {
	home_job_clear(NULL);
	board.count = 0;
	board.hush = 0;
}

uint32_t director_requests_after(uint32_t keys) {
	board.hush &= keys;
	return keys & ~board.hush;
}

static const Job *post(int at) { return &job_talk[board.client[at]].job; }

static void leave(bool take) {
	int k = board.client[board.at];
	board.count = 0;
	board.hush = board.was;
	if (!take || run.job.kind || flag_get(JOB_HELD_FLAG) || job_talk[k].mode != JOB_TALK_OFFER) {
		audio_sfx(SFX_CANCEL);
		return;
	}
	flag_set(JOB_TAKE_FLAG + k);
	flag_set(JOB_HELD_FLAG);
	home_jobs_flag(JOB_TAKE_FLAG + k);
	audio_sfx(SFX_CONFIRM);
	CapsuleLine line = { .label = capsule_accepted };
	SDL_strlcpy(line.text, job_bbs_title(&run.job), sizeof line.text);
	capsule_say("accepted", &line, 150);
}

void director_requests_keys(uint32_t keys) {
	if (!board.count) return;
	uint32_t now = keys & ~board.was;
	board.was = keys;
	if (board.asking) {
		if ((now & KEY_B) || ((now & KEY_A) && !board.yes)) {
			board.asking = false;
			audio_sfx(SFX_CANCEL);
		} else if (now & KEY_A) leave(true);
		else if (now & (KEY_LEFT | KEY_RIGHT)) {
			board.yes = !board.yes;
			audio_sfx(SFX_CURSOR);
		}
	} else if (now & KEY_B) leave(false);
	else if (now & (KEY_UP | KEY_DOWN)) {
		board.at = (board.at + (now & KEY_UP ? board.count - 1 : 1)) % board.count;
		audio_sfx(SFX_CURSOR);
	} else if (now & KEY_A) {
		board.asking = true;
		board.yes = false;
		audio_sfx(SFX_SELECT);
	}
}

void director_requests_describe(FILE *f) {
	if (!board.count) return;
	int clipped = 0;
	for (int i = 0; i < board.count; ++i) {
		const Job *item = post(i);
		if (look_wrapped_lines(job_terms(item), 175) > 3 ||
			look_text_width(job_bbs_title(item)) + look_text_width(job_payment(item)) > 190) ++clipped;
	}
	fprintf(f, "clippedposts %d\n", clipped);
	const Job *j = post(board.at);
	fprintf(f, "post %d/%d %s\nclient %d\nterms %s\npay %s\naccept %s\n", board.at + 1, board.count,
		jobs_name(j->kind), j->asker, job_terms(j), job_payment(j), !board.asking ? "browse" : board.yes ? "yes" : "no");
}

static void row(int x, int y, int at) {
	static const char *const clients[] = { "NETBATTLER", "ACADEMY CLUB", "LAB" };
	const Job *j = post(at);
	bool lit = at == board.at;
	if (lit) {
		fill_rect(x, y, 216, 22, LOOK_NAVY_LO);
		look_cursor(x + 2, y + 8);
	}
	if (P.density && at + 1 < board.count) look_rule(x + 16, y + 21, 195, LOOK_SLOT);
	look_caps(x + 16, y + 2, clients[j->asker], LOOK_EDGE, LOOK_NAVY_LO);
	if (achievement_filed(j->kind)) look_caps(x + 94, y + 2, "FILED", LOOK_PANEL_GOLD, LOOK_NAVY_LO);
	look_text(x + 16, y + 8, job_bbs_title(j), lit ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	const char *pay = job_payment(j);
	if (j->pay_kind == PAY_CHIP) {
		int icon = x + 191 - look_text_width(pay);
		if (icon >= x + 20 + look_text_width(job_bbs_title(j))) second_chip_icon(j->pay, icon, y + 3);
	}
	look_caps(x + 193, y + 2, "PAY", LOOK_GREEN_HI, LOOK_NAVY_LO);
	look_text(x + 211, y + 8, pay, lit ? LOOK_PANEL_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_RIGHT);
}

void director_draw_requests(void) {
	if (!board.count) return;
	int x = P.core_x, y = P.core_y;
	pet_panel_draw(x, y, "Request BBS");
	look_window(x + 7, y + 16, 226, 78, 0, false);
	for (int i = 0; i < board.count; ++i) row(x + 12, y + 22 + 22 * i, i);
	SDL_Rect page = look_navigator(x + 6, y + 96, 228, "MR.PROG", FACE_PROG);
	if (board.asking) {
		look_wrapped("Take this request?", page.x + 5, page.y + 5, page.w - 8, 1, LOOK_INK, LOOK_INK_SHADE);
		look_text(page.x + 33, page.y + 25, "Yes", LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
		look_text(page.x + 110, page.y + 25, "No", LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
		look_choice(page.x + (board.yes ? 21 : 98), page.y + 24);
	} else {
		look_caps(x + 127, y + 98, "DUE NEXT VISIT", LOOK_PAGE, LOOK_GREEN_LO);
		look_wrapped(job_terms(post(board.at)), page.x + 4, page.y + 3, page.w - 8, 3, LOOK_INK, LOOK_INK_SHADE);
	}
}

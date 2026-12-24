#include "square_week.h"

#include <stdio.h>
#include <string.h>

#include "analytics_online.h"
#include "dive_pack.h"
#include "online_square.h"
#include "online_text.h"
#include "online_trade.h"
#include "online_week.h"
#include "partner.h"
#include "script_kit.h"
#include "text.h"
#include "weekly.h"

/* NOTICE codes the server answers an implausible post with (week.py) */
#define NOTICE_FIRST 23
#define NOTICE_LAST 26

static struct {
	OnlineSnapshot s;
	bool sent;              /* the kept end posted this visit */
	uint32_t sent_board, sent_notice;
	int posted;             /* its layer, once the server took it (0 none) */
	int choice;             /* the greeter's: 0 none, else 1 + square_week_choose's */
	uint16_t week;          /* ... and the week's net it chose */
	uint32_t seed;
} Q;

void square_week_reset(void) {
	memset(&Q, 0, sizeof Q);
	online_week_reset();
}

/* the kept end posted once the server has said its week; forgotten when
 * the server answers it, or at once where its week is past taking */
static void post(void) {
	const WeeklyRecord *r = weekly_record();
	if (!r->pending || !Q.s.week) return;
	if (!Q.sent) {
		if ((unsigned)r->r_week + 1u < Q.s.week || r->r_week > Q.s.week) { weekly_posted(); return; }
		const WeekBoard *b = online_week_board();
		Q.sent_board = b->serial;
		Q.sent_notice = Q.s.notice_serial;
		unsigned flags = (r->r_won ? WEEK_POST_WON : 0u) | (r->r_pulled ? ONLINE_WEEK_PULLED : 0u);
		Q.sent = online_week_post(r, flags);
		return;
	}
	const WeekBoard *b = online_week_board();
	bool refused = Q.s.notice_serial != Q.sent_notice && Q.s.notice_code >= NOTICE_FIRST && Q.s.notice_code <= NOTICE_LAST;
	if (b->serial != Q.sent_board || refused) {
		/* (the greeter names it where it is the Board's now: a shallower
		 * dive than the week's best leaves the best up) */
		if (!refused && b->mine.depth == r->r_depth && b->week == r->r_week) Q.posted = r->r_depth;
		if (!refused) analytics_dive_post(r->r_depth, r->r_act, r->r_won);
		fprintf(stderr, "online: the week's dive to layer %u %s\n", r->r_depth, refused ? "refused" : "posted");
		weekly_posted();
	}
}

void square_week_frame(const OnlineSnapshot *s) {
	Q.s = *s;
	post();
}

WeekOffer square_week_offer(void) {
	uint16_t week = Q.s.week;
	if (!week || !Q.s.week_seed) return WEEK_OFFER_NONE;
	if (weekly_on()) return WEEK_OFFER_ON;
	TradeChip give, get;
	if (online_trade_pending(&give, &get)) return WEEK_OFFER_TRADE;
	const WeeklyRecord *r = weekly_record();
	/* (an unfinished dive of this week; one of an older week's net gives
	 * way to this week's, whose dive begins over it) */
	if (r->running && r->week == week) return WEEK_OFFER_AGAIN;
	return WEEK_OFFER_NEW;
}

const char *square_week_board_words(void) {
	return Q.s.week ? square_week_board(online_week_board(), Q.s.week, dive_pack_now(), dive_pack_records()) : "";
}

void square_week_describe(FILE *f) {
	static const char *const offers[] = { "none", "new", "again", "on", "trade" };
	unsigned offer = (unsigned)square_week_offer();
	fprintf(f, "weekoffer %s\nweekrule %s\nweek %u\nweekboard ", offer < sizeof offers / sizeof *offers ? offers[offer] : "other",
		weekly_told() ? "told" : "due", Q.s.week);
	for (const char *p = square_week_board_words(); *p; ++p) fputc(*p == '\n' || *p == '|' ? ' ' : *p, f);
	fputc('\n', f);
}

/* the greeter's words on the week's net (pages; his question or options
 * after them) */
/* (no dive of this week's yet: the week's first, its dates said once; and the cursor on No) */
static bool first_of_week(void) {
	const WeeklyRecord *r = weekly_record();
	return r->week != Q.s.week && r->b_week != Q.s.week;
}

static const char *square_week_words(void) { return square_week_post(square_week_offer(), Q.s.week, Q.posted, first_of_week()); }

unsigned square_week_said(void) { return (unsigned)square_week_offer() | (unsigned)Q.posted << 4 | (unsigned)Q.s.week << 12; }

void square_week_choose(bool over) {
	/* (1 a new dive, 2 the unfinished one kept on) */
	Q.choice = !over && square_week_offer() == WEEK_OFFER_AGAIN ? 2 : 1;
	/* (a Yes past the portal's rule: not said again) */
	if (square_week_offer() == WEEK_OFFER_NEW) weekly_tell();
	Q.week = Q.s.week;
	Q.seed = Q.s.week_seed;
}

bool square_week_leaving(void) { return Q.choice != 0; }

bool square_week_dive(void) {
	int choice = Q.choice;
	Q.choice = 0;
	if (choice == 2) return weekly_continue();
	return choice && weekly_dive(Q.week, Q.seed);
}

/* a new dive: one box, its question with how many dive now, Yes or No (script 1 the No's), the cursor on No until
 * MegaMan has dived this week; Yes goes at once, no box after it (issue #779). Before a player's first, one page
 * says a dive is its own */
static void ask(TextArchive *t, const char *words) {
	ta_script(t);
	bool first = true;
	if (*words) ta_pages(t, words, FACE_NONE, &first);
	if (!weekly_told()) ta_pages(t, square_week_rule(partner_card()), FACE_NONE, &first);
	ta_ask_in(t, FACE_NONE, square_week_question(dive_pack_heard(), dive_pack_now()->total), 1, !first, first_of_week());
	ta_flag_set(t, SQUARE_DIVE_FLAG);
	ta_end(t);
	ta_closing(t);
}

/* the unfinished dive: kept on, begun again, or not now (B too); the options the box's first, no page before them
 * but the Board's word of a dive it just took (issue #779) */
static void options(TextArchive *t, const char *words) {
	ta_script(t);
	bool first = true;
	if (*words) ta_pages(t, words, FACE_NONE, &first);
	if (first) ta_open(t);
	else ta_clear(t);
	ta_options(t, square_week_again_options, WEEK_AGAIN_OPTIONS);
	int to[WEEK_AGAIN_OPTIONS] = { 1, 2, 3 };
	ta_choose(t, to, WEEK_AGAIN_OPTIONS, 3);
	for (int k = 0; k < 2; ++k) {
		ta_script(t);
		ta_flag_set(t, SQUARE_DIVE_FLAG);
		if (k) ta_flag_set(t, SQUARE_DIVE_OVER_FLAG);
		ta_end(t);
	}
	ta_closing(t);
}

bool square_week_portal(void) {
	static TextArchive t;
	static uint8_t out[TEXT_ARCHIVE_MAX];
	WeekOffer offer = square_week_offer();
	const char *words = square_week_words();
	if (!*words && offer != WEEK_OFFER_NEW && offer != WEEK_OFFER_AGAIN) words = square_week_closed();
	ta_begin(&t);
	if (offer == WEEK_OFFER_NEW) ask(&t, words);
	else if (offer == WEEK_OFFER_AGAIN) options(&t, words);
	else ta_say(&t, FACE_NONE, words);
	return online_square_prog_say(SQUARE_PROG_GREETER, out, ta_build(&t, out));
}

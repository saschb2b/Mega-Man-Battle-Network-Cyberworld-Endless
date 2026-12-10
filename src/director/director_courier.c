/* director_courier.h. The courier in Lan's HP (docs/world/home/lans-hp.md, piece 2;
 * issue #108): a Mr.Prog who stands there while the town holds something
 * for this visit, BN6's "!!" over his head, and says what waits, the
 * most valuable first: the held request, up for settling, which he
 * settles in its asker's name (issue #841: the pay, a chip taken to them,
 * or their word where it was not done), else the
 * new requests on AsterLand's Request BBS while none is held, what each
 * asks and pays, then the keys AsterLand's
 * SubChip seller stocked. What the visit holds is fixed as it begins
 * (the run's state); what still waits follows the askers' flags, so a
 * reward taken or a request taken in the town sends him off, and L's word
 * on the requests in the town takes them from his. Heard once, his "!!"
 * goes, as a BN6 person's does. */
#include "director_courier.h"

#include <stdio.h>

#include "bn6.h"
#include "debug.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "home_words.h"
#include "job_words.h"
#include "jobs.h"
#include "lanhp.h"
#include "run.h"
#include "script_kit.h"
#include "shop.h"
#include "text.h"

/* what still waits (what_waits): bits of */
enum { WAITS_REWARD = 1, WAITS_REQUESTS = 2, WAITS_KEYS = 4 };

static struct {
	int reward;          /* the asker whose request is up for settling, -1 none */
	unsigned posted;     /* the askers with a request up this visit (bit k asker k) */
	int unlockers;       /* the SubChip seller's keys this visit */
	bool rush_food, www_id;
	int said;            /* what his words name now (what_waits), -1 unwritten */
} C = { -1, 0, 0, false, false, -1 };

static int what_waits(void) {
	int w = 0;
	if (C.reward >= 0 && !flag_get(JOB_SETTLED_FLAG)) w |= WAITS_REWARD;
	/* (the requests, unless L named them in the town this visit: a
	 * playtester heard them twice, session 73) */
	if (C.posted && !flag_get(JOB_HELD_FLAG) && !D.errands_told) w |= WAITS_REQUESTS;
	if (C.unlockers || C.rush_food || C.www_id) w |= WAITS_KEYS;
	return w;
}

void home_courier_visit(void) {
	/* (done or not: a request not done held the board shut until its
	 * asker was walked to, for a word) */
	C.reward = run.job.kind != JOB_NONE && jobs_due(&run.job, run.depth) && run.job.asker < JOB_ASKERS ? run.job.asker : -1;
	C.posted = 0;
	for (int k = 0; k < JOB_ASKERS; ++k)
		if (job_talk[k].mode == JOB_TALK_OFFER) C.posted |= 1u << k;
	ShopItem stock[SHOP_MAX_ITEMS];
	int n = shop_home_subs(run.depth, stock);
	C.unlockers = 0;
	C.rush_food = C.www_id = false;
	for (int i = 0; i < n; ++i) {
		if (stock[i].kind != 1) continue;
		if (stock[i].id == SUB_UNLOCKER) C.unlockers = stock[i].stock;
		else if (stock[i].id == ITEM_RUSH_FOOD) C.rush_food = true;
		else if (stock[i].id == ITEM_WWW_ID) C.www_id = true;
	}
	C.said = -1;
	if (emu_debug_on())
		fprintf(stderr, "courier: reward from %d, requests 0x%x, keys %d Unlockers%s%s\n", C.reward, C.posted, C.unlockers,
			C.rush_food ? ", RushFood" : "", C.www_id ? ", a WWW-ID" : "");
	home_courier_frame();
}

void home_courier_refresh(void) { C.said = -1; }

void home_courier_frame(void) {
	int w = what_waits();
	if (w) flag_clear(LANHP_COURIER_GONE_FLAG);
	else { flag_set(LANHP_COURIER_GONE_FLAG); flag_set(LANHP_COURIER_TOLD_FLAG); }
	/* (his words written again as what waits changes, not while a chat
	 * box reads an archive) */
	if (!w || w == C.said || emu_read8(BN6_CHATBOX)) return;
	static TextArchive t;
	static uint8_t out[TEXT_ARCHIVE_MAX];
	bool keys = w & WAITS_KEYS, first = true;
	ta_begin(&t);
	ta_script(&t);
	/* (heard, his "!!" goes; new words bring it back as he is met again) */
	ta_flag_set(&t, LANHP_COURIER_TOLD_FLAG);
	/* (the run's first visit, before its first layer: run.depth as the askers' own, director_jobs.c) */
	/* (each offer's kind and pay, a box each: what a walk to the board
	 * would read, course check of 26 October 2026) */
	char offers[200];
	int n = 0;
	size_t k = 0;
	offers[0] = 0;
	for (int a = 0; a < JOB_ASKERS && (w & WAITS_REQUESTS); ++a)
		if (C.posted >> a & 1 && k < sizeof offers)
			k += (size_t)snprintf(offers + k, sizeof offers - k, "%s%s", n++ ? "|" : "", job_offer_brief(&job_talk[a].job));
	const char *news = home_courier_words(offers, n, run.depth <= 1, keys ? C.unlockers : 0, keys && C.rush_food, keys && C.www_id);
	if (w & WAITS_REWARD) {
		/* (the held request settled here, in its asker's name: his first
		 * script on to it, the news after where it is kept) */
		uint8_t on[] = { 0xF0, 0x00, 0 };   /* ts_jump */
		int at = t.len + 2;
		ta_bytes(&t, on, sizeof on);
		int to = job_courier_script(&t, FACE_PROG, &job_talk[C.reward], news);
		if (at < TEXT_MAX_BYTES) t.buf[at] = (uint8_t)to;
	} else {
		ta_pages(&t, news, FACE_PROG, &first);
		ta_end(&t);
	}
	int len = ta_build(&t, out);
	if (lanhp_courier_say(out, len)) { C.said = w; flag_clear(LANHP_COURIER_TOLD_FLAG); }
	if (emu_debug_on()) fprintf(stderr, "courier: his words name 0x%x, %d bytes%s\n", w, len, C.said == w ? "" : ", too long to write");
}

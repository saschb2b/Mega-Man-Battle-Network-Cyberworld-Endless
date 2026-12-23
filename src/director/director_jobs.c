/* Jobs at home (docs/world/home/jobs.md; issue #88), the director's part:
 * what each asker says at a visit (job_words.c), the job taken and settled
 * as their scripts set its flags, and its course in the Net (jobs.c): the
 * battles won, a layer's Mystery Data, a Mr.Prog's patch, the guardian's
 * fall, with MegaMan's word on each that matters. */
#include "director_jobs.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "boss.h"
#include "bring_choice.h"
#include "capsule.h"
#include "cinema.h"
#include "data.h"
#include "debug.h"
#include "director_folder.h"
#include "director_home.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "indoors.h"
#include "job_words.h"
#include "mapslot.h"
#include "pack_spares.h"
#include "request_bbs.h"
#include "save.h"
#include "talk.h"

static struct {
	Job next;             /* fresh post behind the one being settled */
	int hp_before;        /* MegaMan's HP as the battle began, */
	int got_before;       /* ... and the job's count */
	int frames;           /* how long it has run */
	bool watch_chip;      /* chip use can settle this job during battle */
	bool healed;          /* the layer’s patch, as last seen */
	const char *words;    /* MegaMan's word to say, NULL none */
	bool vow_told;        /* the vow's reminder said, this act */
} J;

/* the element the visit's Bring request asked, settled or not (0 none),
 * and the bitmap of chip ids that hit with it (for cheap per-frame checks
 * while at home, issue #1097) */
static int bring_need;
static uint8_t bring_fits[PACK_CHIPS / 8 + 1];

/* the chips of `bring_need` currently spare in MegaMan's Pack (up to
 * JOB_BRING_MAX: 0 none, 1 direct handover, 2+ Chip Trader choice screen
 * over every fitting Pack chip). Returns true when the list changed. */
static bool bring_chips(JobTalk *jt) {
	int n = 0, chip[JOB_BRING_MAX] = { 0 }, code[JOB_BRING_MAX] = { 0 };
	for (int id = 1; id < PACK_CHIPS && n < JOB_BRING_MAX; ++id) {
		if (!(bring_fits[id >> 3] >> (id & 7) & 1)) continue;
		ChipInfo ci;
		chip_info(id, &ci);
		for (int k = 0; k < ci.ncodes && k < 4 && n < JOB_BRING_MAX; ++k) {
			int c = ci.codes[k] == '*' ? 26 : ci.codes[k] - 'A';
			if (pack_spare((unsigned)id, (unsigned)c) > 0) {
				chip[n] = id;
				code[n++] = c;
			}
		}
	}
	if (n == jt->nbring && !memcmp(chip, jt->bring_chip, sizeof chip) && !memcmp(code, jt->bring_code, sizeof code)) return false;
	jt->nbring = n;
	memcpy(jt->bring_chip, chip, sizeof chip);
	memcpy(jt->bring_code, code, sizeof code);
	return true;
}

static void bring_watch(void) {
	if (!bring_need || run.job.kind != JOB_BRING || run.job.asker >= JOB_ASKERS) return;
	if (flag_get(JOB_SETTLED_FLAG) || !on_map() || emu_read8(BN6_CHATBOX) || talk_busy()) return;
	if (!bring_chips(&job_talk[run.job.asker])) return;
	indoors_bring_refresh();
	home_courier_refresh();
}

static void bring_matches(void) {
	memset(bring_fits, 0, sizeof bring_fits);
	if (!bring_need) return;
	for (int id = 1; id < PACK_CHIPS; ++id)
		if (pack_listed(id) && chip_hits_with(id) == bring_need)
			bring_fits[id >> 3] |= (uint8_t)(1u << (id & 7));
}

void home_jobs_visit(void) {
	home_job_clear(NULL);
	Job offers[JOB_ASKERS];
	jobs_offers(run.seed, run.depth, offers);
	bool due = jobs_due(&run.job, run.depth);
	bring_need = due && run.job.kind == JOB_BRING ? run.job.need : 0;
	bring_matches();
	for (int k = 0; k < JOB_ASKERS; ++k) {
		JobTalk *jt = &job_talk[k];
		memset(jt, 0, sizeof *jt);
		bool theirs = run.job.kind != JOB_NONE && run.job.asker == k;
		if (theirs) J.next = offers[k];
		jt->mode = theirs ? (due ? JOB_TALK_SETTLE : JOB_TALK_WAIT) : JOB_TALK_OFFER;
		if (!theirs && run_short_nest(run.depth)) jt->mode = JOB_TALK_NONE;
		jt->job = theirs ? run.job : offers[k];
		if (D.home_hp_capped) jobs_at_hp_cap(&jt->job);
		if (theirs && due && run.job.kind == JOB_BRING) bring_chips(jt);
		jt->lost = jt->mode == JOB_TALK_OFFER && run.depth <= 1 && profile.last_job == k + 1;
	}
	/* (the held Bring request's chip, chosen on BN6's Chip Trader's screen
	 * where more than one kind fits: bring_choice.h) */
	bring_choice_arm(bring_need);
	if (run.depth <= 1 && profile.last_job) { profile.last_job = 0; profile_save(); }
	J.vow_told = J.watch_chip = J.healed = false;
	J.words = NULL;
	for (int c = 0; emu_debug_on() && c < job_talk[JOB_BOARD].nbring; ++c) {
		uint32_t pack = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_PACK);
		int id = job_talk[JOB_BOARD].bring_chip[c];
		fprintf(stderr, "jobs: bring candidate %d code %d, pack bytes %d %d %d %d\n", id, job_talk[JOB_BOARD].bring_code[c], emu_read8(pack + 12u * (uint32_t)id),
			emu_read8(pack + 12u * (uint32_t)id + 1), emu_read8(pack + 12u * (uint32_t)id + 2), emu_read8(pack + 12u * (uint32_t)id + 3));
	}
	if (emu_debug_on())
		for (int k = 0; k < JOB_ASKERS; ++k)
			fprintf(stderr, "jobs: asker %d says %d, kind %d need %d pay %d:%u (state %d), %d chips of its element held\n", k, job_talk[k].mode,
				job_talk[k].job.kind, job_talk[k].job.need, job_talk[k].job.pay_kind, job_talk[k].job.pay, job_talk[k].job.state, job_talk[k].nbring);
}

void home_jobs_flags(void) {
	for (int k = 0; k < JOB_ASKERS; ++k) flag_clear(JOB_TAKE_FLAG + k);
	flag_clear(JOB_SETTLED_FLAG);
	if (run.job.kind != JOB_NONE) flag_set(JOB_HELD_FLAG);
	else flag_clear(JOB_HELD_FLAG);
	request_bbs_post();
}

void home_jobs_flag(int flag) {
	if (!D.town) return;
	/* (taken on BN6's Request BBS: as its asker's Yes, which their script
	 * then follows) */
	int board = request_bbs_taken(flag);
	if (board >= 0) {
		flag = JOB_TAKE_FLAG + board;
		if (run.job.kind == JOB_NONE) { flag_set(flag); flag_set(JOB_HELD_FLAG); }
	}
	if (flag >= JOB_TAKE_FLAG && flag < JOB_TAKE_FLAG + JOB_ASKERS && run.job.kind == JOB_NONE) {
		run.job = job_talk[flag - JOB_TAKE_FLAG].job;
		run.job.state = JOB_TAKEN;
		run.job.got = 0;
		/* (the run's choices: a request taken, a vow among them) */
		runlog_choice(CHOICE_JOB);
		if (run.job.kind == JOB_VOW) runlog_choice(CHOICE_VOW);
	} else if (flag == JOB_SETTLED_FLAG) {
		if (run.job.kind == JOB_BRING ? flag_get(JOB_TAKE_FLAG + JOB_BOARD) : run.job.state == JOB_DONE) {
			runlog_choice(CHOICE_JOB_KEPT);
			achievement_paid(run.job.kind);
			home_job_clear(&run.job);
		}
		/* Reveal the third post. The in-person script still has its
		 * thanks, and the Bring inspector keeps its Pack filter. */
		if (run.job.asker < JOB_ASKERS) {
			JobTalk *jt = &job_talk[run.job.asker];
			jt->mode = run_short_nest(run.depth) ? JOB_TALK_NONE : JOB_TALK_OFFER;
			jt->job = J.next;
			if (D.home_hp_capped) jobs_at_hp_cap(&jt->job);
		}
		memset(&run.job, 0, sizeof run.job);
		bring_choice_arm(0);
		home_courier_visit();
	}
	request_bbs_post();
	if (emu_debug_on()) fprintf(stderr, "jobs: flag %04x, the run's job now kind %d from %d\n", flag, run.job.kind, run.job.asker);
}

/* The Chip Trader's screen for the held Bring request closed: its asker
 * goes on, the chip chosen handed over and the request paid, or, left by
 * B, the request kept (job_words.c's job_bring_after) */
void home_jobs_bring(void) {
	bring_watch();
	static BringResult due;
	static int id, code;
	BringResult r = bring_choice_result(&id, &code);
	if (r != BRING_NONE) due = r;
	if (due == BRING_NONE || run.job.kind != JOB_BRING || run.job.asker >= JOB_ASKERS) { due = BRING_NONE; return; }
	if (cinema_busy() || !on_map()) return;
	static TextArchive t;
	ta_begin(&t);
	int i = job_bring_after(&t, &job_talk[run.job.asker], home_in_hp(), due == BRING_CHOSEN ? id : 0, code);
	if (talk_archive(&t, i)) {
		if (emu_debug_on()) fprintf(stderr, "jobs: the bring's choice %s chip %d code %d\n", due == BRING_CHOSEN ? "took" : "kept", id, code);
		due = BRING_NONE;
	}
}

/* ---- in the Net ---- */

/* the run's job under way: taken, and its act not over (one left
 * unsettled at home counts on no further) */
static bool live(void) {
	return !D.town && !run.home_depth && run.job.state == JOB_TAKEN && !jobs_due(&run.job, run.depth);
}

/* Its count moved, `was` before: on the capsule (capsule.h). The last one is
 * MegaMan's to say. */
static void count_told(int was) {
	const Job *j = &run.job;
	if (j->state != JOB_TAKEN || j->kind == JOB_BRING || j->need < 2 || j->got == was) return;
	CapsuleLine line = { .mark = j->got < was ? CAPSULE_WARN : CAPSULE_PLAIN };
	SDL_strlcpy(line.text, job_bbs_title(j), sizeof line.text);
	snprintf(line.value, sizeof line.value, "%u/%u", j->got, j->need);
	capsule_say("request", &line, 150);
}

void home_jobs_battle_start(void) {
	J.watch_chip = live() && (run.job.kind == JOB_DRY || run.job.kind == JOB_SOLO || run.job.kind == JOB_LINK);
	J.hp_before = emu_read16(BN6_NAVI_HP);
	J.got_before = run.job.got;
	J.frames = 0;
}

void home_jobs_battle_frame(void) {
	int t = (int)emu_read32(BN6_BATTLE_TIMER);
	if (t > J.frames) J.frames = t;
}

void home_jobs_battle_end(bool won, int hp, int frames) {
	if (frames < 0) frames = J.frames;
	if (won && !D.town && !D.lab)
		achievement_battle(&(AchievementBattle){ J.hp_before - hp, frames, emu_read8(BN6_BATTLE_BUSTING), D.foe_ground,
			emu_read8(BN6_MOOD_KEPT) == BN6_MOOD_SYNCHRO });
	if (live() && jobs_battle(&run.job, won, J.hp_before - hp, frames, emu_read8(BN6_BATTLE_BUSTING), D.foe_ground)) J.words = job_done_words(&run.job);
	count_told(J.got_before);
	if (emu_debug_on() && run.job.state)
		fprintf(stderr, "jobs: battle %s, %d HP lost, %d frames: %d of %d\n", won ? "won" : "left", J.hp_before - hp, frames, run.job.got, run.job.need);
}

/* (the run's economy's counts, runlog.h: each Mystery Data opened, and
 * what it held, as the layer is left or the run ends) */
void home_jobs_md_counted(void) {
	for (int k = 0; k < D.objs.nmd; ++k)
		if (flag_get(MAPSLOT_MD_FLAG + k)) {
			bool trapped = D.objs.md_colour[k] == MYSTERY_RED && flag_get(D.objs.red_trap_flag);
			runlog_md_opened(trapped ? 0 : D.objs.md_find[k]);
		}
}

void home_jobs_layer_left(void) {
	int opened = 0;
	for (int k = 0; k < D.objs.nmd; ++k) opened += flag_get(MAPSLOT_MD_FLAG + k);
	home_jobs_md_counted();
	int got = run.job.got;
	if (live() && jobs_layer_left(&run.job, D.objs.nmd, opened)) J.words = job_done_words(&run.job);
	count_told(got);
	J.healed = false;
}

void home_jobs_guardian(int hp, int max_hp) {
	achievement_guardian(hp, max_hp, J.frames, boss_form());
	if (live() && run.side_kind == LAYER_NORMAL && jobs_guardian(&run.job, hp, max_hp, J.frames))
		J.words = job_done_words(&run.job);
}

void home_jobs_watch(void) {
	if (J.watch_chip && (run.job.state == JOB_FAILED || run.job.state == JOB_DONE)) {
		J.watch_chip = false;
		J.words = job_done_words(&run.job);
	}
	if (!live()) return;
	bool healed = flag_get(LAYER_HEAL_TOLD_FLAG);
	if (healed && !J.healed && jobs_heal(&run.job)) J.words = job_broken_words();
	J.healed = healed;

	/* (a vow's reminder, once an act, as its first layer begins) */
	if (run.job.kind == JOB_VOW && run.job.state == JOB_TAKEN && !J.vow_told && !J.words) {
		J.words = job_vow_words();
		J.vow_told = true;
	}
}

void home_jobs_words(void) {
	/* (after the arrival's card and words: a vow's reminder said over an
	 * act's card ended it unseen, session 69) */
	if (!J.words || D.town || D.area_card || D.beat[0] || cinema_busy()) return;
	if (!talk_busy() && !emu_read8(BN6_CHATBOX) && on_map() && !boss_fighting() && talk_start(J.words, FACE_MEGAMAN)) J.words = NULL;
}

const char *home_jobs_status(const char *words) {
	if (!run.job.kind) return words;
	bool due = jobs_due(&run.job, run.depth);
	if (due && flag_get(JOB_SETTLED_FLAG)) return words;
	return job_status_words(words, &run.job, due, due && home_in_hp());
}

/* the Pack's chips of the visit's Bring request's element, id:code:copies */
static void bring_pack(FILE *f) {
	fprintf(f, "bringpack");
	int shown = 0;
	for (int id = 1; id < PACK_CHIPS && shown < 12; ++id) {
		uint32_t at = pack_listed(id) ? pack_entry(id) : 0;
		if (!at || chip_hits_with(id) != bring_need) continue;
		ChipInfo ci;
		chip_info(id, &ci);
		for (int k = 0; k < ci.ncodes && k < 4; ++k)
			if (emu_read8(at + (uint32_t)k)) { fprintf(f, " %d:%c:%d", id, ci.codes[k], emu_read8(at + (uint32_t)k)); ++shown; }
	}
	fprintf(f, "%s\n", shown ? "" : " none");
}

void home_jobs_describe(FILE *f) {
	static const char *const states[] = { "offered", "taken", "done", "failed" };
	const Job *j = &run.job;
	if (D.town) home_job_clear_describe(f);
	if (bring_need && D.town) bring_pack(f);
	if (!j->kind && !D.town) return;
	fprintf(f, "request %s", jobs_name(j->kind));
	if (j->kind) fprintf(f, " %s got %d of %d", states[j->state & 3], j->got, j->need);
	fprintf(f, " held %d settled %d\n", flag_get(JOB_HELD_FLAG), flag_get(JOB_SETTLED_FLAG));
}

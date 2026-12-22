/* job_words.h. The askers' requests in their own voices (docs/voice/rules.md):
 * the NetBattler at AsterLand's board (a grown-up who calls Lan "kid"),
 * the NetBattle club's member in class 6-1 (a classmate), the man from
 * Dad's lab in town. Each offers, waits, and settles at the next visit,
 * paying in BN6's own way ("MegaMan got: ..."), or the courier in Lan's HP
 * settles it in their name (issue #841); BN6's Request BBS's rule holds:
 * one request at a time. */
#include "job_words.h"

#include <stdio.h>

#include "bring_choice.h"
#include "data.h"
#include "flags.h"
#include "script_kit.h"

JobTalk job_talk[JOB_ASKERS];

static const char *element_name(int e) {
	switch (e) {
	case ELEM_FIRE: return "Fire";
	case ELEM_AQUA: return "Aqua";
	case ELEM_ELEC: return "Elec";
	default: return "Wood";
	}
}

/* "an Elec", "a Fire" */
static const char *an_element(int e) {
	static char w[16];
	snprintf(w, sizeof w, "%s %s", e == ELEM_AQUA || e == ELEM_ELEC ? "an" : "a", element_name(e));
	return w;
}

/* the pay as a thing: "600 Zenny", "7 BugFrags", "Cannon A", "2 HPMemory" */
static const char *pay_name(const Job *j) {
	static char w[ROM_NAME_CODE];
	ChipInfo ci;
	switch (j->pay_kind) {
	case PAY_ZENNY: snprintf(w, sizeof w, "%u Zenny", j->pay); break;
	case PAY_BUGFRAGS: snprintf(w, sizeof w, "%u BugFrags", j->pay); break;
	case PAY_CHIP:
		chip_info(j->pay, &ci);
		snprintf(w, sizeof w, "%s %c", ci.name, j->code == 26 ? '*' : 'A' + j->code);
		break;
	default:
		if (j->pay > 1) snprintf(w, sizeof w, "%u HPMemory", j->pay);
		else snprintf(w, sizeof w, "HPMemory");
		break;
	}
	return w;
}

/* ---- what each says ---- */

/* The client, the BBS, the courier and both screens use the same test. */
static const struct { const char *title, *hook, *task; } posts[JOB_KINDS] = {
	[JOB_DRY] = { "No Recovery", "How far can you go,kid?", "No Recovery chips till the guardian falls" },
	[JOB_RACE] = { "Beat My Time", "My best time? 31 seconds!", "Beat the guardian in 30 seconds or less" },
	[JOB_RESERVE] = { "Plenty Left", "Think you can go another round?", "Finish the guardian above half HP" },
	[JOB_STREAK] = { "Back To Back", "Our captain did it once...", "Win twice in a row without losing HP" },
	[JOB_FLASH] = { "In A Flash", "Don't blink,Lan!", "Win in 5 seconds or less without losing HP" },
	[JOB_RANK] = { "Honor Roll", "We're picking our next ace!", "Win twice at Busting LV 9 or higher" },
	[JOB_SURVEY] = { "Wide Search", "Our last sample was too small.", NULL },
	[JOB_PAIR] = { "Double Check", "I want to compare two layers.", "Open 2 or more Mystery Data on each of 2 layers" },
	[JOB_PICK] = { "Tiny Samples", "Too much data jammed the reader!", "Open just 1 Mystery Data on each of 2 layers" },
	[JOB_FIELD] = { "Field Test", "I need a clean reading,Lan.", "Win without HP loss and open 2 data on one layer" },
	[JOB_SOLO] = { "Solo Act", "Just you and your Navi,kid!", "Use no Navi chips till the guardian falls" },
	[JOB_EDGE] = { "On The Edge", "I won with my HP in the red!", "Beat the guardian with 25% HP or less" },
	[JOB_LOCK] = { "Box Them In", "We ran out of room to dodge!", "Win with 3 enemy panels or fewer left" },
	[JOB_RALLY] = { "Second Wind", "We keep limping home,Lan!", "Win with more HP than you started with" },
	[JOB_QUIET] = { "Hands Off", "I need an untouched sample.", "Win and leave all Mystery Data sealed on one layer" },
	[JOB_LINK] = { "Link Test", "Two signals...or one big one?", "Use a Program Advance or 2 Navi chips this act" },
};

static const char *task(const Job *j) {
	static char w[96];
	if (j->kind == JOB_SURVEY) snprintf(w, sizeof w, "Open %u Mystery Data this act", j->need);
	else if (j->kind < JOB_KINDS && posts[j->kind].task) return posts[j->kind].task;
	else switch (j->kind) {
	case JOB_BRING: snprintf(w, sizeof w, "Trade %s chip from the Pack", an_element(j->need)); break;
	case JOB_VOW: return "No Mr.Prog patches till the guardian falls";
	case JOB_QUICK: snprintf(w, sizeof w, "Win %u times in 10 seconds or less each", j->need); break;
	case JOB_EXPLORE: return "Open all Mystery Data on a layer with at least 3";
	default: snprintf(w, sizeof w, "Win %u times without losing HP", j->need); break;
	}
	return w;
}

const char *job_progress(const Job *j) {
	static char w[128];
	const char *what = task(j);
	if (j->kind == JOB_QUIET && j->got) return "Battle won! Leave all Mystery Data sealed here";
	if (j->kind == JOB_LINK && j->got == 1) return "Use 1 more Navi chip or a Program Advance";
	if (j->kind == JOB_FIELD && j->got) return "Clean win! Open 2 Mystery Data here";
	if (j->kind != JOB_BRING && j->need > 1) snprintf(w, sizeof w, "%s (%u/%u)", what, j->got, j->need);
	else return what;
	return w;
}

const char *job_status_words(const char *words, const Job *job, bool due, bool in_hp) {
	static char buf[512];
	if (due) snprintf(buf, sizeof buf, "%s|%s", words, job_due_words(job, in_hp));
	else snprintf(buf, sizeof buf, "%s|@M %s", words, job_progress(job));
	return buf;
}

static const char *posting(const Job *j, bool where) {
	static const char *const place[] = { "|I'm at AsterLand!", "|Class 6-1,Lan!", "|I'll be in town." };
	static char w[256];
	snprintf(w, sizeof w, "%s|%s!|I'll give you %s!%s", posts[j->kind].hook, task(j), pay_name(j), where ? place[j->asker] : "");
	return w;
}

static const char *offer_words(const Job *j) {
	if (j->kind < JOB_KINDS && posts[j->kind].hook) return posting(j, false);
	static char w[256];
	switch (j->kind) {
	case JOB_BRING:
		snprintf(w, sizeof w, "Hey,kid! Got a sec?|I need %s chip. Big NetBattle!|Bring me one from your Pack?|I'll trade you my %s!",
			an_element(j->need), pay_name(j));
		break;
	case JOB_VOW:
		snprintf(w, sizeof w, "Heard about the guardians down there?|Bet you can't beat the next one|without a Mr.Prog's patch-up!|"
			"Do it,and %s are yours!", pay_name(j));
		break;
	case JOB_QUICK:
		snprintf(w, sizeof w, "Lan! Club challenge!|Win %u battles,ten seconds each!|Do it,and %s are yours!", j->need, pay_name(j));
		break;
	case JOB_EXPLORE:
		snprintf(w, sizeof w, "Oh,Lan! Perfect timing.|The lab needs Mystery Data readings.|Open every one on a layer!|"
			"Three or more. I'll pay %s.", pay_name(j));
		break;
	default:   /* (JOB_CLEAN: the club's, or the lab's) */
		if (j->asker == JOB_CLUB) snprintf(w, sizeof w, "Lan! Club challenge!|Win %u battles without a scratch!|The prize is %s!", j->need, pay_name(j));
		else snprintf(w, sizeof w, "Oh,Lan! The lab's studying clean wins.|Win %u battles without taking damage.|I'll pay %s for the data.",
			j->need, pay_name(j));
		break;
	}
	return w;
}

/* the asker's lines but the offer and the settling: taken just now, asked
 * again, waiting on it, too busy with another, turned down, thanked again */
enum { SAY_TAKEN, SAY_AGAIN, SAY_WAIT, SAY_BUSY, SAY_NO, SAY_AFTER, SAYS };
static const char *const says[JOB_ASKERS][SAYS] = {
	[JOB_BOARD] = { "Ha! Deal!|Don't let me down,kid!", "Don't let me down,kid!", "Still on it,kid?|Don't let me down!",
		"Got a request going already?|One at a time,kid. Next time!", "Too busy,huh? No problem.", "Thanks again,kid!" },
	[JOB_CLUB] = { "Yay! Good luck,Lan!", "Good luck,Lan!", "How's the challenge going,Lan?|The club's rooting for you!",
		"Oh,you've got a request already?|One at a time! Next time,then.", "Aww... Maybe next time!", "That was amazing,Lan!" },
	[JOB_LAB] = { "Wonderful! Good luck,Lan.", "Good luck down there,Lan.", "The readings? No rush,Lan.",
		"You've got a request going?|One at a time. Next time,then!", "I see. Maybe next time.", "Thanks again,Lan!" },
};

static const char *done_words(const Job *j) {
	switch (j->kind) {
	case JOB_SOLO: return "All that without calling in help!?|Try this one next time,kid!";
	case JOB_EDGE: return "Whew! You scared me there,kid!|Here,take some protection!";
	case JOB_LOCK: return "Where'd all their panels go!?|Teach us that one,Lan!";
	case JOB_RALLY: return "You came back stronger!?|We're putting you in charge of drills!";
	case JOB_QUIET: return "All the data's still in place!|Now I can run the test again.";
	case JOB_LINK: return "There! See that spike,Lan?|That's what I was looking for!";
	default: break;
	}
	if (j->asker == JOB_BOARD && j->kind != JOB_BRING && j->kind != JOB_VOW) return "No kidding!?|You beat me fair and square,kid!";
	switch (j->asker) {
	case JOB_BOARD: return j->kind == JOB_VOW ? "You actually did it!?|Not one patch-up... Respect!|Here. You earned it." : "That's the one! Thanks,kid!|A deal's a deal. Here!";
	case JOB_CLUB: return "You did it,Lan!|The whole club saw it!|Here's your prize!";
	default: return "The readings came through!|Wonderful work,Lan. Here!";
	}
}

static const char *failed_words(const Job *j) {
	switch (j->asker) {
	case JOB_BOARD: return j->kind == JOB_VOW ? "Heh. Had a patch-up,huh?|No shame in that,kid." : "No worries. Next time,kid!";
	case JOB_CLUB: return "Aww,not quite...|Next time,Lan!";
	default: return "No readings this time?|Don't worry about it,Lan.";
	}
}

const char *job_done_words(const Job *j) {
	if (j->state == JOB_FAILED && j->kind == JOB_SOLO) return "@M We used a Navi chip,Lan...|@M There goes our bet!";
	if (j->state == JOB_FAILED && j->kind == JOB_DRY) return "@M Oops! That was a Recovery chip!|@M There goes our bet,Lan!";
	if (j->state == JOB_FAILED) return "@M We missed the dare,Lan...|@M But we got through!";
	if (j->asker == JOB_BOARD && j->kind != JOB_VOW) return "@M We won the bet,Lan!";
	switch (j->asker) {
	case JOB_BOARD: return "@M We did it without a patch-up!|@M The NetBattler owes us,Lan!";
	case JOB_CLUB: return "@M Lan! That's the club's challenge done!|@M Let's tell them next time we're home!";
	default: return "@M That's the lab's readings,Lan!|@M Let's tell him next time we're home!";
	}
}

const char *job_due_words(const Job *job, bool in_hp) {
	static const char *const where[JOB_ASKERS] = { "@M He's at AsterLand's board!", "@M Let's stop by the Academy!", "@M He's out in town somewhere!" };
	static const char *const who[JOB_ASKERS] = { "the NetBattler", "the club", "the man from the lab" };
	static char w[160];
	int k = job->asker < JOB_ASKERS ? job->asker : JOB_LAB;
	/* (in Lan's HP the courier settles it, issue #841) */
	if (in_hp && job->kind == JOB_BRING)
		snprintf(w, sizeof w, "@M Lan,the NetBattler wants %s chip!|@M That Mr.Prog can take it to him!", an_element(job->need));
	else if (in_hp && job->state == JOB_DONE) snprintf(w, sizeof w, "@M Lan,that Mr.Prog has %s's reward!", who[k]);
	else if (in_hp) snprintf(w, sizeof w, "@M We didn't finish %s's request...|@M That Mr.Prog has word from them.", who[k]);
	else if (job->kind == JOB_BRING)
		snprintf(w, sizeof w, "@M Lan,the NetBattler wants %s chip!|@M One from our Pack. %s", an_element(job->need), where[k] + 3);
	else if (job->state == JOB_DONE) snprintf(w, sizeof w, "@M Lan,%s's reward is waiting!|%s", who[k], where[k]);
	else snprintf(w, sizeof w, "@M We didn't finish %s's request...|@M Let's tell them.", who[k]);
	return w;
}

const char *job_broken_words(void) { return "@M Uh-oh... That patch-up broke our vow.|@M Oh well. Safety first,Lan!"; }

const char *job_vow_words(void) { return "@M Remember our vow,Lan!|@M No Mr.Prog patch-ups this time!"; }

/* ---- on BN6's Request BBS (request_bbs.c) ---- */

const char *job_bbs_title(const Job *j) {
	if (j->kind < JOB_KINDS && posts[j->kind].title) return posts[j->kind].title;
	static char w[16];
	switch (j->kind) {
	case JOB_BRING: snprintf(w, sizeof w, "Need %s Chip", element_name(j->need)); break;
	case JOB_VOW: return "Guardian Dare!";
	case JOB_QUICK: return "Speed Busting!";
	case JOB_EXPLORE: return "Data Readings";
	default: return j->asker == JOB_CLUB ? "Clean Sweep!" : "Clean Win Data";
	}
	return w;
}

/* the post, in its poster's voice, and where they wait: they pay there */
const char *job_bbs_post(const Job *j) {
	if (j->kind < JOB_KINDS && posts[j->kind].hook) return posting(j, true);
	static char w[256];
	switch (j->kind) {
	case JOB_BRING:
		snprintf(w, sizeof w, "Big NetBattle coming up! I need %s chip.|One from your Pack,for my %s!|"
			"I'm right here in AsterLand.", an_element(j->need), pay_name(j));
		break;
	case JOB_VOW:
		snprintf(w, sizeof w, "Think you're tough?|Beat the next guardian without a patch-up!|"
			"Pull it off and %s are yours. I'm in AsterLand.", pay_name(j));
		break;
	case JOB_QUICK:
		snprintf(w, sizeof w, "Club challenge! Win %u battles,ten seconds each!|The prize is %s!|Come find us in class 6-1!", j->need, pay_name(j));
		break;
	case JOB_EXPLORE:
		snprintf(w, sizeof w, "The lab needs Mystery Data readings!|Open every one on a layer,three or more. I'll pay %s.|"
			"You'll find me out in town.", pay_name(j));
		break;
	default:
		if (j->asker == JOB_CLUB)
			snprintf(w, sizeof w, "Club challenge! Win %u battles without a scratch!|The prize is %s!|Come find us in class 6-1!", j->need, pay_name(j));
		else snprintf(w, sizeof w, "The lab's studying clean wins!|Win %u battles without taking damage.|"
			"I'll pay %s. You'll find me out in town.", j->need, pay_name(j));
		break;
	}
	return w;
}

const char *job_terms(const Job *j) { return task(j); }
const char *job_payment(const Job *j) { return pay_name(j); }

/* ---- the scripts ---- */

/* ts_check_flag: on to `yes` where `flag` is set */
static void if_flag(TextArchive *t, int flag, int yes) {
	uint8_t b[] = { 0xEF, 0x00, (uint8_t)flag, (uint8_t)(flag >> 8), (uint8_t)yes, 0xFF };
	ta_bytes(t, b, sizeof b);
}

/* the held request settled: its flags as the director keeps them */
static void settled(TextArchive *t) {
	ta_flag_set(t, JOB_SETTLED_FLAG);
	ta_flag_clear(t, JOB_HELD_FLAG);
}

/* the pay given, as BN6 gives it, and told */
static void give_pay(TextArchive *t, const Job *j, bool *first) {
	uint32_t n = j->pay;
	switch (j->pay_kind) {
	case PAY_ZENNY: case PAY_BUGFRAGS: {
		/* (ts_check_give_zenny, ts_check_give_bug_frags) */
		uint8_t b[] = { 0xEF, (uint8_t)(j->pay_kind == PAY_ZENNY ? 0x0E : 0x12), (uint8_t)n, (uint8_t)(n >> 8), (uint8_t)(n >> 16), (uint8_t)(n >> 24),
			0xFF, 0xFF, 0xFF };
		ta_bytes(t, b, sizeof b);
		ta_got(t, pay_name(j), first);
		break;
	}
	case PAY_CHIP: {
		ChipInfo ci;
		chip_info(j->pay, &ci);
		ta_give_chip(t, j->pay, j->code, 1);
		ta_got_chip(t, ci.name, j->code, first);
		break;
	}
	default:
		ta_give_hp_memory(t, (int)n);
		ta_got_hp(t, (int)n, first);
		break;
	}
}

/* the asker whose request the last run ended holding, at the next run's
 * first visit (a playtester's bet went with his run without a word,
 * session 69) */
static const char *lost_words(int asker) {
	switch (asker) {
	case JOB_BOARD: return "Heard about your last dive,kid.|Forget our deal. Fresh start!";
	case JOB_CLUB: return "Lan! We heard about your dive...|Forget that challenge. Here's a new one!";
	default: return "Your readings stopped last time,Lan...|Never mind my request. Here's another.";
	}
}

static int offer_script(TextArchive *t, int face, const Job *j, bool lost) {
	int k = j->asker;
	int again = ta_say(t, face, says[k][SAY_AGAIN]);
	int busy = ta_say(t, face, says[k][SAY_BUSY]);
	int no = ta_say(t, face, says[k][SAY_NO]);
	int i = ta_script(t);
	if_flag(t, JOB_TAKE_FLAG + k, again);
	if_flag(t, JOB_HELD_FLAG, busy);
	bool first = true;
	if (lost) ta_pages(t, lost_words(k), face, &first);
	ta_pages(t, offer_words(j), face, &first);
	/* (a vow costs a run its heals: it starts on No) */
	ta_ask_in(t, face, "Will you take it?\n", no, true, j->kind == JOB_VOW);
	ta_flag_set(t, JOB_TAKE_FLAG + k);
	ta_flag_set(t, JOB_HELD_FLAG);
	ta_pages(t, says[k][SAY_TAKEN], face, &first);
	ta_end(t);
	return i;
}

/* Who settles the held request, and in what words: its asker where they
 * stand, or the courier in Lan's HP in their name (issue #841). The
 * script is one, so a request is settled once, either place. */
typedef struct {
	int face;
	const char *done;     /* the pay handed over */
	const char *failed;   /* a request not done, let go */
	const char *intro;    /* before a chip is looked for, NULL none */
	const char *none;     /* no chip of the element in the Pack */
	const char *give_up;  /* ... and the question */
	const char *keep;     /* No: the request kept */
	const char *pick;     /* more than one kind fits: before BN6's Chip Trader's screen (issue 842) */
} Settler;

/* the pay handed over and the request settled: what each chip's handover
 * ends in */
static int paid_script(TextArchive *t, const Settler *s, const Job *j) {
	int i = ta_script(t);
	bool first = false;   /* (after "Lan handed over") */
	ta_pages(t, s->done, s->face, &first);
	give_pay(t, j, &first);
	/* The take flags were cleared on arrival. Mark a paid trade before
	 * settlement, distinct from giving up with an empty Pack. */
	ta_flag_set(t, JOB_TAKE_FLAG + JOB_BOARD);
	settled(t);
	ta_end(t);
	return i;
}

/* a chip handed over: `id` in `code`, taken from the Pack, then on to the
 * pay */
static int hand_over(TextArchive *t, int id, int code, int paid, bool first) {
	ChipInfo ci;
	chip_info(id, &ci);
	int i = ta_script(t);
	char line[ROM_NAME_CODE + 24];
	snprintf(line, sizeof line, "Lan handed over:\n\"%s %c\".", ci.name, code == 26 ? '*' : 'A' + code);
	ta_page(t, FACE_NONE, line, first);
	uint8_t take[] = { 0xF4, 0x11, (uint8_t)id, (uint8_t)(id >> 8), (uint8_t)code, 1 };   /* ts_item_take_chip */
	ta_bytes(t, take, sizeof take);
	ta_jump(t, paid);
	return i;
}

/* ts_check_pack_chip_code: on to `to` where chip c of the talk's is in the Pack, one or more */
static void if_packed(TextArchive *t, const JobTalk *jt, int c, int to) {
	uint8_t has[] = { 0xEF, 0x09, (uint8_t)jt->bring_chip[c], (uint8_t)(jt->bring_chip[c] >> 8), (uint8_t)jt->bring_code[c], 1, (uint8_t)to, (uint8_t)to, 0xFF };
	ta_bytes(t, has, sizeof has);
}

/* the chips that fit, more than one kind in the Pack: BN6's Chip Trader's
 * screen over them alone (bring_choice.c); its Yes and its B both go on in
 * job_bring_after */
static int pick_script(TextArchive *t, const Settler *s, bool first) {
	int i = ta_script(t);
	ta_pages(t, s->pick, s->face, &first);
	static const uint8_t trader[] = { 0xFB, 0x06, BRING_OPEN, 0xFF };   /* ts_start_chip_trader */
	ta_bytes(t, trader, sizeof trader);
	ta_wait(t);
	ta_end(t);
	return i;
}

/* a chip asked for: where one kind of those of the element MegaMan holds is
 * in the Pack as Lan talks, that one handed over; where more, the player's
 * pick of them (issue 842); where none, where it has to be, and whether to
 * let the request go */
static int bring_script(TextArchive *t, const Settler *s, const JobTalk *jt, int after) {
	int paid = paid_script(t, s, &jt->job), hand[JOB_BRING_MAX], first_of[JOB_BRING_MAX];
	bool first = !s->intro;
	for (int c = 0; c < jt->nbring; ++c) hand[c] = hand_over(t, jt->bring_chip[c], jt->bring_code[c], paid, first);
	int pick = pick_script(t, s, first);
	/* (chip c the first in the Pack: another after it, and it is a pick) */
	for (int c = 0; c < jt->nbring; ++c) {
		first_of[c] = ta_script(t);
		for (int d = c + 1; d < jt->nbring; ++d) if_packed(t, jt, d, pick);
		ta_jump(t, hand[c]);
	}
	int keep = ta_say(t, s->face, s->keep);
	int none = ta_script(t);
	ta_pages(t, s->none, s->face, &first);
	ta_ask_in(t, s->face, s->give_up, keep, true, true);
	ta_pages(t, s->failed, s->face, &first);
	settled(t);
	ta_end(t);
	int i = ta_script(t);
	if (after >= 0) if_flag(t, JOB_SETTLED_FLAG, after);
	first = true;
	if (s->intro) ta_pages(t, s->intro, s->face, &first);
	for (int c = 0; c < jt->nbring; ++c) if_packed(t, jt, c, first_of[c]);
	ta_jump(t, none);
	return i;
}

/* the held request settled by `s`: a chip asked for, the pay, or a word
 * where it was not done; `after` what is said once it is (-1 none) */
static int settle(TextArchive *t, const Settler *s, const JobTalk *jt, int after) {
	if (jt->job.kind == JOB_BRING) return bring_script(t, s, jt, after);
	int i = ta_script(t);
	if (after >= 0) if_flag(t, JOB_SETTLED_FLAG, after);
	bool first = true;
	if (jt->job.state == JOB_DONE) {
		ta_pages(t, s->done, s->face, &first);
		give_pay(t, &jt->job, &first);
	} else ta_pages(t, s->failed, s->face, &first);
	settled(t);
	ta_end(t);
	return i;
}

/* the faces the held request was last made to be settled with, the
 * asker's and the courier's: theirs again after the Chip Trader's screen */
static int asker_face = FACE_NONE, courier_face = FACE_NONE;

/* the asker's voice */
static Settler asker_settler(int face, const JobTalk *jt) {
	static char none[128];
	snprintf(none, sizeof none, "No %s chip in your Pack?|From your Pack,kid. Not your Folder!", element_name(jt->job.need));
	asker_face = face;
	return (Settler){ face, done_words(&jt->job), failed_words(&jt->job), NULL, none, "Give up on it?\n", "I'll wait,then!",
		"Whoa,you've got a few!|Which one'll you trade me,kid?" };
}

static int settle_script(TextArchive *t, int face, const JobTalk *jt) {
	Settler s = asker_settler(face, jt);
	/* (thanked again where it was done; a request let go, let go again) */
	const Job *j = &jt->job;
	bool kept = j->kind == JOB_BRING || j->state == JOB_DONE;
	return settle(t, &s, jt, ta_say(t, face, kept ? says[j->asker][SAY_AFTER] : failed_words(j)));
}

/* the courier's voice, in the asker's name; `rest` his news after a request kept */
static Settler courier_settler(int face, const JobTalk *jt, const char *rest) {
	static const char *const who[JOB_ASKERS] = { "THE NETBATTLER", "THE NETBATTLE CLUB", "THE MAN FROM THE LAB" };
	const Job *j = &jt->job;
	const char *name = who[j->asker < JOB_ASKERS ? j->asker : JOB_LAB];
	static char done[96], failed[96], intro[96], none[96], keep[160];
	courier_face = face;
	if (j->kind == JOB_BRING) snprintf(done, sizeof done, "I'LL RUN IT OVER TO ASTERLAND!|HE LEFT THIS HERE FOR THE TRADE!");
	else snprintf(done, sizeof done, "DELIVERY,DELIVERY!|%s SENT THIS FOR YOU!", name);
	snprintf(failed, sizeof failed, "MESSAGE,MESSAGE!|%s SAYS NOT TO WORRY!", name);
	if (j->kind == JOB_BRING) snprintf(failed, sizeof failed, "OK! I'LL LET HIM KNOW!");
	snprintf(intro, sizeof intro, "%s WANTS %s CHIP!", name, an_element(j->need));
	for (char *c = intro; *c; ++c)
		if (*c >= 'a' && *c <= 'z') *c = (char)(*c - 'a' + 'A');
	snprintf(none, sizeof none, "NONE IN YOUR PACK!?|THE PACK,NOT THE FOLDER!");
	snprintf(keep, sizeof keep, "I'LL BE RIGHT HERE!%s%s", rest && *rest ? "|" : "", rest ? rest : "");
	return (Settler){ face, done, failed, intro, none, "GIVE UP ON IT?\n", keep, "YOU HAVE A FEW!|WHICH ONE SHOULD I TAKE HIM?" };
}

int job_courier_script(TextArchive *t, int face, const JobTalk *jt, const char *rest) {
	Settler s = courier_settler(face, jt, rest);
	return settle(t, &s, jt, -1);
}

int job_bring_after(TextArchive *t, const JobTalk *jt, bool in_hp, int id, int code) {
	Settler s = in_hp ? courier_settler(courier_face, jt, NULL) : asker_settler(asker_face, jt);
	if (id <= 0) return ta_say(t, s.face, s.keep);
	int paid = paid_script(t, &s, &jt->job);
	return hand_over(t, id, code, paid, true);
}

int job_bring_ask(TextArchive *t) {
	int i = ta_script(t);
	/* (as BN6's own "Add these 3?" asks: MegaMan's face, Yes and No both on, its answer the screen's to read) */
	ta_ask_in(t, FACE_MEGAMAN, "Lan,trade this one?\n", 0xFF, false, false);
	ta_end(t);
	return i;
}

int job_script(TextArchive *t, int asker, int face, const char *plain) {
	const JobTalk *jt = asker >= 0 && asker < JOB_ASKERS ? &job_talk[asker] : NULL;
	switch (jt ? jt->mode : JOB_TALK_NONE) {
	case JOB_TALK_OFFER: return offer_script(t, face, &jt->job, jt->lost);
	case JOB_TALK_WAIT: return ta_say(t, face, says[asker][SAY_WAIT]);
	case JOB_TALK_SETTLE: return settle_script(t, face, jt);
	default: return ta_talk(t, plain, face);
	}
}

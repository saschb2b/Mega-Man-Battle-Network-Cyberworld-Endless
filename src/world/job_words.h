/* The askers' talk at home (job_words.c, docs/world/home/jobs.md; docs/
 * docs/voice/rules.md): a request offered, taken, waited on and settled, and what
 * MegaMan says of one in the Net. */
#ifndef CW_JOB_WORDS_H
#define CW_JOB_WORDS_H

#include <stdbool.h>

#include "jobs.h"
#include "text.h"

/* The event flags their scripts set: request k taken (Yes), a request
 * held (taken and not yet settled), the held one settled (paid, handed
 * over, or let go). The director keeps them at each visit and acts on
 * them as they are set. */
#define JOB_TAKE_FLAG    0x1460   /* + asker, JOB_ASKERS of them */
#define JOB_HELD_FLAG    0x1463
#define JOB_SETTLED_FLAG 0x146A

/* What an asker says at this visit, set by the director before home's
 * places are installed: nothing of a job, a request to offer, the one
 * held from them to wait on or to settle. */
enum { JOB_TALK_NONE, JOB_TALK_OFFER, JOB_TALK_WAIT, JOB_TALK_SETTLE };
#define JOB_BRING_MAX 8
typedef struct {
	int mode;
	Job job;
	/* a request for a chip: those of its element MegaMan holds (Pack or
	 * Folder, the script checking the Pack as Lan talks) */
	int nbring, bring_chip[JOB_BRING_MAX], bring_code[JOB_BRING_MAX];
	/* the last run ended holding their request: their word on it first */
	bool lost;
} JobTalk;
extern JobTalk job_talk[JOB_ASKERS];

/* Asker `asker`'s script at this visit, spoken with `face`; `plain` its
 * words where it has no job to talk of. */
int job_script(TextArchive *t, int asker, int face, const char *plain);
/* After BN6's Chip Trader's screen opened for the held Bring request
 * (bring_choice.h), by its asker or by the courier in Lan's HP (`in_hp`):
 * `id` in `code` chosen there and handed over, then the pay; or, `id` 0,
 * nothing chosen and the request kept. Its script in `t`. */
int job_bring_after(TextArchive *t, const JobTalk *jt, bool in_hp, int id, int code);
/* MegaMan's question on that screen, once its chip is put in: script 0 of
 * `t`, Yes and No both going on, the screen reading the answer. */
int job_bring_ask(TextArchive *t);
/* Request `j` on BN6's Request BBS at AsterLand (request_bbs.c): its title
 * in the board's list (14 letters at most), and its post as the board reads
 * it out, in the poster's own words: what it asks, the pay, where they wait. */
const char *job_bbs_title(const Job *j);
const char *job_bbs_post(const Job *j);
/* Plain terms and full payment for the courier's request screen. */
const char *job_terms(const Job *j);
const char *job_payment(const Job *j);

/* The courier in Lan's HP settling the held request in its asker's name
 * (issue #841): the asker's pay handed over, the chip asked for taken from
 * the Pack, or their word where it was not done; `rest` what he says after
 * where the request is kept (NULL none). Its first script's index. */
int job_courier_script(TextArchive *t, int face, const JobTalk *jt, const char *rest);

/* MegaMan at home on the held request, now up for settling (`job`): its
 * reward waiting, or the asker to tell, and where they are; in Lan's HP
 * (`in_hp`), the courier who settles it there. */
const char *job_due_words(const Job *job, bool in_hp);
/* MegaMan in the Net: a request done, a vow broken, the vow's reminder. */
const char *job_done_words(const Job *j);
const char *job_progress(const Job *j);
/* The request line appended to the run's status chat. */
const char *job_status_words(const char *words, const Job *job, bool due, bool in_hp);
const char *job_broken_words(void);
const char *job_vow_words(void);

#endif

/* Jobs at home, the director's part (director_jobs.c, docs/world/home/ piece
 * 5): the askers' talk at a visit, the job taken and settled, and its
 * course in the Net. */
#ifndef CW_DIRECTOR_JOBS_H
#define CW_DIRECTOR_JOBS_H

#include <stdbool.h>
#include <stdio.h>

#include "jobs.h"

/* Before home's places are installed: what each asker says at this visit;
 * after: their scripts' flags as the run's job has them. */
void home_jobs_visit(void);
void home_jobs_flags(void);
/* One of the jobs' flags set at home (EV_JOB): a request taken, the held
 * one settled. */
void home_jobs_flag(int flag);
/* Only the successful settlement starts this transient effect. */
void home_job_clear(const Job *job);
bool home_job_clear_frame(bool free_field);
void home_job_clear_describe(FILE *f);
/* Each frame at home: the asker on after BN6's Chip Trader's screen
 * chose a Bring request's chip, or was left (bring_choice.h). */
void home_jobs_bring(void);
/* A battle begins (MegaMan's HP), runs (its frames), and ends: won or
 * not, MegaMan's HP after it, its frames (-1: as counted). */
void home_jobs_battle_start(void);
void home_jobs_guardian(int hp, int max_hp);
void home_jobs_battle_frame(void);
void home_jobs_battle_end(bool won, int hp, int frames);
/* A layer left: its Mystery Data opened or not (and counted, below). */
void home_jobs_layer_left(void);
/* The layer's Mystery Data opened, and what they held, into the run's
 * economy's counts (runlog.h): as it is left, or the run ends on it */
void home_jobs_md_counted(void);
/* Each frame on a layer: a Mr.Prog's patch, the guardian's fall. */
void home_jobs_watch(void);
/* MegaMan's word on the job, once a word can be said. */
void home_jobs_words(void);
/* The state in words: the run's request (its kind, where it stands, how
 * far it has counted) and the visit's flags (a request held, the held one
 * settled); reads only (docs/devtools/scenarios.md) */
void home_jobs_describe(FILE *f);
/* L at home: `words`, and a word on the held request where it is up for
 * settling. */
const char *home_jobs_status(const char *words);

/* A vow's HPMemory at a visit begun at BN6's cap made the zenny they cost at the act's Net Dealer (director_hp_cap.c, issue 967). */
void director_hp_cap_pay(Job *j);

#endif

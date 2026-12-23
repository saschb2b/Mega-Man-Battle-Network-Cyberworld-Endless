/* The dev pacing report: every act's random battles and guardians against
 * their bands, without the game (pacing_report.c, docs/devtools/). */
#ifndef CW_PACING_REPORT_H
#define CW_PACING_REPORT_H

#include <stdio.h>

/* Writes the report to `path`; 0 when written. */
int pacing_report_run(const char *path);

/* Its part on the encounter groups (pacing_groups.c): each ROM set's
 * pool by act, how many ways each template fills, and group battles
 * rolled against the band, the cap on one hit and the pressure cap. How
 * many lie past a limit. */
int pacing_groups_report(FILE *out);
/* ... and on the acts' arcs (pacing_groups.c; group_arc.h): for every
 * act's areas, runs' arcs rolled by their seeds: how many acts have one,
 * the share with a signature of the area's own, the signatures' variety,
 * each beat and the Server's challenge against its limits. How many lie
 * past one. */
int pacing_arcs_report(FILE *out);

/* ... and on the battles the NaviCust's OilBody, Fish, Battery and Jungle bring (pacing_lures.c): the share that hold their
 * element with and without the program, by act and area. How many more lie past the band with it. */
int pacing_lures_report(FILE *out);

/* ... and on issue #1057's Navis (pacing_legends.c): the older Net's legends' forms beside the deep acts' bands and how often
 * a fork offers each, and where the nine are met over a first cycle. How many legends' first forms lie inside their band. */
int pacing_legends_report(FILE *out);

#endif

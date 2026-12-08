/* What the older Net's legends say, and MegaMan and Lan before and after
 * them (legend_lines.c; docs/voice/rules.md, docs/game/bosses/legends.md):
 * the fork's warning, the act's arrival, L's word and the last stop, their
 * meetings by record, last words, card and data. `step` is legend.h's
 * legend_step (0 the first meeting's form, 1 once beaten, 2 a later Net). */
#ifndef CW_LEGEND_LINES_H
#define CW_LEGEND_LINES_H

#include <stdbool.h>

#include "rivals.h"

/* Their meeting by their record `r`: the legend's boxes and MegaMan's and
 * Lan's (ta_talk's), the battle's call last */
const char *legend_intro(int navi, int step, const Rival *r);
/* Their last word, beaten */
const char *legend_defeat(int navi, int step);
/* Their title card's top line and the line under the name */
void legend_card(int navi, int step, const char **top, const char **sub);
/* The name on the card: his game's for his form `version` */
const char *legend_name(int navi, int version);
/* What their data says as it is taken: its head and MegaMan's words */
const char *legend_reward_head(int navi);
const char *legend_reward_words(int navi);
/* The fork's row in Lan's HP: MegaMan's read of the legend's way (the
 * warning: what waits, sensed, never named before they have met), and
 * the line under its name */
const char *legend_read(int navi, bool known);
const char *legend_fact(void);
/* On the act's way, the legend taken: arriving on its first layer, L's
 * word on its layers, and the last stop's first box (with its "|@M " for
 * the box after it) */
const char *legend_arrival(int navi, bool known);
const char *legend_brief(int navi, bool known);
const char *legend_last_stop(int navi, bool known);
/* The PET's next step on the second screen, before they have met */
const char *legend_signal(void);
/* A bystander's word on the act's layers, never his name */
const char *legend_rumor(void);

#endif

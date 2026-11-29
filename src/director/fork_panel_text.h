/* The ROUTE panel's words (fork_panel_text.c): its name, its pills, and
 * the small capitals under a way's name. */
#ifndef CW_FORK_PANEL_TEXT_H
#define CW_FORK_PANEL_TEXT_H

#include <stdbool.h>
#include <stddef.h>

const char *fork_text_title(void);
const char *fork_text_navigator(void);
/* The count on the band, FOLDER EDIT's pill: "2 WAYS" */
void fork_text_count(char *out, size_t n, int ways);
/* A way's pill by its kind (WAY_*); NULL for the plain line */
const char *fork_text_pill(int kind);
/* A place MegaMan cannot read: the Glitch layer's, a sealed way's */
const char *fork_text_unknown(void);
/* What a layer holds, strongest first, a line each into `line` (FORK_LINES
 * of 36): its HOLDS_* bits (net.h), `dark` a dark layer's board; `portal`
 * leaves out what every act's first layer holds; how many were written */
int fork_text_calls(char line[][36], int most, unsigned holds, bool dark, bool portal);
/* A way's guardian: his name where MegaMan knows him, "???" else; where
 * the act's arena holds a tournament, that three wait in a row */
void fork_text_guardian(char *out, size_t n, const char *name, bool bracket);
/* The Undernet's detour and the Glitch layer's, their two lines */
const char *fork_text_detour(int line);
const char *fork_text_glitch(void);
const char *fork_text_sealed(void);

#endif

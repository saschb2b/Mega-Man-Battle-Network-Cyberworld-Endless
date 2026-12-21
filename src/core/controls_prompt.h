/* Compact, mapped prompts for a PET information page or a field hint. */
#ifndef CW_CONTROLS_PROMPT_H
#define CW_CONTROLS_PROMPT_H
#include "buttons.h"
#include <stdbool.h>
#include <stdint.h>

enum { CONTROL_KEY_H = 12, CONTROL_TAB_H = 10 };
/* Two tabs on a look_window field. The key goes on the destination. */
int control_toggle_span(int w, uint32_t key, const char *label);
void control_toggle(int x, int y, int w, bool second, uint32_t key, const char *current, const char *label);
int control_key_width(uint32_t button);
void control_key(int x, int y, uint32_t button, bool lit);
int control_hint_width(uint32_t button, const char *action);
void control_hint(int x, int y, uint32_t button, const char *action);
/* Shortcuts in the information strip, seven pixels high. */
int control_tag_width(uint32_t button, const char *action);
void control_tag(int right, int y, uint32_t button, const char *action);
/* The usual PET page, with {A} and {B} at the start of an action
 * and {<>} for the direction arrows. A chip's bare code stays a letter. */
int control_info(const char *text, int x, int y, int w, int lines);
#endif

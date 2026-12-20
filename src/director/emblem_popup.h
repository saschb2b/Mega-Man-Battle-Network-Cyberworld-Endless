#ifndef CW_EMBLEM_POPUP_H
#define CW_EMBLEM_POPUP_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* The free field, once per displayed frame. A tap still opens the PET. */
void emblem_popup_frame(bool field);
bool emblem_popup_input(void);
uint32_t emblem_popup_keys(uint32_t keys);
void emblem_popup_draw(void);
void emblem_popup_close(void);
void emblem_popup_describe(FILE *f);

#endif

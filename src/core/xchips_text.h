/* Chip descriptions and partner status for the PET. */
#ifndef CW_XCHIPS_TEXT_H
#define CW_XCHIPS_TEXT_H

#include <stddef.h>

/* Cards with a special effect or Real Operation order, three lines of up to nine cells. */
const char *const *xchips_text_card(int id);

/* The partner's form, the foes its call reaches and its health in the native chip card. */
void xchips_text_partner(char lines[3][16], int chip, int hp, int max);
/* What its call does, in a line: "Power 120   Hits row"; and the foes it reaches alone (a PartnerBlow's reach). */
void xchips_text_call(char *out, size_t n, int ai, int form);
const char *xchips_text_reach(int reach);

/* A saved chip's name by game and chip ID, e.g. BN5-12. */
void xchips_text_name(int game, int chip, char *out, size_t n);
/* Its description, three lines as the folder's box shows them (nine
 * letters at most, as BN6's own) */
extern const char *const xchips_text_desc[3];
/* ... BN6's own DarkChip `bn6` (286-290) where BN5's ROM is not read: BN6 keeps none, so ours; NULL for another id */
const char *const *xchips_text_bn6_dark(int bn6);

#endif

/* The PET's words for a chip of Battle Network 5's where its ROM is not
 * read (docs/multirom/one-net.md, call 4): the placeholder a
 * saved folder, pack and Library keep it as, which sits out of battles. */
#ifndef CW_XCHIPS_TEXT_H
#define CW_XCHIPS_TEXT_H

#include <stddef.h>

/* The partner's current form and health in the native chip card. */
void xchips_text_partner(char lines[3][16], int form, int hp, int max);

/* Its name, by BN5's chip id ("BN5-12": its number there) */
void xchips_text_name(int bn5, char *out, size_t n);
/* Its description, three lines as the folder's box shows them (nine
 * letters at most, as BN6's own) */
extern const char *const xchips_text_desc[3];
/* ... BN6's own DarkChip `bn6` (286-290) where BN5's ROM is not read: BN6 keeps none, so ours; NULL for another id */
const char *const *xchips_text_bn6_dark(int bn6);
/* ... and one of Battle Network 4's (docs/multirom/bn4-chips.md): "BN4-82", its lines */
void xchips_text_name4(int bn4, char *out, size_t n);
extern const char *const xchips_text_desc4[3];

#endif

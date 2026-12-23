/* A picture of a few colours made twice as large, its steps rounded off into
 * slopes (the rule known as Scale2x): what is drawn larger than its pixels,
 * and turned, keeps clean edges that way. */
#ifndef CW_DOUBLED_H
#define CW_DOUBLED_H

#include <stdint.h>

/* `w` by `h` colours' numbers in, twice as many each way out. */
void doubled(const uint8_t *in, int w, int h, uint8_t *out);

#endif

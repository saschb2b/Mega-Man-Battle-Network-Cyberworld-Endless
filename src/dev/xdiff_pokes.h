/* The differential's pokes, the comparator's own test (issue #82; docs/devtools/differential.md,
 * The trace's moved ranges): a spec's or mutation's bytes written into BN6's copy of moved code after the
 * install, its address the moved range's copy the spec's battle runs, or a call's veneer aimed
 * at another routine. */
#ifndef CW_XDIFF_POKES_H
#define CW_XDIFF_POKES_H

#include <stdbool.h>

#include "xdiff_spec.h"

/* The spec's pokes into BN6's core: those in ROM (ram false) after the install, those in EWRAM and
 * IWRAM (ram true) once the game has booted, over what it copied there; each printed as written */
void xd_pokes_put(const Spec *s, bool ram);

#endif

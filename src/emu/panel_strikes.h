/* What strikes on each panel, BN6's own list (bn6_panels.h,
 * BN6_PANEL_STRIKES; docs/rom/battle.md, What strikes on each panel), where
 * we end an object that BN6 lets end itself. One of BN6's takes its strike
 * off its panels in its own update; its destroy frees its collision data
 * and leaves the bits, which strike for the rest of the battle with
 * whatever takes that data next, drawn by nothing. */
#ifndef CW_PANEL_STRIKES_H
#define CW_PANEL_STRIKES_H

#include <stdint.h>

/* In a hook: object `o` ended by its own destroy from its next frame, as
 * the battle's end ends it, its strike off the panels first. The one way to
 * end a battle's object by hand. */
void panel_strikes_end(uint32_t o);

/* Between frames, the panels struck on now: by the objects bound to
 * `parent`, and by none that is still there (0, or MegaMan is hit by
 * nothing he can see). */
int panel_strikes_by(uint32_t parent);
int panel_strikes_stray(void);

#endif

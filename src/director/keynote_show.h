/* SciLab's keynote (docs/game/keynote.md): the film in the PET's mail,
 * played by the game itself. The game is kept as it stands (lab_battle.h's
 * snapshot, rom_undo.h's ROM copy), its own characters play the show in a
 * hall of ours on the running core, in its own chat boxes, and at the end
 * all of it is put back: where MegaMan stood, what the PET showed, the
 * song's own bar.
 *
 * The core's frames are the show's while it is on (director.h,
 * director_keynote_on): nothing of the run's or home's logic sees one, and
 * nothing is saved. */
#ifndef CW_KEYNOTE_SHOW_H
#define CW_KEYNOTE_SHOW_H

#include <stdbool.h>
#include <stdio.h>

/* It begins, from the map or from BN6's PET open over it: the picture goes
 * dark, and comes back so at its end; false where the game cannot be kept
 * now. In the dark `told` (NULL none) hears whether the hall stands: it
 * wants 1.5 MB, which a small device may not have */
bool keynote_open(void (*told)(bool stands));
/* ... from the scene of that name on (a dev step's) */
void keynote_open_at(const char *scene);
/* `keynote STATE cue N box K/N` while it is on; reads only */
void keynote_show_describe(FILE *f);

#endif

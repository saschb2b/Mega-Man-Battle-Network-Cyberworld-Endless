/* A called virus's attack by its family (docs/rom/virus-families.md, A
 * family's attack): whether a foe stands where it strikes, and its own
 * decision set so that it strikes now. From a hook (hook.h). */
#ifndef CW_PARTNER_MOVES_H
#define CW_PARTNER_MOVES_H
#include <stdbool.h>
#include <stdint.h>

/* The nearest foe of actor `o`: ahead in its row within `reach` columns
 * (PET_NEAR a sword's: in the column in front in the rows beside it too), or
 * (PET_ANY) wherever it stands; 0 none. */
uint32_t partner_foe(uint32_t o, int reach);
/* As virus `o` decides (BN6_ACTION_DECIDES): its next step the family's attack, on the foe partner_foe gives. */
void partner_attacks(uint32_t o, int ai, int form);
/* Whether the family strikes along its row with no foe in it. */
bool partner_swings(int ai);
/* Whether its body is its blow, and no shot, wave or blade it sends out. */
bool partner_rams(int ai);
/* Each frame of an attack, before it runs: a BigHat's bomb, a Cragger's fist
 * and a Gunner's shots kept on their foe until they are off. False where it
 * breaks off: a Nghtmare's slash that its foe has left. */
bool partner_aims(uint32_t o, int ai);
#endif

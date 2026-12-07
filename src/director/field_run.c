/* The run on the field turned round (settings.ini's `run = always`,
 * field_buttons.h; issue #916): where MegaMan or Lan walks free, the pad
 * held with no B runs and B held with the pad walks. BN6's own run is all
 * it is, its speed and its steps the game's (docs/game/fidelity.md); only
 * the button that asks for it changes. Everywhere else B is BN6's: a
 * battle's buster, a menu's and the PET's back, a chat box's, a talk's,
 * a cutscene's, a liberation board's. The pad alone decides: with none
 * held the keys go as they came, so nothing that holds MegaMan still
 * (our screens over the map) sees a B it did not press. */
#include "director.h"

#include "bn6.h"
#include "cinema.h"
#include "director_state.h"
#include "emu.h"
#include "field_buttons.h"
#include "liberation.h"
#include "talk.h"

#define FIELD_PAD (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT)

/* MegaMan or Lan free on the field: BN6's map, no chat box, no talk of
 * ours, no staging holding or walking him, no liberation board */
static bool field_free(void) {
	return on_map() && !emu_read8(BN6_CHATBOX) && !talk_busy() && cinema_input_mode() == CINEMA_FREE && !lib_on();
}

bool director_reach_wide(void) { return reach_wide(); }

uint32_t director_run_keys(uint32_t keys) {
	if (!run_always() || !(keys & FIELD_PAD) || !field_free()) return keys;
	return keys ^ KEY_B;
}

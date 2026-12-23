/* The other MegaMan at Lan's HP (docs/game/both-of-them.md): the day he
 * comes home he lands on the blue pad right behind MegaMan, and stands
 * there until Dad has him at the lab. From the next run on he calls. Whose
 * turn it is, is other_mega.c's, the words other_words.c's. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_expression.h"
#include "cinema.h"
#include "director_save.h"
#include "director_state.h"
#include "gamecall.h"
#include "lanhp.h"
#include "other_mega.h"
#include "other_words.h"
#include "save.h"
#include "talk.h"
#include "text.h"

enum { TO_HIM = 1, BACK_AT_HIM = 5 };   /* the two on the boardwalk: he looks along it, MegaMan turns round */
enum { BEAM = 17, LANDED = 62 };        /* frames of BN6's log-in, and till somebody says something */
enum { BEHIND = 10 };                   /* MegaMan has walked on; a little more room between them */
enum { FREE = 70, RINGS = 54 };         /* frames at home before he rings, and till it is answered */

static struct { int landing, quiet, rings; bool here, speaks; } H;

static void sound(int id) { game_call_then_update(BN6_PLAY_SOUND, (uint32_t)id, 0); }

/* (his place is off the map until he is put down on it) */
static void stand(int anim) {
	int x, y;
	lanhp_arrival(&x, &y);
	lanhp_guest(x - BEHIND, y, anim);
}

void home_other_visit(void) {
	memset(&H, 0, sizeof H);
	H.here = other_at_the_gate();
}

bool home_other_lands(void) { return H.landing && !H.here; }

/* ---- the two of them ---- */

/* His beam, once MegaMan stands there; true where the words are due */
static bool landed(void) {
	if (H.here) return true;
	if (!H.landing++) sound(BN6_SOUND_LOG_IN);
	stand(H.landing <= BEAM ? BN6_OW_ANIM_LOG_IN + TO_HIM : TO_HIM);
	return H.here = H.landing > LANDED;
}

bool home_other_greets(void) {
	int left, sent;
	bool freed = D.echo.rescue.stage == RESCUE_FREED;
	other_numbers(&left, &sent);
	if (!landed() || !home_speak_up(other_gate_words(freed, left, sent), FACE_MEGAMAN, BACK_AT_HIM)) return false;
	/* (he is off the Net: what he would still have said from there) */
	if (D.echo.rescue.stage == RESCUE_SAVED) D.echo.rescue.stage = RESCUE_BEYOND;
	D.other_comes = false;
	other_came(freed ? OTHER_LEFT : OTHER_HELPED);
	return true;
}

/* ---- his calls ---- */

static bool may_ring(void) {
	return D.home && D.home_saved && !D.home_back && home_hour() != HOME_NIGHT && talk_due_now() && !camp_story_visited();
}

static void calls(void) {
	const char *words = other_rings();
	if (!words || !may_ring()) return;
	if (++H.quiet < FREE) return;
	if (!H.rings++) sound(BN6_SOUND_MAIL);
	if (H.rings > RINGS && talk_start(words, FACE_MEGAMAN)) other_rang();
}

bool home_other_face(void) { return H.speaks; }

void home_other_frame(void) {
	H.speaks = home_in_hp() && talk_busy() && talk_voice() == 'E';
	if (!home_in_hp()) return;
	if (other_at_the_gate() && H.here) stand(TO_HIM);
	calls();
}

void home_other_describe(FILE *f) {
	static const char *const how[] = { "away", "helped", "left" };
	int left, sent;
	other_numbers(&left, &sent);
	fprintf(f, "other %s\nothercalls %d\notherhp %d %d\n", other_at_the_gate() ? "gate" : how[other_home()], profile.other_calls, left, sent);
}

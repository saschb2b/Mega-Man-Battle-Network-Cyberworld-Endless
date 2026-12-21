/* A table over the live field. The chips, target, cursor and button
 * faces come from the same readers as the PET. No score in the save. */
#include "coaster.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_chips.h"
#include "controls_prompt.h"
#include "emu.h"
#include "director.h"
#include "pet_look.h"
#include "platform.h"
#include "second_art.h"

enum { CUP = 146, REACH = 36, WIDTH = 16, TRAVEL = 36, SETTLE = 30 };
static struct {
	bool up, team, released, charging;
	int lane, other, start, stop, pushed, age, power, result;
	uint32_t was;
} game;

void coaster_start(bool team, int round) {
	game.up = true;
	game.team = team;
	game.was = ~0u;
	game.age = game.power = game.stop = game.result = 0;
	game.released = game.charging = false;
	game.lane = 1;
	game.other = round % 3;
	game.start = CUP - (team ? 40 : 24) - (round * 5 % 9);
	game.pushed = game.start;
}

void coaster_end(void) { game.up = false; }
bool coaster_playing(void) { return game.up; }
int coaster_result(void) { return game.result; }

/* Friction stops an unimpeded slide. In a straight hit the leading
 * piece takes most of what is left. The two can never pass through. */
static void launch(void) {
	game.age = 1;
	game.stop = game.power;
	int contact = game.start - WIDTH;
	if (game.lane == game.other && game.stop > contact) {
		int rest = game.stop - contact;
		int kept = game.team ? rest * 4 / 9 : rest / 3;
		game.stop = contact + kept;
		game.pushed += rest - kept;
	}
	audio_sfx(SFX_SELECT);
}

static int finish(void) {
	int mine = CUP - game.stop, theirs = CUP - game.pushed;
	if (mine < 8) return SLIDE_CUP;
	if (game.team) return theirs >= 8 && theirs <= REACH && mine <= REACH ? SLIDE_WIN : SLIDE_MISS;
	if (theirs < 8) return SLIDE_BUMP;
	return mine < theirs ? SLIDE_WIN : SLIDE_MISS;
}

void coaster_keys(uint32_t keys) {
	uint32_t press = keys & ~game.was;
	game.was = keys;
	if (press & KEY_B) { game.result = SLIDE_LEFT; return; }
	if (game.age) {
		if (++game.age == TRAVEL) audio_sfx(SFX_CONFIRM);
		if (game.age >= TRAVEL + SETTLE) game.result = finish();
		return;
	}
	if (!(keys & KEY_A)) game.released = true;
	if (!game.released) return;
	if (!game.charging) {
		int was = game.lane;
		if ((press & KEY_UP) && game.lane > 0) --game.lane;
		if ((press & KEY_DOWN) && game.lane < 2) ++game.lane;
		if (was != game.lane) audio_sfx(SFX_SELECT);
		if (press & KEY_A) game.charging = true;
	}
	if (!game.charging) return;
	if (keys & KEY_A) {
		if (game.power < 168) game.power += 2;
	} else launch();
}

/* Constant deceleration. The second chip stays put up to contact. */
static int position(int start, int end, int age) {
	int left = age < TRAVEL ? TRAVEL - age : 0;
	return end - (end - start) * left * left / (TRAVEL * TRAVEL);
}

void director_draw_coaster(void) {
	if (!game.up) return;
	int x = P.core_x, y = P.core_y + 65, lane = y + 21 + game.lane * 20;
	int begin = x + 37;
	look_box(x + 4, y, 232, 93, LOOK_NAVY);
	look_caps(x + 12, y + 7, game.team ? "BOTH IN THE ZONE" : "CLOSEST WINS", LOOK_GOLD, LOOK_NAVY_LO);
	look_caps(x + 173, y + 7, "CUP", LOOK_PAGE, LOOK_NAVY_LO);
	for (int k = 0; k < 3; ++k) {
		int cy = y + 21 + k * 20;
		look_corners(begin + CUP - REACH - 7, cy - 3, REACH + 6, 20);
		look_arrow(begin + CUP, cy + 6, false);
	}
	int a = position(0, game.stop, game.age);
	int b = position(game.start, game.pushed, game.age);
	if (game.pushed != game.start) {
		int t = position(0, game.power, game.age);
		int extra = t - (game.start - WIDTH);
		if (extra <= 0) { a = t; b = game.start; }
		else {
			int kept = game.team ? extra * 4 / 9 : extra / 3;
			a = game.start - WIDTH + kept;
			b = game.start + extra - kept;
		}
	}
	second_chip_icon(221, begin + b - 8, y + 20 + game.other * 20);
	second_chip_icon(BN6_CHIP_CANNON, begin + a - 8, lane - 1);
	if (!game.age) {
		if (game.lane > 0 && !game.charging) look_vertical_arrow(x + 17, lane, false);
		if (game.lane < 2 && !game.charging) look_vertical_arrow(x + 17, lane + 12, true);
		control_key(x + 48, lane, BTN_A, game.charging);
		look_caps(x + 50 + control_key_width(BTN_A), lane + 3, game.charging ? "LET GO" : "HOLD", LOOK_PAGE, LOOK_NAVY_LO);
		if (game.charging) look_pointer(begin + game.power, lane + 8, 7, false, LOOK_GOLD);
	}
	control_tag(x + 228, y + 79, BTN_B, "QUIT");
}

void coaster_describe(FILE *f) {
	if (game.up) fprintf(f, "slide %s lane %d power %d age %d\n", game.team ? "pair" : "duel", game.lane, game.power, game.age);
}

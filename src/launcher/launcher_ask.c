/* launcher_ask.h. The question comes in the middle of a battle as well as
 * on the title, so a press meant for the game must not answer it: it takes
 * none until A, B and START have rested a moment. Where the other device
 * gives up, or its minute runs out, the box says so and stays: the game
 * never goes on by itself in front of a player who looked away. */
#include "launcher_ask.h"

#include <string.h>

#include "audio.h"
#include "chatbox.h"
#include "game.h"
#include "gfx.h"
#include "launcher_share.h"
#include "launcher_share_text.h"
#include "options.h"
#include "pet_look.h"
#include "platform.h"
#include "touch.h"

#define REST_FRAMES 20   /* the buttons at rest this long before a press counts */
#define ANSWERS (BTN_A | BTN_B | BTN_START)
#define CHOICE_Y (CHATBOX_TEXT_Y + 2 * CHATBOX_LINE)   /* the chat box's third line */
#define YES_X 91         /* Yes and No where BN6's chat box has them */
#define NO_X 138
#define DIM rgba(0, 0, 0, 96)

static struct {
	bool open, gone, yes;
	bool leaving;            /* answered: away once the press is let go, which is none of the game's */
	unsigned call;           /* the call it asks about */
	int rest;                /* frames ANSWERS have been up */
	char name[SHARE_NAME];
} K;

static bool ready(void) { return K.rest >= REST_FRAMES; }

static void ask(const ShareHost *h) {
	memset(&K, 0, sizeof K);
	K.open = true;
	K.call = h->call;
	memcpy(K.name, h->who.name, sizeof K.name);
	/* (a finger on the touch controls presses nothing more) */
	touch_release();
	audio_sfx(SFX_SELECT);
}

static bool shown(void) { return K.open; }

static void answer(bool yes) {
	if (!ready() || K.leaving) return;
	if (!K.gone) share_host_answer(K.call, yes);
	K.leaving = true;
	audio_sfx(yes ? SFX_SELECT : SFX_CANCEL);
}

static void tap(int x, int y) {
	if (!ready() || y < CHOICE_Y - 4 || y >= CHOICE_Y + CHATBOX_LINE) return;
	if (K.gone) answer(false);
	else if (x >= YES_X - 16 && x < NO_X - 12) answer(true);
	else if (x >= NO_X - 12 && x < NO_X + 40) answer(false);
}

static void update(void) {
	if (K.leaving) {
		K.open = (P.menu_held & ANSWERS) != 0;
		return;
	}
	if (!ready()) {
		K.rest = (P.menu_held & ANSWERS) ? 0 : K.rest + 1;
		return;
	}
	/* (a screen that takes the taps itself, the ROMs' own: handed on from there) */
	int x, y;
	if (platform_tap(&x, &y)) tap(x - P.core_x, y - P.core_y);
	if (K.leaving) return;
	if (!K.gone && P.menu_repeat & (BTN_LEFT | BTN_RIGHT | BTN_UP | BTN_DOWN)) {
		K.yes = !K.yes;
		audio_sfx(SFX_CURSOR);
	}
	if (P.menu_pressed & BTN_B) answer(false);
	else if (P.menu_pressed & (BTN_A | BTN_START)) answer(K.yes);
}

static void back(void) { answer(false); }

static void line(int i, const char *s) {
	chatbox_text(P.core_x + (CORE_W - chatbox_text_width(s)) / 2, P.core_y + CHATBOX_TEXT_Y + i * CHATBOX_LINE, s, -1);
}

static void draw(void) {
	if (K.leaving) return;
	int x0 = P.core_x, y = P.core_y + CHOICE_Y;
	fill_rect(0, 0, P.w, P.h, DIM);
	chatbox_frame(x0 + CHATBOX_X, P.core_y + CHATBOX_Y, CHATBOX_W, CHATBOX_H);
	line(0, K.name);
	line(1, share_ask_word(K.gone ? ASK_GONE : ASK_WANTS));
	if (K.gone) line(2, share_ask_word(ASK_OK));
	else {
		chatbox_text(x0 + YES_X, y, share_ask_word(ASK_YES), -1);
		chatbox_text(x0 + NO_X, y, share_ask_word(ASK_NO), -1);
	}
	if (!ready()) return;
	int at = K.gone ? (CORE_W - chatbox_text_width(share_ask_word(ASK_OK))) / 2 : K.yes ? YES_X : NO_X;
	look_choice(x0 + at - LOOK_CHOICE_W - 3, y - 1);
}

/* ---- the frame ---- */

void launcher_share_frame(void) {
	static const OptionsQuestion question = { "share-question", shown, update, draw, back, tap };
	if (!share_here()) return;
	share_tick();
	options_question_set(&question);
	ShareHost h = share_host();
	if (h.state == HOST_ASKED && (!K.open || K.call != h.call)) ask(&h);
	else if (h.state != HOST_ASKED) K.gone = K.open && !K.leaving;
}

void launcher_ask_describe(FILE *f) {
	if (K.open && !K.leaving) fprintf(f, "shareask %s\n", !ready() ? "wait" : K.gone ? "over" : K.yes ? "yes" : "no");
}

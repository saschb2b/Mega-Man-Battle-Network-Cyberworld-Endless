/* test_other.h. */
#include "test_other.h"

#include <stdio.h>
#include <string.h>

#include "boss_stage.h"
#include "camp.h"
#include "cinema.h"
#include "director_echo.h"
#include "director_state.h"
#include "emu.h"
#include "group_arc.h"
#include "run.h"
#include "story.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- the director's and the profile's part, as the words ask for it ---- */

DirectorState D;
static struct { bool home, waits, called, turned, heard, saved; } S;
bool other_voice(void) { return S.home; }
bool other_waits(void) { return S.waits; }
bool other_called(void) { return S.called; }
bool other_turned(void) { return S.turned; }
bool camp_story_voice(void) { return S.heard; }
bool rescue_saved(void) { return S.saved; }
static const char *card;
void cinema_title(const char *top, const char *name, const char *epithet, SDL_Color accent, int frames, bool arena) {
	(void)top; (void)name; (void)accent; (void)frames; (void)arena;
	card = epithet;
}

/* Whose words they are: his own (@E) at the lab or out there, or the
 * voice's (@V), never where he is still to be brought home */
static void whose(const char *what, const char *s, bool voice) {
	CHECK(voice || !strstr(s, "@V"), "%s: the voice speaks and he isn't home: \"%s\"", what, s);
}

/* What nobody asks any more once it has been at the lab's door */
static void known(const char *what, const char *s) {
	static const char *const asked[] = { "Who ARE you", "That's my voice", "That wasn't me", "still copying me", "Still not me", "Don't answer it", "Where's home", "The core's pulling" };
	for (size_t i = 0; i < sizeof asked / sizeof *asked; ++i) CHECK(!strstr(s, asked[i]), "%s: they know by now: \"%s\"", what, s);
}

static void said(void (*talk)(const char *, const char *), const char *what, const char *s) {
	talk(what, s);
	whose(what, s, S.home);
	if (story_told(CAMP_DOOR)) known(what, s);
}

/* ---- on a layer ---- */

/* The longest names of a virus and a guardian */
static const char front[] = "Swordy-N", ground[] = "Champy-DX", host[] = "DiveMan";

static void on_the_layer(void (*talk)(const char *, const char *)) {
	static const int depths[] = { CYCLE_LAYERS + 1, ECHO_PROMISE, 2 * CYCLE_LAYERS, 2 * CYCLE_LAYERS + 1, 3 * CYCLE_LAYERS + 3 };
	said(talk, "the core's signal", echo_core_call());
	for (size_t i = 0; i < sizeof depths / sizeof *depths; ++i) {
		run.depth = depths[i];
		for (int signal = ECHO_NONE; signal <= ECHO_GROUND; ++signal)
			for (int beat = 0; beat < ARC_BEATS; ++beat) {
				D.echo.signal = (uint8_t)signal;
				D.beat[0] = 0;
				const char *played = echo_arrival(beat, front, ground);
				if (played) said(talk, "played back", played);
				if (D.beat[0]) said(talk, "as they arrive", D.beat);
			}
		said(talk, "he got through", echo_received(front, ground));
	}
	said(talk, "he didn't", echo_lost());
}

static void at_the_loss(void (*talk)(const char *, const char *)) {
	for (int hp = 0; hp < 1000; hp += 999)
		for (int named = 0; named < 2; ++named) said(talk, "he calls from the loss", rescue_offer(named ? ground : "", hp));
	const char *asks = rescue_question(1000, 250);
	for (const char *line = asks; *line; line += strcspn(line, "\n") + 1) CHECK(strcspn(line, "\n") <= 20, "the question is too wide: \"%s\"", line);
	D.echo.stranger = S.home;
	static const int calls[] = { CALL_BREAK, CALL_SEND, CALL_STEP, CALL_RETURN };
	for (size_t i = 0; i < sizeof calls / sizeof *calls; ++i) said(talk, "what comes of it", rescue_response(calls[i], 250, 375));
	for (int last = 0; last < 2; ++last)
		for (int borrowed = 0; borrowed < 2; ++borrowed) said(talk, "DarkMegaMan", ambush_words(last, borrowed ? host : NULL));
	ambush_title(12);
	CHECK(card && (strstr(card, "home") != NULL) == (S.home && !story_told(CAMP_DOOR)), "his card says he's home where he is, and nobody wonders: \"%s\"", card ? card : "");
}

/* ---- home, and on the phone ---- */

static void at_home(void (*talk)(const char *, const char *)) {
	for (int freed = 0; freed < 2; ++freed) {
		talk("at the exit", other_exit_words(freed));
		talk("at the gate", other_gate_words(freed, 1000, freed ? 0 : 250));
	}
	talk("at the gate, never called", other_gate_words(false, 0, 0));
	CHECK(!strstr(other_gate_words(false, 0, 0), "HP"), "nobody counts HP that was never asked for");
	int last = 0;
	for (int k = 0; k < 4; ++k) {
		int n = 0;
		for (const char *words; (words = other_call_words(n, k & 1, k & 2)) != NULL; ++n) {
			talk("on the phone", words);
			CHECK(strstr(words, "@E"), "a call of his without him: \"%s\"", words);
		}
		CHECK(n >= 2 && (!last || n == last), "%d calls, and %d the other way", n, last);
		last = n;
	}
	char was[240];
	CHECK(strcmp(other_call_words(0, true, false), other_call_words(0, false, false)), "the first call goes by what MegaMan did");
	snprintf(was, sizeof was, "%s", other_call_words(1, true, false));
	CHECK(strcmp(was, other_call_words(1, false, false)) && strcmp(was, other_call_words(1, true, true)), "the second one, too, and by whose battle it was");
}

/* ---- his face in the box ---- */

/* The box on a map BN6 blends a light over: the same paper all round the
 * face, and in each pixel's top byte what mGBA notes of what lies under it,
 * another as the map scrolls */
static void in_the_box(bool open, bool light) {
	enum { X = 5, Y = 104, W = 40, H = 48, PAPER = 0xF7FFF7, EDGE = 0xF7BD4A, SKIN = 0x427BDE };
	static PictureInk px[EMU_W * EMU_H];
	const int middle = (Y + H / 2) * EMU_W + X + W / 2, corner = Y * EMU_W + X;
	for (int scrolled = 0; scrolled < 4; ++scrolled) {
		for (int i = 0; i < EMU_W * EMU_H; ++i) {
			int x = i % EMU_W, y = i / EMU_W;
			bool face = x >= X && x < X + W && y >= Y && y < Y + H, paper = y > Y - 2 + !open && y < EMU_H - 4;
			px[i] = (PictureInk)(x + y + scrolled) % 4 << 25 | (face ? SKIN : paper ? PAPER : EDGE);
		}
		uint32_t beside = px[middle] >> 24;
		if (light) echo_face_light(px, 0);
		else echo_face_ink(px, false, false);
		uint32_t is = px[middle] & 0xFFFFFF, red = is & 255;
		CHECK((is != SKIN) == open, "his face with the box %s: %06X", open ? "open" : "on its way", (unsigned)is);
		CHECK(!open || (light ? red > 200 && (px[corner] & 255) < 40 : red < 200), "%s: %06X", light ? "no light in the dark" : "no light on him", (unsigned)is);
		CHECK(px[middle] >> 24 == beside, "what mGBA notes beside a pixel is gone");
		CHECK((px[corner - EMU_W] & 0xFFFFFF) == (open ? PAPER : EDGE), "paint past his face");
	}
}

int test_other(void (*talk)(const char *what, const char *s)) {
	Run was = run;
	DirectorState before = D;
	/* (every state he can be met in: not in the story yet, awaited, home) */
	for (int k = 0; k < 64; ++k) {
		S.home = k & 1; S.waits = !S.home && (k & 2); S.called = k & 4; S.turned = k & 8; S.heard = k & 16; S.saved = k & 32;
		/* (and home: before they know whose the voice is, after that, and once it has a name) */
		for (int later = 0; later < (S.home ? 3 : 1); ++later) {
			story_dev_told = later ? 1 << CAMP_DOOR : 0;
			story_dev_noted = later > 1 ? 1 << NOTE_NAMED : 0;
			on_the_layer(talk);
			at_the_loss(talk);
		}
	}
	story_dev_told = story_dev_noted = 0;
	at_home(talk);
	for (int k = 0; k < 4; ++k) in_the_box(k & 1, k & 2);
	run = was;
	D = before;
	return failures;
}

/* The loop's pacing (src/core/frame_pace.c) against displays simulated
 * here: their refresh, how many presents they take ahead, a frame's work
 * and its spread, and the clock's sleeps. What reaches each refresh is
 * kept, so a picture that stands too long, too short or is never shown is
 * counted as a player sees it (docs/engine/frame-pacing.md). Over one that
 * stalls now and then the core's sound too, as its ring is kept
 * (src/emu/audio_pace.c), its holes counted as a player hears them. */
#include "test_frame_pace.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio_pace.h"
#include "frame_pace.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define NO_SYNC -1    /* presents return at once */
#define PAGE -2       /* a browser's page: called at each refresh, its picture on the next */
#define WARM 15.0     /* seconds before anything is counted */

typedef struct {
	double hz;          /* the display's refreshes a second */
	int told;           /* ... as the system tells them (0: rightly) */
	int queue;          /* the presents it takes ahead of the one shown, NO_SYNC or PAGE */
	double work;        /* a frame's work, milliseconds */
	double spike;       /* ... and this much more, once every ten seconds */
	double dear;        /* ... and so long in its place every other four seconds, a scene that costs more (0: none) */
	bool clock, shown;  /* PaceHow's */
	double unshown;     /* an unshown frame's share of the work (0: 0.8) */
	double late;        /* a held present's return after its refresh, milliseconds (0: 0.12) */
} Display;

typedef struct {
	double played, shown;   /* frames a second */
	double unshown;         /* frames a minute never shown */
	double uneven;          /* pictures a minute that stood longer or shorter than they should */
	double slow;            /* what the pacing says of a frame's length */
	double lost;            /* ... and of the time hitches took, let go: frames a minute */
	bool lets_go;           /* ... and whether it lets any go */
} Seen;

static unsigned long long seed;
static double chance(void) {
	seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
	return (double)(seed >> 33) / 2147483648.0;
}
/* (about a bell, one wide) */
static double spread(void) {
	double s = 0;
	for (int i = 0; i < 12; ++i) s += chance();
	return s - 6;
}

static double work_of(const Display *d, double t) {
	double usual = d->dear > 0 && (long)(t / 4000) % 2 ? d->dear : d->work, w = usual * (1 + 0.08 * spread());
	return w < usual / 2 ? usual / 2 : w;
}

/* The pictures by the refresh they came on, counted as they stood */
static void count(const int *at, int from, int to, int stands, Seen *s, double seconds) {
	int shown = 0, uneven = 0, stood = 0, picture = 0;
	for (int i = from; i < to; ++i) {
		if (!at[i] || at[i] == picture) { ++stood; continue; }
		if (picture) {
			++shown;
			uneven += stands && stood != stands;
		}
		picture = at[i];
		stood = 1;
	}
	s->shown = shown / seconds;
	s->uneven = uneven * 60 / seconds;
}

static Seen run(const Display *d, double seconds) {
	Seen s = { 0 };
	FramePace p = { 0 };
	int hz = (int)lround(d->hz);
	PaceHow how = { .stands = frame_pace_stands(d->queue == PAGE ? 0 : d->told ? d->told : hz), .called = d->queue == PAGE, .clock = d->clock, .shown = d->shown };
	double refresh = 1000 / d->hz, t = 0, last = 0, spiked = 0, end = (WARM + seconds) * 1000;
	int refreshes = (int)(end / refresh) + 16, on = -1, frame = 0, unshown = 0, first = -1;
	double lost = 0;
	int *at = calloc((size_t)refreshes, sizeof *at);
	if (!at) { CHECK(false, "pace: no memory"); return s; }
	seed = 20261223;
	while (t < end) {
		if (first < 0 && t >= WARM * 1000) { first = frame; unshown = 0; lost = frame_pace_lost(&p); }
		PaceStep now = frame_pace(&p, (t - last) / 1000, how);
		last = t;
		if (now == PACE_WAIT) { t += 1.06 + 0.05 * fabs(spread()); continue; }
		if (now == PACE_TWO) { t += work_of(d, t) * (d->unshown > 0 ? d->unshown : 0.8); ++frame; ++unshown; }
		if (now != PACE_AGAIN) {
			t += work_of(d, t);
			++frame;
			if (d->spike > 0 && t - spiked > 10000) { t += d->spike; spiked = t; }
		} else if (d->queue != PAGE) t += 0.2;
		/* the refresh this picture comes on, and when the call returns */
		int next = (int)floor(t / refresh) + 1;
		if (d->queue >= 0 && next <= on) next = on + 1;
		on = next;
		if (on < refreshes && now != PACE_AGAIN) at[on] = frame;
		double back = d->queue == PAGE ? on * refresh : (on - d->queue) * refresh;
		if (d->queue != NO_SYNC && back > t) t = back + (d->late > 0 ? d->late : 0.12) * fabs(spread());
	}
	s.played = (frame - first) / seconds;
	s.unshown = unshown * 60 / seconds;
	s.slow = frame_pace_slow(&p);
	s.lost = (frame_pace_lost(&p) - lost) * 60 / seconds;
	s.lets_go = frame_pace_lets_go(&p);
	count(at, (int)(WARM * 1000 / refresh), (int)(end / refresh) - 4, frame_pace_stands(hz), &s, seconds);
	free(at);
	return s;
}

static const char *words(const Display *d) {
	static char out[120];
	char queue[24];
	if (d->queue == PAGE) snprintf(queue, sizeof queue, "a page");
	else if (d->queue == NO_SYNC) snprintf(queue, sizeof queue, "no vsync");
	else snprintf(queue, sizeof queue, "%d ahead", d->queue);
	snprintf(out, sizeof out, "%.2f Hz, %s, %.1f ms of work%s", d->hz, queue, d->work, d->spike > 0 ? " and spikes" : "");
	return out;
}

/* A display near 60 Hz, or near a multiple of it: every frame shown, each
 * for the same refreshes, minutes on end, at no more than the 1.5% off
 * that is let go. The clock's own frames, laid over a 59.94 Hz display,
 * had one of them unshown every 17 seconds. */
static void test_even(void) {
	static const double near60[] = { 59.15, 59.5, 59.83, 59.94, 60, 60.05, 60.5, 60.85 }, near120[] = { 119.88, 120, 120.1 };
	static const double works[] = { 1, 4, 8, 12 };
	for (size_t w = 0; w < sizeof works / sizeof *works; ++w) {
		for (size_t h = 0; h < sizeof near60 / sizeof *near60; ++h) {
			for (int queue = -2; queue <= 3; ++queue) {
				if (queue == NO_SYNC) continue;
				Display d = { .hz = near60[h], .queue = queue, .work = works[w] };
				Seen s = run(&d, 120);
				CHECK(s.unshown < 0.1 && s.uneven < 0.1, "pace: %s: %.1f frames a minute never shown, %.1f uneven", words(&d), s.unshown, s.uneven);
				CHECK(fabs(s.played - d.hz) < 0.02 && fabs(s.slow - (60 / d.hz - 1)) < 0.001, "pace: %s: %.2f frames a second, told as %.4f slow", words(&d), s.played, s.slow);
				CHECK(s.lets_go && s.lost < 0.1, "pace: %s: %s let go, %.1f frames a minute lost to no hitch", words(&d), s.lets_go ? "time" : "no time", s.lost);
			}
		}
		for (size_t h = 0; h < sizeof near120 / sizeof *near120; ++h) {
			for (int queue = 1; queue <= 3; ++queue) {
				Display d = { .hz = near120[h], .queue = queue, .work = works[w] };
				Seen s = run(&d, 120);
				CHECK(s.unshown < 0.1 && s.uneven < 0.6, "pace: %s: %.1f frames a minute never shown, %.1f uneven", words(&d), s.unshown, s.uneven);
				CHECK(s.lets_go && s.lost < 0.6, "pace: %s: %s let go, %.1f frames a minute lost to no hitch", words(&d), s.lets_go ? "time" : "no time", s.lost);
			}
		}
		/* (an iPhone told as 120 Hz that shows an app 60 pictures a second) */
		for (int queue = 1; queue <= 3; ++queue) {
			Display d = { .hz = 59.94, .told = 120, .queue = queue, .work = works[w] };
			Seen s = run(&d, 120);
			CHECK(s.unshown < 0.1 && s.uneven < 0.1 && s.shown > 59.8, "pace: %s, told as 120: %.2f pictures a second, %.1f a minute uneven", words(&d), s.shown, s.uneven);
		}
	}
}

/* A present that returns a millisecond or two after its refresh, on a
 * machine with other work: no picture stands longer or shorter for it. On
 * a 120 Hz display the frame it paced waited for the clock then, and the
 * display was taken for one that does not pace the loop: a hundred
 * pictures a minute stood for one refresh or three. */
static void test_late(void) {
	static const struct { double hz, late, most; } near[] = { { 59.94, 2, 8 }, { 119.88, 2, 8 }, { 120, 2, 8 }, { 239.76, 0.5, 4 }, { 240, 0.5, 4 } };
	for (size_t i = 0; i < sizeof near / sizeof *near; ++i) {
		for (int queue = 1; queue <= 3; ++queue) {
			for (double work = 1; work <= near[i].most; work *= 2) {
				Display d = { .hz = near[i].hz, .queue = queue, .work = work, .late = near[i].late };
				Seen s = run(&d, 120);
				CHECK(s.unshown < 0.1 && s.uneven < 1.1, "pace: %s, returning %.1f ms late: %.1f frames a minute never shown, %.1f uneven", words(&d), d.late, s.unshown, s.uneven);
			}
		}
	}
}

/* A hitch on a device whose frames take most of a refresh: the frame it
 * made late is let go, and the picture goes on at 60 a second. Caught up,
 * the debt never cleared: two frames took two refreshes, so every second
 * one was never shown, for good. */
static void test_hitch(void) {
	static const double spikes[] = { 12, 30, 90 };
	for (int queue = 0; queue <= 2; ++queue) {
		for (size_t k = 0; k < sizeof spikes / sizeof *spikes; ++k) {
			for (double work = 4; work <= 12; work += 4) {
				Display d = { .hz = 59.94, .queue = queue, .work = work, .spike = spikes[k] };
				Seen s = run(&d, 120);
				CHECK(s.unshown < 0.1, "pace: %s of %.0f ms: %.1f frames a minute never shown", words(&d), d.spike, s.unshown);
				CHECK(s.shown > d.hz - 0.1 * (2 + d.spike / 16.7), "pace: %s of %.0f ms: %.2f pictures a second", words(&d), d.spike, s.shown);
				/* (six a minute; the presents taken ahead hide a refresh each) */
				double took = 6 * d.spike / 16.7;
				CHECK(s.lost < took + 7 && s.lost > took - 6 * queue - 7, "pace: %s of %.0f ms: %.1f frames a minute told as lost", words(&d), d.spike, s.lost);
			}
		}
	}
}

/* A device that cannot show 60 a second keeps the GBA's pace where an
 * unshown frame wins it time, and shows every frame where it does not. */
static void test_slow(void) {
	Display phone = { .hz = 60, .queue = 1, .work = 20, .unshown = 0.4 };
	Seen s = run(&phone, 120);
	CHECK(s.played > 59.5 && s.shown > 29, "pace: a phone too slow to show each frame: %.1f played a second, %.1f shown", s.played, s.shown);
	Display stuck = { .hz = 60, .queue = 1, .work = 30, .unshown = 1 };
	s = run(&stuck, 120);
	CHECK(s.unshown < 60 && s.shown > 29, "pace: a core too slow for two frames in three refreshes: %.1f a minute never shown, %.1f shown a second", s.unshown, s.shown);
	/* (held against a frame of the cheap scene before it, two frames of a
	 * dear one won no time, and it ran slow for four seconds) */
	Display scenes = { .hz = 59.94, .queue = 1, .work = 12, .dear = 28, .unshown = 0.2 };
	s = run(&scenes, 120);
	CHECK(s.played > 57 && s.shown > 42, "pace: scenes that cost 12 and 28 ms a frame by turns: %.1f played a second, %.1f shown", s.played, s.shown);
	Display hitches = { .hz = 59.94, .queue = 1, .work = 21, .unshown = 0.3, .spike = 90 };
	s = run(&hitches, 120);
	CHECK(s.played > 58.5, "pace: a slow phone with a hitch now and then: %.1f played a second", s.played);
	Display fifty = { .hz = 50, .queue = 1, .work = 5 };
	s = run(&fifty, 120);
	CHECK(fabs(s.played - 60) < 0.05 && s.shown > 49.5, "pace: a 50 Hz display: %.2f played a second, %.2f shown", s.played, s.shown);
}

/* Where no whole number of refreshes makes a frame, by the clock. */
static void test_by_the_clock(void) {
	static const double others[] = { 75, 90, 144, 165 };
	for (size_t h = 0; h < sizeof others / sizeof *others; ++h) {
		Display d = { .hz = others[h], .queue = 1, .work = 4 };
		Seen s = run(&d, 120);
		CHECK(fabs(s.played - 60) < 0.02 && s.unshown < 0.1, "pace: %s: %.2f played a second, %.1f a minute never shown", words(&d), s.played, s.unshown);
		/* (a hitch there is made up for by the frames after it, which come the sooner) */
		d.spike = 25;
		s = run(&d, 120);
		CHECK(!s.lets_go && s.lost < 0.1 && fabs(s.played - 60) < 0.02, "pace: %s: %s let go, %.1f frames a minute lost, %.2f played a second", words(&d), s.lets_go ? "time" : "no time", s.lost, s.played);
	}
	Display bare = { .hz = 60, .queue = NO_SYNC, .work = 4 };
	Seen s = run(&bare, 120);
	CHECK(fabs(s.played - 60) < 0.02 && s.unshown < 0.1, "pace: %s: %.2f played a second, %.1f a minute never shown", words(&bare), s.played, s.unshown);
	/* others play on beside it: nothing is let go, on any display, nor of a
	 * hitch of a sixth of a second. (Past a tenth all of it was let go: the
	 * other player's game of a NetBattle waited nine frames for this one.) */
	for (double hz = 59.5; hz <= 60.6; hz += 0.5) {
		for (double spike = 50; spike <= 170; spike += 60) {
			Display d = { .hz = hz, .queue = 1, .work = 4, .spike = spike, .clock = true };
			s = run(&d, 120);
			CHECK(fabs(s.played - 60) < 0.02 && fabs(s.slow) < 1e-9, "pace: %s of %.0f ms, others playing on: %.3f played a second", words(&d), spike, s.played);
		}
	}
	/* the core on a thread of its own: no frame is ever played unshown */
	Display threaded = { .hz = 60, .queue = 1, .work = 20, .shown = true };
	s = run(&threaded, 120);
	CHECK(s.unshown < 0.1, "pace: every frame shown where one unshown costs a whole one: %.1f a minute never shown", s.unshown);
}

static void test_stands(void) {
	static const struct { int hz, stands; } told[] = { { 0, 1 }, { 59, 1 }, { 60, 1 }, { 61, 1 }, { 119, 2 }, { 120, 2 }, { 180, 3 }, { 240, 4 }, { 50, 0 }, { 75, 0 }, { 90, 0 }, { 144, 0 }, { 165, 0 }, { 360, 0 } };
	for (size_t i = 0; i < sizeof told / sizeof *told; ++i)
		CHECK(frame_pace_stands(told[i].hz) == told[i].stands, "pace: a display told as %d Hz: a frame stands %d refreshes", told[i].hz, frame_pace_stands(told[i].hz));
	/* the app in the background for a minute: no frame of it is made up for */
	FramePace p = { 0 };
	PaceHow how = { .stands = 1 };
	for (int i = 0; i < 100; ++i) frame_pace(&p, 1.0 / 60, how);
	frame_pace_reset(&p);
	int frames = 0;
	for (int i = 0; i < 60; ++i) {
		PaceStep now = frame_pace(&p, 1.0 / 60, how);
		frames += now == PACE_FRAME ? 1 : now == PACE_TWO ? 2 : 0;
	}
	CHECK(frames >= 59 && frames <= 61, "pace: %d frames in the second after a rest", frames);
}

/* ---- the core's sound ---- */

typedef struct {
	double hz, work;
	int block, target;   /* what the device reads at once, and what the ring is held at */
	double every;        /* the seconds between two stalls of 4 to 40 ms, 0 none */
	bool missed;         /* ... of the display, which shows nothing new; or the game stands still */
	double most;         /* the holes for a stall, at most */
} Hearing;

typedef struct {
	int stalls, holes;
	double silence;      /* milliseconds a minute */
} Heard;

/* The refresh a picture ready at `t` comes on, none between `from` and `to` */
static double comes_on(double t, double refresh, double from, double to) {
	double on = (floor(t / refresh) + 1) * refresh;
	return on >= from && on < to ? ceil(to / refresh) * refresh : on;
}

static Heard hear(const Hearing *h, double seconds) {
	Heard s = { 0 };
	FramePace p = { 0 };
	AudioPace pace = { 0 };
	PaceHow how = { .stands = frame_pace_stands((int)lround(h->hz)) };
	double refresh = 1000 / h->hz, t = 0, last = 0, shown = 0, read = 3, adj = 1, made = 0;
	double from = h->every > 0 ? 6000 : 1e12, to = from + 20;
	int fill = 0;
	double lost = 0;
	bool hole = false, dry = false;
	seed = 20261223;
	while (t < seconds * 1000) {
		if (t > to) {
			++s.stalls;
			from = to + h->every * 1000 * (0.3 + 1.4 * chance());
			to = from + 4 + 36 * chance();
		}
		PaceStep now = frame_pace(&p, (t - last) / 1000, how);
		last = t;
		if (now == PACE_WAIT) t += 1.06;
		for (int n = now == PACE_TWO ? 2 : now == PACE_FRAME; n > 0; --n) {
			t += h->work * (1 + 0.08 * spread());
			if (!h->missed && t >= from && t < to) t = to;
			for (; read <= t; read += h->block / 48.0) {
				bool was = dry;
				dry = fill < h->block;
				if (dry && t > 5000) {
					s.holes += !was;
					s.silence += (h->block - fill) / 48.0 * 60 / seconds;
				}
				hole |= dry;
				fill = dry ? 0 : fill - h->block;
			}
			made += 48000 * adj * (1 + frame_pace_slow(&p)) / 59.7275;
			int sound = (int)made, took = (int)((frame_pace_lost(&p) - lost) * 800);
			bool go = frame_pace_lets_go(&p);
			int more = audio_pace_lacks(&pace, go && hole, go ? took : 0, fill, sound, h->target, h->block);
			made -= sound;
			hole = false;
			lost = frame_pace_lost(&p);
			if (more > sound - 240) more = sound - 240;   /* (audio_longer's most) */
			pace.lacks -= more;
			fill += sound + more;
			adj = audio_pace(&pace, fill, h->target);
		}
		if (now == PACE_WAIT) continue;
		double back = shown;   /* (one taken ahead: it returns as the one before is shown) */
		shown = comes_on(t > shown ? t : shown, refresh, h->missed ? from : 0, h->missed ? to : 0);
		if (back > t) t = back + 0.12 * fabs(spread());
		if (!h->missed && t >= from && t < to) t = to;
	}
	return s;
}

/* A stall is heard once at most, and on a ring that holds more than one
 * read of the device's hardly. The time it took is let go, so the ring
 * stood low for a second or two after it, and each frame a little late
 * meanwhile was another hole: three a refresh missed on a desktop. A game
 * too slow for its pace is stretched, not cut up by silence. */
static void test_holes(void) {
	static const Hearing at[] = {
		{ 60, 1.3, 512, 1024, 5, true, 0.9 }, { 59.94, 1.3, 512, 1024, 5, true, 0.85 }, { 59.94, 1.3, 512, 1024, 5, false, 0.7 },
		{ 59.94, 6, 1024, 1536, 5, true, 0.5 }, { 59.94, 9, 1024, 1536, 5, false, 0.5 }, { 59.94, 6, 1024, AUDIO_TARGET_3DS, 5, true, 0.05 }
	};
	for (size_t i = 0; i < sizeof at / sizeof *at; ++i) {
		Heard s = hear(&at[i], 900);
		CHECK(s.stalls > 150 && s.holes <= s.stalls * at[i].most, "sound: %.2f Hz, reads of %d from a ring of %d: %d holes after %d stalls of the %s", at[i].hz, at[i].block, at[i].target, s.holes, s.stalls, at[i].missed ? "display" : "game");
	}
	Hearing slow = { 59.94, 18, 1024, 1536, 0, false, 0 };
	Heard s = hear(&slow, 300);
	CHECK(s.silence < 1000, "sound: a game of 18 ms a frame: %.0f ms of silence a minute", s.silence);
}

static int most_step(const int16_t *a, int n) {
	int most = 0;
	for (int i = 2; i < n * 2; ++i) if (abs(a[i] - a[i - 2]) > most) most = abs(a[i] - a[i - 2]);
	return most;
}

/* A frame's sound made longer: by about what is asked for, its start and
 * its end its own, and no step in it past the sound's */
static void test_longer(void) {
	enum { N = 804 };
	static int16_t in[N * 2], out[N * 2 * 2];
	for (double hz = 60; hz < 9000; hz *= 1.37) {
		for (int i = 0; i < N * 2; ++i) in[i] = (int16_t)(8000 * sin(6.2831853 * hz * (i / 2) / 48000 + i % 2) + 5000 * sin(6.2831853 * 2.52 * hz * (i / 2) / 48000));
		for (int more = 48; more <= 1300; more += 97) {
			int n = audio_longer(out, in, N, more), want = N + (more < N - 240 ? more : N - 240);
			CHECK(abs(n - want) <= 120, "sound: %d samples longer by %d are %d", N, more, n);
			CHECK(!memcmp(out, in, (N - 240) * 4) && !memcmp(out + (n - 48) * 2, in + (N - 48) * 2, 48 * 4), "sound: made longer by %d, its start or its end is another's", more);
			CHECK(most_step(out, n) <= most_step(in, N) * 1.02 + 60, "sound: a step of %d in %.0f Hz made longer by %d, %d before", most_step(out, n), hz, more, most_step(in, N));
		}
	}
	CHECK(audio_longer(out, in, 200, 500) == 200, "sound: too short to be made longer");
}

int test_frame_pace(void) {
	test_stands();
	test_holes();
	test_longer();
	test_even();
	test_late();
	test_hitch();
	test_slow();
	test_by_the_clock();
	return failures;
}

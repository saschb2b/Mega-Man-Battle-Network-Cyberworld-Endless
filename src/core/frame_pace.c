/* frame_pace.h. Everything in game frames, 60 a second. */
#include "frame_pace.h"

#define PACE_HZ 60.0
#define LET_GO 0.015      /* what a frame may be off for good: a display of 59.1 to 60.9 Hz, or a refresh missed a second */
#define KNOWN 120         /* ... which is averaged over two seconds */
#define GUESS 4           /* ... and at first over the frames there were and these, taken to let nothing go */
#define EVEN 8            /* frames in turn that stood as long: the display paces the game */
#define HITCH 0.4         /* a frame that lasted as much longer: a refresh missed, at 120 Hz too */
#define BEHIND 3.0        /* as late as this, a frame is played unshown */
#define LATE_CLOCK 0.88   /* ... and by the clock alone */
#define LATE_MOST 12.0    /* ... which makes up no more than this, a fifth of a second: the others wait for what is let go */
#define WINS 1.75         /* two frames in less than this many alone: playing one unshown wins time */
#define TRIES 3           /* ... judged from as many */
#define REST 8            /* ... and where it does not, not tried again for as many frames */
#define REST_MOST 240     /* ... four times as many each time it still does not, up to four seconds */
#define PATIENCE 30       /* frames the clock paced before the display's queue is filled */
#define PATIENCE_MOST 3600
#define DEEP_MOST 3

int frame_pace_stands(int hz) {
	if (hz <= 0) return 1;
	for (int n = 1; n <= 4; ++n)
		if (hz >= 60 * n - 1 && hz <= 60 * n + 1) return n;
	return 0;
}

double frame_pace_slow(const FramePace *p) { return p->slow; }
bool frame_pace_lets_go(const FramePace *p) { return p->lets_go; }
double frame_pace_lost(const FramePace *p) { return p->lost; }

void frame_pace_reset(FramePace *p) {
	p->due = 0;
	p->since = 0;
	p->again = 0;
	p->two = false;
}

static double held(double v, double lo, double hi) { return v < lo ? lo : v > hi ? hi : v; }

/* How early a frame may begin: a present's return jitters. Once the
 * picture has been presented for each refresh it stands, nothing else can
 * be due, and a frame begins up to half a refresh early (a quarter of a
 * frame at most); before that by a millisecond, as it can be presented
 * again, which waits for the refresh the frame begins at. */
static double early(const FramePace *p, PaceHow how) {
	if (how.called) return p->even >= EVEN ? held(0.5 / (p->stood + 1), 0, 0.25) : 0.12;
	if (!how.stands) return 0.12;
	return p->again + 1 < how.stands ? 0.06 : held(0.5 / how.stands, 0, 0.25);
}

/* Whether two frames win time. The frames alone they are held against may
 * be from before the game fell behind, in a scene that cost less, and one
 * of the two may have been a hitch: so where they lose, both are timed
 * anew after a few frames, and the twos given up by degrees. */
static void judge(FramePace *p) {
	bool wins = p->two_len <= WINS * p->one_len;
	p->rested = wins ? 0 : p->rested ? 4 * p->rested : REST;
	if (p->rested > REST_MOST) p->rested = REST_MOST;
	p->rest = p->rested;
	if (!wins && p->rested < REST_MOST) p->twos = 0;
}

/* How long the frame before took, alone or as two */
static void measure(FramePace *p) {
	double len = held(p->since, 0, 6);
	if (!p->two) {
		p->one_len += (len - p->one_len) / (p->one_len <= 0 ? 1 : p->rest && !p->twos ? 4 : 16);
		if (p->rest) --p->rest;
	} else {
		p->two_len += (len - p->two_len) / (p->twos ? 4 : 1);
		if (p->twos < TRIES) ++p->twos;
		if (p->twos == TRIES) judge(p);
	}
	p->since = 0;
}

/* Whether the display paces the game, and at its speed: each frame stood
 * as many refreshes as the one before, with no wait on the clock, and
 * lasts a 60th of a second but for what may be let go. */
static bool paced(FramePace *p) {
	p->even = !p->waited && p->again == p->stood ? p->even + 1 : 0;
	p->stood = p->again;
	p->again = 0;
	p->waited = false;
	if (p->even < EVEN) return false;
	p->stuck = 0;
	p->patience = PATIENCE;
	return p->one_len > 1 - 2 * LET_GO && p->one_len < 1 + 2 * LET_GO;
}

/* Nothing due: the picture for another refresh, or the clock waited on.
 * A display holds a present only once its queue of them is full: with room
 * in it the clock paces the loop, and slides along the refreshes until one
 * shows no new picture. So where the clock has paced a while the picture
 * is presented once more, or as often as the queue may be deep, and the
 * display paces the loop from there. (One that never holds a present is
 * asked again ever less often, a present a minute that nobody sees.) */
static PaceStep idle(FramePace *p, PaceHow how) {
	if (how.called) { ++p->again; return PACE_AGAIN; }
	if (how.stands && !how.clock && !p->waited && !p->fills && ++p->stuck > p->patience) {
		p->stuck = 0;
		p->patience = p->patience ? (int)held(2.0 * p->patience, 0, PATIENCE_MOST) : PATIENCE;
		if (p->deep < DEEP_MOST) ++p->deep;
		p->fills = p->deep;
	}
	if (p->again + 1 < how.stands || p->fills) {
		if (p->again + 1 >= how.stands) --p->fills;
		++p->again;
		return PACE_AGAIN;
	}
	p->waited = true;
	return PACE_WAIT;
}

PaceStep frame_pace(FramePace *p, double dt, PaceHow how) {
	double passed = held(dt * PACE_HZ, 0, 60);
	p->since += passed;
	/* (one wait makes the game a frame late at most: a hitch is not run after) */
	p->due += how.clock ? passed : held(passed, 0, 2);
	if (p->due < 1 - early(p, how)) return idle(p, how);
	double late = p->since - (p->two ? 2 : 1);
	measure(p);
	bool even = paced(p);
	p->lets_go = !how.clock && p->even >= EVEN;
	if (p->lets_go && late > HITCH) p->lost += late;
	p->due -= 1;
	double go = 0;
	if (how.clock) {
		if (p->due > LATE_MOST) p->due = LATE_MOST;
		p->known = 0;
	} else {
		if (even) go = held(p->due, -LET_GO, LET_GO);
		if ((how.shown || p->rest) && p->due - go > BEHIND) go = p->due - BEHIND;
		p->due -= go;
	}
	/* (known within a few frames: the core's sound is short of what the
	 * display is off by till then, and the ring holds little more than one) */
	if (even && p->known < KNOWN) ++p->known;
	p->slow += (held(go, -LET_GO, LET_GO) - p->slow) / (p->known ? held(p->known + GUESS, 0, KNOWN) : KNOWN);
	p->two = !how.shown && !p->rest && p->due >= (how.clock ? LATE_CLOCK : BEHIND);
	if (!p->two) return PACE_FRAME;
	p->due -= 1;
	return PACE_TWO;
}

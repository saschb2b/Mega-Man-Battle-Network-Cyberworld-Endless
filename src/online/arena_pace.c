/* The Arena's pace (arena_pace.h). ROM-free. */
#include "arena_pace.h"

#include <string.h>

/* frames my keys may run past the pair's next one: past it a tick samples
 * none and waits, so the other game held still (its app sent to the
 * background, its window dragged) stalls the battle rather than filling
 * the ring (ARENA_RING) and stopping it four seconds on */
#define LEAD (ARENA_RING / 2)

#define DEBT       3.0          /* his keys short by this much of late: a frame more asked for */
#define DEBT_FADES (1.0 / 600)  /* ... of it gone a tick: a debt halves in seven seconds */
#define DEBT_KEY   0.25         /* a key past the window I asked with, though not waited for */
#define DEBT_WAIT  6            /* ticks of one wait that count: a link gone for a moment is no reason for more delay */
#define OWED       60           /* ticks in a row with frames owed, on a link that carries no asks: my clock's to put right */

void arena_pace_init(ArenaPace *p, const ArenaLink *link, unsigned own, unsigned window, unsigned reach) {
	memset(p, 0, sizeof *p);
	arena_sync_init(&p->sync);
	p->own = own;
	p->peer_own = link->peer_own;
	p->window = window;
	p->reach = reach > window ? reach : window;
	p->lends = link->send_ask && link->poll_ask;
	p->said = true;
}

/* his keys come short for want of delay, not because I run ahead of him (my clock's to put right) */
static bool short_of_delay(const ArenaPace *p) {
	int lead;
	return !arena_sync_lead(&p->sync, &lead) || lead < ARENA_SYNC_EVEN;
}

/* how much delay I ask of his keys */
static void judge(ArenaPace *p) {
	++p->calm;
	++p->apart;
	p->debt -= p->debt * DEBT_FADES;
	if (p->debt > DEBT && p->asked < ARENA_LEND_MOST && p->apart >= ARENA_LEND_APART) ++p->asked;
	else if (p->calm > ARENA_LEND_CALM && p->asked) --p->asked;
	else return;
	p->debt = 0;
	p->calm = p->apart = 0;
	p->said = false;
}

void arena_pace_notes(ArenaPace *p, ArenaLink *link) {
	int lag;
	unsigned frames;
	bool second = ++p->ticks % ARENA_SYNC_NOTE == 0;
	/* (both games' lags as START's delays have them: what I lent makes his of my keys that much less, and he takes off
	 * mine what he lent; a game that lends none says and reads them as they are) */
	if (link->poll_lag && link->poll_lag(link, &lag)) arena_sync_peer(&p->sync, lag + (int)p->lent);
	if (link->send_lag && second && arena_sync_lag(&p->sync, &lag)) link->send_lag(link, lag - (int)p->lent);
	if (!p->lends) return;
	if (link->poll_ask(link, &frames)) p->wanted = frames < ARENA_LEND_MOST ? frames : ARENA_LEND_MOST;
	judge(p);
	/* (said as it changes, and again each second it stands: a message lost with a dropped link) */
	if (!p->said || (second && p->asked)) {
		link->send_ask(link, p->asked);
		p->said = true;
	}
}

unsigned arena_pace_keys(ArenaPace *p, uint32_t next, bool quiet, uint32_t idle, uint32_t *frame) {
	unsigned behind = p->tick > next ? p->tick - next : 0;
	p->owed = behind ? p->owed + 1 : 0;
	if (arena_sync_hold(&p->sync, quiet, behind)) return 0;
	/* (four seats' lead is told by one of the three others: frames owed for a second there mean I run ahead of another) */
	bool ahead = !p->lends && p->owed >= OWED;
	if (ahead || behind >= ARENA_PACE_BEHIND || p->tick + p->own >= next + LEAD) {
		arena_sync_shift(&p->sync);
		p->owed = 0;
		return 0;
	}
	*frame = p->tick++ + p->own;
	if (p->wanted > p->lent) {
		++p->own;
		++p->lent;
		return 2;
	}
	/* (given back where the keys left out are the ones before them, held) */
	if (p->wanted < p->lent && idle > 2) {
		--p->own;
		--p->lent;
		arena_sync_later(&p->sync);
		return 0;
	}
	return 1;
}

void arena_pace_came(ArenaPace *p, uint32_t frame) {
	int32_t now = (int32_t)(p->tick - 1), late = now - (int32_t)frame - ((int32_t)p->window - 1);
	arena_sync_arrived(&p->sync, now - ((int32_t)frame - (int32_t)p->peer_own));
	if (late >= 0) p->calm = 0;
	if (late > 0 && short_of_delay(p)) p->debt += DEBT_KEY;
}

bool arena_pace_stalls(ArenaPace *p, const ArenaInput *in) {
	if (in->next >= p->tick || arena_input_ready(in, p->reach)) {
		p->waited = 0;
		return false;
	}
	++p->stalls;
	p->calm = 0;
	if (++p->waited <= DEBT_WAIT && short_of_delay(p)) p->debt += 1;
	return true;
}

bool arena_pace_due(const ArenaPace *p, const ArenaInput *in) {
	return in->next < p->tick && arena_input_ready(in, p->reach);
}

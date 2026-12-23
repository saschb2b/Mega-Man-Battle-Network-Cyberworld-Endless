/* The Arena's pace over modelled links (arena_pace.h): two games, each the
 * project's own keys' buffer, time sync, pace and network link with
 * arena.c's tick around them, the two GBAs left out, each on a clock of its
 * own. Between them the server's relay, by ways that do what real ones do:
 * a time at rest and a little noise on each packet, a Wi-Fi that stands
 * still for a moment now and then, a packet lost now and then. Over the
 * WebSocket what follows a lost packet waits until that one is sent again,
 * as TCP has it; a datagram's loss costs itself alone. The delays START
 * gives are the server's (arena.py's own_delays). No wall clock: a run is
 * its seed's. What each player sees is counted, and every frame that
 * settles is held against the keys both games sampled for it. */
#include "test_arena_pace.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arena_input.h"
#include "arena_link_net.h"
#include "arena_pace.h"
#include "arena_sync.h"
#include "arena_wire.h"

#define TICK 16.666667   /* ms */
#define QUEUE 4096

typedef struct {
	double half, noise;      /* one way between a game and the server: at rest, and past it (exponential), ms */
	double every, block;     /* the way stands still: once in so many seconds, for so long (exponential, 400 at most), ms */
	double loss;             /* a packet lost, of 1 */
	bool udp;                /* datagrams pass */
} Way;

typedef struct {
	const char *name;
	Way way[2];
	unsigned window[2];      /* what each game asks and plays with */
	double slow[2];          /* its ticks longer than a 60th, of 1 */
	double hitch[2];         /* its machine stands still once in three seconds, for so long, ms */
	bool older[2];           /* a game before arena_pace.h: its clock held after every wait, no ask known */
	double most[2];          /* the test's: frames frozen a minute each player may see */
} Links;

/* ---- the run's own random numbers ---- */

static uint64_t seed;
static double chance(void) {
	seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17;
	return (double)(seed >> 11) / 9007199254740992.0;
}
static double spread(double mean) { return mean > 0 ? -mean * log(1 - chance()) : 0; }

/* ---- a message's way ---- */

typedef struct { double at; size_t size; uint8_t data[ARENA_UDP_HEAD + 2 * ONLINE_UDP_KEYS_MAX + 8]; } Message;
typedef struct { Message m[QUEUE]; unsigned head, tail; } Post;
typedef struct { double from, to, last; } Road;   /* the next block's, and when the last of the WebSocket's came */

static double pass(Road *r, const Way *w, double t) {
	double at = t + w->half + spread(w->noise);
	if (w->every <= 0) return at;
	while (t > r->to) {
		double length = spread(w->block);
		r->from = r->to + spread(w->every * 1000);
		r->to = r->from + (length < 400 ? length : 400);
	}
	return t >= r->from ? at + r->to - t : at;
}

/* (TCP: a packet lost is sent again after a round trip and the three that show it missing; those behind it wait) */
static double in_order(Road *r, const Way *w, double t) {
	double at = pass(r, w, t);
	while (chance() < w->loss) at += 2 * w->half + 3 * TICK;
	return r->last = at > r->last ? at : r->last;
}

static void post(Post *p, double at, unsigned seat, const uint8_t *data, size_t size) {
	assert(p->tail - p->head < QUEUE && size + 1 <= sizeof p->m[0].data);
	unsigned i = p->tail++;
	for (; i != p->head && p->m[(i - 1) % QUEUE].at > at; --i) p->m[i % QUEUE] = p->m[(i - 1) % QUEUE];
	Message *m = &p->m[i % QUEUE];
	m->at = at;
	m->data[0] = (uint8_t)seat;
	memcpy(m->data + 1, data, size);
	m->size = size + 1;
}

/* ---- a game ---- */

typedef struct Game {
	unsigned side;
	struct Game *other;
	const Links *on;
	ArenaNetLink net;
	ArenaInput in;
	ArenaPace pace;
	Post socket, datagrams;          /* on their way to me */
	Road road[4];                    /* mine to the server and from it, the WebSocket's; the datagrams' */
	double now, late, hitch;         /* its next tick, how far behind a hitch left it, and the next hitch */
	uint32_t ticks, idle, hold, done;
	uint16_t keys, was;
	bool waited;
	uint16_t said[ARENA_RING];       /* my keys by frame, as sampled */
	uint16_t ran[ARENA_RING][ARENA_LOOKAHEAD][2];   /* ... and the keys each frame ran on */
	/* what its player sees: ticks without a new frame, and how many in a row; how far back presses were put right */
	unsigned frozen, unseen, row, longest, freezes, puts, deepest, deep[64];
	double lent;
} Game;

static bool by_socket(void *context, const uint8_t *data, size_t size) {
	Game *g = context, *o = g->other;
	double at = in_order(&g->road[0], &g->on->way[g->side], g->now + 1);
	post(&o->socket, in_order(&o->road[1], &g->on->way[o->side], at), g->side, data, size);
	return true;
}

static bool by_datagram(void *context, const uint8_t *data, size_t size) {
	Game *g = context, *o = g->other;
	const Way *up = &g->on->way[g->side], *down = &g->on->way[o->side];
	if (!up->udp || !down->udp) return true;
	double at = pass(&o->road[3], down, pass(&g->road[2], up, g->now));
	bool lost = chance() < up->loss, again = chance() < down->loss;
	if (!lost && !again) post(&o->datagrams, at, g->side, data, size);
	return true;
}

static void receive(Game *g) {
	for (; g->socket.head != g->socket.tail && g->socket.m[g->socket.head % QUEUE].at <= g->now; ++g->socket.head) {
		const Message *m = &g->socket.m[g->socket.head % QUEUE];
		assert(arena_link_net_take(&g->net, m->data + 1, m->size - 1));
	}
	for (; g->datagrams.head != g->datagrams.tail && g->datagrams.m[g->datagrams.head % QUEUE].at <= g->now; ++g->datagrams.head) {
		const Message *m = &g->datagrams.m[g->datagrams.head % QUEUE];
		assert(arena_link_net_take_udp(&g->net, m->data, m->size));
	}
}

/* a player's hands: mostly a step, a few frames long, now and then A, now and then B held */
static uint16_t hands(Game *g) {
	if (g->hold) { --g->hold; return g->keys; }
	double r = chance();
	if (g->keys) { g->keys = 0; g->hold = 3 + (uint32_t)(chance() * 14); }
	else if (r < 0.70) { g->keys = (uint16_t)(0x10u << (unsigned)(chance() * 4)); g->hold = 3 + (uint32_t)(chance() * 7); }
	else if (r < 0.85) { g->keys = 1; g->hold = 4 + (uint32_t)(chance() * 4); }
	else { g->keys = 2; g->hold = 10 + (uint32_t)(chance() * 60); }
	return g->keys;
}

static void run_frame(Game *g) {
	uint16_t keys[ARENA_LOOKAHEAD][ARENA_PLAYERS];
	uint32_t n = g->in.next;
	assert(arena_input_take(&g->in, g->pace.reach, keys));
	for (unsigned k = 0; k < ARENA_LOOKAHEAD; ++k)
		for (unsigned p = 0; p < 2; ++p) g->ran[n % ARENA_RING][k][p] = keys[k][p];
}

static uint16_t truth(const Game *g, unsigned p, uint32_t frame) {
	const Game *of = p == g->side ? g : g->other;
	return frame < g->in.delay ? 0 : of->said[frame % ARENA_RING];
}

/* the frames settled ran on the keys their players' hands had for them, whatever was guessed, lent and given back on the way */
static void settle(Game *g) {
	uint32_t until = arena_input_settled(&g->in);
	if (until > g->in.next) until = g->in.next;
	for (; g->done < until; ++g->done)
		for (unsigned k = 0; k < ARENA_LOOKAHEAD; ++k)
			for (unsigned p = 0; p < 2; ++p) assert(g->ran[g->done % ARENA_RING][k][p] == truth(g, p, g->done + k));
}

static void put_right(Game *g) {
	uint32_t from = arena_input_wrong(&g->in), until = g->in.next;
	if (from == ARENA_NO_FRAME) return;
	arena_input_rewind(&g->in, from);
	if (from >= until) return;
	unsigned back = until - from;
	assert(back <= g->pace.reach && from >= g->done);
	++g->puts;
	++g->deep[back];
	if (back > g->deepest) g->deepest = back;
	while (g->in.next < until) run_frame(g);
}

static void send_keys(Game *g, uint16_t keys, bool quiet) {
	ArenaLink *l = &g->net.link;
	uint32_t frame = 0;
	/* (a game before arena_pace.h: the tick after a wait samples nothing) */
	bool held = g->on->older[g->side] && g->waited;
	if (held) arena_sync_shift(&g->pace.sync);
	for (unsigned n = held ? 0 : arena_pace_keys(&g->pace, g->in.next, quiet, g->idle, &frame); n; --n, ++frame) {
		if (frame < g->in.delay) continue;
		g->said[frame % ARENA_RING] = keys;
		assert(arena_input_put(&g->in, g->side, frame, keys) == ARENA_PUT_OK && l->send(l, frame, keys));
	}
}

/* what the tick showed: a new frame, or the last one again (`quiet`: nobody saw it) */
static void seen(Game *g, bool frozen, bool quiet) {
	g->lent += g->pace.lent;
	if (!frozen) {
		g->freezes += g->row >= 3;
		g->row = 0;
		return;
	}
	++*(quiet ? &g->unseen : &g->frozen);
	g->row = quiet ? 0 : g->row + 1;
	if (g->row > g->longest) g->longest = g->row;
}

/* arena.c's tick */
static void tick(Game *g) {
	ArenaLink *l = &g->net.link;
	const Way *mine = &g->on->way[g->side];
	receive(g);
	/* (BN6's turns: the Custom screen first, then for seven seconds of every 25) */
	bool custom = g->ticks < 600 || g->ticks % 1500 < 420;
	uint16_t keys = custom ? 0 : hands(g);
	g->idle = keys == g->was ? g->idle + 1 : 0;
	g->was = keys;
	bool quiet = custom || g->idle >= 30;
	l->tick(l);
	if (g->ticks++ % 120 == 0) arena_sync_rtt(&g->pace.sync, (uint32_t)(2 * mine->half + spread(2 * mine->noise) + 0.5));
	arena_pace_notes(&g->pace, l);
	send_keys(g, keys, quiet);
	uint16_t k;
	for (unsigned o = g->side ^ 1u; l->poll(l, g->in.known[o], &k);) {
		arena_pace_came(&g->pace, g->in.known[o]);
		assert(arena_input_put(&g->in, o, g->in.known[o], k) == ARENA_PUT_OK);
	}
	assert(!l->broken(l));
	put_right(g);
	uint32_t shown = g->in.next;
	g->waited = arena_pace_stalls(&g->pace, &g->in);
	for (unsigned i = 0; i < 2 && arena_pace_due(&g->pace, &g->in); ++i) run_frame(g);
	settle(g);
	seen(g, g->in.next == shown, quiet);
}

/* arena.py's own_delays, from eight pings in the Square each */
static unsigned start(const Links *on, unsigned own[2]) {
	double need[2], half[2];
	for (unsigned i = 0; i < 2; ++i) {
		const Way *w = &on->way[i];
		ArenaPings p;
		memset(&p, 0, sizeof p);
		for (unsigned k = 0; k < ARENA_SYNC_PINGS; ++k) {
			double t = 2 * w->half + spread(w->noise) + spread(w->noise);
			if (w->every > 0 && chance() < 2 * w->block / 1000 / w->every) t += spread(w->block);
			arena_pings_note(&p, (uint32_t)(t + 1.5), 2000u * (k + 1));
		}
		half[i] = w->half + w->noise / 2;
		need[i] = arena_pings_latency(&p) - ((double)on->window[i] - 1) * TICK;
	}
	unsigned most = 1;
	for (unsigned to = 0; to < 2; ++to) {
		double d = 1 + ceil((need[to] - half[to] + half[to ^ 1]) / TICK);
		double least = on->window[to ^ 1] ? 0 : 1;
		own[to ^ 1] = (unsigned)(d < least ? least : d > 30 ? 30 : d);
		if (own[to ^ 1] > most) most = own[to ^ 1];
	}
	return most;
}

/* the next tick: a slow machine's later, a hitch's made up for as frame_pace.c does by the clock, a fifth of a second at most */
static void next_tick(Game *g) {
	double wait = TICK * (1 + g->on->slow[g->side]), made_up = wait / 2 < g->late ? wait / 2 : g->late;
	g->late -= made_up;
	g->now += wait - made_up;
	if (!g->on->hitch[g->side] || g->now < g->hitch) return;
	double length = spread(g->on->hitch[g->side]);
	g->now += length;
	g->late = g->late + length > 12 * TICK ? 12 * TICK : g->late + length;
	g->hitch = g->now + spread(3000);
}

typedef struct { double own, delay, frozen, unseen, freezes, longest, back, held; unsigned deepest; } Seen;

static void play(const Links *on, unsigned seconds, uint64_t from, Seen out[2]) {
	Game *g = calloc(2, sizeof *g);
	assert(g);
	unsigned own[2];
	seed = from * 0x9E3779B97F4A7C15u | 1;
	unsigned delay = start(on, own);
	for (unsigned i = 0; i < 2; ++i) {
		g[i].side = i;
		g[i].other = &g[i ^ 1];
		g[i].on = on;
		arena_link_net(&g[i].net, 7, i, delay, by_socket, &g[i]);
		arena_link_net_own(&g[i].net, own[i], own[i ^ 1]);
		arena_link_net_udp(&g[i].net, by_datagram, &g[i]);
		if (on->older[i]) g[i].net.link.send_ask = NULL;
		arena_input_init(&g[i].in, delay);
		unsigned w = on->window[i];
		arena_pace_init(&g[i].pace, &g[i].net.link, own[i], w, !w || on->older[i] ? w : w + ARENA_REACH_MOST);
	}
	/* (game 1's ready went last: game 0's first tick as it comes, its own after its round trip, an older game's at once) */
	g[0].now = 1000 + on->way[0].half + on->way[1].half;
	g[1].now = 1000 + (on->older[1] ? 0 : 2 * on->way[1].half);
	for (unsigned i = 0; i < 2; ++i) g[i].hitch = g[i].now + spread(3000);
	for (double end = 1000 + 1000.0 * seconds;;) {
		Game *due = g[0].now <= g[1].now ? &g[0] : &g[1];
		if (due->now >= end) break;
		tick(due);
		next_tick(due);
	}
	for (unsigned i = 0; i < 2; ++i) {
		const Game *s = &g[i];
		double minutes = seconds / 60.0;
		unsigned n = 0, median = 0;
		while (median < 63 && (n += s->deep[median]) * 2 < s->puts) ++median;
		out[i] = (Seen){ own[i], own[i] + s->lent / s->ticks, s->frozen / minutes, s->unseen / minutes, s->freezes / minutes, s->longest,
			s->puts ? median : 0, s->pace.sync.held / minutes, s->deepest };
		/* (the battle went on to the end on both) */
		assert(s->done + 60 >= s->pace.tick);
	}
	free(g);
}

/* the ways: half a round trip to the server from a German cable, a German Wi-Fi, the East of the US and its West, by its ping */
#define CABLE_DE { 18.5, 1, 0, 0, 0.0005, true }
#define WIFI_DE  { 20, 3, 4, 40, 0.003, true }
#define CABLE_US { 57, 1.5, 0, 0, 0.001, true }
#define WIFI_US  { 58, 4, 4, 40, 0.004, true }
#define WIFI_USW { 88, 4, 4, 40, 0.004, true }
#define SOCKET_CABLE_US { 57, 1.5, 0, 0, 0.001, false }
#define SOCKET_WIFI_US  { 58, 4, 4, 40, 0.004, false }

static const Links links[] = {
	{ "Germany, cable", { CABLE_DE, CABLE_DE }, { 9, 9 }, .most = { 0, 0 } },
	{ "Germany, Wi-Fi", { WIFI_DE, WIFI_DE }, { 9, 9 }, .most = { 1, 1 } },
	{ "Germany, Wi-Fi, windows of 4", { WIFI_DE, WIFI_DE }, { 4, 4 }, .most = { 1, 1 } },
	{ "US East, cable", { CABLE_US, CABLE_US }, { 9, 9 }, .most = { 0, 0 } },
	{ "US East, Wi-Fi", { WIFI_US, WIFI_US }, { 9, 9 }, .most = { 1, 1 } },
	{ "US West, Wi-Fi", { WIFI_USW, WIFI_USW }, { 9, 9 }, .most = { 1, 1 } },
	{ "US East and West, Wi-Fi, windows of 9 and 5", { WIFI_US, WIFI_USW }, { 9, 5 }, .most = { 1, 2 } },
	{ "Germany by cable, US East by Wi-Fi", { CABLE_DE, WIFI_US }, { 9, 9 }, .most = { 1, 1 } },
	{ "US East, cable, no datagrams", { SOCKET_CABLE_US, SOCKET_CABLE_US }, { 9, 9 }, .most = { 5, 5 } },
	{ "US East, Wi-Fi, no datagrams", { SOCKET_WIFI_US, SOCKET_WIFI_US }, { 9, 9 }, .most = { 12, 12 } },
	{ "US East, Wi-Fi, no window on one", { WIFI_US, WIFI_US }, { 0, 9 }, .most = { 30, 2 } },
	{ "US East, cable, the second game 2% slow", { CABLE_US, CABLE_US }, { 9, 9 }, .slow = { 0, 0.02 }, .most = { 45, 1 } },
	{ "US East, cable, the second game hitching", { CABLE_US, CABLE_US }, { 9, 9 }, .hitch = { 0, 60 }, .most = { 30, 3 } },
	{ "US East, Wi-Fi, the second game older", { WIFI_US, WIFI_US }, { 9, 9 }, .older = { false, true }, .most = { 12, 20 } },
};
enum { LINKS = sizeof links / sizeof *links };

static void mean(const Links *on, unsigned runs, unsigned seconds, Seen out[2]) {
	memset(out, 0, 2 * sizeof *out);
	for (unsigned r = 0; r < runs; ++r) {
		Seen one[2];
		play(on, seconds, 1000 + r, one);
		for (unsigned i = 0; i < 2; ++i) {
			double *to = &out[i].own;
			const double *add = &one[i].own;
			for (unsigned k = 0; k < offsetof(Seen, deepest) / sizeof(double); ++k) to[k] += add[k] / runs;
			if (one[i].deepest > out[i].deepest) out[i].deepest = one[i].deepest;
		}
	}
}

void arena_pace_table(void) {
	printf("%-44s %5s %6s %7s %7s %8s %8s %5s %8s %5s\n", "24 battles of three minutes", "START", "delay", "frozen", "unseen", "3 a row", "longest", "back", "deepest", "held");
	for (unsigned i = 0; i < LINKS; ++i) {
		Seen s[2];
		mean(&links[i], 24, 180, s);
		for (unsigned p = 0; p < 2; ++p)
			printf("%-44s %5.1f %6.1f %7.1f %7.1f %8.1f %8.1f %5.1f %8u %5.1f\n", p ? "" : links[i].name, s[p].own, s[p].delay, s[p].frozen, s[p].unseen,
				s[p].freezes, s[p].longest, s[p].back, s[p].deepest, s[p].held);
	}
}

void test_arena_pace(void) {
	unsigned past = 0;
	for (unsigned i = 0; i < LINKS; ++i) {
		Seen s[2];
		mean(&links[i], 3, 90, s);
		for (unsigned p = 0; p < 2; ++p)
			if (s[p].frozen > links[i].most[p]) {
				fprintf(stderr, "arena's pace over \"%s\": player %u sees %.1f frames frozen a minute, %.1f at most\n", links[i].name, p, s[p].frozen, links[i].most[p]);
				++past;
			}
	}
	assert(!past);
}

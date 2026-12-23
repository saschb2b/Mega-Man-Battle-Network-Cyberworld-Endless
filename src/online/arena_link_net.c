/* The network's ArenaLink (arena_link_net.h). ROM-free. */
#include "arena_link_net.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "arena_wire.h"

static ArenaNetLink *of(ArenaLink *link) { return (ArenaNetLink *)(void *)link; }

static void breaks(ArenaNetLink *l, const char *why) {
	if (!l->broken[0]) snprintf(l->broken, sizeof l->broken, "%s", why);
}

/* the peer: the other GBA's player (a partner's, the other side's lead) */
static unsigned peer_seat(const ArenaNetLink *l) { return l->link.side ^ 1u; }
static unsigned my_seat(const ArenaNetLink *l) { return arena_link_seat(&l->link); }
/* a battle of two (else a 2v2's four seats or a party's, each other seat's messages as ARENA_SEAT) */
static bool pair(const ArenaNetLink *l) { return l->seats == 2 && !l->party; }

static bool seat_udp_live(const ArenaNetLink *l, unsigned k) {
	const ArenaNetSeat *s = &l->from[k];
	return s->udp_seen && l->ticks - s->udp_at <= ARENA_NET_UDP_LIVE;
}

static bool all_udp_live(const ArenaNetLink *l) {
	if (!l->udp) return false;
	bool any = false;
	for (unsigned k = 0; k < l->seats; ++k) {
		if (k == my_seat(l) || (l->gone >> k & 1u)) continue;
		if (!seat_udp_live(l, k)) return false;
		any = true;
	}
	return any;
}

/* In party battles (no stands recording), frames already confirmed received over UDP
 * by every active peer need not be duplicated over TCP. */
static void skip_udp_acked(ArenaNetLink *l) {
	if (!l->party || !all_udp_live(l)) return;
	uint32_t min_lacks = l->sent;
	for (unsigned k = 0; k < l->seats; ++k) {
		if (k == my_seat(l) || (l->gone >> k & 1u)) continue;
		if (l->from[k].lacks < min_lacks) min_lacks = l->from[k].lacks;
	}
	if (min_lacks > l->flushed) l->flushed = min_lacks;
}

static unsigned flush_threshold(const ArenaNetLink *l) {
	if (!all_udp_live(l)) return ARENA_NET_FLUSH;
	return l->party ? ARENA_NET_PARTY_TCP_WAIT : ONLINE_ARENA_INPUT_MAX;
}

/* my keys from `from` to the first not yet sent, ONLINE_ARENA_INPUT_MAX a message */
static bool send_from(ArenaNetLink *l, uint32_t from) {
	while (from != l->sent) {
		uint16_t keys[ONLINE_ARENA_INPUT_MAX];
		uint8_t data[ARENA_INPUT_HEAD + 2 * ONLINE_ARENA_INPUT_MAX];
		unsigned n = l->sent - from < ONLINE_ARENA_INPUT_MAX ? l->sent - from : ONLINE_ARENA_INPUT_MAX;
		for (unsigned i = 0; i < n; ++i) keys[i] = l->kept[(from + i) & (ARENA_NET_PEER - 1)];
		size_t size = arena_wire_input(data, sizeof data, l->match, from, keys, n);
		if (!size || !l->out(l->context, data, size)) break;
		from += n;
		if (from > l->flushed) l->flushed = from;
	}
	return from == l->sent;
}

bool arena_link_net_flush(ArenaNetLink *l) {
	skip_udp_acked(l);
	return l->flushed == l->sent || (!l->held && send_from(l, l->flushed));
}

/* my keys again from `from` (an ask, a resume: v21): false where they are no longer kept */
static bool resend(ArenaNetLink *l, uint32_t from, bool force) {
	if (from >= l->sent) return true;
	if (from < l->link.delay) from = l->link.delay;
	if (l->sent - from > ARENA_NET_PEER) { breaks(l, "the other player's keys came back too late"); return false; }
	if (!force && l->has_resent && l->ticks - l->resent_at < ARENA_NET_RESEND_COOL && l->resent_from <= from) return true;
	if (from < l->flushed) l->resent += l->flushed - from;
	if (from < l->flushed) l->flushed = from;
	l->has_resent = true;
	l->resent_at = l->ticks;
	l->resent_from = from;
	if (!l->held) send_from(l, l->flushed);
	return true;
}

/* my keys' datagram (v32): from the first any UDP-live peer lacks, the
 * newest ARENA_NET_UDP_MOST at most and the newest always, with the first
 * of each other seat's keys I lack */
static void send_udp(ArenaNetLink *l) {
	if (!l->udp || l->sent <= l->link.delay) return;
	uint32_t first = l->sent - 1, lacks[ONLINE_SEATS] = { 0 };
	bool any_live = false, any_seen = false;
	for (unsigned k = 0; k < l->seats; ++k) {
		if (k == my_seat(l) || (l->gone >> k & 1u)) continue;
		lacks[k] = l->from[k].next;
		any_seen |= l->from[k].udp_seen;
		if (seat_udp_live(l, k)) {
			any_live = true;
			if (l->from[k].lacks < first) first = l->from[k].lacks;
		}
	}
	/* If no peer answers over UDP after 3 seconds, only send 1 probe/s instead of 60/s into the void. */
	if (!any_live && l->ticks >= 180 && (l->ticks % 60) != 0) return;
	if (!any_live && !any_seen && l->sent - first > ARENA_NET_UDP_INIT) first = l->sent - ARENA_NET_UDP_INIT;
	if (first < l->link.delay) first = l->link.delay;
	if (l->sent - first > ARENA_NET_UDP_MOST) first = l->sent - ARENA_NET_UDP_MOST;
	uint16_t keys[ARENA_NET_UDP_MOST];
	uint8_t body[ARENA_UDP_HEAD + 2 * ARENA_NET_UDP_MOST];
	unsigned n = l->sent - first;
	for (unsigned i = 0; i < n; ++i) keys[i] = l->kept[(first + i) & (ARENA_NET_PEER - 1)];
	size_t size = arena_wire_udp_keys(body, sizeof body, l->match, lacks, first, keys, n);
	if (size) l->udp(l->udp_context, body, size);
}

static bool net_send(ArenaLink *link, uint32_t frame, uint16_t keys) {
	ArenaNetLink *l = of(link);
	if (frame != l->sent) return false;
	skip_udp_acked(l);
	/* (held back past what is kept: a link down for that long has lost them) */
	if (l->sent - l->flushed >= ARENA_NET_PEER) { breaks(l, "my keys could not be sent"); return false; }
	l->kept[frame & (ARENA_NET_PEER - 1)] = keys;
	++l->sent;
	/* (and as a datagram, whatever the WebSocket's way: v32) */
	send_udp(l);
	if (l->sent - l->flushed >= flush_threshold(l)) arena_link_net_flush(l);
	return true;
}

static bool poll_seat(ArenaNetLink *l, unsigned seat, uint32_t frame, uint16_t *keys) {
	if (seat >= l->seats || seat == my_seat(l)) return false;
	ArenaNetSeat *s = &l->from[seat];
	if (frame >= s->next || frame < s->polled || s->next - frame > ARENA_NET_PEER) return false;
	*keys = s->keys[frame & (ARENA_NET_PEER - 1)];
	s->polled = frame + 1;
	return true;
}

static bool net_poll(ArenaLink *link, uint32_t frame, uint16_t *keys) {
	ArenaNetLink *l = of(link);
	return poll_seat(l, peer_seat(l), frame, keys);
}

static bool net_poll_player(ArenaLink *link, unsigned player, uint32_t frame, uint16_t *keys) {
	return poll_seat(of(link), player, frame, keys);
}

/* a hash kept in its frame's order, once: one said again after a drop (my_hashes_again) may come after newer ones, and
 * the newest kept is what surely_had reads; full, the oldest goes */
static void keep(ArenaNetHash *list, unsigned *n, uint32_t frame, uint64_t hash) {
	unsigned at = *n;
	while (at && list[at - 1].frame > frame) --at;
	if (at && list[at - 1].frame == frame) return;
	if (*n == ARENA_NET_HASHES) {
		if (!at) return;
		memmove(list, list + 1, (size_t)(at - 1) * sizeof *list);
		list[at - 1] = (ArenaNetHash){ frame, hash };
		return;
	}
	memmove(list + at + 1, list + at, (size_t)(*n - at) * sizeof *list);
	list[at] = (ArenaNetHash){ frame, hash };
	++*n;
}

static bool find(const ArenaNetHash *list, unsigned n, uint32_t frame, uint64_t *hash) {
	for (unsigned i = 0; i < n; ++i)
		if (list[i].frame == frame) { *hash = list[i].hash; return true; }
	return false;
}

static void net_send_hash(ArenaLink *link, uint32_t frame, uint64_t hash) {
	ArenaNetLink *l = of(link);
	uint8_t data[ARENA_HASH_BYTES];
	arena_link_net_flush(l);
	keep(l->mine, &l->nmine, frame, hash);
	/* (a hash lost to a full outbox is no difference: the engine gives it up) */
	if (arena_wire_hash(data, l->match, frame, hash)) l->out(l->context, data, sizeof data);
}

/* every other seat's word for `frame` come: mine where all agree with
 * `mine`, else the first apart (a battle of two: the peer's) */
static bool agreed(const ArenaNetLink *l, uint64_t mine, uint64_t *out, bool (*word)(const ArenaNetSeat *, uint64_t *)) {
	uint64_t first = mine;
	bool apart = false;
	for (unsigned k = 0; k < l->seats; ++k) {
		uint64_t theirs;
		if (k == my_seat(l) || (l->gone >> k & 1u)) continue;
		if (!word(&l->from[k], &theirs)) return false;
		if (theirs != mine && !apart) { first = theirs; apart = true; }
	}
	*out = first;
	return true;
}

static bool net_poll_hash(ArenaLink *link, uint32_t frame, uint64_t *hash) {
	ArenaNetLink *l = of(link);
	if (pair(l)) return find(l->from[peer_seat(l)].hashes, l->from[peer_seat(l)].nhashes, frame, hash);
	uint64_t mine, first = 0;
	bool apart = false;
	if (!find(l->mine, l->nmine, frame, &mine)) return false;
	for (unsigned k = 0; k < l->seats; ++k) {
		uint64_t theirs;
		if (k == my_seat(l) || (l->gone >> k & 1u)) continue;
		if (!find(l->from[k].hashes, l->from[k].nhashes, frame, &theirs)) return false;
		if (theirs != mine && !apart) { first = theirs; apart = true; }
	}
	*hash = apart ? first : mine;
	return true;
}

static void net_send_lag(ArenaLink *link, int lag) {
	ArenaNetLink *l = of(link);
	uint8_t data[ARENA_HASH_BYTES];
	if (lag < INT16_MIN) lag = INT16_MIN;
	if (lag > INT16_MAX) lag = INT16_MAX;
	/* (a note lost to a full outbox: the next, a second on) */
	if (arena_wire_hash(data, l->match, ARENA_NET_LAG, (uint16_t)(int16_t)lag)) l->out(l->context, data, sizeof data);
}

/* (a lag note is about its sender's peer's keys: in a 2v2 it is about mine
 * only where I am that peer, a GBA's player, and it comes from the other
 * side; a partner's sync keeps to its round trip) */
static bool net_poll_lag(ArenaLink *link, int *lag) {
	ArenaNetLink *l = of(link);
	for (unsigned k = 0; k < l->seats; ++k) {
		ArenaNetSeat *s = &l->from[k];
		if (k == my_seat(l) || !s->lagged) continue;
		s->lagged = false;
		if (l->seats > 2 && (my_seat(l) >= 2 || (k & 1u) == (my_seat(l) & 1u))) continue;
		*lag = s->lag;
		return true;
	}
	return false;
}

/* (a battle of two's: the lag note's own frame, which every server relays as it stands) */
static void net_send_ask(ArenaLink *link, unsigned frames) {
	ArenaNetLink *l = of(link);
	uint8_t data[ARENA_HASH_BYTES];
	if (arena_wire_hash(data, l->match, ARENA_NET_LAG, (uint64_t)ARENA_NET_ASKS << 48 | (frames & 0xFFu))) l->out(l->context, data, sizeof data);
}

static bool net_poll_ask(ArenaLink *link, unsigned *frames) {
	ArenaNetSeat *s = &of(link)->from[peer_seat(of(link))];
	if (!s->asks_delay) return false;
	s->asks_delay = false;
	*frames = s->delay;
	return true;
}

static void net_tick(ArenaLink *link) {
	ArenaNetLink *l = of(link);
	++l->ticks;
	if (l->ended) ++l->since_end;
	skip_udp_acked(l);
	/* (keys the outbox refused, or buffered past threshold, tried again) */
	if (l->sent - l->flushed >= flush_threshold(l)) arena_link_net_flush(l);
}

/* the peer's end: its keys already come are spent first, as its battle
 * was over on the same frame as mine will be */
static const char *net_broken(ArenaLink *link) {
	ArenaNetLink *l = of(link);
	if (!l->broken[0] && l->ended && l->since_end > ARENA_NET_GRACE) breaks(l, "the other player left the NetBattle");
	return l->broken[0] ? l->broken : NULL;
}

static void net_close(ArenaLink *link) { (void)link; }

ArenaLink *arena_link_net(ArenaNetLink *l, uint32_t match, unsigned side, unsigned delay, ArenaSend out, void *context) {
	memset(l, 0, sizeof *l);
	if (delay < ARENA_DELAY_MIN) delay = ARENA_DELAY_MIN;
	if (delay > ARENA_DELAY_MAX) delay = ARENA_DELAY_MAX;
	l->link = (ArenaLink){ net_send, net_poll, net_send_hash, net_poll_hash, net_tick, net_broken, net_close, side & 1u, delay,
		net_send_lag, net_poll_lag, NULL, 0 };
	l->out = out;
	l->context = context;
	l->match = match;
	l->seats = 2;
	l->link.own = l->link.peer_own = delay;
	l->link.send_ask = net_send_ask;
	l->link.poll_ask = net_poll_ask;
	/* (the first D frames are released keys on every side: each stream begins at D) */
	l->sent = l->flushed = delay;
	for (unsigned k = 0; k < ONLINE_SEATS; ++k) l->from[k].next = l->from[k].polled = l->from[k].lacks = delay;
	return &l->link;
}

void arena_link_net_own(ArenaNetLink *l, unsigned own, unsigned peer_own) {
	l->link.own = own < l->link.delay ? own : l->link.delay;
	l->link.peer_own = peer_own < l->link.delay ? peer_own : l->link.delay;
}

void arena_link_net_seats(ArenaNetLink *l, unsigned seat) {
	l->seats = ONLINE_SEATS;
	l->link.seat = seat < ONLINE_SEATS ? seat : 0;
	l->link.side = seat & 1u;
	l->link.poll_player = net_poll_player;
	l->link.send_ask = NULL;
	l->link.poll_ask = NULL;
}

void arena_link_net_party(ArenaNetLink *l, unsigned seat, unsigned n) {
	l->seats = n < 2 ? 2 : n > ONLINE_SEATS ? ONLINE_SEATS : n;
	l->party = true;
	l->link.seat = seat < l->seats ? seat : 0;
	l->link.side = l->link.seat & 1u;   /* (arena_link_seat: a seat below 2 by its side) */
	l->link.poll_player = net_poll_player;
	l->link.send_ask = NULL;
	l->link.poll_ask = NULL;
}

void arena_link_net_gone(ArenaNetLink *l, unsigned seat) {
	if (seat < ONLINE_SEATS) l->gone |= 1u << seat;
}

/* seat `seat`'s keys asked for again from the first I lack (v21): at
 * once where `now`, else once ARENA_NET_ASK ticks have passed since the last */
static void ask(ArenaNetLink *l, unsigned seat, bool now) {
	ArenaNetSeat *s = &l->from[seat];
	uint8_t data[ARENA_HASH_BYTES];
	if (l->held || (!now && s->asked && l->ticks - s->asked_at < ARENA_NET_ASK)) return;
	if (!arena_wire_hash(data, l->match, ARENA_NET_HAVE, (uint64_t)seat << 32 | s->next) || !l->out(l->context, data, sizeof data)) return;
	s->asked = true;
	s->asked_at = l->ticks;
	++l->asks;
}

/* my hashes kept said again, at a seat's ask for my keys (issue #1033): what the server wrote to his socket after his
 * link was lost and before it knew is lost with it, and the server says again only what came after (its seat's hold,
 * party.py); my keys he asks for, but my hashes nobody did, and a field's check of the next hash (party_play.c's
 * hash_out) waited on the lost one for the rest of the fight. Each kept once at his end (keep) */
static void my_hashes_again(ArenaNetLink *l) {
	if (l->hashes_resent && l->ticks - l->hashes_sent_at < ARENA_NET_ASK) return;
	uint8_t data[ARENA_HASH_BYTES];
	for (unsigned i = 0; i < l->nmine; ++i)
		if (arena_wire_hash(data, l->match, l->mine[i].frame, l->mine[i].hash)) l->out(l->context, data, sizeof data);
	l->hashes_resent = true;
	l->hashes_sent_at = l->ticks;
}

static void decode_lag(ArenaNetLink *l, unsigned seat, uint64_t hash) {
	ArenaNetSeat *s = &l->from[seat];
	if (hash >> 48 == ARENA_NET_ASKS) {
		s->asks_delay = true;
		s->delay = (uint8_t)hash;
		return;
	}
	if ((hash >> 16) != 0) {
		/* Multi-seat format: 16 bits per target seat, bit 15 = valid, low 15 bits signed lag. */
		for (unsigned k = 0; k < ONLINE_SEATS; ++k) {
			uint16_t lane = (uint16_t)(hash >> (16u * k));
			if (k == seat || !(lane & 0x8000u)) continue;
			s->seat_lag[k] = (int16_t)((lane & 0x4000u) ? (lane | 0x8000u) : (lane & 0x7FFFu));
			s->seat_lagged[k] = true;
		}
		if (s->seat_lagged[my_seat(l)]) {
			s->lag = s->seat_lag[my_seat(l)];
			s->lagged = true;
		}
		return;
	}
	s->lagged = true;
	s->lag = (int16_t)(uint16_t)hash;
}

static void keep_hash(ArenaNetLink *l, unsigned seat, uint32_t frame, uint64_t hash) {
	ArenaNetSeat *s = &l->from[seat];
	/* (an ask for my keys again, v21: a 2v2's or a party's for mine alone; my hashes with them) */
	if (frame == ARENA_NET_HAVE) {
		if ((hash >> 32 & 0xFu) == my_seat(l) && resend(l, (uint32_t)hash, false)) my_hashes_again(l);
		return;
	}
	if (frame == ARENA_NET_READY) { s->ready = true; s->ready_hash = hash; return; }
	if (frame == ARENA_NET_RECORD) { s->recorded = true; s->record = hash; return; }
	if (frame == ARENA_NET_LAG) { decode_lag(l, seat, hash); return; }
	keep(s->hashes, &s->nhashes, frame, hash);
}

/* seat `seat`'s keys from `frame`: each stream in order, its frames once
 * (whichever copy came first, the WebSocket's or a datagram's, v32): a
 * gap's keys dropped and, from the WebSocket, the first missing asked for
 * again (v21; a datagram's gap the WebSocket fills), frames already taken
 * skipped; a frame past what the link holds breaks it */
static void take_keys(ArenaNetLink *l, unsigned seat, uint32_t frame, const uint16_t *keys, unsigned count, bool udp) {
	ArenaNetSeat *s = &l->from[seat];
	if (frame > s->next) { if (!udp) ask(l, seat, false); return; }
	unsigned skip = s->next - frame;
	if (skip >= count) return;
	if (s->next + (count - skip) - s->polled > ARENA_NET_PEER) { breaks(l, "the other player's keys came too far ahead"); return; }
	/* (a partner's stream keeps its sixteen bits: his picks, arena_team_custom.h; a party's seats 1-3 each a partner) */
	uint16_t mask = (l->party ? seat >= 1 : seat >= 2) ? ARENA_PARTNER_MASK : ARENA_KEYS_MASK;
	for (unsigned i = skip; i < count; ++i) s->keys[(frame + i) & (ARENA_NET_PEER - 1)] = keys[i] & mask;
	s->next += count - skip;
	*(udp ? &l->by_udp : &l->by_socket) += count - skip;
	s->asked = false;
}

/* a message of seat `seat`'s */
static bool take_from(ArenaNetLink *l, unsigned seat, const uint8_t *data, size_t size) {
	uint32_t match, frame;
	uint64_t hash;
	uint16_t keys[ONLINE_ARENA_INPUT_MAX];
	unsigned count;
	if (seat >= l->seats || seat == my_seat(l)) return false;
	if (arena_wire_read_hash(data, size, &match, &frame, &hash)) {
		if (match != l->match) return false;
		keep_hash(l, seat, frame, hash);
		return true;
	}
	if (!arena_wire_read_input(data, size, &match, &frame, keys, &count) || match != l->match) return false;
	take_keys(l, seat, frame, keys, count, false);
	return true;
}

bool arena_link_net_take(ArenaNetLink *l, const uint8_t *data, size_t size) {
	unsigned seat;
	const uint8_t *inner;
	size_t n;
	if (arena_wire_seat(data, size, &seat, &inner, &n)) return !pair(l) && take_from(l, seat, inner, n);
	/* (a battle of two: the peer's, as relayed) */
	return pair(l) && take_from(l, peer_seat(l), data, size);
}

bool arena_link_net_ready(ArenaNetLink *l, uint64_t hash) {
	uint8_t data[ARENA_HASH_BYTES];
	l->readied = true;
	l->ready_hash = hash;
	return arena_wire_hash(data, l->match, ARENA_NET_READY, hash) && l->out(l->context, data, sizeof data);
}

static bool ready_of(const ArenaNetSeat *s, uint64_t *hash) { if (s->ready) *hash = s->ready_hash; return s->ready; }
static bool record_of(const ArenaNetSeat *s, uint64_t *record) { if (s->recorded) *record = s->record; return s->recorded; }

bool arena_link_net_peer_ready(const ArenaNetLink *l, uint64_t *hash) {
	if (pair(l)) return ready_of(&l->from[peer_seat(l)], hash);
	return l->readied && agreed(l, l->ready_hash, hash, ready_of);
}

bool arena_link_net_seat_ready(const ArenaNetLink *l, unsigned seat) {
	return seat < l->seats && (seat == my_seat(l) ? l->readied : l->from[seat].ready);
}

bool arena_link_net_record(ArenaNetLink *l, uint64_t record) {
	uint8_t data[ARENA_HASH_BYTES];
	l->recorded = true;
	l->record = record;
	return arena_wire_hash(data, l->match, ARENA_NET_RECORD, record) && l->out(l->context, data, sizeof data);
}

bool arena_link_net_peer_record(const ArenaNetLink *l, uint64_t *record) {
	if (pair(l)) return record_of(&l->from[peer_seat(l)], record);
	return l->recorded && agreed(l, l->record, record, record_of);
}

void arena_link_net_ended(ArenaNetLink *l) { l->ended = true; }

void arena_link_net_lost(ArenaNetLink *l, const char *why) { breaks(l, why); }

void arena_link_net_hold(ArenaNetLink *l, bool down) { l->held = down; }

/* (the first frame every other seat's game surely had of mine: after the
 * last hash it sent, which it took up only with my keys to that frame) */
static uint32_t surely_had(const ArenaNetLink *l) {
	uint32_t from = l->sent;
	for (unsigned k = 0; k < l->seats; ++k) {
		const ArenaNetSeat *s = &l->from[k];
		if (k == my_seat(l) || (l->gone >> k & 1u)) continue;
		uint32_t had = s->nhashes ? s->hashes[s->nhashes - 1].frame + 1 : l->link.delay;
		if (had < from) from = had;
	}
	/* (a seat that sent no hash for that long: what is kept, its gap asked for if need be) */
	return l->sent - from > ARENA_NET_PEER ? l->sent - ARENA_NET_PEER : from;
}

void arena_link_net_resumed(ArenaNetLink *l) {
	l->held = false;
	uint32_t from = surely_had(l);
	printf("arena: the link back: my keys again from frame %" PRIu32 " (%" PRIu32 " sent)\n", from, l->sent);
	if (!resend(l, from, true)) return;
	for (unsigned k = 0; k < l->seats; ++k)
		if (k != my_seat(l) && !(l->gone >> k & 1u)) ask(l, k, true);
}

void arena_link_net_send_lags(ArenaNetLink *l, const int16_t lags[ONLINE_SEATS], unsigned valid_mask) {
	if (!valid_mask) return;
	uint8_t data[ARENA_HASH_BYTES];
	uint64_t word = (uint64_t)0x8000u << (16u * my_seat(l));
	for (unsigned k = 0; k < l->seats && k < ONLINE_SEATS; ++k) {
		if (k == my_seat(l) || !(valid_mask >> k & 1u)) continue;
		int v = lags[k];
		if (v < -16384) v = -16384;
		if (v > 16383) v = 16383;
		uint16_t lane = (uint16_t)(((uint16_t)(int16_t)v & 0x7FFFu) | 0x8000u);
		word |= (uint64_t)lane << (16u * k);
	}
	if (arena_wire_hash(data, l->match, ARENA_NET_LAG, word)) l->out(l->context, data, sizeof data);
}

bool arena_link_net_seat_lag(const ArenaNetLink *l, unsigned seat, int *lag) {
	if (seat >= l->seats || seat == my_seat(l) || !l->from[seat].seat_lagged[my_seat(l)]) return false;
	*lag = l->from[seat].seat_lag[my_seat(l)];
	return true;
}

void arena_link_net_udp(ArenaNetLink *l, ArenaSend udp, void *context) {
	l->udp = udp;
	l->udp_context = context;
}

bool arena_link_net_take_udp(ArenaNetLink *l, const uint8_t *data, size_t size) {
	unsigned seat, count;
	uint32_t match, frame, lacks[ONLINE_SEATS];
	uint16_t keys[ONLINE_UDP_KEYS_MAX];
	if (!arena_wire_read_udp_keys(data, size, &seat, &match, lacks, &frame, keys, &count) || match != l->match) return false;
	/* (a battle of two's: the peer's alone) */
	if (seat >= l->seats || seat == my_seat(l) || (pair(l) && seat != peer_seat(l))) return false;
	ArenaNetSeat *s = &l->from[seat];
	s->udp_seen = true;
	s->udp_at = l->ticks;
	/* (what of mine it lacks: never back, never past what I sent) */
	uint32_t lack = lacks[my_seat(l)];
	if (lack > s->lacks && lack <= l->sent) s->lacks = lack;
	skip_udp_acked(l);
	take_keys(l, seat, frame, keys, count, true);
	return true;
}

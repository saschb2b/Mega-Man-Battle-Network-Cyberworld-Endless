"""The Arena: Practice NetBattles between two players of a channel.

Each game runs both players' linked BN6 cores itself; the server pairs
the two, chooses which is the cable's first side and the input delay from
their latencies, and relays their loadouts, keys by frame and state hashes
to each other. It never sees a battle: the games compare their hashes.
All NetBattles use the same rules. Both systems must support the Arena.

A Team NetBattle (protocol v12, teams.py) is a relay of these battles: a
challenge between players of two teams is a team challenge, whose Yes
begins the team match there; each of its bouts is a Match here, called by
teams.py, which both its fighters accept (ready, their last screen
closed) before START. A team player's challenge to a lone one, or to his
own partner, is refused with NOTICE notice_team.

Two MegaMen a side (protocol v15, issue #181): a team challenge names its
format (ARENA's last byte, teams.py); side by side, the team match is one
battle of four seats, the teams' captains leading: seat 0 the
challenger's team's lead (the cable's first GBA), 1 the other team's lead
(the second GBA), 2 and 3 their partners. Every seat's game runs the same
pair from the four streams; each sends ARENA accept when ready, and START
goes to all four once all four have, each with its seat and the four
sessions. What a seat sends is relayed to the three others as ARENA_SEAT
(its seat, then the message as sent), and to the stands; a leave, a
decline or a dropped connection of any of the four ends it for all.

A battle through a dropped link (protocol v21, issue #180): a NetBattle
of two under way whose player's link drops without a word is held with
his place (holds.py), not ended: what the other sends meanwhile is lost
with the link, and the games ask each other again for the keys they
miss (ARENA_HASH's frame 0xFFFFFFFC, docs/online/arena/dropped-link.md);
a resume takes the battle back with the place. The place freed ends it;
an end while he is away (the other left, the battle over) is said to him
again on his resume. A team bout and a 2v2 are held too, also before
their START (his accept said on his resume), with the team match
(teams.py); a party's battle is party.py's."""

import math
import time

from . import protocol, websocket

CHALLENGED, WAITING, START, ENDED, SEEN = range(1, 6)
CHALLENGE, ACCEPT, LEAVE, OVER, SHOWN = range(1, 6)
PENDING = 30          # seconds a challenge waits for its answer, from its question shown (v13)
PENDING_UNSEEN = protocol.SPEC["pending_unseen"]   # ... before it is shown (a chat open on the other's screen)
FRAME_MS = 1000 / 60
LOCKSTEP = 1          # frames the linked cores need: one crosses into its next a little before its partner (v8; 3 before)
LEAST = LOCKSTEP      # (2 before issue #167: a tick for a key to be taken, which a rollback window covers as well)
MOST = 30


def delay_for(latency_a, latency_b):
    """Frames of input delay fitted to the pair (issue #128): the lockstep's
    frame, then the longer of the two latencies the games report: each its
    round trip with its jitter, less what its rollback window covers but a
    frame (protocol v8; docs/online/arena/smoothed-delay.md and Rollback).
    A key goes through the server, half a round trip of each game's; the
    games' time sync holds each one's keys' lag at its own round trip, so
    the delay covers the longer of the two, and a game that rolls back W
    frames covers W - 1 of it itself and the tick a key waits to be taken
    (issue #167: before, the server added that tick for every pair, so the
    least was 2 where a window covered the whole trip; a game without a
    window says a frame more for it)."""
    trip = max(latency_a, latency_b)
    return max(LEAST, min(MOST, LOCKSTEP + math.ceil(trip / FRAME_MS)))


def asked_ms(latency, window):
    """What a game's keys may come late by, unseen (v31): its round trip
    with its jitter less what its rollback window covers but a frame, the
    tick a key waits to be taken (a game with no window a frame more for
    it); below 0 where the window covers more than the trip. v8 to v30's
    games said this themselves, clamped at 0, so a window that covered
    more was never known."""
    return latency - (window - 1) * FRAME_MS


def own_delays(latency, window, trips):
    """The delays of a NetBattle (issues #128, #167, #180): the battle's,
    and each player's own, the frames from his keys' sampling to their
    frame. A key goes up half its sender's round trip and down half its
    receiver's, and the games' time sync (v11) holds both lags at that
    trip, so the receiver's need is what he asks (asked_ms) less half his
    own round trip plus half the sender's, the round trips the server
    knows from their PINGs (each game's alone where one is unknown). The
    sender's own delay covers the receiver's need: the lockstep's frame and
    the need in frames, 0 at least where the sender rolls back (his next
    key then guessed through his window: the issue's "each player's own
    delay, down to 0") and 1 where he does not. Before v31 both played
    the larger of the two needs, 1 at least; now each plays his own, and
    the battle's delay, below which every stream's frames are released
    keys (the stands and a resend count from there), is the larger, 1 at
    least. A battle of more than two seats plays the longest need on every
    stream. `latency`, `window` and `trips` by player; returns (delay,
    {player: own delay})."""
    players = list(latency)
    need = {p: asked_ms(latency[p], window.get(p, 1)) for p in players}
    if len(players) != 2:
        delay = delay_for(max(0, max(need.values())), 0)
        return delay, {p: delay for p in players}
    a, b = players
    if trips.get(a) and trips.get(b):
        need = {a: need[a] + (trips[b] - trips[a]) / 2, b: need[b] + (trips[a] - trips[b]) / 2}
    own = {}
    for receiver, sender in ((a, b), (b, a)):
        least = 0 if window.get(sender, 1) >= 1 else 1
        own[sender] = max(least, min(MOST, LOCKSTEP + math.ceil(need[receiver] / FRAME_MS)))
    return max(LEAST, *own.values()), own


class Match:
    def __init__(self, match_id, a, b, latency, team=0, teamed=False, challenger=None, form=0, partners=None, window=1):
        # (a the cable's first side, b the second: the challenger first, but
        # for a rematch, which keeps the last battle's sides, v13)
        self.id, self.a, self.b = match_id, a, b
        # (a 2v2's seats in order, v15: the leads, then side 0's and side 1's partners; a battle of two, its two)
        self.seats = (a, b) + tuple(partners) if partners else (a, b)
        self.form = form        # a team challenge's format (teams.py); a 2v2's bout 1
        self.challenger = challenger or a
        self.latency = {p: 0 for p in self.seats}
        self.latency[self.challenger] = latency
        # (each seat's rollback window, its ARENA's: v31)
        self.window = {p: 1 for p in self.seats}
        self.window[self.challenger] = window
        self.started = False
        self.datagrams = []     # each seat's keys' datagrams taken before START (udp.py)
        self.finished = False   # over, from the cable's first (not a leave)
        self.team = team        # a team match's bout: its id (teams.py), both fighters' accepts before START
        self.teamed = teamed    # a team challenge: its Yes begins a team match, not a battle
        self.ready = set()
        self.seen = bool(team)  # its question shown to the challenged (v13); a bout has none
        self.time = time.monotonic()

    def other(self, player_id):
        """The other GBA's player (a partner's: the other side's lead)"""
        seat = self.seat(player_id)
        return self.seats[(seat & 1) ^ 1] if seat is not None else self.a

    def seat(self, player_id):
        return self.seats.index(player_id) if player_id in self.seats else None

    @property
    def four(self):
        return len(self.seats) == 4


class Arena:
    def __init__(self, server):
        self.server = server
        self.matches = {}
        self.of = {}
        self.next = 1
        # the cable's first of the last battle each pair of players started
        # (v13): a rematch keeps the sides, so that both games go into it
        # from the pair they kept (docs/online/arena/from-square/rematch-in-a-second.md)
        self.sides = {}
        # (v21: an ENDED that found its player's link down, said again on his resume)
        self.missed = {}

    def send(self, player_id, match, stage, side=0, delay=0, own=None):
        player = self.server.players.get(player_id)
        if not player:
            return
        other = self.server.players.get(match.other(player_id))
        identity = other.identity if other else bytes(16)
        seats = match.seats if match.four and stage == START else (0, 0, 0, 0)
        # (START's own delays, v31: the recipient's keys' and the other GBA's player's)
        mine, theirs = (own.get(player_id), own.get(match.other(player_id))) if own else (None, None)
        framed = websocket.frame(protocol.arena_state(stage, match.id, match.other(player_id), identity, side, delay,
                                                      match.form, seats, mine, theirs))
        if player.writer.is_closing():
            # (his link down, his place held: the battle's end kept for his resume, v21)
            if stage == ENDED and self.server.holds.held(player):
                self.missed[player_id] = framed
            return
        player.writer.write(framed)

    def holdable(self, player_id):
        """A battle a dropped link of its player holds rather than ends: a
        NetBattle under way (v21), a team bout or a 2v2 also before its START,
        the team match held with it (teams.py, issue #180). A party's is
        party.py's."""
        match = self.matches.get(self.of.get(player_id, 0))
        return bool(match and (match.started or match.team))

    def dropped(self, player_id, held):
        """`player_id`'s link dropped, his place `held` or not: his battle
        held where it may be, else ended as on any leave."""
        if held and self.holdable(player_id):
            self.server.event("arena_held", id=player_id, match=self.of[player_id])
            return
        self.left(player_id)

    def resumed(self, player):
        """His place taken back: what ended while he was away said again."""
        framed = self.missed.pop(player.id, None)
        if framed and not player.writer.is_closing():
            player.writer.write(framed)

    def end(self, match, told=()):
        if self.matches.pop(match.id, None) is None:
            return
        self.server.stands.end(match)
        for player_id in match.seats:
            self.of.pop(player_id, None)
            if player_id not in told:
                self.send(player_id, match, ENDED)
        if match.team:
            self.server.teams.bout_over(match, match.finished)

    def datagrams(self, match):
        """Each seat's keys' datagrams taken so far, in this battle or before it (udp.py)"""
        players = [self.server.players.get(p) for p in match.seats]
        return [p.udp.datagrams if p and p.udp else 0 for p in players]

    def start(self, match):
        match.started = True
        match.datagrams = self.datagrams(match)
        if not match.team and not match.teamed:
            self.sides[frozenset((match.a, match.b))] = match.a
        # (a battle of two's from its keys' path, each player's own; a 2v2's the longest of its four needs: every stream rides it)
        trips = {p: self.server.players[p].round_trip for p in match.seats if p in self.server.players}
        delay, own = own_delays(match.latency, match.window, trips)
        for seat, player_id in enumerate(match.seats):
            self.send(player_id, match, START, seat, delay, own)
        self.server.event("arena", match=match.id, a=match.a, b=match.b, delay=delay, own_a=own.get(match.a),
                          own_b=own.get(match.b), team=match.team, seats=len(match.seats))
        self.server.daily.count("battles_started")
        self.server.stands.begin(match, delay)
        if match.team:
            self.server.teams.fight(match)

    def bout(self, a, b, team_match, partners=None):
        """A team match's bout (teams.py): a Match its two fighters accept when ready; side by side
        (`partners`, v15) its four seats', all four accepting"""
        match = Match(self.next, a, b, 0, team=team_match.id, form=team_match.form, partners=partners)
        self.next = self.next % 0xffffffff + 1
        self.matches[match.id] = match
        for player_id in match.seats:
            self.of[player_id] = match.id
        return match

    async def handle(self, player, data):
        action, ref, latency, form, window = protocol.read_arena(data)
        # (a party battle of the shared dive's, v19: party.py; a diver's Arena is none other)
        if action in (LEAVE, OVER) and self.server.parties.action(player, action, ref):
            return
        if player.id in self.server.dive.of:
            await self.server.notice(player, protocol.SPEC["notice_dive_in"], "Not on a dive")
            return
        if not self.server.arena_on or (player.no_arena and action in (CHALLENGE, ACCEPT)):
            await self.server.notice(player, 18, "The Arena is unavailable")
            return
        if action == CHALLENGE:
            await self.challenge(player, ref, latency, form, window)
            return
        match = self.matches.get(ref)
        if not match or player.id not in match.seats:
            await self.server.notice(player, 17, "That battle is over")
            return
        if action == SHOWN:
            # (the question on the challenged's screen: his 30 seconds from
            # now, and the challenger told, his wait's strip draining, v13)
            if not match.started and not match.seen and player.id != match.challenger:
                match.seen = True
                match.time = time.monotonic()
                self.send(match.challenger, match, SEEN)
            return
        if action == ACCEPT and match.team and not match.started:
            # (a bout: each fighter ready, the other's START waits for both)
            match.latency[player.id] = latency
            match.window[player.id] = window
            match.ready.add(player.id)
            if len(match.ready) == len(match.seats):
                self.start(match)
        elif action == ACCEPT and player.id != match.challenger and not match.started and match.teamed:
            # (a team challenge taken: the team match begins, teams.py; this Match was only its ask)
            if not self.server.teams.partners_free(match.a, match.b):
                self.end(match)
                return
            self.end(match, told=(match.a, match.b))
            self.server.teams.begin(match.a, match.b, match.form)
        elif action == ACCEPT and player.id != match.challenger and not match.started:
            match.latency[player.id] = latency
            match.window[player.id] = window
            self.start(match)
        else:
            # (OVER is the cable's first's alone, seat 0, whose report decides the battle: the client sends it from there, and
            # another seat's, a partner's or the second GBA's player's, is ignored, the battle going on: issue #181's review)
            if action == OVER and player.id != match.a:
                return
            # (a leave, a decline, or the battle over: everyone told)
            if action == OVER and match.started:
                self.server.daily.count("battles_finished")
                if all(now > before for now, before in zip(self.datagrams(match), match.datagrams)):
                    self.server.daily.count("battles_udp")
                match.finished = True
            self.end(match)

    async def challenge(self, player, target_id, latency, form=0, window=1):
        target = self.server.players.get(target_id)
        if not target or target.id == player.id or target.channel != player.channel:
            await self.server.notice(player, 17, "That Navi is no longer here")
            return
        if not player.links(target):
            await self.server.notice(player, 18, "That Navi cannot enter the Arena")
            return
        teams = self.server.teams
        teamed = teams.challenge(player.id, target.id)
        if player.id in self.of or target.id in self.of or player.id in self.server.trades.of or target.id in self.server.trades.of \
                or self.server.stands.busy(player.id) or self.server.stands.busy(target.id) or self.server.holds.held(target) \
                or teams.busy(player.id) or teams.busy(target.id):
            await self.server.notice(player, 16, "That Navi is busy")
            return
        archive = form == protocol.SPEC["arena_archive"]
        if teamed is None or (teamed and archive):
            await self.server.notice(player, protocol.SPEC["notice_team"], "A Team NetBattle takes two teams")
            return
        if teamed and not teams.partners_free(player.id, target.id):
            await self.server.notice(player, 16, "That Navi is busy")
            return
        # (a rematch keeps the last battle's sides: the challenged the cable's first where he was)
        a, b = player.id, target.id
        if not teamed and self.sides.get(frozenset((a, b))) == b:
            a, b = b, a
        match = Match(self.next, a, b, latency, teamed=teamed, challenger=player.id, form=form if teamed or archive else 0, window=window)
        self.next = self.next % 0xffffffff + 1
        self.matches[match.id] = match
        self.of[player.id] = self.of[target.id] = match.id
        self.send(player.id, match, WAITING)
        self.send(target.id, match, CHALLENGED)

    def relay(self, player, data):
        parties = self.server.parties
        if data and data[0] in (protocol.SPEC["party_damage"], protocol.SPEC["party_hp"]):
            parties.linked(player, data)
            return
        match_id = protocol.arena_relay(data)
        if match_id in parties.battles:
            parties.relay(player, data, match_id)
            return
        match = self.matches.get(match_id)
        if not match or not match.started or player.id not in match.seats:
            return
        if match.four:
            # (a 2v2: to the three others, each told whose seat it is, v15)
            seat = match.seat(player.id)
            framed = websocket.frame(protocol.arena_seat(seat, data))
            others = [p for p in match.seats if p != player.id]
        else:
            framed, others = websocket.frame(data), [match.other(player.id)]
        for other_id in others:
            other = self.server.players.get(other_id)
            if other and not other.writer.is_closing():
                other.writer.write(framed)
        self.server.stands.record(match, player.id, data)

    def seats_of(self, player_id, battle_id):
        """The seats of battle `battle_id` that `player_id`'s keys go to over
        UDP (udp.py, v32), his among them, in seat order; None where he
        plays no such battle under way. A party's: its party seats here,
        another's None."""
        battle = self.server.parties.battles.get(battle_id)
        if battle:
            if player_id in battle.gone or battle.forms.get(player_id) != protocol.SPEC["arena_party"]:
                return None
            return battle.udp_seats
        match = self.matches.get(battle_id)
        if not match or not match.started or player_id not in match.seats:
            return None
        return match.seats

    def left(self, player_id):
        match = self.matches.get(self.of.get(player_id, 0))
        if match:
            self.end(match, told=(player_id,))
        for pair in [pair for pair in self.sides if player_id in pair]:
            del self.sides[pair]

    def expire(self, now):
        for match in list(self.matches.values()):
            if not match.started and now - match.time > (PENDING if match.seen else PENDING_UNSEEN):
                self.end(match)

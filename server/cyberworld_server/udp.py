"""The Arena's keys over UDP (issue #180, protocol v32).

A NetBattle's keys go through the server over the game's WebSocket, and
over TCP a lost packet holds back every key behind it until it is sent
again. Beside it each game now sends every frame's keys in a datagram as
well, with every key the others have not yet said they have (each
datagram carries which of theirs its sender lacks), and the server relays
it at once to the battle's other seats' datagram addresses. Whichever
comes first is taken; the WebSocket's copy is the fallback, the stands'
source and every other message's road, unchanged. Server-relayed only:
no game learns another's address.

Each session's UDP_OFFER (after its WELCOME) gives it this port and a key
of its own; every datagram either way ends with BLAKE2b's keyed hash of
what it says (16 bytes), under the key of the session that sends it or
that it is for, and carries a sequence number that only grows, so a
datagram from anyone without the key, or one sent again, is dropped
without an answer. A HELLO binds the session to the address it came
from (and again from a new one: a router's mapping renewed), answered
with a HELLO; a datagram for another address is never sent.

Datagrams (big-endian; shared/online/README.md, Keys over UDP):
  game -> server: u8 kind, u32 session, u32 sequence, body, 16-byte hash
  server -> game: u8 kind, u32 sequence, body, 16-byte hash
  kind 1 HELLO: no body; kind 2 KEYS: game's body u32 battle, 4 x u32 the
  first frame of each seat's keys it lacks (its own 0), u32 first frame,
  u8 count (1..udp_keys_max), count x u16 keys; the server's the same
  after a u8, the sending seat."""

import asyncio
import hashlib
import hmac
import os
import struct
import time

from . import protocol

SPEC = protocol.SPEC
HEAD_IN = struct.Struct("!BII")        # kind, session, sequence
HEAD_OUT = struct.Struct("!BI")        # kind, sequence
KEYS = struct.Struct("!I4IIB")         # battle, the four seats' firsts lacked, first frame, count
MAC = 16
HELLO, KEYS_KIND = 1, 2
RATE, BURST = 150.0, 60.0              # datagrams a second a session, and the bucket's depth (keys come 60 a second)
REPLAY_WINDOW = 64                     # sliding window for out-of-order UDP delivery (RFC 4303)
REPLAY_MASK = (1 << REPLAY_WINDOW) - 1


def seq_fresh(udp, sequence):
    """Whether `sequence` is accepted by the 64-packet sliding replay window."""
    if sequence <= 0:
        return False
    if sequence > udp.seen:
        return True
    diff = udp.seen - sequence
    return diff < REPLAY_WINDOW and not (udp.window & (1 << diff))


def seq_accept(udp, sequence):
    """Record a fresh `sequence` in the sliding replay window."""
    if sequence > udp.seen:
        shift = sequence - udp.seen
        udp.window = ((udp.window << shift) | 1) & REPLAY_MASK if shift < REPLAY_WINDOW else 1
        udp.seen = sequence
    else:
        udp.window |= 1 << (udp.seen - sequence)


def mac(key, data):
    return hashlib.blake2b(data, digest_size=MAC, key=key).digest()


def offer(port, key):
    """UDP_OFFER (v32): the port to send datagrams to and the session's key"""
    return struct.pack("!BH16s", SPEC["udp_offer"], port, key)


class Session:
    """A player's datagram side: his key, the address his last HELLO came
    from, the sequences seen and sent, his rate's bucket"""

    def __init__(self, key=None):
        self.key = key or os.urandom(16)
        self.address = None
        self.seen = 0          # his highest sequence taken
        self.window = 0        # 64-bit sliding replay window ending at seen
        self.sent = 0          # mine to him
        self.tokens, self.time = BURST, time.monotonic()
        self.datagrams = 0     # his keys' datagrams taken, for the event log


class Udp(asyncio.DatagramProtocol):
    def __init__(self, server):
        self.server = server
        self.transport = None
        self.port = 0

    async def start(self, host, port):
        loop = asyncio.get_running_loop()
        self.transport, _ = await loop.create_datagram_endpoint(lambda: self, local_addr=(host or "0.0.0.0", port))
        self.port = self.transport.get_extra_info("sockname")[1]
        return self.port

    def close(self):
        if self.transport:
            self.transport.close()

    def session(self, player):
        if player.udp is None:
            player.udp = Session()
        return player.udp

    def datagram_received(self, data, address):
        if len(data) < HEAD_IN.size + MAC:
            return
        kind, session_id, sequence = HEAD_IN.unpack_from(data)
        player = self.server.players.get(session_id)
        udp = player.udp if player else None
        if udp is None or not hmac.compare_digest(mac(udp.key, data[:-MAC]), data[-MAC:]) or not seq_fresh(udp, sequence):
            return
        now = time.monotonic()
        udp.tokens = min(BURST, udp.tokens + (now - udp.time) * RATE)
        udp.time = now
        if udp.tokens < 1:
            return
        udp.tokens -= 1
        seq_accept(udp, sequence)
        body = data[HEAD_IN.size:-MAC]
        if kind == HELLO and not body:
            if udp.address != address:
                self.server.event("udp", id=player.id, again=udp.address is not None)
            udp.address = address
            self.send(udp, HELLO, b"")
        elif kind == KEYS_KIND and udp.address == address:
            self.keys(player, body)

    def keys(self, player, body):
        """A seat's keys, to the battle's other seats that have an address"""
        if len(body) < KEYS.size:
            return
        battle_id, *_, count = KEYS.unpack_from(body)
        if not 1 <= count <= SPEC["udp_keys_max"] or len(body) != KEYS.size + 2 * count:
            return
        seats = self.server.arena.seats_of(player.id, battle_id)
        if not seats:
            return
        player.udp.datagrams += 1
        relayed = bytes((seats.index(player.id),)) + body
        for other_id in seats:
            other = self.server.players.get(other_id)
            if other_id != player.id and other and other.udp and other.udp.address:
                self.send(other.udp, KEYS_KIND, relayed)

    def send(self, udp, kind, body):
        udp.sent += 1
        head = HEAD_OUT.pack(kind, udp.sent) + body
        self.transport.sendto(head + mac(udp.key, head), udp.address)

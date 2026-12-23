"""The Arena's keys over UDP (protocol v32, issue #180): a NetBattle's
keys relayed between the two games' datagram addresses, beside the
WebSocket; anything without the session's key, sent again or for no
battle under way dropped without an answer. No ROM needed."""

import asyncio
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "server"))
sys.path.insert(0, str(Path(__file__).resolve().parent))

from cyberworld_server import protocol, udp
from cyberworld_server.app import Server
from test_server import Client

SPEC = protocol.SPEC


class Datagrams(asyncio.DatagramProtocol):
    def __init__(self):
        self.received = asyncio.Queue()

    def datagram_received(self, data, address):
        self.received.put_nowait(data)


class Game:
    """A game's datagram side: its session, key and sequence"""

    def __init__(self, session, port, key):
        self.session, self.port, self.key, self.sequence = session, port, key, 0
        self.transport = self.inbox = None

    async def open(self):
        loop = asyncio.get_running_loop()
        self.transport, self.inbox = await loop.create_datagram_endpoint(Datagrams, remote_addr=("127.0.0.1", self.port))

    def datagram(self, kind, body=b"", key=None, sequence=None):
        self.sequence = self.sequence + 1 if sequence is None else sequence
        head = udp.HEAD_IN.pack(kind, self.session, self.sequence) + body
        return head + udp.mac(key or self.key, head)

    def send(self, kind, body=b"", **kw):
        self.transport.sendto(self.datagram(kind, body, **kw))

    async def take(self, timeout=1.0):
        data = await asyncio.wait_for(self.inbox.received.get(), timeout)
        assert udp.mac(self.key, data[:-udp.MAC]) == data[-udp.MAC:], "the server's hash"
        return data[0], struct.unpack("!I", data[1:5])[0], data[5:-udp.MAC]

    async def nothing(self, seconds=0.2):
        with self.assert_raises_timeout():
            await asyncio.wait_for(self.inbox.received.get(), seconds)

    class assert_raises_timeout:
        def __enter__(self):
            return self

        def __exit__(self, kind, value, trace):
            assert kind is asyncio.TimeoutError or kind is TimeoutError, f"a datagram came: {kind}"
            return True

    async def hello(self):
        self.send(udp.HELLO)
        kind, _, body = await self.take()
        assert (kind, body) == (udp.HELLO, b"")


def keys(battle, first, values, lacked=(0, 0, 0, 0)):
    return udp.KEYS.pack(battle, *lacked, first, len(values)) + struct.pack(f"!{len(values)}H", *values)


class UdpTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.server = Server(seed=7, capacity=8, player_cap=16, state_dir=self.dir.name, arena=True)
        self.port = await self.server.start("127.0.0.1", 0)
        self.clients, self.games = [], []

    async def asyncTearDown(self):
        for game in self.games:
            game.transport.close()
        for client in self.clients:
            await client.close()
        await self.server.close()
        self.dir.cleanup()

    async def connect(self, name):
        client = Client()
        self.clients.append(client)
        welcome = await client.open(self.port, name, key=name.encode().ljust(16, b"."))
        session = struct.unpack("!I", welcome[5:9])[0]
        data = await client.message(SPEC["udp_offer"])
        self.assertEqual(len(data), SPEC["udp_offer_bytes"])
        _, port, key = struct.unpack("!BH16s", data)
        game = Game(session, port, key)
        await game.open()
        self.games.append(game)
        return client, session, game

    async def battle(self):
        """Alpha challenges Beta, Beta takes it: both at START, both HELLOed"""
        a, a_id, ga = await self.connect("Alpha")
        b, b_id, gb = await self.connect("Beta")
        await a.send(protocol.ARENA.pack(SPEC["arena"], 1, b_id, 0, 0, 7))
        match = protocol.ARENA_STATE.unpack(await a.message(SPEC["arena_state"]))[2]
        await b.message(SPEC["arena_state"])
        await b.send(protocol.ARENA.pack(SPEC["arena"], 2, match, 0, 0, 7))
        self.assertEqual(protocol.ARENA_STATE.unpack(await a.message(SPEC["arena_state"]))[1], 3)
        self.assertEqual(protocol.ARENA_STATE.unpack(await b.message(SPEC["arena_state"]))[1], 3)
        await ga.hello()
        await gb.hello()
        return (a, ga), (b, gb), match

    async def test_keys_relayed_to_the_other_seat(self):
        (_, ga), (_, gb), match = await self.battle()
        ga.send(udp.KEYS_KIND, keys(match, 10, [1, 2, 3], lacked=(0, 4, 0, 0)))
        kind, sequence, body = await gb.take()
        self.assertEqual((kind, sequence), (udp.KEYS_KIND, 2))   # (the server's second to him: his HELLO's answer the first)
        seat, battle, *lacked, first, count = struct.unpack_from("!BI4IIB", body)
        self.assertEqual((seat, battle, lacked, first, count), (0, match, [0, 4, 0, 0], 10, 3))
        self.assertEqual(struct.unpack_from("!3H", body, 1 + udp.KEYS.size), (1, 2, 3))
        # (and back, seat 1's)
        gb.send(udp.KEYS_KIND, keys(match, 4, [9]))
        _, _, body = await ga.take()
        self.assertEqual(body[0], 1)
        await ga.nothing()

    async def test_without_the_key_again_or_elsewhere_dropped(self):
        (_, ga), (_, gb), match = await self.battle()
        # (another key: no answer, nothing relayed)
        ga.send(udp.KEYS_KIND, keys(match, 10, [1]), key=bytes(16))
        await gb.nothing()
        # (a sequence already taken: a datagram sent again)
        ga.send(udp.KEYS_KIND, keys(match, 10, [1]), sequence=1)
        await gb.nothing()
        # (no battle of his, or one past the most keys)
        ga.send(udp.KEYS_KIND, keys(match + 1, 10, [1]))
        ga.send(udp.KEYS_KIND, keys(match, 10, [1] * (SPEC["udp_keys_max"] + 1)))
        await gb.nothing()
        # (a HELLO without the key binds nothing: his keys still come to the address he said)
        stranger = Game(gb.session, gb.port, bytes(16))
        await stranger.open()
        self.games.append(stranger)
        stranger.send(udp.HELLO, sequence=99)
        await stranger.nothing()
        ga.send(udp.KEYS_KIND, keys(match, 11, [5]))
        self.assertEqual((await gb.take())[0], udp.KEYS_KIND)

    async def test_out_of_order_accepted_within_replay_window(self):
        (_, ga), (_, gb), match = await self.battle()
        # Out-of-order delivery (seq 5 before seq 3 and seq 4) must be accepted,
        # while duplicates and sequences older than the 64-packet window are dropped.
        ga.send(udp.KEYS_KIND, keys(match, 15, [5]), sequence=5)
        self.assertEqual((await gb.take())[0], udp.KEYS_KIND)
        ga.send(udp.KEYS_KIND, keys(match, 13, [3]), sequence=3)
        self.assertEqual((await gb.take())[0], udp.KEYS_KIND)
        ga.send(udp.KEYS_KIND, keys(match, 14, [4]), sequence=4)
        self.assertEqual((await gb.take())[0], udp.KEYS_KIND)
        # Replaying seq 4 is rejected.
        ga.send(udp.KEYS_KIND, keys(match, 14, [4]), sequence=4)
        await gb.nothing()
        # Advancing past the 64-packet window rejects ancient seq 2.
        ga.send(udp.KEYS_KIND, keys(match, 80, [80]), sequence=70)
        self.assertEqual((await gb.take())[0], udp.KEYS_KIND)
        ga.send(udp.KEYS_KIND, keys(match, 12, [2]), sequence=2)
        await gb.nothing()

    async def test_whether_datagrams_come_through_is_told(self):
        """A closed UDP port shows in /health and in the day's totals: the players bound, and the battles both sides'
        keys came as datagrams in, not those where one's came over the WebSocket alone"""
        a, a_id, ga = await self.connect("Alpha")
        self.assertEqual((self.server.health()["players"], self.server.health()["udp"]), (1, 0))
        await ga.hello()
        self.assertEqual(self.server.health()["udp"], 1)
        b, b_id, gb = await self.connect("Beta")
        await gb.hello()
        for both in (False, True):
            await a.send(protocol.ARENA.pack(SPEC["arena"], 1, b_id, 0, 0, 7))
            match = protocol.ARENA_STATE.unpack(await a.message(SPEC["arena_state"]))[2]
            await b.message(SPEC["arena_state"])
            await b.send(protocol.ARENA.pack(SPEC["arena"], 2, match, 0, 0, 7))
            await a.message(SPEC["arena_state"])
            await b.message(SPEC["arena_state"])
            ga.send(udp.KEYS_KIND, keys(match, 4, [1]))
            await gb.take()
            if both:
                gb.send(udp.KEYS_KIND, keys(match, 4, [2]))
                await ga.take()
            await a.send(protocol.ARENA.pack(SPEC["arena"], 4, match, 0, 0, 7))
            await a.message(SPEC["arena_state"])
            await b.message(SPEC["arena_state"])
            today = self.server.daily.snapshot()
            self.assertEqual((today["battles_finished"], today["battles_udp"]), (2, 1) if both else (1, 0))

    async def test_no_battle_nothing_relayed(self):
        a, a_id, ga = await self.connect("Alpha")
        b, b_id, gb = await self.connect("Beta")
        await ga.hello()
        await gb.hello()
        ga.send(udp.KEYS_KIND, keys(1, 10, [1]))
        await gb.nothing()

    async def test_through_a_dropped_link(self):
        """Beta's WebSocket drops mid-battle: the battle held (v21), his keys still relayed both ways over UDP, and
        his resume's OFFER the same key"""
        (_, ga), (b, gb), match = await self.battle()
        key = gb.key
        await b.drop()
        await asyncio.sleep(0.1)
        gb.send(udp.KEYS_KIND, keys(match, 30, [7]))
        self.assertEqual((await ga.take())[0], udp.KEYS_KIND)
        ga.send(udp.KEYS_KIND, keys(match, 30, [8]))
        self.assertEqual((await gb.take())[0], udp.KEYS_KIND)
        again = Client()
        self.clients.append(again)
        await again.open(self.port, "Beta", key=b"Beta".ljust(16, b"."), resume=True)
        _, _, resumed = struct.unpack("!BH16s", await again.message(SPEC["udp_offer"]))
        self.assertEqual(resumed, key)


if __name__ == "__main__":
    unittest.main()

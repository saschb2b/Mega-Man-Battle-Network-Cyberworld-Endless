"""The relay a bad link is tested through (tools/link_relay.py): between a
game and a server its WebSocket and its datagrams both pass, as late, as
unevenly and with the losses asked for. No ROM needed."""

import asyncio
import contextlib
import io
import struct
import sys
import tempfile
import time
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "server"))
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(Path(__file__).resolve().parent))

import link_relay
from cyberworld_server import protocol, udp
from cyberworld_server.app import Server
from test_server import Client
from test_udp import Game

SPEC = protocol.SPEC


class RelayTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.server = Server(seed=7, capacity=8, player_cap=16, state_dir=self.dir.name, arena=True)
        self.port = await self.server.start("127.0.0.1", 0)
        self.relay = self.client = self.game = None

    async def asyncTearDown(self):
        if self.game:
            self.game.transport.close()
        if self.client:
            await self.client.close()
        if self.relay:
            await self.relay.close()
        await self.server.close()
        self.dir.cleanup()

    async def through(self, **network):
        """A client through a relay of that network: its game's datagram side, by the port the relay offers"""
        self.relay = link_relay.Relay(("127.0.0.1", self.port), link_relay.Network(seed=1, **network))
        with contextlib.redirect_stdout(io.StringIO()):
            port = await self.relay.start(0)
            self.client = Client()
            welcome = await self.client.open(port, "Alpha")
            _, offered, key = struct.unpack("!BH16s", await self.client.message(SPEC["udp_offer"]))
        self.assertEqual(offered, self.relay.udp.own_port)
        self.assertNotEqual(offered, self.server.udp.port)
        self.game = Game(struct.unpack("!I", welcome[5:9])[0], offered, key)
        await self.game.open()

    async def test_datagrams_pass_by_the_relay_as_late_as_asked(self):
        await self.through(way=0.04)
        t = time.monotonic()
        await self.game.hello()
        self.assertGreater(time.monotonic() - t, 0.078)      # there and back
        self.assertEqual(self.server.health()["udp"], 1)
        t = time.monotonic()
        await self.client.send(struct.pack("!BI", SPEC["ping"], 7))
        await self.client.message(SPEC["pong"])
        self.assertGreater(time.monotonic() - t, 0.078)

    async def test_a_cut_holds_the_socket_and_loses_the_datagrams(self):
        await self.through()
        await self.game.hello()
        self.relay.held_until = time.monotonic() + 0.4
        self.game.send(udp.HELLO)
        await self.client.send(struct.pack("!BI", SPEC["ping"], 7))
        t = time.monotonic()
        await self.client.message(SPEC["pong"])
        self.assertGreater(time.monotonic() - t, 0.3)
        await self.game.nothing()
        await self.game.hello()

    async def test_no_datagram_where_none_may_pass(self):
        await self.through(udp=False)
        self.game.send(udp.HELLO)
        await self.game.nothing()
        self.assertEqual((self.server.health()["udp"], self.relay.udp.lost), (0, 1))

    def test_a_network_keeps_its_figures(self):
        network = link_relay.Network(way=0.03, noise=0.002, every=1.0, block=0.05, loss=0.02, seed=5)
        start, trips, lost = time.monotonic(), [], 0
        for i in range(60 * 600):       # ten minutes of a game's keys
            now = start + i / 60
            trips.append(network.arrives(now) - now)
            lost += network.lost()
        usual = sorted(trips)[len(trips) // 2]
        self.assertTrue(0.03 <= min(trips) and usual < 0.033 and max(trips) < 0.03 + 0.05 + link_relay.BLOCK_MOST)
        stood = sum(trip > 0.03 + 0.016 for trip in trips) / len(trips)
        self.assertTrue(0.01 < stood < 0.08, stood)          # (some 5% of the time, less its shortest)
        self.assertTrue(0.015 < lost / len(trips) < 0.025)


if __name__ == "__main__":
    unittest.main()

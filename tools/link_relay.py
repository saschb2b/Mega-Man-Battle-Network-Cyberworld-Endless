#!/usr/bin/env python3
"""A relay between a game and a local Net Square server that can drop the
link on cue (issue #153, docs/online/square/dropped-link.md) and stand in
for a distance and a bad network (docs/online/arena/late-keys.md): for
testing without a real one, and never against the official server.

  tools/link_relay.py --listen 8931 --to 127.0.0.1:8930 --control 8932
  tools/link_relay.py ... --way 58 --noise 8 --every 1.5 --block 80 --loss 2

The game's network.ini (or --dev online=ws://127.0.0.1:8931/presence) names
the relay. It takes the WebSocket's bytes and a NetBattle's datagrams (the
server's UDP_OFFER is given the relay's own port). A network of its own:

  --way MS        each way takes this long: half of the round trip
  --noise MS      ... and about so much longer, each message its own
  --every S       once in about so many seconds nothing passes, as on a Wi-Fi,
  --block MS      ... for about so long (400 ms at most)
  --loss PERCENT  a packet is lost now and then: over the WebSocket it is
                  sent again and all behind it waits, a datagram is gone
  --no-udp        no datagram passes: a closed port
  --seed N        the same network again

Commands, a line each, on the control port (`echo "cut 5" | nc 127.0.0.1
8932`):

  cut N     every byte held, both ways, for N seconds, then let through in
            order (a stall: the sockets stay open, as a Wi-Fi gap leaves
            them), the datagrams lost; a connection made meanwhile hangs too
  close N   every connection closed now, and new ones refused for N
            seconds (a dropped link: the far side sees it at once)
  status    the connections and what is in force

Each event is printed with the time, so a test's log says when the link
went and came back.
"""
import argparse
import asyncio
import json
from pathlib import Path
import random
import struct
import time

SPEC = json.loads((Path(__file__).resolve().parents[1] / "shared/online/protocol.json").read_text(encoding="utf-8"))
OFFER = bytes((0x82, SPEC["udp_offer_bytes"], SPEC["udp_offer"]))   # the frame's head, then the port
RESEND = 0.05          # a lost packet on the WebSocket: a round trip and the three frames that show it missing (test_arena_pace.c's)
BLOCK_MOST = 0.4


def log(*words):
    print(time.strftime("%H:%M:%S"), *words, flush=True)


class Network:
    """The way between the game and the server, both directions: when what leaves now arrives (seconds)"""

    def __init__(self, way=0.0, noise=0.0, every=0.0, block=0.0, loss=0.0, udp=True, seed=None):
        self.way, self.noise, self.every, self.block, self.loss, self.udp = way, noise, every, block, loss, udp
        self.random = random.Random(seed)
        self.stands = self.passes = time.monotonic()   # nothing passes from the one to the other

    def about(self, mean):
        return self.random.expovariate(1 / mean) if mean > 0 else 0.0

    def lost(self):
        return self.random.random() < self.loss

    def arrives(self, now):
        at = now + self.way + self.about(self.noise)
        if self.every <= 0:
            return at
        while now > self.passes:
            self.stands = self.passes + self.about(self.every)
            self.passes = self.stands + min(self.about(self.block), BLOCK_MOST)
        return at + self.passes - now if now >= self.stands else at


class Relay:
    def __init__(self, target, network=None):
        self.target, self.network = target, network or Network()
        self.held_until = self.refused_until = 0.0
        self.links = set()
        self.udp = Datagrams(self)
        self.server = self.panel = None

    async def start(self, listen, control=None):
        loop = asyncio.get_running_loop()
        await loop.create_datagram_endpoint(lambda: self.udp, local_addr=("127.0.0.1", 0))
        self.server = await asyncio.start_server(self.link, "127.0.0.1", listen)
        if control is not None:
            self.panel = await asyncio.start_server(self.control, "127.0.0.1", control)
        return self.server.sockets[0].getsockname()[1]

    async def close(self):
        self.drop()
        self.udp.close()
        for server in (self.server, self.panel):
            if server:
                server.close()

    def drop(self):
        for pair in list(self.links):
            for side in pair:
                side.close()

    def offered(self, data):
        """The server's UDP_OFFER with the relay's port in it: the datagrams pass here too"""
        at = data.find(OFFER)
        if at < 0 or at + len(OFFER) + 2 > len(data):
            return data, False
        port = struct.unpack_from("!H", data, at + len(OFFER))[0]
        self.udp.port = port
        log(f"datagrams for {port} by {self.udp.own_port}" if self.network.udp else "no datagram passes")
        return data[:at + len(OFFER)] + struct.pack("!H", self.udp.own_port) + data[at + len(OFFER) + 2:], True

    async def pump(self, reader, writer, offers):
        post, last, network = asyncio.Queue(), 0.0, self.network

        async def deliver():
            while (item := await post.get()) is not None:
                at, data = item
                await asyncio.sleep(max(0.0, at - time.monotonic()))
                # (a cut in force: the bytes wait, in order, until it ends)
                while time.monotonic() < self.held_until:
                    await asyncio.sleep(0.05)
                writer.write(data)
                await writer.drain()

        task = asyncio.create_task(deliver())
        try:
            while data := await reader.read(65536):
                if offers:
                    data, done = self.offered(data)
                    offers = not done
                at = network.arrives(time.monotonic())
                while network.lost():
                    at += 2 * network.way + RESEND
                last = max(at, last)   # (in the order it was sent: what comes behind a late one waits for it)
                post.put_nowait((last, data))
            post.put_nowait(None)
            await task
        except (ConnectionError, asyncio.CancelledError):
            pass
        finally:
            task.cancel()
            writer.close()

    async def link(self, client_reader, client_writer):
        if time.monotonic() < self.refused_until:
            log("refused a connection (the link is down)")
            client_writer.close()
            return
        try:
            server_reader, server_writer = await asyncio.open_connection(*self.target)
        except OSError as exc:
            log("the server did not answer:", exc)
            client_writer.close()
            return
        pair = (client_writer, server_writer)
        self.links.add(pair)
        log(f"link open ({len(self.links)} up)")
        try:
            await asyncio.gather(self.pump(client_reader, server_writer, False), self.pump(server_reader, client_writer, True))
        finally:
            self.links.discard(pair)
            log(f"link closed ({len(self.links)} up)")

    async def control(self, reader, writer):
        line = (await reader.readline()).decode().split()
        now = time.monotonic()
        if line[:1] == ["cut"] and len(line) == 2:
            self.held_until = now + float(line[1])
            log(f"cut: everything held for {line[1]} s")
            answer = "held"
        elif line[:1] == ["close"] and len(line) == 2:
            self.refused_until = now + float(line[1])
            self.drop()
            log(f"close: every link closed, new ones refused for {line[1]} s")
            answer = "closed"
        else:
            answer = (f"links {len(self.links)}, held {max(0, self.held_until - now):.1f} s, "
                      f"refused {max(0, self.refused_until - now):.1f} s, datagrams {self.udp.passed} passed {self.udp.lost} lost")
        writer.write((answer + "\n").encode())
        await writer.drain()
        writer.close()


class Datagrams(asyncio.DatagramProtocol):
    """The games' datagrams: a socket to the server for each address one comes from, so the answers find back"""

    def __init__(self, relay):
        self.relay, self.port, self.up = relay, 0, {}
        self.passed = self.lost = 0
        self.transport = None

    def connection_made(self, transport):
        self.transport = transport

    @property
    def own_port(self):
        return self.transport.get_extra_info("sockname")[1]

    def close(self):
        for transport in [self.transport, *self.up.values()]:
            if transport:
                transport.close()

    def send(self, transport, data, address=None):
        now, network = time.monotonic(), self.relay.network
        if not network.udp or now < self.relay.held_until or now < self.relay.refused_until or network.lost():
            self.lost += 1
            return
        self.passed += 1
        asyncio.get_running_loop().call_later(max(0.0, network.arrives(now) - now), self.deliver, transport, data, address)

    @staticmethod
    def deliver(transport, data, address):
        if not transport.is_closing():
            transport.sendto(data, address)

    def datagram_received(self, data, address):
        if address in self.up:
            if self.up[address]:
                self.send(self.up[address], data)
        elif self.port:
            self.up[address] = None   # (its socket on the way: what comes until then is lost, as a datagram may be)
            asyncio.ensure_future(self.connect(address, data))

    async def connect(self, address, first):
        class Answers(asyncio.DatagramProtocol):
            def datagram_received(_, data, _address):
                self.send(self.transport, data, address)

        loop = asyncio.get_running_loop()
        self.up[address], _ = await loop.create_datagram_endpoint(Answers, remote_addr=(self.relay.target[0], self.port))
        self.send(self.up[address], first)


async def main(args):
    host, port = args.to.rsplit(":", 1)
    network = Network(args.way / 1000, args.noise / 1000, args.every, args.block / 1000, args.loss / 100, not args.no_udp, args.seed)
    relay = Relay((host, int(port)), network)
    await relay.start(args.listen, args.control)
    log(f"relaying 127.0.0.1:{args.listen} to {args.to}, control on {args.control}")
    await asyncio.gather(relay.server.serve_forever(), relay.panel.serve_forever())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--listen", type=int, required=True, help="the port the game connects to")
    parser.add_argument("--to", required=True, help="the server's HOST:PORT (a local one)")
    parser.add_argument("--control", type=int, required=True, help="the port that takes cut and close")
    parser.add_argument("--way", type=float, default=0, metavar="MS", help="what each way takes")
    parser.add_argument("--noise", type=float, default=0, metavar="MS", help="... and about so much longer, each message its own")
    parser.add_argument("--every", type=float, default=0, metavar="S", help="nothing passes once in about so many seconds")
    parser.add_argument("--block", type=float, default=0, metavar="MS", help="... for about so long")
    parser.add_argument("--loss", type=float, default=0, metavar="PERCENT", help="packets lost")
    parser.add_argument("--no-udp", action="store_true", help="no datagram passes")
    parser.add_argument("--seed", type=int, help="the same network again")
    args = parser.parse_args()
    if not args.to.startswith(("127.", "localhost")):
        parser.error("the relay is for a local server only")
    asyncio.run(main(args))

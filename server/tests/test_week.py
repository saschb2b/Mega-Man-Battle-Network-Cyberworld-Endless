"""The week's net over real sockets (issue #127); no ROM needed."""

import asyncio
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "server"))
sys.path.insert(0, str(Path(__file__).resolve().parent))

from cyberworld_server import admin, protocol, week
from cyberworld_server.app import Server
from test_server import Client

SPEC = protocol.SPEC
MONDAY = week.week_start(2963)          # a Monday 00:00 UTC (19 October 2026)


def board(data):
    """A WEEK_BOARD as (week, place, mine, top, last), each entry (name, depth, act, won, minutes)."""
    _, number, count, past, place = week.BOARD_HEAD.unpack_from(data)
    size = week.ENTRY.size
    assert len(data) == week.BOARD_HEAD.size + size * (1 + count + past)
    entries = [week.ENTRY.unpack_from(data, week.BOARD_HEAD.size + k * size) for k in range(1 + count + past)]
    entries = [(name.rstrip(b"\0").decode(), *rest) for name, *rest in entries]
    return number, place, entries[0], entries[1:1 + count], entries[1 + count:]


async def page(port, path):
    """An HTTP GET of the server's: its status line and its body as sent."""
    reader, writer = await asyncio.open_connection("127.0.0.1", port)
    writer.write(f"GET {path} HTTP/1.1\r\nHost: localhost\r\n\r\n".encode())
    await writer.drain()
    response = await reader.read()
    writer.close()
    head, body = response.split(b"\r\n\r\n", 1)
    return head.split(b"\r\n")[0].decode(), body


class WeekTests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.now = MONDAY + 3600
        await self.start()
        self.clients = []

    async def start(self):
        # (the test's clock from the start: weeks.jsonl is pruned to its weeks as it is read)
        self.server = Server(seed=7, capacity=8, player_cap=16, state_dir=self.dir.name, clock=lambda: self.now)
        self.port = await self.server.start("127.0.0.1", 0)

    async def asyncTearDown(self):
        for client in self.clients:
            await client.close()
        await self.server.close()
        self.dir.cleanup()

    async def connect(self, name, full=True, **identity):
        """A game: with the full set (BN6's, BN5's and BN4's ROMs), or BN6's alone; `identity` what else its HELLO says."""
        client = Client()
        self.clients.append(client)
        welcome = await client.open(self.port, name, key=name.encode().ljust(16, b"k"), bn5=full, **identity)
        seed, number = struct.unpack("!IH", welcome[32:38])
        return client, seed, number

    async def board(self, client):
        return board(await client.message(SPEC["week_board"]))

    async def notice(self, client):
        return struct.unpack("!H", (await client.message(SPEC["notice"]))[1:3])[0]

    async def test_welcome_names_the_week_and_its_own_seed(self):
        a, seed, number = await self.connect("Alpha")
        self.assertEqual(number, 2963)
        self.assertEqual(seed, self.server.weeks.seed(2963))
        self.assertNotEqual(seed, self.server.weeks.seed(2962))
        self.assertEqual(week.week_of(MONDAY - 1), 2962)
        self.assertEqual(week.week_of(MONDAY + 7 * 86400 - 1), 2963)
        # (another server's secret, another week's net)
        with tempfile.TemporaryDirectory() as other:
            self.assertNotEqual(Server(state_dir=other).weeks.seed(2963), seed)
            self.assertEqual(Server(state_dir=other, week_seed=0x6CA7F95B).weeks.seed(2963), 0x6CA7F95B)
            self.assertEqual(Server(state_dir=other, week_seed=0x6CA7F95B).weeks.seed(2964), 0x6CA7F95B)
        with self.assertRaises(ValueError):
            Server(week_seed=-1)
        number, place, mine, top, last = await self.board(a)
        self.assertEqual((number, place, mine[1], top, last), (2963, 0, 0, [], []))

    async def test_the_best_dive_a_week_is_kept_and_shown(self):
        a, seed, number = await self.connect("Alpha")
        b, _, _ = await self.connect("Beta")
        await self.board(a)
        await self.board(b)
        await a.send(week.post(number, seed, 5, 2, False, 40, 0x1234))
        number_seen, place, mine, top, _ = await self.board(a)
        self.assertEqual((place, mine), (1, ("Alpha", 5, 2, 0, 40)))
        self.assertEqual((await self.board(b))[3], [("Alpha", 5, 2, 0, 40)])
        # (a shallower dive keeps the best; a win on the last layer beats it)
        await a.send(week.post(number, seed, 3, 1, False, 20, 0x1234))
        self.assertEqual((await self.board(a))[2][1], 5)
        await b.send(week.post(number, seed, 10, 4, True, 70, 0x99))
        _, place, mine, top, _ = await self.board(b)
        self.assertEqual((place, [e[0] for e in top]), (1, ["Beta", "Alpha"]))
        self.assertEqual(top[0], ("Beta", 10, 4, 1, 70))
        await asyncio.gather(*self.server.writes)
        kept = [json.loads(line) for line in (Path(self.dir.name) / "weeks.jsonl").read_text().splitlines()]
        self.assertEqual([(e["name"], e["depth"]) for e in kept], [("Alpha", 5), ("Beta", 10)])
        # (kept across a restart, and shown as last week's once the week turns)
        await self.server.close()
        for client in self.clients:
            await client.close()
        self.clients = []
        self.now += 7 * 86400
        await self.start()
        c, seed, number = await self.connect("Gamma")
        self.assertEqual(number, 2964)
        _, _, _, top, last = await self.board(c)
        self.assertEqual((top, [e[0] for e in last]), ([], ["Beta", "Alpha"]))

    async def test_a_logs_lines_stand_in_the_order_appended(self):
        # (each append has a thread of its own: without a turn, any order)
        for at in range(40):
            self.server.append("order.jsonl", dict(at=at))
        await asyncio.gather(*self.server.writes)
        lines = (Path(self.dir.name) / "order.jsonl").read_text().splitlines()
        self.assertEqual([json.loads(line)["at"] for line in lines], list(range(40)))

    async def test_implausible_dives_are_refused(self):
        a, seed, number = await self.connect("Alpha")
        await self.board(a)
        for message, code in ((week.post(number - 2, self.server.weeks.seed(number - 2), 4, 2, False, 9, 1), 23),
                              (week.post(number, seed ^ 1, 4, 2, False, 9, 1), 24),
                              (week.post(number, seed, 11, 4, False, 9, 1), 25),
                              (week.post(number, seed, 4, 1, False, 9, 1), 25),
                              (week.post(number, seed, 5, 2, True, 9, 1), 25),
                              (week.post(number, seed, 5, 2, False, 9, 0), 25)):
            await a.send(message)
            self.assertEqual(await self.notice(a), code)
        # (last week's net is still taken: a dive begun before Monday)
        await a.send(week.post(number - 1, self.server.weeks.seed(number - 1), 4, 2, False, 9, 1))
        self.assertEqual((await self.board(a))[4], [("Alpha", 4, 2, 0, 9)])
        await a.send(bytes((SPEC["week_post"], 0)))
        self.assertEqual((await a.message(SPEC["error"]))[:3], struct.pack("!BH", SPEC["error"], 1))

    async def test_posting_needs_the_full_set_and_the_board_is_every_games(self):
        a, seed, number = await self.connect("Alpha")
        b, _, _ = await self.connect("Beta", full=False)
        await self.board(a)
        await self.board(b)
        await a.send(week.post(number, seed, 5, 2, False, 40, 0x1234))
        self.assertEqual((await self.board(a))[3], [("Alpha", 5, 2, 0, 40)])
        self.assertEqual((await self.board(b))[3], [("Alpha", 5, 2, 0, 40)])
        await b.send(week.post(number, seed, 7, 3, False, 30, 0x99))
        self.assertEqual(await self.notice(b), SPEC["notice_pass"])
        self.assertEqual(len(self.server.weeks.best), 1)
        # (v18: a system of one extra ROM, its pass full with BN5's alone, posts none either: without BN4's ROM its dive
        # is not the net the Board's others dived, docs/online/netpass.md)
        c, _, _ = await self.connect("Gamma", bn4=False, one_extra=True)
        await self.board(c)
        self.assertTrue(protocol.pass_full(self.server.players[max(self.server.players)].roms))
        await c.send(week.post(number, seed, 7, 3, False, 30, 0x99))
        self.assertEqual(await self.notice(c), SPEC["notice_pass"])
        self.assertEqual(len(self.server.weeks.best), 1)
        # (a malformed post is malformed before it is refused)
        await b.send(bytes((SPEC["week_post"], 0)))
        self.assertEqual((await b.message(SPEC["error"]))[:3], struct.pack("!BH", SPEC["error"], 1))

    def test_the_weeks_form_is_the_games(self):
        # (src/core/run.h's run_week_form on the seeds tests/test_online.c reckons too)
        self.assertEqual((week.week_form(0xF521FE36), week.week_form(0x08429FF5)), (2, 1))

    async def test_a_start_off_the_standard_keeps_the_dive_off_the_board(self):
        """v34 (docs/online/weekly-net.md, The start's fingerprint): the standard start goes on the Board with its build
        and folder kept; one off it is answered NOTICE 25, kept off the Board in flagged.jsonl with what was off, and
        counted; an older build's dive, no start read, is taken as before."""
        a, seed, number = await self.connect("Alpha")
        b, _, _ = await self.connect("Beta")
        c, _, _ = await self.connect("Gamma")
        await self.board(a)
        standard = week.standard_start(seed, build=(0, 28, 0), folder_hash=0xA1B2C3D4)
        await a.send(week.post(number, seed, 5, 2, False, 40, 7, start=standard))
        self.assertEqual((await self.board(a))[3], [("Alpha", 5, 2, 0, 40)])
        played = dict(standard, off=SPEC["start_megaman"], max_hp=1000, pack=255)
        other = dict(standard, folder=3, form=standard["form"] % 3 + 1)
        for client, start, off in ((b, played, "megaman"), (c, other, "setup")):
            await client.send(week.post(number, seed, 10, 4, True, 30, 7, start=start))
            self.assertEqual(await self.notice(client), 25)
        # (an older build's dive: none read, on the Board as before)
        await c.send(week.post(number, seed, 3, 1, False, 20, 7))
        while len((await self.board(a))[3]) < 2:
            pass
        self.assertEqual([e["name"] for e in self.server.weeks.ranked(number)], ["Alpha", "Gamma"])
        self.assertEqual(self.server.daily.today["dives_flagged"], 2)
        await asyncio.gather(*self.server.writes)
        kept = [json.loads(line) for line in (Path(self.dir.name) / "weeks.jsonl").read_text().splitlines()]
        self.assertEqual([line["start"] for line in kept], [
            dict(build="0.28.0", folder_hash="a1b2c3d4", off=0, folder=0, threat=0, helpers=0, cross=0, form=standard["form"],
                 max_hp=100, pack=30),
            {"none": True}])
        flagged = [json.loads(line) for line in (Path(self.dir.name) / week.FLAGGED_LOG).read_text().splitlines()]
        self.assertEqual([(line["name"], line["depth"], line["off"], line["start"]["max_hp"]) for line in flagged],
                         [("Beta", 10, "megaman", 1000), ("Gamma", 10, "setup", 100)])
        # (forget takes a player's flagged dives too)
        result = admin.perform("forget", self.dir.name, flagged[0]["identity"])
        self.assertEqual(result["flagged"], 1)
        self.assertEqual(len((Path(self.dir.name) / week.FLAGGED_LOG).read_text().splitlines()), 1)

    def test_start_off_names_what_was_off(self):
        seed = 0xF521FE36
        standard = week.standard_start(seed)
        self.assertIsNone(week.start_off(standard, seed))
        self.assertIsNone(week.start_off(None, seed))
        self.assertIsNone(week.start_off(dict(standard, off=SPEC["start_none"], max_hp=1000), seed))
        for change, off in ((dict(threat=2), "setup"), (dict(helpers=8), "setup"), (dict(cross=1), "setup"),
                            (dict(form=week.week_form(seed) % 3 + 1), "setup"), (dict(off=SPEC["start_setup"]), "setup"),
                            (dict(pack=31), "megaman"), (dict(max_hp=120), "megaman"), (dict(off=8), "flags"),
                            (dict(folder=1, off=SPEC["start_megaman"]), "setup,megaman")):
            self.assertEqual(week.start_off(dict(standard, **change), seed), off, change)

    async def test_a_moderator_hides_an_entry(self):
        a, seed, number = await self.connect("Alpha")
        await self.board(a)
        await a.send(week.post(number, seed, 6, 2, False, 30, 7))
        self.assertEqual((await self.board(a))[1], 1)
        identity = self.server.players[next(iter(self.server.players))].identity.hex()
        result = admin.perform("hide", self.dir.name, identity, "test", week=number)
        self.assertEqual(result["week"], number)
        self.server.store.reload()
        await a.send(week.post(number, seed, 7, 3, False, 30, 7))
        self.assertEqual(await self.notice(a), 26)
        b, _, _ = await self.connect("Beta")
        self.assertEqual((await self.board(b))[3], [])
        with self.assertRaises(ValueError):
            admin.perform("ban", self.dir.name, identity, week=number)

    async def test_week_over_http_says_what_the_board_says_and_no_more(self):
        # (an empty week: its number, its Monday and the next, no dive)
        status, body = await page(self.port, "/week")
        self.assertEqual((status, json.loads(body)), ("HTTP/1.1 200 OK", dict(week=2963, starts=MONDAY, ends=MONDAY + 7 * 86400, dives=0,
                                                    last_week=2962, last_dives=0, last=[])))
        names = ("Alpha", "Beta", "Gamma", "Delta")
        clients = [await self.connect(name) for name in names]
        seed, number = clients[0][1:]
        dives = ((5, 2, False, 40), (10, 4, True, 70), (10, 4, True, 55), (5, 2, False, 31))
        for (client, _, _), (depth, act, won, minutes) in zip(clients, dives):
            await client.send(week.post(number, seed, depth, act, won, minutes, 0x1234))
        for client, _, _ in clients:    # (each has the Board with all four on it)
            while len((await self.board(client))[3]) < len(names):
                pass
        answer = json.loads((await page(self.port, "/week"))[1])
        self.assertEqual((answer["dives"], answer["last_dives"], answer["last"]), (4, 0, []))
        # (the week turns: last week's top three in the Board's order, deeper, won, quicker)
        hidden = next(p.identity.hex() for p in self.server.players.values() if p.name == "Gamma")
        self.now += 7 * 86400
        c, _, _ = await self.connect("Epsilon")
        _, _, _, _, last = await self.board(c)
        _, body = await page(self.port, "/week")
        answer = json.loads(body)
        self.assertEqual((answer["week"], answer["starts"], answer["ends"], answer["dives"]),
                         (2964, MONDAY + 7 * 86400, MONDAY + 14 * 86400, 0))
        self.assertEqual((answer["last_week"], answer["last_dives"]), (2963, 4))
        self.assertEqual(answer["last"], [dict(name="Gamma", layer=10, won=True, minutes=55),
                                          dict(name="Beta", layer=10, won=True, minutes=70),
                                          dict(name="Delta", layer=5, won=False, minutes=31)])
        self.assertEqual([(e["name"], e["layer"], bool(e["won"]), e["minutes"]) for e in answer["last"]],
                         [(name, depth, bool(flags & week.WON), minutes) for name, depth, _, flags, minutes in last])
        # (nothing of the week's seed, either week's, nor of anyone's identity)
        self.assertEqual(set(answer), {"week", "starts", "ends", "dives", "last_week", "last_dives", "last"})
        self.assertTrue(all(set(e) == {"name", "layer", "won", "minutes"} for e in answer["last"]))
        seeds = {self.server.weeks.seed(2963), self.server.weeks.seed(2964)}
        self.assertFalse(seeds & {v for v in answer.values() if isinstance(v, int)})
        for player in self.server.players.values():
            self.assertNotIn(player.identity.hex().encode(), body)
        self.assertNotIn(b"identity", body)
        self.assertNotIn(b"seed", body)
        # (an entry a moderator hid is in neither the count nor the list)
        admin.perform("hide", self.dir.name, hidden, "test", week=2963)
        self.server.store.reload()
        answer = json.loads((await page(self.port, "/week"))[1])
        self.assertEqual((answer["last_dives"], [e["name"] for e in answer["last"]]), (3, ["Beta", "Delta", "Alpha"]))


if __name__ == "__main__":
    unittest.main()

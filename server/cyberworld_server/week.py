"""The week's net (issue #127): every Monday 00:00 UTC a seed of this
server's own, and the Board's dives on it.

The seed is the first four bytes of HMAC-SHA256(the server's identity
secret, "week" and the week's number), so each server has its own week
and keeps it across restarts. The week's number counts from the Monday
`week_epoch` seconds past 1970 (5 January 1970), a week a step.

Since v27 the server posts a dive's end itself, from DIVE end (dive.py:
the layer its room's, the minutes, the crew's pull-back and the party's
acts the game's), so the Board has it whether or not the diver visits the
Square again; the game's WEEK_POST after it is the same entry and changes
nothing (issue #759).

A game posts a dive that ended (WEEK_POST): the week, its seed, the
layer reached, its act, won or deleted (and, v22, pulled back once by
its crew: the Board's mark, ranked with the rest), the minutes it took
and a summary hash. The server checks only that it is plausible: the week is
this one or the last, the seed is that week's, the layer and act are
within the short net's structure, a win only on its last layer. It keeps
one entry per identity and week, the best, and appends each improvement
to its state folder's `weeks.jsonl`, read back at the start. The file
keeps `board_weeks` weeks (retention.py: this one and the last, which the
Board shows), each identity's best in each, and is pruned to them at the
start and by the retention's pass. Entries are
claims ("reported" on the Board): a modified game can post any layer,
and nothing is given for one. Moderators hide an entry (`--admin hide`):
moderation.json's `hidden` list, its week named, which also refuses that
identity's posts for that week.

Since v34 a dive's end carries how it began (protocol.START, at the end of
WEEK_POST and of DIVE end: docs/online/weekly-net.md, The start's
fingerprint): the build's version, the game's own flags (its setup off the
week's standard, its MegaMan no new game's), the setup, MegaMan's max HP,
the starting folder's hash and the pack's chips. A start off the week's
standard (`start_off`: the flags, a setup but the Standard folder at threat
0 with no helper and no Cross, another form than the week's, another HP or
pack than a new game's) keeps the dive off the Board: it is written to
`flagged.jsonl` with its reasons, logged, counted in the day's
`dives_flagged`, and a WEEK_POST of it answered NOTICE 25. A dive begun by
an older build carries none (`start_none`) and is taken as before. Like
the rest these are the game's claims: they catch a broken install or an
edited save, not a modified game.

The Board is every game's to read (a WEEK_BOARD after every WELCOME);
posting a dive takes the full set (protocol v9, protocol.full_set), a
post from a game without it refused with NOTICE notice_pass. A system
that reads one extra ROM at most (v18) trades with one game beside BN6's
and still posts none: what a seed makes of a dive goes by the ROMs read
(BN4's areas, Navis, viruses and chips), so its dive is not the net the
Board's others dived (docs/online/netpass.md).

GET /week (`Weeks.public`) says of the week what the Board says, to
anyone, over HTTP: its number and its first and last second, how many
Navis have a dive on it, and last week's top three as the Board lists
them. No seed and no identity: the names are the Board's own. It is what
the Discord server's weekly post reads (tools/discord_week.py,
docs/project/discord.md); it is no part of the game's wire."""

import hashlib
import hmac
import logging
import struct
import time

from . import protocol, websocket
from .identity import rewrite_log

LOG = logging.getLogger("cyberworld.server")
SPEC = protocol.SPEC
WEEK = 7 * 24 * 3600
BOARD_LOG = "weeks.jsonl"
FLAGGED_LOG = "flagged.jsonl"           # (v34: the dives whose start was off the standard, kept off the Board)
FIELDS = ("week", "identity", "name", "depth", "act", "won", "minutes", "time")
START = protocol.START
POST = struct.Struct("!BHIHBBHIB" + START.format[1:])   # (v19: the acts whose guardian was fought in a party; v34: the start)
ENTRY = struct.Struct("!16sHBBH")
BOARD_HEAD = struct.Struct("!BHBBB")
WON = 1
PARTY = SPEC["week_party"]              # WEEK_BOARD's entry flags: a guardian of the dive fought in a party (v19)
PULLED = SPEC["week_pulled"]            # WEEK_POST's and WEEK_BOARD's entry flags: pulled back once by the crew (v22, issue #718)
ACTS = 0xF                              # the party byte's bits: acts 1 to 4
MAX_MINUTES = 0xFFFF
SETUP, MEGAMAN, NONE = SPEC["start_setup"], SPEC["start_megaman"], SPEC["start_none"]


def week_of(now):
    """The week's number at `now` (seconds since 1970, UTC)."""
    return int((now - SPEC["week_epoch"]) // WEEK)


def week_start(week):
    return SPEC["week_epoch"] + week * WEEK


def act_of(depth):
    """The short net's act of a layer: three a act, the Nest the fourth."""
    return min((depth - 1) // 3 + 1, (SPEC["week_layers"] - 1) // 3 + 1)


def week_form(seed):
    """MegaMan's form for the week's dive on `seed` (src/core/run.h's
    run_week_form): CROSS, SOUL BN5 or SOUL BN4, the game's RUN_FORM_*."""
    h = (seed * 2654435761) & 0xFFFFFFFF
    h ^= h >> 15
    return SPEC["week_form_first"] + h % SPEC["week_forms"]


def standard_start(seed, build=(0, 0, 0), folder_hash=1):
    """A start as the standard one on `seed` is sent: a test's, a tool's."""
    return protocol.start_of((*build, 0, 0, 0, 0, 0, week_form(seed), SPEC["week_start_hp"], folder_hash, SPEC["week_start_pack"]))


def start_off(start, seed):
    """Why a dive's start is off the week's standard on `seed`, its reasons
    joined ("setup", "megaman", "flags"); None where it is the standard,
    or where none was read (a dive begun by an older build: NONE)."""
    if not start or start["off"] & NONE:
        return None
    reasons = []
    if start["off"] & SETUP or any(start[k] for k in ("folder", "threat", "helpers", "cross")) or start["form"] != week_form(seed):
        reasons.append("setup")
    if start["off"] & MEGAMAN or start["max_hp"] != SPEC["week_start_hp"] or start["pack"] != SPEC["week_start_pack"]:
        reasons.append("megaman")
    if start["off"] & ~(SETUP | MEGAMAN):
        reasons.append("flags")
    return ",".join(reasons) or None


def start_summary(start):
    """What weeks.jsonl and flagged.jsonl keep of a start: the build, the
    folder's hash and its readings; {"none": true} where none was read."""
    if not start or start["off"] & NONE:
        return {"none": True}
    return {"build": "%d.%d.%d" % (start["major"], start["minor"], start["patch"]), "folder_hash": "%08x" % start["folder_hash"],
            **{k: start[k] for k in ("off", "folder", "threat", "helpers", "cross", "form", "max_hp", "pack")}}


def better(a, b):
    """Whether entry `a` ranks above `b`: deeper, then won, then quicker, then earlier."""
    return (a["depth"], a["won"], -a["minutes"], -a["time"]) > (b["depth"], b["won"], -b["minutes"], -b["time"])


def read_post(data):
    if len(data) != SPEC["week_post_bytes"] or data[0] != SPEC["week_post"]:
        raise protocol.ProtocolError("Malformed WEEK_POST")
    _, week, seed, depth, act, flags, minutes, summary, party, *start = POST.unpack(data)
    return dict(week=week, seed=seed, depth=depth, act=act, won=flags & WON, flags=flags,
                minutes=minutes, hash=summary, party=party, pulled=bool(flags & PULLED), start=protocol.start_of(start))


def start_bytes(start=None):
    """A start's START bytes; none read (NONE) where `start` is None."""
    if start is None:
        return START.pack(0, 0, 0, NONE, 0, 0, 0, 0, 0, 0, 0, 0)
    return START.pack(*(start[k] for k in protocol.START_FIELDS))


def post(week, seed, depth, act, won, minutes, summary, party=0, pulled=False, start=None):
    flags = (WON if won else 0) | (PULLED if pulled else 0)
    return struct.pack("!BHIHBBHIB", SPEC["week_post"], week, seed, depth, act, flags, minutes, summary, party) + start_bytes(start)


def compact(directory, first_week, forget=None):
    """weeks.jsonl as each identity's best entry in each week from
    `first_week` on, `forget`'s none, in the order they were posted: the
    entries kept and how many lines went."""
    def keep(entries):
        best = {}
        for at, entry in enumerate(entries):
            try:
                key = (int(entry["week"]), str(entry["identity"]))
                if not all(field in entry for field in FIELDS) or key[0] < first_week or key[1] == forget:
                    continue
                if key not in best or better(entry, best[key][1]):
                    best[key] = (at, entry)
            except (KeyError, TypeError, ValueError):
                continue
        return [entry for _, entry in sorted(best.values(), key=lambda kept: kept[0])]
    return rewrite_log(directory, BOARD_LOG, keep)


def compact_flagged(directory, first_week, forget=None):
    """flagged.jsonl as its entries from `first_week` on, `forget`'s none:
    the entries kept and how many lines went (retention.py, admin.py)."""
    def keep(entries):
        kept = []
        for entry in entries:
            try:
                if int(entry["week"]) >= first_week and str(entry["identity"]) != forget:
                    kept.append(entry)
            except (KeyError, TypeError, ValueError):
                continue
        return kept
    return rewrite_log(directory, FLAGGED_LOG, keep)


class Weeks:
    def __init__(self, server, clock=time.time, fixed_seed=0):
        self.server = server
        self.clock = clock
        self.fixed_seed = fixed_seed
        self.best = {}          # (week, identity hex) -> entry
        self.load()

    def first_kept(self):
        """The first week weeks.jsonl keeps (retention.py's board_weeks)."""
        return week_of(self.clock()) - self.server.retention.board_weeks + 1

    def load(self):
        """The kept entries, from weeks.jsonl, the file pruned to them (the
        weeks before the last leave memory at the next post)."""
        directory = self.server.store.directory
        if directory:
            for entry in compact(directory, self.first_kept())[0]:
                self.best[(int(entry["week"]), str(entry["identity"]))] = entry

    def seed(self, week):
        """The week's seed: this server's own, never 0 (a game's "none")."""
        if self.fixed_seed:
            return self.fixed_seed
        digest = hmac.new(self.server.store.secret, b"week" + struct.pack("!I", week), hashlib.sha256).digest()
        return struct.unpack("!I", digest[:4])[0] or 1

    def current(self):
        week = week_of(self.clock())
        return week, self.seed(week)

    def hidden(self, identity, week):
        entry = self.server.store.rules.get("hidden", {}).get(identity)
        return bool(entry) and entry.get("week") == week

    def ranked(self, week):
        entries = [e for (w, who), e in self.best.items() if w == week and not self.hidden(who, week)]
        ranked = []
        for entry in entries:
            at = next((k for k, other in enumerate(ranked) if better(entry, other)), len(ranked))
            ranked.insert(at, entry)
        return ranked

    def board_for(self, player):
        """WEEK_BOARD: this week's top eight, the recipient's own best and its
        place, last week's top three."""
        week = week_of(self.clock())
        this, last = self.ranked(week), self.ranked(week - 1)
        mine = next(((k + 1, e) for k, e in enumerate(this) if e["identity"] == player.identity.hex()), (0, None))
        top, past = this[:SPEC["week_top"]], last[:SPEC["week_last_top"]]
        head = BOARD_HEAD.pack(SPEC["week_board"], week, len(top), len(past), min(mine[0], 255))
        return head + self.entry(mine[1]) + b"".join(self.entry(e) for e in top + past)

    def public(self):
        """GET /week: the week's number, when it began and ends (seconds
        since 1970, UTC), how many Navis have a dive on its Board and on
        last week's, and last week's top three in the Board's order, each
        the name the Board shows, its layer, won and minutes. Never the
        seed (the week's net is the Square's to hand out), an identity, or
        an entry a moderator hid."""
        week = week_of(self.clock())
        last = self.ranked(week - 1)
        return {"week": week, "starts": week_start(week), "ends": week_start(week + 1),
                "dives": len(self.ranked(week)), "last_week": week - 1, "last_dives": len(last),
                "last": [{"name": e["name"], "layer": e["depth"], "won": bool(e["won"]), "minutes": e["minutes"]}
                         for e in last[:SPEC["week_last_top"]]]}

    @staticmethod
    def entry(e):
        if not e:
            return bytes(ENTRY.size)
        flags = (WON if e["won"] else 0) | (PARTY if e.get("party") else 0) | (PULLED if e.get("pulled") else 0)
        return ENTRY.pack(e["name"].encode("ascii")[:16], e["depth"], e["act"], flags, e["minutes"])

    async def send(self, player):
        """WEEK_BOARD, and with it WEEK_SPLITS (v19: dive.py)."""
        await websocket.send(player.writer, self.board_for(player))
        await websocket.send(player.writer, self.server.dive.splits())

    def broadcast(self):
        splits = websocket.frame(self.server.dive.splits())
        for player in list(self.server.players.values()):
            if not player.writer.is_closing():
                player.writer.write(websocket.frame(self.board_for(player)))
                player.writer.write(splits)

    def refusal(self, entry, identity):
        """Why a post is not plausible, as a NOTICE (code, words); None where it is."""
        week = week_of(self.clock())
        if entry["week"] not in (week, week - 1):
            return 23, "That week's net is closed"
        if entry["seed"] != self.seed(entry["week"]):
            return 24, "Not that week's net"
        depth, act = entry["depth"], entry["act"]
        if not 1 <= depth <= SPEC["week_layers"] or act != act_of(depth) or entry["flags"] & ~(WON | PULLED) \
                or entry["party"] & ~ACTS or entry["party"] >> act \
                or (entry["won"] and depth != SPEC["week_layers"]) or not entry["hash"]:
            return 25, "That dive does not add up"
        if self.hidden(identity, entry["week"]):
            return 26, "A moderator took that week's post down"
        return None

    async def handle(self, player, data):
        entry = read_post(data)
        if await self.server.without_pass(player):
            return
        identity = player.identity.hex()
        refused = self.refusal(entry, identity)
        if refused:
            await self.server.notice(player, *refused)
            return
        off = start_off(entry["start"], entry["seed"])
        if off:
            self.flag(player, entry, off)
            await self.server.notice(player, 25, "That dive does not add up")
            return
        # (a dive the server posted from its end is counted there: its confirmation is no second dive)
        known = self.best.get((entry["week"], identity))
        if not known or (known["depth"], known["won"], known["minutes"]) != (entry["depth"], entry["won"], entry["minutes"]):
            self.server.daily.count("dives")
        await self.take(player, entry)

    async def from_dive(self, player, week, seed, depth, won, minutes, flags, party, start=None):
        """A dive's end as the server saw it (DIVE end, v27): posted as the
        game's WEEK_POST would be, the layer the room's, so the Board has it
        without the diver's visit to the Square; the game's own post after
        it is the same entry, which changes nothing (issue #759)."""
        entry = dict(week=week, seed=seed, depth=depth, act=act_of(depth), won=WON if won else 0,
                     flags=(WON if won else 0) | (flags & PULLED), minutes=minutes, hash=1, party=party,
                     pulled=bool(flags & PULLED), start=start)
        identity = player.identity.hex()
        refused = None if protocol.full_set(player.roms) else (0, "no full NetPass")
        refused = refused or self.refusal(entry, identity)
        if refused:
            LOG.info("week: %s's dive end not posted: %s", player.name, refused[1])
            return
        off = start_off(start, seed)
        if off:
            self.flag(player, entry, off)
            return
        self.server.daily.count("dives")
        await self.take(player, entry)

    def flag(self, player, entry, off):
        """A dive whose start was off the week's standard (`off`, start_off's
        reasons): kept off the Board, written to flagged.jsonl for a
        moderator, logged and counted."""
        summary = start_summary(entry.get("start"))
        LOG.warning("week: session %d's dive of week %d (layer %d) kept off the Board, its start off the standard (%s): %s",
                    player.id, entry["week"], entry["depth"], off, summary)
        self.server.daily.count("dives_flagged")
        self.server.event("week_flagged", id=player.id, week=entry["week"], depth=entry["depth"], off=off)
        if self.server.store.directory:
            self.server.append(FLAGGED_LOG, {"week": entry["week"], "identity": player.identity.hex(), "name": player.name,
                                             "depth": entry["depth"], "act": entry["act"], "won": entry["won"],
                                             "minutes": entry["minutes"], "time": self.clock(), "off": off, "start": summary})

    async def take(self, player, entry):
        """A plausible end kept where it is the identity's best of its week
        (never one worse over a better, never one twice), told to everyone."""
        identity = player.identity.hex()
        entry.update(identity=identity, name=player.name, time=self.clock(), start=start_summary(entry.get("start")))
        key = (entry["week"], identity)
        if key in self.best and not better(entry, self.best[key]):
            await self.send(player)
            return
        self.best[key] = entry
        self.prune()
        self.server.event("week_post", id=player.id, week=entry["week"], depth=entry["depth"], won=entry["won"])
        if self.server.store.directory:
            self.server.append(BOARD_LOG, {field: value for field, value in entry.items() if field != "flags"})
        self.broadcast()

    def prune(self):
        week = week_of(self.clock())
        for key in [key for key in self.best if key[0] < week - 1]:
            del self.best[key]
        self.server.dive.prune()

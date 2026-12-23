---
type: Engine Mechanism
title: "Late keys"
description: "What a NetBattle does with a key that comes late (`arena_pace.c`): the game that waits goes on sending, only the leading one holds its clock, a few frames more run on a guess in need, and where one player's keys fall short again and again his game lends the other's a frame more of delay. The two players' \"lagfest\" of 23 December 2026, its cause, and both rules measured over modelled links and between two games."
tags: [online, arena, netcode]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:55:42Z }
---

# Late keys

"holy lagfest lol", a player wrote on 23 December 2026 after a NetBattle
with another over the official server. Each player's keys go up to that
server and down to the other's game, which guesses the ones not yet come
for as many frames as its window has ([Rollback](rollback/overview.md)).
What is past the window waits, and the picture stands. How often it stood
was more than the network's doing.

## What was wrong

- **A late key was catching.** Since the [smoothed
  delay](smoothed-delay.md) a game that had waited held its clock the tick
  after, and a held tick samples no key. So its own next key left a tick
  late and came late to the other game, which waited, held, and was late
  in turn. The rule had been made for a delay without a window, where a
  wait meant that the game led. With a window most waits are the network's
  moment, and one packet late by 40 ms cost both games a row of waits.
- **The leading game took minutes to fall back.** A game whose ready came
  last began a whole trip ahead, and the time sync held one tick in three
  seconds at the most ([Quicker on the
  wire](rollback/quicker-on-the-wire.md)). Until it was even its keys came
  early and the other's at the window's edge.
- **A hitch's time was let go.** A game that stood for more than a tenth of
  a second dropped what it had missed ([The loop's
  pacing](../../engine/frame-pacing.md)), and the other one waited for all
  of it.
- **The delay stood as START gave it.** It is reckoned from the pings in
  the Square. A link worse than its pings had nothing to answer with for
  the whole battle, least of all one without datagrams ([Keys over
  UDP](keys-over-udp.md)): over the WebSocket alone a lost packet holds up
  every key behind it for a round trip and more.

## What a tick does now

`arena_pace.c` decides it, and `arena.c` does it. No clock and no ROM in
there, so the test runs the same code.

- **My keys go on through a wait**, each tick's to its own frame. The
  pair's frames owed are caught up two a tick once the keys are there. A
  wait stays with the game the key came late to.
- **Only a game that leads holds its clock** (`arena_sync.c`): where the
  other's keys come later than mine to him, by both games' notes. The hold
  falls where nobody sees it, on the Custom screen or with my hands still,
  20 ticks from the last. A lead of `ARENA_SYNC_FAR` (4 ticks) or one that
  makes my own pair wait is not left for later. My own holds not yet in his
  note are counted in, so a lead is not taken off twice. The lag compared
  is what a third of the last second's keys came with or sooner
  (`arena_sync_lag`), so that one hitch of his is not taken for a lead of
  mine.
- **Both begin together.** In a battle of two each game's first tick waits
  its own round trip after its ready went, half a second at most
  (`square_arena.c`).
- **A few frames more in need.** A game asks with its window and may guess
  up to five frames past it (`arena_reach_for`), where running them again
  costs less than a tick and a half. The window is what START's delay
  counts on. The reach is for a moment that nothing counted on: one tick
  that takes long instead of five frames that stand.
- **A wait of a fifth of a second holds my clock too**
  (`ARENA_PACE_BEHIND`, 12 frames). The other player is gone for a moment,
  and his game would have to run all of it unshown.
- **A hitch is made up for** by the game that had it, up to a fifth of a
  second.
- **A frame of delay lent.** Where his keys come short again and again a
  game asks the other for a frame more of delay on them: his hands wait it,
  evenly, and this picture stops standing. Three frames waited within some
  ten seconds are reason enough, a key past the window but not waited for
  counts a quarter, and a wait counts six at most, since a link that is
  gone for a second is no reason for more delay. A lead of mine is none
  either. Five frames at most (`ARENA_LEND_MOST`), a second and a half
  apart, and one is given back after each half minute without a key at the
  window's edge. The player on the bad link pays for it, not the other. A
  frame lent is one tick's keys sent for two frames, one given back a tick
  without a key while his hands are still, so every frame has its keys
  once, and the stands, the hashes and a resend count as before.

A battle of four and a party's keep one delay and lend none. There a game
whose pair has owed frames for a second holds a tick, since the note tells
its lead over one of the three others alone.

## On the wire

The ask is a lag note of its own kind: ARENA_HASH's frame 0xFFFFFFFD, 1 in
bits 48 to 63 of the hash and the frames asked for in the low byte
(`ARENA_NET_ASKS`; [the contract](../../../shared/online/README.md)). It is
said as it changes, and once a second while any is asked for. The protocol
stays at 37: the server passes the note on as it always did, and a game
before it takes it for a note that says no lag. Against such a game the
rest above still holds, on one side.

## Measured

`tests/test_arena_pace.c` runs two games' keys, time sync, pace and
network link against each other, the two GBAs left out, over modelled ways
to the server and back: a time at rest, a little noise on each packet, a
Wi-Fi that stands for a moment every five seconds, packets lost, and TCP
holding back what follows a lost one. Every frame that settles is held
against the keys both games sampled for it. 24 battles of three minutes a
row, windows of 9. Frames a minute in which a player's picture stood, the
first player's and the second's:

| Link | Before | Now |
| --- | --- | --- |
| Germany, 36 ms there and back, cable | 0, 0 | 0, 0 |
| Germany, Wi-Fi | 2, 3 | 0, 0 |
| Germany, Wi-Fi, windows of 4 (a slower device) | 24, 29 | 0.2, 0.2 |
| US East, 116 ms, cable | 0, 2 | 0, 0 |
| US East, Wi-Fi | 22, 26 | 0.2, 0.2 |
| US West, 170 ms, Wi-Fi | 25, 29 | 0.3, 0.1 |
| US East and US West, Wi-Fi | 24, 28 | 0.7, 0.2 |
| US East, cable, no datagrams | 110, 114 | 3, 3 |
| US East, Wi-Fi, no datagrams | 360, 362 | 7, 8 |
| US East, one game 2% slow | 69, 2 | 70, 0 |
| US East, one game standing for 60 ms every three seconds | 45, 12 | 8, 0.3 |

Over half of what is left falls on the Custom screen or on still hands.
The two rows without datagrams pay for it in delay: 1 and 2 frames at
START, 4.6 and 6.5 on average over the battle. With datagrams next to
none is lent. A game 2% slow costs the other a frame a second whatever is
done, since it plays fewer. Now all of those are single frames and half of
them unseen. With one of the two games a version behind, US East over
Wi-Fi is 14 and 16.

### Between two games

Two host builds on one machine fight over a local server, each behind a
`tools/link_relay.py` of its own that makes the link, both played by the
bot (`arenaboth`), a minute and a half to a battle. Frames a minute the
picture stood, from frame 600 on:

| Link | Before | Now |
| --- | --- | --- |
| Germany, cable | 14, 14 | 0, 0 |
| Germany, Wi-Fi, no datagrams | 736, 669 | 7, 5 |
| US East, cable, no datagrams | 293, 283 | 0, 0 |
| US East, Wi-Fi | 78, 48 | 1, 8 |
| US East, Wi-Fi, no datagrams | 183, 178 | 5, 19 |
| US East, a bad Wi-Fi: nothing for some 80 ms every second or two, 2% lost | 182, 176 | 8, 19 |

The machine had other work, so a battle's windows came out anywhere from 0
to 5 frames and are not the same in both columns: the size of the step is
the result, not the last digit. With one game a version behind, US East
over Wi-Fi was 0 for the new one and 4 for the old. All 1,286 hashes of the
thirteen battles agreed, on delays that changed under way.

## What is left

- **The distance.** The keys go by the server. Two players on America's
  east coast are some 115 ms apart that way, seven frames, and a window
  shows each press of the other's that late: his MegaMan steps and is set
  right seven frames on. That is neither a wait nor lost to one, and only
  a server nearer them or more delay on every press would change it. The
  own delay down to 0 was the owner's choice for the hands ([Each player's
  own delay](own-delay.md)).
- **Whether datagrams pass on the official server.** The rows without
  datagrams are what a closed UDP port does. `/health` now says how many of
  the players there have theirs through (`"udp"`), and `/stats` in how many
  battles of the day both had (`battles_udp`).
- **Seen on one machine**, not yet between two devices or by players. The
  statistics of a battle now carry the frames lent (`lent`) and the share
  of keys that came by datagram (`udp`, percent), beside the frames it
  waited ([Anonymous statistics](../../GUIDE.md#anonymous-statistics)).

`--dev` and the state's words for it (`arenapace held N lent N asked N`):
[The Arena on one machine](../../devtools/arena.md). A bad link to try it
on: `tools/link_relay.py` ([The Net Square: two games at
once](../../devtools/net-square.md)).

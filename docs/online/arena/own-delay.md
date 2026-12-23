---
type: Engine Mechanism
title: "Each player's own delay"
description: "Each player's own input delay (issue #180, protocol v31): the server gives each game's keys the delay the other's window needs, down to 0 with the sender's own next key guessed through the rollback; the battle's delay stays the released frames' edge."
tags: [online, arena, netcode]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-30T14:00:00Z }
---

# Each player's own delay

Issue #180's first large piece (the owner's word of 30 November 2026,
"finish it"). Before it both games of a NetBattle played one input delay,
the larger of the two games' needs and 1 at least ([The window and the
delay, per system](rollback/window-and-delay.md)): a key sampled at tick
*t* went to frame *t* + *D* on both. Two things kept that delay up where
the link did not need it:

- **The floor.** A game said its latency less what its window covers but
  a frame, clamped at 0 (protocol v8 to v30). A window that covered more
  than the trip, as a desktop near the server has, was never known, and
  the server's `delay_for` gave the lockstep's frame on top: 1.
- **The other's need.** A pair played the longer need, so the player on
  the short link waited as long as the one on the long link, though the
  long one's window was what the longer need was for.

## What changed

**The ask** (ARENA, v31): the latency field is the round trip with its
jitter alone, and a byte of its own says the window (0..30). The server
reckons what a game's keys may come late by, unseen, itself
(`asked_ms`: the trip less the window but a frame, negative where the
window covers more).

**Each player's own delay** (`own_delays`, `arena.py`): a key goes up half
its sender's round trip and down half its receiver's, and the time sync
holds both lags at that trip ([Quicker on the
wire](rollback/quicker-on-the-wire.md)), so the receiver's need is his ask
less half his round trip plus half the sender's (the round trips their
PINGs say; each one's ask alone where one is unknown). The sender's own
delay covers it: the lockstep's frame and the need in frames, 0 at least
where the sender rolls back, 1 where he does not, 30 at most. The
battle's delay *D* is the larger of the two own delays, 1 at least. START
(ARENA_STATE) carries both: the recipient's own and the other's. A 2v2
and a party battle keep one delay for every stream, as before.

**A frame below *D* stays released** on every stream, as it always was:
my own delay's first ticks send nothing (their frames are already the
released keys every game starts with), so the stands (WATCH_STATE's
delay), a resend from the last hash (v21, [A NetBattle through a dropped
link](dropped-link.md)) and the server count from *D* unchanged. The time
sync's lag of the other's keys is taken by his own delay (the tick he
sampled a frame's key on is the frame less his own).

**At own delay 0** my frame *t* runs at the tick I sampled its keys. The
linked cores take the keys of the frame after it too ([The battle
(arena.c)](rollback/battle.md): one GBA crosses into its next frame a
little before its partner), and mine for *t* + 1 are not sampled yet: they
are guessed as mine held, like any of the other's keys not yet come, and
a tick later, where I pressed something else, the pair rolls back one
frame and runs it again (`arena_input.c` treats my stream as any other).
It needs a window of 1 at least; a game without one (`arenawindow=0`)
plays 1. My presses go into the pair a frame sooner; BN6's own three
frames of link delay stay, the owner's call
([Quicker on the wire](rollback/quicker-on-the-wire.md)).

## Measured

Server tests (`test_own_delays`): a fast desktop near the server (window
9, 12 ms) and a handheld (window 7, 30 ms) play own delays 0 and 0 and
the battle's 1, where both played 1; the same handheld on a 200 ms trip
gives the desktop's keys 2 and its own 0, where both played 2; asks
alike on alike paths keep what they had.

ROM-free (`tests/test_arena.c`, `own_delays`): two games over a relay of
2 to 4 ticks, own delays 0, 1 and *D* in every pairing, windows of 2 to
5: every frame settles on both games with every key as sampled; at own
delay 0 with keys that change every frame the sender rolls back every
tick, one frame; a window too short for the other's 0 leaves its game
running behind its tick, every settled frame still right.

`--dev arena,arenaboth,arenabusy,arenadelay=1,arenalag=3,arenawindow=7`
(the local link's 50 ms one way), this machine, 30 November 2026:

| My own delay | Over at | Hashes | Rollbacks, frames run again, deepest | Stalls | Worst tick |
| --- | --- | --- | --- | --- | --- |
| 1 (as before) | frame 3,288 | 54 agreed | 489, 1,467, 3 | 0 | 5.46 ms |
| 0 (`arenaown=0`) | frame 3,287 | 54 | 550, 1,528, 3 | 0 | 5.61 ms |

The 61 rollbacks more are my own key's guess put right, one frame each
(the two runs' battles differ from there, my presses a frame earlier).
Through a local server (`online-arena/first-netbattle`, both games
headless on this machine, their windows 8 and 7 guessed from their own
cores): START gave own delays 0 and 0 and the battle's 1; the battle was
fought to its end on both games, 12 hashes agreeing, no stall, 29
rollbacks of 31 frames, 2 at most. The other Arena and team scenarios
(`arenadelay=6`: 6 on both streams) passed unchanged.

## A frame lent

START's own delay stood for the whole battle until 23 December 2026. Since
then a game whose other's keys come short again and again asks for a frame
more on them, five at most, and gives it back once they come in time
([Late keys](late-keys.md)).

## Not yet

Seen on one machine only: not between two devices, nor through the
deployed server (which plays v30 until it is redeployed). Whether the
frame shows in the hands of a player is not yet asked; the other
player's MegaMan snaps back a frame more often in exchange (his game
covers my keys a frame later). [Not yet](not-yet.md) keeps the Arena's
other open points.

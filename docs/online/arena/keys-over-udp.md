---
type: Engine Mechanism
title: "Keys over UDP"
description: "A NetBattle's keys as datagrams too (issue #180, protocol v32): each frame's keys with every key the others lack, relayed by the server to their datagram addresses, a keyed hash on each; the first copy taken, the WebSocket the fallback; a dropped WebSocket ridden out without a wait."
tags: [online, arena, netcode]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:55:42Z }
---

# Keys over UDP

Issue #180's second large piece (the owner's word of 30 November 2026,
"finish it"). A NetBattle's keys went to the server over the game's
WebSocket, TCP: one lost packet holds back every key behind it until it
is sent again, the battle on the other game waiting all that time, and a
dropped link waited for the WebSocket's return ([A NetBattle through a
dropped link](dropped-link.md)) however well the network itself still
carried packets.

## What it does

**Beside the WebSocket, without duplicating it at 60 Hz.** After each WELCOME a server
that takes them says UDP_OFFER: its datagram port (the WebSocket's
number unless `udp_port` says another) and a key of the session's own,
16 random bytes (a resume keeps it). The game opens a datagram socket on
a thread of its own (`online_udp.c`, 256-slot receive ring), sends a HELLO
there, and once the server answers sends every frame's keys as a KEYS
datagram (`arena_link_net.c`, `send_udp`); the server relays it at once
to the battle's other seats' bound addresses (`udp.py`) and records
nothing of it. While every active peer is live on UDP, party battles skip
duplicating UDP-acknowledged frames over TCP (falling back to TCP if
unacknowledged frames reach 16) and Arena battles batch TCP keys to 8
frames per message (7.5 msg/s) so Stands recording stays complete; if any
peer loses UDP, TCP drops back to per-frame sends immediately. The
WebSocket still carries every control message (stands, resends, hashes,
lag notes, readies), so a game that cannot reach the port, the browser
(no datagrams in a page), the 3DS and the PSP plays as before, and the
first copy of a frame to come is taken, the other skipped as any resent
key is. What a battle without datagrams costs both players is measured in
[Late keys](late-keys.md). Whether they reach a server its `/health` says
(`"udp"`, the players whose datagrams do) and its `/stats` (`battles_udp`,
those of the day's finished battles whose keys came so from both).

**Redundant, without non-UDP bloat.** A KEYS datagram carries my keys
from the first frame any UDP-live other seat has not yet said it has, the
newest 64 at most, and the first frame of each other seat's keys I lack:
a lost datagram's keys come in the next one, a 60th of a second on, with
no ask and no wait for a timer; a datagram's gap (more than 64 lost at
once) is left to the WebSocket. Non-UDP peers do not drag the redundant
tail to 64 frames, initial probes before the first UDP acknowledgement
cap at 8 frames, and if no peer responds over UDP within 3 seconds probes
drop to once per second.

**Server-relayed only**, as the owner ruled (no game learns another's
address): a game's datagrams go to the server and back, never to another
game.

**Guarded.** Each datagram either way ends with BLAKE2b's keyed hash of
what it says (16 bytes; Monocypher's on the game's side, Python's
`hashlib` on the server's) under the session's key, and carries a
sequence checked against a 64-packet sliding replay window on both client
and server: out-of-order datagrams within the window are accepted while
forged, replayed, or ancient packets are dropped without an answer, so
the port reflects nothing at a forged address. KEYS are taken only from
the address the last HELLO bound, relayed only for a battle under way
that the sender plays, to addresses their own HELLOs bound; a session
takes 150 datagrams a second at most. The keys go in the clear, as BN6's
buttons; the WebSocket's TLS still carries everything else.

**Through a dropped WebSocket.** The server holds a dropped player's
place and battle ([A NetBattle through a dropped link](dropped-link.md));
his datagram side stays with it, so his keys and the other's keep
flowing by datagram while his WebSocket is away, and neither game waits
on him. His resume takes the same key back.

## Measured

Server tests (`server/tests/test_udp.py`): a NetBattle's KEYS relayed
to the other seat with the sender's seat, both ways; another key's hash,
a sequence already taken, another battle's, one past 64 keys and a
battle not under way relayed nowhere, a HELLO without the key binding
nothing; a player's WebSocket dropped mid-battle, his datagrams still
relayed both ways, and his resume's UDP_OFFER the same key.

ROM-free (`tests/test_arena.c`, `udp_keys`): two games whose WebSocket
loses everything from tick 100, their datagrams one in three lost: every
frame of the other's comes, in order, within a few ticks, a lost
datagram's keys in the next.

Through a local server, both games headless on this machine
(`online-arena`, 30 November 2026): every game's HELLO answered and the
battles fought to their end with every hash agreeing. Beta's WebSocket
cut for four seconds mid-battle (`link-drops-mid-battle`,
`udp-through-a-drop`, `reconnect cut 4`):

| Build | Alpha's battle stalled | Beta's | Hashes |
| --- | --- | --- | --- |
| v31 (the WebSocket alone) | 228 ticks (the cut's length, his keys waited for) | 236 | agreed |
| v32 | 0 | 0 | 4 agreed |

In `udp-through-a-drop` the two games took 244 and 242 of the other's
frames first by datagram and the rest by the WebSocket (on one machine
the two roads are alike: which copy comes first is close to a coin);
Beta's resume sent 21 frames again over the WebSocket, all of them
already come by datagram.

## Not yet

Seen on one machine, through a local server. Not yet over a real
network's loss, from behind a router's NAT (the HELLO every five seconds
keeps a mapping), or on the deployed server, whose host must open UDP
8765 (`deploy/coolify/compose.yaml` maps it). The consoles build it but
are untried. [Not yet](not-yet.md) keeps the Arena's other open points;
[Each player's own delay](own-delay.md) is the issue's other piece.

---
type: Feature
title: "ROM sharing"
description: "How a device without the ROMs copies them from a desktop on the same network with one press: who shares, the question over whatever its player is doing, the search and copy on port 27913, what is checked, and the test switch."
tags: [engine, rom, launcher, network, platforms]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:30:00Z }
---

# ROM sharing

A desktop with all three ROMs shares them with the other devices of its
network. A device that lacks some finds it by itself and adds **COPY FROM
(name)** to its ROMs screen, above the ways to add them by hand. One
press, a Yes on the desktop, and the missing ROMs come over, checked, and
the game is ready. Nothing goes through the internet or a server.

## The owner's calls

22 December 2026, on the first version, which only shared from the title
and asked on the ROMs screen:

- **Whoever can play is a host.** Nothing to turn on: a player who has the
  ROMs is in the game, and never sees the ROMs screen again.
- **The question comes over whatever the player is doing**, a battle
  included.

## Who shares, who takes

| Platform | Shares | Takes |
| --- | --- | --- |
| Linux, Windows, macOS | yes, while the game runs | on the ROMs screen |
| Android | no | on the ROMs screen |
| PortMaster handhelds | no | on ROM CHECK, with A |
| iOS, the consoles, the browser | no | no |

iOS keeps a broadcast from an app without Apple's leave, and the consoles
and the browser have no socket for it (`CW_SHARE` in `share_sock.h`).

Sharing begins with the game's first scene and lasts until it closes. The
ROMs screen of a desktop with every ROM has **STOP SHARING**, kept as
`share_roms = off` in `settings.ini`. A second game on the same machine
finds the port taken, says so there and looks again every five seconds.

## The question

`launcher_ask.c` draws BN6's chat box over a darkened picture: the other
device's name, "wants your ROMs. Allow it?", Yes and No, the cursor on No.
It is a part of Options' overlay (`options_question_set`), so every scene
waits under it as it waits under Options.

- **A press meant for the game is no answer.** A, B and START have to rest
  for 20 frames before one counts, and the press that answers is kept from
  the game until it is let go.
- **Nobody comes back to a running battle.** Where the other device gives
  up, or its minute runs out, the box says so and waits for a press.
- **Online the game goes on under it.** Others play on in the Net Square, a
  dive or a NetBattle, and a game that stands still drops off its server.
  The question takes the buttons and the scene's frames run with none
  down (`frame_loop.c`, `update_unpressed`).
- **An answer names its call** (`ShareHost.call`), so a Yes for one device
  never counts for another that asked in the same moment.

No answer within 60 seconds is a no. After a Yes the copy goes out while
the game is played on.

## The search and the copy

Both use port **27913**, UDP for the search and TCP for the copy. A
firewall on the desktop has to let both in. Windows asks at the first
start.

1. Every two seconds the ROMs screen of a device that lacks a ROM sends a
   search to each local network's broadcast address.
2. A desktop answers with the ROMs it has, its port and its name.
3. A press calls it over TCP with the ROMs that are missing and the
   device's own name. The desktop answers yes or no once its player has.
4. After a yes each file goes with its slot and its size. The receiver
   confirms the last.

Every message starts with `CWRS` and a version. `rom_share.c` has the
layout. Files are the ones on the desktop's disk, a zipped one unpacked,
never the copy in memory, which is laid out for the game.

The receiver takes only what it asked for, at the one size each file can
have. It holds a file in memory until it is whole, checks its SHA-1 as for
a file added by hand, and only then writes it beside its place and renames
it. A copy that is cut off keeps the ROMs that had landed, and the next one
asks for the rest. A device's name is reduced to letters, digits and a few
marks before it is shown.

Neither side answers an address outside a home network's own ranges
(`share_near`: loopback, link-local and the private ones), and neither
sends the other a path.

## Checking it

- `tests/test_rom_share.c` (`build/host/test_rom_share`) runs both ends in
  one process over the loopback with made-up files: a whole copy, one of a
  single ROM, a no, a cancel, a wrong size, a failed check, a file that
  cannot be read, a stranger on the port.
- The `screens-rom-share` [scenarios](../devtools/scenarios.md) play it with
  two games: from the title, in a battle, in the Net Square, declined,
  turned off, and to a handheld's ROM CHECK.
- `CYBERWORLD_SHARE_LOCAL=PORT[:NAME]` makes a headless game share and
  search on that port of its own machine only, under that name. Without it
  a headless game does neither.

Discovery by broadcast and the copy were run on 22 December 2026 between
two containers of one Docker network, Linux with Linux and Linux with the
Windows build under Wine, both ways. Two real devices are still to be
tried.

[Zipped ROMs](zipped-roms.md) has how a ROM's file is read, and
[The player's guide](../GUIDE.md#from-another-computer) what the player
is told.

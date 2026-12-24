---
type: Engine Mechanism
title: "Small handhelds"
description: "The owner's rule that no handheld is dropped for being old or small: what the PSP and the New 3DS leave out (`src/core/lean.h`), the PSP's 51 MB, and what a new feature is held to."
tags: [engine, emulation, platforms]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T11:05:00Z }
---

# Small handhelds

**No handheld is dropped for being old or small** (the owner's call,
23 December 2026). It gets the whole game: every area, fight, Navi, chip,
story and screen. Its room and its time come from what is fluff: effects,
ornaments, copies kept to save a wait, at most a mini-game nothing else
hangs on. The other handhelds pay nothing for it and look and run as they
did.

So a feature too large for a small handheld is cut down there and nowhere
else. It is neither a reason to end that handheld's support nor to make
the feature smaller for everybody.

## What is left out

`src/core/lean.h` is the whole list. Its `LEAN_LEVEL` is 2 on the PSP, 1 on
the New 3DS and 0 on every other system, where each gate is 0 and the code
compiles as if it were not there. Code asks for what is left out, never for
the machine.

| Gate | PSP | New 3DS | The difference | What it gives back |
| --- | --- | --- | --- | --- |
| `LEAN_FEW_SPARKS` | yes | yes | Half the motes, bubbles, streaks and light bands in the garden's games and a Virus's evolution. A guardian's shadow has two steps. [A firestorm's](../../game/field-games.md#behind-the-cube) embers are half as many | Time while they are on screen |
| `LEAN_TWO_LOOKS` | yes | yes | A [Glitch layer](../../game/glitch-layer.md) turns between two looks, not three | A second of a New 3DS's making of the layer, three to four of a PSP's |
| `LEAN_SPARSE_GLITCH` | yes | yes | Its cuts, waves and the copy's circuit are drawn on its floor and sky as they are, without the darkness, the echo and the data falling behind | Half of a PSP's frame there when it was measured: 14 pictures a second with them, 30 without |
| `LEAN_COARSE_LIGHT` | yes | yes | On [the way into the Net](../../world/home/jack-in.md) the circuits and the light around MegaMan are drawn in blocks of two to eight pixels, and half as many of him trail behind. In [Dr. Hikari's scenes](../../game/base-camp.md) the light on the lab and on Lan's dark room is worked out once for eight pixels, and a torn display shows each row twice | [The PSP's time](#the-psps-time), not measured apart from the rest there |
| `LEAN_FEW_AREAS_SEEN` | yes | | He falls past one won area on the way in, not two, and past two areas at [the short net's end](../../game/base-camp.md), not five. No picture of an area is kept at half its size as well | 2 MB on the way in, 4 MB in the fall |
| `LEAN_NO_DS_SOUND` | yes | | [BN5's songs and sounds](../../multirom/music.md) come from BN6's own sound engine, not the DS's | 1.8 MB, 2.4 to 3.5 ms a frame |
| `LEAN_FILM_FROM_CARD` | yes | | [The TV's opening](../../world/home/town-remembers.md#the-living-room-tv) is read from the memory stick | 408 KB |
| `LEAN_ONE_AREA` | yes | yes | One area's learned maps are kept, others learned again on a return | About 2 MB an area |
| `LEAN_NO_TOWN_KEPT` | yes | | The town is read again at each visit | [Some 14 MB](psp-and-ds.md#the-psps-memory) when it was measured |
| `LEAN_SMALL_TABLES` | yes | | Smaller tables of answers and decoded tiles, worked out again where one does not fit | 1 MB while a map is made, 200 KB always |
| `LEAN_NO_INSTALL_RECORD` | yes | yes | No record of the installs, which only the Arena's cores read | 2 MB |
| `LEAN_NO_CLAIMS` | yes | | No record of [which installer wrote which bytes](free-space.md#an-overrun-is-told), a developer's check that every other build makes of the same ROMs | Half a second of each start, 64 KB |
| `LEAN_OFFLINE` | yes | | No network, so none of the network's buffers | 180 KB |

What a machine cannot do at all (no rumble, no second core) stays where the
code asks it.

## The PSP's memory

A PSP-2000 or later gives a program 51 MB with `MEMSIZE=1`: PSPBench 1.4
measured it on a PSP-3008 with 6.61 ARK. **PPSSPP gives 56**, which hid
that the game had outgrown the PSP: held to 51, `dev`'s build of 22 December
2026 stayed black where a run's first layer should be. Since the day after:

| | KB |
| --- | --- |
| The program (code, tables, static arrays), 17,849 before | 15,429 |
| The main thread's stack, 1,024 before. The deepest use was 28 | 256 |
| Left for the other threads' stacks and the system | 256 |
| The heap | 36,009 |
| ... of it the three games | 24,576 |
| ... the most held by the autopilot, three layers and a guardian's battle | 32,006 |
| ... the most held in a new game, its CONTINUE and the whole [keynote](../../game/keynote.md), 1,300 of it the test's own script | 34,478 |
| ... the most held in the story's opening, from [the lab](../../game/base-camp.md) into layer 1 | 33,714 |
| ... the most held in the other sessions, on a layer in the evening | 33,966 |

Most of what was won leaves nothing out:

- **SDL2 built small** (`docker/sdl2-psp.patch`, `docker/sdl2.sh psp`), 1.7 MB
  less. The PSP's own GU renderer without OpenGL, the software renderer and
  the converters nobody asks. SDL kept a display list of 1 MB. Now it has
  64 KB of commands and 64 KB of vertices, sent on when full.
- **gpSP built small** (`docker/gpsp-cyberworld.patch`), half a megabyte
  less. Its translator is compiled for size (what it writes is the same),
  a colour table the engine never asks for is gone, its sound ring holds an
  eighth of a second.
- **Pages in what is never read** (`src/core/rom_spare.c`), 4.1 MB less of
  the heap. gpSP copies a 32 KB page of the ROM before the engine writes
  it. The first 131 copies go where BN5's prepared view is empty and where
  BN4 keeps what this game has no use for: its story's text, its menus'
  pictures, its towns and the people walking in them, but for what
  [Dr. Hikari's scenes](../../game/base-camp.md) and the ROMs screen show of
  it (a control room, MegaMan in the air, its title). Two runs of every
  scenario marked each 4 KB read of BN4's view, once with Red Sun and once
  with Blue Moon, and none of these pages was ever read. A developer's
  build on any other system writes over all of them as the core starts, so
  a feature that comes to want one fails on a computer first.

## The PSP's time

A frame has 16.7 ms. PPSSPP counts about one cycle for each instruction and
nothing for a wait on memory, so a PSP takes longer than these figures. On
23 December 2026 [nine sessions](../../devtools/psp-play.md) were played there
with the first build that fit into 51 MB, and with the one after it:

| | Before | Since |
| --- | --- | --- |
| A run's first layer, made | 30.9 s | 5.8 s |
| The next layers of the same area | 6.8 and 8.6 s | 1.7 and 2.3 s |
| The first layer of a later area | 53 s | 7.6 to 8.2 s |
| ... a Glitch layer, which learns two areas more | 75 s | 11.7 s |
| ... a liberation's | 8.6 s | 2.4 s |
| Lan's HP, made | 13.2 s | 2.6 s |
| The start and the title | 50 frames a second | 60 |
| A Glitch layer | 50 | 60 |
| A Crosstalk layer | 47 | 60 |
| A liberation | 57 | 60 |
| The story's opening | 53 | 60 |

Nothing was left out for it. [The making of a layer](../../devtools/profiling.md#what-the-psps-profile-found-23-december-2026)
is the same layer for less, on every machine, and [a frame](psp-and-ds.md#a-frame-in-the-psps-own-pixels)
stays in the PSP's own pixels. The story's scenes had been timed piece by
piece before that, in milliseconds a frame:

| | Before | Since |
| --- | --- | --- |
| The light on the lab | 23 to 25 | 3.5 to 6 |
| The display as it's torn | 20 to 22 | 9 to 10 |
| Lan's room before dawn | 10 to 16.5 | 5.6 to 8 |
| The way into the Net | 31 to 42 | 14 to 17 |
| BN6's frame where nobody sees its picture | 9 to 11 | 4 to 6 |

Part of it is `LEAN_COARSE_LIGHT`. The rest is the same picture for less, on
every machine: a light worked out once a frame and not once a pixel, a colour
next to its like not worked out again, no evening's shade under a scene that
lights the room itself. And gpSP draws no picture where nobody sees it: a
frame [played to catch up](../frame-pacing.md), the way into the Net, a batch
of [fast forward](fast-forward.md).

Tables for the light and the PSP's own pixels took another 3.5 ms off the
opening's frames later that day.

The opening from the lab to layer 1 took 281 seconds, at 34.9 frames a
second, and its sound ran dry for 46.7 of them. It takes 140 now, at 59.5
frames a second, with 0.4 seconds of silence in 49 short gaps. The first
way home plays at 59.0 instead of 53.3. What is left there is the making of a
layer: nearly all of the first way home's 4.3 silent seconds (13.1 before).

The scenes built after that were slower again in places. At the short net's end
the other MegaMan's aim and the fall after it went down to 18 frames a second.
Since 24 December 2026 they are [the same pictures for less](psp-and-ds.md#a-frame-in-the-psps-own-pixels).
Seconds that showed fewer than 55 frames:

| | Before | Since |
| --- | --- | --- |
| The story's opening, 199 seconds | 8 | 0 |
| The short net's end, 72 | 10 | 2 |
| [The door](../../game/unknown.md#the-door), 38 | 3 | 0 |
| [The breakfast](../../game/unknown.md#is-it-breakfast), 48 | 12 | 0 |

## What a new feature is held to

- Static arrays count like the heap. `psp-size` on the PSP's ELF gives the
  program, `frame_log = on` the heap's use, its most and the stack's rest,
  a line a second in `log.txt`. An allocation that found no room is a line
  of its own there: `psp: no room in the heap for N bytes`.
- Time counts like room. `frame_log = on` splits a frame into its parts, and
  a new drawing over the whole picture wants under 6 ms on a PSP. Nothing is
  drawn for a frame nobody sees (`P.skip_present` without `P.blend`).
- **`tools/psp_play.py` holds it**: it plays [eleven sessions](../../devtools/psp-play.md)
  in PPSSPP with a PSP's 51 MB, not the 56 PPSSPP gives by itself, and
  fails one that runs out of room or shows fewer than 55 frames in a second
  outside a layer's making.
- No texture is wider or higher than 512 pixels. A PSP refuses it and shows
  nothing there, which `psp: SDL:` in `log.txt` tells.
- Before a gate, look for the same thing at less: read from the memory
  stick as it is used, made when asked for, given back after.
- Else it takes the gate it belongs to, or a line of its own in `lean.h`
  with what it saves.
- Never behind a gate: a rule, a number, what a seed makes, what a save
  holds, a fight, a chip, a Navi, a line of the story. Two players with the
  same seed on a PSP and a PC walk the same Net.

[The PSP and the DS, measured](psp-and-ds.md) has how the PSP's build came
to be and its frame times, [The 3DS's memory](3ds-memory.md) the New 3DS's
budget.

## Sources

- [PSPBench 1.4](https://github.com/SandstoneDev/PSPBench/releases/tag/v1.4)
  and [its report](https://github.com/SandstoneDev/PSPBench/blob/main/docs/REPORT.md):
  what a PSP-3008 gives a program.
- pspsdk's `src/libcglue/glue.c`: how the C library sizes its heap.

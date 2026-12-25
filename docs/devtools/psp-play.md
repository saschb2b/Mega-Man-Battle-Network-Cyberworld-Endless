---
type: Tool
title: "The PSP's build played in PPSSPP"
description: "`tools/psp_play.py` plays the PSP's EBOOT in PPSSPP held to a PSP's 51 MB: twelve scripted sessions, each judged by its frames, its heap and what SDL refused, with a sheet of pictures and a profile by function."
tags: [devtools, platforms, performance]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T22:45:00Z }
---

# The PSP's build played in PPSSPP

```sh
python3 build.py psp                              # build/psp/EBOOT.PBP, with a developer's options
python3 tools/psp_play.py                         # every session, each judged
python3 tools/psp_play.py layers snow             # two of them
python3 tools/psp_play.py start --keep            # a second start: the memory stick as the last run left it
python3 tools/psp_play.py mine --args "--scene emu --seed 5 --dev dark" --seconds 90
python3 tools/psp_play.py crosstalk --profile     # and the functions each second went to
```

This is the check a change that costs the PSP memory or time is held to
([Small handhelds](../engine/emulation/small-handhelds.md)). The runner is
PPSSPP's headless one, built by `tools/psp_bench.py` at a pinned commit
into `.build/psp-bench` (`--bench DIR`: another checkout's), with
`tools/psp_bench/ppsspp.patch` over it. The patch gives a program the 51 MB
a PSP gives, where PPSSPP's own 56 hid that the game no longer fitted.

| Session | Seconds | What it goes through |
| --- | --- | --- |
| `start` | 30 | The start, the opening on the TV, the title |
| `layers` | 150 | Three layers and the act's guardian, played by the autopilot |
| `snow` | 75 | Lan's house and Central Town in December |
| `evening` | 75 | Out of Lan's HP into the town in the evening |
| `glitch` | 60 | A Glitch layer that turns |
| `crosstalk` | 60 | A Crosstalk layer over its sky |
| `dark` | 75 | A liberation board |
| `story` | 215 | The [story's opening](../game/base-camp.md) in the lab and in Lan's room, the way into the Net, the first layer |
| `lab` | 90 | [A night at the lab](../game/unknown.md) with everybody in it, and the great display over the whole picture |
| `dream` | 90 | [Dream Land](../game/dream-land.md) with everything told: along the row, four dreams and out of it |
| `pet` | 60 | The PET's pages |
| `again` | 60 | A second start on one memory stick, after 30 seconds on a layer: CONTINUE from the title |

A session starts on a memory stick of its own, with its words in
`args.txt` as the command line. Its pictures, their sheet (`NAME.png`),
`log.txt` and the profile are in `.build/psp-play`. A session's words may
hold no space inside an argument, since `args.txt` is split at them.

## What fails one

- The game never drew a frame of its own or ended before its seconds were up,
  or PPSSPP ended with an error. It reports a crash as a success: a run that
  [ended the game at CONTINUE](../engine/emulation/psp-and-ds.md#the-psp-build)
  passed here until 24 December 2026.
- The run it was asked to go on with did not load (`resume:` in `log.txt`).
- SDL refused a texture. Nothing on a PSP is wider or higher than 512
  pixels, and what is refused is not drawn at all: the engine's own words
  were missing there until this check read SDL's lines
  (`psp: SDL:` in `log.txt`).
- Less than 512 KB of the heap was free at its fullest.
- More than one second of thirty showed frames at a pace under 55, or any
  second at one under 45, beside a layer's making. A slower second that is
  let pass is listed. So is one wait of 0.1 to 0.5 seconds at a change of
  scene: the pace of the rest of its second counts.

An allocation that found no room is printed and is no failure by itself:
most are answered by doing without.

## Its times

PPSSPP counts about a cycle for each instruction and nothing for a cache
miss, so a time is **the least a PSP takes**. A frame's work wants to stay
under 12 of its 16.7 ms. The clock is an emulated one. The same build gives
the same milliseconds on a busy computer and an idle one, which makes `log.txt`'s
`net: layer made in N ms` lines the measure of a change to how layers are
made. The [frame log](frame-log.md)'s parts say where a frame's time went.

`--profile` prints each second's functions by the share of its samples, a
sample every 100 emulated microseconds with its caller (`prof.txt`: second,
program counter, return address, hits). `-` is outside the program: the
code gpSP wrote, or the wait for the next frame. The C library's `memset`
and `memcpy` are written without names of their own and count as the
function before them (`strcmp`, `sbrk`, `strlen`), so ask `prof.txt` who
called.

## Its core on a computer

```sh
CYBERWORLD_CORE=gpsp python3 build.py host        # build/host-gpsp/cyberworld
CYBERWORLD_CW_BIN=$PWD/build/host-gpsp/cyberworld python3 tools/scenarios.py camp-figures
```

This is the host's game with gpSP, the PSP's GBA core, in mGBA's place. It
plays headless as the host's own does, in `tools/cw.py`, in a scenario or
under a debugger, and what only that core gets wrong shows there in seconds.
The state's `gameframe` is the game's own count of its frames: where it stands
still, so does BN6. That was a PSP under every scene at the lab once the other
MegaMan was home ([A read past the memory](../engine/emulation/psp-and-ds.md#the-psp-build)),
and a scene without its words looks like a slow one in the frame log: each
sound asked of a game that stands still waits two seconds of its frames for an
answer.

[The fuzz of quits](scenarios.md#a-quit-at-any-frame) is worth its minutes
here whenever the core or a save changes:

```sh
CYBERWORLD_CW_BIN=$PWD/build/host-gpsp/cyberworld python3 build.py scenarios --fuzz 71 --games 60 --quits 1
```

Played with 0.29.2 on this core, that is where
[six runs of 60 were lost](../engine/emulation/psp-and-ds.md#the-psp-build).

gpSP is built once into `.build/gpsp-host-HASH`, named after `docker/gpsp.sh`
and its patch, and again when one of them changes. There is one core in it, so
no NetBattle, no Arena and no second game in Options runs there. The times and
the memory are PPSSPP's to tell.

Not every scenario can pass there. One fails that needs a second core, a fight's
clip, a picture drawn by a thread of its own or a layer of BN6's switched off.
So does one that names the card or the reward BN6 rolls on mGBA: its dice turn
every frame, and a fight begins some frames sooner or later here. Play what
failed on the core from before the change, too. What fails on both isn't the
change's.

What the first rounds found and what became of it is in
[The PSP and the DS, measured](../engine/emulation/psp-and-ds.md) and
[Profiling](profiling.md). A real PSP is still the last word.

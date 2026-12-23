---
type: Tool
title: "The PSP's build played in PPSSPP"
description: "`tools/psp_play.py` plays the PSP's EBOOT in PPSSPP held to a PSP's 51 MB: nine scripted sessions, each judged by its frames, its heap and what SDL refused, with a sheet of pictures and a profile by function."
tags: [devtools, platforms, performance]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T22:15:00Z }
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
| `pet` | 60 | The PET's pages |

A session starts on a memory stick of its own, with its words in
`args.txt` as the command line. Its pictures, their sheet (`NAME.png`),
`log.txt` and the profile are in `.build/psp-play`. A session's words may
hold no space inside an argument, since `args.txt` is split at them.

## What fails one

- The game never drew a frame of its own, or PPSSPP ended with an error.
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

What the first rounds found and what became of it is in
[The PSP and the DS, measured](../engine/emulation/psp-and-ds.md) and
[Profiling](profiling.md). A real PSP is still the last word.

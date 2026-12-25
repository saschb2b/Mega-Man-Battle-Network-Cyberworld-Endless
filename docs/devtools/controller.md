---
type: Tool
title: "A controller in a test"
description: "`--pad KIND` (xbox, ps3, playstation, ps5, nintendo, generic, raw, keyboard) attaches an SDL virtual controller to a headless shot or `tools/play.py` game, and `pad.NAME` and `key.NAME` steps press its buttons and keyboard keys as a player's."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T12:52:00Z }
---

# A controller in a test

```bash
python3 build.py shot --scene title --pad xbox --input "60:,4:START,60:,4:pad.back,20:,4:pad.dpdown" --shot 200:/src/.build/a.bmp
python3 build.py shot --scene emu --run-depth 1 --pad nintendo --input "420:,6:pad.a" --shot 460:/src/.build/a.bmp
python3 tools/play.py start NAME -- --pad playstation
python3 tools/play.py do NAME "press pad.back; press key.J"
```

`--pad KIND` (xbox, ps3, playstation, ps5, nintendo or generic) attaches one of
SDL's virtual controllers, named and numbered as that kind is (an Xbox 360
pad, a PS3 pad, a PS4 pad, a DualSense, a Switch Pro Controller), so the game opens and reads it
as a player's (`pads.c`): its family and labels, the controls screen,
`pad.ini`, which the data folder then holds headless too (written with
the defaults where missing, and when the controls screen keeps a map).
Steps of `--input` and play.py's commands take `pad.NAME`, that pad's input
by SDL's name held for the step (`pad.a`, `pad.dpup`, `pad.lefttrigger`,
`pad.-lefty`), and `key.NAME`, a key (`key.J`, `key.Return`), both through
SDL's events as a player's, past any map; the GBA's own names (`A`,
`UP+RIGHT`) still inject the buttons themselves, and `FAST` fast forward's
(`30:,4:FAST` turns it on for the rest of the run, at 3x headless, which
reads no `settings.ini`; [The player's guide](../GUIDE.md#fast-forward), Fast forward),
`CAPSULE` the [Data Capsule's](../game/data-capsule.md). It needs SDL 2.24 (every
build but the handhelds' PortMaster binary, linked against 2.0.14, where
`--pad` says it has none).
`raw` is a joystick SDL has no layout for, read as it is (`pad.b9`,
`pad.h0.1`). `keyboard` is the same by another name, which the game doesn't
read at all: Linux splits some keyboards into parts, "NAME System Control" with
the power and sleep keys among them, and SDL takes that one for a joystick.
Until 24 December 2026 the game did, too. On such a laptop its hints named
buttons ("BTN 10") until the first key was pressed.
What the game sends it, rumble and a DualSense's trigger effects, it says
on stdout: [The controller's feel: what was sent](feel.md).

A headless game opens no other controller. One that is plugged into the
machine stays with whoever plays on it, neither read nor shaken. Until 25
December 2026 a test's battle sent its rumble to it, and
`screens-controls/half-a-keyboard` failed while one was connected.

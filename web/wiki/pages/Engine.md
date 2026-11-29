---
title: Engine
summary: How Cyberworld Endless runs Battle Network 6: an embedded GBA core plays the game's own code from the player's ROM, and the engine around it builds each layer as one of the game's own maps, patches only its copy of the ROM in memory and follows the game through hooks.
categories: Project
sources: docs/engine/emulation/overview.md, docs/engine/emulation/why-an-emulator.md, docs/engine/emulation/layer.md, docs/engine/emulation/hooks.md, docs/engine/emulation/memory.md, docs/engine/emulation/time.md, docs/engine/emulation/engine-sound.md, docs/engine/emulation/psp-and-ds.md, docs/multirom/data-not-code.md, src/core/rom.c
redirects: How_it_works
hatnote: This page says how the game is run, for a player who asks. For whose each part is, see [[Fidelity]]; for building it from source, [[Building]].
infobox:
  Written in: C11
  GBA core: mGBA 0.10.5 (gpSP on the [[PSP]])
  Picture, sound, input: SDL2
  ROM: A 16 MB copy in memory; the player's file is never written
  Licence: MIT ([[Credits]])
---
**The engine** of Cyberworld Endless is a director around BN6, not a remake of it. An embedded [mGBA](https://mgba.io) core runs the game's own code from the player's [[ROMs|ROM]]; the engine builds each [[Layers|layer]] in the game's map formats, points the game at it, and follows what the game does to move the [[Run|run]] along. Nothing from the ROM is shipped, and the ROM file is never written.

| Part | Whose work it is |
| --- | --- |
| CPU, video, sound, input | The mGBA core, shown and heard through SDL2 |
| Battles, movement on the net, menus, messages, shops, traders | BN6's own code |
| The run's structure, the layers, loot, saves, the title | The engine |

## The core

The GBA is emulated whole: BN6's code runs instruction by instruction, draws its own 240x160 picture and plays its own sound, exactly as on any emulator. What differs is that the core is built into the game, so the engine can read and write the game's memory between frames and be called from inside the game's code.

One wait is taken out: BN6 idles until each frame's end in a loop that was half the emulated CPU's work. The engine halts the CPU there until the frame ends, which changes nothing the game sees and takes about 30% off the core's time.

On the [[PSP]] the core is gpSP, whose translator to the PSP's own CPU is fast enough where mGBA is not. On the [[New_3DS]] the core runs on a thread of its own.

## The ROM in memory

The engine checks the file by its SHA-1, so a patched, compressed or different game is refused before anything runs. It then gives the core a copy of the ROM padded from 8 MB to 16 MB. Everything the engine adds lives in that second half, past BN6's own data: the generated maps, their scripts and text, and whatever another game's ROM lends.

BN6's own tables are patched in that copy only where the game must find the new data, such as the map tables that say where an area's tiles and walls are. Each writer has its own region, and a start-up check tells any write that lands on another's bytes. The player's file is only ever read.

## A layer as one of the game's maps

![The next layer is built between a jack-out and a jack-in](shots/building-the-net.png)

A layer is not drawn by the engine. It is a map in BN6's own format, and BN6's own overworld code walks MegaMan over it, checks his collisions, scrolls the camera and starts the battles.

1. The generator lays out rooms, walkways and what stands on them from the run's seed.
2. The map is assembled from tiles learned from one of the area's original maps, with a wall list in the game's format, and the area's map entry is pointed at both.
3. The objects become scripts in the game's NPC and text languages: a Navi's talk, Mystery Data, a shop's stock.
4. MegaMan is warped in by the game's own warp routine.

The exit is BN6's own warp pad. When MegaMan steps on it the game starts its jack-out; the engine builds the next layer meanwhile and points the pad's destination at it, so the game jacks him in there. The same seed always makes the same layer, which is how a saved run finds its layer again.

## Hooks

A hook lets one instruction of BN6's code call the engine, mid-frame, with the CPU's registers in hand: the engine writes a breakpoint over that instruction in its ROM copy, the core stops there at no cost in emulated time, and the engine's C runs before the game goes on. Some hooks only report (a battle started, a map entered, a virus deleted, a key item given), and the director reads them after the frame. Others answer in the game's place: whether a step starts a battle and which one, which rewards a won battle picks from, which chips the folder deals, what A on the PET's Save does.

This is the reach a native port has, with the game's code still the ROM's. Between frames the engine also reads the game's memory directly: battles won, a choice made in a talk, the game's GAME OVER, which ends the run.

## Checkpoints

A checkpoint is the run's own record plus a save state of the core, taken once MegaMan is free to move, by the test BN6 itself makes before it answers the pad and START. CONTINUE rebuilds the layer from its seed and then loads the state on top. [[Saves]] has when a run is saved and how it moves between systems.

Holding A, B, Select and Start returns to Cyberworld Endless's title before the core sees it: BN6's own soft reset would start its title on map tables the run has taken over.

## Other games' ROMs

BN4, BN5 and BN6 share their formats for maps, songs, sprites and chip tables, so another game's ROM lends those as data: the engine copies them into its ROM copy's free space as the game starts. Code is another matter. A virus, a Navi, a chip or a Soul of another game runs in BN6's battle engine only once its routines have been moved there, and each one moved is proved against a battle in its own game, frame by frame. [[Battle_Network_5]] and [[Battle_Network_4]] list what has been moved.

## The engine's own screens and sound

What BN6 has no screen for, the engine draws itself: the title's menu, the run's setup and summary, [[Options]], the layer map. Those screens are measured from BN6's PET screens so that they sit beside them ([[Fidelity]]). Before a run and beside it (the title, the setup, the summary, Options, SAVES) the core is not running, so the engine plays BN6's songs and sounds itself: the GBA games' sound engine written again in C, its data read from the player's ROM, and checked against the game's own output for every song.

## Why an emulator

Ocarina of Time and Majora's Mask run without an emulator in their PC ports, so the question comes up. Those ports stand on work BN6 does not have, and on a console built differently.

- **No C decompilation of BN6 exists.** There is a disassembly of Cybeast Falzar, nearly all of it assembly, and a native port needs C.
- **The GBA has no display list.** An N64 game hands its graphics chip lists of commands, which a port can replay on a modern one. BN6 writes tiles, sprites and video registers itself, some of it timed to the scanline, so a native build would still emulate the GBA's video and sound.
- **A decompiled or recompiled BN6 would ship Capcom's code.** The emulator runs the player's ROM and ships none of it, which is what lets the game be offered as a PortMaster port and played in a browser on GitHub Pages.
- **Other games' ROMs lend their content as data**; a native build would need each game's code ported too.
- **Save states are free checkpoints** on every system.

## See also

- [[Fidelity]]: what is BN6's own, generated or adapted.
- [[Building]]: the source and how to build it.
- [[Credits]]: mGBA, SDL2 and the other work the engine stands on.

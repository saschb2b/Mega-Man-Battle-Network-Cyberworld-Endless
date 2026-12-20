---
type: Engine Mechanism
title: "Saving a battle clip"
description: "How the client keeps a run battle in memory and renders a shareable GIF on request from RESULT or the deletion summary."
tags: [engine, emulation, battle, replay]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T01:22:18Z }
sources:
  - { id: clip, resource: "src/emu/battle_clip.c", title: "Battle lifetime, export and prompts" }
  - { id: tape, resource: "src/emu/battle_tape.c", title: "Inputs and host changes on the original and playback cores" }
  - { id: gif, resource: "src/emu/clip_gif.c", title: "Streaming GIF writer" }
---

# Saving a battle clip

A player can [save the fight](../../GUIDE.md#saving-a-battle-clip) after
seeing how it ended. Skipping the action costs no extra press. The
ordinary result, reward and run summary stay in charge. A loss stays a
loss, including when the player cancels an export or the disk fills up.

## During play

The client takes one opening snapshot using the Arena's
[single-core rollback](../../online/arena/rollback/what-it-puts-back.md)
(`arena_core_snap_save`). A run's battle depends on more than the keys.
The director writes between frames, and [hooks](hooks.md) can write in the
middle of a frame, change registers, halt the CPU or redirect a call.
`battle_tape.c` keeps those effects and the keys the core actually saw in
execution order. It remembers a changed cartridge page just before its
first write, so it can recover the opening cartridge without making a
second copy at every encounter. [^tape]

No frame encoder, file or server runs for the replay during play. The
input and effect log has a 16 MiB allocation guard in case the game sits
at chip select indefinitely. If it fills or the snapshot cannot be made,
the fight continues and the result says **No replay**. The client discards
the recording on leaving the result or on escape. On a deletion it keeps
the fight through GAME OVER and the summary's tabs. A reset discards it.
The Battle Lab, Virus Battler and the Arena use different battle paths.
The browser, New 3DS and gpSP builds leave the feature out. [^clip]

## On Save GIF

A private mGBA core gets the opening cartridge and snapshot. Its breakpoint
handlers play back the recorded effects and instructions. They never call
the live handlers or deliver their events to the director. A different
hook address, a different order of frames and hooks or a different final
VRAM checksum fails the export. [^tape]

Rendering advances in short batches between input polls so the mapped
Cancel button works throughout. The GIF streams to the data folder's
`replays/` directory, with a timestamp and a sequence number to keep
existing clips. A cancelled or failed write removes the incomplete file
and leaves the fight available to try again. [^clip]

The silent GIF takes one frame in three at the game's normal pace, skips
blank opening frames and holds the player's RESULT at the end of a win. The first frame covers
240 by 160 pixels. Later frames give unchanged pixels a transparent
index and use a local palette for the changed rectangle. Only the GIF
leaves memory. [^gif]

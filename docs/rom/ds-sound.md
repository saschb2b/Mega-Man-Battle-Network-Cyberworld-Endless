---
type: ROM Map
title: "The DS's sound driver"
description: "How Double Team DS plays its songs and sound effects: their files in the cartridge, Nintendo's sound driver on the DS's second processor (its tick, tables, notes and sixteen channels), the sound hardware behind it, what the game does to a song and an effect, and the check that holds the engine's own version against the original."
tags: [rom, bn5]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T23:10:00Z }
sources:
  - id: ds
    resource: "Mega Man Battle Network 5 Double Team DS (USA), A5TE, SHA-1 251ac54ed93e680a64b2fc51f2b806d6b768acfc, played in tools/dslab"
    title: "The player's DS cartridge"
  - id: melonds
    resource: "https://github.com/melonDS-emu/melonDS at 068ef39083b4983819ee4ee25c748ff4be59f049"
    title: "melonDS, the DS the check runs the cartridge on"
  - id: gbatek
    resource: "https://problemkaputt.de/gbatek.htm#dssound"
    title: "GBATEK, DS sound: the hardware's registers and its files' formats"
  - id: pokediamond
    resource: "https://github.com/pret/pokediamond"
    title: "pret's disassembly of another DS game, whose driver is of the same library: read, nothing taken over"
---

# The DS's sound driver

A song of Double Team DS is a sequence, an instrument bank and a wave
archive. A sound effect is a short sequence with a bank and waves too.
Nintendo's sound driver reads them on the DS's second processor (the ARM7)
and tells the sound hardware what to play. The engine has both written
again in C (`src/audio/ds_seq.c`, `ds_channel.c`, `ds_spu.c`), so
[a run hears them as a DS plays them](../multirom/music.md). This page says
how the original works. Offsets are the USA cartridge's in its file.

## Where a sound is

| Data | Where, and what it says | How to check |
| --- | --- | --- |
| A song's record | [`BN5_DS_SDAT`](bn5-ds.md): INFO's offset at +0x18, its lists' at INFO +8, the songs' the first. A record: +0 its file, +4 its bank, +6 its volume | `rom_ds_songs_keep` (`src/core/rom_ds_songs.c`) follows them. Songs 1 to 41 use bank 81 (files 123 and 206), the credits (29) bank 82 (files 124 and 207) |
| The effects, `BN5_DS_SFX_ARCHIVE` | File 41, 23,768 bytes, the first record of INFO's second list: +0x18 where the sequences' commands start, +0x1C how many rows (872), the rows from +0x20 on. A row, 12 bytes: +0 its first command from that start (−1 none), +4 its bank, +6 its volume, +7 its notes' priority, +8 its own, +9 its player | `rom_ds_songs_keep` and `row_of` (`src/audio/ds_effects.c`). The 289 rows of bank 0 (files 42 and 125) are the effects, `0x65` to `0x1A2`. The others [are voices](bn5-ds.md#battle-themes-and-sound-effects) |
| The effects' players | INFO's fifth list, 32 records: +0 how many effects one takes at once. Player 0 takes eleven and has 281 of the effects, the others one each | `music.most` in `rom_ds_songs.c` |
| The driver, `BN5_DS_ARM7` | `0x29AE00`, `0x26F28` bytes, loaded at `0x02380000` (header fields `0x30`, `0x38` and `0x3C`) | Its tables below lie in it |
| `BN5_DS_DRIVER_LEVELS` | `0x2AA2F0`, 128 signed halfwords: a volume of 0 to 127 in tenths of a decibel, `400 log10(v / 127)`, so by its square. 0 is −723 and 1 is −722 | `python3 tools/bn5_ds.py` works out every table here and compares it. Found by searching the ARM7's code for the formula's numbers |
| `BN5_DS_DRIVER_SINE` | `0x2AA2CC`, 33 bytes: `127 sin(i π / 64)`, a quarter of the vibrato's wave | the same |
| `BN5_DS_DRIVER_SHIFTS`, `BN5_DS_DRIVER_ORDER`, `BN5_DS_DRIVER_ATTACKS` | `0x2AA3F0` the volume's dividers as shifts (0, 1, 2, 4), `0x2AA3F4` the order a note looks for a channel in, `0x2AA404` the nineteen quickest attacks | the same |
| `BN5_DS_SONG_LEVELS` | `0x1412B4` (`0x0213D2B4`), 128 halfwords in the game's own code: a song's volume from its record, `200 log10(v / 127)`, by its first power | the same |
| `BN5_DS_SONG_PROGRAMS` | `0x141884` (`0x0213D884`), 127 bytes a song: the instruments the game loads for it, ended by `0xFF` | A song played under another's number misses the instruments that list leaves out. Song 10 is the title's file (1) with one instrument listed, so a DS never plays it whole |

The pitch and volume tables the driver asks the DS's BIOS for are formulas
too: 768 pitches of `65536 (2^(i / 768) − 1)`, and 724 volumes of
`128 × 10^((i − 723) / 200)` times the divider's 16, 4, 2 or 1, where 127
and up is written one lower because the hardware counts 127 as 128. All
1,492 entries agree with the BIOS melonDS brings.

## A tick of the driver

A timer calls the driver every 64 × 2,728 cycles of the DS's 33,513,982 Hz
clock: 191.95 times a second, 170.5 samples of the mix. Each time it hands
the hardware what the last tick worked out, then runs every sequence, then
works out every channel. A note is therefore heard a tick after its
command.

**A sequence.** Up to sixteen tracks: a song's twelve or so, an effect's
one (273 of the 289), two (15) or three (one). The tempo is added to a
count each tick of the driver, and each 240 in it is a tick of the
sequence, 48 to a beat. A note's length counts those. The commands are in
`src/audio/ds_seq.c`: notes, rests, instruments, jumps, calls and loops
three deep, pan, volume, expression, transposition, pitch bend and its
range, priority, slides, the vibrato and an envelope of the track's own.
One effect (`0xAC`) ties its notes: the next only moves the channel that
sounds.

**A channel.** Sixteen of them. A note takes one that is free. With none it
takes the one of lowest priority, among those the quietest, in the order of
the table above. If all outrank it, the note is dropped. A wave may have
any of the sixteen, a pulse only 8 to 13 and noise only 14 and 15. A song's
note has its track's priority, an effect's has its row's on top (64 for
most), and one let go of has 1.

**Its level** is a sum in tenths of a decibel: the note's velocity, the
track's volume and expression, the song's own volume, the envelope and the
vibrato where it moves the level. The envelope steps once a tick. While it
attacks, the distance left shrinks by a factor. After that it falls in a
line to the sustain level, and in another once the note is let go. Then the
channel ends as soon as the whole sum is down to −72.3 dB.

**Its pitch** is in 64ths of a semitone: the key less the instrument's
root, the bend, the slide and the vibrato. A wave brings its own rate.
Pulses and noise start from 8,006 of the hardware's cycles a step, middle C
for a pulse, whose rate is then cut to a multiple of four.

## The hardware

Sixteen channels each step at a rate of their own and are added up at
32,728.5 Hz. Each holds its sample until the next one is due, so nothing
smooths a low wave played slowly. A volume or pan of 127 counts as 128. The
sum is cut off at the end of 16 bits.

- **Waves** are all IMA ADPCM: the songs' most at 22,050 or 44,100 Hz, the
  effects' at 11,025. One starts ten of its own samples late. 112 of the
  effects are made of them.
- **A pulse** goes round in eight steps, the last one to seven of them high
  and the others low.
- **Noise** is a shift register of 15 bits from `0x7FFF`. Each step takes
  its lowest bit, low where it is set, high where not. Where it was set,
  the register shifted is flipped by `0x6000`.

A DS then drops the mix to ten bits for its speaker and headphones. The
engine keeps all sixteen, and the check turns the reduction off.

## What the game does to a song

The ARM9 is loaded at `0x02000000` from `0x4000`. Its music manager keeps
sixteen players of 64 bytes at `0x02163A50` (+0x12 the volume, +0x14 the
priority, +0x3C the song) and talks to the driver through `0x020B7588`.

- **A stop is a cut.** `0x0206C184` sets the player to the level table's
  first entry and stops the sequence. The song is gone within a tick.
- **So is a change of song.** The three routines that begin one
  (`0x02018670`, which leaves a song alone that plays already,
  `0x020187BC` and `0x020188F8`) first stop the old one with no time given,
  load the new song's waves and sequence and start it.
- **A stop with a time is an even fade.** `0x02018594` takes frames, and
  `0x020265C0` moves the volume a step every frame, by its first power.
- **A pause** is the driver's own (`0x0206C120`). A tempo factor goes
  through `0x0206C0D4`, volume, pan and pitch by track through
  `0x0206C08C`, `0x0206C080` and `0x0206C074`.

These were read in the game's code from the driver's commands back. The
engine cuts and fades the same way (`ds_song_stop`, `ds_song_fade`), with
ten milliseconds of slope at a cut so that it doesn't click.

## What the game does to an effect

- **It is asked for by its number** (`0x02018F4C`). The request waits in a
  list of 32 at `0x0215F250` (`0x02018B18`), carried out once a frame
  (`0x02018F90`). One already in the list isn't added again, so an effect
  asked for twice in a frame sounds once.
- **Its player gives it a place** (`0x02026F5C`). Eleven effects sound at
  once. With all places taken, the one of lowest priority is cut and gives
  its place up, the first of equals. If that one outranks the new effect,
  the new one isn't played. 264 of the 289 have the same priority.
- **A stop is a cut** here too (`0x0206C184`), of all effects (`0x02018D88`,
  `0x020185B0` with the songs) or of one by its number (`0x02018F08`).

An effect's notes outrank a song's, so on a DS they take channels from the
music where none is free. The engine gives the effects sixteen of their
own, so a song keeps all its notes.

## Checking it

```bash
python3 tools/ds_verify.py               # five songs, seven effects, the rules
python3 tools/ds_verify.py all           # everything: 40 songs of two minutes, 289 effects, 7 rules
python3 tools/ds_verify.py 13 fx0C0 --seconds 60
```

The tool runs the cartridge in a DS without a screen
(`tools/dslab/`, melonDS in Docker) and presses START at the title. For a
song, the title's is another one in memory, with its instrument list, and
the effects are silent. For an effect, the song is silent and the sound of
START is that effect. The rules of who gives way are heard on short effects
made up for them, with the player's eleven places made one or two. Every
write to the sound registers and every sample of the mix is written down.
The engine's player then plays the same, and the two are laid side by side
from the first note. Both must be equal:

- **the registers**: each channel's start, volume, rate and pan in every
  tick, about 23,000 of a song;
- **the mix**: every sample of it.

All 336 pass (23 December 2026): 164,314 notes and 164 million samples.

**The original's moment.** The driver doesn't do all of a tick at once, and
when it comes to a channel depends on the moment the sound began at. The
engine does all of it at the tick. In two places the check takes the
original's moments for its own:

- **The end of a wave.** The driver asks the hardware whether a wave still
  sounds. The first question comes about 2,370 cycles into its tick. Each
  note begun in that tick adds some 2,430, each active channel before it
  507. In about a third of the ticks, once a video frame, an order from the
  ARM9 adds 18,800 more. A wave that ends in that gap counts as over a tick
  early. Its channel is then free for the next note, which would otherwise
  have taken another. Where the registers part, `tools/dslab/trace.c` takes
  the original's answers in place of its own. The rest must then agree, and
  every answer unlike the engine's must be the end of a wave. Eleven songs
  need that, 10 to 377 times in their two minutes, and no effect does.
- **A tick's changes.** The hardware is told of one channel after another,
  so some of them change a sample or two after others. For the mix the
  engine's player is told how many samples into its tick each came.

**What it can catch** was tried with 32 bugs put into the driver on purpose,
one at a time, and one sound for each. Among them: the channels' order, an
attack's step, the pan's centre a step off, a wave nine samples late, a
volume of 127 left at 127 (0.07 dB), a pulse's high steps first, noise that
starts one bit off, ties not known, a third track left out, an equal effect
refused and a cut effect ringing on. All 32 fail. A number that no sound
asks for is not heard here. `tools/bn5_ds.py` compares the driver's tables
with the cartridge's entry by entry.

**What it cannot tell.** melonDS stands in for the DS. A DS's own sound was
not recorded. The songs and the effects are checked from their start at the
title, never together. The Japanese cartridge was not played: it keeps its
sounds in the same lists, so the same code reads them.

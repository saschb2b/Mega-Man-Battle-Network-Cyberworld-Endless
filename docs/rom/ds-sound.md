---
type: ROM Map
title: "The DS's sound driver"
description: "How Double Team DS plays its songs: a song's files in the cartridge, Nintendo's sound driver on the DS's second processor (its tick, tables, notes and sixteen channels), the sound hardware behind it, what the game does to a song, and the check that holds the engine's own version against the original."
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
archive. Nintendo's sound driver reads them on the DS's second processor
(the ARM7) and tells the sound hardware what to play. The engine has both
written again in C (`src/audio/ds_seq.c`, `ds_channel.c`, `ds_spu.c`), so
[a run hears the songs as a DS plays them](../multirom/music.md). This page
says how the original works. Offsets are the USA cartridge's in its file.

## Where a song is

| Data | Where, and what it says | How to check |
| --- | --- | --- |
| A song's record | [`BN5_DS_SDAT`](bn5-ds.md): INFO's offset at +0x18, its lists' at INFO +8, the songs' the first. A record: +0 its file, +4 its bank, +6 its volume | `rom_ds_songs_keep` (`src/core/rom_ds_songs.c`) follows them. Songs 1 to 41 use bank 81 (files 123 and 206), the credits (29) bank 82 (files 124 and 207) |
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
the hardware what the last tick worked out, then runs the sequence, then
works out every channel. A note is therefore heard a tick after its
command.

**The sequence.** Sixteen tracks. The tempo is added to a count each tick
of the driver, and each 240 in it is a tick of the song, 48 to a beat. A
note's length counts those. The commands the songs use are in
`src/audio/ds_seq.c`: notes, rests, instruments, jumps, calls and loops
three deep, pan, volume, expression, transposition, pitch bend and its
range, priority, slides, the vibrato and an envelope of the track's own.

**A channel.** Sixteen of them. A note takes one that is free. With none it
takes the one of lowest priority, among those the quietest, in the order of
the table above. If all outrank it, the note is dropped. A song's note has
its track's priority, one let go of has 1.

**Its level** is a sum in tenths of a decibel: the note's velocity, the
track's volume and expression, the song's own volume, the envelope and the
vibrato where it moves the level. The envelope steps once a tick. While it
attacks, the distance left shrinks by a factor. After that it falls in a
line to the sustain level, and in another once the note is let go. Then the
channel ends as soon as the whole sum is down to −72.3 dB.

**Its pitch** is in 64ths of a semitone: the key less the instrument's
root, the bend, the slide and the vibrato.

## The hardware

Sixteen channels read their waves at a rate of their own and are added up
at 32,728.5 Hz. Each holds a wave's sample until the next one is due, so
nothing smooths a low wave played slowly. The songs' waves are all IMA
ADPCM, most at 22,050 or 44,100 Hz. Such a wave starts ten of its own
samples late. A volume or pan of 127 counts as 128. The sum is cut off at
the end of 16 bits.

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

## Checking it

```bash
python3 tools/ds_verify.py               # five songs; PASS, or the first differences
python3 tools/ds_verify.py all           # every song, two minutes each
python3 tools/ds_verify.py 13 1D --seconds 60
```

The tool runs the cartridge in a DS without a screen
(`tools/dslab/`, melonDS in Docker) and presses START at the title. In
memory the title's song is another one, with its instrument list, and the
effects are silent. Every write to the sound registers and every sample of
the mix is written down. The engine's player then plays the same song and
the two are laid side by side from the first note:

- **the registers**: each channel's start, volume, rate and pan in every
  tick, all of them equal;
- **the mix**: each third of an octave within 0.3 dB, and the levels over
  time at a correlation of 0.998 or more.

All 40 songs pass. In their first two minutes, about 23,000 ticks each, 29
are the same in every tick. The other 11 part only where a wave ends, which
is the difference allowed below. No band of any mix is off by more than
0.15 dB.

**One difference is allowed.** The driver asks the hardware whether a wave
still sounds, and it asks some way into its tick. The first question comes
about 2,370 cycles in. Each note begun in that tick adds some 2,430, each
active channel before it 507. In about a third of the ticks, once a video
frame, an order from the ARM9 adds 18,800 more. A wave that ends in that
gap counts as over a tick early. Its channel is then free for the next
note, which would otherwise have taken another. On a DS that depends on the
video frame a song happened to begin in. The engine asks at the tick
itself. Where a song first parts, `tools/dslab/trace.c` takes the
original's answers in place of its own. The rest must then agree, and
every answer unlike the engine's must be the end of a wave.

**What it can catch** was tried by breaking the player on song `0x13`: the
channel order, an attack step, the release, the pan's centre, the vibrato's
step, a volume, the tempo, the late start of a wave, the two sides swapped,
a loop a sample off and a mix one cycle slow in 512. All eleven fail. A
twelfth passes: a volume of 127 left at 127 is 0.07 dB, below what the mix
is held to.

**What it cannot tell.** melonDS stands in for the DS. A DS's own sound was
not recorded. The songs are checked from their start at the title, without
the game's effects on other channels, and the Japanese cartridge was not
played: it keeps its songs in the same lists, so the same code reads them.

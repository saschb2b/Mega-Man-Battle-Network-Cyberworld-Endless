---
type: Measurement
title: "The PSP and the DS, measured"
description: "How gpSP runs the game on PSP, what changed to fit three ROMs and all 39 areas, and why a Nintendo DS has too little memory."
tags: [engine, emulation, platforms]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T11:05:00Z }
sources:
  - id: gbatek
    resource: "https://problemkaputt.de/gbatek-gba-unpredictable-things.htm"
    title: "GBATEK, GBA Unpredictable Things, Reading from Unused Memory: which two opcodes THUMB code in the 32K-WRAM reads there, and on which half of the bus"
---

# The PSP and the DS, measured

A player asked for a DS version, and a PSP is the same kind of question:
handhelds older and slower than the New 3DS, which is the slowest system
the game runs on. An old 3DS or 2DS was left out because the GBA core
alone takes longer than a frame on its 268 MHz ARM11 (`3ds/README.md`);
on the New 3DS's 804 MHz ARM11 with its L2 cache it takes 11 ms of the
16.7 ([The core's time](time.md), with the idle hook). Cutting the run's
features does not change that sum: the time is BN6's own code
interpreted, so the question is whether a core runs BN6 in a frame's time
on the hardware at all. It was measured, not guessed.

## How it was measured

`tools/psp_bench.py` builds `tools/psp_bench/bench.c` for the PSP with
pspdev's toolchain (GCC 15.2, in Docker) twice: against mGBA 0.10.5, the
core the game drives, with the game's 16 MB ROM copy and its idle hook
(`src/emu/idle.c`); and against libretro gpSP, whose MIPS dynarec was
written for the PSP. Each EBOOT runs in PPSSPP's headless runner (built
from commit `1aebad2`, 13 November 2026), sets the PSP's clock to its
highest, 333 MHz (`scePowerGetCpuClockFrequency` reads it back), and
times every frame with the PSP's own clock, which in PPSSPP is emulated
time:

- **battle**: romlab's state of BN6's plain ROM in a battle against
  BlastMan ([tools/romlab](../../devtools/romlab.md)), MegaMan standing,
  played on to GAME OVER;
- **intro**: romlab's state at NEW GAME's opening text;
- **boot**: BN6 from power-on through the title to that text, by
  scripted input, with no state.

gpSP cannot read mGBA's states, so the harness converts one: gpSP's own
state taken, mGBA's memory and I/O written over it and loaded through
gpSP's loader (its palette and dynarec caches made again), then the CPU's
registers and banks set and the timers', sound's and DMAs' control
registers written again through gpSP's own handlers. The pictures it
dumps (`--dump`) show the battle going on as in mGBA, BlastMan's attacks
landing and MegaMan's HP falling to the GAME OVER screen, on the host and
in PPSSPP alike.

PPSSPP charges about one cycle for each MIPS instruction and nothing for
a cache miss or a stall, so its times are the least a PSP would take: a
core over a frame here is over a frame on the hardware; one under it has
the headroom shown to spend on what PPSSPP does not count.

## The PSP

On 14 November 2026, 900 frames a scene (the battle's GAME OVER comes
about 720 frames in), in emulated milliseconds a frame against a frame's
16.74:

| Core | Scene | Mean | Median | p90 | p99 | Max | Of a frame |
| --- | --- | --- | --- | --- | --- | --- | --- |
| mGBA | battle | 23.84 | 24.01 | 26.55 | 38.02 | 65.48 | 142% |
| mGBA | intro | 20.69 | 18.48 | 30.32 | 30.34 | 30.65 | 124% |
| mGBA | boot | 19.12 | 17.18 | 31.63 | 38.83 | 65.77 | 114% |
| gpSP | battle | 7.10 | 7.08 | 7.46 | 8.14 | 13.45 | 42% |
| gpSP | intro | 7.37 | 7.23 | 7.29 | 7.30 | 10.75 | 44% |
| gpSP | boot | 6.02 | 5.53 | 7.63 | 7.76 | 9.26 | 36% |

mGBA's heap held 17 MB (the game's 16 MB copy of the ROM), gpSP's 41 MB
(below).

The first 300 frames of the battle alone, every one in the fight: mGBA
25.3 ms (p90 28.1), and 35.9 without the idle hook; gpSP 7.3 (p99 8.4).
On this computer the same harness takes 0.50 and 0.25 ms on the battle:
gpSP's lead grows from twice to three and a half times on the PSP, its
dynarec written for that CPU.

- **mGBA cannot be the PSP's core.** Under PPSSPP's most generous count
  it takes a frame and a half in battle, before the engine's own work,
  the picture's present and the sound; the hardware is slower still.
  mGBA's own PSP port stopped there (its `PORTING.md`: "Make it faster",
  a MIPS dynarec). The PSP's second processor, the Media Engine, shares
  no coherent cache with the first and is reached from kernel mode:
  drawing the picture there, as the New 3DS draws it on its other core,
  would be a project of its own and would still leave mGBA's CPU over a
  frame.
- **gpSP would leave room.** 6 to 7.4 ms of the 16.7 in battle and on
  the title and text, under half a frame (13.5 at the worst one), which leaves the hardware's cache
  misses, the engine's frame and the present more than PPSSPP counts.
  Whether the PSP itself keeps a whole frame needs one run on a PSP
  (the harness's EBOOT, as `psp_bench.py` builds it, with the ROM beside
  it in `ms0:/PSP/GAME/cwgpsp/`).
- **Memory** is the PSP's harder limit, below. A PSP-2000, 3000 or Go
  gives homebrew [51 MB](small-handhelds.md#the-psps-memory) with large
  memory; a PSP-1000 about 24.
- **Making a layer** took about 20 seconds on the New 3DS for a run's
  first layer ("Building the net...", `3ds/README.md`); a PSP's CPU at
  333 MHz with no L2 cache would take two to three times that, not
  measured.

## The PSP's memory

The game itself, first built for the PSP with mGBA as its core
(`build.py psp`), booted in PPSSPP to the title, and there its
heap is full: 26.9 MB in use of 26.9 (`frame_log`'s heap line), BN6's
ROM and the core's 16 MB copy 24 of it. Its code and statics take the
rest of the 52 MB: 4.6 MB of code and 19.9 MB of static arrays (the
host's are 18.3, of which 5.5 MB are the dev tools' own, the economy
report's 3.2 MB the largest, and 1.2 MB the second screen's). NEW GAME
then found nothing to make a layer with, and the screen stayed black.

What a run needs was measured on this computer with the 3DS's heap
model ([The 3DS's memory](3ds-memory.md), `tools/heap3ds.py --cases bn6
--seeds 1-6 --frames 60000`): BN6 alone peaks at 60 to 65 MB of heap,
42 MB still in use at a run's end. The 3DS page's breakdown says where:
the ROMs (24 MB), the town's source kept for the next visit (some 14),
the layer's area's map being learned and the learning itself (some 20 at
once), the installs' log (2). With the PSP's statics that is about 37 MB
more than a PSP holds, before the core's own needs. A PSP build had
to take the static arrays only a dev tool or a second screen uses
from the heap when used (some 7 MB, on every system), page the ROM from
the memory stick rather than hold it twice (gpSP pages a ROM in 32 KB
pieces; the engine's reads of `R.data` would need the same), keep no
town between visits and learn an area's maps in half the memory. Each
is a change to the engine every system shares.

## The PSP build

The memory was cut where every system gains (PRs #533 and #535: the dev
tools' static arrays taken from the heap when used, 6.2 MB; a learned
map's pixels held as colour indices, 3 bytes a pixel where they took 10,
a BN6 run's heap peak from 60-65 MB to 45-48), and by the PSP's own
rules (`CW_HEAP_PSP`: one area's learned maps kept, no town between
visits, no installs' log; `tools/heap3ds.py --cases psp`, 39 to 43.5 MB
with mGBA's copy still in it). The rest came with gpSP as the PSP's core
(`src/emu/emu_gpsp.c`, [psp/README.md](../../../psp/README.md)):

- **The ROM held once.** gpSP maps its ROM by 32 KB pages; the PSP's
  points them at the player's own bytes (`R.data`), copies a page before
  the engine writes it, and points the free space at one shared page of
  0xFF until a page of it is written (`docker/gpsp-cyberworld.patch`'s
  `cw_rom_pages`). mGBA's builds hold a 16 MB copy beside the 8 MB ROM.
- **Hooks without a BKPT.** gpSP's translator asks a table at each
  instruction it translates and, at a hooked one, emits a call out to
  the engine's hook before it, the ARM registers spilled for it, and a
  branch on where the hook answers an address (HOOK_RETURN, HOOK_JUMP):
  written for the MIPS dynarec and for x86-64's, so the host built on
  gpSP (`CORE=gpsp`) plays it too ([Hooks](hooks.md)). A test of its own
  hooked BN6's `main_awaitFrame` once a frame on both: every frame of
  1500 the picture the plain run drew, as when the hook sent the CPU
  back to its own instruction every other time.
- **A frame ends with its picture**, as on mGBA. gpSP ended it with the
  blank after it, 68 lines on. BN6 does its next frame's work from that
  blank's start, so on a PSP all that the engine writes between two frames
  fell into the middle of that work, and so did every state it saved. Two
  faults came of it. DarkMegaMan kept his record's 800 HP, not the run's, as
  BN6 was still setting him up when they were written. And a CONTINUE could
  end the game. BN6 was taken up again in the middle of its work, most often
  in `RenderMapName`, before the engine had written the map's name into the
  new start's copy of the ROM, and the 0xFF it read there is a command, which
  jumps through a table. The state stays what it is, so that run was lost. Of
  60 runs that 0.29.2 saved at frames a dice names, six were: five in the
  map's name, one in an NPC's work. On 24 December 2026 the patch moved the
  frame's end (`main.c`). A button is answered in the third picture after it
  now, as on mGBA, and was in the fourth, and BN6's sounds are heard 11.7 ms
  sooner.
- **A state from before that day** is told by the video's line, 160 in every
  one since. Its half-done work is let go and BN6 waits at the top of its
  main loop instead (`let_half_a_frame_go`, `src/emu/emu_gpsp.c`). All 60 of
  those runs go on. (A state inside an interrupt is left as it is: BN6's
  sound engine works in one, and would stay locked. None of the 60 was.)
- **A read past the memory** finds what a GBA's bus still holds. For THUMB
  code in the IWRAM, which is 32 bits wide, that is the opcode fetched last
  on its own half and the one before it on the other (GBATEK). gpSP gave the
  last one on both. BN6 needs the other: its look at a sprite's pieces (bn6f
  `sub_30061E8`, the loop at `0x03006258`) ends at a piece that begins with
  0xFF. Told an animation the sprite lacks, it reads far past the memory, and
  a GBA gets out within four pieces, at the 0xFF of the loop's own `cmp`. A
  PSP never did. The other MegaMan's stand has two animations, its lamp on
  and off, and was told a person's fourth, so from his first evening at
  [the lab](../../game/base-camp.md) on BN6 stood still there: nobody in the
  room, no word, and no run after it. It was found on 24 December 2026,
  before any release had it. The stand now begins with its own animation, and
  the patch's `open_thumb` answers as a GBA does: seven reads from each of two
  instructions there, asked of gpSP and of mGBA in a debugger, are the same.
- **States** are gpSP's own with the cart's save RAM after them, so a
  checkpoint saved on another system does not load on a PSP; one core
  alone, so no NetBattles, no Arena and no second core for Options'
  scene; gpSP skips BN6's wait for VBlank itself, the idle hook off.
- **A Japanese BN6** runs at the USA build's addresses
  ([The Japanese cartridges](../../rom/japan.md)), so gpSP's table of
  games (`gba_over.h`) has the same wait for its code `BR5J`, added by
  the patch. Its states carry a mark of their own (`STATE_MAGIC_J`,
  `src/emu/emu_gpsp.c`): neither cartridge loads the other's.

With Gregar alone, measured in PPSSPP at 333 MHz on 14 November 2026,
the autopilot from a
run's first layer (`args.txt`'s `--scene emu`, `env.txt`'s
`CYBERWORLD_AUTOPILOT=1`, ten emulated minutes, `frame_log = on`): two
battles won, the act's guardian reached, the run's end screen; 60 frames
shown in 499 of the 560 seconds' lines and 57 to 61 in the rest, a
frame's update 10.2 ms (the GBA 9.8 of it, its picture with it), drawing
1.5 ms, the worst frames 75 and 94 ms as a layer was made; the heap at
most 12.6 MB, BN6's ROM in it, of the some 27 MB the 23 MB of code and
statics leave (gpSP's 2.4 MB of translation caches among them). The
title's own drawing takes 21 ms a frame there (27 frames a second), the
one screen under its pace. The picture fills the screen at 1.70x,
smoothly from 1x: the PSP's 2 MB of video memory holds no sharp texture
beside the canvas. On a PSP itself the times will be longer than
PPSSPP's count; one has not yet been run.

The old 3DS is the same question: mGBA alone takes longer than a frame
on its 268 MHz ARM11 (`3ds/README.md`), and gpSP has an ARM dynarec for
it that would need the same call out written; its 64 MB would hold what
the PSP's 52 do.

### All three ROMs

PSP uses the same three verified slots as [the other systems](../../multirom/overview.md).
The [ZIP reader](../zipped-roms.md) keeps a 32 KiB history for Double Team DS.
It feeds the digest and the prepared view without holding the entire 32 MiB
cartridge. The three resident views take 24 MiB together.

The area cache reserves one record for each area it can keep. On PSP and
New 3DS that is one. When the area changes, its maps are released before
its record is reused. Learning sorts a sample's position, entries and masks
before it reads the distinct pairs' pixels back from the same view. Each
book shares identical tile pictures across its entries and releases
the unused end of its variation table. The pick's
memo is allocated only for picking. PSP keeps 128 rows of floor answers
at a time and recomputes an evicted row on demand. A panel row is
allocated only when the map has a tile in it. The art pass packs the
foreground mask into bits and reuses its space, except where that pass
needs the original foreground.

A host probe on 20 December 2026 learned areas 0 through 34 and then 0
and 22 again, with one area kept, Gregar, Double Team DS and Red Sun.
Above the three ROMs, peak heap use fell from
19.51 to 7.94 MiB and the most left after learning from 7.34 to
1.97 MiB. The books' pair keys, counts, colours, masks, edges, panel
shapes, variation weights and whole panels matched on all 37 passes.
Those measurements cover learning in isolation, excluding the emulator
and display. The PSP can also put a source map's three temporary pixel
planes in its separate 4 MiB volatile bank while the map is in use.
The town learns its two orientations from the same source, then keeps
just the composite image on the heap until the visit ends.

The PSP build leaves out desktop reports and the online game's extra
cores. It builds for size and reuses a single frame buffer for uploads.
[Double Team DS's songs](../../multirom/music.md#the-dss-own-sound) take
1.65 MB of the heap and 106 to 145 ms for each second of music in PPSSPP
at 333 MHz, 1.8 to 2.4 ms of a frame (23 December 2026). Its
[effects](../../multirom/music.md#the-sound-effects) take 0.2 MB, and 1.0
to 1.1 ms of a frame while any sounds. On gpSP such an effect is heard
6 to 7 ms before one of BN6's own asked for in the same frame, on mGBA
within 0.3 ms of it. The PSP has left both out since, and BN6's own sound
engine plays them ([Small handhelds](small-handhelds.md#what-is-left-out)).
The music player needs mGBA's PSG, sync, timing and blip buffer only.
The engine supplies the PSG sequencer, so that library can be built
without the second emulator. gpSP keeps its 2 MiB ROM translation
cache. Its branch lookup uses 16,384 buckets instead of 65,536, saving
192 KiB. Both fonts release their upload surfaces. The battle font
keeps one list of drawn pixels, shared by texture uploads and in-memory
drawing. The roads' walk queues each cell once until it takes its turn,
using the latest cost even if a shorter route has turned up in the meantime.

After the DS image has passed verification, gpSP can use empty 32 KiB
pages in the prepared view for its private copies of written pages.
Source spans, chip records and the audio regions are reserved even when
their contents are zero. Every other page must be entirely zero to be
available. A host check on the verified US DS view with all nine
[Liberation boards](../../rom/bn5-ds.md) and the [DS Crosses](../../rom/bn5-ds.md#double-team-ds-crosses)
walked all 73 pages (2,336 KiB)
and checked each byte against the reserved ranges and all previous
pages. The [story's art](../../rom/bn5-ds.md#people) leaves 65 of them
(2,080 KiB), walked the same way on both editions. No file on the memory
stick is modified by this reuse.

A second probe ran gpSP under PPSSPP with the PSP application's 52 MiB
budget on 20 December 2026. All 39 area fingerprints and a second visit
to area 22 matched the host. The instrumented run peaked at 33,635 KiB
live, with a largest arena of 34,983 KiB and no failed allocation.
The last three BN4 battle backgrounds ran in separate two-layer tests.
Skipping writes of unchanged bytes also kept gpSP from discarding its
translated code each frame. Of 508 samples, 19 fell below 50 fps
including loads and none below 21. These are emulator measurements.
Hardware timing still needs checking.

Bytes that change every frame and are never run go in with
`emu_write_data` (`src/emu/emu.h`), which leaves the translations
standing. SciLab's [keynote](../../game/keynote.md) moves its cast by NPC
scripts written anew each frame. With the plain write BN6's frame took
20 to 42 ms of PPSSPP's count on 23 December 2026, 14 to 59 frames a
second were shown and the sound broke up. With this one the whole show,
on a layer with all three ROMs and Double Team DS's sound, takes 8.7 to
14.2 ms a frame and keeps its pace: 55 to 61 frames shown in 59 of its
112 seconds, 28 to 54 in the others, with a slide moving over the stage.
The sound is short by 1.5 seconds in all, most of it where the show fast
forwards and where MegaMan changes his colours.

On such a layer 36.2 of the heap's 37.1 MB are in use and the hall finds
no room in the rest. `hall_map_install` then gives back what the layer's
area learned (`netmap_forget`, some 2 MB) and tries once more. The next
layer learns the area again, as after a change of area. During the show
35.5 MB are in use.

Those are the 56 MB PPSSPP gives a program that asks for a PSP-2000's
memory. A PSP itself gives 51, and there that build stayed black where the
run's first layer should be. [Small handhelds](small-handhelds.md) has what
was left out and made smaller to fit. With PPSSPP held to 51 MB the same
session now makes its layer, saves, continues and plays the whole show,
with 33.9 of the heap's 36.4 MB held at most, 1.3 of them the test's own
script. No PSP has tried it yet.

### A frame in the PSP's own pixels

The GBA has five bits a channel, and so has every texture with an alpha
that SDL makes on a PSP (ABGR1555). Between the two, each of gpSP's frames
was made 32 bits a pixel for the engine and 16 again for the screen, the
second in a loop of SDL's that takes 70 instructions a pixel. Since 23
December 2026:

- **gpSP keeps the GBA's own pixels**, red in the low bits
  (`USE_XBGR1555_FORMAT` in `docker/gpsp-cyberworld.patch`). A frame nothing
  is drawn into goes to its texture two pixels at a time, only the alpha
  bit set: SDL's renderer draws no pixel without it. The town's hour is a
  table of 32 values a channel.
- **32 bits are made when something asks for them**: `emu_video` for the
  frame as the core left it, `emu_picture_pixels` for the picture that is
  drawn into. Both kinds share one buffer and turn into each other in
  place. Making the 32 bits takes 1.7 ms of a frame, so what has nothing to
  draw must not ask. The way back took 1.9 and takes 0.4 since the PSP's
  vector unit does it, which has an instruction for four such pixels
  (`vt5551.q`). What paints all of the picture over, as the way into the
  Net does, takes the buffer unfilled (`emu_picture_blank`).
- **What lays whole colours on the picture** asks for the PSP's own pixels
  instead (`emu_picture_inks`, `src/emu/picture_ink.h`): Lan's footprints
  and his TV, a Crosstalk layer, a Glitch layer, Dr. Hikari's scenes.
  `emu_video_inks` is the core's own frame in them, where BN6's chat box is
  found by its outline and kept as it is (`chat_box.c`). On mGBA's builds
  an ink is the 32 bit pixel it always was.
- **A room's light is two looks into tables** (`camp_light.c`). Each colour
  met has a number, and each light of the frame a table of what the numbers
  come to in it: few of either fall into one room. It takes 96 KB while a
  scene is lit. Blocks side by side in one light are gone over as one
  stretch since 24 December 2026. What only a few pixels have is laid on
  after it: the stars over the city are asked of the window's pixels alone
  (`lay_stars`, `camp_wall.c`), not of each the room's light falls on.
- **SDL's own way to 1555** is a short loop now (`docker/sdl2-psp.patch`),
  for the textures the engine still makes from 32 bits. The title went from
  52 to 55 frames a second to 60 with it.

The rest of a frame's gain is work nobody needed: the GBA's sound chip was
asked for each of a frame's 1,097 slots and is asked now when one of its
channels steps (`src/audio/gba_sound.c`), a Crosstalk layer's lines are
drawn panel by panel along them, not by asking each pixel of the floor
(`crosstalk_field.c`), a field's mask is marked four pixels at a time
(`gba_layers.c`), and gpSP's translator looks a hook up in its bucket alone
(`hook_gpsp.c`). The way into the Net looks at a floor's columns only where
no nearer floor has filled them (`net_picture.c`), and at MegaMan's pose
only where it can be (`jack_in_diver.c`). A floor at its whole size is read
a tile's row at a time, its colours in the dark worked out once a frame. A
map has the same few hundred tiles over and over, and each is made smaller
once.

[The short net's end](../../game/base-camp.md) was the slowest scene of the
story. As the other MegaMan aims, how far each of his pixels is from the
light at the muzzle is counted on by additions (`camp_aim.c`): a root for
each took half a frame. The name he falls past is read at four places a
pixel at its letters' edges alone (`camp_fall.c`).

The program is compiled for size. What every frame's sound runs in, what a
layer is made with, and what paints the story's scenes and the way into the
Net are compiled for speed (the Makefile's list), 46 KB more when that was
measured. A root is the one instruction the PSP has for it and not a call
(`-fno-math-errno`), and a drawing's minimum, maximum and next whole number
are its own (`jack_in_art.h`): the library asks first what kind of number it
was given.

gpSP drops all its translations when the engine writes into the ROM, and
making them anew takes two frames' time. What the game only reads there is
written as data, which leaves them standing (`emu_write_data`). A Glitch
layer's copy wrote its script as code, each frame of its mosaic: 226 of the
244 times gpSP started over in that session, where the other layers have
10 to 17.

A texture is 512 pixels wide and high at most. SDL refuses a larger one,
draws nothing in its place and says so in a log nobody read: the engine's
two fonts lay on strips of 2,048 pixels, so **none of its own words was ever
drawn on a PSP** until 23 December 2026. They lie in rows of 32 letters
now, and SDL's errors are lines of `log.txt` (`psp: SDL:`).

## The DS

No GBA core runs on a DS, and none was built for one. A DS's ARM9 runs at
67 MHz with 4 MB of RAM; a DSi's at 133 MHz with 16 MB. In PPSSPP the
battle frame took mGBA about 8.4 million cycles of its count (25.3 ms at
333 MHz, roughly an instruction each) and gpSP about 2.4 million; a DS
frame holds 1.1 million cycles and a DSi's 2.2 million, before a wait on
memory, so an ARM core as lean as gpSP's would still miss the frame. BN6's ROM is 8 MB, twice
a DS's RAM, and the engine's 16 MB copy all of a DSi's. gpSP's ARM
backend is for ARMv6 and later (its README), and the DS's ARM946E-S is
ARMv5. Nothing was run in melonDS: no DS program could hold the ROM, and
its DSi mode needs the console's own firmware and NAND images.

GBA games do run on a DS another way: GBARunner2 and GBARunner3 have the
ARM9 run the game's own code directly, as a hypervisor, the GBA's hardware
emulated around it. A run on that would be another engine, not a port:
no states (no checkpoints, no `boot-3.state`), no second core for BN6's
own screens, the director sharing the CPU with the game, and 4 MB for the
ROM's pages, the generator and the run. It was not pursued.

## Sources

- mGBA's `PORTING.md` (0.10.5's tarball): the PSP port incomplete, on a
  branch, "Make it faster" its open item.
- libretro gpSP's README and Makefile (commit `5819380`): the MIPS
  dynarec, the `psp1` platform, its ARM targets.
- GBARunner2 and GBARunner3, on the Emulation General wiki's GBA page: a
  hypervisor on the DS, GBARunner2 GPLv2.

---
type: Tool
title: "Frame log: pacing on a player's machine"
description: "`CYBERWORLD_FRAME_LOG=1` (on the 3DS `frame_log = on` in `settings.ini`) prints a line a second of frames shown and played, the gaps between them and each frame's update, drawing and present times, plus the 3DS's heap."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:30:00Z }
---

# Frame log: pacing on a player's machine

`CYBERWORLD_FRAME_LOG=1` prints a line a second of how frames reached the
display: how many were shown, the game frames played so far, and the gaps
between shown frames (shortest, longest, and how many fell under 12.5, 20
and 30 ms and over), then a frame's update, drawing and present, and the
longest update and drawing of the second (a hitch the means hide: BN5's
boot, [Other games' ROMs](../multirom/overview.md), ran beside BN6's frames without one). 60 shown
with gaps near 16.7 ms is the GBA's pace;
fewer shown with more played is the loop catching up (a slow machine).
Each line counts those frames ("N never shown") beside the display's
refresh as the system tells it (0 where it does not) and how much longer
a frame lasts than a 60th of a second: "the display at 59 Hz, a frame
lasts a 60th +0.10%" is a 59.94 Hz screen with a frame to each refresh
([The loop's pacing](../engine/frame-pacing.md)). On the Steam Deck OLED in Desktop Mode it showed 60 shown
and played a second, gaps 15-18 ms, after the first layer's first seconds
(27 shown, 52 played, while the layer is made). On the 3DS (`frame_log =
on` in `settings.ini`) each line ends with the heap: its use and its
high-water mark against its size ([The 3DS's memory](../engine/emulation/3ds-memory.md)).

Each line names a frame's dearest parts: "the parts a frame:", up to
eight of a tenth of a millisecond or more, dearest first, each a mean
over the frames played (the picture's conversion, the GBA's screen, the 3D's eyes, the
present's, a screen's own drawing), timed where the code marks them
(`frame_part_begin`/`frame_part_end` in `platform.h`, `frame_log_part`
for a time taken elsewhere). On the New 3DS, where the GBA core runs on
a core of its own, "reads of the game waited while drawing" counts the
reads of the game's memory a frame's drawing made, each of which waits
for the core's next frame, and "the last in" names the part that made
the last of them: a draw that reads the game belongs in the update
(the [3D depth](../engine/stereo.md)'s reads were moved to the frame's
end for it). Where depth lighting ran, the line says its time a frame
and its scale. The 3DS's line also says the GPU's time drawing a frame
(citro3d's `C3D_GetDrawingTime`, beside the main core's, not part of it),
and in 3D a frame's bodies and quads, so a frame held back by the GPU
tells itself from one held back by the main core; "show" is the canvas
put into the GPU's texture by SDL, before the present's own parts.

Each line also says how the core's sound fared: "the sound ran dry N
times, M samples of silence" where the device asked the ring
(`src/emu/emu_sound.c`) for more than it held and was given silence for
the rest, each one a crack heard, or "the sound's buffer N samples at
least", the least it held as a read began. The ring is kept near 1536
samples (32 ms) as a frame's sound is written and the 3DS's device reads
1024 at a time, so a frame late enough for two reads to fall before it
leaves the second short. Then "the longest present" of the second, and
what "the line before" took to say.

A second's means hide a frame by itself, so each line also counts the
frames whose own work (the update, the drawing and the present less its
wait for the refresh) ran past 16 ms, with the longest one's three parts,
and the frames shown late with less work than that, held up by something
the main thread waited for; then the GBA's longest frame of the second and
the longest its core waited for its picture, which mGBA draws on a thread
of its own. They are there for the New 3DS's start menu (issue #897): it
shows 43 to 50 frames a second on the net and 58 to 59 in the town with
the same work a frame on average.

## The 3DS's lines are kept, not written

On the 3DS a line printed goes to the SD card at once, on the thread the
frames are paced on. Measured on a New 3DS (issue #897, 25 November
2026): 11 to 29 ms a line, 19 at the median. So with `frame_log = on`
every second of play showed 59 frames with one gap of 33 ms, and the sound
ran dry two or three times in it: the log drew a stutter and cracks of its
own making, heard by whoever tested with it and by no player. The title,
which waits for no refresh, showed 60 to 61 with gaps to 22 ms.

So the 3DS keeps its lines in memory (`say`, `src/core/frame_log.c`; 128
KB, two minutes of lines) and writes them where the loop is held anyway:
after a second with a frame of 100 ms or more in it (a layer made, a
start), as the room fills, and as the game ends (at exit). A game that stops without ending loses the lines
kept; the other lines of `log.txt` are written as they are printed, as
before, each one a stall of that size where it falls (a song's start, a
layer made). Elsewhere a frame line is printed as it is said, for the
tools that read the log as it grows.

A New 3DS recorded 2,229 ms to write a batch and 105,893 samples of
silence. The standard output stream is line buffered, so even one
`fwrite` can still split the batch at each newline. `flush` drains
that stream first, then writes the batch straight to its descriptor.
It retries interrupted and short writes. Other diagnostics keep their
line buffering.

## A note at a step

A part of the game whose freeze a player reported, and no run here
showed, writes a line of its own where it changes step (`frame_log_note`,
`src/core/frame_log.c`): printed at once, the 3DS's kept lines written
with it, so the last line in `log.txt` names where a game stopped. The
first is AsterLand's counter (issue #933, a New 3DS that froze buying
chips there): `aster: shop N's screen at step 0xSS, R rows, C copies left
to order` each time BN6's shop screen changes step, and `aster: the shop
screen closed` (`counter_log`, `src/world/aster_land.c`). Only with the
frame log on, so a player's game pays the write only when asked to.

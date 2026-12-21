---
type: Design
title: "The PET's start menu"
description: "The PET's start menu of ours (issue #793): BN6's own menu laid out again as one grid of two columns from BN6's own pieces (its buttons, labels, icons, panel, PLACE and EXIT), EXIT its last place, over the field darkened as BN6 darkens it, its list folded so BN6's press counts hold, BN6's menu run underneath to open each entry as BN6 opens it; the owner's calls and four rounds of reviews."
tags: [game, pet, ui]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T01:30:18Z }
sources:
  - id: issue-793
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/793"
    title: "Our own PET start menu: the owner's calls, the settled design"
  - id: bn6-rom
    resource: "Mega Man Battle Network 6: Cybeast Gregar (USA), SHA-1 89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6"
    title: "The PET menu: its BG0 buttons, its icons' OBJs, its panel, PLACE and EXIT, measured"
---

# The PET's start menu

BN6's PET menu is one column of eight rows down to EXIT, and the run
needed a ninth, Forms ([The forms screen](meta/forms-screen.md)). A ninth
row squeezed into BN6's own menu (its column a tile row higher, SELECT
moved off) was built and the owner judged it on sight: it looked wrong. The
owner's call (22 November 2026): a start menu of our own, BN6's pieces
reused and BN6's own screens opened from it, with room to grow. Of three
layouts offered (two columns, one scrolling column, grouped sub-lists) the
owner chose two columns. It is the second of the owner's exceptions to the
rule that a screen BN6 has is driven, never redrawn, after
[the Library](meta/library.md).

## How it was settled

Three rounds of mockups composed from BN6's own frame of its menu, each
reviewed by three players of the series in their own roles: a BN6 pixel
purist, a BN1-6 veteran and a BN6 speedrunner. The owner judged the third,
built: EXIT took a row of its own with nothing left of it, and the gaps
were all different. He also pointed at what BN6's menu shows through it,
the field (measured: BN6's PET takes 16 off each 5-bit channel of the
field's colours, its teal only the backdrop darkened). The fourth round
answered both, reviewed by the three and a visual designer; what each round
changed is in issue #793.

## What it shows

- **The field** as it stood on the map when START was pressed, darkened as
  BN6's PET darkens it, behind everything below the band.
- **BN6's band** with its emblem, as BN6 draws it. **PLACE's name** sits on
  the band's right stripe in the band's navy, its letters BN6's.
- **One grid of two columns**, BN6's 72 x 16 buttons with their labels at
  BN6's 16-pixel pitch, each with its BN6 row icon 3 pixels before it. A
  column holds as many rows as the entries and EXIT fill (six for eleven
  entries), so no row stands half empty; the grid stands in the middle,
  19 pixels from each side. The cursor's row is lit as BN6 lights it: its
  label white and its icon stepped 8 pixels out. Forms' button is Save's
  with Forms' label set from the labels' own letters beside Options'
  (`pet_options.c`), its word's tiles the engine's own and drawn by the
  picture, never loaded into BN6's video memory, where the Chip Folder's
  screens use the tile past them as their blank
  ([The PET menu's labels](../rom/pet-and-second-screen.md)); its icon is BN6's Status icon, the one BN6 shows in
  MegaMan's row for another Navi. Colours' button ([MegaMan's look](looks.md),
  epic #854) is made the same way, its word set from the same letters (C
  and r ChipFolder's, l ChipFolder's, o Comm's, u and s Status's), its
  icon MegaMan's own, his colours being what it opens.
- **EXIT** in the grid's last place, under Save and beside Colours: BN6's
  capsule, its plain body repeated so it spans the cell from the icons'
  column to the buttons' right edge, its letters in the labels' column. It
  pulses white while the cursor is on it, as BN6's does.
- **One strip of HP, ZENNY and BUGFRAGS** the grid's width: BN6's panel cut
  to one frame, each label at its box's left as BN6 has it, each box its
  left end and the right end that holds its digits (HP's BN6's width, room
  for 1000/1000; BUGFRAGS its label's; ZENNY the rest).
- The band, the grid, the strip and the screen's foot stand an equal gap
  apart (13, 14 and 14 pixels with five rows).
- SELECT, a caption only, goes: the band's gap stays clear.

## The order

BN6's own list folded down the left column, then the right:

| Left | Right |
| --- | --- |
| ChipFolder | [Navi Log](meta/achievements.md) |
| SubChip | E-Mail |
| Library | KeyItem |
| MegaMan | Options (Comm's place) |
| Forms | Save |
| Colours | EXIT |

So BN6's counts from ChipFolder hold at both ends: Down 1-3 SubChip,
Library, MegaMan; Up 1-4 Save, Options, KeyItem, E-Mail. New entries go
only in the middle, after Forms and before E-Mail, and none is ever shown or
hidden during a run (Forms with no Cross yet opens to an empty screen).
Colours, the tenth, added the sixth row, room for eleven and EXIT, and the
gaps closed to 9, 8 and 8 pixels. Down 5 is Colours. Up 5 or Right
from ChipFolder is Navi Log, the eleventh entry. On the PET the label
fits as NaviLog, like ChipFolder. Its N is drawn to match the row and
the other letters come from the row labels. A 16 by 16 gold circuit
steps out and lifts with the lit row. Its inks and the field follow the
white in BN6's icon palette through both fades. The same mark lights up on a
completed Emblem. KeyItem alone keeps the key. B returns to Navi Log.

## The keys

- Up and Down walk the folded list and wrap (Colours to Navi Log to E-Mail, Save to
  ChipFolder, Up from ChipFolder to Save). EXIT stays out of it, as out of
  BN6's column, so BN6's counts hold.
- Left and Right hop to the same row in the other column. Right from Colours
  or from the right column goes to EXIT. Left from the left column does nothing.
- On EXIT, Up goes to Save, over it, and Left to Colours, beside it.
- A opens the entry; on EXIT it closes. B and START close, as BN6's do.
- START opens on ChipFolder every time, as BN6's menu does (measured); a
  screen left gives the menu back on its entry.

## Under it, BN6

BN6's menu runs underneath and supplies the button and cursor states
(`src/director/pet_menu.c`, `pet_menu_frame.c`). Each frame the menu takes
input, BN6's cursor is set to the entry's own BN6 row (Forms, Colours and
Navi Log hold MegaMan's, EXIT BN6's 8), so BN6 lights that row and pulses EXIT itself;
the d-pad is ours and never reaches BN6. A on an entry is passed to BN6 on
its own row, so ChipFolder, SubChip, MegaMan, E-Mail and KeyItem open as BN6
opens them, with its sound and its transition, and Library, Options and Save
through `pet.c`'s hook as before; A on Forms opens the forms screen, on Colours the colours
screen (`src/looks/`), on Navi Log the Emblems (`src/core/navi_log.c`). Where
BN6 moves its cursor itself (the menu opened, a screen given back) ours
follows it.

The picture is BN6's own frame of its menu laid out again
(`pet_menu_frame.c`), the way the run already recolours the core's picture
for a liberation's board: the buttons drawn from BN6's label tiles and
palette 15 in VRAM, the icons from their OBJ tiles at the height BN6 gives
each (its bob kept), the strip, PLACE's name (its twelve 8-pixel cells
from x 128 whole: from x 142 a name of eleven letters lost its first's left
edge, "Oran Area 5" read "Iran Area 5") and EXIT copied from BN6's
frame of its panel. The PET keeps one field per visit. On the frame
the map opens the menu, BN6 still shows the map. Render that frame even
if START cuts fast forward short. Darken it by 16 per channel once,
after the town's tint where present. Returning from ChipFolder briefly
passes through a black map frame. Keep the original field through that
return. The old expiry could replace it with a single colour sampled
from the backdrop (#1326). Until
0.24.1 the map's picture was kept every other frame, 150 KB copied for a
menu opened once in a while. The picture reads nothing of the game as it is
drawn: the game's mode, BN6's menu's state and, while the menu is up, its
label tiles, icon tiles and palettes are read after the game's frame
(`pet_menu_see`), since a read while drawing waits for the next frame where
the core runs on its own thread ([The core on its own thread](../engine/emulation/thread.md),
Nothing drawn reads the game; issue #897).

What the picture costs matters where the GBA's own picture is drawn on the
same processor core, the New 3DS's: with the menu up a frame drew for 11
ms there against 5 on the map, and 43 to 48 were shown a second
(`log.txt`, 25 November 2026). Three whole frames were moved a frame: the
core's into the picture, the picture again for the menu to read BN6's
pieces from, the kept field over it. While the menu covers the frame
(`pet_menu_covers`) the picture takes the band's rows alone, the menu
takes its pieces' part straight from the core's frame (`pet_menu_under`:
columns 128 on, rows 24 on), and the field's is the one whole copy left.
That is exact because nothing else edits the picture then: the board's
tint, the dark way's mark and a Glitch layer's frame go by the map alone,
and the town's hour is 0 in the PET.

Once the menu stands still, BN6's own picture of it is not drawn again
(`pet_menu_unshown`; where the GBA's core has a thread of its own, the New
3DS and the Vita). Ours is drawn from the game's memory (the buttons, the
icons and their bob, the lit row's ink) and from BN6's band, panel, PLACE
and EXIT, which stand as they stood, so the game's frames run without
their picture and the last one drawn is kept: once the menu has taken
input for 40 frames (PLACE's name typed out) and BN6's panel has stood the
same for 8 pictures, and not while the cursor is on EXIT, whose capsule
BN6 pulses. The state says `petpicture kept` or `live`. What stands still
that moved before is the field seen through the band, and nine pixels at
EXIT's corners: the field under the menu stood already, kept from the map.
BN6 draws the map name on BG0, where the menu's strip would cut it
in two. Hide BG0 on the map while START is down (`pet_menu_label`)
and restore it on the next frame. BG0
holds BN6's chat box too, and START opens no PET in a chat: with a chat
box open BG0 stays drawn. Before that, START held through a talk took
the box away and left the mugshot and words on the floor (issue #1017,
`tests/scenarios/chat_box_start.py`; the state's `bg0 shown` or
`hidden`).
The reason is the New 3DS on the net: mGBA draws the GBA's picture on the
main processor core, BN6's PET screen over a layer's floors and backdrop
is a dearer picture than over the town, and with the menu up on a layer
half the frames' own work ran past a refresh, 45 to 53 shown a second
where the town showed 60 (`log.txt`, 25 November 2026). BN6 loads the Status icon for Forms because the engine grows BN6's
lists of the menu's icons by a ninth, resting under the screen
(`pet_menu_install`; [The PET and the second screen](../rom/pet-and-second-screen.md),
the PET menu's icons). It stands while BN6's menu takes input, closes, fades to
an entry's screen or comes back from one; while BN6's slides in the first
frames are BN6's own, and the strip waits until BN6's panel is in its place.
In the Net Square the PET's menu stays BN6's own ([The PET in the Square](../online/square/pet.md)).

## Not yet

- The longest place name a run prints measured against the band's stripe
  (about 100 pixels, 12 letters), held by a test.
- BN6's held-key repeat matched at the list's ends, and the frames from
  START to the folder measured against BN6's.

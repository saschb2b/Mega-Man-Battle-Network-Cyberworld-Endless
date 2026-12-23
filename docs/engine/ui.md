---
type: Style Guide
title: "The PET's screens: Battle Network's rules"
description: "BN6's PET screens' rules measured from Gregar (band, windows, information box, cursor, motion, keys, letters, colours) and what the engine's own screens (the Jukebox, Options and its pages and scene, Trade Central) take from them through `pet_look.c`."
tags: [engine, ui]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T07:14:05Z }
---

# The PET's screens: Battle Network's rules

Start with the [PET Design System](../design/) to find parts by task.
The [UI Atlas](../devtools/ui-atlas.md) connects their rules to actual frames,
renderer functions and callers. The measurements and owner’s decisions
here remain the reference when an example drifts.

The screens the engine draws where BN6 has none ([Fidelity](../game/fidelity.md), The
PET's look) follow the rules below, each measured from BN6's own screens.
They were captured from Gregar running headless on 23 October 2026: the
PET menu, ChipFolder and its SELECT pop-up, the folder editor, its Pack
and its SORT pop-up, SubChip, the Library's two pages, STATUS, E-Mail,
KeyItem, the NaviCustomizer and its Yes/No, the Custom screen, a Chip
Trader's Yes/No and the battle's RESULT (`tools/play.py` on a layer;
RESULT from a romlab state). Colours are numbers read from those captures;
nothing of BN6's pictures is kept in the repository.

Not measured in this pass: BN5's screens (its ROM has no state at its PET
here; that it follows the same grammar is assumed), BN1-4's (not studied),
a shop's and the Request BBS's lists, and the PET menu's own slide in
and out.

To measure again: `python3 tools/play.py start NAME -- --scene emu`, then
`do NAME "mash B 400; press START; ..." --keep DIR` keeps each frame.

## A screen's parts

| Rule | Measured from |
| --- | --- |
| One band across the top, the screen's name in heavy white capitals, two stripes running off to its right | Every PET screen |
| A screen opened inside another takes the band over with its own name; there is no breadcrumb | CHIP FOLDER becomes FOLDER EDIT; STATUS opens NAVICUSTOMIZER |
| The band's right end holds one thing or nothing: a count in a pill, or one key's hint | FOLDER EDIT's `30/30`; E-Mail's `START:SORT`; nothing on the rest |
| Lists sit in windows: a navy field in a cyan frame, a scroll track at the right when the list runs on | Folder editor, Library, E-Mail, KeyItem |
| A window's band names its page; a green arrow at the band's end where L or R turns to the next, none where there is no page | Library: `StdChip ▶`, `◀ MegaChip ▶`; folder editor's `▶` to Pack and Pack's `◀` |
| One information box says what the cursor's item is, in one to three lines, labelled INFORMATION (KeyItem's tag beside it) or NAVIGATOR (MegaMan's face) | KeyItem: "It's your PET--your PErsonal Terminal. MegaMan's in here."; NaviCust: "RUN?", "OK" |
| A small choice opens as a pop-up window, its label in small capitals on a cyan strip | ChipFolder's SELECT (EDIT, EQUIP, CHG NAME); the folder editor's SORT (seven keys) |
| A count stands in a navy pill outlined in light green | FOLDER EDIT `30/30`, Library `12/200` |

## Motion

| Rule | Measured from |
| --- | --- |
| Leaving a screen fades it to black over about 16 frames, a few frames of black, then the next screen fades up from black over 15, in the GBA's sixteen brightness steps | The PET menu to KeyItem, a frame at a time |
| The list's orange arrow never stands still: one pixel right, back, two right, six frames each, an 18-frame round | KeyItem's cursor, a frame at a time |

## Kinds of element

The cyan window says "a list". Everything else on a screen is another
kind, each with its own look:

| Kind | Look | Measured from |
| --- | --- | --- |
| The list | The cyan window round a navy field, one a screen | KeyItem, E-Mail, Library, folder editor, ChipFolder |
| A chip | The chip card: grey (198, 198, 214) in an outline (74, 99, 115), a light rim (222, 222, 222) along its top and left, its top left corner cut, the picture in a dark frame (41, 41, 41), code, element and power on the dark under it, the description in ink, the contacts' gold in columns of two along the foot | The Library's and the folder editor's card |
| A thing to press | A pill: cyan (66, 198, 231), a light row (107, 222, 255) along its top and upper slants, blue (16, 140, 239) along its foot and lower slants, its ends pointed, 15 tall | STATUS's Attack, Speed, Charge; SubChip's items |
| The one action | A button: bright green (16, 231, 41) in a light grey edge (206, 222, 239), a dark shade (41, 132, 148) under it | NaviCust's RUN! |
| Words that explain | A flat panel: dark green (0, 123, 74), corners rounded two pixels, no frame; white letters | SubChip's description |
| A value or a picture | A slot: navy (16, 99, 107) in two pixels of white | STATUS's HP and MegaMan |
| What is one's own | Orange corners: an L at each, dark outline (214, 107, 0), orange (255, 173, 16), lit (255, 206, 24) | ChipFolder's EQUIP folder |
| What the cursor's item is | The information box | KeyItem, E-Mail, NaviCust |
| Who speaks | The NAVIGATOR box: the information box labelled NAVIGATOR, MegaMan's face (40 x 48, 3 in and 8 down) on its left, his words on the white page beside it in the chat font, 59 tall | E-Mail ("Looks like you've got mail!"), STATUS, NaviCust's "Quit the Navi Customizer?" |
| A question | In BN6's chat box or the NAVIGATOR box: the question, then Yes and No at the third line, the green triangle before the one chosen; a machine asks faceless | A Chip Trader's "Insert 3 BtlChips?"; NaviCust's quit |

## Keys

| Rule | Measured from |
| --- | --- |
| A takes, B goes back a level; neither is ever shown | No PET screen captured names A or B |
| START sorts with no word of it where the list shows its order | The folder editor's SORT pop-up |
| One screen names its key: the one that does something a player would not guess | E-Mail's `START:SORT`, the key white, the action orange |
| A screen that waits for a press says so in words | RESULT's `PRESS (A) BUTTON` |
| Yes and No are asked in the chat box: both words in the chat font, the green triangle before the one chosen, neither coloured | A Chip Trader's "Insert 3 BtlChips?"; "Quit the Navi Customizer?" |

### Clear title stripes

The owner asked on 20 December 2026 to keep the diagonal stripes clear.
The measurements above describe the original screens. For our own PET
screens, keep the heading for identity. Place a count beside the title
only if it ends before the stripes. A live score reserves its width
with `look_band_space`.

The cursor selects a request. Mr.Prog describes that row, then asks
Yes or No in the same space. The Navi Log's page arrows belong by
the page name, and a mark for each page on the window's lower frame.
PIN or CHAT belongs with the Navigator's goal. Both
screens use the usual confirm and cancel inputs without a legend.

A shortcut a player has little reason to guess stays visible. Put
Manage by the selected run's details, Jack In beside setup information,
Navi Log by the run record and Go Home below the reconnect timer.
`control_tag` uses the last device's current binding in a compact tag.
Its action and touch target travel together. The Den's replay choices
appear at the foot of the result when they become available.

[Xbox's navigation examples](https://learn.microsoft.com/en-us/gaming/accessibility/xbox-accessibility-guidelines/112)
show Sea of Thieves keeping confirm, back and page changes consistent
and putting prompts on the active window.
[SpecialEffect's action examples](https://specialeffectdevkit.info/gameplay/5_information/5_2_action_information/)
show how a control reminder follows a change of binding. At 240 by 160
the existing information strip has room for a shortcut without taking
a line away from the description.

### Device glyphs

Use the shape of the current binding. A keyboard A sits on a square
key. A controller A sits on a disc. A PlayStation cross and the letter
X have different marks. The controller preset, swaps and the last input
device all feed the same lookup as Controls. Controls itself previews
the mapping being edited, including the second slot, before applying it.
Unknown bindings, stick directions and numbered joystick buttons keep
their names. No glyph changes which input the player must press.

[Kenney's Input Prompts](https://kenney.nl/assets/input-prompts) supplied
the silhouettes and symbols. The [art sources](../code/third-party.md)
include only the selected vectors. The game draws the adapted pixels
directly, using the PET font for letters. The full face uses eleven
pixels inside a dark edge. A live timing cue lifts and turns gold.
The small cut occupies seven lines beside an action in the existing
information strip. The result offers Save video here, and Records uses
the same position for Navi Log. During export the strip gives progress
and Cancel.

### Display density

The field still fits the whole 240 by 160 picture. The owner asked for
extra precision in the engine's own screens on 20 December 2026.
A PET panel or a mapped glyph can start a finer drawing grid partway
through a frame. Draw the field once, copy it across at whole scale,
then continue in order. A later window, fade or cursor still covers
what came before. A frame without these elements skips the extra pass.

Keep layout and taps in the same logical coordinates.
[SDL's drawing scale](https://wiki.libsdl.org/SDL2/SDL_RenderSetScale)
lets the panel use those coordinates. Inside a label or button the
renderer positions strokes in individual texels. The small labels
use seven rows of letter design in the old five-row space. Body text
joins diagonal strokes from the player's chat font. Word wrapping
keeps the original advances. The courier uses thin row dividers.
A counted emblem fills its underline in proportion to the goal.

At least two output pixels per game pixel on both axes are needed.
Use a whole density from two to four, preferring a divisor of the
display scale. Reuse the sharp-fill target where it fits. The density
budget limits the page to one megapixel. On PSP and 3DS, during smooth
motion blending, on a software display or when the target is unavailable,
keep the native page. The second screen keeps its own drawing surface.
Headless display checks can use a software renderer to exercise the
larger grids. Compare whole `--screen-shot` frames at the actual display
sizes. A `--shot` capture measures the logical canvas.

### Keys in play

The owner's call on 15 December 2026 applies to new screens and to
prompts touched during a rework. Show the input where the player is
already looking. Keep the playfield clear of instruction boxes.

On 21 December the owner extended this rule to every new design and
revision, including menus and minigames. Leave ordinary navigation,
confirm and back implicit. Never add a bottom strip of controls.
If a player needs a cue, anchor the live binding to the object, actor
or destination that takes the input. Move it with focus and hide it
as soon as the action is unavailable. A shortcut that changes a whole
set belongs with the set. Keep existing PET descriptions and scores
for their own purpose. In [Net Tag](../game/netcafe.md#the-room)
the key sits on the chosen crossing and clears when the race starts.

- **Movement.** Reuse the PET arrows in `pet_look.h`. Anchor them to
  the moving actor, on the sides it can go. The handling and drawing
  share a single check. In [Pond Rally](../game/den-minigames/games.md#pond-rally)
  the middle lane shows both arrows. The top has only Down, the bottom
  only Up. Hide them during a wipe, lane change, burst or result.
  The bound fire key appears at the muzzle when a shot is possible.
- **Timing.** Put the bound key at the target. In Gem Dig, marks converge
  under the pick, the key lifts and lights during the scoring window and
  clears on the first tap or when the window closes. A colour change alone is easy to miss.
- **Hotkeys.** A compact key face belongs beside the action in a menu
  or at the target in play. Use `controls_prompt.h`
  and measure the result. Take the live Controls binding for the last
  device, including remaps. A bare A in a sentence can be a chip code.
  On a PET page with an existing description, `control_info` reads
  `{A}`, `{B}` and `{<>}` as key faces and page arrows.
- **Review.** Play the approach, the unavailable state, the first
  legal frame, both extremes and the return. Check moving poses at
  240x160 with a pad and a keyboard. A held key must never confirm the
  next choice. Keep the score, moving actor and focus clear throughout.

## The cursor and the one action

| Rule | Measured from |
| --- | --- |
| In a list, the orange arrow at the row's left; the row keeps its colour | KeyItem, E-Mail, folder editor, Library |
| The PET menu lights its button instead of an arrow | PET menu |
| A choice, or the one action on a screen, takes the green triangle | Yes/No; NaviCust's `▶ RUN!` |
| The one action is a button: bright green, heavy white capitals | NaviCust's RUN! |

## Letters

| Use | Letters | Measured from |
| --- | --- | --- |
| A screen's name | Heavy capitals | Every band |
| A label | Small capitals, white | INFORMATION, NAVIGATOR, SELECT, SORT, BUSTER; the PET menu's HP, ZENNY, BUGFRAGS (heavy) |
| A list's lines, the information | The chat font, mixed case | KeyItem, E-Mail, the info boxes |
| A chip's name | The bold battle font | Folder editor, Library, Custom screen |

## Colours

| Role | RGB | Where |
| --- | --- | --- |
| Band | 0, 123, 49 | Every band |
| Body | 8, 189, 115 | The screen under its windows |
| Window frame | 107, 222, 255 / 66, 198, 231 / 16, 140, 239 | Light edge, band, blue edge |
| Window field | 16, 82, 107 | Lists |
| List letters | 247, 255, 247 on a 33, 115, 140 shade | Lists |
| Information | 74, 231, 115 box, 247, 247, 247 page, 66, 57, 57 ink | KeyItem, E-Mail |
| Cursor | Orange arrow (255, 173, 16 body) | Lists |
| Choice | 57, 255, 0 body, 115, 255, 74 light, 33, 165, 33 outline | Yes/No, RUN! |
| Page arrow | 74, 198, 16 body, 189, 231, 132 light, 8, 165, 0 dark | Library, folder editor |
| Count | 16, 82, 107 pill, 173, 255, 189 outline and digits | FOLDER EDIT |
| The one action | 16, 231, 41 | RUN! |
| A key's action | 247, 173, 33 | E-Mail's SORT, nowhere else |

Orange is the cursor's and E-Mail's SORT; green triangles are choices.
A colour carries a role, not decoration: E-Mail's sender in cyan, NEW on a
new mail, a chip's code in yellow.

## Ours

What the engine's screens take from these rules (pet_look.c draws the
parts: `control_tag`, `look_arrow`, `look_choice`, `look_cursor`, and
the kinds `look_window`, `look_card`, `look_pill`, `look_button`,
`look_panel`, `look_slot`, `look_corners`, `look_info`):

- The cyan window for a list only: the Jukebox's songs, Options' lines,
  the spares list, the controls screen's keys, SAVES' saves. Its chip as
  the Library's card (the spares list, the chip trade, the chip come
  marked by EQUIP's corners); the song playing, the statistics' words,
  and the reconnect wait in
  SubChip's flat panel; Trade's Deal and No deal, SAVES' comparison's and
  result's and the gate's buttons as pills, the one under the cursor as RUN!; the gate's
  field a slot. The second screen's body stays one window: it is that
  screen's one content.
- The Library ([The Library, a page per entry](../game/meta/library.md))
  is BN6's Library itself, measured pixel for pixel from a capture of
  it (`library_draw.c`): no rails but the foot's, the card 80 x 134 from
  (7, 17) with its cut corner, hole, grip and contacts, a Mega's cyan and
  a Giga's pink, its description in the game's own three lines, each
  letter in a cell of 8, 16 apart, shaded a pixel right and below; the
  cyan panel from the card to the screen's edge, the navy field 130 x 114
  of seven rows, the list's letters in 8-pixel cells from the ROM's font
  with the shade (33, 115, 140) (`text_draw_cells`), the stars with
  their shadows, the scroll bar's capsule. The entries (BN6, BN5, BN4)
  are tags on the band, the one shown lit with its count; the pages turn
  by BN6's keys (Left and Right through an entry's classes and on to the
  next entry's, L and R the list a screenful, START leaving as B). The
  count in its pill, light green on navy as FOLDER EDIT's and gold where
  the class is whole, a row as BN6's (number, icon, name, the rarity's
  stars; `??` for a number never filled), the entry's whole count at the
  band's right end. The one screen of ours that stands where BN6 has one.
- The sparring HeelNavi's screen in Lan's HP ([The Virus
  Battler](../world/level-design/virus-battler.md), Practice at home): the
  Jukebox's list, one window whose band names the series shown between
  the Library's page arrows, a round a row (its number, its pair, its
  mark this visit in small capitals, WON gold and LOST or DRAW dim), and
  under it BN6's NAVIGATOR box with the HeelNavi's face and words,
  labelled HEELNAVI; the cursor held still and faded until A would fight,
  as the reward pick's.
- [DIVE GIFT](../game/reward-pick.md#dive-gift) puts the preview beside
  the three choices. The chip uses the Library picture on the Navi Log's
  short card. HPMemory and programs use a recessed field for modules
  and the NaviCust grid. Show the mapped R shortcut below the whole
  list while available. The Navigator gives way to Dive Support for
  the odds and Yes or No, with the original choices still in view.
- The other reward picks ([the reward pick's screen](../game/reward-pick.md))
  are the Library's layout, BN6 having no screen for a pick of one among
  several: the row under the cursor on the Library's card at the left
  (`library_card_face`, a chip's code at its head's foot as the folder
  editor's card sets it; a program's shape in its colour where the
  picture stands), the choices in the window at the right, a chip's
  code in its own column, the draft's BugFrags a row under them,
  KeyItem's INFORMATION box under the window with the description (a
  program's part on its tag), the pick's name on the band. What MegaMan
  holds of a choice is BN6's shops' ITEMS box, measured from the chip
  shop's and the NaviCust shop's (navy 41, 99, 140 edge, white frame,
  slate 90, 148, 173 strip, cells 189, 231, 239 and 214, 247, 255 by
  turns, codes orange 239, 148, 0, a count in a navy cell under each),
  on the card where the Library's words stand. A and B unnamed; the
  orange arrow on the window's edge.
- The [ROUTE screen](../game/ways-on.md) holds a row per way on the
  portal. Its title stays clear. NEXT ACT and REVISIT AREAS appear
  when there is a second page. The inactive tab shows its mapped key.
  The dark selection, gold plate and orange arrow move together. The
  name and price share a line, with the stops below where they fit.
  A spark follows the gold trace in STATUS's slot to the guardian
  marked by EQUIP's corners. On a revisit it runs home to the blue
  ring. The NAVIGATOR strip carries the page marks and HP above
  MegaMan's read. A and B go unnamed.
  `fork_link.c` samples the field spiral once and updates a 56×32
  texture every four frames, immediately on a change of kind or a
  Glitch tear. The memory path draws the same pixels in runs.
- The Battle Lab's builder ([the Battle Lab](../game/battle-lab.md), The
  builder's screen) is Options' kin laid over BN6's own battle, held
  still with its field up: the field, the foes and MegaMan are the
  game's picture, not ours. Its pages FOES, FIELD, STAGE and SETS as
  Options' tabs on a band across the top; on FOES, STAGE and SETS a
  green panel over MegaMan's side, where BN6's Custom screen stands in a
  battle (the page's list in a window, SubChip's flat panel for what the
  cursor's item is, BATTLE! as NaviCust's RUN! with the green triangle,
  the count of foes set after it); on FIELD a strip under the tabs
  alone, all eighteen panels in sight. EQUIP's orange corners mark BN6's
  own panel under the cursor, a value Left and Right turn stands between
  Options' small orange arrows. It takes BN6's Virus Battler's flow: a
  family picked from the list, then set down on a panel by a cursor.
  B goes back a level on every page and, at the page's own place, asks
  "Leave the Lab?" in the information box as Options' START asks, Yes
  chosen as NaviCust's quit opens.
- No A or B hints: the Jukebox, Options, the statistics question, Trade
  Central's two screens and the emote strip show none.
- In a run the PET's start menu is ours ([The PET's start menu](../game/pet-menu.md)):
  BN6's own menu laid out again as one grid of two columns over the field
  darkened as BN6 darkens it, with a gold circuit icon (the buttons from its label
  tiles, its icons, EXIT the grid's last place, its panel cut into one strip,
  PLACE's name on the band's stripe), the cursor lit and EXIT pulsed by BN6
  itself, its cursor set to ours.
- The forms screen ([The forms screen](../game/meta/forms-screen.md)) is the
  folder editor's two windows side by side, CROSSSELECT's five and the
  spares, each row CROSSSELECT's own art from the ROM (in colour among the
  five, grey among the spares, its "chosen" palette while taken up, as
  CROSSSELECT colours its rows), A taking a Cross up and A on the other
  side swapping, as the folder editor swaps; the count of CROSSSELECT's
  rows in FOLDER EDIT's pill; the Souls a page of their own, its tags on
  the band as the Library's entries; KeyItem's INFORMATION box under
  them.
- The colours screen ([MegaMan's look](../game/looks.md)) puts BN6's own
  MegaMan in STATUS's slot, his chat face in the NAVIGATOR box's outline
  over his body, each in its palette as the look makes it, the body on a
  loop (walking round all eight ways, then his battle stance and
  attacks); beside it the list in its window (LOOK A on its band, the
  look worn between Options' pointers, each channel's colour in a swatch
  framed white) and the palette's window, its short name between the
  Library's green arrows, its sixteen colours a 4x4 grid with PLAIN under
  it, EQUIP's orange
  corners in the cells' gutters the grid's cursor (a grid has no row for
  the arrow; the list's arrow held still and dim meanwhile) and a white
  frame the colour worn, as STATUS frames its slot; a locked palette
  dimmed with LOCKED in PLAIN's place; ChipFolder's SELECT pop-up for a
  look's copy (SELECT on its band, its rows in capitals), its question in the INFORMATION box with Yes and No behind
  the green triangle, No chosen. The green arrows flank the palette.
- Options shows DEFAULT with the information for the page it resets.
- The [Jukebox](../game/pet.md#the-jukebox) leaves the band to its title.
  The owner found the count and mode hard to read across its stripes.
  The left panel shows collection totals while browsing, then the current
  recording and its meters. The mode stays below that panel with its
  START key. The whole control takes a tap. It is absent from an empty
  collection and the den's song picker.
- Pages turn by L and R under green arrows: the Jukebox's sections,
  Options' three pages (Display, Audio, Game: no hub above them, as
  Valhalla's tabs and Forza's LB and RB turn,
  [Settings screens elsewhere](settings-screens.md)), the emote strip's
  two pages. Options' pages are tabs in a row over its list: STATUS's
  cyan pills, the page shown lit as NaviCust's green RUN! (as the gate's
  and SAVES' buttons light the one under the cursor), each named in a
  screen's heavy capitals, the Library's green arrows at the row's ends
  with L and R in a hint's small capitals as BN6 names START in
  START:SORT, each tab a tap's place (the owner's call, 2 November 2026:
  one name between the arrows did not say there were other pages, nor
  which key turns them; Valhalla's tab row with its Q and E, Forza's LB
  and RB).
- SAVES' home is Options' kin (the owner's call, 15 November 2026, over
  a list and a hub, [Save screens elsewhere](saves-screens.md)): its
  pages CLOUD, CODE and FILE as Options' tabs (`look_tabs`), L and R
  between them; THIS DEVICE's strip in SubChip's slim box; each page's
  lines in the cyan window, a value between Options' orange arrows, the
  arrow on the line under the cursor; KeyItem's information box under
  them, what the line does and how its page stands; `START:UNDO IMPORT`
  by the information box like START:DEFAULT, its question and Turn on's, Unlink's and
  Delete's in the box, Yes and No behind the green triangle, No chosen.
  Its comparison and result keep their pills. Drawn in the engine's
  pixel font, as it opens before a ROM is read.
- The JACK-IN SETUP is Options' kin (the owner's call, 5 November 2026):
  its pages RUN, HELP and EXTRAS as Options' tabs (`look_tabs` draws
  both), L and R between them, START:JACK IN on the information box; each page's
  rows and their values in the window, three in sight and the rest
  scrolled, the helpers and the extras each On or Off as Options' lines;
  the row under the cursor in the information box (in three lines at
  most, a folder still shut said only where its line fits whole); NEXT at
  each page's foot and JACK IN! at the last's, as NaviCust's RUN! with
  the green triangle before it; and what the last run opened marked NEW
  as E-Mail marks a new mail (orange capitals over dark red, measured
  from it).
- The run's summary ([Run summary screens elsewhere](summary-screens.md)) is
  Options' tabbed PET grammar (`look_tabs` with RESULT and RECORDS, turned
  by L and R or Left and Right, B returning from RECORDS, A and START
  stepping RESULT -> RECORDS -> title, an orange NEW mark on the RECORDS
  tab when unlocks or a new best wait): RESULT puts the cause of defeat
  (or victory) first in a hero showcase — STATUS's white-framed slot on
  the left with the killer guardian's mugshot (or a 1:1 battle snapshot
  centred on the killer enemy for viruses and mugshot-less foes, or
  MegaMan with EQUIP's corners on victory) beside a navy dossier naming
  the outcome tag, fight kind, bold culprit name, area and remaining HP
  bar — followed by a three-column telemetry strip (Reached, Viruses,
  Navis; or Reached, Crew, Board on a weekly dive, issue #769) and
  MegaMan's full-width NAVIGATOR box with run modifiers (`HELP`, `OFF`,
  `THREAT`) in a header `look_tag`, keeping the top band clear of stripes.
  RECORDS pairs Library and Best (`This week` on a dive) cards over the
  run's `NEW` unlocks (or the run's Folder, Form and Net loadout when
  nothing unlocked) and the `INFORMATION` box with the run's `SEED` in its
  header `look_tag` and the closest goal on its page. Like BN6's RESULT it
  waits for A, without naming A. After a short net is won it comes up in
  the middle of [the net's last scene](../game/base-camp.md#the-short-nets-end),
  over the darkened lab, and the best layer on RECORDS runs on past 10
  while the rest of the card goes out.
- Over a battle's field, a crewmate's name and HP stand beside his
  MegaMan as BN6 writes an enemy's HP under it, in BN6's own digits; BN6
  places one label per actor and never stacks actors in a column, so
  ours takes the first spot (under the feet, in front, behind, over the
  head) that covers no MegaMan, no other label and none of BN6's own
  pieces (the HP box, the emotion window under it, the gauge, the chip
  name at the foot), and stays on the player's half of the picture
  ([Who is who on a party's field](../online/shared-dive.md), issue
  #886).
- A list's line keeps its colour under the cursor (Options).
- Yes and No as BN6 asks them: the statistics question.
- The layer's map (`director_map.c`, `director_map_art.c`): on SELECT, a PET screen naming the layer's area directly on the band in heavy capitals (`look_title`, no redundant "NET MAP" word) over a full-body cyan beveled viewport (`look_box`); on the second screen, the same viewport seamless inside `second_frame`'s body. No bottom text legend: every marker carries a self-signifying pixel-art silhouette (Navi crest with facing pip, golden warp diamond, medical `+`, Zenny `Z`, miniature Battle Chip card, horned boss crest, `!` beacon, ProtoMan's visor, round crew/diver rings, faceted Mystery Data crystals) and sensed-but-unseen services show a holographic glyph inside a pulsing scanner reticle, over a calm world-locked cyber grid and biome-tuned 3D extruded floor panels with stairs, arrow lanes, teleport and arrival pads, an animated energy-trace way on, and a tucked Mystery Data count pill in BN6's chat font (`look_text`).
- The second screen's HP, ZENNY and BUGFRAGS named as the PET menu
  names them.
- MegaMan speaks in the NAVIGATOR box (`look_navigator`, his face from
  the ROM): the chip trade asks "Lan,trade our FireBrn1 F for Beta's
  MrkCan1 M?" with Yes and No there, waits, and tells what came, where
  pills and a caption stood. The statistics question is asked in BN6's
  chat box, faceless as a machine's, its explanation in the panel above.
  Options' note is KeyItem's INFORMATION box, in the game's own voice as
  KeyItem's are; its START asks in the same box, Yes and No on its last
  line behind the green triangle, faceless as a machine asks.
- A picture of what a setting does sits in STATUS's slot (navy in two
  pixels of white, where STATUS shows MegaMan): Options' Display page
  puts BN6's own battle in its information box where KeyItem's box holds
  its tag, the slot the box's height, INFORMATION over the page beside
  it, at its own pixels, staged for the line under the cursor and run through the
  display's settings (`showcase.c`, `options_scene.c`), Valhalla's list,
  description and picture on a PET (the owner's call, 2 November 2026,
  over three layouts that stepped the panel aside: none showed a
  setting's effect where it is chosen).
- Each screen fades up from black as it opens (`look_fade_in`), and the
  arrow steps as KeyItem's (`look_cursor`): the Jukebox, Options and its
  pages, the statistics question, Trade Central. They
  close at once; BN6's fade out is not done yet.
- START opens Trade Central's SORT pop-up, as the folder editor's: the
  keys in a small window, A sorts, B leaves it.
- No Done lines: B leaves Options, as every BN6 list, which opens again
  on the page and line it was left on. The controls screen keeps its
  Done, which keeps the keys set, as NaviCust's RUN! runs the program.
- Words that explained the screen are gone ("Pick a song and press A.",
  "Spares: the copies your folders don't hold"); what the cursor's item
  is stays in the information box.

Kept where BN6 has no screen like it: the controls screen's keys line (a
remapping screen: what Enter, Backspace and Tab do there is its content),
and the ROMs screen's and SAVES' words (before a ROM is read, in the
engine's pixel font). On phones the rows and buttons are the tap targets;
no hint says so.

### Arriving on the Net

On an [act's first layer](../game/progression/structure.md), the area
name comes into focus between two traces. A light runs out from the act
and back in towards the guardian. The motto sits below the name in the
PET's chat letters. Long names such as Robot Control Comp use narrower
letters so the title still stands out.

The moving wave from [ROUTE](../game/ways-on.md#the-way-taken) marks a
signal [MegaMan hasn't identified](../game/meta/what-megaman-knows.md).
It keeps moving beside a rumoured name. Once he has met that guardian,
the name stands still in white. Return costs and clear times use the
same space without a wave. A side route with nothing to show there
closes the strip below its motto.

`cinema.c` draws the card. The native canvas reuses the settled card as a
texture and draws the live wave over it. The arena door keeps its save in
the lower bar.

### The Data Capsule

[What happens on the map](../game/data-capsule.md) is told in one box at
the picture's top centre (`src/director/capsule_draw.c`). A dark pixel all
round keeps it apart from any floor, the line inside that has the news'
colour, and its ground is `LOOK_NAVY_LO`. The corners' rows stand in by
5, 3, 2, 1 and 1 pixels: round ends on the 15-pixel line, and the same cut
on the taller shapes. What it holds stands in by 6.

A line has its words in the pixel font, a heading before them in gold
small capitals, a value after them in gold. A mint check marks a save, a
note a song, a stroke with a dot a loss. An alert has a socket of 23 x 22
at (6, 3), then the heading over the name, and at its right end the
button's face over what it does. On touch screens TAP stands there.

The song's level is three columns over dim ones, so a quiet moment still
reads as a meter and not as dots after the note. At rest the capsule keeps
to the plain grid: the [finer one](#display-density) copies the picture
each frame, and a song would ask for that the whole run long.

---
type: Feature
title: "Polished by play"
description: "The Liberation Missions played whole from the fork to the prize in December 2026 (acts 2 to 6, BN6's and BN5's areas, MegaMan alone, a Soul's Navi, a Cross, ProtoMan): the faults a player meets, what was fixed and what was left, and why."
tags: [game, liberation, bn5, playtest]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T16:40:00Z }
sources:
  - id: played
    resource: "The missions played headless through tools/play.py and tools/cw.py, 6 December 2026: the seeds and setups in Played below, BN6's ROM alone and with BN5's beside it"
    title: "The missions played"
  - id: code
    resource: "src/director/liberation.c (lib_exit_shut), liberation_boxes.c, liberation_draw.c, liberation_battle.c, liberation_words.c, liberation_sound.c, liberation_bonus.c, liberation_save.c"
    title: "The fixes as built"
  - id: scenarios
    resource: "tests/scenarios/liberation_quits.py, tests/scenarios/liberation_team.py (cleared/by-a-teammate)"
    title: "The scenarios that hold them"
---

# Polished by play (December 2026)

The polish pass of issue #1023: the missions played whole, headless
through `tools/play.py`, from the ROUTE fork to the prize or the failure,
looking at what a player sees, hears and reads on each step; then the
faults fixed from the one a player feels most. The board's making
([its generator](../generator.md)) and its numbers ([the board's
HP](board-hp.md), [the par's prize](par-prize.md)) were other lanes',
and what was found there is handed on below rather than changed.

## Played

Each mission from its opening to its prize or its end, through
`tools/play.py` by hand, and the longer ones by a scratch driver over
`tools/cw.py` (the board's `next` command for the panel, each battle
won by the dev menu, a picture at each new step); the autopilot was
tried too, and lost act 5's Surrounded panels by time up.

| Mission | Act | Area | Team | Ended |
| --- | --- | --- | --- | --- |
| seed 5, `--run-depth 5` | 2 | Oran Area (BN5's look) | MegaMan alone | ShadeMan deleted, the prize |
| seed 5, `souls=3` | 2 | Oran Area | MegaMan and Colonel or ShadowMan, picked | the team's turns, a teammate struck down |
| seed 2, `--run-depth 8`, HeatCross | 3 | CopyBot's Comp (BN5's look) | MegaMan and HeatMan | ShadeMan deleted by HeatMan: no prize (fault 1) |
| seed 1, `--run-depth 11`, BN6 alone | 4 | BN6's area (the PET's look) | MegaMan alone | GroundMan deleted, the prize |
| seed 1, `--run-depth 14`, `souls=64` | 5 | the Undernet (BN5's look) | MegaMan and ProtoMan | ShadeMan deleted by ProtoMan, the prize |
| seed 5, `--run-depth 17`, `souls=63` | 6 | BN5's look | four of six Souls' Navis picked | deleted by Colonel: no prize (fault 1) |
| the quit probes, below | 2 | Oran Area | alone, Colonel | each step quit and continued |

Besides: START opens the PET over the command window and in the
Darkloids' phase, and the board waits under it and goes on as it was; B
closes the window; L's view, R's switch and SELECT as before. BN6's
"Layer N" at the bottom right is its own map label, drawn whenever
MegaMan stands still, as on every layer.

## Fixed

Ordered by what a player feels most:

1. **The prize lost to a teammate's win.** A board won by a teammate's
   battle on the Darkloid (HeatMan's, Colonel's) left for the next layer
   the moment the tally was said: the exit opened with it, where the
   Darkloid stood and the teammate beside him, and BN6 warped him off
   before the prize was given or MegaMan's own body came back. The exit
   stays shut until the prize is given now (`lib_exit_shut`); scenario
   `liberation-team/cleared/by-a-teammate`, which failed before the fix.
2. **A BonusPanel lost to a quit.** Quit while its roulette spun, the
   board came back with the panel spent and nothing given: the panel
   turns clean as it dissolves, and the gift comes only where the
   roulette stops. The save keeps it a BonusPanel while its gift is still
   to come (`lib_bonus_unopened`, `liberation_save.c`), so CONTINUE
   offers it again.
3. **Pieces over the words.** An item popped at MegaMan's feet (a heart,
   Order Points, a chip) and the units' HP digits were drawn over the
   open chat box, across MegaMan's line about them; and a unit by the
   picture's edge drew its HP out in the screen's border. The board's
   pieces are clipped to the game's picture, above the box while it is
   open (`director_draw_board`, `liberation_draw.c`).
4. **The stakes over the Navi.** The stakes box ([the battle's
   stakes](stage-2-battle.md)) stood above BN5's command window, at the
   picture's middle where BN6's camera holds the Navi in play: on seed
   5's first board only MegaMan's head showed. It stands at the top left
   under BN5's HP box now.
5. **A promise the battle broke.** "1 TURN: N MORE" counted the dark
   round the panel with the panels the command's own shape frees first:
   HeatMan's Napalm promised 5 and 5 more and freed 9. It counts the
   rest alone now.
6. **The fallback entrance.** ShadeMan, BlizzardMan, CloudMan and
   CosmoMan (BN5's, from act 2 with its ROM) and ProtoMan said the
   fallback "This area's mine now!" at the first Darkloids' phase, and
   CloudMan, CosmoMan and ProtoMan struck with "You're in my reach!".
   Each has his own line in his habit of speech now ([the board's
   words](words-and-banners.md); [Voice](../../../voice/rules.md)'s
   guardians).
7. **A silent menu.** The command window and the team's pick played no
   sound: the cursor, a line taken, B, A on a grey line or a full team,
   GO! with a place empty. They play BN6's own menu sounds now
   (`lib_menu_sound`, `liberation_sound.c`).
8. **Words that were not so.** A heart, or the roulette's HP, said
   "That's better." to a Navi whose HP was full; the Surrounded line said
   "L/R TURNS" under the battle's "3 TURNS" (now "L/R FACE BACK"); a
   teammate struck down was "he", and Meddy can be on the team.
9. **Major Hit cut short by a quit** (the second pass, the gaps' lane).
   Quit between the roulette stopping on Major Hit and its blow
   (MegaMan's line of it, the camera on its way to the guardian), the
   panel came back spent and the guardian standing: the blow lived in the
   roulette's own state alone. The save strikes a blow still due in what
   it keeps (`lib_bonus_blow_due`, `liberation_save.c`): the guardian
   deleted, or the Darkloid a fifth of his max HP down; scenario
   `liberation-quits/major-hit`, which failed before the fix.
10. **"Iran Area" on the PET** (the second pass). The PET's PLACE read
   "Iran Area 5" on Oran Area's layers: not BN6's font, which draws the O
   whole, but our menu's copy of BN6's frame (`pet_menu_frame.c`), which
   took PLACE's name from x 142, 82 wide, where BN6 sets its twelve
   letters' cells from x 128. An eleventh letter from the right lost its
   left edge, so every name of eleven or twelve letters was cut the same
   (ACDC Area 1, Undernet 1x); the copy now takes the twelve cells
   whole ([the PET menu](../../pet-menu.md)).

## The boxes

The owner's ask after the first pass, on a picture of the stakes box over
BN5's board: its third line ran onto its frame, and its letters were the
engine's own small capitals, not the face BN5's or BN6's boxes are drawn
in. The box was sized for the slim frame `look_box` gives a box under 16
rows (one pixel), while three lines made it the framed one (three a side),
so its words stood a pixel from the field's edge, their shade on it.

Measured first (from the ROMs, `liberation_pieces.c`, `liberation_boxes.c`):

| What | Measure |
| --- | --- |
| BN5's window frame (`BN5_LIB_WINDOW_TILES`) | A side: 1 clear column, 3 of border. The top: 5 clear rows, 3 of border. The foot: 3 rows of field, 3 of border, 2 clear |
| BN6's chat font (`BN6_CHAT_FONT`, its widths `BN6_CHAT_FONT_WIDTHS`) | A 12-row cell: capitals rows 0-9 and their shade 10, descenders to 11; 6 to 8 pixels a letter |
| The room over the Navi in play | From BN5's HP box's foot (row 16) to MegaMan's helmet (row 53, the camera holding him at the picture's middle): 37 rows, two lines of the chat font in a frame and no more |
| The longest stakes | "3 turns: closes it,frees 9" 190 pixels; "1 turn: 12 more" and "Surrounded!" 114 and 80 |
| The longest command | "BombLiberation" 101 pixels, in BN5's window's 104 past its cursor |

What the boxes do now:

- **The stakes box** is BN5's window frame (its nine tiles drawn at any
  size, `lib_piece_frame`) with the chat font in it, as the command
  window beside it: two lines at most, 4 pixels of field left and right
  of its words and 3 above and below, as wide and tall as its words. A
  DarkHole's closing and what it frees share the first line;
  "Surrounded!" stands at the second line's end, set apart from the
  first turn's count, in white as the stakes' own line. Without BN5's ROM
  it is the PET's box under the menu, the same lines.
- **BN5's command window's lines** stand a row lower (2 rows from its
  frame above and below; they stood on its top).
- **The PET look's menu** (BN6 alone) is as wide and tall as its label
  and lines: "Pass" stood on its window's foot and "Liberation" on its
  right edge. "The Darkloid's ring" is "Darkloid ring" there, so the
  label keeps the window clear of the Navi.
- **The PET look's corner**: ORDER ran into its pips; the box is sized to
  PHASE and PAR and the pips, with a margin between.
- **The PET look's banner**: its PHASE and PAR box 8 pixels wider.

The labels in the PET's look (the corner's PHASE, PAR and ORDER, the
menu's label of what MegaMan faces, the banner) stay in small capitals,
as BN6's PET draws its labels (docs/engine/ui.md, Letters): the engine's
look of them, no font of the ROM's having been found for them. The roulette, the HP box, the Order Points
gauge, the banners and the tally are BN5's own tiles or BN6's chat box,
drawn by their games' measures; the team pick is the PET's screen, looked
over in the first pass's captures with four of six Navis.

**The check.** `liberation_boxes.c` lays each box out from its words and
draws it from that layout; the state's `boxes` line runs every layout at
the longest words it can hold (each stakes the board can show in both
looks, every command each Navi has under every label of what MegaMan can
face, PHASE and PAR at 99) and names the first whose words come within
their margin of its field, or that leaves the picture, or whose stakes
box reaches the Navi's head. `liberation-board/shown` and
`liberation-team/look` expect `boxes ok`, with the ROMs' own fonts.

## Quit and CONTINUE at each step

`tests/scenarios/liberation_quits.py` quits as a player quits (the game
closed, CONTINUE from the title) at each kind of step: the Darkloids'
phase under its banner and the entrance, the roulette spinning, Major
Hit stopped on before its blow, the team's pick, a liberation's battle, a teammate in play, and the board
won under its SUCCESS! and tally. Each comes back as [the board's
save](stage-1.md) kept it and goes on to the next move; the roulette's
was the one fault of the first pass (2 above), Major Hit's of the second
(9 above).

## Left, and why

- **A dark layer with no board comes out plain.** With BN6's ROM alone a
  dark layer whose board finds no room on the map is made plain
  (`dark_again`, `director_layer.c`: no BN5 mission map to try again on),
  after the fork promised "A layer here has gone dark": 7 of 30 forced
  dark layers, seeds 1 to 6 at depths 5 to 17 (seed 3 at depth 11: "no
  board for 1 Navis in 16 tries"). With BN5's ROM beside it 2 of 30 (both
  its mission's map and the first mission's tried), 5 more on the first
  mission's map. A board on every dark layer is [the
  generator's](../generator.md) guarantee, and handed to it.
- **"A BonusPanel!"** says what the screen shows; BN5's says nothing
  there, but the line holds the panel's flashes for the player to see,
  and is kept.
- **Pass needs a panel in front.** The window opens only facing a panel
  a command can be taken on, so Pass is reached there; BN5 asks a
  question where ours has no screen for it. By design
  ([Stage 1](stage-1.md)).
- **A board battle is hard for MegaMan at 100 HP** in act 2's dark, three
  turns against a BigBrute: the numbers' lane's ([the board's
  HP](board-hp.md)).

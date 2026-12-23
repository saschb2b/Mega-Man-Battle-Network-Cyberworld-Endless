---
type: Design
title: "The reward pick's screen"
description: "How the PET shows a reward, opens the first dive gift, offers one reroll and gives the selected item through the layer's script."
tags: [game, ui, navicust, rewards]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T18:46:00Z }
---

# The reward pick's screen

Every pick of one reward among several in a run was the chat box's
options: a name a line, its colour or code beside it, a box or two of
words before it about what one did. The owner asked for the same move the
NaviCust vendor's BugFrag shop made, from a text select to a screen
(10 November 2026): room for each choice's picture and more of what it
is. This page is the design, reasoned with the game-design skill, and
what is built.

## Where it stands

| Pick | Its choices | B | Screen's name |
| --- | --- | --- | --- |
| A guardian's Guardian Data ([the NaviCust](navicust.md), 2) | up to three programs, then the BugFrags of none | to the BugFrags' row | PROGRAM DATA |
| A collector's vault ([phase two](meta/phase-two.md)) | three chips | leaves, the vault keeps | CHIP VAULT |
| An official gate ([the rival](rival.md)) | three chips | leaves, the gate keeps | CHIP ORDER (level 1), MEGACHIP VAULT (level 2) |
| A won Server's pick | three chips and a [NaviCust program](navicust.md) | leaves | SERVER DATA |
| A Glitch layer's copy ([the Glitch layer](glitch-layer.md)) | three chips | leaves | GLITCH DATA |
| Mr.Prog's gift on the first layer | HPMemory, a fitting attack with [archive extras](meta/archive.md) or a NaviCust program | cancels a reroll review, otherwise waits for a pick | DIVE GIFT |
| GutsMan's thanks for [a rescued Navi](last-one-back.md#what-its-worth) | his punch, beside it GutsMan himself from the second rescue on | waits for a pick | FRIEND DATA |
| The NaviCust vendor's [compression](navicust.md), 4 | the programs he can compress, with a price | leaves | WORKSHOP |

BN6 hands its rewards out one at a time (RESULT's chip, a Mystery Data's
find, a shop's buy) and has no screen for a pick of one among several;
none of the PET's screens measured for [the PET's rules](../engine/ui.md)
is one (assumed from that list, no screen of the kind found). So this one
uses the PET's own pieces and draws a module for each HPMemory.

## The design

- **The dialectic.** What earns a place: a program's cells on the board
  or a chip's slot in the folder, against what the run already holds.
  The draft is a card draft with a skip (the pattern of Slay the
  Spire's pick of one or none): the BugFrags of none are a choice with
  a value, so they are a row of their own, under the choices, not a key
  named in a line.
- **The loop layer.** The session's: a guardian's or a vault's reward is
  what the next layers are fought with. A pick read by its name alone
  was a guess (two playtesters picked their vault chips by the names,
  session 55's notes in `reward_words.c`).
- **Loadout as budget.** A program's cost is its shape on the board; a
  capacity limit makes a choice only where the cost is seen at the
  choice. So the card shows the shape, in its colour, where a chip's
  card shows its picture.
- **Telegraph.** What each choice is stays on screen while the cursor
  moves; the words before the pick that said it (Mr.Prog's two boxes on
  the gift's chip and program, a vault chip's description and a "Take
  TrplShot J? We only get one!" before each take) are gone.

## Capsule access

The collector's vault, Chip Order and MegaChip vault share the glass
capsule from the Battle Lab. A travel pad stays flat. The capsule stands
upright. On the map an X becomes a chip when the prize is available.
Once the native receipt is through, the capsule and its mark go together.
L leaves it out of the directions.

Checking a capsule opens the PET directly. A Security Cube guards the
chip data. The PET checks the Library count fixed on layer entry or
the official clearance after this layer's duel. While sealed, it shows
one condition and gives no hint of the rolls.

The lock status and any count share the PET information strip. Its
white page holds one instruction, inset twelve pixels with space above
and below. With access, the cube clears and the PET scans in the choices
during the time A already rests.

The same Library card, list, codes, ITEMS counts and chip descriptions
as the other picks are inside. The tag says how many to take. B leaves
all three in place without another conversation. The native receipt
gives one chip and sets the taken flag. A tap selects a row and a tap
on the selected row works like A.

## Dive gift

Up and Down preview the choices. The lead chip uses the Library's art,
code, element and power on a short card. One line below the description
lists the extras by name and code. A takes the entire pack.
HPMemory shows a module per item, the actual gain and MegaMan's max HP
before and after. The program shows its shape, colour and part type.

One optional **Reroll all** replaces the three gifts on a personal dive.
The first offer has two HPMemory (+40). The second has one (+20) or
three (+60) with equal probability, a new attack and a different program.
The existing HP cap applies. Bonuses for Head Start and an early loss
are given before the choice and stay put. The weekly net has no reroll.

The mapped R shortcut opens a review in the same space as MegaMan's
description. Dive Support shows the HP odds. The player sees all three
current rows and can take time to weigh the risk. Left or Right changes
the answer. No is selected first. No, B or R returns to the same offer.
Yes spends the reroll, retains the cursor's row and lets A rest again
before a gift can be taken. CONTINUE remembers the decision.

The owner asked to keep knowledge of the draw out of MegaMan's voice.
[Slay the Spire's Scrap Ooze](https://www.slaythespire.gg/events/Scrap_Ooze)
puts the chance of success with the choice. [Supergiant's Hades notes](https://www.supergiantgames.com/blog/hades-the-nighty-night-update-patch-notes/)
describe guaranteeing a fresh selection on a reroll. The PET borrows
both ideas and uses the Request BBS's existing confirmation pattern.

## What the other picks show

Laid out as BN6's Library, whose card a hardcore player reads at a
glance: the card at the left, the list in the window at the right, the
information box under the window (`reward_pick_draw.c`). What MegaMan
already holds is shown as BN6's shops show it, read from captures of
the Net Dealer's chip shop and the NaviCust vendor's program shop (10
November 2026): their ITEMS box beside the list holds each code the chip
comes in (an orange letter), or the program's colour (its square), and
under each in a navy cell how many he holds of it; the code stands after
the name in the list, nothing else beside it.

| Choice | Its row | The card | The information box |
| --- | --- | --- | --- |
| A chip | its icon, its name, its code in yellow in a column of its own, E-Mail's NEW where the Library lacks it | the Library's card: BN6's picture, its code at the head's foot as the folder editor's card sets it, element, power; under the head the shops' ITEMS box, each of its codes and the Folder's and Pack's copies in it | BN6's description, as the shops show it on R |
| A program | its colour's square, its name | its shape in its colour where a chip's picture stands; the ITEMS box, each colour it comes in and its copies on the board | what it does in MegaMan's words of the NaviCust; its part (program, plus) on the box's tag as KeyItem's box carries its tag |
| The draft's skip | BugFrags | their count | the data breaks into them |

The code in the row and on the card is set in heavy capitals: the list's
and the chat font's O is a zero's oval, and an O read as a zero beside
HPMemory's x2 in the first build (the owner's catch, 10 November 2026);
the heavy capitals' zero is slashed. The holdings are counted as the
screen opens.

Everything is read from the player's ROM as it is drawn (the chip's
picture, icon and description, the program's name and shape); nothing of
it is kept in the repository.

## The workshop

The vendor's compression is no reward but a purchase, on the same page
because it asks the same question: a program's cells on the board. Its
kind is `PICK_WORKSHOP`; `workshop.c` makes the list as his talk asks for
it and does the work once it is paid, `workshop_draw.c` draws it.

- **The card** shows the program's shape with the blocks it loses drawn
  hollow, and under it BLOCKS, before and after.
- **The window** is the draft's with BugFrags on its band, the sum MegaMan
  has over the prices. A row he can't pay for is dim, name and price, as
  the PET's lists dim what can't be taken, and A there gives BN6's error
  sound. The list scrolls past four.
- **The information box** says what the board has room for then, or what
  the program does.
- **The band's hint** is the draft's, CHOOSE, RELEASE and then the button
  with COMPRESS; a row he can't pay for keeps CHOOSE.
- **The work** takes 48 frames: BN6's sound for a code taken, the hollow
  blocks gone one by one, the price off the sum. Then it closes, and
  MegaMan says what was learned.

A page of ours and not BN6's shop, whose list has no room for a shape, and
not the NaviCust screen, which shows no price.

## The information box on the other picks

The window is fitted to its rows: a row with a chip's icon is the
Library's 16 pixels tall, the rest the chat font's 13 (as the Liberation
pick's), and each of a Server's four rows, three chips and a program, 14,
the icon's own height. So a draft's four rows of programs and BugFrags, a
vault's three chips and a Server's four choices alike leave the box under
them four lines whole. A text
longer than that scrolls as BN6's chat box scrolls its lines: the first
four held a second and a half, then a line up each second, the last held
two, and round from the top, from the cursor's last move.

Measured with `--pick-fit` (`src/dev/pick_fit.c`, the box's own text and
wrap) over every text the box can show, with BN6's, BN5's and BN4's ROMs
read (11 November 2026): 716, each program MegaMan has words for and each
chip of the ten-bit ids. Before this, the box held three lines whole and
cut the rest: SlipRunr's words took five, BustPack's and BodyPack's four,
and no chip's description more than three. Now 715 fit whole and
SlipRunr's alone scrolls, a line. `--pick-fit over` lists those that
scroll, `--pick-fit all` every text's lines (no text is printed).

## Keys

Up and Down move around the rows. A takes the highlighted offer.
B either leaves a pick that keeps or moves to the BugFrags row.
A takes the row directly, without a second question.

**Guardian Data.** As soon as the 15-frame fade finishes, the player
can browse the programs. The band shows the direction arrows and
CHOOSE. A row change proves the player has started browsing, so the
first-row delay ends even if they move back to the first program.
Holding or tapping through the preceding boxes still takes nothing.
The band shows RELEASE with the mapped button and a line fills while
it rests. Once a fresh press will count, the band shows that button
with TAKE and the cursor starts moving. Both use `reward_pick_ready`.
The original prompt was only a dim, stationary cursor, which looked
like the game had stopped responding (session 78).

**Protection against accidental picks.** A needs 20 frames up before
a fresh press can take an item. An untouched first row waits 90 frames
(`PICK_SEEN`). In session 76 a single press 55 frames into Mr.Prog's
gift took the first choice unseen. Other picks keep that full pause
even after moving. Navigation there starts after 30 frames or the
capsule scan, whichever finishes last. In
`tests/scenarios/battle_guardian_last_word.py`, a row change allows
an early pick, holding A and tapping through the pause cannot take it,
and a fresh press after release succeeds.

The design follows [Xbox's guidance on UI context](https://learn.microsoft.com/en-us/gaming/accessibility/xbox-accessibility-guidelines/114)
and [SpecialEffect's guidance on repeated presses](https://specialeffectdevkit.info/input/3_input_interactions/3_5_repeated_presses/).
The timings come from the game’s fade and playtests.

## How it is built

- A pick's script (`reward_words.c`) says its lines, then sets the kind's
  bits (event flags 0x1467-0x1469) and `REWARD_PICK_FLAG` (0x147C), and
  ends. Its offer (the choices, the script that gives each, B's script)
  is made with the script (`reward_pick_offer`), so a layer's offers are
  made again with its scripts from `run.layer_seed`.
- SetEventFlag's hook (`events.c`, `EV_PICK`) tells the director each of
  those flags as the script sets it, and after the frame, once the chat
  box has closed, the director opens the screen (`director_pick_watch`)
  and clears the flags. It never reads them to open it: BN6's own save,
  after every Chip Trader's trade among others, holds the RAM
  they stand in XOR-masked with a key of its own for some eight frames
  while it writes the cartridge, the chat box shut
  ([The save's mask](../rom/game-state.md)). Read there, they were the
  key's bits: a trade whose key held the pick's flag opened the layer's
  vault, or any pick its other bits named, over the trade, a pick no
  script had asked for, and the flags cleared on masked bytes were set
  again as the save put them back (issue #734). The game's core
  holds still under it as under the Library (`scene_emu.c`), its keys
  the screen's.
- A choice closes it and starts the script that gives it through
  `talk_script`, in BN6's own "MegaMan got:" box; the taken flag is set
  there as before. A guardian's exit opens. A claimed vault leaves
  the field.
- The autopilot presses A with rests on it, taking the first row, as it
  took the chat box's first option.
- The state's `screen` line says `reward-pick` while it is up.

---
title: Library
summary: The chip Library is the profile's collection of every chip MegaMan has held, shown in the PET on a page per game for BN6, BN5 and BN4.
categories: Between_runs, PET
sources: docs/game/meta/library.md, docs/game/meta/phase-two.md, docs/game/meta/title-marks.md, docs/game/pet.md, docs/GUIDE.md, docs/code/screens.md, src/core/meta.h, src/core/meta.c
redirects: Chip_Library, Data_Library
hatnote: For the chips themselves, see [[Chips]].
image: shots/library-bn6.png
caption: BN6's StdChip page
infobox:
  Kind: Collection
  Opened from: The [[PET]]'s Library row
  Pages: 9: StdChip, MegaChip and GigaChip for each of BN6, BN5 and BN4
  Counts: The chips a run can hand out
  Kept in: The [[Profiles|profile]]
  Since: {{v|0.3.0}}; a page per game {{v|0.21.0}}
---
**The Library** is the collection of every chip MegaMan has held in any [[Run|run]]. The PET's Library row opens it in every run, whole, on a page per game: BN6's, BN5's and BN4's own Libraries, each in its game's order and numbers.

It is a record, never power: an entry gives nothing in battle. What reads it is listed under [[#What_counts_it|What counts it]].

## The screen

The screen is the project's own, drawn as BN6's Library to the pixel wherever BN6's has the part: the chip's card with its picture, element and power, the description in three lines, the list of seven rows with number, icon, name and stars. It replaces BN6's Library screen, which lists BN6's chips alone and counts them against chips no run gives. It is one of the two screens of BN6's the game draws again instead of driving ([[Fidelity]]).

The games stand on the band as tags (BN6, BN5, BN4), the one shown lit with its whole count. The keys are BN6's Library's:

| Key | Does |
| --- | --- |
| Left, Right | Turn the pages: a game's StdChip, MegaChip and GigaChip, then the next game's; nine pages in a ring |
| L, R | Move the list a screenful |
| B, START | Leave, the PET's cursor back on Library |
| A, SELECT | Nothing, as in BN6 |

A tap takes a row, a tab or an arrow. The game holds still under the screen.

## What a page lists

![BN5's StdChip page, in BN5's numbers](shots/library-bn5.png)

- **A page is its game's own Library**: its standard chips, Megas and Gigas in that game's order, each with the number its game's Library gives it. A StdChip page lists every slot, a number not yet filled as `??`; the Mega and Giga pages list the filled alone, as BN6's tabs do.
- **A chip two games share fills its place on both.** Cannon is one chip in a run, and BN5's 001 Cannon and BN4's 001 Cannon are ticked by it.
- **A page counts only what a run can hand out.** A chip that no run gives is not listed and not counted, so every count shown can be reached. The numbers are the game's own, and a gap in them is such a chip: BN4's BugChain, say, which the [[Net_Square]] only lends.
- **A class whole turns its count gold**, and a game whose three classes are whole turns its tag's count gold.
- **Without a game's ROM its page keeps its slots and its count.** A chip that game alone has reads as a placeholder (`BN5-12`) until the ROM is back.

Never listed: Program Advances (BN6's P.A. Memo went with its Library screen), the twelve [[DarkChips]], and chips cut from a release. BN4's numbered dark chips and both games' DS Navi chips have their places and count.

### The pages' sizes

As of {{v|0.29.0}}, when the last of BN5's and BN4's chips joined their pages.

| Page | StdChip | MegaChip | GigaChip | All |
| --- | ---: | ---: | ---: | ---: |
| BN6 | 200 | 39 | 8 | 247 |
| BN5 (Double Team DS) | 180 | 81 | 10 | 271 |
| BN4 (either edition) | 186 | 79 | 9 | 274 |

### The numbers

BN6's are its chip records' Library numbers. BN5 and BN4 carry their Library order in their records, read from the player's ROM, and the standard chips' numbers were checked against the community's lists. A chip's number is its place in its class in the order of Team Colonel and Red Sun. The other version's chips follow in the same class. Blue Moon uses the same BN4 page and numbers. That each version numbers its Megas and Gigas so is assumed, not verified in the games.

## Obtaining

A chip joins the Library the moment MegaMan holds it, from any source: the starting folder, a battle's reward, [[Mystery_Data]], a [[Shops|shop]], a trade. A Chip Trader's prize is new to the Library first, which makes the traders the collector's machine. The run's summary counts what the run added.

A dive of the week's [[DeepNet]] adds nothing.

## What counts it

| Reader | Counts |
| --- | --- |
| A collector's vault | Every chip a run can hold, once, whatever pages it stands on: 30 in act 2, 60 in act 3, 90 later. Open, it holds three rare chips, and MegaMan takes one |
| The LibCard (KeyItem) | The same count, and at how many a vault on this layer opens |
| The [[Title_marks|title's marks]] | STD, MEGA and GIGA COMP, for BN6's three classes |
| The summary's RECORDS | The Library and what the run added |
| The [[Battle_Lab]]'s folder | Every chip the profile has held, in each of its codes |

A vault's lock reads the Library as it stood when the layer was made.

## On a second screen

On a [[Second_screen|second screen]] the chip under the cursor shows as a card the size of the Custom screen's, with the codes it comes in (which BN6's Library leaves out) and the run's copies of it in the folder and the Pack, and under it each game's count and what the run added.

## History

- {{v|0.3.0}}: the Library kept across runs, vaults, the COMP marks.
- {{v|0.11.0}}: the Library's card on the second screen.
- {{v|0.21.0}}: a page per game, in the screen of the project's own.
- {{v|0.29.0}}: BN4's page is whole, with 274 chips.

## Gallery

![BN4's StdChip page](shots/library-bn4.png)
![BN6's MegaChip page](shots/library-bn6-mega.png)
![The Library on a second screen](shots/second-library.png)

---
type: Design
title: "The Library, a page per entry"
description: "The chip Library as a dex over the entries: the PET's Library row opens a screen of ours, BN6's own Library to the pixel, with pages for BN6, BN5 and BN4, each game's own Library in its own order and numbers, counting what a run can hand out; the owner's calls, what each page lists today, what the vaults and the title's marks count, and what is left out."
tags: [game, meta, pet, multirom]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:52:14Z }
sources:
  - id: bn6-rom
    resource: "Mega Man Battle Network 6: Cybeast Gregar (USA), SHA-1 89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6"
    title: "BN6's chip records: Library type, number and flags"
  - id: bn5-rom
    resource: "Mega Man Battle Network 5 Double Team DS (USA), A5TE, SHA-1 251ac54ed93e680a64b2fc51f2b806d6b768acfc"
    title: "BN5's chip records: class, order key (+0x1C), the other version's mark (+0x16)"
  - id: bn4-rom
    resource: "Mega Man Battle Network 4: Red Sun (USA), SHA-1 a97e96a7da03abd70f7953328e511b9fa29179f1"
    title: "BN4's chip records: class (+8), order key (+0x1C), the other version's mark (+0x16)"
  - id: mmkb
    resource: "https://megaman.miraheze.org/wiki/List_of_Mega_Man_Battle_Network_5_Battle_Chips"
    title: "MMKB's chip lists of BN5 and BN4, read 10 November 2026"
---

# The Library, a page per entry

The profile's Library ([Phase two](phase-two.md), 3) keeps one bit a chip
id, and since [the chip registry](../../multirom/chip-registry.md) a chip
id names a chip of BN6, of BN5 or of BN4. The owner asked for it to work
as a national dex over the entries: what was acquired, per game. This is
that, designed with the game-design skill and checked against
[the core loop](../core-loop.md) (a collection off the main path, trophies
and never power; side systems may grow, the owner's call of 26 October).

## The design

The dialectic is the run's own, **what you bring against what you find**:
the Library is the record of what was found, across runs. It feeds the
meta layer alone (meta as variety, never power), and its one rule is the
run's: **one chip per name**. A page per entry restates that rule rather
than adding one: Cannon is one chip, and it has a place in each game's
Library that has a Cannon.

- **One Library, a page per entry.** PET > Library opens the LIBRARY, a
  screen of ours that is BN6's own Library to the pixel wherever BN6's
  has the part: its card at its place and size (the cut corner, the hole,
  the grip, the contacts; a Mega's cyan, a Giga's pink), the picture, the
  element and the power on the dark
  ([a number, `???` or none](../../multirom/chips-code.md#a-chips-power-on-a-card),
  as Folder Edit's card has it), the description in the game's own
  three lines; the cyan panel and the navy field of seven rows; a row's
  number, icon, name and stars in BN6's own letters and cells; the class
  between the page arrows, the count's pill, the scroll bar's capsule, the
  cursor. Measured against a capture of BN6's screen on the same save,
  pixel for pixel: of the body's 32,640 pixels 435 differ, the
  count's digits and the band's letters (ours: BN6's are fonts of its ROM
  we have not located), the left arrow BN6's first tab lacks and the
  cursor's step.
- **The entries stand on the band**, where BN6's has nothing: a tag each
  (BN6, BN5, BN4), the one shown lit with its whole count.
- **BN6's Library's keys, all of them** (the owner's word, 10 November:
  the original's quality and what it offered). Measured on BN6's own
  screen: Left and Right turn its tabs, L and R move the list a screenful
  with the cursor on its row, START leaves as B does, SELECT and A do
  nothing; it has no sort and no filter. Ours keeps each: Left and Right
  turn the pages, an entry's three classes and then the next entry's (nine
  pages in a ring, as the Jukebox runs both games' sections in one row),
  L and R page the list, B or START leaves. A tap takes a row, a tab or an
  arrow.
- **A page is its game's own Library**: its standard chips, Megas and
  Gigas in that game's order, each with the number its game's Library
  gives it. A StdChip page lists every slot, a number never filled as
  `??`; the Mega and Giga pages list the filled alone, as BN6's tabs do.
- **A chip two games name fills its slot on each one's page** (the
  owner's call 1). The profile's bit is the run's chip's, so no save data
  is added: BN5's 001 Cannon and BN4's 001 Cannon are BN6's chip 1.
- **A page counts permanent acquisitions with a Library number** (call
  2). A numbered BN4 chip counts whether it came from a dealer, a flame
  or a Navi defeated with dark power. The Battle Lab's commands and the
  Square's loan never enter the collection. Unnumbered chips and Program
  Advances have no place on these three tabs.
- **All three entries are present in a run.** The [launcher](../../multirom/overview.md)
  requires Gregar, Double Team DS and either supported BN4 edition on
  every platform. Developer fixtures can inspect the numeric tables
  without loading all the games.
- **A class whole lights its count** (call 3): the pill turns gold, and an
  entry whose three classes are whole turns its tag's count gold.
  The title keeps BN6's own STD, MEGA and GIGA COMP for BN6's classes
  ([The title's marks](title-marks.md)). Adding a chip to an older
  game's page leaves those marks alone.
- **On a second screen** the Library's panel follows the cursor as it
  followed BN6's: the chip as a card the size of the Custom screen's with
  its codes and its copies in the folder and the pack, and under it each
  entry's count and what the run added.

## The owner's calls (10 November 2026)

1. Shared-name chips tick every entry's page (over: only the page of the
   game they came from, which left BN4's page empty and no page looking
   like its game's Library).
2. Unplayable chips hidden, the numbers kept (over: shown as blanks and
   counted, a total nobody can reach today).
3. A completion mark on the page (over: a mark per entry on the title,
   new art of ours that would drop whenever a page grows).
4. The PET's Library row opens it, replacing BN6's own Library screen
   whole (and made as near BN6's as ours can be: its keys, its card, its
   rows), as Options took Comm's row (over: BN6's screen kept with ours
   behind its last tab, or behind KeyItem's LibCard). BN6's page is then
   our drawing in BN6's look, counted against what a run can hold: BN6's
   own screen counted 12/200 against chips no run gives. AGENTS.md's rule
   (never redraw a screen BN6 has) carries this one exception. What it
   costs is BN6's P.A. Memo tab, until a page of ours follows (Out of
   scope).

## What each page lists today

The numbers below count the slots that can fill on the PET as of
20 December 2026. `tools/library_pages.py --report` counts generated
rows. `library_plays` in `src/core/library_pages.c` decides which count
toward completion. Gregar's rows come from `chip_pool_class` in the
running game.

| Page | StdChip | MegaChip | GigaChip | Counted | Gregar ids | DS ids | BN4 ids |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| BN6 Gregar | 200 | 39 | 8 | 247 | 247 | 0 | 0 |
| BN5 Double Team DS | 180 | 81 | 10 | 271 | 110 | 158 | 3 |
| BN4 Red Sun or Blue Moon | 186 | 79 | 9 | 274 | 78 | 37 | 159 |

- **Gregar.** The [Giga art check](../../rom/chips.md) leaves HubBatc
  and BgDthThd outside the pool. BigHook, BassAnly and CrossDiv have
  art from Double Team DS and count on Gregar's page.
- **Double Team DS.** Of 113 shared slots, 110 use Gregar ids. RollSP,
  RollDS and BugCurse use BN4 ids 533, 534 and 730. Earning RollDS in
  a dark victory or accepting BugCurse at the BN4 flame fills that
  chip's slot on both pages. The other DS chips come from [dark
  victories](darkchips.md#dark-victories) as well, BlakWing and DjangoDS
  from BN5's flame. Otenko, GunDelEX, LeaderR, ChaosL and
  OmegaRkt have DS reward ids of their own.
- **BN4.** `library_bn4_rows` has 275 rows, including 80 Megas.
  BugChain, Mega 7, is a [Net Square](../../online/square/pet.md) loan for
  NetBattles. Omitting its row from the count leaves 79 Megas and
  274 attainable slots. ProtoMan DS fills Mega 63 with the DS game's
  id 763. The ten flame offers include five numbered chips (Hole,
  DrkLine, ElemDark, BugCurse and BlakBarr). All five and the 17
  dark Navi rewards count. Unnumbered rewards such as FirePlus
  remain playable outside this list.

The totals overlap. A chip available in more than one game needs a
single profile bit, and an entry's count includes chips earned outside
its ordinary reward pool. The [registry](../../multirom/chip-registry.md)
also contains records that never belong to a page.

## The order and the numbers

**BN6**: its record's Library number (`BN6_CHIP_LIBRARY_NUMBER`, +0x15)
on its class's tab, over the chips a run can hold (`chip_pool_class`).

**BN5 and BN4 carry their Library order in the record's +0x1C**
(`BN5_CHIP_LIBRARY_ORDER`, `BN4_CHIP_LIBRARY_ORDER`; BN6's IDSortPos), and
no number at +0x15 (BN5's dark gate there, 0 to 2). Verified: read over
every record of both ROMs, the named folder chips' keys run without a
gap, class after class (BN5: 1 to 180 the standard chips, 181 to 261 the
Megas, 262 to 274 the Gigas; BN4: 1 to 186, 201 to 280, 281 to 290); and
the keys are the numbers MMKB's lists give ([Sources](../../research/sources.md)):
BN5's 5 Vulcan1, 8 Spreader, 9 MrkCan1, 12 Pulsar1, 15 TankCan1, 18
WideSht1, 21 ElcReel1, 70 AirHoc, BN4's 5 Vulcan1, 9 HeatShot, 12 Bubbler,
none of which is the chip's id (AirHoc is id 5).

The generator sorts each class by the order key, with the other
version's chips after the reference version's. The Mega flag is bit 0
of +0x16. The [Giga version marks](../../rom/chips.md) are bit 2 for
Team ProtoMan and Red Sun and bit 3 for Team Colonel and Blue Moon.
Numbering happens before filtering by the registry. The missing
Giga numbers stay open.

In `src/core/library_pages_data.c`, BN5's Mega 60 is DjangoDS and
61 is LeaderR. Team ProtoMan's eighteen Navi chips occupy 62–79,
followed by Otenko and GunDelEX at 80 and 81. ChaosL is Giga 8 and
OmegaRkt Giga 13. BN4's other-version Megas start at 61 with ProtoMan.
Its secret standard chips continue at 151 with RollAro1. These are
the run's numbers. Whether each original game's menus group every
secret and version-exclusive chip the same way remains unverified.

`tools/library_pages.py` reads the three inputs through
`rom_census.load_roms`. The [DS reader](../../rom/bn5-ds.md) prepares
the BN5 records and supplies the upper name archive address through
`BN5_DS_UPPER_NAMES`. Blue Moon goes through the BN4 adapter.
`xchips_bn4_paid` and the generator match the run's existing id by
name or by Navi and version. LifeAura fills LifeAur's slot. A shared
V1 can lead to another game's DS grade, as with ProtoMan.

## Where it lives

- `src/core/library_pages.c`: a page's slots, what plays (`library_plays`:
  Gregar by its pool, registered rows by class and route), the
  counts against the profile's bits. `library_pages_data.c` is BN5's and
  BN4's slots (the game's chip id, the run's, its number and class),
  written by `tools/library_pages.py` from the ROMs and the registry;
  after a registry change, run it again (`--check` says whether the file
  is what the ROMs give). The unit tests hold the tables to their rules
  and to the registry.
- `src/library/`: the screen (`library.c`), its picture (`library_draw.c`)
  and labels (`library_text.c`). `pet.c`'s hook on the PET's input takes A
  on the Library row, as on Comm and Save; the game holds under the
  screen as under the Jukebox ([The PET](../pet.md), Library). As it
  opens, the chips the game gave since the run's last save are counted
  first (`library_from_game`): a chip to id 511 waits in BN6's own
  Library flags for a save, one past 511 is told at once, and a page
  opened right after a find left the first out and held the second
  (found by [the scenarios](../../devtools/scenarios.md),
  `tests/scenarios/xrom_library.py`, 16 November 2026).
- `--dev library=N` puts every Nth chip id in the profile's Library at the
  start (`devtools_veteran`), for its pictures: the screen itself reads no
  dev switch ([the layers](../../code/layers.md)).

## What counts the Library afterwards

- **Vaults and the LibCard** ([Phase two](phase-two.md), Gates): the whole
  Library as before, every chip a run can hold once, whatever pages it
  stands on (`meta_library_count(-1)`). A vault's lock is unchanged.
- **The title's marks**: BN6's three classes, as before.
- **The summary's Library row** and "New this run": every chip once.
- **The second screen's "Older Net" count** is gone: BN5's page is its
  count.
- **The game's own Library flags** are still given to each run's game
  (a Chip Trader reads them for a prize new to the Library).

## Out of scope

- **Program Advances.** BN6's P.A. Memo went with its Library screen, and
  the pages hold folder chips. A P.A. page per entry (the profile already
  keeps a formed Advance's bit, ids 320 on) with its recipe is the next
  piece.
- **Separate DarkChip tabs.** The numbered BN4 chips above count in their own classes.
- **The count's digits and the band's letters as BN6's** (two fonts of
  its ROM not located yet; ours are the engine's heavy capitals), and the
  title's second screen.
